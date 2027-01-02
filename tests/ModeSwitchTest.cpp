#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)

static void geometry(){
    auto scene=tacticalDemo();
    auto input=prepareCertified(scene,"test",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto grid=generate(frame,input,stop);
    Walker profile{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
    auto net=buildNetwork(input,grid,assess(input,grid,stop),profile,stop);
    auto patio=input[0].owner.surface,ramp=input[1].owner.surface;
    Exploration actor(input,profile);
    CHECK(actor.place(patio,-2.5,-.5));
    auto start=actor.position();
    Network limited;
    for(auto id:{Address{patio,{0,-1}},Address{ramp,{1,0}}})
        limited.places.emplace(id,net.places.at(id));
    CHECK(!actor.entry(limited)); // hole and wrong support
    CHECK(actor.surface()==patio&&actor.position()==start);
    auto id=actor.entry(net);
    CHECK(id&&id->first==patio&&actor.position()==start);
    CHECK(actor.place(ramp,1.82,.41));
    id=actor.entry(net);CHECK(id&&id->first==ramp);
    CHECK(actor.resume(*id,net)&&actor.position()==net.places.at(*id).position);
    CHECK(actor.position()[1]==actor.position()[0]-1);
    CHECK(actor.entry(net)==id);
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);

    geometry();
    auto scene=tacticalDemo();
    MainWindow w(scene);w.resize(1370,830);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));w.activateWindow();
    auto v=w.findChild<Viewport*>();
    w.findChild<QToolButton*>("tacticalToggle")->click();
    v->setView(View::Top);
    auto mode=w.findChild<QPushButton*>("switchMode");
    auto guide=w.findChild<QLabel*>("motionGuide");
    auto grid=w.findChild<QCheckBox*>("tacticalVisible");
    auto confirm=w.findChild<QPushButton*>("motionConfirm");
    auto wait=[&](QString s){
        bool ok=QTest::qWaitFor([&]{return guide->text().contains(s);},15000);
        std::cout<<guide->text().toStdString()<<std::endl;CHECK(ok);
    };
    mode->click();wait("Patio");CHECK(!grid->isVisible());
    CHECK(QTest::qWaitFor([&]{return v->hasFocus();},4000));
    QTest::keyPress(v,Qt::Key_D);QTest::qWait(145);QTest::keyRelease(v,Qt::Key_D);
    mode->click();wait("destinos");
    CHECK(grid->isVisible()&&grid->isChecked());
    auto pt=v->screenRing({{3.5,2,.5}}).front().toPoint();
    CHECK(v->rect().contains(pt));
    QTest::mouseClick(v,Qt::LeftButton,{},pt);
    CHECK(confirm->isEnabled());confirm->click();
    mode->click();CHECK(grid->isVisible());
    wait("Llegaste a Pasarela");
    mode->click();wait("Pasarela · X 3.500   Y 2.000   Z 0.500");
    CHECK(!grid->isVisible());
    mode->click();wait("destinos");mode->click();
    wait("Pasarela · X 3.500   Y 2.000   Z 0.500");
    CHECK(QTest::qWaitFor([&]{return v->hasFocus();},4000));
    QTest::keyPress(v,Qt::Key_A);wait("Rampa");QTest::keyRelease(v,Qt::Key_A);
    mode->click();wait("destinos");mode->click();wait("Rampa · X 2.500   Y 1.500");
    // A valid narrow surface can carry the actor without a tactical center.
    scene.space.supports.resize(1);
    auto& s=scene.space.supports.front();s.cuts.clear();
    s.points={{-.35,0,-2},{.35,0,-2},{.35,0,2},{-.35,0,2}};
    wait("Reinici");
    w.findChild<QPushButton*>("freeReset")->click();wait("Patio");
    mode->click();wait("Seguís en exploración");
    CHECK(!grid->isVisible());
    QTest::keyPress(v,Qt::Key_S);wait("Patio");QTest::keyRelease(v,Qt::Key_S);
    CHECK(guide->text().contains("X 0.000"));
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}