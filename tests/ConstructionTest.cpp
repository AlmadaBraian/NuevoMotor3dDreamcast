#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include "scene/Spatial.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Uuid uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static Finish texture(bool wall){
    QImage image(128,128,QImage::Format_RGB32);
    image.fill(QColor("#223345"));
    QPainter p(&image);
    for(int r=0;r<4;r++)for(int i=-1;i<4;i++){
        QRect tile(i*(wall?64:32)+(wall?r%2*32:0),32*r,wall?62:30,30);
        p.fillRect(tile,QColor(wall?"#da865e":"#87b9bd").lighter(92+(r+i+2)%4*5));
        p.setPen(QColor(wall?"#efb28a":"#b5d4cf"));p.drawLine(tile.topLeft(),tile.topRight());
    }
    p.end();
    QByteArray data;QBuffer out(&data);out.open(QIODevice::WriteOnly);CHECK(image.save(&out,"PNG"));
    return {"#ffffff",wall?"Arcilla":"Baldosas",data.toBase64().toStdString(),2,1,0};
}
static Scene example(){
    Entity floor{uid(),"Piso · patio",{},sample::cube,{{0,-.0625f,0},{},{6.3f,.125,6}}};
    floor.building.emplace().faces[0]=texture(false);
    Entity wall{uid(),"Pared · obstáculo",{},sample::cube,{{1.5,1,0},{0,90,0},{3,2,.25}}};
    auto& b=wall.building.emplace();
    b.wall=true;b.faces.fill(texture(true));b.exclusion=uid();
    auto decor=wall;decor.id=uid();decor.name="Pared · decorativa";
    decor.local.position={-1.5,.375,0};decor.local.scale[1]=.75;
    decor.building->exclusion.clear();
    for(auto& m:decor.building->faces)m.tint="#74eaff";
    Scene s(uid(),{floor,wall,decor});
    s.space.supports.push_back({uid(),floor.id,{},"Patio","face",
        {{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{{b.exclusion,false,{}}}});
    refreshConstruction(s);validate(s);return s;
}
// Deliberately exercise both the binary64 narrowing and the non-exact product.
static void checkMovement(const Scene& scene,bool blocked){
    using namespace en::grid;
    auto input=prepareCertified(scene,"test",{1,1});
    CHECK(input.size()==1&&input.front().ready());
    auto id=input.front().owner.surface;
    Walker profile{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
    Exploration actor(input,profile);
    CHECK(actor.place(id,0,0));
    CHECK(actor.move(2,0)==!blocked);
    CHECK(actor.place(id,1.5,0)==!blocked);
    CHECK(actor.place(id,-2,.5));
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto grid=generate(frame,input,stop);
    CHECK(grid.status.ready());
    auto access=assess(input,grid,stop);
    auto net=buildNetwork(input,grid,access,profile,stop);
    CHECK(net.unavailable.empty()&&net.places.count({id,{0,0}}));
    CHECK(net.places.count({id,{1,0}})==size_t(!blocked));
    auto& cell=access.cells.at({id,{1,0}});
    CHECK(cell.center==(blocked?CenterAccess::Blocked:CenterAccess::Clear));
    CHECK(cell.restrictedArea&&((cell.restrictedArea->value!="0")==blocked));
    if(blocked)CHECK(!cell.central.empty()&&cell.central.front().exclusion==scene.space.supports[0].cuts[0].id);
}
int main(int argc,char** argv)try{
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTimer watchdog;
    QObject::connect(&watchdog,&QTimer::timeout,[]{
        if(auto w=QApplication::activeModalWidget()){
            std::cerr<<w->windowTitle().toStdString()<<std::endl;
            if(auto box=qobject_cast<QMessageBox*>(w))std::cerr<<box->text().toStdString()<<std::endl;
            std::exit(1);
        }
    });
    watchdog.start(30000);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto root=qEnvironmentVariable("EN_CON1_SAMPLE",temp.path()+"/Patio");
    auto scene=example();
    for(float size:{6.f,6.3f,8.f}){
        auto test=scene;
        auto floor=test.entities().front();
        floor.local.scale={size,.125f,size};
        test.setTransform(floor.id,floor.local);
        refreshConstruction(test);
        checkMovement(test,true);
    }
    auto path=QCoreApplication::applicationDirPath()+"/Vigia.glb";
    Store::create(root,"Patio CON-1");
    {
        Store s;s.open(root);
        Store::create(root+"/Recursos","Recursos",true);
        s.link(root+"/Recursos");
        QMap<QString,QByteArray> files;
        auto model=readGltf(path,s.project.catalogs.at(1).id,&files);
        s.publish(model,path,files);
        s.saveScene({s.project.id,"Patio · dos paredes",scene,{},{},3});
    }
    {
        Store s;s.open(root);
        auto& saved=s.document(scene.id()).scene;
        CHECK(saved.entities()[0].building->faces[0].png==texture(false).png);
        CHECK(saved.space.supports.front().cuts.size()==1);
        auto copy=s.duplicate(scene.id(),"Copia");
        refreshConstruction(copy.scene);validate(copy.scene);
        CHECK(copy.scene.entities()[1].building->exclusion!=scene.entities()[1].building->exclusion);
        scene=saved;
    }
    MainWindow w(scene);w.resize(1320,800);w.show();w.activateWindow();
    CHECK(QTest::qWaitForWindowExposed(&w));
    if(qEnvironmentVariableIsSet("EN_CON1_PREVIOUS")){
        // Use a disposable copy of the CAM-8 portable project.
        CHECK(w.switchProject(qEnvironmentVariable("EN_CON1_PREVIOUS")));
        CHECK(w.windowTitle().contains("Encuadres sobre el patio"));
        CHECK(scene.entities().size()>=3&&scene.entities().front().camera.has_value());
        CHECK(w.findChild<Viewport*>()->ready());
        std::cout<<"CAM-8 OK"<<std::endl;
    }
    CHECK(w.switchProject(root));
    CHECK(scene.entities().size()==3);
    auto v=w.findChild<Viewport*>();
    auto action=[&](QString text){
        for(auto a:w.findChildren<QAction*>())if(a->text()==text)return a;
        throw std::runtime_error(text.toStdString());
    };
    bool capture=qEnvironmentVariableIsSet("EN_CON1_CAPTURE");
    if(capture){QTest::qWait(250);CHECK(w.grab().save("patio.png"));}
    auto configure=[&](bool accept){
        QTimer::singleShot(150,[&,accept]{
            auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            CHECK(d);
            d->findChild<QDoubleSpinBox*>("pieceLength")->setValue(2);
            d->findChild<QComboBox*>("pieceTexture")->setCurrentIndex(1);
            d->findChild<QDoubleSpinBox*>("pieceRepeat")->setValue(3);
            if(capture&&d->findChild<QComboBox*>("pieceLink")->currentIndex())CHECK(d->grab().save("acabado.png"));
            if(accept)d->accept();else d->reject();
        });
    };
    action("Superior")->trigger();
    action("Piso rectangular")->trigger();
    configure(true);
    for(Point p:Ring{{-2,0,-1},{2,0,1}})
        QTest::mouseClick(v,Qt::LeftButton,{},v->screenRing({p}).front().toPoint());
    CHECK(scene.entities().size()==4);
    CHECK(scene.entities().back().building->faces[0].repeat==3);
    CHECK(scene.entities().back().local.scale[0]==2);
    configure(false);action("Editar pieza y materiales…")->trigger();
    action("Deshacer")->trigger();CHECK(scene.entities().size()==3);
    action("Rehacer")->trigger();CHECK(scene.entities().size()==4);
    action("Deshacer")->trigger();
    auto id=scene.entities()[1].id;
    auto before=scene.space.supports[0].cuts[0].points;
    auto owner=scene.space.supports[0].id;
    auto toggleWall=[&](int index){
        emit v->selectionRequested(id);
        QTimer::singleShot(100,[index]{
            auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            CHECK(dialog);
            dialog->findChild<QComboBox*>("pieceLink")->setCurrentIndex(index);
            dialog->accept();
        });
        action("Editar pieza y materiales…")->trigger();
        CHECK(scene.space.supports[0].id==owner);
        checkMovement(scene,index!=0);
    };
    checkMovement(scene,true);
    toggleWall(0);toggleWall(1);
    action("Deshacer")->trigger();checkMovement(scene,false);
    action("Rehacer")->trigger();checkMovement(scene,true);
    action("Deshacer")->trigger();action("Deshacer")->trigger();
    emit v->selectionRequested(scene.entities().front().id);
    QTimer::singleShot(100,[]{
        auto dialog=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        CHECK(dialog&&dialog->textValue()=="Desvincular");dialog->accept();
    });
    action("Eliminar")->trigger();
    CHECK(scene.space.supports[0].id==owner&&scene.space.supports[0].anchor.empty());
    checkMovement(scene,true);
    action("Piso rectangular")->trigger();configure(true);
    for(Point p:Ring{{-2,0,-1},{2,0,1}})
        QTest::mouseClick(v,Qt::LeftButton,{},v->screenRing({p}).front().toPoint());
    CHECK(scene.entities().size()==3&&scene.space.supports[0].id==owner);
    checkMovement(scene,true);
    action("Deshacer")->trigger();action("Deshacer")->trigger();
    CHECK(scene.space.supports[0].anchor==scene.entities().front().id);
    checkMovement(scene,true);
    emit v->selectionRequested(id);
    configure(true);action("Editar pieza y materiales…")->trigger();
    CHECK(scene.space.supports[0].cuts[0].points!=before);
    action("Deshacer")->trigger();CHECK(scene.space.supports[0].cuts[0].points==before);
    emit v->selectionRequested(id);
    action("Eliminar")->trigger();
    CHECK(scene.space.supports[0].cuts.empty());
    action("Deshacer")->trigger();
    CHECK(scene.space.supports[0].cuts[0].points==before);
    watchdog.start();
    action("Pared recta")->trigger();
    auto file=temp.path()+"/source.png";
    QImage source(32,16,QImage::Format_RGB32);
    source.fill(Qt::yellow);CHECK(source.save(file));
    QTimer::singleShot(120,[&]{
        auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        CHECK(d);
        d->findChild<QComboBox*>("pieceLink")->setCurrentIndex(1);
        QTimer::singleShot(100,[&]{
            auto chooser=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
            CHECK(chooser);
            chooser->setDirectory(temp.path());
            chooser->findChild<QLineEdit*>("fileNameEdit")->setText("source.png");
            CHECK(QFileInfo(chooser->selectedFiles().value(0))==QFileInfo(file));
            static_cast<QDialog*>(chooser)->accept();
        });
        for(auto button:d->findChildren<QPushButton*>())if(button->text()=="Importar…")button->click();
        d->accept();
    });
    for(Point p:Ring{{-1,0,-2},{1,0,-2}})
        QTest::mouseClick(v,Qt::LeftButton,{},v->screenRing({p}).front().toPoint());
    CHECK(scene.entities().size()==4&&scene.space.supports[0].cuts.size()==2);
    CHECK(scene.entities().back().building->faces[0].label=="source.png");
    checkMovement(scene,true);
    {
        using namespace en::grid;
        auto p=prepareCertified(scene,"test",{2,2});
        Exploration actor(p,{.25,1.75,45,1,1.414,true,true,{}});
        CHECK(actor.place(owner,0,0)&&!actor.move(0,-2.6));
    }
    CHECK(QImage(file).pixelColor(0,0)==Qt::yellow);
    action("Deshacer")->trigger();
    CHECK(scene.space.supports[0].cuts.size()==1);
    emit v->selectionRequested(scene.entities().back().id);
    configure(true);action("Editar pieza y materiales…")->trigger();
    CHECK(w.windowTitle().contains(" *"));
    w.findChild<QToolButton*>("tacticalToggle")->click();
    auto characters=w.findChild<QComboBox*>("characterModel");
    CHECK(characters&&characters->count()>=2);
    CHECK(characters->currentIndex()==0);
    w.findChild<QPushButton*>("switchMode")->click();
    QTest::qWait(150);
    auto overlay=v->grabFramebuffer();
    bool marker=false;
    for(int y=0;y<overlay.height();++y)for(int x=0;x<overlay.width();++x)
        marker|=overlay.pixel(x,y)==qRgb(255,230,154);
    CHECK(marker);
    if(capture)CHECK(overlay.save("marcador.png"));
    characters->setCurrentIndex(1);
    CHECK(v->tactical->character());
    watchdog.stop();
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto view=game->findChild<Viewport*>("gameViewport");
    game->activateWindow();view->setFocus();
    CHECK(QTest::qWaitFor([&]{return view->hasFocus();},4000));
    auto actor=[&]{return view->tactical->character();};
    CHECK(actor());
    if(capture){QTest::qWait(250);CHECK(view->grabFramebuffer().save("juego.png"));}
    QTest::keyPress(view,Qt::Key_D);
    CHECK(QTest::qWaitFor([&]{return actor()->local.position[0]>.5;},4000));
    QTest::qWait(1200);QTest::keyRelease(view,Qt::Key_D);
    CHECK(actor()->local.position[0]<1.5);
    QTest::keyPress(view,Qt::Key_A);
    CHECK(QTest::qWaitFor([&]{return actor()->local.position[0]<-1.7;},5000));
    QTest::keyRelease(view,Qt::Key_A);
    game->findChild<QPushButton*>("switchMode")->click();
    CHECK(QTest::qWaitFor([&]{return game->findChild<QLabel*>("motionGuide")->text().contains("destinos");},15000));
    CHECK(scene.space.supports[0].cuts[0].points==before);
    auto point=view->screenRing({{-.5,0,.5}}).front().toPoint();
    QTest::mouseClick(view,Qt::LeftButton,{},point);
    auto confirm=game->findChild<QPushButton*>("motionConfirm");
    CHECK(confirm->isEnabled());confirm->click();
    CHECK(QTest::qWaitFor([&]{return game->findChild<QLabel*>("motionGuide")->text().contains("Llegaste");},6000));
    CHECK(actor()->local.position[0]==-.5f);
    CHECK(scene.entities().back().local.scale[0]==2);
    std::cout<<"CON-1 OK\n";return 0;
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}
