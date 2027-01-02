#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Playtest.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void fixture(QString root){
    auto id=[](){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();};
    Entity ramp{id(),"Rampa",{},sample::cube,{}};
    auto& t=ramp.local;
    t.scale={6.95615f,.1f,6.0118f};t.rotationDegrees[2]=35.19394f;
    t.constructed.emplace().base={-3.2799320220947265625,0,-.0084300003945827484};
    t.constructed->pivot={-.5,.5,0};refreshPosition(t);
    auto slab=[&](bool right){
        auto e=ramp;e.id=id();e.name=right?"Plataforma":"Piso";e.local.rotationDegrees={};
        if(!right)e.local.scale[0]=8.271949f;
        e.local.constructed=positionOf(t,{right?.5:-.5,.5,0});
        e.local.constructed->pivot={right?-.5:.5,.5,0};refreshPosition(e.local);
        return e;
    };
    Scene s(id(),{ramp,slab(false),slab(true)});
    for(auto& e:s.entities())s.space.supports.push_back({id(),e.id,{},e.name,"face",
        {{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{}});
    Store::create(root,"Cruces tácticos");Store file;file.open(root);
    file.saveScene({file.project.id,"Tres niveles",s,{},{},4});
}
static bool measure(const Scene& scene,Settings grid,Walker walker){
    auto p=prepareCertified(scene,"project",{1,1});
    auto frame=*resolvePrecise({grid},Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto g=generate(frame,p,stop);
    auto n=buildNetwork(p,g,assess(p,g,stop),walker,stop);
    auto a=p[1].owner.surface,b=p[0].owner.surface,c=p[2].owner.surface;
    Address start{a,{-6,0}},end{c,{5,0}};
    std::cout<<"side="<<*grid.side<<" X="<<*grid.x<<" policy="<<int(*grid.policy)<<" min="<<*grid.minimum
        <<" radius="<<walker.radius<<" height="<<walker.height<<" slope="<<walker.slope<<" join="<<walker.join<<" isolated="<<walker.isolated.size();
    int edges=0,transitions=0;
    for(auto& [k,place]:n.places)for(auto& step:place.edges){++edges;transitions+=step.to.first!=k.first;}
    auto& left=n.junctions[{a,b}];auto& right=n.junctions[{b,c}];
    std::cout<<" supports="<<p.size()<<" sites="<<n.places.size()<<" edges="<<edges<<" crossings="<<transitions
        <<" level="<<left.level<<","<<right.level<<" passes="<<left.passages<<","<<right.passages
        <<" reach="<<n.reachable(start).size()<<" route="<<n.route(start,end).size()<<","<<n.route(end,start).size()<<std::endl;
    CHECK(left.level&&right.level);
    if(walker.join){
        Exploration free(p,walker);CHECK(free.place(a,-5.5,.5));
        for(int dir:{1,-1}){
            for(int step=0;step<44;step++)CHECK(free.move(dir*.25,0));
            CHECK(free.surface()==(dir==1?c:a));
        }
    }
    return transitions&&left.passages&&right.passages&&!n.route(start,end).empty()&&!n.route(end,start).empty();
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    Scene scene("test",{});
    MainWindow w(scene);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    auto root=argc>1?app.arguments().at(1):temp.filePath("Caso");
    if(argc==1||argc==3)fixture(root);
    CHECK(w.switchProject(root));
    w.findChild<QToolButton*>("tacticalToggle")->click();
    auto v=w.findChild<Viewport*>();
    auto setup=v->tactical->capture();
    measure(scene,*ProjectSettings::fresh().general,{.25,1.75,45,1,std::sqrt(2.),true,true,{}});
    CHECK(!measure(scene,setup.grid,setup.profile));
    v->tactical->run();
    CHECK(QTest::qWaitFor([&]{return w.findChild<QPushButton*>("tacticalRun")->text()=="Regenerar";},30000));
    w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    w.findChild<QPushButton*>("motionDiagnostics")->setChecked(true);
    std::cout<<w.findChild<QLabel*>("motionReport")->text().toStdString()<<std::endl;
    auto align=w.findChild<QPushButton*>("alignJunction");
    CHECK(align->isEnabled());align->click();
    CHECK(QTest::qWaitFor([&]{return w.findChild<QPushButton*>("tacticalRun")->text()=="Regenerar";},30000));
    auto aligned=v->tactical->capture();
    CHECK(aligned.grid.policy==setup.grid.policy&&aligned.grid.minimum==setup.grid.minimum);
    CHECK(measure(scene,aligned.grid,aligned.profile));
    auto disabled=aligned.profile;disabled.join=false;
    CHECK(!measure(scene,aligned.grid,disabled));
    CHECK(w.switchProject({})&&w.switchProject(root));
    auto restored=v->tactical->capture();
    CHECK(restored.grid.x==aligned.grid.x&&restored.grid.z==aligned.grid.z);
    CHECK(measure(scene,restored.grid,restored.profile));
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    CHECK(game->findChild<Viewport*>("gameViewport"));
    auto mode=game->findChild<QPushButton*>("switchMode");CHECK(mode->isEnabled());
    mode->click();
    auto label=game->findChild<QLabel*>("motionGuide");
    CHECK(QTest::qWaitFor([&]{return label->text().contains("destinos");},30000));
    auto message=label->text();std::cout<<message.toStdString()<<std::endl;
    CHECK(message.startsWith("125 "));
    for(auto a:game->findChild<QPushButton*>("gameLayers")->menu()->actions()){
        a->trigger();QTest::qWait(40);CHECK(label->text()==message);
    }
    mode->click();QTest::qWait(100);game->close();
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
