#include "store/SceneCodec.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QStorageInfo>
#include <QJsonArray>
#include <QProcess>
#include <QFile>
#include <QDir>
#include <QThread>
#include <QElapsedTimer>
#include <QUuid>
#include <iostream>
#include <windows.h>
using namespace en;
#define REQUIRE(x) check(bool(x),QString("Línea %1: ").arg(__LINE__)+#x)
static Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static void pauseChild(){
    std::cout<<"READY"<<std::endl;
    QThread::sleep(45);
    throw std::runtime_error("Timeout de coordinación");
}
static void start(QProcess& p,QString root,QString action,QString phase={}){
    auto env=QProcessEnvironment::systemEnvironment();
    env.insert("EN_TEST_ROOT",root);
    p.setProcessEnvironment(env);
    p.setProcessChannelMode(QProcess::MergedChannels);
    p.start(QCoreApplication::applicationFilePath(),{"child",root,action,phase});
    REQUIRE(p.waitForStarted(10000));
    QByteArray log;
    while(!log.contains("READY")){
        if(!p.waitForReadyRead(15000)){
            std::cerr<<log.constData()<<p.readAll().constData();throw std::runtime_error("Hijo sin barrera");
        }
        log+=p.readAll();
    }
}
static void terminateTest(QProcess& child){
    REQUIRE(child.state()==QProcess::Running);
    child.kill();
    REQUIRE(child.waitForFinished(10000));
    REQUIRE(child.exitStatus()==QProcess::CrashExit || child.exitCode()!=0);
}
static void importFaro(Store& s){
    QString path=MODELS_DIR "/Faro.gltf";QMap<QString,QByteArray> data;
    auto model=readGltf(path,s.project.catalogs.at(1).id,&data);
    s.publish(model,path,data);
}
static void child(QString root,QString action,QString phase){
    auto probe=[&](QString p){if(p==phase)pauseChild();};
    if(action=="project"||action=="catalog"){
        Store::create(root,"Creado",action=="catalog",probe);return;
    }
    if(action=="lock"){
        auto file=QDir::toNativeSeparators(root);
        HANDLE h=CreateFileW(reinterpret_cast<LPCWSTR>(file.utf16()),GENERIC_READ,
             phase=="read"?FILE_SHARE_READ:0,nullptr,OPEN_EXISTING,0,nullptr);
        REQUIRE(h!=INVALID_HANDLE_VALUE);pauseChild();
    }
    Store s;s.checkpoint=probe;s.open(root,action=="reader");
    if(action=="reader"||action=="writer"){
        REQUIRE(s.project.writable==(action=="writer"));
        REQUIRE(s.project.catalogs.at(1).writable==(action=="writer"));pauseChild();
    }else if(action=="manifest")s.save("Nuevo");
    else if(action=="link"||action=="locate")
        s.link(root+"/C",action=="locate"?s.project.catalogs.at(1).id:Uuid{});
    else if(action=="import")importFaro(s);
    else if(action=="create")s.saveScene({s.project.id,"Nueva",Scene(fresh(),{})});
    else if(action!="recover"){
        auto d=s.project.scenes.at(0);
        if(action=="delete")s.removeScene(d.scene.id());
        else if(action=="duplicate")s.saveScene(s.duplicate(d.scene.id(),"Copia"));
        else{
            if(action=="rename")d.name="Otro";
            else {Transform t;t.position[0]=17;d.scene.setTransform(d.scene.entities()[0].id,t);}
            s.saveScene(d);
        }
    }
}
static void prepare(QString root,QString action){
    if(action=="project"||action=="catalog")return;
    Store::create(root,"Base");
    Store s;s.open(root);
    if(action=="link"||action=="import"||action=="locate"||action=="shared"){
        Store::create(root+"/C","C",true);
        if(action!="link")s.link(root+"/C");
    }else if(action!="manifest" && action!="create")
        s.saveScene({s.project.id,"Inicial",Scene(fresh(),{{fresh(),"Cubo",{},sample::cube,{}}})});
}
static void state(Store& s,QString action,bool after){
    if(action=="manifest")REQUIRE(s.project.name==(after?"Nuevo":"Base"));
    else if(action=="link")REQUIRE(s.project.catalogs.size()==size_t(after?2:1));
    else if(action=="locate")REQUIRE(s.project.catalogs.at(1).readable==after);
    else if(action=="import"){
        const auto& list=s.project.catalogs.at(1).resources;
        REQUIRE(list.size()==size_t(after));
        if(after)REQUIRE(list.front().preview && list.front().originals.size()==3);
    }else if(action=="create")REQUIRE(s.project.scenes.size()==size_t(after));
    else if(action=="duplicate")REQUIRE(s.project.scenes.size()==size_t(1+after));
    else if(action=="delete")REQUIRE(s.project.scenes.size()==size_t(!after));
    else if(action=="rename")REQUIRE(s.project.scenes.at(0).name==(after?"Otro":"Inicial"));
    else REQUIRE(s.project.scenes.at(0).scene.entities().at(0).local.position[0]==(after?17:0));
}
static void crash(QString op,QString phase){
    QTemporaryDir temp;REQUIRE(temp.isValid());
    auto root=temp.path()+"/P";
    prepare(root,op);
    if(op=="locate"){
        // Construir un vínculo desplazado mediante operaciones reales.
        REQUIRE(QDir().rename(root+"/C",root+"/Anterior"));
        {Store s;s.open(root);s.link(root+"/Anterior",s.project.catalogs.at(1).id);}
        REQUIRE(QDir().rename(root+"/Anterior",root+"/C"));
    }
    auto initial=op=="project"||op=="catalog";
    bool after=phase=="published"||phase=="verifying"||phase=="finalizing"||phase=="cleanup";
    QProcess p;start(p,root,op,phase);
    if(!initial){
        Store reader;reader.open(root,true);state(reader,op,after);
        REQUIRE(!reader.project.writable);
    }
    terminateTest(p);
    if(initial){
        REQUIRE(QFileInfo::exists(root)==after);
        if(after){
            auto f=loadAuthority(root,op,{},false);
            REQUIRE(!f.state.writable && f.state.readable && QFile::exists(root+"/creation.json"));
        }else REQUIRE(QDir(temp.path()).entryList({"P.new-*"},QDir::Dirs).size()==1 || phase=="before");
    }else{
        for(int i=0;i<2;i++){
            Store s;s.open(root);
            REQUIRE(s.project.writable);
            if(op=="import")REQUIRE(s.project.catalogs[1].writable);
            state(s,op,after);
            REQUIRE(!QFile::exists(root+"/journal.json")&&!QFile::exists(root+"/C/journal.json"));
        }
    }
    std::cout<<op.toStdString()<<','<<phase.toStdString()<<','<<(after?(initial?"blocked":"new"):"old")<<std::endl;
}
static void interruptedRecovery(){
    for(QString point:{"publish","published"}){
        QTemporaryDir tmp;REQUIRE(tmp.isValid());auto root=tmp.path()+"/P";prepare(root,"save");
        QProcess p;start(p,root,"save",point);terminateTest(p);
        auto journal=read(root+"/journal.json");
        for(QString step:{"recover-read","recover-verify","recover-final"}){
            QProcess next;start(next,root,"recover",step);terminateTest(next);
            REQUIRE(read(root+"/journal.json")==journal);
        }
        Store s;s.open(root);state(s,"save",point=="published");
        REQUIRE(s.project.writable&&!QFile::exists(root+"/journal.json"));
        std::cout<<"recover,"<<point.toStdString()<<",repeat-ok"<<std::endl;
    }
}
template<class F>static void fails(F f){
    bool failed=false;try{f();}catch(const std::exception&){failed=true;}REQUIRE(failed);
}
static void concurrency(){
    QTemporaryDir tmp;REQUIRE(tmp.isValid());auto root=tmp.path()+"/MixedCase";
    prepare(root,"shared");
    auto other=tmp.path()+"/Second";Store::create(other,"Segundo");
    {Store s;s.open(other);s.link(root+"/C");}
    auto copy=tmp.path()+"/Copy";Store::create(copy,"Réplica");
    REQUIRE(QDir().mkdir(copy+"/C"));
    for(QString name:{"catalog.json","writer"})REQUIRE(QFile::copy(root+"/C/"+name,copy+"/C/"+name));
    {Store s;s.open(copy);s.link(copy+"/C");}
    QProcess owner,r1,r2;
    start(owner,root,"writer");start(r1,root,"reader");start(r2,root,"reader");
    for(auto alias:{root,root.toUpper(),root+"/C/.."}){
        Store second;second.open(alias);
        REQUIRE(!second.project.writable && !second.project.catalogs[1].writable);
        fails([&]{second.save("Inválido");});fails([&]{importFaro(second);});
    }
    for(auto path:{other,copy}){
        Store s;s.open(path);
        REQUIRE(s.project.writable && !s.project.catalogs[1].writable);
        s.save("Independiente");fails([&]{importFaro(s);});
    }
    terminateTest(owner);
    {Store s;s.open(root);REQUIRE(s.project.writable&&s.project.catalogs.at(1).writable);
     s.save("Recuperado");importFaro(s);}
    terminateTest(r1);terminateTest(r2);
    auto alias=tmp.path()+"/Alias";
    if(CreateSymbolicLinkW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(alias).utf16()),
        reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(root).utf16()),3)){
        fails([&]{Store s;s.open(alias);});
        REQUIRE(QDir().rmdir(alias));std::cout<<"symlink,open,rejected"<<std::endl;
    }else std::cout<<"symlink,skip,"<<GetLastError()<<std::endl;
    std::cout<<"concurrency,readers-writers,ok"<<std::endl;
    for(QString phase:{"read","deny"}){
        QProcess lock;start(lock,root+"/project.json","lock",phase);
        if(phase=="read"){
            Store s;s.open(root);fails([&]{s.save("No autorizado");});
            REQUIRE(QFile::exists(root+"/journal.json"));
        }else fails([&]{Store s;s.open(root);});
        terminateTest(lock);
        Store s;s.open(root);REQUIRE(s.project.writable && s.project.name=="Recuperado");
    }
    {QProcess lock;start(lock,root+"/C/catalog.json","lock","deny");
     Store s;s.open(root);REQUIRE(!s.project.catalogs.at(1).readable);terminateTest(lock);}
    std::cout<<"locks,replace-read,ok"<<std::endl;
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    if(argc==5&&QString(argv[1])=="child"){
        auto args=app.arguments();REQUIRE(!args[2].isEmpty() && qEnvironmentVariable("EN_TEST_ROOT")==args[2]);child(args[2],args[3],args[4]);return 2;
    }
    QElapsedTimer timer;timer.start();
    REQUIRE(QStorageInfo(QDir::tempPath()).bytesAvailable()>2LL*1024*1024*1024);
    std::cout<<"operation,phase,result"<<std::endl;
    for(QString op:{"project","catalog","manifest","link","locate","create","save","rename","duplicate","delete","import"}){
        for(QString phase:{"before","registered","preparing","prepared","validating","moving","publish",
                           "replacing","published","verifying","finalizing","cleanup"}){
            if(phase=="moving" && !QStringList{"create","save","rename","duplicate","import"}.contains(op))continue;
            REQUIRE(timer.elapsed()<840000);
            std::cerr<<op.toStdString()<<"/"<<phase.toStdString()<<" ";
            crash(op,phase);
        }
    }
    interruptedRecovery();concurrency();return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
