#include "store/SceneCodec.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <QUuid>
#include <iostream>
#include <windows.h>
using namespace en;
using Obj=QJsonObject;
#define REQUIRE(x) check(bool(x),QString("Línea %1: ").arg(__LINE__)+#x)
template<class F> static void fails(F run){
    bool rejected=false;
    try{run();}catch(const std::exception&){rejected=true;}
    REQUIRE(rejected);
}
static Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static QByteArray json(Obj o){return QJsonDocument(o).toJson();}
static void put(QString path,QByteArray bytes){
    QFile f(path);REQUIRE(f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size());
}
static QString pending(QString root){
    return root+"/"+id(decode(read(root+"/journal.json"))["op"])+".next";
}
static void interrupt(QString root,QString fault){
    Store::create(root,"Anterior");
    auto doc=root+"/project.json",journal=root+"/journal.json";
    const auto previous=read(doc);
    {
        Store s;s.open(root);
        s.checkpoint=[&](QString phase){
            if(phase=="preparing"&&fault=="space"){
                en::write(pending(root),"{");
                throw std::system_error(std::make_error_code(std::errc::no_space_on_device));
            }
            if(phase=="registered"&&fault=="access")
                throw std::system_error(std::make_error_code(std::errc::permission_denied));
            if(phase!="prepared")return;
            auto path=pending(root);
            if(fault=="missing")REQUIRE(QFile::remove(path));
            if(fault=="damaged")put(path,"?");
            if(fault=="journal")put(journal,"{");
            if(fault=="old")put(path+".old","old?");
            if(fault=="retry" || fault=="interference")throw std::runtime_error("interrupción");
        };
        fails([&]{s.save("Otro");});
        REQUIRE(read(doc)==previous&&!s.manifest.state.writable&&QFile::exists(journal));
        fails([&]{s.save("Nuevo");});
    }
    if(fault=="retry"||fault=="interference"){
        Store s;
        s.checkpoint=[&](QString phase){
            if(phase!="recover-final")return;
            if(fault=="retry")throw std::runtime_error("denegado");
            put(journal,"interferencia");
        };
        s.open(root);
        REQUIRE(!s.project.writable&&QFile::exists(journal));
    }
    Store s;s.open(root);
    auto blocked=fault=="journal"||fault=="old"||fault=="interference";
    REQUIRE(read(doc)==previous&&s.project.writable!=blocked&&QFile::exists(journal)==blocked);
    REQUIRE(!s.project.diagnostic.empty());
    std::cout<<"fault,"<<fault.toStdString()<<","<<(blocked?"blocked":"prior")<<std::endl;
}
static void compatibility(QString root){
    Store::create(root,"Anterior");
    auto doc=root+"/project.json";
    auto initial=read(doc);
    {Store s;s.open(root);REQUIRE(!s.manifest.json.contains("scenes")&&initial==read(doc));}
    auto base=decode(initial);
    auto reject=[&](QByteArray data){
        put(doc,data);fails([&]{Store s;s.open(root);});REQUIRE(read(doc)==data);
    };
    for(auto v:{0,2}){auto o=base;o["version"]=v;reject(json(o));}
    for(QString key:{"id","name","type","links","version"}){
        auto o=base;o[key]=QJsonValue::Null;reject(json(o));o.remove(key);reject(json(o));
    }
    auto o=base;o["id"]="x";reject(json(o));
    o=base;o["type"]="scene";reject(json(o));
    o=base;o["links"]=QJsonArray{base["links"].toArray().first(),base["links"].toArray().first()};reject(json(o));
    reject(QByteArray(initial).insert(1,"\"i\\u0064\":null,"));
    reject(initial.left(initial.size()/2));
    put(doc,initial);
    {Store s;s.open(root);s.saveScene({s.project.id,"Una",Scene(fresh(),{{fresh(),"Raíz",{},sample::cube,{}}})});}
    base=decode(read(doc));auto entry=base["scenes"].toArray().first().toObject();
    auto path=root+"/"+id(entry["revision"])+"/scene.json";
    auto scene=decode(read(path));auto entity=scene["entities"].toArray().first().toObject();
    auto fixture=[&](Obj row,bool extended=false){
        auto d=scene;d["entities"]=QJsonArray{row};
        auto bytes=json(d);entry["digest"]=hash(bytes);base["scenes"]=QJsonArray{entry};
        put(doc,json(base));put(path,bytes);
        if(!extended){fails([&]{Store s;s.open(root);});return;}
        Store s;s.open(root);REQUIRE(!s.project.writable);
        auto& original=s.project.scenes.at(0);
        fails([&]{s.duplicate(original.scene.id(),"Otra");});
        fails([&]{s.removeScene(original.scene.id());});fails([&]{s.saveScene(original);});
        REQUIRE(read(path)==bytes&&read(doc)==json(base));
    };
    for(auto scale:{0.,-1.,1.e-280,1.e308}){
        auto row=entity,local=row["local"].toObject();
        local["scale"]=QJsonArray{scale,1,1};row["local"]=local;fixture(row);
    }
    for(QString key:{"editor","components","local","name","id"}){
        auto row=entity;row.remove(key);fixture(row);row[key]=QJsonValue::Null;fixture(row);
    }
    {auto missing=entity;missing.remove("parent");fixture(missing);}
    auto row=entity;auto components=row["components"].toObject();
    auto primitive=components["primitive"].toObject();
    primitive["resource"]="bad";components["primitive"]=primitive;row["components"]=components;fixture(row);
    row=entity;auto local=row["local"].toObject();local["future"]=Obj{{"n",12}};
    row["local"]=local;fixture(row,true);
    std::cout<<"compatibility,documents,ok"<<std::endl;
}
static void compare(const Resource& r,const StaticModel& m){
    REQUIRE(m.ref==r.ref);
    size_t count=0;
    auto verify=[&](std::string kind,const auto& items){
        int i=0;
        for(const auto& item:items){
            auto& pair=r.mapping.at(kind+"/"+std::to_string(i++));
            REQUIRE(pair.parent==item.id.parent&&pair.local==item.id.local);
            count++;
        }
    };
    verify("node",m.nodes);verify("mesh",m.meshes);verify("material",m.materials);verify("image",m.images);
    REQUIRE(count==r.mapping.size()&&r.mapping.count("material/0"));
}
static void identities(QString root){
    Store::create(root,"Serie");
    auto cat=root+"/Puerto";
    Store::create(cat,"Puerto",true);
    std::vector<Resource> before;
    Uuid project,catalog;
    auto key=fresh();
    std::vector<Entity> entities;
    {
        Store s;s.open(root);s.link(cat);project=s.project.id;catalog=s.project.catalogs[1].id;
        for(QString path:{MODELS_DIR "/Faro.gltf",MODELS_DIR "/Faro.glb",MODELS_DIR "/Faro.gltf"}){
            QMap<QString,QByteArray> files;
            auto m=readGltf(path,catalog,&files);s.publish(m,path,files);
            entities.push_back({fresh(),"Faro",{},m.ref,{},{fresh(),{}}});
        }
        before=s.project.catalogs.at(1).resources;
        REQUIRE(before.size()==3&&before[0].ref.resource!=before[2].ref.resource);
        for(auto& [k,v]:before[0].mapping)REQUIRE(before[2].mapping.at(k).local!=v.local);
        s.saveScene({project,"Inicial",Scene(key,entities)});
        auto dup=s.duplicate(key,"Copia");
        s.checkpoint=[](QString phase){if(phase=="published")throw std::runtime_error("corte");};
        fails([&]{s.saveScene(dup);});
    }
    auto verify=[&]{
        Store s;s.open(root);REQUIRE(s.project.id==project && s.project.writable);
        auto& c=s.project.catalogs.at(1);
        REQUIRE(c.id==catalog && c.resources.size()==before.size() && s.project.scenes.size()==2);
        for(size_t i=0;i<before.size();i++){
            auto& r=c.resources[i];auto& source=before[i];
            REQUIRE(r.ref==source.ref && r.digest==source.digest && r.originals==source.originals);
            compare(source,*r.preview);
            compare(source,*Store::rebuild(cat+"/"+QString::fromStdString(r.ref.resource),r));
            auto& a=s.document(key).scene.entities()[i];auto& b=s.project.scenes[1].scene.entities()[i];
            REQUIRE(a.id==entities[i].id && a.instance.id==entities[i].instance.id && a.mesh==source.ref);
            REQUIRE(a.mesh==b.mesh&&a.id!=b.id&&a.instance.id!=b.instance.id&&s.issue(a).isEmpty());
        }
    };
    verify();verify();
    {
        Store s;s.open(root);
        QString path=MODELS_DIR "/Faro.glb";QMap<QString,QByteArray> files;
        auto m=readGltf(path,catalog,&files);
        auto prior=read(cat+"/catalog.json");
        s.checkpoint=[&](QString phase){
            if(phase=="replacing")put(cat+"/"+QString::fromStdString(m.ref.resource)+"/original/Faro.glb","alterado");
        };
        fails([&]{s.publish(m,path,files);});
        REQUIRE(!s.project.catalogs[1].writable&&s.project.writable&&read(cat+"/catalog.json")==prior);
    }
    verify();
    auto base=cat+"/"+QString::fromStdString(before[0].ref.resource);
    auto doc=base+"/resource.json",index=cat+"/catalog.json";
    auto contents=read(doc),manifest=read(index);
    auto unavailable=[&](QString why){
        Store s;s.open(root);auto d=s.document(key);auto& e=d.scene.entities()[0];
        REQUIRE(e.mesh==entities[0].mesh&&e.id==entities[0].id&&e.instance.id==entities[0].instance.id);
        REQUIRE(s.issue(e)==why);s.saveScene(d);
    };
    for(QString file:{"/original/Faro.gltf","/original/Faro.bin","/original/Mosaico.png","/resource.json"}){
        auto p=base+file;auto b=read(p);
        REQUIRE(QFile::remove(p));unavailable("Modelo no reconstruible");put(p,b);
    }
    auto image=base+"/original/Mosaico.png";auto original=read(image);
    put(image,"cambio");unavailable("Modelo no reconstruible");put(image,original);
    for(QString fault:{"missing","mapping","profile"}){
        auto m=decode(manifest);
        auto list=m["resources"].toArray();
        if(fault=="missing")list.removeAt(0);
        else{
            auto o=decode(contents);
            if(fault=="mapping"){
                auto parts=o["parts"].toObject();parts.remove("node/0");o["parts"]=parts;
            }else o["profile"]="static-9";
            put(doc,json(o));
            auto row=list.at(0).toObject();row["digest"]=hash(json(o));list.replace(0,row);
        }
        m["resources"]=list;put(index,json(m));
        unavailable(fault=="profile"?"Recurso incompatible":fault=="missing"?"Recurso no encontrado":"Modelo no reconstruible");
        put(index,manifest);put(doc,contents);
    }
    REQUIRE(QFile::remove(index));unavailable("Catálogo no disponible");put(index,manifest);
    verify();
    std::cout<<"identity,all-parts,ok"<<std::endl;
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);QTemporaryDir t;REQUIRE(t.isValid());
    for(QString f:{"space","access","missing","damaged","old","journal","retry","interference"})
        interrupt(t.path()+"/"+f,f);
    compatibility(t.path()+"/Compat");identities(t.path()+"/Identity");
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
