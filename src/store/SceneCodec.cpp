#include "SceneCodec.h"
#include "scene/Figures.h"
#include "PresentationCodec.h"
#include "FlowCodec.h"
#include "LimitsCodec.h"
#include "scene/TrackingFields.h"
#include "input/Actions.h"
#include "scene/Spatial.h"
#include <QDir>
#include <QTemporaryDir>
#include <QImage>
#include "scene/SampleScene.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QUuid>
#include "AppearanceCodec.h"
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
Obj encodeFigure(const figures::Definition& d){
    figures::evaluate(d);
    auto& p=d.base;
    auto& e=d.extrusion;
    Arr ring;
    for(auto v:p.outline)ring.append(Arr{v[0],v[1],v[2]});
    Obj result{{"format",1},{"kind",int(d.kind)},{"shape",int(p.shape)},{"width",p.width},
        {"depth",p.depth},{"upperWidth",p.upperWidth},{"segments",p.segments},{"outline",ring},
        {"direction",Arr{e.direction[0],e.direction[1],e.direction[2]}},{"length",e.length},
        {"endScale",e.endScale},{"growth",int(e.growth)},{"startCap",e.startCap},
        {"endCap",e.endCap},{"bands",d.bands}};
    if(d.direct){
        Arr vertices,faces;
        for(auto p3:d.direct->vertices)vertices.append(Arr{p3[0],p3[1],p3[2]});
        for(auto& f:d.direct->faces){
            Arr loop,uv;
            for(auto i:f.loop)loop.append(int(i));
            for(auto t:f.uv)uv.append(Arr{t[0],t[1]});
            faces.append(Obj{{"loop",loop},{"region",int(f.region)},{"uv",uv}});
        }
        result["format"]=2;
        result["vertices"]=vertices;
        result["faces"]=faces;
    }
    return result;
}
std::shared_ptr<const figures::Definition> decodeFigure(Obj o){
    using namespace figures;
    auto d=std::make_shared<Definition>();
    auto& p=d->base;
    auto& e=d->extrusion;
    auto integer=[&](const char* key,int hi){
        int n=o[key].toInt(-1);
        check(n>=0&&n<=hi,"Parámetro de figura inválido");
        return n;
    };
    auto point=[](QJsonValue v){
        auto a=v.toArray();
        check(a.size()==3&&a[0].isDouble()&&a[1].isDouble()&&a[2].isDouble());
        return Point{a[0].toDouble(),a[1].toDouble(),a[2].toDouble()};
    };
    d->kind=Kind(integer("kind",3));
    p.shape=Shape(integer("shape",8));
    p.width=o["width"].toDouble();
    p.depth=o["depth"].toDouble();
    p.upperWidth=o["upperWidth"].toDouble();
    p.segments=integer("segments",512);
    d->bands=integer("bands",256);
    auto ring=o["outline"].toArray();
    check(ring.size()<=512);
    for(auto v:ring)p.outline.push_back(point(v));
    e.direction=point(o["direction"]);
    e.length=o["length"].toDouble();
    e.endScale=o["endScale"].toDouble();
    e.growth=Growth(integer("growth",2));
    e.startCap=o["startCap"].toBool();
    e.endCap=o["endCap"].toBool();
    if(o["format"]==2){
        auto vertices=o["vertices"].toArray(),faces=o["faces"].toArray();
        check(vertices.size()<=65536&&faces.size()<=65536);
        Geometry g;
        for(auto v:vertices)g.vertices.push_back(point(v));
        for(auto entry:faces){
            auto f=entry.toObject();
            auto region=f["region"].toInt(-1);
            check(region>=0&&region<=2);
            Face face{Region(region),{}};
            for(auto v:f["loop"].toArray()){
                int i=v.toInt(-1);check(i>=0&&i<vertices.size());
                face.loop.push_back(size_t(i));
            }
            for(auto value:f["uv"].toArray()){
                auto t=value.toArray();check(t.size()==2&&t[0].isDouble()&&t[1].isDouble());
                face.uv.push_back({t[0].toDouble(),t[1].toDouble()});
            }
            g.faces.push_back(std::move(face));
        }
        d->direct=std::move(g);
    }
    check(encodeFigure(*d)==o,"Definición de figura incompatible");
    return d;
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
Obj encodeTracking(const Tracking& t){
    Obj o;
    for(auto& f:options)o[f.key]=t.*f.value;
    for(auto& f:numbers)o[f.key]=t.*f.value;
    o["substitute"]=str(t.substitute);
    Arr a;
    for(auto& g:t.group)a.append(Obj{{"id",str(g.id)},{"point",triple(g.point)},
        {"weight",g.weight},{"radius",g.radius},{"priority",g.priority},{"required",g.required}});
    o["group"]=a;
    return o;
}
Tracking decodeTracking(Obj o){
    Tracking t;
    for(auto& f:options){
        auto n=o[f.key].toInt(-1);
        check(n>=0&&n<f.count);
        t.*f.value=n;
    }
    for(auto& f:numbers){
        auto n=o[f.key].toDouble(NAN);
        check(n>=f.low&&n<=f.high);
        t.*f.value=n;
    }
    check(o["substitute"].isString()&&o["group"].isArray());
    if(!o["substitute"].toString().isEmpty())t.substitute=uuid(o["substitute"]);
    for(auto v:o["group"].toArray()){
        auto a=v.toObject();
        Interest g;
        check(a["id"].isString()&&a["required"].isBool());
        if(!a["id"].toString().isEmpty())g.id=uuid(a["id"]);
        g.point=vector3(a["point"]);
        g.weight=a["weight"].toDouble(-1);
        g.radius=a["radius"].toDouble(-1);
        g.priority=a["priority"].toInt(-1);
        g.required=a["required"].toBool();
        check(g.weight>=.001&&g.weight<=10000&&g.radius>=0&&g.radius<=9999&&g.priority>=0&&g.priority<=10);
        t.group.push_back(g);
    }
    return t;
}
Arr exactVector(Point v){
    return {str(exactDecimal(v[0])),str(exactDecimal(v[1])),str(exactDecimal(v[2]))};
}
Obj transform(const Transform& t){
    Obj o{{"rotation",triple(t.rotationDegrees)},{"scale",triple(t.scale)}};
    if(!t.constructed){o["position"]=triple(t.position);return o;}
    auto& p=*t.constructed;
    Arr terms;
    for(auto& term:p.terms){
        Arr turns;
        for(auto a:term.turns)turns.append(Obj{{"axis",QString("XYZ").mid(a.axis,1)},{"degrees",str(exactDecimal(a.degrees))}});
        terms.append(Obj{{"turns",turns},{"vector",exactVector(term.vector)}});
    }
    o["constructedPosition"]=Obj{{"format",1},{"base",exactVector(p.base)},{"terms",terms},{"pivotLocal",exactVector(p.pivot)}};
    return o;
}
double exactScalar(QJsonValue v){
    auto s=v.toString();
    check(!s.isEmpty()&&s.size()<=256,"Escalar construido inválido");
    bool ok=false;double d=s.toDouble(&ok);
    check(ok&&str(exactDecimal(d))==s,"Escalar no representable exactamente");
    return d;
}
Point exactVectorRead(QJsonValue v){
    auto a=v.toArray();check(a.size()==3);
    return {exactScalar(a[0]),exactScalar(a[1]),exactScalar(a[2])};
}
Transform parseTransform(QJsonValue v,bool allow=false){
    if(v.toObject().contains("constructedPosition")){
        auto o=v["constructedPosition"].toObject();
        check(allow&&!v.toObject().contains("position")&&o.size()==4&&o["format"]==1&&
              o["terms"].isArray()&&o["terms"].toArray().size()<=64,"Posición construida incompatible");
        Transform t{{},vector3(v["rotation"]),vector3(v["scale"],true)};
        auto& p=t.constructed.emplace();
        p.base=exactVectorRead(o["base"]);p.pivot=exactVectorRead(o["pivotLocal"]);
        for(QJsonValue term:o["terms"].toArray()){
            auto turns=term["turns"].toArray();
            check(term.toObject().size()==2&&!turns.empty()&&turns.size()<=8);
            Term row{{},exactVectorRead(term["vector"])};
            for(QJsonValue turn:turns){
                auto name=turn["axis"].toString();
                int axis=int(QString("XYZ").indexOf(name));
                check(name.size()==1&&axis>=0&&turn.toObject().size()==2);
                row.turns.push_back({axis,exactScalar(turn["degrees"])});
            }
            p.terms.push_back(row);
        }
        refreshPosition(t);return t;
    }
    return {vector3(v["position"]),vector3(v["rotation"]),vector3(v["scale"],true)};
}
Arr points(const Ring& ring){
    Arr a;
    for(auto& p:ring)a.append(Arr{p[0],p[1],p[2]});
    return a;
}
Ring ring(QJsonValue value){
    Ring r;
    for(auto v:value.toArray()){
        auto a=v.toArray();check(a.size()==3);
        r.push_back({a[0].toDouble(NAN),a[1].toDouble(NAN),a[2].toDouble(NAN)});
    }
    return r;
}
Obj encodeSpace(const Space& data){
    Arr levels,surfaces;
    for(auto& f:data.floors){
        Arr members;
        for(auto& e:f.members)members.append(str(e));
        levels.append(Obj{{"id",str(f.id)},{"name",str(f.name)},{"height",f.height},{"members",members}});
    }
    for(auto& s:data.supports){
        Arr cuts;
        for(auto& c:s.cuts)cuts.append(Obj{{"id",str(c.id)},{"hole",c.hole},{"points",points(c.points)}});
        surfaces.append(Obj{{"id",str(s.id)},{"name",str(s.name)},{"entity",str(s.anchor)},
            {"level",str(s.level)},{"source",str(s.source)},{"edited",s.edited},
            {"points",points(s.points)},{"regions",cuts}});
    }
    return {{"levels",levels},{"surfaces",surfaces}};
}
void parseSpace(Scene& scene,QJsonValue data){
    check(data["levels"].isArray()&&data["surfaces"].isArray());
    for(QJsonValue x:data["levels"].toArray()){
        Floor f{uuid(x["id"]),name(x["name"]),x["height"].toDouble(NAN),{}};
        check(x["members"].isArray());
        for(auto m:x["members"].toArray())f.members.push_back(uuid(m));
        scene.space.floors.push_back(f);
    }
    auto optional=[](QJsonValue v){return v==QString("")?Uuid{}:uuid(v);};
    for(QJsonValue x:data["surfaces"].toArray()){
        Support s{uuid(x["id"]),optional(x["entity"]),optional(x["level"]),name(x["name"]),
            name(x["source"]),ring(x["points"]),{},x["edited"].toBool()};
        check(x["regions"].isArray()&&x["edited"].isBool());
        check(s.source=="manual"||s.source=="face"||s.source=="bounds");
        for(QJsonValue c:x["regions"].toArray()){
            check(c["hole"].isBool());
            s.cuts.push_back({uuid(c["id"]),c["hole"].toBool(),ring(c["points"])});
        }
        scene.space.supports.push_back(s);
    }
    validate(scene);
}
QByteArray serialize(const SceneDocument& d){
    check(d.version>=1&&d.version<=5&&(!constructedScene(d.scene)||d.version>=4),"Se requiere escena v4 para la posición construida");
    Arr entities;
    appearance::Writer styles;
    for(const auto& e:d.scene.entities()){
        Obj components;
        if(e.instance.appearance){
            check(d.version==5&&!e.instance.id.empty()&&!e.building);
            components["appearance"]=appearance::encodeInstance(styles,*e.instance.appearance);
        }
        if(e.building){
            check(d.version>=3);
            auto& b=*e.building;
            if(b.figure){
                check(d.version==5&&!b.wall&&b.exclusion.empty(),"La figura requiere escena v5");
                components["figure"]=encodeFigure(*b.figure);
            }
            if(b.appearance){
                check(d.version==5);
                components["appearance"]=styles.encode(*b.appearance,*mapping::domain(b));
            }
            Arr faces;
            for(auto& m:b.faces)faces.append(Obj{{"tint",str(m.tint)},{"label",str(m.label)},
                {"png",str(m.png)},{"repeat",m.repeat},{"scale",m.scale},{"degrees",m.degrees}});
            components["construction"]=Obj{{"format",1},{"wall",b.wall},
                {"exclusion",str(b.exclusion)},{"faces",faces}};
        }
        if(e.zone){
            check(d.version>=3);
            components["cameraZone"]=flow::encode(*e.zone);
        }
        if(e.camera){
            check(d.version>=3,"Las cámaras requieren escena v3");
            auto& p=*e.camera;
            components=cameraData(p);
            auto& l=p.link;
            if(l.version)components["template"]=Obj{{"format",1},{"catalog",str(l.catalog)},{"series",str(l.series)},{"revision",str(l.revision)},{"version",l.version}};
        }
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
    Obj out{{"type",d.type},{"version",d.version},{"project",str(d.project)},
        {"id",str(d.scene.id())},{"name",str(d.name)},{"entities",entities}};
    if(!styles.materials.isEmpty())out["appearanceResources"]=styles.tables();
    if(!d.scene.shows.empty()){check(d.version>=3);out["presentations"]=show::save(d.scene.shows);}
    if(d.version>=3)out["gridMode"]="inherited";
    if(d.version==2||d.version>=3)out["space"]=encodeSpace(d.scene.space);
    else check(d.version==1&&d.scene.space.empty(),"Se requiere escena v2");
    return QJsonDocument(out).toJson();
}
SceneDocument parse(const QByteArray& data,const Uuid& project,const Uuid& expected){
    auto o=decode(data);
    check(o["type"]==SceneDocument::type && (o["version"]==1||o["version"]==2||(o["version"]==3||(o["version"]==4||o["version"]==5))) &&
        uuid(o["project"])==project && uuid(o["id"])==expected && o["entities"].isArray(),
        "Escena incompatible o de otro proyecto");
    if((o["version"]==3||(o["version"]==4||o["version"]==5)))check(o["gridMode"]=="inherited","Declaración táctica v3 ausente o no compatible");
    if(o.contains("appearanceResources"))check(o["version"]==5&&!o["appearanceResources"].toObject().isEmpty());
    appearance::Reader styles(o["appearanceResources"].toObject());
    bool assigned[2]{};
    std::vector<Entity> items;
    std::unordered_set<Uuid> hidden,locked;
    for(auto v:o["entities"].toArray()){
        auto row=v.toObject();
        Entity e;
        e.id=uuid(row["id"]);
        e.name=name(row["name"]);
        check(row.contains("parent"),"Falta el campo parent de la entidad");
        if(!row["parent"].isNull())e.parent=uuid(row["parent"]);
        e.local=parseTransform(row["local"],(o["version"]==4||o["version"]==5));
        check(row["components"].isObject());
        auto c=row["components"].toObject();
        auto style=c.take("appearance");
        if(!style.isUndefined())check(o["version"]==5&&style.isObject()&&
            ((c.contains("construction")&&style["format"]==1)||(c.contains("instance")&&style["format"]==2)));
        if(c.contains("figure"))check(o["version"]==5&&c.contains("construction"));
        if(c.contains("construction")){
            auto v=c["construction"].toObject();
            check((o["version"]==3||(o["version"]==4||o["version"]==5))&&v["format"]==1&&v["wall"].isBool()&&c.size()==(c.contains("figure")?3:2)&&
                c["primitive"].toObject()["catalog"]==str(sample::cube.catalog)&&
                c["primitive"].toObject()["resource"]==str(sample::cube.resource));
            auto& b=e.building.emplace();
            b.wall=v["wall"].toBool();
            if(c.contains("figure")){
                check(!b.wall);
                b.figure=decodeFigure(c["figure"].toObject());
            }
            if(!style.isUndefined())b.appearance=styles.decode(style.toObject(),*mapping::domain(b));
            if(v["exclusion"]!=""){check(b.wall);b.exclusion=uuid(v["exclusion"]);}
            auto a=v["faces"].toArray();
            check(a.size()==2);
            for(int i=0;i<2;++i){
                auto m=a.at(i);
                auto& face=b.faces[i];
                face={name(m["tint"]),m["label"].toString().toStdString(),m["png"].toString().toStdString(),
                      m["repeat"].toDouble(),m["scale"].toDouble(),m["degrees"].toDouble(NAN)};
                check(QColor(str(face.tint)).isValid()&&face.repeat>=.01&&face.repeat<=100&&
                    face.scale>=.01&&face.scale<=100&&std::abs(face.degrees)<=360);
                if(!face.png.empty()){
                    auto im=QImage::fromData(QByteArray::fromBase64(str(face.png).toLatin1()),"PNG");
                    check(!im.isNull()&&im.width()<=2048&&im.height()<=2048,"Textura incompatible");
                }
            }
        }
        if(c.contains("cameraZone")){
            check((o["version"]==3||(o["version"]==4||o["version"]==5))&&!c.contains("camera")&&!c.contains("primitive")&&!c.contains("instance"));
            e.zone=flow::readCameraZone(c["cameraZone"].toObject());
        }
        if(c.contains("camera")){
            check((o["version"]==3||(o["version"]==4||o["version"]==5))&&!c.contains("primitive")&&!c.contains("instance"));
            auto& p=e.camera.emplace(readCameraData(c));
            if(c.contains("template")){
                auto l=c["template"].toObject();
                check(l["format"]==1&&l["version"].toInt()>0,"Vínculo de plantilla inválido");
                p.link={uuid(l["catalog"]),uuid(l["series"]),uuid(l["revision"]),l["version"].toInt()};
            }
            for(int i=0;i<2;++i)if(p.assigned[i]){
                check(!assigned[i],"Dos cámaras asignadas al mismo modo");assigned[i]=true;
            }
        }
        check(!(c.contains("primitive")&&c.contains("instance")));
        if(c.contains("instance")||c.contains("primitive")){
            QJsonValue ref=c["primitive"];
            if(c.contains("instance")){
                auto instance=c["instance"].toObject();
                e.instance={uuid(instance["id"]),parseTransform(instance["offset"])};
                if(!style.isUndefined())e.instance.appearance=appearance::decodeInstance(styles,style.toObject());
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
    if(o.contains("presentations")){check((o["version"]==3||(o["version"]==4||o["version"]==5)));scene.shows=show::load(o["presentations"]);}
    for(auto& e:scene.entities()){
        if(e.camera&&!e.camera->target.empty()){
            auto& t=e.camera->target;
            check(t!=e.id&&std::any_of(scene.entities().begin(),scene.entities().end(),
                  [&](auto& other){return other.id==t;}),"Objetivo de cámara inválido");
        }
        for(float f:scene.worldMatrix(e.id)) check(std::isfinite(f),"Transformación global inválida");
        for(float f:scene.modelMatrix(e.id)) check(std::isfinite(f),"Transformación de instancia inválida");
    }
    if(o["version"]!=1)parseSpace(scene,o["space"]);
    std::unordered_set<Uuid> linked;
    for(auto& e:scene.entities())if(e.building&&!e.building->exclusion.empty()){
        auto& key=e.building->exclusion;
        bool found=false;
        for(auto& s:scene.space.supports)for(auto& c:s.cuts)if(!c.hole&&c.id==key)found=true;
        check(found&&linked.insert(key).second,"Vínculo de pared inválido");
    }
    return {project,name(o["name"]),std::move(scene),std::move(hidden),std::move(locked),o["version"].toInt()};
}
void validateIds(const std::vector<SceneDocument>& docs){
    std::unordered_set<Uuid> entities,instances,scenes,surfaces,holes,exclusions,levels;
    for(auto& d:docs){
        for(auto& f:d.scene.space.floors)check(levels.insert(f.id).second,"Nivel duplicado");
        for(auto& s:d.scene.space.supports){
            check(surfaces.insert(s.id).second,"Superficie duplicada");
            for(auto& c:s.cuts)check((c.hole?holes:exclusions).insert(c.id).second,"Región duplicada");
        }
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
QJsonObject cameraData(const CameraComponent& p){
    Obj components;
    if(show::encode(p.travel)!=show::encode(PathBinding{}))components["travel"]=show::encode(p.travel);
    if(p.limits)components["cameraLimits"]=flow::encodeLimits(*p.limits);
    if(p.policy)components["cameraPolicy"]=flow::encode(*p.policy);
    if(p.tracking)components["tracking"]=encodeTracking(*p.tracking);
    if(p.access[0]!=-1||p.access[1]!=-1)components["cameraAccess"]=Arr{p.access[0],p.access[1]};
    components["camera"]=Obj{{"style",int(p.style)},{"ortho",p.ortho},{"volume",p.volume},
        {"distance",p.distance},{"height",p.height},{"fov",p.fov},{"size",p.size},
        {"near",p.nearPlane},{"far",p.farPlane},{"target",str(p.target)},
        {"free",p.assigned[0]},{"tactical",p.assigned[1]}};
    return components;
}
CameraComponent readCameraData(QJsonObject c){
    auto a=c["camera"].toObject();
    auto number=[&](QString key,double lo,double hi){
        auto n=a[key].toDouble(NAN);
        check(n>=lo&&n<=hi,"Óptica de cámara inválida");return n;
    };
    auto flag=[&](QString key){check(a[key].isBool());return a[key].toBool();};
    CameraComponent p;
    if(c.contains("travel"))p.travel=show::decode<PathBinding>(c["travel"]);
    if(c.contains("cameraLimits"))p.limits=flow::readLimits(c["cameraLimits"].toArray());
    if(c.contains("cameraPolicy"))p.policy=flow::readCameraPolicy(c["cameraPolicy"].toObject());
    if(c.contains("tracking"))p.tracking=decodeTracking(c["tracking"].toObject());
    int style=a["style"].toInt(-1);check(style>=0&&style<=2);
    p.style=CameraStyle(style);p.ortho=flag("ortho");p.volume=flag("volume");
    p.distance=number("distance",.25,500);p.height=number("height",-500,500);
    p.fov=number("fov",10,120);p.size=number("size",.1,2000);
    p.nearPlane=number("near",.001,9999);p.farPlane=number("far",.002,10000);
    check(p.nearPlane<p.farPlane,"Planos de cámara incompatibles");
    check(a["target"].isString());
    if(!a["target"].toString().isEmpty())p.target=uuid(a["target"]);
    p.assigned={flag("free"),flag("tactical")};
    if(c.contains("cameraAccess")){
        auto masks=c["cameraAccess"].toArray();
        check(masks.size()==2,"Permisos de cámara incompletos");
        for(int i=0;i<2;++i){
            int mask=masks.at(i).toInt(-2);
            check(mask>=-1&&mask<=input::all,"Permisos de cámara inválidos");
            p.access[i]=mask;
        }
    }
    return p;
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
    for(auto& e:items)if(e.camera){
        if(!e.camera->target.empty())e.camera->target=ids.at(e.camera->target);
        if(auto& t=e.camera->tracking){
            if(ids.count(t->substitute))t->substitute=ids.at(t->substitute);
            for(auto& g:t->group)if(ids.count(g.id))g.id=ids.at(g.id);
        }
    }
    for(auto& path:src.scene.shows.paths)ids[path.id]=fresh();
    for(auto& e:items)if(e.camera&&ids.count(e.camera->travel.path))e.camera->travel.path=ids.at(e.camera->travel.path);
    for(auto& s:src.scene.space.supports)ids[s.id]=fresh();
    for(auto& e:items)remapFlow(e,ids);
    std::map<Uuid,Uuid> exclusions;
    for(auto& s:src.scene.space.supports)for(auto& c:s.cuts)if(!c.hole)exclusions[c.id]=fresh();
    for(auto& e:items)if(e.building&&!e.building->exclusion.empty())
        e.building->exclusion=exclusions.at(e.building->exclusion);
    Scene copy(fresh(),std::move(items));
    copy.space=src.scene.space;copy.shows=src.scene.shows;
    auto remap=[&](auto& id){if(ids.count(id))id=ids.at(id);};
    for(auto& path:copy.shows.paths)remap(path.id);
    for(auto& effect:copy.shows.effects)effect.id=fresh();
    for(auto& c:copy.shows.contexts){
        c.id=fresh();
        remap(c.recovery);
        for(auto& s:c.shots){remap(s.camera);remap(s.entity);remap(s.path);}
    }
    std::map<Uuid,Uuid> levels;
    for(auto& f:copy.space.floors){
        auto next=fresh();levels[f.id]=next;f.id=next;
        for(auto& m:f.members)m=ids.at(m);
    }
    for(auto& s:copy.space.supports){
        s.id=ids.at(s.id);
        if(!s.anchor.empty())s.anchor=ids.at(s.anchor);
        if(!s.level.empty())s.level=levels.at(s.level);
        for(auto& c:s.cuts)c.id=c.hole?fresh():exclusions.at(c.id);
    }
    return {project.id,name(title),std::move(copy),hidden,locked,std::max(src.version,2)};
}
Store Store::copyV4(const SceneDocument& document){
    check((document.version==4||document.version==5)&&manifest.state.writable&&document.project==project.id,"Proyecto no disponible para copia v4");
    auto root=str(project.root);
    verifyScenes(root,manifest.json);
    check(read(root+"/project.json")==manifest.snapshot,"El proyecto cambió en disco");
    QTemporaryDir target(root+QString("-v%1-XXXXXX").arg(document.version));
    check(target.isValid(),"No se pudo crear la copia v4 junto al proyecto");
    auto copy=[&](QString source){
        auto path=QFileInfo(source).canonicalFilePath();
        check(path.startsWith(root+"/")&&QFileInfo(path).isFile(),"Ruta de copia inválida");
        auto dest=target.path()+path.mid(root.size());
        check(QDir().mkpath(QFileInfo(dest).absolutePath())&&QFile::copy(path,dest),"No se pudo copiar el recurso");
    };
    for(QJsonValue row:manifest.json["scenes"].toArray())copy(root+"/"+id(row["revision"])+"/scene.json");
    for(auto& c:project.catalogs)if(c.id!=sample::catalog){
        auto folder=str(c.root);
        check(c.readable&&!folder.isEmpty(),"Resolvé el catálogo antes de copiar");
        if(!folder.startsWith(root+"/"))continue;
        copy(folder+"/catalog.json");
        write(target.path()+folder.mid(root.size())+"/writer",{});
        for(auto& resource:c.resources){
            auto base=folder+"/"+str(resource.ref.resource);
            copy(base+"/resource.json");
            for(auto& entry:resource.originals)copy(base+"/original/"+str(entry.first));
        }
    }
    if(QFileInfo::exists(root+"/configuracion-con1.json"))copy(root+"/configuracion-con1.json");
    write(target.path()+"/writer",{});
    write(target.path()+"/project.json",manifest.snapshot);
    // The clone preserves UUIDs. Validate it before relinquishing the sole
    // writer and keep the editor's pending document separate from both stores.
    {
        Store checkCopy;checkCopy.open(target.path(),true);
        for(auto& c:checkCopy.project.catalogs)check(c.readable,"La copia no pudo resolver un catálogo");
    }
    check(read(root+"/project.json")==manifest.snapshot,"El proyecto cambió al copiar");
    manifest.lease.reset();
    manifest.state.writable=project.writable=false;
    for(auto& [key,file]:files){file.lease.reset();file.state.writable=false;}
    for(auto& c:project.catalogs)c.writable=false;
    try{
        Store next;next.open(target.path());
        check(next.manifest.state.writable&&next.manifest.snapshot==manifest.snapshot,
              "No se obtuvo escritura exclusiva para la copia v4");
        for(auto& c:next.project.catalogs)check(c.readable,"Catálogo de copia no disponible");
        next.checkpoint=checkpoint;
        next.saveScene(document,true);
        verifyScenes(target.path(),next.manifest.json);
        check(next.document(document.scene.id()).version==document.version&&next.manifest.state.writable);
        target.setAutoRemove(false);
        return next;
    }catch(...){
        Store restored;restored.open(root);
        check(restored.manifest.state.writable&&restored.manifest.snapshot==manifest.snapshot,
              "No se pudo recuperar la escritura del original. Cambios pendientes en memoria.");
        restored.checkpoint=checkpoint;
        *this=std::move(restored);
        throw;
    }
}
void Store::saveScene(const SceneDocument& d,bool authorizeUpgrade){
    auto imported=[](const SceneDocument& doc){
        for(auto& e:doc.scene.entities())if(e.instance.appearance)return true;
        return false;
    };
    if(!authorizeUpgrade&&!project.scenes.empty()&&imported(d))
        check(std::any_of(project.scenes.begin(),project.scenes.end(),imported),"La primera apariencia glTF requiere una copia");
    auto styled=[](const SceneDocument& doc){
        for(auto& e:doc.scene.entities())if(e.building&&e.building->appearance)return true;
        return false;
    };
    if(!authorizeUpgrade&&!project.scenes.empty()&&styled(d))
        check(std::any_of(project.scenes.begin(),project.scenes.end(),styled),"La primera apariencia requiere guardar una copia del proyecto");
    for(auto& old:project.scenes)if(old.scene.id()==d.scene.id()&&old.version!=d.version){
        check(old.version<d.version&&d.version<=5&&authorizeUpgrade,"Cambio de versión no autorizado");
        check(manifest.state.writable,"Proyecto de solo lectura");
        verifyScenes(str(project.root),manifest.json);
        // Las revisiones publicadas son inmutables. Conservar el índice que las identifica.
        auto backup=str(project.root)+"/backup-"+str(fresh())+".json";
        write(backup,manifest.snapshot);
        check(read(backup)==manifest.snapshot,"Respaldo inválido");
    }
    changeScenes(d.scene.id(),&d);
}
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
// Immutable scene revisions become visible together through a single project manifest.
void Store::updateCameras(const std::vector<SceneDocument>& changes){
    if(changes.empty())return;
    check(manifest.state.writable,"Proyecto no editable");
    auto docs=project.scenes;
    auto next=manifest.json;auto entries=next["scenes"].toArray();
    QMap<QString,QByteArray> prepared;
    for(auto& d:changes){
        int i=0;while(i<entries.size()&&docs.at(i).scene.id()!=d.scene.id())++i;
        check(i<entries.size()&&d.version>=3&&docs[i].version==d.version,"No se migran escenas al actualizar plantillas");
        auto bytes=serialize(d);
        check(bytes.size()<=16*1024*1024);
        auto checked=parse(bytes,project.id,d.scene.id());check(serialize(checked)==bytes);
        auto revision=str(fresh());
        prepared.insert(revision,bytes);
        entries.replace(i,Obj{{"id",str(d.scene.id())},{"revision",revision},{"digest",hash(bytes)}});
        docs[i]=std::move(checked);
    }
    validateIds(docs);next["scenes"]=entries;
    auto previous=checkpoint;
    checkpoint=[&](QString phase){
        QDir root(str(project.root));
        for(auto it=prepared.begin();it!=prepared.end();++it){
            auto stage="stage-"+it.key();
            if(phase=="prepared"){
                check(root.mkdir(stage));auto path=root.filePath(stage+"/scene.json");
                write(path,it.value());check(read(path)==it.value());
            }
            if(phase=="publish")check(root.rename(stage,it.key()));
        }
        if(previous)previous(phase);
    };
    try{commit(manifest,next);}catch(...){checkpoint=previous;throw;}
    checkpoint=previous;project.scenes=std::move(docs);
}
QString Store::issue(const Entity& e) const{
    if(e.building&&e.building->appearance)for(auto& [target,app]:e.building->appearance->slotsByTarget){
        auto t=app.material->texture;
        if(!t||t->image->catalog.catalog.empty())continue;
        bool found=false;
        for(auto& c:project.catalogs)if(c.readable&&c.id==t->image->catalog.catalog)
            for(auto& r:c.resources)if(r.ref==t->image->catalog&&r.preview)
                for(auto& image:r.preview->images)found|=image.id.local==t->image->part;
        if(!found)return "Imagen de catálogo ausente · se conserva la copia PNG";
    }
    if(e.camera&&e.camera->link.version){
        auto& l=e.camera->link;
        for(auto& c:project.catalogs)if(c.id==l.catalog)for(auto& r:c.resources)
            if(r.ref.resource==l.revision&&r.blueprint&&r.blueprint->link.series==l.series&&r.blueprint->link.version==l.version)return {};
        return "Plantilla o versión ausente · se conserva la configuración local";
    }
    if(e.mesh.resource.empty())return {};
    for(const auto& c:project.catalogs)if(c.id==e.mesh.catalog){
        if(!c.readable)return c.diagnostic=="Identidad inesperada"?"UUID de catálogo incorrecto":"Catálogo no disponible";
        if(c.id==sample::catalog){
            for(auto& b:basic)if(b.ref==e.mesh)return {};
        }else{
            for(auto& r:c.resources)if(!r.blueprint&&r.ref==e.mesh){
                if(e.instance.appearance&&r.preview){
                    auto groups=mapping::regions(*r.preview);
                    QStringList problems;
                    for(auto& [key,b]:e.instance.appearance->bindings){
                        if(key.whole())continue;
                        auto found=groups.find(key);
                        if(found==groups.end())problems<<"Región glTF ausente · ajustes conservados";
                        else if(b.uv){
                            auto why=mapping::incompatibility(found->second,*b.uv);
                            if(!why.isEmpty())problems<<why+" · UV en pausa, datos conservados";
                        }
                    }
                    problems.removeDuplicates();return problems.join(" · ");
                }
                return {};
            }
            auto error=c.unavailable.find(e.mesh.resource);
            if(error!=c.unavailable.end())
                return error->second=="Recurso incompatible"?"Recurso incompatible":"Modelo no reconstruible";
        }
        return "Recurso no encontrado";
    }
    return "Catálogo sin vincular";
}
}
