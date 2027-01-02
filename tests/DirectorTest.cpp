#include "editor/Activation.h"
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
    auto sample=zoneDemo();
    auto path=temp.path()+"/Proyecto";
    auto save=[&](QString folder){
        Store::create(folder,"Seguimiento CAM-4");
        Store store;store.open(folder);
        input::Profiles settings;settings.director.minimum=.2;settings[1].smooth=true;settings[1].step=90;store.saveInputs(input::encode(settings));
        store.saveScene({store.project.id,"Patio y pasarela",sample,{},{},3});
    };
    save(path);
    if(qEnvironmentVariableIsSet("EN_CAM4_SAMPLE"))save(qEnvironmentVariable("EN_CAM4_SAMPLE"));
    Store store;store.open(path);
    auto& loaded=store.document(sample.id()).scene;
    auto& items=loaded.entities();
    auto fixed=items[0].id,follow=items[1].id,orbit=items[2].id;
    CHECK(items.size()==9&&items[5].zone->surface==loaded.space.supports[1].id);
    CHECK(items[1].camera->policy->pairs.front().from==fixed);
    auto copy=store.duplicate(loaded.id(),"Copia");
    CHECK(copy.scene.entities()[5].zone->surface==copy.scene.space.supports[1].id);
    CHECK(copy.scene.entities()[5].zone->camera==copy.scene.entities()[2].id);
    CHECK(copy.scene.entities()[1].camera->policy->pairs.front().from==copy.scene.entities()[0].id);
    CHECK(input::decode(store.manifest.json["designerInputs"]).director.minimum==.2);
    for(auto& e:items)if(e.zone){
        CHECK(containsZone(*e.zone,{},0));
        CHECK(!containsZone(*e.zone,{0,10,0},0));
        CHECK(!containsZone(*e.zone,{10,0,10},0));
    }
    GameCamera rig;
    rig.settings.modes[0]=authoredCamera(loaded,items[1]);
    rig.settings.modes[1]=authoredCamera(loaded,items[2],1);
    auto& d=rig.director;
    auto move=[&](V p,double dt=.1){
        rig.player=p;
        d.resolve(rig,loaded,dt);
        rig.advance(loaded,dt,1.5);
        auto view=rig.pose();
        CHECK(rig.player==p);
        return view;
    };
    move({-1,0,0});CHECK(d.current==follow);
    move({0,0,0});CHECK(d.current==fixed&&d.running&&d.blend.kind==4);
    move({.85,0,0});CHECK(d.current==fixed);
    auto last=d.last.values();
    d.priorities[items[4].id]=9;
    CHECK(move({.85,0,0}).values()==last&&d.current==follow&&d.blend.kind==2);
    move({.85,0,0},.4);CHECK(d.opacity>.99);
    move({2,1,0});CHECK(d.current==follow);
    rig.support=loaded.space.supports[1].id;
    // The overlapping circle still has the temporary priority 9 over the ramp's 8.
    move({2,1,0});CHECK(d.current==follow);
    d.priorities.clear();
    move({2,1,0});CHECK(d.current==orbit);
    move({2,1,0},.4);CHECK(d.opacity>.99);
    d.locked=fixed;move({2,1,0});CHECK(d.current==fixed);
    d.forced=orbit;move({2,1,0});CHECK(d.current==fixed);
    rig.settings.inputs.director.allowForce=true;
    move({2,1,0});CHECK(d.current==orbit);d.release();
    rig.support=loaded.space.supports[2].id;
    move({4,2,0});CHECK(d.current==follow);
    move({4,0,0});CHECK(d.current==fixed);
    rig.tactical=true;move({4,2,0});CHECK(d.current==fixed);
    move({-1,0,0});CHECK(d.current==orbit);
    rig.tactical=false;move({-1,0,0});CHECK(d.current==follow);
    rig.tracks[0].targets.front().simulation=1;
    move({-1,0,0});move({-1,0,0});CHECK(d.current==fixed);
    d.restore[0]=true;move({-1,0,0},.5);CHECK(d.current==follow);
    {
        auto testItems=items;
        testItems.resize(4);
        auto& z=*testItems.back().zone;
        z.direction=1;z.trigger=2;z.dwell=.3;z.leave=2;z.duration=.4;
        z.lock=true;
        auto& preset=*testItems.front().camera->policy->entry;
        preset.character=false;preset.camera=true;preset.hold=true;
        Scene testScene(loaded.id(),testItems);
        GameCamera game;
        game.active()=authoredCamera(testScene,testItems[1]);
        auto& dir=game.director;
        auto step=[&](double x,double dt){
            game.player={float(x),0,0};
            dir.resolve(game,testScene,dt);
            game.pose();
            return dir.current;
        };
        CHECK(step(3,0)==follow);
        CHECK(step(0,.5)==follow); // Wrong direction
        CHECK(step(-2,.1)==follow);
        CHECK(step(0,.1)==follow);
        CHECK(step(0,.25)==follow);
        CHECK(step(0,.06)==fixed);
        CHECK(!game.characterAllowed()&&game.inputAllowed()&&dir.locked==fixed);
        CHECK(step(1.35,.1)==fixed&&dir.states[items[3].id].inside);
        dir.release();
        CHECK(step(2,.1)==fixed&&dir.locked.empty());
        CHECK(step(2,.45)==follow);
        game.settings.inputs.director.minimum=1;
        CHECK(step(-2,.01)==follow);
        CHECK(step(0,.4)==follow);
        CHECK(step(0,.7)==fixed);
        dir.enabled[items[3].id]=false;
        dir.release();
        CHECK(step(0,1.1)==follow);
    }
    for(int policy=0;policy<=3;policy++){
        auto testItems=items;
        testItems.resize(4);
        testItems[0].camera->policy->entry->interrupt=policy;
        Scene scene(loaded.id(),testItems);
        GameCamera game;
        game.active()=authoredCamera(scene,testItems[1]);
        auto& dir=game.director;
        game.player={-2,0,0};dir.resolve(game,scene,0);
        game.player={0,0,0};dir.resolve(game,scene,.1);
        game.pose();
        CHECK(dir.current==fixed&&dir.running);
        game.settings.inputs.director.manual=4;
        game.settings.inputs.director.tie=1;
        dir.manual[0]=orbit;
        dir.resolve(game,scene,.1);
        if(policy==1||policy==3)CHECK(dir.current==fixed);
        else CHECK(dir.current==orbit&&dir.running==(policy==0));
        dir.resolve(game,scene,1);
        CHECK(dir.current==(policy==3?fixed:orbit));
    }
    auto original=rig.pose();
    auto other=original;other.restore({1,2,3,40,35,6});
    for(int kind=0;kind<6;kind++)for(int curve=0;curve<5;curve++){
        Blend b;b.kind=kind;b.curve=curve;
        float opacity;
        CHECK(mixPose(original,other,b,1,opacity).values()==other.values());
        CHECK(curveValue(b,0)==0&&curveValue(b,1)==1);
    }
    auto scene=zoneDemo();MainWindow w(scene);w.show();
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
    bool previewed=false;
    QTimer::singleShot(250,&w,[&]{
        auto dialog=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!dialog)return;
        auto tabs=dialog->findChild<QTabWidget*>();
        for(int i=0;i<tabs->count();i++)if(tabs->tabText(i)=="Transición")tabs->setCurrentIndex(i);
        auto box=tabs->currentWidget()->findChild<QComboBox*>();
        box->setCurrentIndex(4);
        for(auto button:tabs->currentWidget()->findChildren<QPushButton*>())if(button->text().startsWith("Previsualizar")){
            QTimer::singleShot(350,&w,[&]{
                auto preview=qobject_cast<QDialog*>(app.activeModalWidget());
                if(!preview)return;
                previewed=preview->findChild<Viewport*>()&&preview->findChild<QSlider*>();
                if(qEnvironmentVariableIsSet("EN_CAM4_CAPTURE"))preview->grab().save("cam4-preview.png");
                preview->accept();
            });
            button->click();break;
        }
        dialog->reject();
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    CHECK(previewed&&editor->gameSettings.inputs.director.blend.kind==0);
    auto v=start();
    auto& live=*v->gameCamera;
    CHECK(live.active().identity==scene.entities()[1].id);
    QTest::keyPress(v,Qt::Key_D);
    bool entered=QTest::qWaitFor([&]{return live.active().identity==scene.entities()[0].id;},4000);
    QTest::keyRelease(v,Qt::Key_D);
    CHECK(entered);
    bool inspected=false;
    QTimer::singleShot(160,&w,[&]{
        auto dialog=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!dialog)return;
        auto log=dialog->findChild<QListWidget*>();
        inspected=log&&log->count()>=6;
        if(qEnvironmentVariableIsSet("EN_CAM4_CAPTURE"))dialog->grab().save("cam4-requests.png");
        dialog->accept();
    });
    button("directorPanel");CHECK(inspected);
    float alpha=live.director.opacity;
    live.director.opacity=1;
    auto dark=v->grabFramebuffer();
    live.director.opacity=alpha;
    CHECK(!dark.isNull()&&dark.pixelColor(dark.width()/2,dark.height()/2).value()<5);
    stop();
    QTimer::singleShot(200,&w,[&]{
        auto dialog=w.findChild<QDialog*>("zoneInspector");if(!dialog)return;
        if(qEnvironmentVariableIsSet("EN_CAM4_CAPTURE"))dialog->grab().save("cam4-zone.png");
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    w.findChild<QAction*>("addZone")->trigger();
    CHECK(scene.entities().size()==10&&scene.entities().back().zone);
    auto zone=scene.entities().back().id;
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Deshacer"){a->trigger();break;}
    CHECK(scene.entities().size()==9);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Rehacer"){a->trigger();break;}
    CHECK(scene.entities().back().id==zone);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
