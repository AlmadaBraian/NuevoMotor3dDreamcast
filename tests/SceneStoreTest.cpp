#include "store/SceneCodec.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QFile>
#include <QDir>
#include <QUuid>
#include <QJsonArray>
#include <QJsonDocument>
#include <iostream>
using namespace en;
#define REQUIRE(x) do{if(!(x))throw std::runtime_error("Fallo en linea "+std::to_string(__LINE__));}while(false)
template<class F> void fails(F fn){try{fn();}catch(const std::exception&){return;}REQUIRE(false);}
static Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static void put(QString path,QByteArray b){
    QFile f(path);REQUIRE(f.open(QIODevice::WriteOnly)&&f.write(b)==b.size());
}
static Entity entity(std::string name,MeshRef ref,Vec3 at={},float yaw=0,float size=1,Uuid parent={}){
    Entity e{fresh(),name,parent,ref,{at,{0,yaw,0},{size,size,size}}};
    if(!ref.resource.empty()&&ref.catalog!=sample::catalog)e.instance.id=fresh();
    return e;
}
static Project example(QString root){
    Store::create(root,"Archipiélago");
    Store s;s.open(root);
    Store::create(root+"/Puerto","Puerto",true);s.link(root+"/Puerto");
    for(QString path:{MODELS_DIR "/Faro.gltf",MODELS_DIR "/Faro.glb"}){
        QMap<QString,QByteArray> files;
        auto model=readGltf(path,s.project.catalogs[1].id,&files);
        s.publish(model,path,files);
    }
    auto& models=s.project.catalogs[1].resources;
    auto group=entity("Muelle",{}, {},12);
    auto base=entity("Pedestal",sample::cylinder,{0,.6f,0},0,1.2f,group.id);
    auto lamp=entity("Linterna",sample::cube,{0,1,0},30,.92f,base.id);
    auto cap=entity("Cúpula",sample::sphere,{0,.68f,0},0,.8f,lamp.id);
    auto hidden=entity("Reserva",sample::cube,{1,3,1});
    auto floor=entity("Plataforma",sample::cube,{0,-.15f,0},12);
    floor.local.scale={4,.3f,2};
    s.saveScene({s.project.id,"01 · Baliza",Scene(fresh(),{group,base,lamp,cap,floor,hidden}),
                 {hidden.id},{floor.id},1}); // Conservar el caso 6E de v1 sin definiciones espaciales.
    auto a=entity("Faro glTF",models.at(0).ref,{-1.35f,0,0},-18,.9f);
    auto b=entity("Faro GLB",models.at(1).ref,{1.35f,.35f,0},25,.7f);
    s.saveScene({s.project.id,"02 · Puerto",Scene(fresh(),{a,b})});
    auto c=entity("Oeste",a.mesh,{-1.9f,0,0},8,.52f);
    auto d=entity("Centro",a.mesh,{0,0,0},-10,.9f);
    auto e=entity("Este",a.mesh,{1.9f,0,0},28,.55f);
    e.instance.offset.position[1]=.75f;
    s.saveScene({s.project.id,"03 · Canal",Scene(fresh(),{c,d,e}),{},{c.id}});
    return s.project;
}
static void compare(const SceneDocument& a,const SceneDocument& b){
    REQUIRE(a.project==b.project && a.name==b.name && a.scene.id()==b.scene.id());
    REQUIRE(a.hidden==b.hidden&&a.locked==b.locked&&a.scene.entities().size()==b.scene.entities().size());
    for(auto& e:a.scene.entities()){
        auto& f=b.scene.entity(e.id);
        REQUIRE(e.name==f.name && e.mesh==f.mesh && e.parent==f.parent && e.instance.id==f.instance.id);
        REQUIRE(e.local.position==f.local.position && e.local.rotationDegrees==f.local.rotationDegrees &&
                e.local.scale==f.local.scale && e.instance.offset.position==f.instance.offset.position &&
                e.instance.offset.rotationDegrees==f.instance.offset.rotationDegrees &&
                e.instance.offset.scale==f.instance.offset.scale);
        REQUIRE(a.scene.worldMatrix(e.id)==b.scene.worldMatrix(e.id));
        REQUIRE(a.scene.modelMatrix(e.id)==b.scene.modelMatrix(e.id));
    }
}
static void verifyExample(const Project& before,Store& s){
    REQUIRE(s.project.id==before.id && s.project.scenes.size()==3);
    for(auto& d:before.scenes)compare(d,s.document(d.scene.id()));
    auto& resources=s.project.catalogs.at(1).resources;
    REQUIRE(resources.size()==2);
    for(size_t i=0;i<2;i++){
        auto& r=resources[i];
        auto& original=before.catalogs[1].resources[i];
        REQUIRE(!r.preview->images.empty()&&r.ref==original.ref && r.originals==original.originals &&
                r.mapping.size()==original.mapping.size());
        for(auto& [k,v]:r.mapping){
            REQUIRE(v.parent==r.ref.resource && v.local==original.mapping.at(k).local);
        }
        for(size_t n=0;n<r.preview->nodes.size();++n){
            auto& node=r.preview->nodes[n];
            REQUIRE(node.id.local==r.mapping.at("node/"+std::to_string(n)).local);
            REQUIRE(node.parent==original.preview->nodes.at(n).parent);
        }
    }
    auto& items=s.project.scenes[2].scene.entities();
    REQUIRE(items[0].mesh==items[2].mesh && items[0].instance.id!=items[2].instance.id &&
        items[0].instance.offset.position[1]==0 && items[2].instance.offset.position[1]==.75f);
}
static void malformed(QString root){
    auto manifest=root+"/project.json";
    auto original=read(manifest);
    auto o=decode(original);
    auto entries=o["scenes"].toArray();
    auto first=entries.at(0).toObject();
    auto path=root+"/"+first["revision"].toString()+"/scene.json";
    auto bytes=read(path);
    auto replace=[&](QByteArray data){
        put(path,data);first["digest"]=hash(data);entries.replace(0,first);
        o["scenes"]=entries;put(manifest,QJsonDocument(o).toJson());
    };
    auto bad=[&](QByteArray data){replace(data);fails([&]{Store s;s.open(root);});};
    bad("{");
    bad(QByteArray(bytes).insert(1,"\"name\":1,"));
    auto doc=decode(bytes);
    auto rows=doc["entities"].toArray();
    auto row=rows.first().toObject();
    auto changed=[&](QJsonObject r){
        auto copy=doc;
        auto arr=rows;
        arr.replace(0,r);copy["entities"]=arr;
        return QJsonDocument(copy).toJson();
    };
    auto invalid=row;invalid["parent"]=row["id"];bad(changed(invalid));
    invalid["parent"]=QString::fromStdString(fresh());bad(changed(invalid));
    auto local=row["local"].toObject();local["scale"]=QJsonArray{1,0,1};
    invalid=row;invalid["local"]=local;bad(changed(invalid));
    for(auto key:{"version","type","project"}){
        auto broken=doc;broken[key]=2;bad(QJsonDocument(broken).toJson());
    }
    auto future=doc;future["version"]=3;bad(QJsonDocument(future).toJson());
    future["version"]=5;bad(QJsonDocument(future).toJson());
    auto legacy=doc;
    doc["version"]=4;doc["gridMode"]="inherited";doc["space"]=QJsonObject{{"levels",QJsonArray{}},{"surfaces",QJsonArray{}}};
    auto transform=row["local"].toObject();
    QJsonArray zero{"0","0","0"};
    QJsonObject built{{"format",1},{"base",zero},{"pivotLocal",zero},{"terms",QJsonArray{}}};
    transform["constructedPosition"]=built;
    invalid=row;invalid["local"]=transform;bad(changed(invalid));
    transform.remove("position");
    invalid["local"]=transform;replace(changed(invalid));{Store valid;valid.open(root);}
    QJsonArray terms;
    for(int i=0;i<65;i++)terms.append(QJsonObject{});
    built["terms"]=terms;transform["constructedPosition"]=built;
    invalid["local"]=transform;bad(changed(invalid));
    doc=legacy;
    for(bool component:{true,false}){
        auto extended=row;
        if(component)extended["components"]=QJsonObject{{"future",42}};
        else extended["future"]=true;
        auto data=changed(extended);replace(data);
        Store s;s.open(root);REQUIRE(!s.project.writable);
        auto& d=s.project.scenes[0];
        fails([&]{s.saveScene(d);});fails([&]{s.duplicate(d.scene.id(),"Copia");});
        fails([&]{s.removeScene(d.scene.id());});REQUIRE(read(path)==data);
    }
    put(path,bytes);put(manifest,original);
    {Store s;s.open(root);put(path,"alterado");
     fails([&]{s.saveScene(s.project.scenes[0]);});REQUIRE(read(manifest)==original);}
    put(path,bytes);
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    if(argc==2){auto p=example(argv[1]);Store reader;reader.open(argv[1],true);verifyExample(p,reader);return 0;}
    QTemporaryDir temp;REQUIRE(temp.isValid());
    auto root=temp.path()+"/Demo",catalog=root+"/Puerto";
    auto before=example(root);
    auto key=before.scenes[0].scene.id(), empty=fresh();
    {
        Store s;s.open(root);
        verifyExample(before,s);
        auto d=s.document(key);
        d.name="Renombrada";s.saveScene(d);
        auto copy=s.duplicate(key,"Copia");
        REQUIRE(copy.scene.id()!=key && copy.scene.entities().at(2).parent==copy.scene.entities()[1].id);
        REQUIRE(copy.hidden.count(copy.scene.entities().back().id));
        s.saveScene(copy);
        auto other=s.duplicate(before.scenes[2].scene.id(),"Instancias");
        for(int i=0;i<3;i++){
            auto& a=other.scene.entities()[i];auto& b=before.scenes[2].scene.entities()[i];
            REQUIRE(a.id!=b.id && a.mesh==b.mesh && a.instance.id!=b.instance.id);
        }
        s.saveScene(other);s.removeScene(other.scene.id());
        s.removeScene(copy.scene.id());
        fails([&]{s.saveScene({s.project.id,"Colisión",Scene(fresh(),d.scene.entities())});});
        s.saveScene({s.project.id,"Vacía",Scene(empty,{})});
    }
    {
        Store s;s.open(root);REQUIRE(s.document(key).name=="Renombrada");
        REQUIRE(s.document(empty).scene.entities().empty());s.removeScene(empty);
        REQUIRE(s.project.scenes.size()==3&&s.project.catalogs[1].resources.size()==2);
        REQUIRE(QDir(catalog).entryList(QDir::Dirs|QDir::NoDotAndDotDot).size()==2);
        Store reader;reader.open(root);fails([&]{reader.saveScene(reader.document(key));});
    }
    REQUIRE(QDir().rename(catalog,catalog+"2"));
    auto imported=before.scenes[1];
    {
        Store s;s.open(root);auto d=s.document(imported.scene.id());
        REQUIRE(s.issue(d.scene.entities()[0])=="Catálogo no disponible");s.saveScene(d);
    }
    Store::create(catalog,"Distinto",true);
    {Store s;s.open(root);REQUIRE(s.issue(imported.scene.entities()[0])=="UUID de catálogo incorrecto");}
    REQUIRE(QDir().rename(catalog,catalog+"3")&&QDir().rename(catalog+"2",catalog));
    {Store s;s.open(root);compare(imported,s.document(imported.scene.id()));
     REQUIRE(s.issue(imported.scene.entities()[0]).isEmpty());}
    malformed(root);
    for(QString phase:{"prepared","publish","published"}){
        {
            Store s;s.open(root);auto d=s.document(key);d.name="Recuperada";
            s.checkpoint=[&](QString p){if(p==phase)throw std::runtime_error("interrupción");};
            fails([&]{s.saveScene(d);});
        }
        Store s;s.open(root);REQUIRE(s.project.writable&&!QFile::exists(root+"/journal.json"));
        REQUIRE(s.document(key).name==(phase=="published"?"Recuperada":"Renombrada"));
    }
    {
        Store s;s.open(root);
        auto path=root+"/project.json";auto bytes=read(path);
        s.checkpoint=[&](QString phase){if(phase=="publish")put(path,bytes.replace("Archipiélago","Externo"));};
        fails([&]{s.removeScene(key);});
    }
    {Store s;s.open(root);REQUIRE(!s.project.writable&&QFile::exists(root+"/journal.json"));}
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
