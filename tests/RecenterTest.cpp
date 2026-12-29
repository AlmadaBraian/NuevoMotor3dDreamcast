#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include "import/Gltf.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::to_string(__LINE__)+" "+#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto scene=cameraDemo();MainWindow w(scene);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto editor=w.findChild<Viewport*>();
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("freeMode")->setChecked(true);
    editor->gameSettings.inputs[1].step=90;editor->gameSettings.inputs[1].smooth=true;
    editor->registerModel("Vigía",std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog)));
    w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);
    frameTacticalDemo(*editor);
    auto initial=editor->camera().values();
    auto start=[&]{
        w.activateWindow();editor->setFocus();
        CHECK(QTest::qWaitFor([&]{return w.isActiveWindow();},4000));
        QTest::keyClick(editor,Qt::Key_F5);
        CHECK(QTest::qWaitFor([&]{return w.findChild<QDialog*>("playtest")!=nullptr;},4000));
        auto game=w.findChild<QDialog*>("playtest");
        CHECK(game&&QTest::qWaitForWindowExposed(game));
        auto view=game->findChild<Viewport*>("gameViewport");
        game->activateWindow();view->setFocus();
        CHECK(QTest::qWaitFor([&]{return view->hasFocus();},4000));
        return view;
    };
    auto button=[&](QString key){w.findChild<QDialog*>("playtest")->findChild<QPushButton*>(key)->click();};
    auto stop=[&]{
        button("stopGame");CHECK(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},3000));
        CHECK(editor->camera().values()==initial);
    };
    auto v=start();
    auto hold=[&](Qt::Key k,int ms=190){
        QTest::keyPress(v,k);QTest::qWait(ms);QTest::keyRelease(v,k);
    };
    auto pan=[&]{
        auto p=v->gameCamera->player;
        hold(Qt::Key_J);
        CHECK(p==v->gameCamera->player&&!v->gameCamera->active().focus.isNull());
    };
    auto centered=[&]{return v->gameCamera->active().focus.isNull();};
    auto pos=[&]{return v->gameCamera->player;};
    auto origin=pos();
    CHECK(v->gameCamera->settings.inputs[0].recovery==0);
    pan();hold(Qt::Key_D);CHECK(pos()!=origin&&!centered());
    std::cout<<"Manual: J then D keeps offset"<<std::endl;
    stop();
    QTimer::singleShot(150,&w,[&]{
        auto d=app.activeModalWidget();
        d->findChild<QTabWidget*>()->setCurrentIndex(2);
        auto mode=d->findChild<QComboBox*>("bindingMode");
        auto recovery=d->findChild<QComboBox*>("recovery");
        for(int i:{0,1}){
            mode->setCurrentIndex(i);
            recovery->setCurrentText("Al mover al personaje");
            d->findChild<QCheckBox*>("keepZoom")->setChecked(!i);
        }
        mode->setCurrentIndex(0);
        d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    v=start();
    CHECK(v->gameCamera->settings.inputs[0].recovery==3&&v->gameCamera->settings.inputs[1].recovery==3);
    QTest::keyClick(v,Qt::Key_Plus);
    auto zoom=v->gameCamera->active().distance;CHECK(zoom<8);
    pan();QTest::qWait(330);CHECK(!centered());
    hold(Qt::Key_D);CHECK(pos()!=origin&&QTest::qWaitFor(centered,1000));
    CHECK(v->gameCamera->active().distance==zoom);
    CHECK(std::abs(v->camera().values()[0]-pos().x())<.001);
    std::cout<<"On movement: J then D restores focus and keeps zoom"<<std::endl;
    button("restartGame");QTest::qWait(150);
    hold(Qt::Key_A,1800);auto wall=pos();
    pan();hold(Qt::Key_A);CHECK(wall==pos()&&!centered());
    hold(Qt::Key_D);CHECK(wall!=pos()&&QTest::qWaitFor(centered,1000));
    std::cout<<"Blocked travel does not recenter"<<std::endl;
    button("restartGame");QTest::qWait(150);
    button("switchMode");CHECK(QTest::qWaitFor([&]{return v->gameCamera->tactical;},18000));
    auto span=v->gameCamera->active().vertical;
    QTest::keyClick(v,Qt::Key_Plus);CHECK(v->gameCamera->active().vertical<span);
    pan();auto landing=pos();
    QTest::mouseClick(v,Qt::LeftButton,{},v->screenRing({{3.5,2,.5}}).front().toPoint());
    CHECK(landing==pos()&&!centered());
    button("motionConfirm");
    CHECK(QTest::qWaitFor([&]{return pos()!=landing&&centered();},4000));
    CHECK(v->gameCamera->active().vertical==span);
    std::cout<<"Tactical: route preview keeps offset, travel resets focus and zoom"<<std::endl;
    button("restartGame");QTest::qWait(200);
    origin=pos();
    QTest::keyPress(v,Qt::Key_J);QTest::qWait(170);
    hold(Qt::Key_D);QTest::qWait(100);
    CHECK(pos()!=origin&&!centered());
    QTest::keyRelease(v,Qt::Key_J);
    CHECK(QTest::qWaitFor(centered,1000));
    std::cout<<"Movement during J recovered on release"<<std::endl;
    auto& policy=v->gameCamera->settings.inputs[0];
    policy.recovery=1;
    pan();CHECK(QTest::qWaitFor(centered,1000));
    policy.recovery=3;
    v->gameCamera->restricted=1<<input::Center;
    pan();origin=pos();hold(Qt::Key_D);
    CHECK(pos()!=origin&&!centered());
    v->gameCamera->restricted=0;QTest::qWait(100);CHECK(!centered());
    bool active=false;
    QTimer::singleShot(120,&w,[&]{
        auto dialog=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!dialog)return;
        auto hint=dialog->findChild<QLabel*>("activeRecovery");
        active=hint&&hint->text().contains("Al mover al personaje");
        dialog->accept();
    });
    button("activeControls");CHECK(active);
    stop();return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
