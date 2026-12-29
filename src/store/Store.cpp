#include "Store.h"
#include "SceneCodec.h"
#include "PresentationCodec.h"
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include "input/Actions.h"
#include <QJsonDocument>
#include <io.h>
#include <QUuid>
#include <QRegularExpression>
#include <QSet>

#include <windows.h>

namespace en {
using Obj=QJsonObject;
using Arr=QJsonArray;
static QString q(const std::string& x){return QString::fromStdString(x);}
static QString uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces);}
void check(bool ok,QString msg){
    if(!ok) throw std::runtime_error(msg.toStdString());
}
QString id(QJsonValue v){
    QString x=v.toString();
    check(!QUuid(x).isNull() && QUuid(x).toString(QUuid::WithoutBraces)==x,"UUID inválido");
    return x;
}
QString hash(QByteArray b){
    return QCryptographicHash::hash(b,QCryptographicHash::Sha256).toHex();
}
static QByteArray encode(Obj o){return QJsonDocument(o).toJson();}
Obj decode(QByteArray b){
    check(QString::fromUtf8(b).toUtf8()==b,"UTF-8 inválido");
    auto doc=QJsonDocument::fromJson(b);
    check(doc.isObject());
    // Tras validar la gramática, comparar los nombres decodificados por objeto.
    QList<QSet<QString>> scopes;
    for(int i=0;i<b.size();++i){
        if(b[i]=='{') scopes.append(QSet<QString>{});
        if(b[i]=='}') scopes.removeLast();
        if(b[i]!='"') continue;
        int start=i;
        while(++i<b.size() && b[i]!='"') if(b[i]=='\\') ++i;
        int j=i+1;
        while(j<b.size() && b[j]<=' ') ++j;
        if(j<b.size() && b[j]==':'){
            auto key=QJsonDocument::fromJson("["+b.mid(start,i-start+1)+"]").array().first().toString();
            check(!scopes.last().contains(key),"Clave JSON duplicada: "+key);
            scopes.last().insert(key);
        }
    }
    return doc.object();
}
static void safe(QString path){
    QFileInfo f(path);
    for(;;){
        auto attr=GetFileAttributesW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(f.absoluteFilePath()).utf16()));
        check(attr==INVALID_FILE_ATTRIBUTES || !(attr&FILE_ATTRIBUTE_REPARSE_POINT),"Enlace no permitido: "+path);
        if(f.isRoot()) break;
        f=QFileInfo(f.absolutePath());
    }
}
static QString local(QString p){
    p=QDir::cleanPath(QFileInfo(p).absoluteFilePath());
    check(QRegularExpression("^[A-Za-z]:/").match(p).hasMatch() && !p.mid(2).contains(':')
          && GetDriveTypeW(reinterpret_cast<LPCWSTR>(p.left(3).utf16()))==DRIVE_FIXED,"Se requiere disco local");
    safe(p);
    return p;
}
static void relative(QString p){
    check(!p.isEmpty() && !p.contains('\\') && !p.contains(':') && !p.contains(QChar::Null)
          && QDir::isRelativePath(p) && QDir::cleanPath(p)==p && !p.split('/').contains(".."),"Ruta inválida");
    for(auto part:p.split('/')) check(!part.endsWith('.') && !part.endsWith(' ') && !part.isEmpty()
        && !QRegularExpression("^(con|prn|aux|nul|com[0-9]|lpt[0-9])([.]|$)",QRegularExpression::CaseInsensitiveOption).match(part).hasMatch(),"Ruta reservada");
}
QByteArray read(QString p,qint64 limit){
    safe(p);
    QFile f(p);
    check(f.open(QIODevice::ReadOnly)&&f.size()<=limit,"Ausente, ilegible o demasiado grande: "+p);
    auto b=f.read(limit+1);
    check(b.size()==f.size() && b.size()<=limit,"Lectura incompleta");
    return b;
}
void write(QString path,QByteArray b){
    safe(path);
    QFile f(path);
    check(f.open(QIODevice::WriteOnly|QIODevice::NewOnly)&&f.write(b)==b.size()&&f.flush()
        && FlushFileBuffers(reinterpret_cast<HANDLE>(_get_osfhandle(f.handle()))),"No se pudo preparar "+path);
}
static void move(QString a,QString b,bool replace=false){
    safe(a);safe(b);
    check(MoveFileExW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(a).utf16()),
                      reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(b).utf16()),
                      MOVEFILE_WRITE_THROUGH|(replace?MOVEFILE_REPLACE_EXISTING:0)),"Error de publicación: "+b);
}
struct Store::Lease {
    HANDLE h;
    HANDLE authority=nullptr;
    bool reserve(const Authority& a){
        auto name=QString("Local\\Enlace6C-%1-%2").arg(q(a.type),q(a.id));
        authority=CreateEventW(nullptr,TRUE,FALSE,reinterpret_cast<LPCWSTR>(name.utf16()));
        if(!authority) return false;
        if(GetLastError()!=ERROR_ALREADY_EXISTS) return true;
        CloseHandle(authority);authority=nullptr;return false;
    }
    explicit Lease(QString path){
        safe(path);
        h=CreateFileW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(path).utf16()),
                      GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    }
    ~Lease(){if(authority) CloseHandle(authority);if(h!=INVALID_HANDLE_VALUE) CloseHandle(h);}
};
static QString mainPath(const Authority& a){return q(a.root)+"/"+q(a.type)+".json";}
static Obj header(QString type,QString uuid,QString name){
    return {{"type",type},{"version",1},{"id",uuid},{"name",name}};
}
void Store::create(QString root,QString name,bool catalog,Checkpoint probe){
    auto at=[&](QString phase){if(probe)probe(phase);};
    root=local(root);
    check(!name.trimmed().isEmpty() && !QFileInfo::exists(root),"Elegí un nombre y una carpeta nueva");
    QString type=catalog?"catalog":"project", uuid=uid(), op=uid();
    auto o=header(type,uuid,name);
    if(catalog) o["resources"]=Arr{};
    else o["links"]=Arr{Obj{{"id",q(sample::catalog)},{"locations",Arr{"builtin"}}}};
    // La carpeta todavía no publicada constituye el staging de creación.
    auto tmp=root+".new-"+op;
    at("before");
    check(QDir().mkdir(tmp),"No se pudo crear la carpeta");
    const auto record=encode({{"op",op},{"type","creation"},{"version",1},{"authority",uuid},
          {"target",root},{"before","absent"},{"after",hash(encode(o))}});
    write(tmp+"/creation.json",record);
    at("registered");
    write(tmp+"/writer",{});
    at("preparing");
    write(tmp+"/"+type+".json",encode(o));
    at("prepared");
    at("validating");
    check(decode(read(tmp+"/"+type+".json"))==o);
    auto verify=[&](QString dir){
        check(read(dir+"/creation.json")==record && read(dir+"/writer").isEmpty() &&
            read(dir+"/"+type+".json")==encode(o),"Creación modificada externamente");
    };
    at("publish");
    at("replacing");
    verify(tmp);
    move(tmp,root);
    at("published");
    at("verifying");
    verify(root);
    at("finalizing");
    at("cleanup");
    verify(root);
    check(QFile::remove(root+"/creation.json"),"Creación pendiente de revisión");
}

Store::File loadAuthority(QString root,QString type,Uuid expected,bool reader){
    Store::File f;
    auto& a=f.state;
    root=local(root);
    a.root=root.toStdString(); a.type=type.toStdString();
    if(!reader) f.lease=std::make_shared<Store::Lease>(root+"/writer");
    a.writable=f.lease && f.lease->h!=INVALID_HANDLE_VALUE;
    f.snapshot=read(mainPath(a));
    auto o=f.json=decode(f.snapshot);
    a.id=id(o["id"]).toStdString();
    check(expected.empty()||a.id==expected,"Identidad inesperada");
    a.name=o["name"].toString().toStdString();
    auto key=type=="project"?"links":"resources";
    check(o["type"]==type && !q(a.name).trimmed().isEmpty() && o[key].isArray()
          && o["version"].toInteger()>0);
    a.version=o["version"].toInt();
    check(a.version==1,"Versión no interpretable");
    a.readable=true;
    auto block=[&](std::string reason){a.writable=false;a.diagnostic=reason;};
    int fields=type=="project"&&o.contains("scenes")?6:5;
    if(type=="project"&&o.contains("designerInputs")){
        input::decode(o.value("designerInputs"));
        ++fields;
    }
    if(o.size()!=fields || encode(o)!=f.snapshot) block("Formato extendido o no canónico");
    QSet<QString> seen;
    for(auto v:o[key].toArray()){
        auto x=v.toObject();
        auto uuid=id(x["id"]);
        check(!seen.contains(uuid),"Identidad duplicada"); seen.insert(uuid);
        if(x.size()!=2) block("Campos desconocidos");
        if(type=="project"){
            check(x["locations"].isArray());
            for(auto path:x["locations"].toArray()) check(path.isString()&&!path.toString().isEmpty());
        }else check(x["digest"].toString().size()==64);
    }
    if(QFileInfo::exists(root+"/creation.json")) block("Creación pendiente de revisión");
    if(a.writable && !f.lease->reserve(a)) block("Identidad abierta para escritura en otra ubicación");
    if(!a.writable) f.lease.reset();
    return f;
}
static void recover(Store::File& f,const Store::Checkpoint& checkpoint){
    auto& a=f.state;
    QString root=q(a.root), journal=root+"/journal.json";
    if(!QFileInfo::exists(journal)) return;
    try{
        const auto record=read(journal);
        auto j=decode(record);
        check(encode(j)==record);
        if(checkpoint)checkpoint("recover-read");
        auto checksum=j.take("checksum").toString();
        check(checksum==hash(encode(j)) && a.writable && j.size()==7 && j["type"]=="journal" && j["version"]==1 &&
              id(j["authority"])==q(a.id) && id(j["op"]).size()==36 && j["folder"].isString());
        auto op=id(j["op"]);
        static const QRegularExpression digest("^[0-9a-f]{64}$");
        for(auto key:{"before","after"})check(digest.match(j[key].toString()).hasMatch());
        if(!j["folder"].toString().isEmpty())id(j["folder"]);
        auto current=hash(read(mainPath(a)));
        check(current==hash(f.snapshot) && (current==j["before"]||current==j["after"]));
        if(checkpoint)checkpoint("recover-verify");
        auto old=root+"/"+op+".next.old";
        if(QFileInfo::exists(old))check(hash(read(old))==j["before"]);
        if(a.type=="project")verifyScenes(root,f.json);
        const auto outcome=current==j["before"]?"Operación revertida, preparación aislada":"Publicación verificada";
        if(checkpoint)checkpoint("recover-final");
        check(read(journal)==record && read(mainPath(a))==f.snapshot);
        check(QFile::remove(journal));
        a.diagnostic=std::string(outcome)+" · "+op.toStdString();
    }catch(...){a.writable=false;a.diagnostic="Recuperación pendiente o ambigua";}
}
static Obj parts(const StaticModel& m){
    Obj o;
    auto add=[&](QString type,const auto& items){
        int n=0;
        for(auto& x:items){
            check(x.id.parent==m.ref.resource);
            o[type+"/"+QString::number(n++)]=id(q(x.id.local));
        }
    };
    add("image",m.images); add("material",m.materials); add("mesh",m.meshes); add("node",m.nodes);
    return o;
}
std::shared_ptr<StaticModel> Store::rebuild(QString root,const Resource& r){
    QMap<QString,QByteArray> files;
    qint64 left=128*1024*1024;
    for(auto& [path,digest]:r.originals){
        relative(q(path));
        auto b=read(root+"/original/"+q(path),left);
        check(hash(b)==q(digest),"Original modificado: "+q(path));
        left-=b.size(); files[q(path)]=b;
    }
    check(files.contains(q(r.source)));
    std::vector<Uuid> ids{r.ref.resource};
    for(std::string kind:{"image","material","mesh","node"})
        for(int n=0;;n++){
            auto it=r.mapping.find(kind+"/"+std::to_string(n));
            if(it==r.mapping.end()) break;
            ids.push_back(it->second.local);
        }
    size_t i=0;
    QMap<QString,QByteArray> actual;
    auto m=std::make_shared<StaticModel>(readGltf(root+"/original/"+q(r.source),r.ref.catalog,
        &actual,[&]{return ids.at(i++);}));
    check(actual==files && i==ids.size() && i==r.mapping.size()+1,"Correspondencias incompletas");
    auto mapped=parts(*m);
    for(auto& [key,part]:r.mapping) check(mapped[q(key)]==q(part.local));
    return m;
}
static Resource resource(QString root,Uuid catalog,Obj entry){
    Resource r;
    auto uuid=id(entry["id"]);
    r.ref={catalog,uuid.toStdString()};
    r.digest=entry["digest"].toString().toStdString();
    auto bytes=read(root+"/resource.json");
    check(hash(bytes)==q(r.digest),"Documento de recurso alterado");
    auto o=decode(bytes);
    if(o["type"]=="camera-template"){
        check(o["version"]==1&&o["id"]==uuid&&o["catalog"]==q(catalog)&&encode(o)==bytes&&
              o.size()==9&&!o["name"].toString().trimmed().isEmpty(),"Plantilla incompatible");
        auto t=std::make_shared<TemplateVersion>();
        t->link={catalog,id(o["series"]).toStdString(),r.ref.resource,o["revision"].toInt()};
        check(t->link.version>0&&t->link.version<1000000,"Versión de plantilla inválida");
        t->defaults=readCameraData(o["defaults"].toObject());
        check(cameraData(t->defaults)==o["defaults"]&&!t->defaults.assigned[0]&&!t->defaults.assigned[1],"Configuración de plantilla incompatible");
        auto deps=show::load(o["dependencies"]);
        check(show::save(deps)==o["dependencies"]&&deps.paths.size()<=1&&deps.contexts.empty()&&deps.effects.empty());
        if(!deps.paths.empty())t->path=deps.paths.front();
        check(t->defaults.travel.path==(t->path?t->path->id:Uuid{}),"Recorrido de plantilla ausente");
        r.source=o["name"].toString().toStdString();r.blueprint=t;return r;
    }
    check(o["type"]=="static-gltf" && o["version"]==1 && o["id"]==uuid && o["catalog"]==q(catalog)
          && o["profile"]=="static-1" && o.size()==8 && encode(o)==bytes,"Recurso incompatible");
    r.source=o["name"].toString().toStdString();
    relative(q(r.source));
    auto original=o["originals"].toObject(), mapping=o["parts"].toObject();
    for(auto k:original.keys()) r.originals[k.toStdString()]=original[k].toString().toStdString();
    QSet<QString> seen;
    for(auto k:mapping.keys()){
        auto x=id(mapping[k]);
        check(!seen.contains(x),"Colisión de subrecursos");seen.insert(x);
        r.mapping[k.toStdString()]={r.ref.resource,x.toStdString()};
    }
    r.preview=Store::rebuild(root,r);
    return r;
}
void Store::resolve(bool reader){
    project.catalogs.clear();
    for(auto v:manifest.json["links"].toArray()){
        auto x=v.toObject();
        Catalog c; c.id=id(x["id"]).toStdString();
        for(auto loc:x["locations"].toArray()) c.locations.push_back(loc.toString().toStdString());
        try{
            if(c.id==sample::catalog){
                check(c.locations==std::vector<std::string>{"builtin"});
                c.readable=true;c.name="Básico";c.root="builtin";c.type="catalog";
            }else{
                QStringList candidates;
                for(auto& loc:c.locations){
                    auto path=local(QDir(q(project.root)).absoluteFilePath(q(loc)));
                    if(QFileInfo::exists(path+"/catalog.json")) candidates<<path;
                }
                check(candidates.size()==1,candidates.empty()?"Catálogo ausente":"Varias ubicaciones, revisar identidad");
                auto old=files.find(c.id);
                auto f=old!=files.end() && q(old->second.state.root)==candidates.first()
                    ?old->second:loadAuthority(candidates.first(),"catalog",c.id,reader);
                check(read(mainPath(f.state))==f.snapshot,"Catálogo modificado externamente");
                for(auto e:f.json["resources"].toArray()){
                    try{c.resources.push_back(resource(q(f.state.root)+"/"+id(e.toObject()["id"]),c.id,e.toObject()));}
                    catch(const std::exception& ex){
                        f.state.writable=false;
                        f.state.diagnostic=ex.what();
                        c.unavailable[id(e.toObject()["id"]).toStdString()]=f.state.diagnostic;
                    }
                }
                recover(f,checkpoint);
                static_cast<Authority&>(c)=f.state;
                files[c.id]=f;
            }
        }catch(const std::exception& ex){c.diagnostic=ex.what();files.erase(c.id);}
        project.catalogs.push_back(c);
    }
}
void Store::open(QString root,bool reader){
    auto f=loadAuthority(root,"project",{},reader);
    auto loaded=readScenes(f);
    recover(f,checkpoint);
    project.scenes=std::move(loaded);
    files.clear();manifest=f;
    static_cast<Authority&>(project)=f.state;
    resolve(reader);
}
void Store::commit(File& f,Obj next,QString folder,const File* linked){
    auto at=[&](QString phase){if(checkpoint)checkpoint(phase);};
    auto verifyLink=[&]{
        if(linked)check(read(mainPath(linked->state))==linked->snapshot,"Catálogo cambiado durante la vinculación");
    };
    auto& a=f.state;
    QString root=q(a.root), op=uid(), journal=root+"/journal.json", tmp=root+"/"+op+".next";
    auto data=encode(next);
    auto verifyResources=[&]{
        for(auto e:f.json["resources"].toArray()){
            auto item=e.toObject();
            auto path=root+"/"+id(item["id"]);
            auto doc=read(path+"/resource.json");
            check(hash(doc)==item["digest"].toString(),"Metadatos modificados externamente");
            auto originals=decode(doc)["originals"].toObject();
            for(auto k:originals.keys()){
                relative(k);
                check(hash(read(path+"/original/"+k,128*1024*1024))==originals[k].toString(),
                      "Original modificado externamente");
            }
        }
    };
    auto verify=[&]{
        check(a.writable && f.lease && f.lease->h!=INVALID_HANDLE_VALUE &&
              read(mainPath(a))==f.snapshot,"Solo lectura o conflicto externo");
    };
    if(a.type=="project") verifyScenes(root,f.json);
    verify();
    check(!QFileInfo::exists(journal) && data.size()<=16*1024*1024);
    if(folder.isEmpty() && data==f.snapshot) return;
    at("before");
    Obj plan{{"type","journal"},{"version",1},{"authority",q(a.id)},{"op",op},
             {"before",hash(f.snapshot)},{"after",hash(data)},{"folder",folder}};
    try{
        plan["checksum"]=hash(encode(plan));
        write(journal,encode(plan));
        at("registered");
        write(tmp+".old",f.snapshot);
        at("preparing");
        write(tmp,data);
        at("prepared");
        at("validating");
        check(read(tmp)==data && decode(data)==next && read(tmp+".old")==f.snapshot);
        verify();
        if(!folder.isEmpty()){
            at("moving");
            move(root+"/stage-"+folder,root+"/"+folder);
        }
        at("publish");
        at("replacing");
        verify();
        verifyResources();
        if(a.type=="project"){verifyScenes(root,f.json);verifyScenes(root,next);}
        verifyLink();
        check(read(journal)==encode(plan) && read(tmp)==data && read(tmp+".old")==f.snapshot);
        verify();
        move(tmp,mainPath(a),true);
        at("published");
        at("verifying");
        check(read(mainPath(a))==data);
        if(a.type=="project") verifyScenes(root,next);
        else if(!folder.isEmpty()) resource(root+"/"+folder,a.id,next["resources"].toArray().last().toObject());
        at("finalizing");
        verifyLink();
        check(read(mainPath(a))==data && read(journal)==encode(plan) && read(tmp+".old")==f.snapshot,
              "Evidencia modificada al finalizar. Se requiere revisión");
        check(QFile::remove(journal));
        at("cleanup");
        if(read(tmp+".old")==f.snapshot)QFile::remove(tmp+".old");
        f.snapshot=data;f.json=next;
    }catch(...){
        a.writable=false;
        a.diagnostic="Operación incompleta. Reabrí la autoridad antes de volver a escribir.";
        if(&f==&manifest){
            project.writable=false;
            project.diagnostic=a.diagnostic;
        }else{
            for(auto& c:project.catalogs)if(c.id==a.id){
                c.writable=false;
                c.diagnostic=a.diagnostic;
            }
        }
        throw;
    }
}
void Store::saveInputs(const QJsonObject& controls){
    input::decode(controls);
    auto o=manifest.json;
    o["designerInputs"]=controls;
    commit(manifest,o);
}
void Store::save(QString name){
    check(!name.trimmed().isEmpty());
    auto o=manifest.json;o["name"]=name;commit(manifest,o,{});
    manifest.state.name=project.name=name.toStdString();
}
void Store::link(QString root,Uuid expected){
    root=local(root);
    auto f=loadAuthority(root,"catalog",expected,true);
    check(f.state.id!=sample::catalog);
    auto o=manifest.json;
    Arr links=o["links"].toArray();
    auto path=QDir(q(project.root)).relativeFilePath(root);
    if(path.startsWith("../")) path=root;
    Obj link{{"id",q(f.state.id)},{"locations",Arr{path}}};
    bool found=false;
    for(int i=0;i<links.size();++i) if(links[i].toObject()["id"]==q(f.state.id)){
        check(!expected.empty(),"UUID ya vinculado. Usá Localizar y verificá la copia.");
        links[i]=link;found=true;
    }
    if(!found) links.append(link);
    o["links"]=links;
    check(read(mainPath(f.state))==f.snapshot);
    commit(manifest,o,{},&f);
    resolve(false);
}
void Store::publish(const StaticModel& model,QString source,const QMap<QString,QByteArray>& data){
    auto uuid=id(q(model.ref.resource));
    Obj o=header("static-gltf",uuid,QFileInfo(source).fileName()), originals;
    for(auto k:data.keys()){relative(k); originals[k]=hash(data[k]);}
    o["catalog"]=q(model.ref.catalog);o["profile"]="static-1";o["originals"]=originals;o["parts"]=parts(model);
    appendResource(model.ref,o,data);
}
CameraLink Store::publishCamera(const Uuid& catalog,QString title,CameraComponent camera,const Presentations& shows,Uuid series){
    check(!title.trimmed().isEmpty(),"Indicá un nombre de plantilla");
    int version=1;
    if(series.empty())series=uid().toStdString();
    else{
        for(auto& cat:project.catalogs)if(cat.id==catalog)
            for(auto& r:cat.resources)if(r.blueprint&&r.blueprint->link.series==series)
                version=std::max(version,r.blueprint->link.version+1);
        check(version>1,"Serie no disponible en este catálogo");
    }
    camera.assigned={};camera.link={};
    Presentations deps;
    for(auto& path:shows.paths)if(path.id==camera.travel.path)deps.paths.push_back(path);
    check(camera.travel.path.empty()||deps.paths.size()==1,"Vínculo a recorrido inválido");
    auto uuid=uid();auto o=header("camera-template",uuid,title.trimmed());
    o["catalog"]=q(catalog);o["series"]=q(series);o["revision"]=version;
    o["defaults"]=cameraData(camera);o["dependencies"]=show::save(deps);
    check(cameraData(readCameraData(o["defaults"].toObject()))==o["defaults"]);
    appendResource({catalog,uuid.toStdString()},o,{});
    return {catalog,series,uuid.toStdString(),version};
}
void Store::appendResource(const MeshRef& ref,QJsonObject o,const QMap<QString,QByteArray>& data){
    auto& f=files.at(ref.catalog);
    check(f.state.writable && read(mainPath(f.state))==f.snapshot,"Catálogo no editable o modificado");
    auto uuid=id(q(ref.resource));
    QString root=q(f.state.root),stage=root+"/stage-"+uuid;
    check(!QFileInfo::exists(root+"/"+uuid));
    Obj entry{{"id",uuid},{"digest",hash(encode(o))}};
    auto next=f.json;auto list=next["resources"].toArray();list.append(entry);next["resources"]=list;
    auto previous=checkpoint;
    Resource r;
    checkpoint=[&](QString phase){
        if(phase=="prepared"){
            check(QDir().mkdir(stage));
            for(auto k:data.keys()){
                auto p=stage+"/original/"+k;
                safe(p);check(QDir().mkpath(QFileInfo(p).absolutePath()));write(p,data[k]);
            }
            write(stage+"/resource.json",encode(o));
            r=resource(stage,ref.catalog,entry);
        }
        if(previous) previous(phase);
        if(phase=="replacing") resource(root+"/"+uuid,ref.catalog,entry);
    };
    try{commit(f,next,uuid);}catch(...){checkpoint=previous;throw;}
    checkpoint=previous;
    for(auto& c:project.catalogs) if(c.id==ref.catalog)c.resources.push_back(r);
}
}
