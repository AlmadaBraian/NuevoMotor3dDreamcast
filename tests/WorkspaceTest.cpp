#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
#ifdef Q_OS_WIN
#include <windows.h>
#include <psapi.h>
#endif
using namespace en;
#define REQUIRE(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Uuid uuid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static void populate(QString path){
    Store s;s.open(path);
    auto doc=s.project.scenes.front();
    auto list=doc.scene.entities();
    auto space=doc.scene.space;
    auto find=[&](std::string label){
        for(auto& e:list)if(e.name==label)return e;
        throw std::runtime_error(label);
    };
    list.erase(std::remove_if(list.begin(),list.end(),[](auto& item){return item.name=="Vigía · UV en pausa";}),list.end());
    auto tile=find("Piso oeste");
    auto wall=find("Muro continuo");
    auto add=[&](Entity e,QString label,Vec3 p,float yaw=0){
        e.id=uuid();e.name=label.toStdString();e.local.position=p;e.local.rotationDegrees[1]=yaw;
        list.push_back(e);return e.id;
    };
    auto high=add(tile,"Plataforma alta",{9,1.5f,0});
    auto platform=space.supports.front();
    platform.id=uuid();platform.anchor=high;platform.name="Altillo";
    space.supports.push_back(platform);
    space.supports.front().cuts.push_back({uuid(),false,{{-.8,0,-2.4},{.8,0,-2.4},{.8,0,-.8},{-.8,0,-.8}}});
    for(float x:{-4.f,0.f,11.f})add(wall,"Muro lateral",{x, x==11?1.5f:0.f,-1},90);
    add(wall,"Fondo alto",{9,1.5f,-3});
    add(wall,"Frente alto",{9,1.5f,3});
    Entity cam{};cam.camera.emplace();cam.local.rotationDegrees[0]=-22;
    add(cam,"Cámara del taller",{2,5,10});
    add(cam,"Cámara del altillo",{9,6,10});
    doc.scene=Scene(doc.scene.id(),list);doc.scene.space=space;
    s.saveScene(doc);
}
static void run(QString root){
    auto scene=sample::makeScene();
    MainWindow w(scene);w.resize(1400,840);
    if(!root.isEmpty()){
        populate(root+"/Taller");
        REQUIRE(w.switchProject(root+"/Taller"));
        REQUIRE(scene.space.supports.size()>=4);
    }
    w.show();REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto view=w.findChild<Viewport*>();
    auto command=[&](QString id){auto a=w.findChild<QAction*>(id);REQUIRE(a);a->trigger();};
    auto before=scene.entities().size();
    for(auto a:w.findChildren<QAction*>())REQUIRE(!a->text().startsWith("Asignar materiales por cara"));
    QTest::qWait(250);REQUIRE(view->ready());
    for(int n:{1,2,4}){
        command("views"+QString::number(n));REQUIRE(view->viewCount()==n);
        QTest::qWait(180);
        auto frame=view->grabFramebuffer();REQUIRE(!frame.isNull());
        if(!root.isEmpty()){
            REQUIRE(frame.save(root+"/Capturas/Visor"+QString::number(n)+".png"));
            REQUIRE(w.screen()->grabWindow(w.winId()).save(root+"/Capturas/"+QString::number(n)+".png"));
        }
        QElapsedTimer timer;timer.start();
        for(int i=0;i<12;i++)REQUIRE(!view->grabFramebuffer().isNull());
        std::cout<<n<<" vistas, "<<frame.width()<<" x "<<frame.height()<<", "<<timer.elapsed()/12.<<" ms/frame"<<std::endl;
#ifdef Q_OS_WIN
        PROCESS_MEMORY_COUNTERS counters{};
        if(K32GetProcessMemoryInfo(GetCurrentProcess(),&counters,sizeof counters))
            std::cout<<"Working set MiB "<<counters.WorkingSetSize/1048576.<<std::endl;
#endif
        if(!root.isEmpty())QTest::qWait(600);
    }
    auto sz=static_cast<QWidget*>(view)->size();
    for(int i=0;i<4;i++){
        QPoint at(sz.width()*(1+2*(i%2))/4,sz.height()*(1+2*(i/2))/4);
        auto old=view->workspace()["views"].toList();
        QTest::mousePress(view,Qt::MiddleButton,{},at);
        QTest::mouseMove(view,at+QPoint(20,12));
        QTest::mouseRelease(view,Qt::MiddleButton,{},at+QPoint(20,12));
        REQUIRE(view->activePane()==i&&int(view->camera().mode())==i);
        auto changed=view->workspace()["views"].toList();
        for(int j=0;j<4;j++)REQUIRE((old[j]!=changed[j])==(j==i));
        view->views(0);REQUIRE(view->size()==sz);view->views(0);REQUIRE(view->size()!=sz);
    }
    auto rendered=view->grabFramebuffer();
    auto style=[&](QString label){
        for(auto a:w.findChildren<QAction*>())if(a->text()==label){a->trigger();return;}
        throw std::runtime_error("visualización");
    };
    style("Alámbrico");
    auto lines=view->grabFramebuffer();
    auto unchanged=QRect(0,0,rendered.width()/2-3,rendered.height()/2-3);
    REQUIRE(rendered!=lines&&rendered.copy(unchanged)==lines.copy(unchanged));
    style("Sólido");REQUIRE(view->grabFramebuffer()!=lines);
    style("Texturizado");
    auto history=[&](QString label){
        for(auto a:w.findChildren<QAction*>())if(a->text()==label){REQUIRE(a->isEnabled());a->trigger();return;}
        throw std::runtime_error("historial");
    };
    for(int i:{1,2,3}){
        view->configure({PlacementMode::Grid,0,.5f,false});
        view->arm(&view->catalog().front());
        QPoint at(sz.width()*(1+2*(i%2))/4,sz.height()*(1+2*(i/2))/4);
        QTest::mouseClick(view,Qt::LeftButton,{},at);
        REQUIRE(view->activePane()==i&&scene.entities().size()==before+1);
        auto entity=scene.entities().back();
        REQUIRE(entity.building&&entity.building->figure);
        REQUIRE(std::abs(entity.local.position[i==1?1:i==2?2:0])<.0001);
        history("Deshacer");REQUIRE(scene.entities().size()==before);
        history("Rehacer");REQUIRE(scene.entities().back().id==entity.id);
        history("Deshacer");
    }
    int hits=0;QObject::connect(view,&Viewport::selectionRequested,&w,[&]{++hits;});
    view->setTool(Tool::Move);
    QTest::mouseClick(view,Qt::LeftButton,{},QPoint(sz.width()/4,sz.height()*3/4));
    REQUIRE(view->activePane()==2&&hits==1);
    auto docks=w.findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly);
    command("resourcesAction");QTest::qWait(100);
    docks=w.findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly);REQUIRE(docks.size()==5);
    auto menu=w.findChild<QMenu*>("viewMenu");REQUIRE(menu);
    auto first=w.findChild<QDockWidget*>("hierarchyDock");
    for(auto d:docks){
        auto a=d->objectName()=="library"?w.findChild<QAction*>("resourcesAction"):d->toggleViewAction();
        REQUIRE(menu->actions().contains(a));
        if(d->isHidden())a->trigger();
        d->raise();QTest::qWait(70);REQUIRE(!d->isHidden());
        d->setFloating(true);REQUIRE(d->isFloating());
        d->setFloating(false);REQUIRE(!d->isFloating());
        a->trigger();REQUIRE(d->isHidden());a->trigger();REQUIRE(!d->isHidden());
        if(d!=first)w.tabifyDockWidget(first,d);
    }
    REQUIRE(w.tabifiedDockWidgets(first).size()==4);
    first->raise();QTest::qWait(100);
    if(!root.isEmpty())REQUIRE(w.screen()->grabWindow(w.winId()).save(root+"/Capturas/Paneles.png"));
    auto accept=[&](bool save){
        QTimer::singleShot(180,&w,[=]{
            auto d=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if(d){if(save)d->setTextValue("Mi espacio");d->accept();}
        });
        command(save?"saveSpace":"loadSpace");
    };
    accept(true);command("preset0");REQUIRE(view->viewCount()==1&&w.tabifiedDockWidgets(first).empty());
    accept(false);REQUIRE(view->viewCount()==4&&w.tabifiedDockWidgets(first).size()==4);
    REQUIRE(scene.entities().size()==before);
    w.close();
    MainWindow again(scene);again.show();QTest::qWait(240);
    REQUIRE(again.findChild<Viewport*>()->viewCount()==4);
    auto restored=again.findChild<QDockWidget*>("hierarchyDock");
    REQUIRE(again.tabifiedDockWidgets(restored).size()==4);
    REQUIRE(!restored->visibleRegion().isEmpty());
    again.close();
}
int main(int argc,char** argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;REQUIRE(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    try{run(qEnvironmentVariable("EN_UI01"));}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}
