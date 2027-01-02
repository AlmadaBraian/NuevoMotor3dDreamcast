#include "editor/MainWindow.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir settingsDir;
    if(!settingsDir.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,settingsDir.path());
    app.setStyleSheet(applicationStyle);

    auto scene=tacticalDemo();
    Walker w{.25,1.75,45,1,1.414,true,true,{}};
    auto prep=prepareCertified(scene,"test",{1,1});
    auto patio=prep[0].owner.surface,bridge=prep[2].owner.surface;
    Exploration p(prep,w);
    CHECK(p.place(patio,0,.5));
    for(int i=1;i<=32;++i){
        CHECK(p.move(.125,0));
        CHECK(p.position()[0]==i*.125);
        CHECK(p.position()[1]==std::clamp(i*.125-1,0.,2.));
    }
    CHECK(p.surface()==bridge);
    for(int i=0;i<32;++i)CHECK(p.move(-.125,0));
    CHECK(p.surface()==patio&&p.position()[1]==0);
    CHECK(p.move(.01723,.01234)&&p.position()[0]==.01723);
    CHECK(!p.move(50,0));
    CHECK(p.place(patio,-2.5,-.5)&&!p.move(2,0));
    CHECK(!p.place(patio,-1.5,-.5));
    CHECK(p.place(patio,-.6,-1.5)&&!p.move(1.2,0));
    CHECK(p.place(patio,0,.8)&&!p.move(1.2,0));
    w.slope=44;
    Exploration steep(prep,w);CHECK(steep.place(patio,0,0)&&!steep.move(1.3,0));
    w.slope=45;w.join=false;
    Exploration isolated(prep,w);CHECK(isolated.place(patio,0,0)&&!isolated.move(1.3,0));
    w.join=true;
    for(double clearance:{1.,3.}){
        auto copy=scene;
        auto& upper=copy.space.supports.back();
        upper.points={{-1,clearance,-1},{1,clearance,-1},{1,clearance,1},{-1,clearance,1}};
        Exploration stacked(prepareCertified(copy,"test",{1,1}),w);
        CHECK(stacked.place(patio,0,.5)==(clearance>1.75));
        CHECK(stacked.place(bridge,0,.5));
        CHECK(!stacked.move(-1.5,0)&&stacked.surface()==bridge);
    }
    for(bool gap:{true,false}){
        auto copy=scene;
        for(auto& v:copy.space.supports[1].points)v[gap?0:1]+=.001;
        Exploration broken(prepareCertified(copy,"test",{1,1}),w);
        CHECK(broken.place(patio,0,0)&&!broken.move(1.3,0));
    }
    std::cout<<"PASS continuous footprint, heights, seams, restrictions and profile"<<std::endl;
    MainWindow window(scene);window.resize(1340,810);window.show();
    CHECK(QTest::qWaitForWindowExposed(&window));
    window.findChild<QToolButton*>("tacticalToggle")->click();
    auto v=window.findChild<Viewport*>();
    auto mode=window.findChild<QCheckBox*>("freeMode");
    auto guide=window.findChild<QLabel*>("motionGuide");
    window.activateWindow();mode->click();v->setFocus();
    CHECK(QTest::qWaitFor([&]{return v->hasFocus();},4000));
    auto travel=[&](Qt::Key key,QString goal){
        QTest::keyPress(v,key);
        bool ok=QTest::qWaitFor([&]{return guide->text().contains(goal);},9000);
        QTest::keyRelease(v,key);
        std::cout<<guide->text().toStdString()<<std::endl;
        CHECK(ok);
    };
    travel(Qt::Key_D,"Pasarela");
    travel(Qt::Key_Left,"Patio");
    window.findChild<QDoubleSpinBox*>("motionSlope")->setValue(40);
    window.findChild<QPushButton*>("applyProfile")->click();
    travel(Qt::Key_D,"incompatible");
    CHECK(guide->text().contains("Patio"));
    scene.space.supports[0].name="Cambio";
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("Reinici");},1200));
    window.findChild<QPushButton*>("freeReset")->click();
    CHECK(guide->text().contains("Cambio"));
    QTest::keyClick(v,Qt::Key_Escape);CHECK(!mode->isChecked());
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
