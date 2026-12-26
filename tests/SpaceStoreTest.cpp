#include "store/SceneCodec.h"
#include "scene/Spatial.h"
#include <QtCore>
#include <iostream>
#include <windows.h>
#include <psapi.h>

using namespace en;
static Uuid key(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static Support platform(double y,std::string title){
    return {key(),"","",title,"manual",{{-4,y,-3},{4,y,-3},{4,y,3},{-4,y,3}},{}};
}
static SceneDocument example(Store& store){
    SceneDocument d{store.project.id,"Puente y calle",Scene(key(),{})};
    for(int i=0;i<3;i++){
        auto v=platform(i*3-2,"Apoyo "+std::to_string(i+1));
        v.level=key();
        d.scene.space.floors.push_back({v.level,"Nivel "+std::to_string(i+1),double(i*3-2),{}});
        if(i==1){
            v.points={{-1,1,-5},{1,1,-5},{1,1,5},{-1,1,5}};
            v.cuts.push_back({key(),false,{{-.8,1,1},{.8,1,1},{.8,1,2},{-.8,1,2}}});
        }
        if(i==2)v.cuts.push_back({key(),true,{{-2,4,-2},{2,4,-2},{2,4,2},{-2,4,2}}});
        d.scene.space.supports.push_back(v);
    }
    auto r=platform(0,"Rampa");
    r.points={{1,1,-1},{4,-2,-1},{4,-2,1},{1,1,1}};
    d.scene.space.supports.push_back(r);
    return d;
}
static void child(QStringList args,int code){
    QProcess p;p.start(QCoreApplication::applicationFilePath(),args);
    check(p.waitForFinished(60000)&&p.exitCode()==code,"Proceso hijo inesperado");
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    auto args=app.arguments();
    if(argc>2){
        QString root=args[2];
        if(args[1]=="example"){
            Store::create(root,"Alturas 7C");Store s;s.open(root);s.saveScene(example(s));return 0;
        }
        Store s;s.open(root);
        auto d=s.project.scenes.front();
        if(args[1]=="verify"){
            check(d.version==2&&d.scene.space.supports.size()==4);
            return 0;
        }
        d.version=2;d.scene.space.supports.push_back(platform(1,"Nueva"));
        s.checkpoint=[&](QString phase){if(phase==args[1])TerminateProcess(GetCurrentProcess(),71);};
        s.saveScene(d,true);return 2;
    }
    QTemporaryDir temp;check(temp.isValid());
    auto root=temp.path()+"/demo";
    child({"example",root},0);child({"verify",root},0);
    for(QString phase:{"prepared","replacing","published","verifying"}){
        auto folder=temp.path()+"/"+phase;
        Store::create(folder,"Mixto");
        QByteArray other,neighbor;
        QString path;
        auto parent=key(),entity=key();
        {
            Store s;s.open(folder);
            SceneDocument d{s.project.id,"Original",Scene(key(),{{parent,"Padre",{},{},{}},{entity,"Hijo",parent,sample::cube,{{1,2,3}}}}),{parent},{entity},1};
            s.saveScene(d);
            d.name="Edición v1";s.saveScene(d);
            s.saveScene(example(s));
            other=s.manifest.snapshot;
            path=folder+"/"+decode(other)["scenes"].toArray().at(1)["revision"].toString()+"/scene.json";
            neighbor=read(path);
            d.version=2;
            try{s.saveScene(d);return 3;}catch(const std::exception&){}
            check(read(folder+"/project.json")==other);
        }
        child({phase,folder},71);
        for(int pass=0;pass<2;pass++){
            Store s;s.open(folder);
            int version=phase=="published"||phase=="verifying"?2:1;
            auto& d=s.project.scenes.front();
            check(read(path)==neighbor&&d.name=="Edición v1");
            check(d.scene.entity(entity).parent==parent&&d.scene.entity(entity).local.position[2]==3);
            check(d.hidden.count(parent)&&d.locked.count(entity)&&d.scene.entity(entity).mesh==sample::cube);
            check(s.manifest.state.writable&&d.version==version&&d.scene.space.supports.size()==size_t(version-1));
            check(s.manifest.json["scenes"].toArray().at(1)==decode(other)["scenes"].toArray().at(1));
            check(QDir(folder).entryList({"backup-*.json"},QDir::Files).size()==1);
            check(read(folder+"/"+QDir(folder).entryList({"backup-*.json"},QDir::Files).front())==other);
            std::cout<<phase.toStdString()<<" pass "<<pass<<" v"<<version<<" backup OK neighbor OK\n";
        }
    }
    Store store;store.open(root);
    auto copy=store.duplicate(store.project.scenes.front().scene.id(),"Copia");
    store.saveScene(copy);
    auto bad=copy;bad.scene.space.supports[0].id=store.project.scenes[0].scene.space.supports[0].id;
    try{store.saveScene(bad);return 4;}catch(const std::exception&){}
    std::cout<<"count,save_ms,open_ms,bytes,revisions,total_bytes,working_set_bytes\n";
    for(int count:{10,100,1000}){
        while(int(copy.scene.space.supports.size())<count)
            copy.scene.space.supports.push_back(platform(copy.scene.space.supports.size(),"Plano"));
        QElapsedTimer timer;timer.start();store.saveScene(copy);
        auto save=timer.nsecsElapsed();timer.restart();
        Store reader;reader.open(root,true);auto open=timer.nsecsElapsed();
        check(int(reader.document(copy.scene.id()).scene.space.supports.size())==count);
        QDirIterator it(root,{"scene.json"},QDir::Files,QDirIterator::Subdirectories);
        int rev=0; qint64 total=0;
        while(it.hasNext()){it.next();rev++;total+=it.fileInfo().size();}
        PROCESS_MEMORY_COUNTERS info{};
        check(GetProcessMemoryInfo(GetCurrentProcess(),&info,sizeof(info)));
        auto path=root+"/"+store.manifest.json["scenes"].toArray().at(1)["revision"].toString()+"/scene.json";
        std::cout<<count<<","<<save/1e6<<","<<open/1e6<<","<<QFileInfo(path).size()<<","<<rev<<","<<total<<","<<info.WorkingSetSize<<"\n";
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
