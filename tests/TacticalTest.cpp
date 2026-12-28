#include "editor/MainWindow.h"
#include "scene/Spatial.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    app.setStyleSheet(applicationStyle);
    Scene scene=tacticalDemo();
    validate(scene);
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
