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
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(int argc,char** argv)try{
    GameCamera rig;
    rig.settings.frame=DirectionFrame::Camera;
    rig.active().yaw=90;
    CHECK(std::abs(rig.direction(0,-1,0).x()+1)<1e-6);
    rig.settings.hold=true;
    rig.active().yaw=0;
    CHECK(std::abs(rig.direction(0,-1,0).x()+1)<1e-6);
    rig.direction(0,0,0);
    CHECK(rig.direction(0,-1,0).y()==-1);
    rig.settings.frame=DirectionFrame::Character;
    rig.basis.reset();
    CHECK(std::abs(rig.direction(0,-1,90).x()-1)<1e-6);
    CHECK(std::abs(rig.direction(0,-1,-90).x()-1)<1e-6);
    rig.active().style=CameraStyle::Fixed;
    auto fixed=rig.pose();
    rig.player={5,2,3};rig.rotate({20,10});rig.zoom(2);
    CHECK(rig.pose().values()==fixed.values());
    rig.active().fov=70;
    CHECK(rig.pose().projection(1)!=fixed.projection(1));
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto root=temp.path()+"/Proyecto";
    Store::create(root,"Prueba");
    auto files=[&]{
        QMap<QString,QByteArray> bytes;
        QDirIterator it(root,QStringList{"*.json"},QDir::Files,QDirIterator::Subdirectories);
        while(it.hasNext()){
            QFile file(it.next());CHECK(file.open(QIODevice::ReadOnly));
            bytes.insert(file.fileName(),file.readAll());
        }
        return bytes;
    };
    Scene scene("test",{});
    MainWindow w(scene);w.resize(1380,830);w.show();w.activateWindow();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto editor=w.findChild<Viewport*>();
    auto action=[&](QString name){
        for(auto a:w.findChildren<QAction*>())if(a->text()==name)return a;
        throw std::runtime_error(name.toStdString());
    };
    CHECK(w.switchProject(root));
    QTimer::singleShot(0,[]{
        if(auto dlg=qobject_cast<QInputDialog*>(QApplication::activeModalWidget())){
            dlg->setTextValue("Patio");dlg->accept();
        }
    });
    action("Nueva escena")->trigger();action("Superior")->trigger();
    action("Ajuste")->trigger();w.findChild<QDoubleSpinBox*>("interval")->setValue(.5);
    action("Dibujar superficie")->trigger();
    for(Point p:Ring{{-3,0,-2},{3,0,-2},{3,0,2},{-3,0,2}})
        QTest::mouseClick(editor,Qt::LeftButton,{},editor->screenRing({p}).front().toPoint());
    QTest::keyClick(editor,Qt::Key_Return);
    CHECK(scene.space.supports.size()==1&&action("Deshacer")->isEnabled());
    auto original=scene.space.supports.front();
    auto model=std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog));
    editor->registerModel("Vigía",model);
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);
    w.findChild<QDoubleSpinBox*>("characterScale")->setValue(.8);
    w.findChild<QDoubleSpinBox*>("motionSpeed")->setValue(1.25);
    w.findChild<QPushButton*>("switchMode")->click();
    auto character=editor->tactical->character();CHECK(character);
    auto saved=*character;
    auto camera=editor->camera().values();
    auto disk=files();CHECK(disk.size()>=2&&w.windowTitle().contains(" *"));
    auto launch=w.findChild<QPushButton*>("runGame");launch->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto view=game->findChild<Viewport*>("gameViewport");
    auto button=[&](QString name){return game->findChild<QPushButton*>(name);};
    auto actor=[&](){return view->tactical->character();};
    auto mode=[&]{return game->findChild<QLabel*>("motionGuide")->text();};
    CHECK(view&&view!=editor&&actor()&&actor()->id==saved.id&&actor()->instance.id==saved.instance.id);
    CHECK(actor()->local.position==saved.local.position&&actor()->instance.offset.scale[0]==.8f);
    auto layers=button("gameLayers");
    CHECK(layers&&layers->menu()&&button("guardPanel"));
    auto layer=[&](QString name){return layers->menu()->findChild<QAction*>(name);};
    CHECK(layer("visual")->isChecked()&&!layer("supports")->isChecked()&&
          !layer("cuts")->isChecked()&&!layer("diagnostics")->isChecked());
    auto capture=[&](QString name){
        QTest::qWait(100);
        if(qEnvironmentVariableIsSet("EN_CAPTURE_GAME"))CHECK(view->grabFramebuffer().save(name+".png"));
        CHECK(actor());
    };
    capture("F5-geometria");
    layer("visual")->trigger();layer("supports")->trigger();
    CHECK(!view->property("visual").toBool()&&view->property("supports").toBool());
    capture("F5-superficies");
    layer("visual")->trigger();layer("cuts")->trigger();layer("diagnostics")->trigger();
    QTest::qWait(350);capture("F5-todo");
    CHECK(actor()->local.position==saved.local.position);
    layer("cuts")->trigger();layer("diagnostics")->trigger();layer("supports")->trigger();
    game->activateWindow();view->setFocus();
    CHECK(QTest::qWaitFor([&]{return view->hasFocus();},4000));
    if(qEnvironmentVariableIsSet("EN_CAPTURE_GAME")){
        view->grabFramebuffer().save("play-frame.png");
    }
    QTest::keyPress(view,Qt::Key_D);
    CHECK(QTest::qWaitFor([&]{return actor()->local.position[0]>.25;},4000));
    CHECK(view->camera().values()[0]==actor()->local.position[0]);
    CHECK(view->camera().values()[4]==28);
    button("pauseGame")->click();
    auto paused=actor()->local.position;
    QTest::qWait(180);CHECK(actor()->local.position==paused);
    button("pauseGame")->click();QTest::keyRelease(view,Qt::Key_D);
    CHECK(editor->tactical->character()->local.position==saved.local.position);
    button("switchMode")->click();
    CHECK(QTest::qWaitFor([&]{return mode().contains("destinos");},15000));
    CHECK(view->camera().values()[4]==62);
    layer("diagnostics")->trigger();capture("F5-tactica");
    layer("diagnostics")->trigger();view->setFocus();
    QTest::mousePress(view,Qt::RightButton,{},QPoint(120,100));
    QTest::mouseMove(view,QPoint(180,140));
    QTest::mouseRelease(view,Qt::RightButton,{},QPoint(180,140));
    CHECK(view->camera().values()[3]!=0);
    auto point=view->screenRing({{-2.5,0,.5}}).front().toPoint();
    QTest::mouseClick(view,Qt::LeftButton,{},point);
    CHECK(button("motionConfirm")->isEnabled());button("motionConfirm")->click();
    CHECK(QTest::qWaitFor([&]{return actor()->local.position[0]<.2;},4000));
    button("pauseGame")->click();paused=actor()->local.position;QTest::qWait(500);
    CHECK(actor()->local.position==paused);button("pauseGame")->click();
    QTest::qWait(60);CHECK(std::abs(actor()->local.position[0]-paused[0])<.4);
    CHECK(QTest::qWaitFor([&]{return mode().contains("Llegaste");},6000));
    button("switchMode")->click();CHECK(actor()->local.position[0]==-2.5f);
    CHECK(view->camera().values()[3]==0&&view->camera().values()[0]==-2.5f);
    QTest::keyClick(view,Qt::Key_Escape);
    CHECK(game->findChild<QLabel*>("gameState")->text().contains("PAUSA"));
    button("restartGame")->click();
    CHECK(actor()&&actor()->local.position==saved.local.position&&actor()->id==saved.id);
    button("stopGame")->click();
    CHECK(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},2000));
    CHECK(editor->tactical->character()->local.position==saved.local.position);
    CHECK(editor->camera().values()==camera);
    CHECK(w.windowTitle().contains(" *")&&files()==disk);
    w.activateWindow();editor->setFocus();
    CHECK(QTest::qWaitFor([&]{return w.isActiveWindow();},4000));
    QTimer::singleShot(0,&w,[&]{
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if(!dialog)return;
        dialog->findChild<QComboBox*>("freeStyle")->setCurrentIndex(0);
        dialog->accept();
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    CHECK(editor->gameSettings.modes[0].style==CameraStyle::Fixed);
    QTest::keyClick(editor,Qt::Key_F5);
    CHECK(QTest::qWaitFor([&]{return w.findChild<QDialog*>("playtest")!=nullptr;},3000));
    auto second=w.findChild<QDialog*>("playtest");CHECK(second);
    CHECK(second->findChild<Viewport*>()->tactical->character()->local.position==saved.local.position);
    CHECK(second->findChild<Viewport*>()->gameCamera->active().style==CameraStyle::Fixed);
    second->findChild<QPushButton*>("switchMode")->click();
    second->findChild<QPushButton*>("restartGame")->click();
    CHECK(second->findChild<Viewport*>()->tactical->character()->local.position==saved.local.position);
    second->close();
    CHECK(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},2000));
    CHECK(files()==disk);
    CHECK(scene.space.supports.size()==1&&scene.space.supports.front().points==original.points);
    CHECK(scene.space.supports.front().id==original.id&&scene.entities().empty());
    CHECK(action("Deshacer")->isEnabled());action("Deshacer")->trigger();
    CHECK(scene.space.supports.empty());action("Rehacer")->trigger();
    CHECK(scene.space.supports.front().points==original.points);
    {
        Entity floor{"floor","Piso",{},sample::cube,{{0,-.1f,0},{},{6,.2f,4}}};
        Scene demo("layers",{floor});
        demo.space.supports={original};
        demo.space.supports.front().cuts.push_back({"blocked",false,{{1,0,-1},{2,0,-1},{2,0,1},{1,0,1}}});
        MainWindow sampleWindow(demo);sampleWindow.resize(1380,830);sampleWindow.show();
        CHECK(QTest::qWaitForWindowExposed(&sampleWindow));
        sampleWindow.findChild<QPushButton*>("runGame")->click();
        auto play=sampleWindow.findChild<QDialog*>("playtest");CHECK(play&&QTest::qWaitForWindowExposed(play));
        auto v=play->findChild<Viewport*>("gameViewport");
        auto b=play->findChild<QPushButton*>("gameLayers");
        auto menu=b->menu();auto toggle=[&](QString key){menu->findChild<QAction*>(key)->trigger();};
        auto picture=[&](QString name){
            QTest::qWait(120);auto image=v->grabFramebuffer();
            if(qEnvironmentVariableIsSet("EN_CAPTURE_GAME"))CHECK(image.save("Capas-"+name+".png"));
            return image;
        };
        auto visual=picture("Geometria");toggle("supports");auto both=picture("Ambas");CHECK(visual!=both);
        toggle("visual");auto surface=picture("Superficies");CHECK(surface!=both);
        toggle("cuts");CHECK(surface!=picture("Restricciones"));
        toggle("diagnostics");QTest::qWait(500);picture("Cuadricula");
        if(qEnvironmentVariableIsSet("EN_CAPTURE_GAME")){
            menu->popup(b->mapToGlobal(QPoint(0,b->height())));QTest::qWait(120);
            CHECK(menu->grab().save("Capas-Menu.png"));menu->close();
            CHECK(play->grab().save("Capas-Barra.png"));
        }
        CHECK(demo.space.supports.front().cuts.size()==1&&demo.entities().size()==1);
        play->close();
    }
    std::cout<<"PASS unsaved drawing, actor, free/tactical pause, restart, stop, undo/redo"<<std::endl;
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
