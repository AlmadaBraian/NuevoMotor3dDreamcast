#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include "grid/Motion.h"
#include "scene/Spatial.h"
#include "scene/SampleScene.h"
#include "import/Gltf.h"
#include <QtWidgets>
#include <QTest>
#include <cmath>
#include <iostream>

using namespace en;
using namespace en::grid;
#define REQUIRE(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Uuid id(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static Walker profile(){return {.25,1.75,45,1,std::sqrt(2.),true,true,{}};}
static QAction* action(MainWindow& w,QString label){
    for(auto a:w.findChildren<QAction*>())if(a->text()==label)return a;
    throw std::runtime_error(label.toStdString());
}
static Entity slab(float x){
    Entity e{id(),"Piso",{},sample::cube,{{x,-.05f,0},{},{4,.1f,4}}};
    e.building.emplace().faces[0].tint=x<0?"#6baca1":"#d79d73";
    return e;
}
static Support top(const Entity& e){
    return {id(),e.id,{},e.name,"face",{{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{}};
}
static Network network(const std::vector<Prepared>& input){
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto g=generate(frame,input,stop);
    REQUIRE(g.status.ready());
    auto n=buildNetwork(input,g,assess(input,g,stop),profile(),stop);
    REQUIRE(n.unavailable.empty()&&!n.places.empty());
    return n;
}
static void crossing(const Scene& scene,bool connects){
    auto p=prepareCertified(scene,"P",{1,1});
    auto& a=p[0].owner.surface;auto& b=p[1].owner.surface;
    Exploration free(p,profile());
    REQUIRE(free.place(a,-.5,.5));
    REQUIRE(free.move(1,0)==connects);
    REQUIRE(free.surface()==(connects?b:a));
    auto n=network(p);
    REQUIRE(n.route({a,{-1,0}},{b,{0,0}}).empty()!=connects);
    REQUIRE(n.route({b,{0,0}},{a,{-1,0}}).empty()!=connects);
}
static bool marker(Viewport* v,QRgb color=qRgb(255,230,154)){
    QImage image(v->size(),QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    {QPainter painter(&image);v->tactical->draw(painter);}
    for(int y=0;y<image.height();++y)for(int x=0;x<image.width();++x)
        if(image.pixel(x,y)==color)return true;
    return false;
}
static bool visible(Viewport* v,QRgb color){
    auto image=v->grabFramebuffer();
    for(int y=0;y<image.height();++y)for(int x=0;x<image.width();++x)
        if(image.pixel(x,y)==color)return true;
    image.save("missing.png");
    return false;
}
static void generateFace(MainWindow& w,bool bounds){
    QTimer::singleShot(50,[bounds]{
        auto d=QApplication::activeModalWidget();REQUIRE(d);
        auto click=[&](QString label){
            if(bounds)QTimer::singleShot(50,[]{
                auto dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
                REQUIRE(dialog);dialog->button(QMessageBox::Yes)->click();
            });
            for(auto b:d->findChildren<QPushButton*>())if(b->text()==label){b->click();return;}
            throw std::runtime_error("Botón de superficie ausente");
        };
        click(bounds?"Aproximar caja":"Generar cara");click("Confirmar");
    });
    w.findChild<QToolButton*>("spatial")->click();
}
static void actorTest(Scene& scene,QString method,QString path){
    MainWindow w(scene);w.resize(1320,800);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    if(method=="face"||method=="bounds")generateFace(w,method=="bounds");
    REQUIRE(scene.space.supports.size()==1);
    auto input=prepareCertified(scene,"P",{1,1});
    Exploration actor(input,profile());
    REQUIRE(actor.place(input[0].owner.surface,0,0));
    auto n=network(input);
    REQUIRE(actor.entry(n));
    auto model=std::make_shared<StaticModel>(readGltf(path,sample::catalog));
    v->registerModel("Vigía",model);
    auto imported=scene.entities().front();
    imported.mesh=model->ref;imported.instance.id=id();
    imported.instance.offset.position[1]=1;
    auto bounds=v->candidate(imported,true);
    REQUIRE(bounds.size()==4);
    imported.local={{0,0,0},{},{4,1,4}};
    Scene modelScene(id(),{imported});
    modelScene.space.supports.push_back({id(),imported.id,{},"Modelo","bounds",bounds,{}});
    validate(modelScene);
    REQUIRE(!network(prepareCertified(modelScene,"P",{1,1})).places.empty());
    if(method=="floor"||method=="bounds"||method=="face"){
        w.findChild<QPushButton*>("runGame")->click();
        auto trial=w.findChild<QDialog*>("playtest");
        REQUIRE(trial&&QTest::qWaitForWindowExposed(trial));
        auto viewport=trial->findChild<Viewport*>("gameViewport");
        REQUIRE(marker(viewport));
        REQUIRE(visible(viewport,qRgb(255,230,154)));
        trial->findChild<QPushButton*>("stopGame")->click();
        REQUIRE(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},3000));
    }
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QPushButton*>("switchMode")->click();
    QTest::qWait(100);
    REQUIRE(marker(v));
    REQUIRE(visible(v,qRgb(255,230,154)));
    w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);
    REQUIRE(v->tactical->character());
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");
    REQUIRE(game&&QTest::qWaitForWindowExposed(game));
    auto play=game->findChild<Viewport*>("gameViewport");
    REQUIRE(play->tactical->character());
    game->findChild<QPushButton*>("switchMode")->click();
    REQUIRE(QTest::qWaitFor([&]{return game->findChild<QLabel*>("motionGuide")->text().contains("destinos");},15000));
    REQUIRE(play->tactical->character());
    QTest::qWait(250);
    REQUIRE(marker(play,qRgb(22,134,220)));
    REQUIRE(visible(play,qRgb(22,134,220)));
    if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE")&&method=="rotated")
        REQUIRE(play->grabFramebuffer().save("girado.png"));
    game->reject();
    std::cout<<method.toStdString()<<" nodes="<<n.places.size()<<std::endl;
}
static void elevationOrCorner(bool elevation){
    auto a=slab(-2),b=slab(2);
    if(elevation)b.local.position[1]=.45f;
    else b.local.position={2.5f,-.05f,4.0625f};
    Scene scene(id(),{a,b});
    scene.space.supports={top(a),top(b)};
    MainWindow w(scene);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    action(w,elevation?"Frontal":"Superior")->trigger();emit v->selectionRequested(b.id);
    action(w,"Anclar")->trigger();
    w.findChild<QSpinBox*>("magnetRadius")->setValue(18);
    auto pos=b.local.position;
    auto line=v->screenRing({{pos[0],pos[1],pos[2]},{2,-.05f,pos[2]}});
    auto handle=elevation?QPoint(0,-48):QPoint(48,0);
    QTest::mousePress(v,Qt::LeftButton,{},line[0].toPoint()+handle);
    REQUIRE(v->dragging());
    QTest::mouseRelease(v,Qt::LeftButton,{},line[1].toPoint()+handle+(elevation?QPoint(0,-4):QPoint(4,0)));
    auto& local=scene.entity(b.id).local;
    REQUIRE(local.position[0]==2&&local.position[1]==-.05f);
    if(elevation)crossing(scene,true);
    else{
        REQUIRE(local.position[2]==4);
        auto p=prepareCertified(scene,"P",{1,1});
        REQUIRE(network(p).route({p[0].owner.surface,{-1,1}},{p[1].owner.surface,{0,2}}).empty());
    }
}
static void magnetic(bool reverse,bool paired,bool plane,bool rotate){
    auto a=slab(-2),b=slab(2);
    a.name="A";b.name="B";
    if(plane){b.building.reset();b.mesh=sample::plane;b.local.position[1]=0;}
    if(rotate){a.building.reset();b.building.reset();b.local.rotationDegrees[1]=90;}
    if(paired){
        // Original precision case. The ideal plane center lies between two float values.
        a.local.position={.50590f,-.05f,-.02951f};
        a.local.scale={7.03203f,.1f,6.02023f};
        b.local.position={6.58031559f,0,-.00398922f};
        b.local.scale={5,5,5};
    }else (reverse?a:b).local.position[0]=reverse?-2.5f:2.5f;
    Scene scene(id(),{a,b});
    scene.space.supports={top(a),top(b)};
    if(plane)for(auto& p:scene.space.supports[1].points)p[1]=0;
    MainWindow w(scene);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    auto moving=reverse?a:b;
    action(w,"Superior")->trigger();emit v->selectionRequested(moving.id);
    auto radius=w.findChild<QSpinBox*>("magnetRadius");REQUIRE(radius&&!radius->isVisible());
    auto magnet=action(w,"Anclar");
    REQUIRE(!magnet->isChecked());
    auto drag=[&](bool expectDialog,bool accept){
        double target=reverse?-2.:double(a.local.position[0])+(double(a.local.scale[0])+b.local.scale[0])/2;
        auto points=v->screenRing({{moving.local.position[0],0,0},{target,0,0}});
        auto from=points[0].toPoint()+QPoint(48,0);
        auto to=points[1].toPoint()+QPoint(48+(paired?-4:reverse?-6:6),0);
        QTest::mousePress(v,Qt::LeftButton,{},from);REQUIRE(v->dragging());
        QMouseEvent move(QEvent::MouseMove,QPointF(to),QPointF(v->mapToGlobal(to)),Qt::NoButton,Qt::LeftButton,{});
        QApplication::sendEvent(v,&move);
        QTest::qWait(80);
        if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE")&&magnet->isChecked()&&radius->value()==18&&!reverse&&!paired&&!plane&&!rotate){
            REQUIRE(w.grab().save("controles.png"));
            REQUIRE(v->grabFramebuffer().save("iman.png"));
        }
        bool seen=false;
        QObject timerScope;
        if(expectDialog)QTimer::singleShot(100,&timerScope,[&]{
            auto dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            REQUIRE(dialog);seen=true;
            if(accept&&qEnvironmentVariableIsSet("EN_CON1_CAPTURE"))REQUIRE(dialog->grab().save("precision.png"));
            dialog->button(accept?QMessageBox::Yes:QMessageBox::No)->click();
        });
        QTest::mouseRelease(v,Qt::LeftButton,{},to);
        REQUIRE(seen==expectDialog);
    };
    if(!paired){
        drag(false,false);crossing(scene,false);action(w,"Deshacer")->trigger();
        magnet->trigger();radius->setValue(2);
        drag(false,false);crossing(scene,false);action(w,"Deshacer")->trigger();
    }else magnet->trigger();
    QApplication::processEvents();
    REQUIRE(magnet->isChecked()&&radius->isVisible());
    radius->setValue(18);
    drag(false,true);
    auto verify=[&]{
        auto p=prepareCertified(scene,"P",{1,1});
        REQUIRE(p[0].definition.anchor==a.id&&p[1].definition.anchor==b.id);
        if(!paired){crossing(scene,true);return;}
        REQUIRE(scene.entity(a.id).local.position==a.local.position);
        REQUIRE(scene.entity(b.id).local.constructed);
        REQUIRE(p[0].outline[1][0]==p[1].outline[0][0]);
        Exploration free(p,profile());REQUIRE(free.place(p[0].owner.surface,3.5,.5)&&free.move(1,0));
        REQUIRE(free.surface()==p[1].owner.surface);
        REQUIRE(!network(p).route({p[0].owner.surface,{3,0}},{p[1].owner.surface,{4,0}}).empty());
    };
    verify();action(w,"Deshacer")->trigger();
    REQUIRE(scene.entity(a.id).local.position==a.local.position&&scene.entity(b.id).local.position==b.local.position);
    action(w,"Rehacer")->trigger();verify();
    std::cout<<"magnetic reverse="<<reverse<<" paired="<<paired<<" plane="<<plane<<" rotate="<<rotate<<std::endl;
}
// The export run uses the same imported mesh in the temporary preview and in the catalogue.
static std::shared_ptr<StaticModel> rampPreview;
static void snap3D(Scene& scene,Uuid source,double dx,QString label,bool capture=false,int axis=0,int persist=0){
    QTemporaryDir temp;
    auto root=temp.path()+"/Editable";
    QByteArray snapshot;
    auto bytes=[](QString path){QFile file(path+"/project.json");REQUIRE(file.open(QIODevice::ReadOnly));return file.readAll();};
    if(persist){
        Store::create(root,"Editable");Store original;original.open(root);
        original.saveScene({original.project.id,"Prueba",scene,{},{},persist});
        snapshot=bytes(root);
        if(persist==3){
            original.checkpoint=[](QString phase){if(phase=="validating")throw std::runtime_error("fallo simulado");};
            bool failed=false;
            try{original.copyV4({original.project.id,"Interrumpida",scene,{},{},4});}
            catch(const std::exception& ex){failed=QString::fromUtf8(ex.what())=="fallo simulado";}
            REQUIRE(failed&&original.manifest.state.writable&&bytes(root)==snapshot);
            REQUIRE(QDir(temp.path()).entryList({"Editable-v4-*"},QDir::Dirs).isEmpty());
        }
    }
    auto before=scene.entity(source).local;
    auto old=scene.space.supports;
    MainWindow w(scene);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    if(persist)REQUIRE(w.switchProject(root));
    if(rampPreview&&!capture)v->registerModel("Rampa",rampPreview);
    action(w,axis==1?"Frontal":"Superior")->trigger();emit v->selectionRequested(source);
    if(capture)v->frameSelection();
    action(w,"Anclar")->trigger();w.findChild<QSpinBox*>("magnetRadius")->setValue(45);
    auto p=before.position;
    Point initial{p[0],p[1],p[2]},goal=initial;goal[axis]+=dx;
    auto line=v->screenRing({initial,goal});
    QPoint direction=axis==0?QPoint(1,0):axis==1?QPoint(0,-1):QPoint(0,1);
    auto from=line[0].toPoint()+direction*48;
    auto to=line[1].toPoint()+direction*(48+(dx<0?-3:3));
    QTest::mousePress(v,Qt::LeftButton,{},from);REQUIRE(v->dragging());
    QMouseEvent move(QEvent::MouseMove,QPointF(to),QPointF(v->mapToGlobal(to)),Qt::NoButton,Qt::LeftButton,{});
    QApplication::sendEvent(v,&move);QTest::qWait(100);
    auto hint=w.statusBar()->currentMessage();
    std::cout<<hint.toStdString()<<std::endl;
    REQUIRE(hint.contains(label));
    auto preview=scene.entity(source).local;
    if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE")&&axis==0&&(capture||rampPreview)){
        auto name=capture?"autor":label=="superior"?"superior":"inferior";
        REQUIRE(v->grabFramebuffer().save(QString(name)+".png"));
        if(capture)REQUIRE(w.grab().save("controles3D.png"));
    }
    {
    QObject timer;
    QTimer::singleShot(100,&timer,[]{
        auto dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        REQUIRE(dialog&&dialog->windowTitle()=="Compensar precisión");
        if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE")&&dialog->text().contains("pivote"))
            REQUIRE(dialog->grab().save("pivote.png"));
        dialog->button(QMessageBox::Yes)->click();
    });
    QTest::mouseRelease(v,Qt::LeftButton,{},to);
    }
    auto after=scene.entity(source).local;
    auto parent=scene.entity(source).parent;
    if(parent.empty()){
        REQUIRE(after.position==preview.position&&after.position!=before.position);
        REQUIRE(after.scale==before.scale&&after.rotationDegrees==before.rotationDegrees);
    }else{
        REQUIRE(scene.entity(parent).local.rotationDegrees==before.rotationDegrees&&after.scale==before.scale);
        REQUIRE(after.rotationDegrees==Vec3{});
    }
    action(w,"Deshacer")->trigger();REQUIRE(scene.entity(source).local.position==before.position&&scene.entity(source).parent.empty());
    action(w,"Rehacer")->trigger();REQUIRE(scene.entity(source).local.position==after.position&&scene.entity(source).parent==parent);
    if(persist){
        auto save=[&](bool accept){
            QStringList dialogs;
            QTimer answers;
            QObject::connect(&answers,&QTimer::timeout,[&]{
                if(auto dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())){
                    dialogs<<dialog->windowTitle();
                    if(auto b=dialog->button(accept?QMessageBox::Yes:QMessageBox::Cancel))b->click();
                    else dialog->accept();
                }
            });
            answers.start(20);action(w,"Guardar escena")->trigger();
            std::cout<<"save "<<persist<<" "<<dialogs.join(",").toStdString()<<" "<<w.statusBar()->currentMessage().toStdString()<<std::endl;
            return dialogs;
        };
        if(persist==3){
            REQUIRE(save(false)==QStringList{"Guardar copia v4"});
            REQUIRE(bytes(root)==snapshot&&scene.entity(source).local.constructed);
            REQUIRE(save(true).contains("Copia v4 guardada"));
        }else REQUIRE(save(true).empty());
        auto dirs=QDir(temp.path()).entryList({"Editable-v4-*"},QDir::Dirs);
        REQUIRE(dirs.size()==(persist==3?1:0));
        auto active=persist==3?temp.filePath(dirs.first()):root;
        auto first=bytes(active);
        action(w,"Cubo")->trigger();REQUIRE(save(true).empty());
        REQUIRE(bytes(active)!=first);
        action(w,"Deshacer")->trigger();REQUIRE(save(true).empty());
        if(persist==3)REQUIRE(bytes(root)==snapshot);
        auto key=scene.id();
        REQUIRE(w.switchProject({})&&w.switchProject(active));
        REQUIRE(scene.id()==key&&scene.entity(source).local.constructed==after.constructed);
        Store disk;disk.open(active,true);REQUIRE(disk.document(key).version==4);
    }
    for(size_t i=0;i<old.size();i++){
        auto& s=scene.space.supports.at(i);
        REQUIRE(s.id==old[i].id&&s.anchor==old[i].anchor&&s.points==old[i].points);
    }
}
static void traverse(const Scene& scene,bool continuous){
    auto input=prepareCertified(scene,"P",{1,1});
    auto a=input[0].owner.surface,b=input[2].owner.surface;
    auto n=network(input);
    Address start{a,{-3,0}},end{b,{2,0}};
    REQUIRE(n.route(start,end).empty()!=continuous&&n.route(end,start).empty()!=continuous);
    Exploration free(input,profile());REQUIRE(free.place(a,-2.5,.5));
    if(!continuous){REQUIRE(!free.move(1,0));return;}
    for(int i=0;i<5;i++)REQUIRE(free.move(1,0));
    REQUIRE(free.surface()==b&&free.position()[1]==2);
    for(int i=0;i<5;i++)REQUIRE(free.move(-1,0));
    REQUIRE(free.surface()==a&&free.position()[1]==0);
    auto slow=profile();slow.slope=15;
    Exploration limited(input,slow);REQUIRE(limited.place(a,-2.5,.5)&&!limited.move(1,0));
    std::atomic_bool stop{false};
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    auto g=generate(frame,input,stop);
    auto denied=buildNetwork(input,g,assess(input,g,stop),slow,stop);
    REQUIRE(denied.route(start,end).empty()&&denied.slopes.at(input[1].owner.surface).state==SlopeState::Exceeds);
}
static void editRampTest(Scene scene){
    auto original=scene.space.supports.at(1);
    MainWindow w(scene);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    if(rampPreview)v->registerModel("Rampa",rampPreview);
    emit v->selectionRequested(original.anchor);
    auto edit=[&](int mode){
        bool done=false;
        QTimer::singleShot(120,&w,[&]{
            auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            REQUIRE(d&&d->objectName()=="editRampDialog");
            auto set=[&](QString key,QString text){d->findChild<QLineEdit*>("editRamp"+key)->setText(text);};
            auto apply=d->findChild<QPushButton*>("applyRamp");
            set("Width","0");REQUIRE(!apply->isEnabled());set("Width","4");
            if(mode==2){
                d->findChild<QComboBox*>("editRampFixed")->setCurrentIndex(1);
                set("Slope","30");
            }else if(mode==3){
                set("Length","5");set("Width","3");set("Direction","90");
            }else set("End","3");
            std::cout<<d->findChild<QLabel*>("editRampReport")->text().toStdString()<<std::endl;
            if(rampPreview&&mode==1){
                QTest::qWait(120);
                REQUIRE(d->grab().save("inspector.png")&&v->grabFramebuffer().save("previa.png"));
            }
            done=apply->isEnabled();
            if(mode&&done)apply->click();else d->reject();
        });
        action(w,"Editar rampa…")->trigger();REQUIRE(done);
    };
    auto support=[&]{return scene.space.supports.at(1);};
    edit(0);REQUIRE(support().points==original.points);
    edit(1);auto changed=support();
    REQUIRE(changed.id==original.id&&changed.anchor==original.anchor&&changed.points[1][1]==2);
    auto input=prepareCertified(scene,"P",{1,1});
    REQUIRE(network(input).route({input[0].owner.surface,{-3,0}},{input[2].owner.surface,{2,0}}).empty());
    action(w,"Deshacer")->trigger();traverse(scene,true);
    action(w,"Rehacer")->trigger();REQUIRE(support().points==changed.points);
    action(w,"Deshacer")->trigger();edit(2);
    auto world=evaluated(scene,support()).points;
    REQUIRE(world[1][1]==2&&std::abs(world[0][1]-(2-4/std::sqrt(3.)))<1e-12);
    action(w,"Deshacer")->trigger();edit(3);
    world=evaluated(scene,support()).points;
    REQUIRE(world[1][2]-world[0][2]==5&&std::abs(world[0][0]-world[3][0])==3);
    if(!rampPreview){
        QTemporaryDir temp;auto path=temp.path()+"/Rampa";Store::create(path,"Rampa");
        Store file;file.open(path);file.saveScene({file.project.id,"Edición",scene,{},{},3});
        Store reopened;reopened.open(path);
        auto saved=reopened.document(scene.id()).scene.space.supports.at(1);
        REQUIRE(saved.points==support().points&&saved.id==original.id&&saved.anchor==original.anchor);
    }
}
static void inclined(Store& store){
    auto low=slab(-4),high=slab(4.5f);
    low.name="Base";high.name="Plataforma";
    low.local.scale[1]=high.local.scale[1]=.125f;
    low.local.position[1]=-.0625f;high.local.position[1]=1.8125f;
    Entity ramp{id(),"Rampa",{},sample::plane,{{.5f,1.125f,.125f},{},{1,1,1}}};
    auto file=qEnvironmentVariable("EN_RAMP_MESH");
    if(!file.isEmpty()){
        QMap<QString,QByteArray> files;
        auto model=readGltf(file,store.project.catalogs.at(1).id,&files);
        store.publish(model,file,files);ramp.mesh=model.ref;ramp.instance.id=id();
        rampPreview=std::make_shared<StaticModel>(std::move(model));
    }
    Support incline{id(),ramp.id,{},"Rampa","manual",{{-2,-1,-2},{2,1,-2},{2,1,2},{-2,-1,2}},{}};
    Scene s(id(),{low,ramp,high});s.space.supports={top(low),incline,top(high)};
    auto vertical=s;
    auto raised=ramp.local;raised.position={.125f,1.5f,.125f};
    vertical.setTransform(ramp.id,raised);
    vertical.space.supports.pop_back();
    snap3D(vertical,ramp.id,-.5,"inferior",false,1);
    REQUIRE((vertical.entity(ramp.id).local.position==Vec3{0,1,0}));
    auto depth=s;
    depth.space.supports.pop_back();
    auto rotated=ramp.local;rotated.rotationDegrees[1]=-90;rotated.position={.125f,1.125f,.5f};
    depth.setTransform(ramp.id,rotated);
    auto below=low.local;below.position={0,-.0625f,-4};
    depth.setTransform(low.id,below);
    snap3D(depth,ramp.id,-.5,"inferior",false,2);
    REQUIRE((depth.entity(ramp.id).local.position==Vec3{0,1,0}));
    snap3D(s,ramp.id,-.5,"inferior");
    REQUIRE((s.entity(ramp.id).local.position==Vec3{0,1,0}));
    snap3D(s,high.id,-.5,"superior");
    traverse(s,true);
    editRampTest(s);
    if(!file.isEmpty())store.saveScene({store.project.id,"Recorrido · 0 a 2 m",s,{},{},3});
    auto reversed=s;
    auto base=low.local;base.position[0]-=.5f;base.position[1]-=.125f;
    reversed.setTransform(low.id,base);
    snap3D(reversed,low.id,.5,"inferior");traverse(reversed,true);
    auto upper=s;
    upper.setTransform(ramp.id,ramp.local);
    // Isolate the upper target so the lower end cannot win a tie.
    upper.space.supports.erase(upper.space.supports.begin());
    snap3D(upper,ramp.id,-.5,"superior");
    REQUIRE((upper.entity(ramp.id).local.position==Vec3{0,1,0}));
    s.setTransform(ramp.id,ramp.local);traverse(s,false);
    ramp.id=id();incline.id=id();incline.anchor=ramp.id;
    if(!ramp.instance.id.empty())ramp.instance.id=id();
    auto second=ramp;second.id=id();second.local.position={4.5,3.125,0};
    if(!second.instance.id.empty())second.instance.id=id();
    ramp.local.position={0,1,0};
    auto next=incline;next.id=id();next.anchor=second.id;
    Scene pair(id(),{ramp,second});pair.space.supports={incline,next};
    snap3D(pair,second.id,-.5,"inferior");
    auto n=network(prepareCertified(pair,"P",{1,1}));
    REQUIRE(!n.route({incline.id,{1,0}},{next.id,{2,0}}).empty());
    if(!file.isEmpty())store.saveScene({store.project.id,"Dos rampas",pair,{},{},3});
    std::cout<<"3D route, both directions, separation and profile OK"<<std::endl;
}
static Network motionSnapshot(const Scene& s){
    auto input=prepareCertified(s,"P",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};auto g=generate(frame,input,stop);
    return buildNetwork(input,g,assess(input,g,stop),profile(),stop);
}
static void crestClearance(){
    Entity roof{id(),"Techo",{},sample::plane,{{0,3.625f,0},{0,0,15},{.25f,1,4}}};
    Support left{id(),{},{},"Subida","manual",{{-4,0,-2},{0,2,-2},{0,2,2},{-4,0,2}},{}};
    Support right{id(),{},{},"Bajada","manual",{{0,2,-2},{4,0,-2},{4,0,2},{0,2,2}},{}};
    Scene scene(id(),{roof});scene.space.supports={left,right};
    Address a{left.id,{-1,0}},b{right.id,{0,0}};
    REQUIRE(motionSnapshot(scene).edge(a,b));
    scene.space.supports.push_back({id(),roof.id,{},"Techo","face",
        {{-.5,0,-.5},{.5,0,-.5},{.5,0,.5},{-.5,0,.5}},{}});
    auto n=motionSnapshot(scene);
    REQUIRE(n.places.count(a)&&n.places.count(b)&&!n.edge(a,b)&&!n.edge(b,a));
    Exploration free(prepareCertified(scene,"P",{1,1}),profile());
    REQUIRE(free.place(left.id,-.5,.5)&&!free.move(1,0));
}
static void mixedSurfaces(bool first,bool box){
    auto floor=slab(0);
    Entity plane{id(),"Plano",{},sample::plane,{{8,0,0},{},{4,1,4}}};
    auto tilted=plane.local;tilted.rotationDegrees[2]=-29.48158f;
    if(first)plane.local=tilted;
    Scene s(id(),{floor,plane});s.space.supports={top(floor)};
    MainWindow w(s);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();action(w,"Superior")->trigger();emit v->selectionRequested(plane.id);
    REQUIRE(motionSnapshot(s).places.size()==16);
    generateFace(w,box);
    auto surface=s.space.supports.at(1);
    if(!first){
        REQUIRE(motionSnapshot(s).places.size()==32);
        emit v->transformFinished(plane.id,plane.local,tilted);
        action(w,"Deshacer")->trigger();REQUIRE(motionSnapshot(s).places.size()==32);
        action(w,"Rehacer")->trigger();
    }
    REQUIRE(surface.id==s.space.supports.at(1).id&&surface.anchor==plane.id);
    auto a=s.space.supports[0].id;
    for(int k:{0,2})for(float angle:{-29.48158f,15.f}){
        auto t=tilted;t.rotationDegrees={};t.rotationDegrees[k]=angle;
        s.setTransform(plane.id,t);
        auto p=prepareCertified(s,"P",{1,1});
        REQUIRE(!p.at(1).ready());
        Exploration e(p,profile());REQUIRE(e.place(a,0,0)&&e.move(.5,0));
        REQUIRE(e.place(surface.id,8,0)&&e.move(.5,0)&&e.move(-.5,0));
        REQUIRE(!e.move(-6,0));
        auto n=motionSnapshot(s);
        REQUIRE(n.places.size()>16&&n.route({a,{-1,0}},{a,{0,0}}).size()==2);
        REQUIRE(n.route({a,{0,0}},{surface.id,{8,0}}).empty());
    }
    s.setTransform(plane.id,tilted);
    auto restricted=s;
    restricted.space.supports[1].cuts.push_back({id(),false,{{-.1,0,-.1},{.1,0,-.1},{.1,0,.1},{-.1,0,.1}}});
    REQUIRE(motionSnapshot(restricted).places.size()==16);
    auto t=tilted;t.position={0,1,0};restricted.setTransform(plane.id,t);
    REQUIRE(motionSnapshot(restricted).places.empty());
    Exploration blocked(prepareCertified(restricted,"P",{1,1}),profile());REQUIRE(!blocked.place(a,0,0));
    t.position={0,5,0};restricted.setTransform(plane.id,t);
    REQUIRE(motionSnapshot(restricted).places.size()==16);
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    auto run=w.findChild<QPushButton*>("tacticalRun");run->click();
    REQUIRE(QTest::qWaitFor([&]{return run->isEnabled()&&run->text()=="Regenerar";},15000));
    REQUIRE(marker(v)&&visible(v,qRgb(255,230,154)));
    w.findChild<QPushButton*>("switchMode")->click();QTest::qWait(150);
    REQUIRE(marker(v));
}
static void protectContacts(){
    // A shared geometric edge can coincide with a row of grid centers.
    // Its protection is independent of the number of tactical passages.
    auto x=slab(2.5),y=slab(6.5);
    Scene mid(id(),{x,y});mid.space.supports={top(x),top(y)};
    auto pair=prepareCertified(mid,"P",{1,1});
    REQUIRE(edgeContact(pair[0],1,pair[1],3)==Contact::Certified);
    auto a=slab(-2),b=slab(3),c=slab(7);
    a.name="Base";b.name="Puente";c.name="Destino";
    Scene s(id(),{a,b,c});s.space.supports={top(a),top(b),top(c)};
    MainWindow w(s);w.resize(1440,820);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));auto v=w.findChild<Viewport*>();
    action(w,"Superior")->trigger();emit v->selectionRequested(b.id);action(w,"Anclar")->trigger();
    w.findChild<QSpinBox*>("magnetRadius")->setValue(10);
    auto joined=[&](int i){
        auto n=motionSnapshot(s);
        return n.junctions[{s.space.supports[i].id,s.space.supports[i+1].id}].passages>0;
    };
    REQUIRE(joined(1)&&!joined(0));
    for(bool accept:{false,true}){
        auto line=v->screenRing({{3,0,0},{2,0,0}});
        auto from=line[0].toPoint()+QPoint(48,0),to=line[1].toPoint()+QPoint(46,0);
        QTest::mousePress(v,Qt::LeftButton,{},from);REQUIRE(v->dragging());
        QMouseEvent move(QEvent::MouseMove,QPointF(to),QPointF(v->mapToGlobal(to)),Qt::NoButton,Qt::LeftButton,{});
        QApplication::sendEvent(v,&move);
        QTest::qWait(100);
        bool seen=false;
        QObject timer;
        QTimer::singleShot(120,&timer,[&]{
            auto d=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            REQUIRE(d&&d->windowTitle()=="Revisar contactos");
            seen=d->text().contains("Puente")&&d->text().contains("Destino");
            if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE"))REQUIRE(d->grab().save("contactos.png"));
            d->button(accept?QMessageBox::Yes:QMessageBox::No)->click();
        });
        QTest::mouseRelease(v,Qt::LeftButton,{},to);
        REQUIRE(seen&&joined(0)==accept&&joined(1)!=accept);
        REQUIRE(s.entity(c.id).local.position==c.local.position);
    }
    action(w,"Deshacer")->trigger();REQUIRE(joined(1)&&!joined(0));
    action(w,"Rehacer")->trigger();REQUIRE(!joined(1)&&joined(0));
    std::cout<<"protected contact cancellation, approval and history OK"<<std::endl;
}
static void magnetPivot(int mode){
    bool upper=mode==2;
    auto floor=slab(-2);
    Entity plane{id(),"Plano",{},sample::plane,{{2.232051f,1,0},{0,0,upper?-30.f:30.f},{4,1,4}}};
    if(upper)floor.local.position[1]=1.9375f;
    if(upper)floor.local.scale[1]=.125f;
    if(mode==3||mode==4)
        floor={id(),"Izquierda",{},sample::plane,{{mode==3?-1.732051f:-2.f,mode==3?1.f:0.f,0},
            {0,0,mode==3?-30.f:0.f},{4,1,4}}};
    Scene s(id(),{floor,plane});
    if(mode<3)s.space.supports={top(floor)};
    {
        MainWindow w(s);w.resize(1440,820);w.show();w.activateWindow();
        REQUIRE(QTest::qWaitForWindowExposed(&w));
        auto v=w.findChild<Viewport*>();
        if(mode>=3){emit v->selectionRequested(floor.id);generateFace(w,false);}
        emit v->selectionRequested(plane.id);generateFace(w,mode==1);
    }
    snap3D(s,plane.id,-.5,upper?"superior":"inferior");
    auto& parent=s.entity(plane.id).parent;
    REQUIRE(parent.empty()&&s.entity(plane.id).local.constructed);
    auto a=s.space.supports[0].id,b=s.space.supports[1].id;
    auto net=motionSnapshot(s);
    REQUIRE((net.junctions[{a,b}].passages>0&&net.junctions[{b,a}].passages>0));
    Exploration free(prepareCertified(s,"P",{1,1}),profile());
    REQUIRE(free.place(a,-.5,.5)&&free.move(1,0)&&free.surface()==b&&free.move(-1,0)&&free.surface()==a);
    auto t=s.entity(plane.id).local;auto pos=t.position;pos[0]+=1;translateTo(t,pos);s.setTransform(plane.id,t);
    REQUIRE(!motionSnapshot(s).junctions.count({a,b}));
    std::cout<<"pivot mode "<<mode<<" bidirectional and separation OK"<<std::endl;
}
static void assembled(Store& store,bool reverse){
    auto low=slab(reverse?-6.428203f:-6.f),high=slab(reverse?5.f:5.428203f);
    high.local.scale[1]=.125f;high.local.position[1]=3.9375f;
    Entity plane{id(),"Plano",{},sample::plane,{{reverse?.0358984f:-.0358984f,2,0},{0,0,30},{8,1,4}}};
    Scene s(id(),{low,plane,high});
    auto a=top(low),b=top(high);
    s.space.supports={reverse?b:a};
    {
        MainWindow w(s);w.resize(1440,820);w.show();w.activateWindow();
        REQUIRE(QTest::qWaitForWindowExposed(&w));
        emit w.findChild<Viewport*>()->selectionRequested(plane.id);generateFace(w,false);
    }
    snap3D(s,plane.id,-.5,reverse?"superior":"inferior",false,0,reverse?4:3);
    s.space.supports.push_back(reverse?a:b);
    snap3D(s,reverse?low.id:high.id,reverse?.5:-.5,reverse?"inferior":"superior");
    store.saveScene({store.project.id,reverse?"Puente desde arriba":"Puente desde abajo",s,{},{},4});
    Store disk;disk.open(QString::fromStdString(store.project.root));
    auto saved=disk.document(s.id()).scene;
    REQUIRE(saved.entity(plane.id).local.constructed==s.entity(plane.id).local.constructed);
    auto n=motionSnapshot(saved);
    Address start{a.id,{-5,0}},end{b.id,{4,0}};
    REQUIRE(!n.route(start,end).empty()&&!n.route(end,start).empty());
    Exploration free(prepareCertified(saved,"P",{1,1}),profile());
    REQUIRE(free.place(a.id,-5,.5));
    for(int dir:{1,-1}){
        for(int i=0;i<36;i++)REQUIRE(free.move(.25*dir,0));
        REQUIRE(free.surface()==(dir>0?b.id:a.id));
    }
    {
        MainWindow w(saved);w.resize(1440,820);w.show();w.activateWindow();
        REQUIRE(QTest::qWaitForWindowExposed(&w));
        emit w.findChild<Viewport*>()->selectionRequested(plane.id);
        action(w,"Duplicar con descendientes")->trigger();
        REQUIRE(saved.entities().size()==4&&saved.space.supports.size()==4);
        auto clone=saved.entities().back();
        REQUIRE(clone.id!=plane.id&&clone.local.constructed==saved.entity(plane.id).local.constructed);
        REQUIRE(saved.space.supports.back().anchor==clone.id);
        QTimer::singleShot(100,&w,[]{
            auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            REQUIRE(d&&d->findChild<QComboBox*>());
            d->findChild<QComboBox*>()->setCurrentIndex(1);d->accept();
        });
        action(w,"Eliminar")->trigger();
        REQUIRE(saved.entities().size()==3&&saved.space.supports.size()==3);
        action(w,"Deshacer")->trigger();REQUIRE(saved.entities().back().id==clone.id);
        action(w,"Rehacer")->trigger();REQUIRE(saved.entities().size()==3);
        REQUIRE(!motionSnapshot(saved).route(start,end).empty());
    }
    std::cout<<"assembled reverse "<<reverse<<" OK"<<std::endl;
}
static void authorRamp(Store& store,QString folder){
    QTemporaryDir staging;
    REQUIRE(staging.isValid());
    auto source=staging.filePath("Original");
    QDirIterator it(folder,QDir::Files|QDir::NoDotAndDotDot,QDirIterator::Subdirectories);
    while(it.hasNext()){
        auto path=it.next(),dest=source+path.mid(folder.size());
        REQUIRE(QDir().mkpath(QFileInfo(dest).absolutePath())&&QFile::copy(path,dest));
    }
    QFile writer(source+"/writer");REQUIRE(writer.open(QIODevice::WriteOnly));writer.close();
    Store original;original.open(source);
    auto s=original.document(original.project.scenes.front().scene.id()).scene;
    auto ramp=s.space.supports.at(2).anchor;
    REQUIRE(s.entity(ramp).local.rotationDegrees[2]==-29.48158f);
    {
        auto originalInput=prepareCertified(s,"P",{1,1});
        auto slope=originalInput[2].owner.surface;
        auto center=s.entity(ramp).local.position;
        Exploration free(originalInput,profile());
        REQUIRE(free.place(slope,center[0],center[2])&&free.move(.5,0)&&free.move(-.5,0));
        auto net=network(originalInput);
        auto first=net.places.lower_bound({slope,{INT64_MIN,INT64_MIN}});
        REQUIRE(first!=net.places.end()&&first->first.first==slope&&net.reachable(first->first).size()>1);
        std::cout<<"original interior "<<net.reachable(first->first).size()<<" total "<<net.places.size()<<std::endl;
    }
    snap3D(s,ramp,.03,"inferior",true);
    auto a=evaluated(s,s.space.supports[0]).points,b=evaluated(s,s.space.supports[2]).points;
    auto input=prepareCertified(s,"P",{1,1});
    REQUIRE(s.entity(ramp).parent.empty()&&s.entity(ramp).local.constructed);
    REQUIRE(edgeContact(input[0],3,input[2],2)==Contact::Certified);
    REQUIRE(input[2].issue==Issue::Uncertain);
    for(double degrees:{45.,90.}){
        auto walker=profile();walker.slope=degrees;
        Exploration free(input,walker);
        auto floor=input[0].owner.surface;
        auto x=a[0][0],z=(b[2][2]+b[3][2])/2;
        REQUIRE(free.place(floor,x+.5,z));
        for(int dir:{-1,1}){
            for(int i=0;i<8;i++)REQUIRE(free.move(dir*.125,0));
            REQUIRE(free.surface()==(dir<0?input[2].owner.surface:floor));
        }
        std::atomic_bool stop{false};
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        auto g=generate(frame,input,stop);
        auto net=buildNetwork(input,g,assess(input,g,stop),walker,stop);
        std::cout<<degrees<<" tactical "<<net.unavailable<<std::endl;
        REQUIRE(net.unavailable.empty());
        auto slope=input[2].owner.surface;
        REQUIRE(net.slopes.at(slope).state==SlopeState::Within);
        auto start=net.places.lower_bound({slope,{INT64_MIN,INT64_MIN}});
        REQUIRE(start!=net.places.end()&&start->first.first==slope);
        REQUIRE(net.reachable(start->first).size()>1);
        auto links=net.junctions[{slope,floor}].passages;
        std::cout<<"author crossings "<<links<<" total "<<net.places.size()<<std::endl;
        REQUIRE(links>0);
        REQUIRE((net.junctions[{floor,slope}].passages>0));
    }
    auto upgraded=original.copyV4({original.project.id,"Copia",s,{},{},4});
    REQUIRE(upgraded.document(s.id()).version==4&&original.document(s.id()).version<4);
    store.saveScene({store.project.id,"Plano inclinado · posición construida",s,{},{},4});
    if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE")){
        MainWindow w(s);w.resize(1440,820);w.show();w.activateWindow();
        REQUIRE(QTest::qWaitForWindowExposed(&w));auto v=w.findChild<Viewport*>();
        emit v->selectionRequested(ramp);v->frameSelection();
        w.findChild<QToolButton*>("tacticalToggle")->click();
        w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
        auto run=w.findChild<QPushButton*>("tacticalRun");run->click();
        REQUIRE(QTest::qWaitFor([&]{return run->isEnabled()&&run->text()=="Regenerar";},30000));
        REQUIRE(visible(v,qRgb(255,230,154)));
        REQUIRE(v->grabFramebuffer().save("cuadricula5.png"));
        w.findChild<QPushButton*>("switchMode")->click();QTest::qWait(250);
        auto origin=w.findChild<QComboBox*>("freeOrigin");
        origin->setCurrentIndex(2);emit origin->activated(2);
        w.findChild<QPushButton*>("freeReset")->click();QTest::qWait(250);
        REQUIRE(marker(v)&&origin->currentIndex()==2);
        w.findChild<QPushButton*>("switchMode")->click();
        REQUIRE(QTest::qWaitFor([&]{return !w.findChild<QCheckBox*>("freeMode")->isChecked();},30000));
        QTest::qWait(250);
        REQUIRE(v->grabFramebuffer().save("alcance5.png"));
    }
}

int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;REQUIRE(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto path=QCoreApplication::applicationDirPath()+"/Vigia.glb";
    auto folder=qEnvironmentVariable("EN_ASSOCIATED_SAMPLE",temp.path()+"/Apoyos");
    Store::create(folder,qEnvironmentVariableIsSet("EN_RAMP_MESH")?"Rampas y plataformas":"Apoyos y contacto");
    Store store;store.open(folder);
    Store::create(folder+"/Recursos","Recursos",true);store.link(folder+"/Recursos");
    QMap<QString,QByteArray> files;
    auto model=readGltf(path,store.project.catalogs.at(1).id,&files);
    store.publish(model,path,files);
    if(qEnvironmentVariableIsSet("EN_RAMP_MESH")){
        inclined(store);
        for(bool reverse:{false,true})assembled(store,reverse);
        authorRamp(store,qEnvironmentVariable("EN_AUTHOR_COPY"));
        Store reopened;reopened.open(folder);
        traverse(reopened.document(reopened.project.scenes.front().scene.id()).scene,true);
        auto saved=reopened.document(reopened.project.scenes.back().scene.id()).scene;
        auto n=motionSnapshot(saved);
        REQUIRE((n.junctions[{saved.space.supports[0].id,saved.space.supports[2].id}].passages>0));
        return 0;
    }
    if(qEnvironmentVariableIsSet("EN_SAVE_PROBE")){assembled(store,false);assembled(store,true);return 0;}
    protectContacts();
    for(int i=0;i<5;i++)magnetPivot(i);
    crestClearance();
    for(bool first:{false,true})for(bool box:{false,true})mixedSurfaces(first,box);
    inclined(store);
    elevationOrCorner(true);elevationOrCorner(false);
    magnetic(false,false,false,false);
    magnetic(true,false,true,false);
    magnetic(false,false,false,true);
    magnetic(false,true,true,false);
    {
        auto fixed=slab(0),moving=slab(0);
        fixed.local.scale={6,.1f,5.999999046325684f};
        fixed.local.position[2]=3.5f;
        moving.local.position[2]=9;
        const double goal=3.5+double(fixed.local.scale[2])/2+2;
        REQUIRE(double(float(goal))-goal==std::ldexp(1.,-21));
        Scene precision(id(),{fixed,moving});
        precision.space.supports={top(fixed),top(moving)};
        snap3D(precision,moving.id,-.5,"Posición construida",true,2);
        REQUIRE(precision.entity(fixed.id).local.position==fixed.local.position);
        REQUIRE(precision.entity(moving.id).local.constructed);
        auto p=prepareCertified(precision,"test",{1,1});
        REQUIRE(edgeContact(p[0],2,p[1],0)==Contact::Certified);
        QTemporaryDir tmp;
        auto root=tmp.path()+"/Precision";
        Store::create(root,"Precision");
        {Store store;store.open(root);store.saveScene({store.project.id,"Precision",precision,{},{},5});}
        Store copy;copy.open(root,true);
        auto saved=prepareCertified(copy.document(precision.id()).scene,"test",{1,1});
        REQUIRE(edgeContact(saved[0],2,saved[1],0)==Contact::Certified);
    }
    auto a=slab(-2),b=slab(2);a.name="A";b.name="B";
    Scene scene(id(),{a,b});
    scene.space.supports={top(a),top(b)};
    crossing(scene,true);

    for(auto x:{std::nextafter(2.f,3.f),std::nextafter(2.f,1.f)}){
        auto t=b.local;t.position[0]=x;scene.setTransform(b.id,t);crossing(scene,false);
    }
    auto t=b.local;t.position[1]=.5;scene.setTransform(b.id,t);crossing(scene,false);
    t=b.local;t.rotationDegrees[1]=90;scene.setTransform(b.id,t);crossing(scene,true);
    scene.space.supports[0]=attached(scene,scene.space.supports[0],{});
    crossing(scene,true);
    scene.space.supports[0]=top(a);
    t=b.local;t.position[0]=2.5;scene.setTransform(b.id,t);crossing(scene,false);
    {
        MainWindow w(scene);w.resize(1320,800);w.show();w.activateWindow();
        REQUIRE(QTest::qWaitForWindowExposed(&w));
        auto v=w.findChild<Viewport*>();
        action(w,"Superior")->trigger();emit v->selectionRequested(b.id);
        action(w,"Anclar")->setChecked(true);
        auto projected=v->screenRing({{2.5,0,0},{2,0,0}});
        auto from=projected[0].toPoint()+QPoint(48,0);
        auto to=projected[1].toPoint()+QPoint(51,0);
        QTest::mousePress(v,Qt::LeftButton,{},from);REQUIRE(v->dragging());
        QTest::mouseRelease(v,Qt::LeftButton,{},to);
        REQUIRE(scene.entity(b.id).local.position[0]==2);
        crossing(scene,true);
        action(w,"Deshacer")->trigger();crossing(scene,false);
        action(w,"Rehacer")->trigger();crossing(scene,true);
        if(qEnvironmentVariableIsSet("EN_CON1_CAPTURE"))REQUIRE(v->grabFramebuffer().save("contacto.png"));
    }
    store.saveScene({store.project.id,"A y B · contacto exacto",scene,{},{},3});
    for(QString method:{"floor","face","bounds","manual","rotated"}){
        auto e=slab(0);e.local.scale={5.97807f,.1f,6.02023f};
        if(method=="rotated")e.local.rotationDegrees[1]=37;
        if(method=="face"){e.mesh=sample::plane;e.building.reset();e.local.position[1]=0;}
        if(method=="bounds")e.building.reset();
        Scene current(id(),{e});
        if(method!="face"&&method!="bounds"){
            auto s=top(e);
            if(method=="manual"){s=attached(current,s,{});s.source="manual";}
            current.space.supports={s};
        }
        actorTest(current,method,path);
        QString title=method=="floor"?"Piso con apoyo":method=="face"?"Generar cara":
            method=="bounds"?"Aproximar caja":method=="manual"?"Superficie manual":"Piso girado 37°";
        store.saveScene({store.project.id,title.toStdString(),current,{},{},3});
    }
    {
        auto root=store.project.scenes.front().scene.id();
        REQUIRE(store.project.scenes.size()==6);
        crossing(store.document(root).scene,true);
    }
    if(!qEnvironmentVariableIsSet("EN_ASSOCIATED_SAMPLE"))for(bool reverse:{false,true})assembled(store,reverse);
    std::cout<<"Associated supports OK"<<std::endl;return 0;
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}
