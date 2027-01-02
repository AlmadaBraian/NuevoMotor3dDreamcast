#include "store/SceneCodec.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QElapsedTimer>
#include <QStorageInfo>
#include <QDirIterator>
#include <QUuid>
#include <QFile>
#include <iostream>
#include <windows.h>
#include <psapi.h>
using namespace en;
using Obj=QJsonObject;
static QElapsedTimer total;
static qint64 rss(){
    PROCESS_MEMORY_COUNTERS p{};
    check(GetProcessMemoryInfo(GetCurrentProcess(),&p,sizeof p));
    return p.WorkingSetSize/1024;
}
static void guard(){
    check(total.elapsed()<600000&&rss()<786432&&QStorageInfo(QDir::tempPath()).bytesAvailable()>4LL*1024*1024*1024,
          "Límite preventivo de tiempo, memoria o espacio");
}
static QString uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces);}
static Uuid fresh(){return uid().toStdString();}
static void row(const char* series,int n,const char* phase,int rep,double ms,qint64 bytes=0,qint64 allocated=0){
    std::cout<<series<<','<<n<<','<<phase<<','<<rep<<','<<ms<<','<<rss()<<','<<bytes<<','<<allocated<<std::endl;
}
template<class F> static double timeMs(F run){
    guard();
    QElapsedTimer clock;clock.start();run();return clock.nsecsElapsed()/1e6;
}
static QString scenePath(QString root){
    auto rev=decode(read(root+"/project.json"))["scenes"].toArray().at(0).toObject()["revision"].toString();
    return root+"/"+rev+"/scene.json";
}
static void catalog(int n){
    QTemporaryDir tmp;check(tmp.isValid());auto root=tmp.path()+"/C";
    Store::create(root,"Sintético",true);
    auto path=root+"/catalog.json";
    auto doc=decode(read(path));
    QJsonArray entries;QByteArray data;QString target;
    auto elapsed=timeMs([&]{
        for(int i=0;i<n;i++){
            target=uid();
            entries.append(Obj{{"id",target},{"digest",hash(target.toUtf8())}});
        }
        doc["resources"]=entries;data=QJsonDocument(doc).toJson();
    });
    row("index",n,"generate_encode",0,elapsed,data.size());
    // Fixture exclusivamente de metadatos. No se publica como catálogo utilizable.
    for(int rep=1;rep<=3;rep++){
        auto file=root+"/fixture"+QString::number(rep);
        auto t=timeMs([&]{en::write(file,data);});
        row("index",n,"flush_file",rep,t,data.size());
        if(rep==1){
            check(QFile::remove(path)&&QFile::rename(file,path));
        }
        QByteArray buffer;
        t=timeMs([&]{buffer=read(path);});row("index",n,"read",rep,t,buffer.size());
        t=timeMs([&]{check(decode(buffer)==doc);});row("index",n,"decode_compare",rep,t);
        Store::File f;
        t=timeMs([&]{f=loadAuthority(root,"catalog",{},true);});row("index",n,"open_validate",rep,t);
        auto a=f.json["resources"].toArray();check(a.size()==n);
        int count=0;
        t=timeMs([&]{for(int r=0;r<10;r++)for(auto item:a)if(item.toObject()["id"]==target){count++;break;}});
        check(count==10);row("index",n,"linear_last",rep,t/10);
    }
}
static void scenes(int n){
    QTemporaryDir tmp;check(tmp.isValid());auto root=tmp.path()+"/P";
    Store::create(root,"Escala");
    Store s;s.open(root);
    MeshRef shared{fresh(),fresh()};
    std::vector<Entity> items;
    auto t=timeMs([&]{
        for(int i=0;i<n;i++){
            Entity e{fresh(),"Baliza",i%5?items.back().id:Uuid{},shared,{{float(i%100),0,1}}};
            e.instance.id=fresh();items.push_back(std::move(e));
        }
    });
    row("scene",n,"generate",0,t);
    SceneDocument d{s.project.id,"Escala",Scene(fresh(),std::move(items))};
    for(int rep=1;rep<=3;rep++){
        d.name=std::to_string(rep);
        t=timeMs([&]{s.saveScene(d);});
        row("scene",n,rep==1?"create":"save",rep,t,QFileInfo(scenePath(root)).size());
        Store r;
        t=timeMs([&]{r.open(root,true);});
        row("scene",n,"open_validate",rep,t);
        auto& loaded=r.document(d.scene.id()).scene;
        check(loaded.entities().size()==size_t(n));
        int hits=0;
        t=timeMs([&]{for(auto& e:d.scene.entities())hits+=loaded.entity(e.id).instance.id==e.instance.id;});
        check(hits==n);row("scene",n,"lookup_all",rep,t);
        t=timeMs([&]{for(auto& e:loaded.entities())check(!r.issue(e).isEmpty());});
        row("scene",n,"resolve_unlinked_all",rep,t);
        auto f=r.manifest;
        t=timeMs([&]{check(readScenes(f).size()==1);});row("scene",n,"validate_revisions",rep,t);
    }
}
static void revisions(){
    QTemporaryDir tmp;check(tmp.isValid());auto root=tmp.path()+"/P";
    Store::create(root,"Medición");
    Store s;s.open(root);
    SceneDocument d{s.project.id,"Serie",Scene(fresh(),{{fresh(),"Cubo",{},sample::cube,{}}})};
    double elapsed=0;
    for(int i=1;i<=1000;i++){
        Transform t;t.position[0]=float(i);
        d.scene.setTransform(d.scene.entities()[0].id,t);
        elapsed+=timeMs([&]{s.saveScene(d);});
        if(i==10||i==100||i==1000){
            qint64 bytes=0,allocated=0;int count=0;
            QDirIterator it(root,{"scene.json"},QDir::Files,QDirIterator::Subdirectories);
            while(it.hasNext()){
                auto path=QDir::toNativeSeparators(it.next());
                bytes+=it.fileInfo().size();count++;
                DWORD size=GetCompressedFileSizeW(reinterpret_cast<LPCWSTR>(path.utf16()),nullptr);
                check(size!=INVALID_FILE_SIZE);allocated+=size;
            }
            check(i==count);
            row("revisions",i,"save_cumulative",1,elapsed,bytes,allocated);
        }
    }
}
static void real(){
    QTemporaryDir tmp;check(tmp.isValid());auto root=tmp.path()+"/Real",cat=root+"/C";
    Store::create(root,"Real");Store::create(cat,"Puerto",true);
    {
        Store s;s.open(root);s.link(cat);
        for(int i=1;i<=20;i++){
            QString path=MODELS_DIR "/Faro.glb";
            QMap<QString,QByteArray> bytes;
            auto m=readGltf(path,s.project.catalogs[1].id,&bytes);
            auto ms=timeMs([&]{s.publish(m,path,bytes);});
            row("textured",i,"import_commit",1,ms);
        }
        s.checkpoint=[](QString phase){if(phase=="published")throw std::runtime_error("test");};
        try{s.save("Otro");}catch(const std::exception&){}
        check(QFileInfo::exists(root+"/journal.json"));
    }
    for(int rep=1;rep<=3;rep++){
        Store s;
        auto t=timeMs([&]{s.open(root);});
        check(s.project.catalogs[1].resources.size()==20&&s.project.writable);
        row("textured",20,rep==1?"recover_open":"open",rep,t);
        auto& list=s.project.catalogs[1].resources;
        t=timeMs([&]{for(auto& r:list){
            auto m=Store::rebuild(cat+"/"+QString::fromStdString(r.ref.resource),r);
            check(m->nodes.size()==r.preview->nodes.size());
        }});
        row("textured",20,"rebuild_all",rep,t);
        Entity e{};e.mesh=list.back().ref;
        t=timeMs([&]{for(int i=0;i<10000;i++)check(s.issue(e).isEmpty());});
        row("textured",20,"resolve_10000",rep,t);
    }
}
static void recovery(){
    QTemporaryDir tmp;check(tmp.isValid());auto root=tmp.path()+"/P";Store::create(root,"Inicio");
    for(int i=1;i<=3;i++){
        {Store s;s.open(root);
         s.checkpoint=[](QString phase){if(phase=="publish")throw std::runtime_error("test");};
         try{s.save("Ensayo");}catch(const std::exception&){}
        }
        check(QFileInfo::exists(root+"/journal.json"));
        Store s;
        auto t=timeMs([&]{s.open(root);});
        check(s.project.writable&&!QFileInfo::exists(root+"/journal.json"));
        row("manifest",1,"recover_open",i,t);
    }
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);total.start();
    MEMORYSTATUSEX m{};m.dwLength=sizeof(m);GlobalMemoryStatusEx(&m);
    std::cerr<<"RAM MiB "<<m.ullTotalPhys/1048576<<std::endl;
    std::cout<<"series,n,operation,iteration,ms,working_set_KiB,logical_bytes,win_file_bytes"<<std::endl;
    for(int n:{100,1000,10000,50000})catalog(n);
    for(int n:{100,1000,10000})scenes(n);
    recovery();real();revisions();
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
