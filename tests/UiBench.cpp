#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "store/SceneCodec.h"
#include <QtWidgets>
#include <QtTest/QTest>
#include <iostream>
#include <windows.h>
#include <psapi.h>
using namespace en;

static Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static qint64 rss(){
    PROCESS_MEMORY_COUNTERS p{};
    check(GetProcessMemoryInfo(GetCurrentProcess(),&p,sizeof p));
    return p.WorkingSetSize/1024;
}
// Simular colecciones ya publicadas con recursos completos y UUID independientes.
// La generación sintética se restringe a una raíz temporal nueva.
static int models(QString root){
    QElapsedTimer total;total.start();
    auto guard=[&]{check(total.elapsed()<300000 && rss()<786432 &&
        QStorageInfo(root).bytesAvailable()>4LL*1024*1024*1024,"Límite preventivo");};
    guard();
    auto path=QFileInfo("tests/models/Faro.glb").absoluteFilePath();
    auto project=root+"/Modelos",cat=project+"/C";
    Store::create(project,"Ensayo");Store::create(cat,"C",true);
    {
        Store s;s.open(project);s.link(cat);
        QMap<QString,QByteArray> data;
        auto m=readGltf(path,s.project.catalogs.at(1).id,&data);
        s.publish(m,path,data);
    }
    auto index=decode(read(cat+"/catalog.json"));
    auto list=index["resources"].toArray();
    auto source=cat+"/"+id(list.at(0).toObject()["id"]);
    auto o=decode(read(source+"/resource.json"));
    auto glb=read(source+"/original/Faro.glb");
    auto parts=o["parts"].toObject();
    auto keys=parts.keys();
    std::cout<<"resources,iteration,generate_extra_ms,open_rebuild_ms,register_thumbnail_ms,working_set_KiB,manifest_bytes"<<std::endl;
    for(int n:{100,1000}){
        guard();
        QElapsedTimer t;t.start();
        while(list.size()<n){
            if(list.size()%25==0)guard();
            auto key=QString::fromStdString(fresh());
            o["id"]=key;
            for(auto k:keys)parts[k]=QString::fromStdString(fresh());
            o["parts"]=parts;
            auto bytes=QJsonDocument(o).toJson();
            auto dir=cat+"/"+key;
            check(QDir().mkpath(dir+"/original"));
            QFile file(dir+"/resource.json"),asset(dir+"/original/Faro.glb");
            check(file.open(QIODevice::WriteOnly|QIODevice::NewOnly)&&file.write(bytes)==bytes.size());
            check(asset.open(QIODevice::WriteOnly|QIODevice::NewOnly)&&asset.write(glb)==glb.size());
            list.append(QJsonObject{{"id",key},{"digest",hash(bytes)}});
        }
        index["resources"]=list;
        auto data=QJsonDocument(index).toJson();
        QFile file(cat+"/catalog.json");
        check(file.open(QIODevice::WriteOnly)&&file.write(data)==data.size());file.close();
        double gen=t.nsecsElapsed()/1e6;
        for(int rep=1;rep<=(n==100?3:2);rep++){
            guard();
            Store s;t.restart();s.open(project,true);double ms=t.nsecsElapsed()/1e6;
            auto& resources=s.project.catalogs.at(1).resources;
            check(resources.size()==size_t(n));
            Scene empty(fresh(),{});Viewport view(empty);
            t.restart();
            for(auto& r:resources){
                check(!r.preview->images.empty());
                view.registerModel("Faro",r.preview);
            }
            double reg=t.nsecsElapsed()/1e6;
            check(view.icons.size()==n);
            std::cout<<n<<','<<rep<<','<<(rep==1?gen:0)<<','<<ms<<','<<reg<<','<<rss()<<','<<data.size()<<std::endl;
        }
    }
    return 0;
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);app.setStyleSheet(applicationStyle);
    QTemporaryDir tmp;check(tmp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    if(app.arguments().contains("--models"))return models(tmp.path());
    QElapsedTimer total;total.start();
    std::cout<<"entities,iteration,open_ms,first_event_ms,draw_readback_ms,library_ms,working_set_KiB"<<std::endl;
    for(int n:{100,1000,10000}){
        auto root=tmp.path()+"/P"+QString::number(n);
        Store::create(root,"Interfaz");
        {
            Store s;s.open(root);
            std::vector<Entity> items;
            for(int i=0;i<n;i++){
                Entity e{fresh(),"Cubo",i%5?items.back().id:Uuid{},sample::cube,{}};
                if(e.parent.empty())e.local.position={float((i/5)%40)-20,0,float(i/200)-10};
                else e.local.position[1]=.6f;
                items.push_back(e);
            }
            s.saveScene({s.project.id,"Densa",Scene(fresh(),std::move(items))});
        }
        for(int rep=1;rep<=3;rep++){
            check(rss()<786432&&total.elapsed()<180000);
            Scene scene(fresh(),{});MainWindow w(scene);w.resize(1280,760);w.show();
            check(QTest::qWaitForWindowExposed(&w));
            auto* view=w.findChild<Viewport*>();
            QElapsedTimer t;t.start();
            double delay=-1;
            QTimer::singleShot(0,&w,[&]{delay=t.nsecsElapsed()/1e6;});
            check(w.switchProject(root)&&scene.entities().size()==size_t(n));
            double open=t.nsecsElapsed()/1e6;
            QCoreApplication::processEvents();check(delay>=0);
            t.restart();check(!view->grabFramebuffer().isNull());
            double draw=t.nsecsElapsed()/1e6;
            t.restart();
            for(auto* a:w.findChildren<QAction*>())if(a->text()=="Biblioteca")a->trigger();
            auto* library=w.findChild<QWidget*>("library");check(library&&QTest::qWaitForWindowExposed(library));
            double lib=t.nsecsElapsed()/1e6;
            std::cout<<n<<','<<rep<<','<<open<<','<<delay<<','<<draw<<','<<lib<<','<<rss()<<std::endl;
            library->close();w.close();
        }
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
