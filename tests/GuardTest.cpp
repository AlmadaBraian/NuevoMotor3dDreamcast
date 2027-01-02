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
    using V=QVector3D;
    auto sample=interiorDemo();
    auto path=temp.path()+"/Proyecto";
    auto save=[&](QString folder){
        Store::create(folder,"Salas y pasillo CAM-5");
        Store store;store.open(folder);
        input::Profiles settings;settings.director.minimum=.2;settings[1].smooth=true;settings[1].step=90;store.saveInputs(input::encode(settings));
        store.saveScene({store.project.id,"Dos salas y pasillo en rampa",sample,{},{},3});
    };
    save(path);
    if(qEnvironmentVariableIsSet("EN_CAM5_SAMPLE"))save(qEnvironmentVariable("EN_CAM5_SAMPLE"));
    Store store;store.open(path);
    auto& loaded=store.document(sample.id()).scene;
    auto& items=loaded.entities();
    CHECK(items.size()>20&&items[1].camera->limits);
    auto& rules=*items[1].camera->limits;
    CHECK(rules[0].collision&&rules[1].group==1);
    auto copy=store.duplicate(sample.id(),"Duplicada");
    auto& dup=copy.scene.entities();
    CHECK(dup[1].camera->limits->at(1).objects[0].id==dup[9].id);
    Geometry geo;
    Entity wall;
    wall.id="99999999-aaaa-4222-8111-bbbbbbbbbbbb";
    wall.mesh=sample::cube;wall.name="Pared";
    wall.local.position={0,1,3};wall.local.scale={6,4,.1f};
    Scene room(sample.id(),{wall});
    EditorCamera pose;pose.restore({0,1,0,0,0,6});
    Guard g;
    ViewRules p;p.collision=true;p.radius=.2;p.padding=.05;p.returnSpeed=1;
    auto solve=[&](double dt=.1){return g.solve(room,geo,p,pose,{},0,dt);};
    auto close=solve();
    CHECK(g.blocked&&!g.invalid&&close.values()[5]>2.69&&close.values()[5]<2.71);
    CHECK(g.desired.z()==6&&g.effective.z()<3);
    g.absent.insert(wall.id);
    auto recovering=solve();CHECK(recovering.values()[5]>close.values()[5]&&recovering.values()[5]<2.81);
    for(int i=0;i<50;i++)solve();
    CHECK(g.effective.z()==6&&!g.recovering);
    g=Guard{};p.objects.push_back({wall.id,{},0,2,0,0});
    CHECK(solve().values()[5]==6);
    p.effect=1;p.alpha=.2;p.fade=1;
    solve(.5);CHECK(std::abs(g.changes.at(wall.id).opacity-.5)<.001);
    solve(.5);CHECK(std::abs(g.changes.at(wall.id).opacity-.2)<.001);
    p.effect=0;solve(1);CHECK(g.changes.empty());
    p.effect=2;solve();CHECK(g.changes.at(wall.id).opacity==0);
    p.effect=3;solve(1);CHECK(g.silhouette);
    p.effect=4;solve();CHECK(g.changes.at(wall.id).clip);
    p.objects[0].visual=1;solve();CHECK(g.changes.empty());
    p.objects[0].visual=0;p.objects[0].group=3;p.group=3;solve();CHECK(g.changes.at(wall.id).opacity==0);
    p=ViewRules{};g=Guard{};p.collision=true;p.strategy=2;
    pose.restore({-5,1,3,180,0,2});solve();
    auto prev=g.effective;
    pose.restore({5,1,3,0,0,2});solve();
    CHECK(g.blocked&&!g.invalid&&g.effective==prev);
    g=Guard{};pose.restore({0,8,0,0,0,6});CHECK(solve().values()[5]==6&&!g.blocked);
    g=Guard{};p.strategy=1;pose.restore({0,1,0,0,0,6});solve();
    CHECK(g.blocked&&!g.invalid&&g.effective!=g.desired);
    p=ViewRules{};g=Guard{};
    pose.restore({0,1,0,85,55,9});
    p.ranges[3]={true,-30,30};p.ranges[4]={true,0,20};p.ranges[5]={true,1,5};
    auto constrained=solve().values();CHECK(constrained[3]==30&&constrained[4]==20&&constrained[5]==5);
    p.ranges[1]={true,0,2};CHECK(solve().values()[5]<3&&!g.invalid);
    p.ranges[9]={true,5,7};solve();CHECK(g.invalid&&g.status.contains("incompatible"));
    p=ViewRules{};p.frame=2;p.reference=sample.id();solve();CHECK(g.invalid);
    p.reference=wall.id;solve();CHECK(!g.invalid);
    p.ranges[7]={true,2,5};pose.optics(.05,300,12,0);CHECK(std::abs(solve().projection(1)(1,1)-.4)<.0001);
    p=ViewRules{};p.collision=true;p.minimum=4;g=Guard{};pose.restore({0,1,0,0,0,6});
    solve();CHECK(g.invalid);
    // Traverse both directions, including both projection changes and the upper floor.
    for(int mode:{0,1}){
        GameCamera game;
        game.tactical=mode;
        game.settings.inputs.director.minimum=.2;
        game.settings.modes[0]=authoredCamera(loaded,items[1]);
        game.settings.modes[1]=authoredCamera(loaded,items[2],1);
        Guard solver;
        for(int frame=0;frame<401;frame++){
            double x=4-std::abs(200-frame)*.025;
            game.player=V(x,std::clamp(x-1,0.,2.),.5);
            game.support=loaded.space.supports[x<1?0:x<3?1:2].id;
            game.director.resolve(game,loaded,.02);
            game.advance(loaded,.02,1.5);
            auto desiredPose=game.pose();
            auto& config=loaded.entity(game.active().identity).camera->limits->at(mode);
            game.director.last=solver.solve(loaded,geo,config,desiredPose,game.player,0,.02);
            if(solver.invalid)std::cerr<<"mode "<<mode<<" x "<<x<<" frame "<<frame<<" "<<solver.status.toStdString()<<std::endl;
            CHECK(!solver.invalid);
        }
    }
    // Render the same mesh without mutating scene or materials.
    Viewport canvas(room);canvas.previewCamera=true;canvas.resize(450,320);
    canvas.showGrid(false);canvas.showAxes(false);canvas.show();
    CHECK(QTest::qWaitForWindowExposed(&canvas));
    pose.optics(.05,300,0,0);
    auto draw=[&](int effect){
        ViewRules config;config.effect=effect;config.fade=0;
        canvas.restoreCamera(canvas.constrain(config,pose,{},0,.2));
        auto image=canvas.grabFramebuffer();
        CHECK(!image.isNull());
        if(qEnvironmentVariableIsSet("EN_CAM5_CAPTURE"))image.save(QString("cam5-effect-%1.png").arg(effect));
        return image;
    };
    auto opaque=draw(0),transparent=draw(1),hidden=draw(2),cut=draw(4);
    CHECK(opaque!=transparent&&hidden!=transparent&&cut!=opaque&&cut!=hidden&&draw(0)==opaque);
    canvas.hide();
    auto subject=wall;
    subject.id="99999999-aaaa-4222-8111-bbbbbbbbbbbc";
    subject.local.position={0,1,0};subject.local.scale={1,1,1};
    Scene actors(sample.id(),{wall,subject});
    Viewport outline(actors);outline.previewCamera=true;outline.resize(450,320);
    outline.showGrid(false);outline.showAxes(false);outline.show();
    CHECK(QTest::qWaitForWindowExposed(&outline));
    ViewRules reveal;reveal.effect=3;reveal.target=subject.id;
    outline.restoreCamera(outline.constrain(reveal,pose,{},0,.2));
    auto silhouette=outline.grabFramebuffer();
    if(qEnvironmentVariableIsSet("EN_CAM5_CAPTURE"))silhouette.save("cam5-silhouette.png");
    CHECK(outline.guard.silhouette&&silhouette!=opaque);
    outline.select({}, {}, {subject.id});
    CHECK(outline.grabFramebuffer()==opaque);
    outline.hide();
    auto scene=interiorDemo();MainWindow w(scene);w.show();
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
    auto& live=v->guard;
    CHECK(QTest::qWaitFor([&]{return live.blocked&&!live.invalid;},3000));
    QTest::qWait(700);
    auto position=v->gameCamera->player;
    auto distance=v->camera().values()[5];
    if(qEnvironmentVariableIsSet("EN_CAM5_CAPTURE"))v->grabFramebuffer().save("cam5-room.png");
    auto saved=v->grabFramebuffer();
    CHECK(saved.pixelColor(saved.width()/2,saved.height()/2)!=saved.pixelColor(2,2));
    bool changed=false;
    QTimer::singleShot(150,&w,[&]{
        auto dialog=qobject_cast<QDialog*>(app.activeModalWidget());if(!dialog)return;
        auto list=dialog->findChild<QListWidget*>();
        if(auto debug=dialog->findChild<QCheckBox*>())debug->setChecked(true);
        for(auto row:list->findItems("pared de prueba",Qt::MatchContains)){row->setCheckState(Qt::Unchecked);changed=true;}
        dialog->accept();
    });
    button("guardPanel");
    CHECK(changed&&QTest::qWaitFor([&]{return v->camera().values()[5]>distance+.1;},3000));
    CHECK(v->gameCamera->player==position);
    QTest::keyPress(v,Qt::Key_D);
    if(qEnvironmentVariableIsSet("EN_CAM5_CAPTURE"))v->grabFramebuffer().save("cam5-debug.png");
    bool ramp=QTest::qWaitFor([&]{return v->gameCamera->support==scene.space.supports[1].id;},5000);
    QTest::keyRelease(v,Qt::Key_D);CHECK(ramp);
    button("switchMode");
    CHECK(QTest::qWaitFor([&]{return v->gameCamera->tactical;},20000));
    CHECK(!live.invalid);
    stop();
    w.findChild<QAction*>("addCamera")->trigger();
    bool inspected=false;
    QTimer::singleShot(180,&w,[&]{
        auto dialog=w.findChild<QDialog*>("cameraDialog");if(!dialog)return;
        auto tabs=dialog->findChild<QTabWidget*>();
        for(int i=0;i<tabs->count();i++)if(tabs->tabText(i)=="Restricciones")tabs->setCurrentIndex(i);
        auto enable=dialog->findChild<QCheckBox*>("useGuard");
        if(enable){enable->click();inspected=enable->isChecked();}
        QTest::qWait(300);
        if(qEnvironmentVariableIsSet("EN_CAM5_CAPTURE"))dialog->grab().save("cam5-inspector.png");
        dialog->accept();
    });
    w.findChild<QPushButton*>("cameraInspector")->click();
    CHECK(inspected&&scene.entities().back().camera->limits);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Deshacer"){a->trigger();break;}
    CHECK(!scene.entities().back().camera->limits);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Rehacer"){a->trigger();break;}
    CHECK(scene.entities().back().camera->limits);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
