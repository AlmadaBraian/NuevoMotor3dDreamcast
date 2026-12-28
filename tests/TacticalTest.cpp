#include "editor/MainWindow.h"
#include "scene/Spatial.h"
#include "grid/Access.h"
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
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    app.setStyleSheet(applicationStyle);
    Scene scene=tacticalDemo();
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
