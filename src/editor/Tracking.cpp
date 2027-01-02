#include "GameCamera.h"
#include "scene/TrackingFields.h"
#include <QtWidgets>
namespace en {
namespace {
using V=QVector3D;
struct Subject { V at; double weight,radius; int priority; bool required; };
std::optional<V> resolve(const Scene& scene,const Uuid& id){
    for(auto& e:scene.entities())if(e.id==id)return scenePoint(scene,id);
    return {};
}
std::vector<Subject> collect(GameCamera& rig,const Scene& scene,double dt){
    auto& p=rig.active();
    auto& t=*p.tracking;
    auto& s=rig.tracks[rig.tactical];
    s.targets.resize(t.group.size()+1);
    std::vector<Subject> result;
    for(size_t i=0;i<s.targets.size();++i){
        auto& m=s.targets[i];
        auto g=i?t.group[i-1]:Interest{p.targetId,{},t.weight,t.radius,t.priority,bool(t.required)};
        if(m.simulation==3)continue;
        auto pos=g.id.empty()?std::optional<V>(i?V(g.point[0],g.point[1],g.point[2]):rig.player):resolve(scene,g.id);
        QString label=QString(" %1 %2 · ").arg(i).arg(g.required?"obligatorio":"secundario");
        if(!pos||m.simulation==4)s.status+=label+"referencia inválida.";
        if(pos&&!g.id.empty()&&i)*pos+=V(g.point[0],g.point[1],g.point[2]);
        if(m.simulation==1||m.simulation==4)pos.reset();
        if(pos&&m.simulation==2)s.status+=label+"oculto, sigue disponible.";
        if(!pos){m.lost=true;m.returned=0;}
        if(m.lost&&pos){
            m.returned+=dt;
            if(t.recover==2||(t.recover==1&&m.returned<t.stable))pos.reset();
            else m.lost=false;
        }
        if(pos){m.last=pos;m.missing=0;}
        else{
            m.missing+=dt;
            s.status+=label+"sin recuperar.";
            if(t.loss==0||((t.loss==1||t.loss==3)&&m.missing<t.wait))pos=m.last;
            else if(t.loss==3){
                if(t.substitute!=g.id&&!t.substitute.empty())pos=resolve(scene,t.substitute);
                s.status+=pos?" Sustituto explícito.":" Sustituto no disponible.";
            }
        }
        if(pos)result.push_back({*pos,g.weight,g.radius,g.priority,g.required});
    }
    return result;
}
struct Region {
    double l,r,u,d,x,y;
    bool round;
    QPointF correction(double a,double b,double scale,bool center)const{
        a-=x;b-=y;
        double h=std::abs(a)/(a<0?l:r),v=std::abs(b)/(b<0?d:u);
        double ratio=round?std::hypot(h,v):std::max(h,v);
        if(ratio<=scale)return {};
        return QPointF(a,b)*(center?1:1-scale/ratio);
    }
};
Region region(const Tracking& t,double w,double h){
    if(t.units)w=h=1;
    bool asym=t.shape==4;
    double y=t.shape==2?t.width*std::min(w,h):t.height*h;
    double x=t.shape==2?y:t.width*w;
    return {asym?t.left*w:x,asym?t.right*w:x,asym?t.up*h:y,asym?t.down*h:y,
        t.cx*w,t.cy*h,t.shape==2||t.shape==3};
}
void approach(float& x,float& v,double goal,double dt,const Tracking& t){
    double diff=goal-x;
    double speed=std::copysign(std::min(t.speed,std::sqrt(2*t.brake*std::abs(diff))),diff);
    double step=(std::abs(v)>std::abs(speed)||v*speed<0?t.brake:t.accel)*dt;
    if(t.reverse&&v*speed<0)speed=0;
    v+=std::clamp(speed-v,-step,step);
    if(diff==0||(v*dt*diff>0&&std::abs(v*dt)>=std::abs(diff))){x=goal;v=0;}
    else x+=v*dt;
}
}
bool GameCamera::advance(const Scene& scene,double dt,double aspect,double scale){
    auto& p=active();
    if(!p.tracking||p.style==CameraStyle::Fixed)return false;
    auto& t=*p.tracking;
    auto& s=tracks[tactical];
    s.status.clear();
    auto group=collect(*this,scene,dt);
    if(group.empty()){
        s.status+=" Sin objetivos. Encuadre congelado.";
        if(!s.ready){s.focus={};s.yaw=p.yaw;s.pitch=p.pitch;s.ready=true;}
        return true;
    }
    V primary=group.front().at;
    std::stable_sort(group.begin(),group.end(),[](auto a,auto b){
        return a.required!=b.required?a.required>b.required:a.priority>b.priority;
    });
    V goal,right,up,back;
    double zoom=0;
    const double tangent=std::tan(qDegreesToRadians(p.fov*.5));
    const bool ortho=p.vertical>0;
    const double base=ortho?p.vertical:p.distance;
    for(;;){
        goal={};double weights=0;
        for(auto& a:group){goal+=a.at*a.weight;weights+=a.weight;}
        goal/=weights;
        double yaw=p.yaw+(t.behind&&p.trackPlayer?heading+180:0),pitch=p.pitch;
        if(t.aim&&group.size()>1){
            auto delta=goal-group.front().at;
            if(delta.lengthSquared()>0){
                yaw+=qRadiansToDegrees(std::atan2(delta.x(),delta.z()));
                pitch=std::clamp(pitch+qRadiansToDegrees(std::asin(double(delta.normalized().y()))),-89.,89.);
            }
        }
        auto turn=[&](double from,double to){
            if(!s.ready)return to;
            double d=std::remainder(to-from,360.);
            return from+(t.turn==2?0:t.turn==1?std::clamp(d,-dt*t.angular,dt*t.angular):d);
        };
        double y=turn(s.yaw,yaw),x=turn(s.pitch,pitch);
        QMatrix4x4 m;m.rotate(-p.roll,0,0,1);m.rotate(x,1,0,0);m.rotate(-y,0,1,0);
        right=m.row(0).toVector3D();up=m.row(1).toVector3D();back=m.row(2).toVector3D();
        zoom=base;
        double far=p.farPlane;
        bool clipped=false;
        if(t.fit&&group.size()>1)for(auto& a:group){
            V delta=a.at-goal-p.pivot-V(t.offsetX,p.height,t.offsetZ);
            double z=V::dotProduct(delta,back);
            far=std::min(far,p.farPlane+z-a.radius);
            if(ortho)clipped|=p.distance-z-a.radius<p.nearPlane||p.distance>far;
            else zoom=std::max(zoom,z+a.radius+p.nearPlane);
            for(int i:{0,1}){
                double extent=std::abs(V::dotProduct(delta,i?up:right));
                double k=scale*(i?1:aspect)*(1-2*t.margin);
                zoom=std::max(zoom,ortho?2*(extent+a.radius)/k:
                    z+(extent+a.radius*std::hypot(1.,k*tangent))/(k*tangent));
            }
        }
        if(group.size()>1&&t.fit&&(clipped||zoom>std::max(t.limit,base)||(!ortho&&zoom>far))){
            if(!group.back().required||t.fallback){
                s.status+=group.back().required?" Se prioriza un obligatorio.":" Secundario fuera del encuadre.";
                group.pop_back();continue;
            }
            s.status+=" No caben todos los obligatorios.";
            zoom=std::max(base,std::min(zoom,t.limit));
        }
        s.yaw=y;s.pitch=x;break;
    }
    bool snap=!s.ready||(t.warp&&!t.jump&&(goal-s.last).length()>=t.warp);
    int modes[]={t.x,t.y,t.z};
    if(snap){
        s.history.clear();s.velocity={};s.anticipation={};
        for(int i=0;i<3;i++)if(!s.ready||modes[i]!=2)s.focus[i]=goal[i];
    }
    V motion=snap?V{}:goal-s.last;
    s.last=goal;
    if(t.leadMode==1){
        double a=qDegreesToRadians(heading);
        s.anticipation=V(std::sin(a),0,std::cos(a))*t.lead;
    }else if(dt>0&&!motion.isNull())
        s.anticipation=(t.leadMode?motion.normalized():motion/dt)*t.lead;
    else if(!t.stop)s.anticipation={};
    s.time+=dt;
    bool zone=t.shape&&(t.soft||t.hard);
    V reference=zone&&t.reference==1?primary:goal;
    if(!zone||t.reference==2)reference+=s.anticipation;
    s.history.emplace_back(s.time,reference);
    double at=s.time-t.delay;
    while(s.history.size()>1&&s.history[1].first<=at)s.history.pop_front();
    auto [time,want]=s.history.front();
    if(time<at&&s.history.size()>1)want+=(s.history[1].second-want)*((at-time)/(s.history[1].first-time));
    if(snap||s.ortho!=ortho||t.fit!=1||group.size()<2)s.zoom=zoom;
    else s.zoom+=(zoom-s.zoom)*(1-std::exp(-dt*t.speed));
    s.ortho=ortho;
    s.span=scale*(ortho?s.zoom:2*s.zoom*tangent);
    auto correct=[&](V anchor,double factor,bool center,bool rigid){
        V ref=rigid?reference:want;
        // Group and anticipation use the authored focus height. The primary
        // reference explicitly tracks the support point instead.
        V d=ref-anchor-p.pivot-V(t.offsetX,t.reference==1?p.height:0,t.offsetZ);
        double depth=V::dotProduct(back,d);
        double h=scale*(ortho?s.zoom:2*(s.zoom-depth)*tangent);
        if(h<=0){s.status+=" Referencia detrás de cámara.";return goal;}
        s.span=h;
        auto z=region(t,h*aspect,h);
        double a=V::dotProduct(right,d),b=V::dotProduct(up,d);
        auto shift=z.correction(a,b,factor,center);
        if(center&&t.correction==2&&motion.isNull())shift={a-z.x,b-z.y};
        return anchor+right*shift.x()+up*shift.y();
    };
    // A screen region constrains transverse motion only. Follow depth separately.
    V plane=s.focus+back*V::dotProduct(want-s.focus,back);
    V target=zone?(t.soft?correct(plane,1,t.correction,false):plane):want;
    int steps=std::max(1,int(std::ceil(dt*120-1e-8)));
    for(int i=0;i<3;++i){
        if(modes[i]!=2&&(!modes[i]||snap))s.focus[i]=target[i];
        else if(modes[i]==1)for(int j=0;j<steps;++j)
            approach(s.focus[i],s.velocity[i],target[i],dt/steps,t);
    }
    V delta=s.focus-goal;
    if(t.gap&&delta.length()>t.gap)delta=delta.normalized()*t.gap;
    V limited=goal+delta;
    if(zone&&t.hard)limited=correct(limited,t.soft?t.outer:1,false,true);
    for(int i=0;i<3;++i)if(modes[i]!=2)s.focus[i]=limited[i];
    if((s.focus-limited).length()>.001)s.status+=" Eje bloqueado impide corregir.";
    if(t.gap&&(s.focus-goal).length()>t.gap+.001)s.status+=" Separación incompatible con región rígida o bloqueo.";
    s.ready=true;
    return true;
}
void trackingPage(QTabWidget* tabs,Tracking& t,QCheckBox* enabled,const std::vector<Entity>& items,const Uuid& id,std::function<void()> refresh){
    auto page=new QWidget;
    tabs->addTab(page,"Seguimiento");
    auto layout=new QVBoxLayout(page);
    layout->addWidget(enabled);
    auto sections=new QTabWidget;
    layout->addWidget(sections);
    sections->setEnabled(enabled->isChecked());
    QObject::connect(enabled,&QCheckBox::toggled,sections,[=](bool on){sections->setEnabled(on);refresh();});
    auto form=[&](QString label){
        auto area=new QScrollArea;
        area->setWidgetResizable(true);
        auto w=new QWidget;
        area->setWidget(w);
        sections->addTab(area,label);
        return new QFormLayout(w);
    };
    auto choices=[&items,id](QComboBox* box,QString empty,const Uuid& selected){
        box->setMaximumWidth(195);
        box->addItem(empty,"");
        for(auto& e:items)if(e.id!=id)
            box->addItem(QString::fromStdString(e.name+" · "+e.id.substr(0,6)),QString::fromStdString(e.id));
        auto key=QString::fromStdString(selected);
        if(box->findData(key)<0)box->addItem("Inválido · "+key,key);
        box->setCurrentIndex(box->findData(key));
    };
    auto fill=[&](QFormLayout* f,QStringList keys){
        for(auto key:keys){
            for(auto field:options)if(key==field.key){
                auto box=new QComboBox;
                box->setObjectName("tracking_"+key);
                box->addItems(QString::fromUtf8(field.choices).split('/'));
                box->setCurrentIndex(t.*field.value);
                f->addRow(field.label,box);
                QObject::connect(box,&QComboBox::currentIndexChanged,page,[=,&t](int n){t.*field.value=n;refresh();});
            }
            for(auto field:numbers)if(key==field.key){
                auto spin=new QDoubleSpinBox;
                spin->setDecimals(3);spin->setRange(field.low,field.high);spin->setSingleStep(.05);
                spin->setValue(t.*field.value);
                f->addRow(field.label,spin);
                QObject::connect(spin,&QDoubleSpinBox::valueChanged,page,[=,&t](double n){t.*field.value=n;refresh();});
            }
        }
    };
    fill(form("Movimiento"),{ "x", "y", "z", "turn", "behind", "offsetX", "offsetZ", "speed", "accel", "brake", "angular", "delay", "lead", "leadMode", "stop", "reverse", "gap", "warp", "jump"});
    fill(form("Zonas"),{ "shape", "units", "soft", "hard", "correction", "reference", "width", "height", "left", "right", "up", "down", "cx", "cy", "outer"});
    auto policies=form("Encuadre y pérdida");
    fill(policies,{ "weight", "priority", "required", "fit", "aim", "margin", "limit", "fallback", "loss", "wait", "recover", "stable"});
    auto sub=new QComboBox;choices(sub,"Sin sustituto",t.substitute);
    policies->addRow("Sustituto",sub);
    QObject::connect(sub,&QComboBox::currentIndexChanged,page,[=,&t]{t.substitute=sub->currentData().toString().toStdString();refresh();});
    auto group=form("Grupo");
    group->addRow(new QLabel("Principal en Encuadre · posición o desfase XYZ en m"));
    auto add=new QPushButton("Agregar entidad o punto");
    group->addRow(add);
    auto append=[=,&t](Interest g){
        auto w=new QGroupBox;
        auto f=new QFormLayout(w);
        group->addRow(w);
        auto box=new QComboBox;choices(box,"Punto del mundo",g.id);
        f->addRow("Referencia",box);
        auto required=new QCheckBox("Obligatorio");required->setChecked(g.required);
        f->addRow(required);
        QList<QDoubleSpinBox*> values;
        for(QString name:{"X","Y","Z","Peso","Radio m","Prioridad"}){
            auto spin=new QDoubleSpinBox;
            int i=values.size();
            spin->setDecimals(i==5?0:3);
            spin->setRange(i<3?-9999:i==3?.001:0,i==5?10:i==3?10000:9999);
            spin->setValue(i<3?g.point[i]:i==3?g.weight:i==4?g.radius:g.priority);
            values.append(spin);f->addRow(name,spin);
        }
        auto update=[=,&t]{
            int index=group->indexOf(w);
            // Each card occupies one spanning row.
            int row;QFormLayout::ItemRole role;
            group->getItemPosition(index,&row,&role);
            if(row<2||size_t(row-2)>=t.group.size())return;
            auto& target=t.group[row-2];
            target.id=box->currentData().toString().toStdString();
            target.required=required->isChecked();
            for(int i=0;i<3;i++)target.point[i]=values[i]->value();
            target.weight=values[3]->value();target.radius=values[4]->value();target.priority=int(values[5]->value());
            refresh();
        };
        for(auto spin:values)QObject::connect(spin,&QDoubleSpinBox::valueChanged,w,update);
        QObject::connect(required,&QCheckBox::toggled,w,update);
        QObject::connect(box,&QComboBox::currentIndexChanged,w,update);
        auto remove=new QPushButton("Quitar objetivo");f->addRow(remove);
        QObject::connect(remove,&QPushButton::clicked,w,[=,&t]{
            int row;QFormLayout::ItemRole role;
            group->getWidgetPosition(w,&row,&role);
            t.group.erase(t.group.begin()+row-2);
            auto taken=group->takeRow(w);delete taken.fieldItem;
            w->hide();w->deleteLater();refresh();
        });
    };
    for(auto& g:t.group)append(g);
    QObject::connect(add,&QPushButton::clicked,page,[=,&t]{t.group.emplace_back();append(t.group.back());refresh();});
}

void simulation(QWidget* owner,GameCamera& rig){
    auto& p=rig.active();
    if(!p.tracking||p.style==CameraStyle::Fixed){
        QMessageBox::information(owner,"Seguimiento","Activá el seguimiento avanzado en una cámara de seguimiento u orbital.");return;
    }
    auto& s=rig.tracks[rig.tactical];
    s.targets.resize(1+p.tracking->group.size());
    QDialog d(owner);d.setWindowTitle("Simular objetivos · solo durante F5");
    QFormLayout f(&d);
    auto status=new QLabel(s.status.isEmpty()?"Sin incidencias":s.status);
    status->setWordWrap(true);f.addRow(status);
    for(size_t i=0;i<s.targets.size();++i){
        auto b=new QComboBox;
        b->addItems({"Disponible","No disponible","Oculto pero disponible","Retirar del grupo","Referencia inválida"});
        b->setCurrentIndex(s.targets[i].simulation);
        f.addRow(i?QString("Objetivo %1").arg(i):"Principal",b);
        QObject::connect(b,&QComboBox::currentIndexChanged,&d,[&s,i](int n){s.targets[i].simulation=n;});
    }
    auto close=new QPushButton("Volver al juego");f.addRow(close);
    QObject::connect(close,&QPushButton::clicked,&d,&QDialog::accept);
    d.exec();
}
void drawZone(QPainter& painter,const Tracking& t,QSize size,double span){
    if(!t.shape||span<=0)return;
    double scale=size.height()/span;
    auto r=region(t,size.width(),size.height());
    if(!t.units)scale=1;
    painter.save();
    painter.translate(size.width()*.5+r.x*scale,size.height()*.5-r.y*scale);
    auto draw=[&](double k,QColor color){
        painter.setPen(QPen(color,2,Qt::DashLine));
        k*=scale;
        QRectF rect(-r.l*k,-r.u*k,(r.l+r.r)*k,(r.u+r.d)*k);
        if(r.round)painter.drawEllipse(rect);else painter.drawRect(rect);
    };
    if(t.soft)draw(1,QColor("#43ffdf"));
    if(t.hard)draw(t.soft?t.outer:1,QColor("#ffb449"));
    painter.restore();
}

}
