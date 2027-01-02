#include "Guard.h"
#include "PresentationUi.h"
#include "Viewport.h"
#include "Activation.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
namespace en {
namespace {
using V=QVector3D;
V eye(const EditorCamera& c){return c.view().inverted().map(V{});}
bool slabs(V origin,V direction,V low,V high,double& start,double& end){
    for(int i=0;i<3;i++){
        if(low[i]>high[i])return false;
        if(!direction[i]){
            if(origin[i]<low[i]||origin[i]>high[i])return false;
        }else{
            double a=(low[i]-origin[i])/direction[i],b=(high[i]-origin[i])/direction[i];
            if(a>b)std::swap(a,b);
            start=std::max(start,a);end=std::min(end,b);
        }
    }
    return start<=end;
}
bool intersects(const Geometry& geo,const Guard::Obstacle& o,V a,V b){
    if(!o.hit(a,b,0))return false;
    V from=o.inverse.map(a),ray=o.inverse.map(b)-from;
    for(int i=o.mesh.first;i+2<o.mesh.first+o.mesh.count;i+=3){
        V v=geo.data[i].position,u=geo.data[i+1].position-v,w=geo.data[i+2].position-v;
        V h=V::crossProduct(ray,w);
        double det=V::dotProduct(u,h);
        if(det==0)continue;
        V s=from-v;
        double x=V::dotProduct(s,h)/det;
        if(x<0||x>1)continue;
        V q=V::crossProduct(s,u);
        double y=V::dotProduct(ray,q)/det,t=V::dotProduct(w,q)/det;
        if(y>=0&&x+y<=1&&t>0&&t<1)return true;
    }
    return false;
}
}
bool Guard::Obstacle::hit(V a,V b,double radius)const{
    // Project the world sphere onto each local slab. Conservative at box corners.
    V pad=expansion*radius;
    double first=0,last=1;
    return slabs(inverse.map(a),inverse.mapVector(b-a),low-pad,high+pad,first,last);
}
EditorCamera Guard::solve(const Scene& scene,const Geometry& geo,const ViewRules& p,EditorCamera request,V player,double heading,double dt){
    wanted=request;desired=eye(request);status.clear();invalid=blocked=silhouette=false;
    radius=p.radius+p.padding;cut=p.cut;show=p.diagram;
    obstacles.clear();
    auto entity=[&](const Uuid& id)->const Entity*{
        for(auto& e:scene.entities())if(e.id==id)return &e;
        return nullptr;
    };
    auto val=request.values();
    V focus(val[0],val[1],val[2]);
    auto anchor=entity(p.reference);
    auto subject=entity(p.target);
    target=p.target;
    favored=subject?scenePoint(scene,p.target):player+V(0,.85f,0);
    bool visualOK=p.target.empty()||subject;
    if(!visualOK)status+="Objetivo visual inválido. ";
    frame.setToIdentity();
    double yaw=p.angle;
    if(p.frame==1||p.frame==3)frame.translate(player);
    if(p.frame==2){
        if(!anchor){invalid=true;status+="Referencia inválida. ";}
        else{
            QMatrix4x4 world(scene.worldMatrix(p.reference).data());
            frame.translate(world.column(3).toVector3D());
            auto z=world.column(2);
            yaw+=qRadiansToDegrees(std::atan2(z.x(),z.z()));
        }
    }
    if(p.frame==3)yaw+=heading;
    if(p.frame==4)frame.translate(focus);
    frame.rotate(yaw,0,1,0);
    auto inv=frame.inverted();
    std::array<double,8> lower{-1e12,-1e12,-1e12,-1e12,-1e12,p.collision?p.minimum:.001,.001,.001};
    std::array<double,8> upper{1e12,1e12,1e12,1e12,1e12,1e9,179,1e9};
    for(int i=0;i<11;i++)if(p.ranges[i].on){
        int k=i<8?i:i-8;
        lower[k]=std::max(lower[k],p.ranges[i].low);
        upper[k]=std::min(upper[k],p.ranges[i].high);
        if(lower[k]>upper[k]){invalid=true;status+=QString("Intervalo %1 incompatible. ").arg(i+1);}
    }
    lo=V(lower[0],lower[1],lower[2]);hi=V(upper[0],upper[1],upper[2]);
    for(auto& e:scene.entities()){
        if(e.mesh.resource.empty()||absent.count(e.id))continue;
        ViewRule rule;
        for(auto& r:p.objects)if(r.id==e.id){rule=r;break;}
        Obstacle o;o.id=e.id;
        o.blocks=p.collision&&(rule.collision==1||(!rule.collision&&(p.obstacles&(1<<rule.category))));
        o.effect=rule.visual?rule.visual-1:((p.occluders&(1<<rule.category))?p.effect:0);
        if(!visualOK||e.id==p.target)o.effect=0;
        o.away=rule.group&&rule.group==p.group&&rule.visual!=1;
        if(!rule.region.empty()&&rule.visual!=1){
            auto region=entity(rule.region);
            if(region&&region->zone){
                QMatrix4x4 m(scene.worldMatrix(region->id).data());
                o.away|=!containsZone(*region->zone,m.inverted().map(player),0);
            }else status+="Región de grupo inválida. ";
        }
        if(!o.blocks&&!o.effect&&!o.away)continue;
        o.mesh=geo.entityMesh(e);
        bool ok=false;
        o.inverse=QMatrix4x4(scene.modelMatrix(e.id).data()).inverted(&ok);
        if(!ok||!o.mesh.count){
            status+="Sin geometría válida · "+QString::fromStdString(e.name)+". ";
            invalid|=o.blocks;continue;
        }
        for(int i=0;i<3;i++)o.expansion[i]=o.inverse.row(i).toVector3D().length();
        auto it=boxes.find(o.mesh.first);
        if(it==boxes.end()){
            V l=geo.data[o.mesh.first].position,h=l;
            for(int j=o.mesh.first;j<o.mesh.first+o.mesh.count;j++)for(int i=0;i<3;i++){
                auto n=geo.data[j].position[i];l[i]=std::min(l[i],n);h[i]=std::max(h[i],n);
            }
            it=boxes.emplace(o.mesh.first,std::make_pair(l,h)).first;
        }
        o.low=it->second.first;o.high=it->second.second;
        obstacles.push_back(o);
    }
    auto free=[&](V from,V to){
        for(auto& o:obstacles)if(o.blocks&&o.hit(from,to,radius))return false;
        return true;
    };
    auto clamp=[&](int i,double x){return std::min(upper[i],std::max(lower[i],x));};
    auto angle=[&](double a){
        if(!p.ranges[3].on)return a;
        auto mid=(lower[3]+upper[3])*.5;
        return yaw+clamp(3,mid+std::remainder(a-yaw-mid,360.));
    };
    EditorCamera out=request;
    bool found=false;
    auto valid=[&](EditorCamera c){
        auto xyz=inv.map(eye(c));auto v=c.values();
        for(int i=0;i<3;++i)if(xyz[i]<lo[i]||xyz[i]>hi[i])return false;
        if(std::abs(angle(v[3])-v[3])>.0001||v[4]<lower[4]||v[4]>upper[4]||v[5]<lower[5]||v[5]>upper[5])return false;
        if(c.vertical?(c.vertical<lower[7]||c.vertical>upper[7]):(c.fov<lower[6]||c.fov>upper[6]))return false;
        return free(eye(c),eye(c))&&(!previous||free(eye(*previous),eye(c)));
    };
    auto attempt=[&](double turn,double lift,bool shorten,bool shift){
        EditorCamera c=request;
        c.fov=clamp(6,c.fov);
        if(c.vertical)c.vertical=clamp(7,c.vertical);
        auto v=val;
        v[3]=angle(v[3]+turn);v[4]=clamp(4,v[4]+lift);
        c.restore(v);
        auto ray=c.view().row(2).toVector3D();
        double start=lower[5],end=upper[5];
        if(!shift&&!slabs(inv.map(focus),inv.mapVector(ray),lo,hi,start,end))return false;
        double distance=std::clamp(double(val[5]),start,end);
        if(previous&&recovering&&p.returnSpeed>0)
            distance=std::max(start,std::min(distance,previous->values()[5]+dt*p.returnSpeed));
        if(shift){
            auto pt=inv.map(focus+ray*distance);
            for(int i=0;i<3;i++)pt[i]=clamp(i,pt[i]);
            V newFocus=frame.map(pt)-ray*distance;
            for(int i=0;i<3;i++)v[i]=newFocus[i];
        }
        auto fits=[&](double d){
            v[5]=float(d);c.restore(v);
            return valid(c)&&(!p.collision||free(V(v[0],v[1],v[2]),eye(c)));
        };
        if(!fits(distance)){
            if(!shorten||!fits(start))return false;
            double safe=start;
            for(int i=0;i<24;i++){
                double mid=(safe+distance)*.5;
                if(fits(mid))safe=mid;else distance=mid;
            }
            if(!fits(safe))return false;
            blocked=true;
        }
        out=c;return true;
    };
    if(!invalid){
        found=attempt(0,0,p.strategy==0||p.strategy==3,false);
        if(!found&&(p.strategy==1||p.strategy==3)){
            for(int i:{15,-15,30,-30,60,-60,90,-90,180})
                if(attempt(i,0,false,false)||attempt(0,i/2.,false,false)){found=blocked=true;break;}
        }
        if(!found&&p.alternative==1)found=attempt(0,0,true,true);
        if(!found&&p.alternative!=2&&previous&&valid(*previous)){
            out=*previous;found=blocked=true;status+="Última vista válida. ";
        }
    }
    if(!found){
        invalid=true;status+="Sin encuadre admisible. Vista suspendida. ";
        changes.clear();return previous.value_or(request);
    }
    effective=eye(out);
    recovering=blocked||(recovering&&out.values()[5]<clamp(5,val[5]));
    previous=out;
    if(blocked)status+="Obstáculo o límite activo. ";
    if(!blocked&&recovering)status+="Recuperando distancia. ";
    // Orthographic rays start at the near plane aligned with the favored point.
    V origin=effective;
    if(out.vertical){
        auto back=out.view().row(2).toVector3D();
        origin=favored+back*std::max(0.f,V::dotProduct(effective-favored,back)-out.nearClip);
    }
    std::map<Uuid,VisualChange> next;
    for(auto& o:obstacles){
        bool hit=o.effect&&intersects(geo,o,origin,favored);
        if(hit||o.away)status+=QString::fromStdString(entity(o.id)->name)+" · ";
        if(hit&&o.effect==3)silhouette=true;
        float old=changes.count(o.id)?changes[o.id].opacity:1;
        double goal=hit&&o.effect==1?p.alpha:1;
        double step=p.fade?dt/p.fade:1;
        float factor=old+std::clamp(goal-old,-step,step);
        if(o.away||(hit&&o.effect==2))factor=0;
        if(factor<1||(hit&&o.effect==4))next[o.id]={factor,hit&&o.effect==4};
    }
    changes=std::move(next);
    if(out.values()!=val||out.vertical!=request.vertical||out.fov!=request.fov)
        status+=QString("Giro %1° · inclinación %2° · distancia %3 m · %4 %5")
            .arg(out.values()[3],0,'f',1).arg(out.values()[4],0,'f',1).arg(out.values()[5],0,'f',2)
            .arg(out.vertical?"alto":"campo").arg(out.vertical?out.vertical:out.fov,0,'f',1);
    if(status.isEmpty())status="Vista admisible";
    return out;
}

void Guard::draw(QPainter& painter,QMatrix4x4 vp,QSize size)const{
    if(!(debug||show||invalid))return;
    painter.save();
    auto screen=[&](V p)->std::optional<QPointF>{
        auto v=vp*QVector4D(p,1);
        if(v.w()<=0||std::abs(v.z())>v.w())return {};
        return QPointF((1+v.x()/v.w())*.5*size.width(),(1-v.y()/v.w())*.5*size.height());
    };
    auto line=[&](V a,V b){
        auto x=screen(a),y=screen(b);
        if(x&&y)painter.drawLine(*x,*y);
    };
    auto box=[&](QMatrix4x4 m,V l,V h){
        V points[8];
        for(int i=0;i<8;i++){
            points[i]=m.map(V(i&1?h.x():l.x(),i&2?h.y():l.y(),i&4?h.z():l.z()));
            for(int bit:{1,2,4})if(i&bit)line(points[i],points[i-bit]);
        }
    };
    painter.setPen(QPen(QColor("#ffaa62"),1,Qt::DashLine));
    for(auto& o:obstacles)if(o.blocks)box(o.inverse.inverted(),o.low,o.high);
    painter.setPen(QPen(QColor("#61ffcf"),2));
    V l=lo,h=hi;
    for(int i=0;i<3;i++){if(l[i]<-10000)l[i]=-10;if(h[i]>10000)h[i]=10;}
    if(lo!=V(-1e12,-1e12,-1e12)||hi!=V(1e12,1e12,1e12))box(frame,l,h);
    painter.fillRect(QRect(4,size.height()-57,size.width()-8,53),QColor(12,20,32,235));
    auto label=[](V v){return QString("(%1, %2, %3)").arg(v.x(),0,'f',2).arg(v.y(),0,'f',2).arg(v.z(),0,'f',2);};
    painter.setPen(invalid?QColor("#ffbab4"):Qt::white);
    QString coords="Deseada "+label(desired)+" · Efectiva "+(invalid?"—":label(effective));
    if(painter.fontMetrics().horizontalAdvance(coords)>size.width()-24){
        painter.fillRect(QRect(4,size.height()-76,size.width()-8,19),QColor(12,20,32,235));
        painter.drawText(12,size.height()-57,"Deseada "+label(desired));
        coords="Efectiva "+(invalid?QString("—"):label(effective));
    }
    painter.drawText(12,size.height()-37,coords);
    painter.drawText(12,size.height()-15,painter.fontMetrics().elidedText(status,Qt::ElideRight,size.width()-25));
    painter.restore();
}
void limitPage(QTabWidget* tabs,CameraLimits& limits,bool& use,const Scene& scene,const Uuid& self,std::function<void(int)> update){
    auto root=new QWidget;tabs->addTab(root,"Restricciones");
    auto layout=new QVBoxLayout(root);
    auto enable=new QCheckBox("Aplicar restricciones y visibilidad por modo");
    enable->setChecked(use);enable->setObjectName("useGuard");
    layout->addWidget(enable);
    auto modes=new QTabWidget;layout->addWidget(modes);
    modes->setEnabled(use);
    QObject::connect(enable,&QCheckBox::toggled,root,[=,&use](bool b){use=b;modes->setEnabled(b);update(modes->currentIndex());});
    QObject::connect(modes,&QTabWidget::currentChanged,root,[=](int i){update(i);});
    QStringList categories={"Pared","Techo","Piso o rampa","Decoración","Otra"};
    for(int mode:{0,1}){
        auto& p=limits[mode];
        auto sections=new QTabWidget;modes->addTab(sections,mode?"Táctica":"Exploración");
        auto refresh=[=]{update(mode);};
        auto page=[&](QString title){
            auto area=new QScrollArea;area->setWidgetResizable(true);
            auto w=new QWidget;area->setWidget(w);sections->addTab(area,title);
            return new QFormLayout(w);
        };
        auto f=page("Colisión");
        auto flag=[&](QString label,bool& value){
            auto c=new QCheckBox(label);c->setChecked(value);f->addRow(c);
            QObject::connect(c,&QCheckBox::toggled,c,[=,&value](bool b){value=b;refresh();});
        };
        auto choice=[&](QString label,int& value,QStringList options){
            auto c=new QComboBox;c->addItems(options);c->setCurrentIndex(value);f->addRow(label,c);
            QObject::connect(c,&QComboBox::currentIndexChanged,c,[=,&value](int i){value=i;refresh();});
        };
        auto field=[=](double& value,double lo,double hi){
            auto s=new QDoubleSpinBox;s->setDecimals(3);s->setRange(lo,hi);s->setValue(value);
            s->setSingleStep(.05);s->setMaximumWidth(108);
            QObject::connect(s,&QDoubleSpinBox::valueChanged,s,[=,&value](double x){value=x;refresh();});
            return s;
        };
        auto filter=[&](int& mask){
            for(int i=0;i<categories.size();i++){
                auto c=new QCheckBox(categories[i]);c->setChecked(mask&(1<<i));f->addRow(c);
                QObject::connect(c,&QCheckBox::toggled,c,[=,&mask](bool b){mask=b?mask|(1<<i):mask&~(1<<i);refresh();});
            }
        };
        auto reference=[&](QString label,Uuid& id,QString empty,bool regions){
            auto box=new QComboBox;box->setMaximumWidth(170);box->addItem(empty,"");
            for(auto& e:scene.entities())if(e.id!=self&&bool(e.zone)==regions)
                box->addItem(QString::fromStdString(e.name+" · "+e.id.substr(0,6)),QString::fromStdString(e.id));
            auto k=QString::fromStdString(id);
            if(box->findData(k)<0)box->addItem("Referencia inválida",k);
            box->setCurrentIndex(box->findData(k));f->addRow(label,box);
            QObject::connect(box,&QComboBox::currentIndexChanged,box,[=,&id]{id=box->currentData().toString().toStdString();refresh();});
        };
        flag("Proteger el volumen de cámara",p.collision);
        flag("Dibujar guías y diagnóstico",p.diagram);
        choice("Estrategia",p.strategy,{"Aproximar","Reubicar","Última válida","Aproximar y reubicar"});
        choice("Sin solución",p.alternative,{"Última válida","Desplazar foco o conservar","Suspender vista"});
        f->addRow("Radio m",field(p.radius,.001,100));f->addRow("Margen m",field(p.padding,0,100));
        f->addRow("Distancia mínima",field(p.minimum,.01,500));f->addRow("Retorno m/s · 0 inmediato",field(p.returnSpeed,0,500));
        filter(p.obstacles);
        f=page("Visibilidad");
        QStringList effects={"Sin tratamiento","Transparencia","Ocultación","Silueta","Recorte circular"};
        choice("Oclusión",p.effect,effects);
        reference("Favorecer",p.target,"Personaje",false);
        f->addRow("Opacidad",field(p.alpha,0,1));f->addRow("Transición s",field(p.fade,0,30));
        f->addRow("Radio recorte px",field(p.cut,2,2000));
        auto group=[&](QString label,int& value){
            auto box=new QSpinBox;box->setRange(0,99);box->setSpecialValueText("Ninguno");box->setValue(value);
            f->addRow(label,box);
            QObject::connect(box,&QSpinBox::valueChanged,box,[=,&value](int i){value=i;refresh();});
        };
        group("Ocultar grupo",p.group);
        filter(p.occluders);
        f=page("Límites");
        choice("Referencia",p.frame,{"Mundo","Personaje","Entidad y rumbo","Rumbo del personaje","Foco solicitado"});
        reference("Entidad",p.reference,"Sin referencia",false);
        f->addRow("Orientación relativa °",field(p.angle,-360,360));
        f->addRow(new QLabel("Activar · mínimo y máximo en referencia local"));
        QStringList labels={"X","Altura Y","Z","Giro °","Inclinación °","Distancia","Campo °","Alto ortográfico","Región X","Región Y","Región Z"};
        for(int i=0;i<labels.size();i++){
            auto& b=p.ranges[i];
            auto on=new QCheckBox(labels[i]);on->setChecked(b.on);
            auto row=new QHBoxLayout;row->addWidget(field(b.low,-10000,10000));row->addWidget(field(b.high,-10000,10000));
            f->addRow(on,row);
            QObject::connect(on,&QCheckBox::toggled,on,[=,&b](bool v){b.on=v;refresh();});
        }
        f=page("Objetos");
        auto list=new QComboBox;list->setMaximumWidth(250);f->addRow(list);
        for(auto& e:scene.entities())if(!e.mesh.resource.empty()){
            list->addItem(QString::fromStdString(e.name+" · "+e.id.substr(0,6)),QString::fromStdString(e.id));
            if(std::none_of(p.objects.begin(),p.objects.end(),[&](auto& x){return x.id==e.id;}))
                p.objects.push_back({e.id,{}});
        }
        auto stack=new QStackedWidget;f->addRow(stack);
        for(int i=0;i<list->count();i++){
            auto& rule=*std::find_if(p.objects.begin(),p.objects.end(),[&](auto& x){return x.id==list->itemData(i).toString().toStdString();});
            auto card=new QWidget;stack->addWidget(card);f=new QFormLayout(card);
            choice("Categoría",rule.category,categories);
            choice("Colisión",rule.collision,{"Por categoría","Bloquear","Excluir"});
            choice("Visual",rule.visual,QStringList{"Por categoría"}+effects);
            group("Grupo",rule.group);
            reference("Visible en zona",rule.region,"Cualquier zona",true);
        }
        QObject::connect(list,&QComboBox::currentIndexChanged,stack,&QStackedWidget::setCurrentIndex);
    }
}

void guardPanel(QWidget* owner,Viewport& view,const Scene& scene){
    auto& guard=view.guard;
    QDialog dialog(owner);dialog.setWindowTitle("Restricciones · simulación temporal de F5");
    QVBoxLayout layout(&dialog);
    auto info=new QLabel(guard.status);info->setWordWrap(true);layout.addWidget(info);
    auto debug=new QCheckBox("Mostrar volumen, límites y posición efectiva");debug->setChecked(guard.debug);
    layout.addWidget(debug);
    auto list=new QListWidget;layout.addWidget(list);
    layout.addWidget(new QLabel("Desmarcá para simular ausencia solo en cámara y representación."));
    for(auto& e:scene.entities())if(!e.mesh.resource.empty()){
        auto row=new QListWidgetItem(QString::fromStdString(e.name),list);
        row->setData(Qt::UserRole,QString::fromStdString(e.id));
        row->setCheckState(guard.absent.count(e.id)?Qt::Unchecked:Qt::Checked);
    }
    auto close=new QPushButton("Aplicar y volver");layout.addWidget(close);
    QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept);
    dialog.resize(490,420);
    if(dialog.exec()!=QDialog::Accepted)return;
    guard.debug=debug->isChecked();
    for(int i=0;i<list->count();i++){
        auto row=list->item(i);auto key=row->data(Qt::UserRole).toString().toStdString();
        if(row->checkState()==Qt::Checked)guard.absent.erase(key);else guard.absent.insert(key);
    }
}
Scene interiorDemo(){
    auto base=zoneDemo();
    auto items=base.entities();
    auto fresh=[](){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();};
    auto& follow=items[1];follow.local.rotationDegrees={-15,0,0};
    follow.camera->fov=64;follow.camera->distance=4.6;follow.camera->height=.95;
    auto& t=*follow.camera->tracking;t.behind=0;t.shape=0;t.lead=0;
    ViewRules rules;
    rules.collision=true;rules.strategy=3;rules.effect=1;rules.minimum=.75;rules.returnSpeed=2;
    rules.ranges[3]={true,-70,70};rules.ranges[4]={true,8,55};
    rules.ranges[5]={true,.75,7};rules.ranges[1]={true,.25,9};
    rules.ranges[7]={true,6,17};
    auto piece=[&](std::string label,Vec3 at,Vec3 scale,int category,int collision,int visual,int group=0,float pitch=0){
        Entity e;e.id=fresh();e.name=label;e.mesh=sample::cube;
        e.local.position=at;e.local.scale=scale;e.local.rotationDegrees[2]=pitch;
        rules.objects.push_back({e.id,{},category,collision,visual,group});
        items.push_back(e);
    };
    piece("Sala oeste · piso",{-1,-.06f,.5f},{4,.12f,5},2,1,1);
    piece("Pasillo · rampa",{2,.91f,0},{2.83f,.12f,2},2,1,1,0,45);
    piece("Sala alta · piso",{4,1.94f,0},{2,.12f,2},2,1,1);
    piece("Sala oeste · fondo",{-1,1.5f,-2},{4,3,.16f},0,1,0);
    piece("Sala oeste · lateral",{-3,1.5f,.5f},{.14f,3,5},0,1,0);
    piece("Sala oeste · pared de prueba",{-1.5f,1.5f,2.7f},{2.9f,3,.14f},0,1,0);
    piece("Sala oeste · división visual",{-1.35f,1.3f,1.95f},{2.6f,2.6f,.12f},3,2,2);
    piece("Pasillo · norte",{2,2.2f,-1.08f},{2.85f,2.4f,.15f},0,1,0,0,45);
    piece("Pasillo · sur",{2,2.2f,1.08f},{2.85f,2.4f,.15f},0,2,3,0,45);
    piece("Sala alta · fondo",{4,3.25f,-1.12f},{2,2.5f,.14f},0,1,0);
    piece("Sala alta · lateral",{5.1f,3.25f,0},{.14f,2.5f,2.3f},0,1,0);
    piece("Sala alta · ventana visual",{4,3.25f,1.12f},{2,2.5f,.14f},0,2,5);
    piece("Sala alta · techo",{4,4.6f,0},{2.25f,.14f,2.35f},1,1,2,1);
    rules.objects.back().region=items[6].id;
    piece("Sala oeste · techo",{-1,3.55f,.5f},{4.2f,.14f,5.2f},1,1,2,2);
    for(auto& e:items)if(e.camera){
        auto& modes=e.camera->limits.emplace();
        modes[0]=modes[1]=rules;
        modes[1].group=1;
        for(auto& p:modes)if(e.camera->style!=CameraStyle::Follow){
            p.ranges[3].on=p.ranges[4].on=p.ranges[5].on=p.ranges[1].on=false;
            for(auto& r:p.objects)if(r.category==1)r.collision=2;
        }
    }
    Scene scene(base.id(),std::move(items));scene.space=base.space;scene.shows=base.shows;addPresentationDemo(scene);return scene;
}
}
