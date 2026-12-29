#include "editor/Tracking.h"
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
    using V=QVector3D;
    auto sample=advancedCameraDemo();
    auto path=temp.path()+"/Proyecto";
    auto save=[&](QString folder){
        Store::create(folder,"Seguimiento CAM-3");
        Store store;store.open(folder);
        store.saveScene({store.project.id,"Patio y pasarela",sample,{},{},3});
    };
    save(path);
    if(qEnvironmentVariableIsSet("EN_CAM3_SAMPLE"))save(qEnvironmentVariable("EN_CAM3_SAMPLE"));
    Store store;store.open(path);
    auto& loaded=store.document(sample.id()).scene;
    CHECK(loaded.entities()[1].camera->tracking->behind==1);
    CHECK(loaded.entities()[2].camera->tracking->group.at(0).point[1]==1);
    auto run=[&](int fps){
        GameCamera r;
        auto& settings=r.active().tracking.emplace();
        settings.delay=.13;settings.lead=.08;settings.turn=1;
        r.advance(sample,0,1);
        for(int i=1;i<=fps;i++){
            r.player=V(3,1,2)*(float(i)/fps);
            r.active().yaw=90;
            r.advance(sample,1./fps,1);
        }
        CHECK(r.tracks[0].focus.y()>.5&&r.tracks[0].focus.y()<1);
        CHECK(r.viewYaw()==90);
        return r.tracks[0].focus;
    };
    auto high=run(120);
    for(int fps:{30,60}){
        double error=(run(fps)-high).length();
        std::cout<<"FPS "<<fps<<" vs 120: "<<error<<" m"<<std::endl;
        CHECK(error<.12);
    }
    for(int shape:{1,2,3,4}){
        GameCamera r;r.active().height=0;
        auto& t=r.active().tracking.emplace();t.shape=shape;t.units=1;
        r.advance(sample,0,1);
        r.player.setX(.05);r.advance(sample,.01,1);CHECK(r.tracks[0].focus.isNull());
        r.player.setX(2);r.advance(sample,.01,1);CHECK(r.tracks[0].focus.x()>1.5);
        r.player.setY(14);r.advance(sample,.01,1);CHECK(r.tracks[0].focus.y()==14);
    }
    {
        GameCamera axes;
        auto& a=axes.active().tracking.emplace();
        a.x=2;a.y=0;a.z=1;a.warp=4;
        axes.advance(sample,0,1);
        axes.player={1,1,1};axes.advance(sample,.05,1);
        auto& focus=axes.tracks[0].focus;
        CHECK(focus.x()==0&&focus.y()==1&&focus.z()>0&&focus.z()<1);
        axes.player={8,9,11};axes.advance(sample,.05,1);
        CHECK(focus==V(0,9,11));
        a.x=0;a.jump=1;a.gap=2;
        axes.player={8,9,20};axes.advance(sample,.05,1);
        CHECK(focus.z()<20&&(focus-axes.player).length()<=2.001);
    }
    {
        GameCamera group;
        group.active().farPlane=300;
        auto& a=group.active().tracking.emplace();
        a.limit=10;a.weight=1;
        a.group.push_back({"",{1,0,0},3,.1,9,false});
        a.group.push_back({"",{60,0,0},10,.1,0,false});
        group.advance(sample,0,1);
        CHECK(group.tracks[0].focus.x()==.75&&group.tracks[0].status.contains("Secundario"));
    }
    GameCamera r;auto& p=r.active();p.nearPlane=.05;p.farPlane=300;
    auto& t=p.tracking.emplace();t.x=t.y=t.z=0;
    t.group.push_back({"",{20,3,0},1,1,3,true});
    r.advance(sample,0,1);auto& s=r.tracks[0];
    CHECK(s.zoom>p.distance&&s.focus.x()==10);
    p.vertical=10;r.advance(sample,.1,1);CHECK(s.zoom>20);
    s.targets[1].simulation=2;r.advance(sample,.1,1);CHECK(s.focus.x()==10);
    t.loss=2;t.recover=1;s.targets[1].simulation=1;r.advance(sample,.1,1);
    CHECK(s.focus.x()==0);
    s.targets[1].simulation=0;r.advance(sample,.1,1);CHECK(s.focus.x()==0);
    r.advance(sample,.2,1);CHECK(s.focus.x()==10);
    s.targets[1].simulation=4;r.advance(sample,.1,1);CHECK(s.status.contains("inválida"));
    t.loss=3;t.wait=0;t.substitute=sample.entities()[0].id;
    r.advance(sample,.1,1);CHECK(s.status.contains("explícito"));
    s.targets[1].simulation=3;s.targets[0].simulation=3;
    auto before=s.focus;r.advance(sample,.1,1);CHECK(s.focus==before&&s.status.contains("congelado"));
    auto scene=advancedCameraDemo();MainWindow w(scene);w.show();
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

    CHECK(v->gameCamera->tracks[0].ready);
    QTimer::singleShot(150,&w,[&]{
        if(auto dialog=qobject_cast<QDialog*>(app.activeModalWidget())){
            dialog->findChild<QComboBox*>()->setCurrentIndex(1);dialog->accept();
        }
    });
    button("simulateTargets");
    CHECK(QTest::qWaitFor([&]{return v->gameCamera->tracks[0].status.contains("sin recuperar");},3000));
    button("switchMode");
    CHECK(QTest::qWaitFor([&]{return v->gameCamera->tracks[1].ready;},18000));
    CHECK(v->gameCamera->tracks[1].targets.size()==2);
    stop();
    w.findChild<QAction*>("addCamera")->trigger();
    bool inspected=false;
    QTimer::singleShot(200,&w,[&]{
        auto dialog=w.findChild<QDialog*>("cameraDialog");
        if(!dialog)return;
        auto preview=dialog->findChild<Viewport*>("cameraPreview");
        dialog->findChild<QComboBox*>("framingPreset")->setCurrentIndex(3);
        auto tab=dialog->findChild<QTabWidget*>();
        for(int i=0;i<tab->count();i++)if(tab->tabText(i)=="Seguimiento")tab->setCurrentIndex(i);
        dialog->findChild<QComboBox*>("tracking_shape")->setCurrentIndex(3);
        auto sections=tab->currentWidget()->findChild<QTabWidget*>();
        sections->setCurrentIndex(3);
        auto click=[&](QString prefix){
            for(auto b:sections->findChildren<QPushButton*>())if(b->text().startsWith(prefix)){
                b->click();return true;
            }
            return false;
        };
        bool group=click("Agregar")&&click("Agregar")&&click("Quitar");
        sections->setCurrentIndex(1);
        auto focus=preview->camera().values();
        for(auto b:dialog->findChildren<QCheckBox*>())if(b->text().startsWith("Simular recorrido"))b->click();
        QTest::qWait(550);
        if(qEnvironmentVariableIsSet("EN_CAM3_CAPTURE"))dialog->grab().save("tracking-inspector.png");
        auto image=preview->grab().toImage();
        int soft=0,hard=0;
        for(int y=0;y<image.height();++y)for(int x=0;x<image.width();++x){
            auto color=image.pixelColor(x,y);
            soft+=color==QColor("#43ffdf");
            hard+=color==QColor("#ffb449");
        }
        std::cout<<"Zone pixels "<<soft<<" "<<hard<<std::endl;
        inspected=soft>10&&hard>10&&group&&focus[5]<4&&std::abs(focus[3])==180&&preview->camera().values()!=focus;
        dialog->accept();
    });
    w.findChild<QPushButton*>("cameraInspector")->click();
    CHECK(inspected&&scene.entities().back().camera->tracking->group.size()==1);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
