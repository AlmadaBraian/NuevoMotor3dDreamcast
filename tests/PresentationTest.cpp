#include "editor/Guard.h"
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
    auto sample=interiorDemo();
    auto& lib=sample.shows;
    CHECK(lib.paths.size()==2&&lib.contexts.size()==5&&lib.effects.size()==4);
    auto save=[&](QString path){
        Store::create(path,"CAM-6 · Salas y pasillo");
        Store store;store.open(path);
        input::Profiles settings;settings.director.minimum=.2;settings[1].smooth=true;settings[1].step=90;store.saveInputs(input::encode(settings));
        store.saveScene({store.project.id,"Presentaciones",sample,{},{},3});
    };
    if(qEnvironmentVariableIsSet("EN_CAM6_SAMPLE"))save(qEnvironmentVariable("EN_CAM6_SAMPLE"));
    auto path=temp.path()+"/Proyecto";save(path);
    Store store;store.open(path);
    auto& s=store.document(sample.id()).scene;
    CHECK(s.shows.paths.at(0).id==lib.paths[0].id&&s.shows.effects[3].lens==6);
    auto copy=store.duplicate(s.id(),"Copia");auto& c=copy.scene;
    CHECK(c.shows.contexts.at(0).shots[0].camera==c.entities()[0].id);
    CHECK(c.entities()[1].camera->travel.path==c.shows.paths[0].id);
    CHECK(c.shows.paths[0].id!=lib.paths[0].id&&c.shows.contexts[0].shots[1].path==c.shows.paths[0].id);
    Rail rail;CHECK(!rail.load({}, {}, {}));
    auto p=lib.paths[1];p.ease=0;p.points.front().pause=0;p.points.back().pause=0;
    CHECK(rail.load(p,{},{}));CHECK(std::abs(rail.sample(3).x+1.45)<.001);
    p.closed=1;p.reverse=1;p.speed=1;CHECK(rail.load(p,{},{}));
    CHECK(rail.sign==-1&&rail.sample(rail.total).x==p.points.front().x);
    GameCamera rig;rig.active()=authoredCamera(s,s.entities()[1]);
    auto& pb=rig.playback;rig.director.resolve(rig,s,0);pb.tick(rig,s,0);
    auto player=rig.player;auto base=rig.pose();auto angle=rig.direction(1,0,0);
    auto b=s.entities()[1].camera->travel;
    b.blocked=1;CHECK(pb.start(lib.paths[0],b,player));pb.tick(rig,s,.5);
    CHECK(pb.frame(base).values()!=base.values());pb.blocked(true);
    auto t=pb.rail->time;pb.tick(rig,s,.5);CHECK(pb.rail->time==t);
    pb.rail->binding.blocked=2;pb.blocked(true);CHECK(!pb.rail);
    for(auto e:lib.effects){
        pb.play(e,rig.active().identity,0);pb.tick(rig,s,.23);
        CHECK(pb.effectsOn(base).view()!=base.view()||pb.effectsOn(base).projection(1)!=base.projection(1));
        CHECK(rig.direction(1,0,0)==angle);
        pb.reduction=0;pb.tick(rig,s,.01);CHECK(pb.effectsOn(base).view()==base.view());
        pb.reduction=1;pb.pulses.clear();pb.tick(rig,s,.02);
        CHECK(pb.effectsOn(base).view()==base.view()&&pb.effectsOn(base).projection(1)==base.projection(1));
    }
    pb.play(lib.effects[0],pb.owner,0);pb.play(lib.effects[1],pb.owner,0);
    CHECK(pb.pulses.size()==2);pb.play(lib.effects[2],pb.owner,4);CHECK(pb.pulses.size()==2);
    pb.pulses.clear();
    auto run=lib.contexts[1];run.controls=2;
    pb.launch(lib.contexts[0],rig);pb.launch(run,rig);
    rig.director.resolve(rig,s,1);pb.tick(rig,s,.05);
    CHECK(pb.selected==run.id&&!rig.characterAllowed()&&!rig.inputAllowed());
    pb.finish(run.id,rig,true);CHECK(pb.requests.count(run.id));
    pb.missing=true;pb.tick(rig,s,.1);CHECK(!pb.requests.count(run.id));
    pb.missing=false;rig.director.resolve(rig,s,1);pb.tick(rig,s,.1);
    pb.finish(lib.contexts[0].id,rig,true);CHECK(pb.requests.empty()&&rig.player==player);
    MainWindow w(sample);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    auto editor=w.findChild<Viewport*>();
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("freeMode")->setChecked(true);
    editor->registerModel("Vigía",std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog)));
    w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);frameTacticalDemo(*editor);
    QString error;
    QTimer::singleShot(400,&w,[&]{
        auto d=qobject_cast<QDialog*>(app.activeModalWidget());if(!d)return;
        try{
            auto nav=d->findChild<QListWidget*>("cameraNavigation");
            auto tabs=d->findChild<QTabWidget*>();
            for(QString name:QStringList{"Cámaras contextuales","Efectos","Recorridos"}){
                auto list=nav->findItems(name,Qt::MatchStartsWith);CHECK(!list.isEmpty());
                nav->setCurrentItem(list.first());nav->itemActivated(list.first());
                auto page=tabs->currentWidget();CHECK(tabs->tabText(tabs->currentIndex())==name);
                auto press=[&](QString key){
                    for(auto b:page->findChildren<QPushButton*>())if(b->text()==key&&b->isVisible()){b->click();return true;}
                    return false;
                };
                CHECK(press("Previsualizar"));QTest::qWait(300);
                if(qEnvironmentVariableIsSet("EN_CAM6_CAPTURE"))d->grab().save("cam6-"+name.left(3)+".png");
                CHECK(press("Detener vista previa"));
                if(name=="Recorridos"){CHECK(press("Duplicar"));QTest::qWait(100);}
            }
            d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        }catch(const std::exception& e){error=e.what();d->reject();}
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    if(!error.isEmpty())throw std::runtime_error(error.toStdString());
    CHECK(sample.shows.paths.size()==3);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Deshacer"){a->trigger();break;}
    CHECK(sample.shows.paths.size()==2);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Rehacer"){a->trigger();break;}
    CHECK(sample.shows.paths.size()==3);
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto view=game->findChild<Viewport*>("gameViewport");CHECK(view);
    auto initial=view->gameCamera->player;
    auto before=view->camera().values();
    QTimer::singleShot(200,&w,[&]{
        auto panel=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!panel)return;
        for(auto b:panel->findChildren<QPushButton*>())if(b->text()=="Iniciar recorrido")b->click();
        panel->accept();
    });
    game->findChild<QPushButton*>("showPanel")->click();
    game->activateWindow();view->setFocus();
    CHECK(QTest::qWaitFor([&]{return view->gameCamera->playback.rail&&view->gameCamera->playback.rail->time>0;},4000));
    CHECK(QTest::qWaitFor([&]{return view->camera().values()!=before&&!view->guard.invalid;},4000));
    auto actual=view->camera().values();
    CHECK(QTest::qWaitFor([&]{return view->camera().values()!=actual&&!view->guard.invalid;},4000));
    if(qEnvironmentVariableIsSet("EN_CAM6_CAPTURE"))view->grabFramebuffer().save("cam6-F5.png");
    CHECK(view->gameCamera->player==initial);game->findChild<QPushButton*>("stopGame")->click();
    CHECK(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},3000));
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
