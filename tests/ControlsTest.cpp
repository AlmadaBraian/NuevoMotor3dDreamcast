#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::input;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto scene=cameraDemo();
    auto root=temp.path()+"/Demo";
    auto make=[&](QString path){
        Store::create(path,"Cámaras CAM-2");
        Store s;s.open(path);
        s.saveScene({s.project.id,"Patio y pasarela",scene,{},{},3});
        Profiles example;
        example[1].smooth=true;example[1].step=90;
        s.saveInputs(input::encode(example));
    };
    auto bad=input::encode(Profiles{});
    bad["version"]=2;
    bool invalid=false;
    try{input::decode(bad);}catch(const std::exception&){invalid=true;}
    CHECK(invalid);
    make(root);
    if(qEnvironmentVariableIsSet("EN_CAM2_SAMPLE"))make(qEnvironmentVariable("EN_CAM2_SAMPLE"));
    MainWindow w(scene);w.resize(1400,820);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w)&&w.switchProject(root));
    auto view=w.findChild<Viewport*>();
    auto original=view->camera().values();
    CHECK(view->gameSettings.inputs[1].step==90);
    auto action=[&](QString title){
        for(auto a:w.findChildren<QAction*>())if(a->text()==title){a->trigger();return;}
        throw std::runtime_error(title.toStdString());
    };
    bool conflict=false,reservedKey=false;
    QTimer::singleShot(250,&w,[&]{
        auto d=app.activeModalWidget();
        auto tabs=d->findChild<QTabWidget*>();tabs->setCurrentIndex(2);
        d->findChild<QComboBox*>("movementFrame")->setCurrentIndex(1);
        auto table=d->findChild<QTreeWidget*>("bindings");
        auto choose=[&](Action a){table->setCurrentItem(table->topLevelItem(int(a)));};
        auto add=[&](Qt::Key k){
            QTimer::singleShot(60,d,[k]{QTest::keyClick(qApp->activeModalWidget(),k);});
            d->findChild<QPushButton*>("addInput")->click();
        };
        choose(Left);add(Qt::Key_E);
        conflict=d->findChild<QLabel*>("inputDiagnostic")->text().contains("Conflicto");
        add(Qt::Key_W);
        reservedKey=d->findChild<QLabel*>("inputDiagnostic")->text().contains("reservada");
        d->findChild<QPushButton*>("removeInput")->click();
        add(Qt::Key_B);add(Qt::Key_N);
        choose(Projection);add(Qt::Key_P);
        choose(NextCamera);add(Qt::Key_V);
        if(qEnvironmentVariableIsSet("EN_CAPTURE_CONTROLS"))d->grab().save("controls.png");
        d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    CHECK(conflict&&reservedKey);
    auto& map=view->gameSettings.inputs[0].map;
    CHECK(!map.resolve(Qt::Key_Q)&&map.resolve(Qt::Key_B)==Left&&map.resolve(Qt::Key_N)==Left);
    auto tree=w.findChild<QTreeWidget*>();
    tree->setCurrentItem(tree->topLevelItem(1));
    QTimer::singleShot(250,&w,[&]{
        auto d=app.activeModalWidget();
        d->findChild<QTabWidget*>()->setCurrentIndex(2);
        auto permissions=d->findChild<QTreeWidget*>("cameraPermissions");
        permissions->topLevelItem(Right)->setCheckState(1,Qt::Unchecked);
        if(qEnvironmentVariableIsSet("EN_CAPTURE_CONTROLS"))d->grab().save("permissions.png");
        d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    w.findChild<QPushButton*>("cameraInspector")->click();
    action("Guardar escena");action("Cerrar proyecto");CHECK(w.switchProject(root));
    CHECK(map.resolve(Qt::Key_N)==Left&&map.resolve(Qt::Key_B)==Left);
    CHECK(view->gameSettings.frame==DirectionFrame::Camera);
    CHECK(!(scene.entities()[1].camera->access[0]&(1<<Right)));
    CHECK(scene.entities()[1].camera->access[1]==-1);
    auto snapshot=[&]{
        QFile f(root+"/project.json");CHECK(f.open(QIODevice::ReadOnly));return f.readAll();
    };
    auto before=snapshot();
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto gv=game->findChild<Viewport*>("gameViewport");
    game->activateWindow();gv->setFocus();
    CHECK(QTest::qWaitFor([&]{return gv->hasFocus();},4000));
    auto& rig=*gv->gameCamera;
    auto yaw=[&]{return rig.active().yaw;};
    auto hold=[&](Qt::Key k){
        QTest::keyPress(gv,k);QTest::qWait(190);QTest::keyRelease(gv,k);
    };
    bool helpChecked=false;
    QTimer::singleShot(150,game,[&]{
        auto dialog=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!dialog)return;
        auto entries=dialog->findChild<QTreeWidget*>("effectiveInputs");
        helpChecked=entries&&dialog->isEnabled()&&entries->topLevelItem(Right)->text(2)=="Bloqueada"&&
            entries->topLevelItem(Left)->text(1).contains("B");
        dialog->accept();
    });
    game->findChild<QPushButton*>("activeControls")->click();
    CHECK(helpChecked&&QTest::qWaitFor([&]{return gv->hasFocus();},4000));
    auto pos=rig.player;
    hold(Qt::Key_Q);hold(Qt::Key_E);CHECK(yaw()==0);
    hold(Qt::Key_B);CHECK(yaw()>0);
    auto angle=yaw();hold(Qt::Key_N);CHECK(yaw()>angle);
    angle=yaw();QTest::keyClick(gv,Qt::Key_Z);CHECK(std::abs(yaw()-angle-45)<.001);
    QTest::keyClick(gv,Qt::Key_X);CHECK(std::abs(yaw()-angle)<.001);
    hold(Qt::Key_I);CHECK(!rig.active().focus.isNull()&&pos==rig.player);
    QTest::keyClick(gv,Qt::Key_C);CHECK(rig.active().focus.isNull());
    auto& c=rig.settings.inputs[0];
    c.recovery=2;c.delay=.25;
    hold(Qt::Key_J);CHECK(!rig.active().focus.isNull());
    CHECK(QTest::qWaitFor([&]{return rig.active().focus.isNull();},3000));
    c.recovery=0;
    c.invertX=true;hold(Qt::Key_B);CHECK(yaw()<angle);angle=yaw();c.invertX=false;
    QTest::keyClick(gv,Qt::Key_Plus);CHECK(rig.active().distance<8);
    QTest::keyClick(gv,Qt::Key_P);CHECK(rig.active().vertical>0);
    QTest::keyClick(gv,Qt::Key_P);CHECK(rig.active().vertical==0);
    rig.restricted=1<<StepLeft;
    QTest::keyClick(gv,Qt::Key_Z);CHECK(std::abs(yaw()-angle)<.001);rig.restricted=0;
    CHECK(rig.player==pos);
    game->findChild<QPushButton*>("switchMode")->click();
    CHECK(QTest::qWaitFor([&]{return rig.tactical;},18000));
    pos=rig.player;angle=yaw();
    QTest::keyClick(gv,Qt::Key_Z);CHECK(yaw()==angle);
    CHECK(QTest::qWaitFor([&]{return yaw()>angle&&yaw()<angle+90;},1000));
    CHECK(QTest::qWaitFor([&]{return std::abs(yaw()-angle-90)<.01;},4000));
    auto span=rig.active().vertical;QTest::keyClick(gv,Qt::Key_Plus);CHECK(rig.active().vertical<span);
    hold(Qt::Key_E);CHECK(yaw()<angle+90&&rig.player==pos);
    game->findChild<QPushButton*>("switchMode")->click();CHECK(!rig.tactical);
    QTest::keyClick(gv,Qt::Key_V);CHECK(rig.active().identity==scene.entities()[2].id);
    game->close();QTest::qWait(100);
    CHECK(before==snapshot()&&view->camera().values()==original);
    std::cout<<"PASS controls, permissions, input conflicts, isolation, both modes"<<std::endl;
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
