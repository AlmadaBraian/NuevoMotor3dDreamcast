#include "SceneCodec.h"
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QUuid>
#include <cmath>
#include <algorithm>

namespace en {
namespace {
using Obj=QJsonObject;
using Arr=QJsonArray;
QString str(const std::string& s){return QString::fromStdString(s);}
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
Uuid uuid(QJsonValue value){return id(value).toStdString();}
std::string name(QJsonValue value){
    check(value.isString()&&!value.toString().trimmed().isEmpty(),"Nombre vacío");
    return value.toString().toStdString();
}
Arr triple(const Vec3& v){return {v[0],v[1],v[2]};}
Vec3 vector3(QJsonValue value,bool scale=false){
    const auto a=value.toArray();
    check(a.size()==3,"Vector incompleto");
    Vec3 result;
    for(int i=0;i<3;++i){
        double n=a[i].toDouble(NAN);
        check(std::isfinite(n) && std::abs(n)<=9999 && (!scale || (n>=double(.01f)&&n<=100)),
              "Transformación fuera del rango del editor");
        result[i]=float(n);
    }
    return result;
}
Obj transform(const Transform& t){
    return {{"position",triple(t.position)},{"rotation",triple(t.rotationDegrees)},{"scale",triple(t.scale)}};
}
Transform parseTransform(QJsonValue v){
    return {vector3(v["position"]),vector3(v["rotation"]),vector3(v["scale"],true)};
}
QByteArray serialize(const SceneDocument& d){
    Arr entities;
    for(const auto& e:d.scene.entities()){
        Obj components;
        if(!e.mesh.resource.empty() || !e.mesh.catalog.empty() || !e.instance.id.empty()){
            Obj ref{{"catalog",str(e.mesh.catalog)},{"resource",str(e.mesh.resource)}};
            if(e.instance.id.empty()) components["primitive"]=ref;
            else components["instance"]=Obj{{"id",str(e.instance.id)},{"definition",ref},
                                            {"offset",transform(e.instance.offset)}};
        }
        Obj editor{{"hidden",bool(d.hidden.count(e.id))},{"locked",bool(d.locked.count(e.id))}};
        entities.append(Obj{{"id",str(e.id)},{"name",str(e.name)},
            {"parent",e.parent.empty()?QJsonValue(QJsonValue::Null):QJsonValue(str(e.parent))},
            {"local",transform(e.local)},{"components",components},{"editor",editor}});
    }
    return QJsonDocument(Obj{{"type",d.type},{"version",d.version},{"project",str(d.project)},
        {"id",str(d.scene.id())},{"name",str(d.name)},{"entities",entities}}).toJson();
}
SceneDocument parse(const QByteArray& data,const Uuid& project,const Uuid& expected){
    auto o=decode(data);
    check(o["type"]==SceneDocument::type && o["version"]==SceneDocument::version &&
        uuid(o["project"])==project && uuid(o["id"])==expected && o["entities"].isArray(),
        "Escena incompatible o de otro proyecto");
    std::vector<Entity> items;
    std::unordered_set<Uuid> hidden,locked;
    for(auto v:o["entities"].toArray()){
        auto row=v.toObject();
        Entity e;
        e.id=uuid(row["id"]);
        e.name=name(row["name"]);
        check(row.contains("parent"),"Falta el campo parent de la entidad");
        if(!row["parent"].isNull())e.parent=uuid(row["parent"]);
        e.local=parseTransform(row["local"]);
        check(row["components"].isObject());
        auto c=row["components"].toObject();
        check(!(c.contains("primitive")&&c.contains("instance")));
        if(c.contains("instance")||c.contains("primitive")){
            QJsonValue ref=c["primitive"];
            if(c.contains("instance")){
                auto instance=c["instance"].toObject();
                e.instance={uuid(instance["id"]),parseTransform(instance["offset"])};
                ref=instance["definition"];
            }
            e.mesh={uuid(ref["catalog"]),uuid(ref["resource"])};
            check((e.mesh.catalog==sample::catalog)==e.instance.id.empty(),"Tipo de componente incompatible");
        }
        auto meta=row["editor"].toObject();
        check(meta["hidden"].isBool()&&meta["locked"].isBool(),"Metadatos de edición incompletos");
        if(meta["hidden"].toBool())hidden.insert(e.id);
        if(meta["locked"].toBool())locked.insert(e.id);
        items.push_back(std::move(e));
    }
    Scene scene(expected,std::move(items));
    for(auto& e:scene.entities()){
        for(float f:scene.worldMatrix(e.id)) check(std::isfinite(f),"Transformación global inválida");
        for(float f:scene.modelMatrix(e.id)) check(std::isfinite(f),"Transformación de instancia inválida");
    }
    return {project,name(o["name"]),std::move(scene),std::move(hidden),std::move(locked)};
}
void validateIds(const std::vector<SceneDocument>& docs){
    std::unordered_set<Uuid> entities,instances,scenes;
    for(auto& d:docs){
        check(scenes.insert(d.scene.id()).second,"Escena duplicada");
        for(auto& e:d.scene.entities()){
            check(entities.insert(e.id).second,"Entidad duplicada en el proyecto");
            if(!e.instance.id.empty())
                check(e.instance.id!=e.id && e.instance.id!=e.mesh.resource &&
                      instances.insert(e.instance.id).second,"Instancia duplicada o inválida");
        }
    }
}
QByteArray verified(QString root,const Obj& entry){
    auto bytes=read(root+"/"+id(entry["revision"])+"/scene.json");
    check(hash(bytes)==entry["digest"].toString(),"Escena alterada externamente");
    return bytes;
}
}
void verifyScenes(QString root,const Obj& manifest){
    for(auto v:manifest["scenes"].toArray())verified(root,v.toObject());
}
std::vector<SceneDocument> readScenes(Store::File& f){
    std::vector<SceneDocument> docs;
    if(!f.json.contains("scenes"))return docs;
    check(f.json["scenes"].isArray());
    for(auto v:f.json["scenes"].toArray()){
        auto entry=v.toObject();
        auto bytes=verified(str(f.state.root),entry);
        auto d=parse(bytes,f.state.id,uuid(entry["id"]));
        // Detecta extensiones a cualquier profundidad, incluso componentes completos.
        if(entry.size()!=3 || serialize(d)!=bytes){
            f.state.writable=false;
            f.state.diagnostic="Escena extendida o no canónica. Proyecto de solo lectura.";
        }
        docs.push_back(std::move(d));
    }
    validateIds(docs);
    return docs;
}
const SceneDocument& Store::document(const Uuid& key) const{
    for(auto& d:project.scenes)if(d.scene.id()==key)return d;
    throw std::runtime_error("Escena no encontrada");
}
SceneDocument Store::duplicate(const Uuid& key,QString title) const{
    check(manifest.state.writable,"Proyecto de solo lectura");
    auto& src=document(key);
    auto items=src.scene.entities();
    std::map<Uuid,Uuid> ids;
    std::unordered_set<Uuid> hidden,locked;
    for(auto& e:items){
        auto next=fresh();
        ids.emplace(e.id,next);
        if(src.hidden.count(e.id))hidden.insert(next);
        if(src.locked.count(e.id))locked.insert(next);
        e.id=next;
        if(!e.parent.empty())e.parent=ids.at(e.parent);
        if(!e.instance.id.empty())e.instance.id=fresh();
    }
    return {project.id,name(title),Scene(fresh(),std::move(items)),hidden,locked};
}
void Store::saveScene(const SceneDocument& d){changeScenes(d.scene.id(),&d);}
void Store::removeScene(const Uuid& key){changeScenes(key,nullptr);}
void Store::changeScenes(const Uuid& key,const SceneDocument* value){
    check(manifest.state.writable,"Proyecto de solo lectura");
    auto next=manifest.json;
    auto entries=next["scenes"].toArray();
    auto docs=project.scenes;
    int index=0;
    while(index<entries.size() && docs.at(index).scene.id()!=key)++index;
    if(!value){
        // En v1 todas las relaciones internas son locales. Una extensión bloquea el manifiesto.
        check(index<entries.size());
        docs.erase(docs.begin()+index);
        entries.removeAt(index);
        next["scenes"]=entries;
        commit(manifest,next);
    }else{
        auto bytes=serialize(*value);
        check(bytes.size()<=16*1024*1024,"Escena demasiado grande");
        auto checked=parse(bytes,project.id,key);
        check(serialize(checked)==bytes && checked.hidden==value->hidden && checked.locked==value->locked);
        const auto revision=str(fresh());
        Obj entry{{"id",str(key)},{"revision",revision},{"digest",hash(bytes)}};
        if(index==entries.size()){
            docs.push_back(checked);
            entries.append(entry);
        }else{
            docs[index]=checked;
            entries.replace(index,entry);
        }
        validateIds(docs);
        next["scenes"]=entries;
        auto stage=str(project.root)+"/stage-"+revision;
        auto previous=checkpoint;
        checkpoint=[&](QString phase){
            if(phase=="prepared"){
                check(QDir().mkdir(stage),"No se pudo preparar la escena");
                write(stage+"/scene.json",bytes);
                check(read(stage+"/scene.json")==bytes);
            }
            if(previous)previous(phase);
        };
        try{commit(manifest,next,revision);}
        catch(...){checkpoint=previous;throw;}
        checkpoint=previous;
    }
    project.scenes=std::move(docs);
}
QString Store::issue(const Entity& e) const{
    if(e.mesh.resource.empty())return {};
    for(const auto& c:project.catalogs)if(c.id==e.mesh.catalog){
        if(!c.readable)return c.diagnostic=="Identidad inesperada"?"UUID de catálogo incorrecto":"Catálogo no disponible";
        if(c.id==sample::catalog){
            for(auto& b:basic)if(b.ref==e.mesh)return {};
        }else{
            for(auto& r:c.resources)if(r.ref==e.mesh)return {};
            auto error=c.unavailable.find(e.mesh.resource);
            if(error!=c.unavailable.end())
                return error->second=="Recurso incompatible"?"Recurso incompatible":"Modelo no reconstruible";
        }
        return "Recurso no encontrado";
    }
    return "Catálogo sin vincular";
}
}
