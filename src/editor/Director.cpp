#include "GameCamera.h"
#include <QPolygonF>
#include <QLineF>
#include <algorithm>
namespace en {
double curveValue(const Blend& b,double v){
    v=std::clamp(v,0.,1.);
    switch(b.curve){
    case 1:return v*v*(3-2*v);
    case 2:return v*v;
    case 3:return v*(2-v);
    case 4:return v*(3*b.a*(1-v)*(1-v)+3*b.b*(1-v)*v+v*v);
    default:return v;
    }
}
EditorCamera mixPose(EditorCamera from,EditorCamera to,const Blend& b,double t,float& opacity){
    double k=curveValue(b,t);
    opacity=0;
    if(t>=1||!b.kind)return to;
    auto x=from.values(),y=to.values();
    bool incompatible=(from.vertical>0)!=(to.vertical>0);
    bool fade=b.kind==2||b.kind==5||(incompatible&&b.fallback);
    if(fade)opacity=float(1-std::abs(2*k-1));
    if(incompatible||b.kind==2)return k<.5?from:to;
    auto out=to;
    if(b.kind!=3){
        for(int i=0;i<6;++i){
            double d=y[i]-x[i];
            if(i==3||i==4)d=std::remainder(d,360.);
            y[i]=x[i]+k*d;
        }
        out.restore(y);
        out.roll=from.roll+k*std::remainder(to.roll-from.roll,360.);
    }
    if(b.kind>=3){
        auto lerp=[&](double a,double z){return a+(z-a)*k;};
        out.fov=lerp(from.fov,to.fov);
        out.vertical=lerp(from.vertical,to.vertical);
        out.nearClip=lerp(from.nearClip?from.nearClip:x[5]*.005,to.nearClip?to.nearClip:to.values()[5]*.005);
        out.farClip=lerp(from.farClip?from.farClip:x[5]+250,to.farClip?to.farClip:to.values()[5]+250);
    }
    return out;
}
EditorCamera Director::render(EditorCamera dest){
    if(!initialized)return dest;
    opacity=0;
    if(running)dest=mixPose(source,dest,blend,elapsed/blend.seconds,opacity);
    return last=dest;
}
bool containsZone(const CameraZone& z,QVector3D p,double pad){
    if(std::abs(p.y())>z.height*.5+pad)return false;
    if(z.shape==1)return std::hypot(p.x(),p.z())<=z.width*.5+pad;
    if(z.shape!=2)return std::abs(p.x())<=z.width*.5+pad&&std::abs(p.z())<=z.length*.5+pad;
    QPolygonF poly;
    for(auto v:z.vertices)poly<<QPointF(v[0],v[1]);
    QPointF at(p.x(),p.z());
    if(poly.containsPoint(at,Qt::OddEvenFill))return true;
    for(int i=0;i<poly.size();i++){
        auto a=poly[i],v=poly[(i+1)%poly.size()]-a;
        double d=QPointF::dotProduct(v,v);
        if(d>0&&QLineF(at,a+v*std::clamp(QPointF::dotProduct(at-a,v)/d,0.,1.)).length()<=pad)return true;
    }
    return false;
}
namespace {
struct Request {
    Uuid key,id;
    int score,order;
    double since,distance;
    bool lock,force;
    QString label;
};
QString text(const Uuid& id){return QString::fromStdString(id);}
}
bool Director::resolve(GameCamera& r,const Scene& scene,double dt){
    auto& c=r.settings.inputs.director;
    auto& p=r.active();
    bool first=!initialized;
    bool switched=!first&&mode!=r.tactical;
    if(first){
        for(int i:{0,1}){base[i]=r.settings.modes[i].identity;r.defaults[i]=r.settings.modes[i];}
        previous=r.player;current=p.identity;last=r.pose();initialized=true;
    }
    mode=r.tactical;now+=dt;
    if(switched){discarded.clear();r.basis.reset();}
    bool repaint=running||switched;
    if(running&&(elapsed+=dt)>=blend.seconds){running=false;opacity=0;}
    log.clear();
    auto camera=[&](const Uuid& id)->const Entity*{
        for(auto& e:scene.entities())if(e.id==id&&e.camera)return &e;
        return nullptr;
    };
    std::vector<Request> list;
    std::map<Uuid,double> stamps;
    auto request=[&](Uuid key,Uuid id,int score,QString name,int order=0,double distance=-1,bool lock=false,bool force=false){
        auto e=camera(id);
        if(!e&&!id.empty()){log<<name+" · cámara inválida";return;}
        if(e&&e->camera->policy)score+=e->camera->policy->priority;
        if(force&&!c.allowForce){log<<name+" · fuerza no autorizada";force=false;}
        auto stamp=stamps[key]=entered.count(key)?entered[key]:now;
        list.push_back({key,id,score,order,stamp,distance,lock,force,name});
    };
    request(mode?"mode1":"mode0",base[mode],c.mode,mode?"Táctica":"Exploración");
    auto& show=r.playback;
    for(auto& [key,run]:show.requests)
        request("context"+key,run.shot().camera,run.sequence.priority,"Contexto · "+text(run.sequence.name));
    if(!show.returnTo.empty())request("recovery6",show.returnTo,show.returnPriority,"Retorno contextual");
    if(!manual[mode].empty())request("manual"+manual[mode],manual[mode],c.manual,"Manual");
    if(!forced.empty()&&c.allowForce)request("forced",forced,0,"Forzada",0,-1,false,true);
    if(!locked.empty())request("locked",locked,0,"Bloqueo explícito");
    for(auto& e:scene.entities())if(e.zone){
        auto& z=*e.zone;
        auto& m=states[e.id];
        auto label=text(e.name)+QString(" · orden %1").arg(z.order);
        if(!(enabled.count(e.id)?enabled[e.id]:z.enabled)||(z.mode&&z.mode!=1+int(mode))){
            m={};log<<label+" · deshabilitada o fuera de modo";continue;
        }
        bool ok=false;
        auto inv=QMatrix4x4(scene.worldMatrix(e.id).data()).inverted(&ok);
        if(!ok){log<<label+" · transformación inválida";continue;}
        auto local=inv.map(r.player);
        bool support=z.surface.empty()||z.surface==r.support;
        bool inside=support&&containsZone(z,local,m.inside?z.margin:0);
        auto delta=inv.mapVector(r.player-previous);
        if(inside&&!m.inside){
            m.until=0;
            m.age=0;m.latched=false;
            m.qualified=!z.direction||(z.direction==1&&delta.x()>0)||(z.direction==2&&delta.x()<0)||
                (z.direction==3&&delta.z()>0)||(z.direction==4&&delta.z()<0);
            if(m.qualified&&z.trigger==1)m.until=now+z.duration;
        }
        if(inside&&m.inside)m.age+=dt;
        if(!inside&&m.inside&&m.qualified&&(z.trigger!=2||m.age>=z.dwell)){
            if(z.trigger==3||z.leave==2)m.until=now+z.duration;
            m.latched=z.leave==1||z.leave==3;
            if(z.leave==0&&z.trigger!=3)m.until=0;
        }
        m.inside=inside;
        bool active=m.qualified&&(m.latched||now<m.until||
            (inside&&(z.trigger==0||(z.trigger==2&&m.age>=z.dwell))));
        if(!active){log<<label+(!support?" · otro apoyo":!inside?" · fuera":!m.qualified?" · dirección":" · condición pendiente");continue;}
        auto dest=m.latched&&z.leave==3?z.alternative:z.camera;
        if(!camera(dest)){log<<label+" · sin cámara válida";continue;}
        request(e.id,dest,priorities.count(e.id)?priorities[e.id]:z.priority,label,z.order,
                (scenePoint(scene,e.id)-r.player).length(),z.lock,z.force);
    }
    previous=r.player;
    auto& track=r.tracks[mode];
    auto active=camera(p.identity);
    bool lost=!track.targets.empty()&&track.targets.front().lost;
    if(lost&&p.tracking){
        auto& t=*p.tracking;
        if((t.loss==1||t.loss==3)&&track.targets.front().missing<t.wait)lost=false;
        if(t.loss==3&&t.substitute!=p.targetId&&std::any_of(scene.entities().begin(),scene.entities().end(),
            [&](auto& e){return e.id==t.substitute;}))lost=false;
    }
    if(active&&active->camera->policy&&lost){
        if(!active->camera->policy->backup.empty()&&recovering[mode].empty()){
            recovering[mode]=active->id;restore[mode]=false;returned[mode]=0;
        }
    }
    if(auto origin=camera(recovering[mode]);origin&&origin->camera->policy){
        auto id=origin->camera->policy->backup;
        if(restore[mode])returned[mode]+=dt;
        if((active==origin&&!track.targets.empty()&&!track.targets.front().lost)||
           (restore[mode]&&returned[mode]>=(origin->camera->tracking?origin->camera->tracking->stable:0.))){
            recovering[mode].clear();restore[mode]=false;
        }else if(id!=origin->id)request("backup",id,c.recovery,"Recuperación");
    }
    entered=std::move(stamps);
    if(!entered.count(released))released.clear();
    if(!entered.count(discarded))discarded.clear();

    auto better=[&](const Request& a,const Request& b){
        if(a.force!=b.force)return a.force;
        if(!a.force&&!locked.empty()&&(a.id==locked)!=(b.id==locked))return a.id==locked;
        if(a.score!=b.score)return a.score>b.score;
        if(!c.tie&&(a.id==current)!=(b.id==current))return a.id==current;
        if((c.tie==1||c.tie==2)&&a.since!=b.since)return c.tie==1?a.since>b.since:a.since<b.since;
        if(c.tie==4&&a.distance!=b.distance){
            if(a.distance<0||b.distance<0)return a.distance>=0;
            return a.distance<b.distance;
        }
        return a.order!=b.order?a.order<b.order:a.key<b.key;
    };
    std::sort(list.begin(),list.end(),better);
    auto next=std::find_if(list.begin(),list.end(),[&](auto& a){return a.key!=discarded;});
    for(auto& a:list){
        auto e=camera(a.id);
        log<<QString("%1 → %2 · %3 · %4").arg(a.label,e?text(e->name):"Temporal").arg(a.score)
            .arg(a.key==discarded?"Descartada":next!=list.end()&&a.key==next->key?"Preferida":"Menor precedencia");
    }
    chosen=next==list.end()?Uuid{}:next->key;
    if(next==list.end())return repaint;
    auto& n=*next;
    static const QStringList ties={"Actual","Reciente","Antigua","Orden","Proximidad"};
    log.prepend(QString("Empate · %1, orden y UUID · intervalo %2 s").arg(ties.at(c.tie)).arg(c.minimum));
    reason=n.label+" · prioridad "+QString::number(n.score);
    if(!switched&&n.id==current){
        lastPriority=n.score;
        if(n.lock&&lockOwner!=n.key&&released!=n.key){locked=n.id;lockOwner=n.key;}
        return repaint;
    }
    if(!switched&&!n.force){
        if(now-lastChange<c.minimum){reason+=" · intervalo mínimo";return repaint;}
        if(running&&blend.interrupt==1){reason+=" · en espera";return true;}
        if(running&&blend.interrupt==3&&n.score<=lastPriority&&std::any_of(list.begin(),list.end(),[&](auto& a){return a.id==current;})){
            discarded=n.key;reason+=" · descartada";return true;
        }
    }
    bool cut=running&&blend.interrupt==2;
    auto dest=camera(n.id);
    blend=c.blend;
    if(dest&&dest->camera->policy){
        auto& policy=*dest->camera->policy;
        if(policy.entry)blend=*policy.entry;
        for(auto& pair:policy.pairs)if(pair.from==current)blend=pair.blend;
    }
    source=last;elapsed=0;opacity=0;
    running=!first&&!cut&&(n.id!=current||(switched&&n.id.empty()))&&blend.kind&&blend.seconds>0;
    if(n.lock&&released!=n.key){locked=n.id;lockOwner=n.key;}
    if(p.identity!=n.id){
        p=dest?authoredCamera(scene,*dest,mode):r.defaults[mode];
        track={};
    }
    if(n.key=="recovery6"&&r.priorViews.count(n.id)){
        p=r.priorViews.at(n.id);r.priorViews.erase(n.id);
    }
    lastChange=now;lastPriority=n.score;current=n.id;
    return true;
}
}
