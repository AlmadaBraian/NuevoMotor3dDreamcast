#include "editor/MainWindow.h"
#include "scene/Spatial.h"
#include "grid/Access.h"
#include "grid/Motion.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void checkAccess(const Scene& scene){
    using namespace en::grid;
    std::atomic_bool stop{false};
    auto prepared=prepareCertified(scene,"demo",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    auto generation=generate(frame,prepared,stop);
    auto map=assess(prepared,generation,stop);
    CHECK(map.cells.size()==27);
    auto get=[&](int surface,Index k)->const Access&{
        return map.cells.at({scene.space.supports[surface].id,k});
    };
    auto& blocked=get(0,{-3,0});
    CHECK(blocked.center==CenterAccess::Blocked&&blocked.central.size()==1);
    CHECK(blocked.restrictedArea&&blocked.restrictedArea->value=="1/4");
    auto& free=get(0,{-1,-2});
    CHECK(free.center==CenterAccess::Clear&&free.restrictedShare&&free.restrictedShare->value=="1/16");
    CHECK(free.compatibility==Compatibility::Unchecked);
    auto trace=[](const Access& a,Index k){
        for(auto& s:a.segments)if(s.other==k)return s.result;
        throw std::runtime_error("missing segment");
    };
    CHECK(trace(free,{0,-2})==Trace::Exclusion);
    CHECK(trace(get(1,{1,0}),{2,0})==Trace::Clear);
    CHECK(trace(get(0,{-2,-2}),{-1,-1})==Trace::Hole);
    CHECK(get(2,{-1,1}).segments.size()==1);
    CHECK(get(0,{-1,1}).segments.size()==8);
    auto p=prepared.front();
    auto cell=inspect(frame,p,{-3,0},stop);
    // Derived overlapping inputs only. Authoring validation stays in force.
    auto extra=p.definition.cuts[1];extra.id="second";
    p.definition.cuts.push_back(extra);
    p.exclusions.push_back({p.owner,extra.id});
    auto overlap=p.cuts[1];
    for(auto& q:overlap)q[0]+=.25L;
    p.cuts.push_back(overlap);
    auto unioned=classify(p,cell,stop);
    CHECK(unioned.restrictedArea&&unioned.restrictedArea->value=="3/8");
    CHECK(unioned.central.size()==2&&unioned.boundary);
    CHECK(known(cell.coverage)&&known(cell.coverage)->value=="1");
    p.cuts.back()=p.cuts[1];
    auto coincident=classify(p,cell,stop);
    CHECK(coincident.affected.size()==2&&coincident.restrictedArea&&coincident.restrictedArea->value=="1/4");
    auto incomplete=prepared.front();
    incomplete.issue=Issue::Uncertain;
    CHECK(classify(incomplete,cell,stop).center==CenterAccess::Unknown);
    auto holeOverlap=prepared.front();
    auto extraHole=holeOverlap.definition.cuts[0];
    extraHole.hole=false;extraHole.id="duplicate-hole";
    holeOverlap.definition.cuts.push_back(extraHole);
    holeOverlap.exclusions.push_back({holeOverlap.owner,extraHole.id});
    holeOverlap.cuts.push_back(holeOverlap.cuts.front());
    auto larger=*resolvePrecise({Settings{2,0,0,0,Policy::Minimum,.75}},Declaration::inherited()).context;
    auto partly=inspect(larger,prepared.front(),{-1,-1},stop);
    auto area=classify(holeOverlap,partly,stop);
    CHECK(known(partly.area)&&known(partly.area)->value=="3");
    CHECK(area.restrictedArea&&area.restrictedArea->value=="1/16");
    CHECK(area.unsupported&&area.center==CenterAccess::Blocked);
    stop=true;
    CHECK(assess(prepared,generation,stop).cells.empty());
}
static void checkMovement(const QString& image){
    using namespace en::grid;
    Scene demo=tacticalDemo();validate(demo);
    std::atomic_bool stop{false};
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    auto prepared=prepareCertified(demo,"demo",{1,1});
    auto result=generate(frame,prepared,stop);
    auto access=assess(prepared,result,stop);
    auto a=prepared[0].owner.surface,b=prepared[1].owner.surface,c=prepared[2].owner.surface;
    Walker w{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
    auto graph=[&]{return buildNetwork(prepared,result,access,w,stop);};
    auto net=graph();
    Address origin{a,{-2,0}},dest{c,{4,0}};
    auto route=net.route(origin,dest);
    CHECK(route.size()==7&&net.route(dest,origin).size()==7);
    auto low=net.edge({a,{0,0}},{b,{1,0}});
    auto high=net.edge({b,{2,0}},{c,{3,0}});
    CHECK(low&&low->seam&&low->seam->at(1)==0);
    CHECK(high&&high->seam&&high->seam->at(1)==2);
    CHECK(!net.edge({a,{-1,-2}},{a,{0,-2}}));
    CHECK(!net.edge({a,{-2,-2}},{a,{-1,-1}}));
    CHECK(!net.places.count({a,{-3,0}}));
    CHECK(net.places.count({a,{-3,1}})&&!net.edge({a,{-3,1}},origin));
    CHECK(net.route({a,{-3,1}},origin).size()==3);
    CHECK(net.edge({a,{-1,0}},{a,{0,1}}));
    CHECK(net.edge({a,{-1,0}},{a,{0,1}})->cost==std::sqrt(2.));
    w.eight=false;CHECK(!graph().edge({a,{-1,0}},{a,{0,1}}));w.eight=true;
    w.join=false;CHECK(graph().route(origin,dest).empty());w.join=true;
    w.isolated.insert(b);CHECK(graph().route(origin,dest).empty());w.isolated.clear();
    w.slope=44;CHECK(graph().route(origin,dest).empty());w.slope=45;
    w.radius=.55;CHECK(graph().route(origin,dest).empty());w.radius=.25;
    auto modified=[&](Scene scene){
        auto input=prepareCertified(scene,"demo",{2,2});
        auto g=generate(frame,input,stop);
        return buildNetwork(input,g,assess(input,g,stop),w,stop);
    };
    auto raised=demo;
    for(auto& point:raised.space.supports[2].points)point[1]+=.01;
    CHECK(modified(raised).route(origin,dest).empty());
    auto over=tacticalDemo(false);
    CHECK(modified(over).route(origin,{c,{-1,1}}).empty());
    w.height=2.1;CHECK(!modified(over).places.count({a,{-1,1}}));w.height=1.75;
    auto obstacle=demo;
    obstacle.space.supports[0].cuts.push_back({"offset",false,
        {{-.125,0,.625},{.125,0,.625},{.125,0,.75},{-.125,0,.75}}});
    auto narrow=modified(obstacle);
    CHECK(narrow.places.count({a,{-1,0}})&&narrow.places.count({a,{0,0}}));
    CHECK(!narrow.edge({a,{-1,0}},{a,{0,0}}));
    MainWindow window(demo);window.resize(1380,880);window.show();
    CHECK(QTest::qWaitForWindowExposed(&window));
    auto view=window.findChild<Viewport*>();
    window.findChild<QToolButton*>("tacticalToggle")->click();
    window.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    auto guide=window.findChild<QLabel*>("motionGuide");
    auto confirm=window.findChild<QPushButton*>("motionConfirm");
    auto generate=window.findChild<QPushButton*>("tacticalRun");
    auto start=[&]{
        generate->click();
        CHECK(QTest::qWaitFor([&]{return guide->text().contains("dorada");},10000));
    };
    start();frameTacticalDemo(*view);QTest::qWait(120);
    auto click=[&](Point p){
        auto q=view->screenRing({p}).front().toPoint();
        CHECK(view->rect().contains(q));
        QTest::mouseClick(view,Qt::LeftButton,Qt::NoModifier,q);
        std::cout<<guide->text().toStdString()<<std::endl;
    };
    click({-1.5,0,.5});CHECK(guide->text().contains("destinos"));
    click({-2.5,0,.5});CHECK(!confirm->isEnabled());
    click({4.5,2,.5});CHECK(confirm->isEnabled()&&guide->text().contains("6 pasos"));
    frameTacticalDemo(*view);QTest::qWait(180);
    for(auto& floor:demo.space.supports)for(auto pixel:view->screenRing(floor.points))
        CHECK(view->rect().contains(pixel.toPoint()));
    if(!image.isEmpty()){
        auto fb=view->grabFramebuffer();
        auto shot=window.grab();QPainter painter(&shot);
        painter.drawImage(view->mapTo(&window,QPoint{}),fb);painter.end();
        CHECK(shot.save(image));
    }
    QTest::qWait(80);click({4.5,2,.5});
    CHECK(guide->text().contains("movimiento"));
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("Y = 1.");},6000));
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("Pasarela");},8000));
    CHECK(guide->text().contains("Y = 2"));
    view->setView(View::Top);QTest::qWait(80);
    click({-1.5,0,.5});confirm->click();
    CHECK(guide->text().contains("movimiento"));
    demo.space.supports[0].cuts.pop_back();
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("Generá");}));
    CHECK(!confirm->isEnabled());
    start();window.findChild<QCheckBox*>("motionJoin")->click();
    CHECK(guide->text().contains("Generá"));
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);
    checkMovement(argc>2?QString::fromLocal8Bit(argv[2]):QString());
    Scene scene=tacticalDemo(false); // Original overlapping-floor regression fixture
    validate(scene);
    checkAccess(scene);
    MainWindow w(scene);w.resize(1280,800);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto view=w.findChild<Viewport*>();
    CHECK(view&&view->ready());
    w.findChild<QToolButton*>("tacticalToggle")->click();
    auto generate=w.findChild<QPushButton*>("tacticalRun");
    auto status=w.findChild<QLabel*>("tacticalStatus");
    auto info=w.findChild<QLabel*>("tacticalInfo");
    auto filter=w.findChild<QComboBox*>("tacticalSurface");
    CHECK(generate&&status&&info&&filter);
    auto run=[&]{
        generate->click();
        CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},10000));
        std::cout<<status->text().toStdString()<<std::endl;
    };
    run();
    CHECK(status->text().startsWith("27 casillas · 1 descartada"));
    CHECK(filter->count()==4);
    auto dock=w.findChild<QDockWidget*>("tacticalDock");CHECK(dock);
    auto generated=status->text();
    dock->toggleViewAction()->trigger();CHECK(dock->isHidden());
    dock->toggleViewAction()->trigger();CHECK(!dock->isHidden());
    CHECK(status->text()==generated&&filter->count()==4);
    view->setView(View::Top);
    auto click=[&](double x,double z){
        QTest::qWait(80);
        auto p=view->screenRing({{x,0,z}}).front().toPoint();
        CHECK(view->rect().contains(p));
        QTest::mouseClick(view,Qt::LeftButton,Qt::NoModifier,p);
        std::cout<<info->text().toStdString()<<std::endl;
    };
    click(-2.5,-1.5);
    CHECK(info->text().contains("Patio"));
    click(-2.5,.5);
    CHECK(info->text().contains("Bloqueada")&&info->text().contains("1/4"));
    click(-.5,-1.5);
    CHECK(info->text().contains("Centro libre")&&info->text().contains("(0, -2)  exclusión"));
    auto traces=w.findChild<QComboBox*>("tacticalTraces");
    traces->setCurrentIndex(0);
    auto plain=view->grabFramebuffer();
    traces->setCurrentIndex(2);
    CHECK(view->grabFramebuffer()!=plain);
    traces->setCurrentIndex(1);
    click(-1.5,-.5);
    CHECK(!info->text().contains("Patio"));
    click(1.5,.5);
    CHECK(info->text().contains("Rampa"));
    CHECK(info->text().contains("Altura Y (m)  1/2"));
    click(-.5,1.5);
    auto first=info->text();
    click(-.5,1.5);
    CHECK(info->text()!=first);
    filter->setCurrentIndex(1);
    w.findChild<QLineEdit*>("tacticalI")->setText("-2");
    w.findChild<QLineEdit*>("tacticalJ")->setText("-1");
    w.findChild<QPushButton*>("tacticalQuery")->click();
    CHECK(info->text().contains("Descartada"));
    click(-.5,1.5);
    CHECK(info->text().contains("Patio"));
    filter->setCurrentIndex(0);
    view->resetCamera();
    QTest::qWait(180);
    auto ramp=view->screenRing({{2.5,1.5,.5}}).front().toPoint();
    QTest::mouseClick(view,Qt::LeftButton,Qt::NoModifier,ramp);
    std::cout<<info->text().toStdString()<<std::endl;
    if(info->text().contains("Pasarela") && info->text().contains("de 2"))
        QTest::mouseClick(view,Qt::LeftButton,Qt::NoModifier,ramp);
    CHECK(info->text().contains("Rampa"));
    CHECK(info->text().contains("Altura Y (m)  3/2"));
    QTest::qWait(120);
    auto frame=view->grabFramebuffer();
    CHECK(!frame.isNull());
    if(argc>1){
        auto shot=w.grab();
        QPainter painter(&shot);
        painter.drawImage(view->mapTo(&w,QPoint{}),frame);
        painter.end();
        CHECK(shot.save(QString::fromLocal8Bit(argv[1])));
    }
    auto visible=w.findChild<QCheckBox*>("tacticalVisible");
    auto grid=w.findChild<QAction*>("grid");
    CHECK(visible&&visible->isChecked()&&grid->isChecked());
    visible->click();CHECK(grid->isChecked());
    CHECK(frame!=view->grabFramebuffer());
    visible->click();grid->trigger();CHECK(visible->isChecked());
    scene.space.supports[0].cuts.resize(1);
    CHECK(QTest::qWaitFor([&]{return status->text().contains("Regener");}));
    run();
    CHECK(status->text().contains("0 bloqueadas"));
    scene.space.supports[0].cuts.clear();
    view->update();
    CHECK(QTest::qWaitFor([&]{return status->text().contains("Regener");}));
    run();
    CHECK(status->text().startsWith("28 casillas"));
    view->setView(View::Top);click(-1.5,-.5);
    CHECK(info->text().contains("Patio"));
    w.findChild<QDoubleSpinBox*>("tacticalSide")->setValue(.5);
    CHECK(status->text().contains("Regener"));
    run();
    CHECK(status->text().startsWith("112 casillas"));
    w.findChild<QDoubleSpinBox*>("tacticalSide")->setValue(.01);
    run();
    CHECK(status->text().contains("PARCIAL"));
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
