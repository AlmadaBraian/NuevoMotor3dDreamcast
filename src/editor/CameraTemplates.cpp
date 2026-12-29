#include "CameraTemplates.h"
#include "store/PresentationCodec.h"
#include "scene/TrackingFields.h"
#include "scene/Spatial.h"

namespace en {
namespace {
QString q(const Uuid& id){return QString::fromStdString(id);}
Uuid uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
using Fields=QMap<QString,QJsonValue>;
Fields properties(const CameraComponent& c){
    Fields values;
    auto data=cameraData(c);
    auto flatten=[&](QString section,QJsonObject o){
        for(auto k:o.keys())if(k!="free"&&k!="tactical")values[section+"."+k]=o[k];
    };
    for(auto k:data.keys()){
        if(k=="cameraLimits"){
            for(int m:{0,1})flatten(m?"tactical":"free",data[k].toArray().at(m).toObject());
        }else if(data[k].isObject())flatten(k,data[k].toObject());
        else values[k]=data[k];
    }
    // Default-valued travel and permission records are optional on disk.
    flatten("travel",show::encode(c.travel));
    for(int i:{0,1})values["access."+QString::number(i)]=c.access[i];
    values.remove("cameraAccess");
    return values;
}
CameraComponent materialize(const Fields& fields){
    QMap<QString,QJsonObject> blocks;
    for(auto it=fields.begin();it!=fields.end();++it)
        blocks[it.key().section('.',0,0)][it.key().section('.',1)]=it.value();
    QJsonObject data;
    for(auto k:{"camera","travel","tracking","cameraPolicy"})if(blocks.contains(k))data[k]=blocks[k];
    auto base=data["camera"].toObject();base["free"]=false;base["tactical"]=false;data["camera"]=base;
    data["cameraAccess"]=QJsonArray{blocks["access"]["0"],blocks["access"]["1"]};
    if(blocks.contains("free")||blocks.contains("tactical"))
        data["cameraLimits"]=QJsonArray{blocks["free"],blocks["tactical"]};
    return readCameraData(data);
}
QString label(QString key){
    static const QMap<QString,QString> names={
        {"camera","Encuadre"},{"style","Comportamiento"},{"distance","Distancia"},{"height","Altura"},
        {"ortho","Ortográfica"},{"size","Alto ortográfico"},{"near","Recorte cercano"},{"far","Recorte lejano"},
        {"target","Objetivo"},{"fov","Campo vertical"},{"volume","Mostrar volumen"},{"tracking","Seguimiento"},
        {"cameraPolicy","Activación"},{"entry","Transición de entrada"},{"pairs","Transiciones por origen"},
        {"backup","Cámara alternativa"},{"priority","Prioridad"},{"travel","Recorrido"},{"path","Trayectoria"},
        {"aim","Orientación"},{"entity","Entidad"},{"manual","Control manual"},{"automatic","Inicio"},
        {"blocked","Bloqueo"},{"interrupted","Interrupción"},{"optics","Óptica"},{"access","Permisos"},
        {"0","Exploración"},{"1","Táctico"},{"free","Exploración"},{"tactical","Táctico"},
        {"ranges","Límites espaciales"},{"objects","Objetos y grupos"},{"reference","Referencia"},
        {"group","Grupo"},{"collision","Colisión"},{"diagram","Guías"},{"strategy","Estrategia"},
        {"alternative","Alternativa"},{"obstacles","Obstáculos"},{"occluders","Oclusores"},
        {"effect","Oclusión"},{"frame","Marco"},{"radius","Radio"},{"padding","Margen"},
        {"minimum","Distancia mínima"},{"returnSpeed","Recuperación"},{"alpha","Opacidad"},
        {"fade","Fundido"},{"cut","Recorte"},{"angle","Orientación"},{"substitute","Sustituto"}};
    auto root=key.section('.',0,0),k=key.section('.',1);
    QString title=names.value(k,k);
    if(root=="tracking"){
        for(auto& f:options)if(k==f.key)title=f.label;
        for(auto& f:numbers)if(k==f.key)title=f.label;
    }
    return names.value(root,root)+" · "+title;
}
QString describe(QJsonValue v){
    if(v.isUndefined())return "Sin definir";
    if(v.isBool())return v.toBool()?"Sí":"No";
    if(v.isArray())return QString("%1 elementos").arg(v.toArray().size());
    if(v.isObject())return "Configurado";
    return v.toVariant().toString();
}
bool family(const CameraLink& a,const CameraLink& b){
    return a.version&&a.catalog==b.catalog&&a.series==b.series;
}
QStringList dependencies(const CameraComponent& c){
    QStringList result;
    auto add=[&](QString name,const Uuid& id){if(!id.empty())result<<name+" · "+q(id);};
    add("Objetivo",c.target);add("Trayectoria",c.travel.path);add("Orientación",c.travel.entity);
    if(c.tracking){add("Sustituto",c.tracking->substitute);for(auto& g:c.tracking->group)add("Grupo",g.id);}
    if(c.policy){add("Alternativa",c.policy->backup);for(auto& p:c.policy->pairs)add("Origen",p.from);}
    if(c.limits)for(auto& m:*c.limits){
        add("Referencia",m.reference);add("Visibilidad",m.target);
        for(auto& o:m.objects){add("Objeto",o.id);add("Zona",o.region);}
    }
    result.removeDuplicates();return result;
}
}
const Resource* findVersion(const Store& store,const CameraLink& link){
    for(auto& cat:store.project.catalogs)if(cat.id==link.catalog)
        for(auto& r:cat.resources)if(r.blueprint&&r.ref.resource==link.revision&&
           r.blueprint->link.series==link.series&&r.blueprint->link.version==link.version)return &r;
    return nullptr;
}
QStringList templateChanges(const CameraComponent& a,const CameraComponent& b){
    auto x=properties(a),y=properties(b);auto keys=x.keys()+y.keys();keys.removeDuplicates();
    QStringList result;
    for(auto k:keys)if(x.value(k)!=y.value(k))result<<k;
    return result;
}
CameraComponent inheritCamera(const CameraComponent& instance,const TemplateVersion* old,const TemplateVersion& next,
                              const Scene& s,Presentations& shows,const Uuid& self,QString reset,QString target){
    const auto current=properties(instance),incoming=properties(next.defaults);
    Fields out=incoming;
    if(old){
        auto prior=properties(old->defaults);
        for(auto k:templateChanges(instance,old->defaults)){
            if(k==reset)continue;
            auto section=k.section('.',0,0);
            if(!reset.isEmpty()&&section==reset.section('.',0,0)&&
               (!current.contains(reset)||!prior.contains(reset)))continue;
            if(current.contains(k)){
                check(incoming.contains(k)||!prior.contains(k),"Se eliminaría una personalización de "+label(k));
                out[k]=current[k];
            }else out.remove(k);
        }
    }
    auto result=materialize(out);
    result.link=next.link;result.assigned=instance.assigned;
    if(!target.isNull())result.target=target.toStdString();
    auto need=[&](const Uuid& id,QString kind,int type=0){
        if(id.empty())return;
        for(auto& e:s.entities())if(e.id==id&&id!=self&&
            (!type||(type==1&&e.camera)||(type==2&&e.zone)||(type==3&&!e.mesh.resource.empty())))return;
        check(false,kind+" sin resolver · "+q(id));
    };
    need(result.target,"Objetivo");need(result.travel.entity,"Entidad del recorrido");
    if(auto& t=result.tracking){need(t->substitute,"Sustituto");for(auto& g:t->group)need(g.id,"Grupo");}
    if(auto& t=result.policy){need(t->backup,"Alternativa",1);for(auto& a:t->pairs)need(a.from,"Cámara de origen",1);}
    if(auto& t=result.limits)for(auto& m:*t){
        need(m.reference,"Referencia");need(m.target,"Visibilidad");
        for(auto& o:m.objects){need(o.id,"Objeto",3);need(o.region,"Zona",2);}
    }
    if(!result.travel.path.empty()){
        auto it=std::find_if(shows.paths.begin(),shows.paths.end(),[&](auto& p){return p.id==result.travel.path;});
        if(it==shows.paths.end()){
            check(next.path&&next.path->id==result.travel.path,"Trayectoria no disponible");
            shows.paths.push_back(*next.path);
        }else if(next.path&&next.path->id==it->id){
            Presentations a,b;a.paths.push_back(*it);b.paths.push_back(*next.path);
            check(show::save(a)==show::save(b),"La trayectoria local difiere de la versión del catálogo. Revisá el vínculo.");
        }
    }
    return result;
}

void templatePage(QTabWidget* tabs,Store& store,const Scene& scene,const Uuid& self,
                  const std::unordered_set<Uuid>& locked,TemplatePlan& plan){
    auto dialog=qobject_cast<QDialog*>(tabs->window());
    auto area=new QScrollArea;area->setWidgetResizable(true);tabs->addTab(area,"Plantillas");
    auto w=new QWidget;auto layout=new QVBoxLayout(w);area->setWidget(w);
    auto& src=scene.entity(self);auto& camera=*src.camera;
    auto note=[&](QString s){auto l=new QLabel(s);l->setWordWrap(true);l->setTextFormat(Qt::PlainText);layout->addWidget(l);return l;};
    auto link=camera.link;
    auto origin=findVersion(store,link);
    auto dest=new QComboBox;auto versions=new QComboBox;auto target=new QComboBox;
    versions->setObjectName("templateVersions");dest->setObjectName("catalogDestination");
    for(auto box:{versions,dest,target})box->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    std::vector<const Resource*> history;
    int latest=0;
    for(auto& cat:store.project.catalogs){
        if(cat.writable)dest->addItem(q(cat.name),q(cat.id));
        for(auto& r:cat.resources)if(r.blueprint){
            auto& l=r.blueprint->link;
            if(family(link,l))latest=std::max(latest,l.version);
            versions->addItem(q(r.source)+QString(" · v%1 · ").arg(l.version)+q(cat.name)+" · "+q(l.series).left(5),q(l.revision));
            history.push_back(&r);
        }
    }
    if(origin)for(int i=0;i<int(history.size());++i)if(history[i]==origin)versions->setCurrentIndex(i);
    auto title=note(origin?q(origin->source)+QString(" · versión %1 de %2 · ").arg(link.version).arg(latest)+
        (latest>link.version?"Actualización disponible":"Al día"):link.version?"Versión no disponible · se conserva la configuración local":"Cámara independiente");
    title->setObjectName("templateStatus");
    auto row=[&]{auto line=new QHBoxLayout;layout->addLayout(line);return line;};
    auto button=[&](QHBoxLayout* bar,QString label,QString key,auto fn){
        auto b=new QPushButton(label);b->setObjectName(key);b->setAutoDefault(false);bar->addWidget(b);
        QObject::connect(b,&QPushButton::clicked,w,[=]{
            try{
                check(!dialog->property("changed").toBool(),"Aceptá o cancelá primero la edición pendiente y volvé a Plantillas.");
                fn();
            }catch(const std::exception& ex){QMessageBox::warning(dialog,"Plantillas",QString::fromUtf8(ex.what()));}
        });
        return b;
    };
    if(!store.project.readable)note("Abrí un proyecto para usar plantillas. El ejemplo sin proyecto solo permite editar cámaras independientes.");
    else if(!dest->count())note("Para crear versiones, usá Proyecto → Administrar catálogos y creá o vinculá un catálogo editable.");
    note("La configuración aceptada de la cámara es el origen de las nuevas versiones. El catálogo se guarda por separado de la escena.");
    auto form=new QFormLayout;layout->addLayout(form);
    auto name=new QLineEdit(origin?q(origin->source):q(src.name));name->setObjectName("templateTitle");
    form->addRow("Catálogo de destino",dest);form->addRow("Nombre de plantilla",name);
    auto portable=new QCheckBox("Parametrizar para otras escenas · quitar referencias locales");
    portable->setToolTip("Usa el personaje como objetivo, retira reglas por objeto, pares y grupos locales. Incluye el recorrido asignado. La cámara original se conserva.");
    form->addRow(portable);
    auto selected=[=]()->const Resource&{
        check(versions->currentIndex()>=0,"Seleccioná una versión del catálogo");
        return *history.at(versions->currentIndex());
    };
    auto publish=[=,&store,&scene,&camera](int kind){
        auto cap=camera;Uuid series;auto id=dest->currentData().toString().toStdString();
        auto shows=scene.shows;
        if(kind==1){auto& v=selected().blueprint->link;id=v.catalog;series=v.series;}
        if(kind==2){
            auto& v=*selected().blueprint;cap=v.defaults;shows={};
            if(v.path)shows.paths.push_back(*v.path);
        }
        if(portable->isChecked()){
            cap.target.clear();cap.travel.entity.clear();if(cap.travel.aim==2)cap.travel.aim=1;
            if(cap.tracking){cap.tracking->substitute.clear();cap.tracking->group.clear();}
            if(cap.policy){cap.policy->backup.clear();cap.policy->pairs.clear();}
            if(cap.limits)for(auto& r:*cap.limits){r.objects.clear();r.reference.clear();r.target.clear();if(r.frame==2)r.frame=0;}
        }
        check(!id.empty(),"Elegí un catálogo editable.");
        QString question=kind==1?"¿Agregar al catálogo de origen una versión de "+q(selected().source)+" con los valores de esta cámara?":"¿Guardar una plantilla independiente en "+dest->currentText()+"?";
        if(QMessageBox::question(dialog,"Escribir en el catálogo",question+" Las instancias no se actualizarán automáticamente.")!=QMessageBox::Yes)return;
        auto saved=store.publishCamera(id,name->text(),cap,shows,series);
        dialog->setProperty("published",q(saved.revision));dialog->done(47);
    };
    auto actions=row();
    button(actions,"Crear desde cámara","makeTemplate",[=]{publish(0);})->setEnabled(dest->count());
    button(actions,"Nueva versión","versionTemplate",[=]{publish(1);})->setEnabled(!history.empty()&&dest->count());
    button(actions,"Duplicar","copyTemplate",[=]{publish(2);})->setEnabled(!history.empty()&&dest->count());
    auto menu=new QFormLayout;layout->addLayout(menu);menu->addRow("Historial",versions);
    target->addItem("Heredar o conservar ajuste");target->addItem("Personaje de sesión");
    for(auto& e:scene.entities())if(e.id!=self)target->addItem(q(e.name)+" · "+q(e.id).left(5),q(e.id));
    menu->addRow("Parámetro · objetivo",target);
    auto props=new QTreeWidget;props->setObjectName("templateFields");
    props->setHeaderLabels({"Propiedad","Instancia","Versión elegida","Origen actual"});
    props->setRootIsDecorated(false);props->setMinimumHeight(182);props->setColumnWidth(0,170);
    layout->addWidget(props);
    auto details=note("");
    auto refs=new QTreeWidget;refs->setHeaderLabels({"Escena","Instancia","Versión"});refs->setRootIsDecorated(false);
    refs->setObjectName("templateInstances");refs->setMinimumHeight(110);
    auto redraw=[=,&scene,&store,&camera]{
        refs->clear();props->clear();
        auto current=properties(camera);
        Fields base=origin?properties(origin->blueprint->defaults):Fields{};
        Fields incoming;
        if(versions->currentIndex()>=0){
            auto& v=*selected().blueprint;incoming=properties(v.defaults);
            auto dependenciesList=dependencies(v.defaults);
            details->setText("Dependencias de la versión · "+QString::number(dependenciesList.size())+
                (v.path?" · recorrido incluido "+q(v.path->name):"")+" · detalles al pasar el cursor");
            details->setToolTip(dependenciesList.join("\n"));
            auto collect=[&](const Scene& s,QString name){
                for(auto& e:s.entities())if(e.camera&&family(v.link,e.camera->link)){
                    auto item=new QTreeWidgetItem(refs,{name,q(e.name),QString::number(e.camera->link.version)});
                    item->setData(0,Qt::UserRole,q(e.id));item->setData(0,Qt::UserRole+1,q(s.id()));item->setCheckState(0,s.id()==scene.id()&&e.id==self?Qt::Checked:Qt::Unchecked);
                    if(e.camera->link.version<v.link.version)item->setForeground(2,QColor("#ffd685"));
                }
            };
            collect(scene,"Actual");
            for(auto& d:store.project.scenes)if(d.scene.id()!=scene.id())collect(d.scene,q(d.name));
        }
        auto keys=current.keys()+incoming.keys()+base.keys();keys.removeDuplicates();
        for(auto k:keys){
            bool custom=origin&&current.value(k)!=base.value(k);
            auto item=new QTreeWidgetItem(props,{label(k),describe(current.value(k)),describe(incoming.value(k)),
                !origin?"Local":custom?"Personalizada":"Heredada"});
            item->setForeground(3,QColor(custom?"#ffd685":"#a6d6ff"));item->setData(0,Qt::UserRole,k);
            for(int i:{1,2})item->setToolTip(i,item->text(i));
        }
    };
    QObject::connect(versions,&QComboBox::currentIndexChanged,w,redraw);redraw();
    auto apply=[=,&store,&scene,&plan,&locked,&src](int op){
        auto& v=*(op==3?origin:&selected())->blueprint;
        auto& l=v.link;
        QString reset;
        if(op==3){check(props->currentItem(),"Seleccioná la propiedad que querés restaurar.");reset=props->currentItem()->data(0,Qt::UserRole).toString();}
        QString param;
        if(target->currentIndex()==1)param=QStringLiteral("");
        if(target->currentIndex()>1)param=target->currentData().toString();
        TemplatePlan next;next.select=self;
        QStringList report;
        auto update=[&](const Scene& s,QString name,const std::unordered_set<Uuid>& locks)->std::optional<Scene>{
            auto items=s.entities();auto defs=s.shows;bool changed=false;
            if(op==0&&s.id()==scene.id()){
                Entity e;e.name=selected().source;e.id=uid();e.local=src.local;e.parent=src.parent;
                e.camera.emplace();next.select=e.id;items.push_back(e);
            }
            for(auto& e:items)if(e.camera){
                auto& c=*e.camera;
                if(op<4&&e.id!=next.select)continue;
                if(op>=4){
                    if(!family(l,c.link))continue;
                    bool include=op==5;
                    for(int n=0;n<refs->topLevelItemCount();++n){
                        auto row=refs->topLevelItem(n);
                        if(row->data(0,Qt::UserRole+1).toString()==q(s.id())&&row->data(0,Qt::UserRole).toString()==q(e.id)&&row->checkState(0)==Qt::Checked)include=true;
                    }
                    if(!include)continue;
                }
                check(!locks.count(e.id),"Instancia bloqueada · "+q(e.name));
                auto previous=findVersion(store,c.link);
                if(op==2)c.link={};
                else{
                    if(op>=4)check(previous,"Falta la revisión original de "+q(e.name));
                    auto prior=op==1||op==0||!previous?nullptr:previous->blueprint.get();
                    auto edited=inheritCamera(c,prior,v,s,defs,e.id,reset,op<=1?param:QString());
                    auto diff=templateChanges(c,edited);QStringList examples;
                    for(auto k:diff)examples<<label(k);
                    report<<name+" · "+q(e.name)+QString(" → v%1 · %2 cambios").arg(l.version).arg(diff.size())+"\n"+examples.join(", ");
                    c=edited;
                }
                changed=true;
            }
            if(!changed)return {};
            Scene out(s.id(),std::move(items));out.space=s.space;out.shows=std::move(defs);validate(out);return out;
        };
        next.scene=update(scene,"Actual",locked);
        if(op>=4)for(auto& doc:store.project.scenes)if(doc.scene.id()!=scene.id()){
            auto s=update(doc.scene,q(doc.name),doc.locked);
            if(s){auto copy=doc;copy.scene=std::move(*s);next.others.push_back(std::move(copy));}
        }
        check(next.scene||!next.others.empty(),"No se seleccionaron instancias vinculadas.");
        QMessageBox confirm(QMessageBox::Question,"Revisar antes de aplicar",
            op==2?"¿Desvincular y mantener todos los valores locales?":QString("%1 instancias. %2 escenas externas se guardarán ahora. La escena actual se modifica con deshacer y requiere guardado manual.").arg(report.size()).arg(next.others.size()),
            QMessageBox::Yes|QMessageBox::No,dialog);
        confirm.setDefaultButton(QMessageBox::No);
        if(op==1)confirm.setInformativeText("Vincular reemplaza los ajustes de esta cámara. Se mantienen identidad, transformación y asignación F5.");
        if(!report.isEmpty())confirm.setDetailedText(report.join("\n"));
        if(confirm.exec()!=QMessageBox::Yes)return;
        plan=std::move(next);dialog->done(47);
    };
    auto first=row();
    button(first,"Crear instancia","instantiateTemplate",[=]{apply(0);})->setEnabled(!history.empty());
    button(first,"Vincular versión","bindTemplate",[=]{apply(1);})->setEnabled(!history.empty());
    button(first,"Restaurar propiedad","resetTemplate",[=]{apply(3);})->setEnabled(origin);
    note("Instancias de la serie elegida · marcá las que querés actualizar, incluso para volver a otra versión.");
    layout->addWidget(refs);auto last=row();
    button(last,"Actualizar marcadas","selectTemplates",[=]{apply(4);})->setEnabled(!history.empty());
    button(last,"Actualizar todas","allTemplates",[=]{apply(5);})->setEnabled(!history.empty());
    button(last,"Desvincular","unlinkTemplate",[&plan,&scene,self,dialog]{
        auto items=scene.entities();for(auto& e:items)if(e.id==self)e.camera->link={};
        Scene next(scene.id(),std::move(items));next.space=scene.space;next.shows=scene.shows;
        plan.select=self;plan.scene=std::move(next);dialog->done(47);
    })->setEnabled(link.version);
}
}
