#include "editor/MainWindow.h"
#include "editor/Style.h"
#include "editor/Viewport.h"
#include "scene/Figures.h"
#include "scene/SampleScene.h"
#include "scene/Spatial.h"
#include "grid/Motion.h"
#include <cmath>
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define REQUIRE(ok) do{if(!(ok)){std::cerr<<"Line "<<__LINE__<<" "<<#ok<<std::endl;std::exit(1);}}while(false)

static Uuid uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static void run(MainWindow& w,QString name){
    for(auto a:w.findChildren<QAction*>())if(a->text()==name){a->trigger();return;}
    REQUIRE(false);
}
static QWidget* overlay(Viewport* v){
    auto tool=v->findChild<QWidget*>("geometryOverlay");
    REQUIRE(tool&&tool->isVisible());return tool;
}
static void draw(Vec3 rotation,bool capture){
    Entity e{uid(),"Base",{},sample::cube,{}};
    e.local.rotationDegrees=rotation;
    auto d=std::make_shared<figures::Definition>();d->base.width=d->base.depth=4;
    e.building.emplace().figure=d;
    Scene scene(uid(),{e});
    MainWindow w(scene);w.resize(1320,800);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    v->setView(rotation[0]==90?View::Front:View::Top);v->selectionRequested(e.id);
    auto click=[&](Point p){
        auto px=v->screenRing({mapped(scene.modelMatrix(e.id),p)}).first().toPoint();
        QTest::mouseClick(overlay(v),Qt::LeftButton,{},px);
    };
    run(w,"Dibujar sobre cara…");
    click({0,0,0});click({-1,0,-1});
    if(capture){
        auto p=v->screenRing({mapped(scene.modelMatrix(e.id),{1,0,1})}).first().toPoint();
        auto tool=overlay(v);
        QMouseEvent move(QEvent::MouseMove,QPointF(p),QPointF(tool->mapToGlobal(p)),Qt::NoButton,Qt::NoButton,{});
        QApplication::sendEvent(tool,&move);QTest::qWait(200);
        REQUIRE(w.grab().save("Plano-CON21.png"));
    }
    QTimer::singleShot(100,&w,[]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());REQUIRE(dlg);
        dlg->findChild<QComboBox*>("figureKind")->setCurrentIndex(1);
        dlg->accept();
    });
    click({1,0,1});
    REQUIRE(scene.entities().size()==2);
    auto& child=scene.entities().back();
    REQUIRE(child.parent.empty()&&child.id!=e.id);
    REQUIRE(child.building->figure->kind==figures::Kind::Extruded);
    auto a=scene.worldMatrix(e.id),b=scene.worldMatrix(child.id);
    for(int k:{1,5,9})REQUIRE(std::abs(a[k]-b[k])<1e-5);
    run(w,"Deshacer");REQUIRE(scene.entities().size()==1);
    run(w,"Rehacer");REQUIRE(scene.entities().size()==2);
}
static void anchor(){
    Entity a{uid(),"Origen",{},sample::cube,{}},b{uid(),"Destino",{},sample::cube,{}};
    a.local.position={-2,0,0};b.local.position={2,0,0};
    auto d=std::make_shared<figures::Definition>();d->base.width=d->base.depth=2;
    a.building.emplace().figure=d;b.building.emplace().figure=d;
    Scene scene(uid(),{a,b});MainWindow w(scene);w.resize(1280,800);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();v->setView(View::Top);v->selectionRequested(a.id);
    for(auto p:Ring{{-1,0,-1},{-1,0,0},{0,0,0},{-1,0,.5}}){
        run(w,"Anclar por puntos…");
        auto tool=v->findChild<QWidget*>("anchorOverlay");REQUIRE(tool);
        auto click=[&](Point q){QTest::mouseClick(tool,Qt::LeftButton,{},v->screenRing({q}).first().toPoint());};
        click({-1,0,-1});
        QTimer::singleShot(80,&w,[]{
            auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            REQUIRE(box&&box->windowTitle()=="Anclar por puntos");box->button(QMessageBox::Yes)->click();
        });
        click(mapped(scene.worldMatrix(b.id),p));
        REQUIRE(positionOf(scene.entity(a.id).local,{1,0,-1})==positionOf(b.local,p));
        REQUIRE(scene.entity(b.id).local.position==b.local.position);
        run(w,"Deshacer");
        REQUIRE(!scene.entity(a.id).local.constructed);
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    }
}
static void direct(bool capture){
    Entity e{uid(),"Prisma",{},sample::cube,{}};
    auto d=std::make_shared<figures::Definition>();d->kind=figures::Kind::Extruded;
    d->base.width=d->base.depth=3;
    e.building.emplace().figure=d;e.building->faces[0].tint="#ee8844";
    Scene scene(uid(),{e});
    scene.space.supports.push_back({uid(),e.id,{},"Tapa","face",figures::topFace(*d),{}});
    auto support=scene.space.supports.front().id;
    MainWindow w(scene);w.resize(1280,800);w.show();w.activateWindow();
    REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();v->setView(View::Top);v->selectionRequested(e.id);
    auto answer=[&](bool yes){
        QTimer::singleShot(100,&w,[yes]{
            auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());REQUIRE(box);
            box->button(yes?QMessageBox::Yes:QMessageBox::Cancel)->click();
        });
    };
    answer(false);run(w,"Convertir a geometría editable…");
    REQUIRE(!scene.entity(e.id).building->figure->direct);
    answer(true);run(w,"Convertir a geometría editable…");
    REQUIRE(scene.entity(e.id).building->figure->direct);
    run(w,"Deshacer");REQUIRE(!scene.entity(e.id).building->figure->direct);
    run(w,"Rehacer");REQUIRE(scene.entity(e.id).building->figure->direct);
    run(w,"Vértices");
    auto multi=overlay(v);
    for(auto p:figures::topFace(*d)){
        auto pixel=v->screenRing({p}).first().toPoint();
        QTest::mouseClick(multi,Qt::LeftButton,Qt::ControlModifier,pixel);
    }
    QTimer::singleShot(100,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());REQUIRE(dlg);
        auto fields=dlg->findChildren<QDoubleSpinBox*>();REQUIRE(fields.size()==4);
        fields[1]->setValue(.5);
        answer(true);dlg->accept();
    });
    QTest::keyClick(multi,Qt::Key_Return);
    REQUIRE(scene.space.supports.front().points[0][1]==1.5);
    run(w,"Deshacer");REQUIRE(scene.space.supports.front().points[0][1]==1);
    QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    run(w,"Caras");
    auto center=v->screenRing({{0,1,0}}).first().toPoint();
    QTimer::singleShot(100,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());REQUIRE(dlg);
        auto combo=dlg->findChildren<QComboBox*>().first();
        combo->setCurrentText("Extruir cara");REQUIRE(combo->currentText()=="Extruir cara");
        if(capture)REQUIRE(dlg->grab().save("Extrusion-CON21.png"));
        answer(true);dlg->accept();
    });
    QTest::mouseClick(overlay(v),Qt::LeftButton,{},center);
    REQUIRE(scene.entity(e.id).building->figure->direct->faces.size()==10);
    REQUIRE(scene.entity(e.id).building->faces[0].tint=="#ee8844");
    REQUIRE(scene.space.supports.front().id==support&&scene.space.supports.front().points[0][1]==2);
    run(w,"Deshacer");REQUIRE(scene.space.supports.front().points[0][1]==1);
    run(w,"Rehacer");REQUIRE(scene.space.supports.front().points[0][1]==2);
}
static void copyCheck(QString base){
    Entity e{uid(),"Bloque",{},sample::cube,{}};
    auto d=std::make_shared<figures::Definition>();d->kind=figures::Kind::Extruded;
    e.building.emplace().figure=d;
    Scene initial(uid(),{e});
    auto path=base+"/Original";
    Store::create(path,"Original");
    {
        Store store;store.open(path);store.saveScene({store.project.id,"Bloque",initial,{},{},5});
    }
    auto scene=sample::makeScene();
    MainWindow w(scene);w.resize(1280,800);w.show();
    REQUIRE(QTest::qWaitForWindowExposed(&w));REQUIRE(w.switchProject(path));
    auto v=w.findChild<Viewport*>();v->selectionRequested(e.id);
    QTimer::singleShot(100,&w,[]{
        auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());REQUIRE(box);
        box->button(QMessageBox::Yes)->click();
    });
    run(w,"Convertir a geometría editable…");
    REQUIRE(scene.entity(e.id).building->figure->direct);
    for(bool accept:{false,true}){
        QStringList titles;
        QTimer timer;
        QObject::connect(&timer,&QTimer::timeout,[&]{
            if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())){
                titles<<box->windowTitle();
                if(auto b=box->button(accept?QMessageBox::Yes:QMessageBox::Cancel))b->click();
                else box->accept();
            }
        });
        timer.start(20);run(w,"Guardar escena");timer.stop();
        REQUIRE(titles.contains("Guardar copia v5"));
        auto copies=QDir(base).entryList({"Original-v5-*"},QDir::Dirs);
        REQUIRE(copies.size()==int(accept));
        Store old;old.open(path,true);
        REQUIRE(!old.document(initial.id()).scene.entity(e.id).building->figure->direct);
        if(accept){
            Store copy;copy.open(base+"/"+copies.front(),true);
            REQUIRE(copy.document(initial.id()).scene.entity(e.id).building->figure->direct);
        }
    }
}
static void verifyDemo(QString path){
    using namespace en::grid;
    Store reader;reader.open(path,true);
    REQUIRE(reader.project.scenes.size()==11);
    for(int i=1;i<=9;++i){
        auto scene=reader.project.scenes[i].scene;
        auto prepared=prepareCertified(scene,"demo",{1,1});
        Walker profile{.2,1.7,45,1,std::sqrt(2.),true,true,{}};
        Exploration actor(prepared,profile);
        auto a=prepared[0].owner.surface,b=prepared[1].owner.surface;
        REQUIRE(actor.place(a,-.875,.5));
        bool crossed=true;
        for(int j=0;j<12;++j)if(!actor.move(.125,0)){crossed=false;break;}
        REQUIRE(crossed==(i!=7));
        if(crossed)REQUIRE(actor.surface()==b);
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        std::atomic_bool stop{false};
        auto cells=generate(frame,prepared,stop);if(i<=7)REQUIRE(cells.status.ready());
        auto net=buildNetwork(prepared,cells,assess(prepared,cells,stop),profile,stop);
        Address from{a,{-1,0}},to{b,{0,0}};
        if(i!=7)REQUIRE(!net.route(from,to).empty()&&!net.route(to,from).empty());
        if(i==1||i==2){
            Address high{prepared[2].owner.surface,{4,0}};
            REQUIRE(!net.route(from,high).empty()&&!net.route(high,from).empty());
        }
        std::cout<<i<<" OK"<<std::endl;
        if(i==1||i==2||i==6||i>=8){
            MainWindow w(scene);w.resize(1320,800);w.show();
            REQUIRE(QTest::qWaitForWindowExposed(&w));
            QTest::qWait(200);REQUIRE(w.grab().save(QString("Contacto%1-CON21.png").arg(i)));
        }
    }
}
int main(int argc,char** argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;REQUIRE(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    QTimer watchdog;
    QObject::connect(&watchdog,&QTimer::timeout,[]{
        if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))std::cerr<<box->text().toStdString()<<std::endl;
        std::exit(2);
    });
    watchdog.start(60000);
    copyCheck(temp.path());
    if(argc==2)verifyDemo(QString::fromLocal8Bit(argv[1]));
    draw({},false);draw({90,0,0},false);draw({25,0,0},false);draw({25,37,17},argc==2);
    anchor();direct(argc==2);
    if(argc==2){
        auto scene=sample::makeScene();
        MainWindow w(scene);w.resize(1320,800);w.show();
        REQUIRE(QTest::qWaitForWindowExposed(&w));
        REQUIRE(w.switchProject(QString::fromLocal8Bit(argv[1])));
        QTest::qWait(500);REQUIRE(w.grab().save("Taller-CON21.png"));
    }
}
