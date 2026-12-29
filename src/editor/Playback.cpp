#include "GameCamera.h"
#include <algorithm>
#include <numeric>
namespace en {
namespace {
template<class T,class F> void removeIf(T& a,F pred){a.erase(std::remove_if(a.begin(),a.end(),pred),a.end());}
using V=QVector3D;
V vec(const Waypoint& a){return V(a.x,a.y,a.z);}
double ease(double t,int k){
    t=std::clamp(t,0.,1.);
    return k==1?t*t*(3-2*t):k==2?t*t:k==3?t*(2-t):t;
}
V spline(const Path3D& path,int i,float u){
    auto at=[&](int k){
        int n=int(path.points.size());return vec(path.points[path.closed?(k+n)%n:std::clamp(k,0,n-1)]);
    };
    auto b=at(i),c=at(i+1);
    if(!path.curve)return b+(c-b)*u;
    auto a=at(i-1),d=at(i+2);
    return .5f*(2*b+(-a+c)*u+(2*a-5*b+4*c-d)*u*u+(-a+3*b-3*c+d)*u*u*u);
}
template<class T> const T* get(const std::vector<T>& list,const Uuid& id){
    for(auto& e:list)if(e.id==id)return &e;
    return nullptr;
}
}
bool Rail::load(const Path3D& p,PathBinding b,V player){
    if(p.points.size()<2)return false;
    path=p;binding=b;origin=player;lengths.clear();
    double sum=0,wait=0;
    for(int i=0;i<int(p.points.size())-1+p.closed;i++){
        double dist=0;
        for(int k=1;k<=32;k++)dist+=(spline(p,i,k/32.f)-spline(p,i,(k-1)/32.f)).length();
        lengths.push_back(dist);sum+=dist;
    }
    if(sum<=0)return false;
    for(auto& a:p.points)wait+=a.pause;
    for(auto& l:lengths)l=p.speed>0?l/p.speed:l*p.duration/sum;
    total=std::accumulate(lengths.begin(),lengths.end(),wait);
    sign=p.reverse?-1:1;time=p.reverse?total:0;paused=false;return true;
}
Waypoint Rail::sample(double seconds,V* tangent)const{
    double t=std::clamp(seconds,0.,total);
    if(t==total){
        auto last=path.closed?path.points.front():path.points.back();
        if(tangent)*tangent=(vec(last)-spline(path,int(lengths.size())-1,.999f))*sign;
        return last;
    }
    for(size_t i=0;i<lengths.size();++i){
        auto a=path.points[i];auto& b=path.points[(i+1)%path.points.size()];
        t-=a.pause;
        if(t<=lengths[i]){
            float u=ease(lengths[i]?t/lengths[i]:0,path.ease);
            if(t>0)a.marker.clear();
            auto pos=spline(path,int(i),u);
            if(tangent)*tangent=(spline(path,int(i),std::min(1.f,u+.001f))-spline(path,int(i),std::max(0.f,u-.001f)))*sign;
            a.x=pos.x();a.y=pos.y();a.z=pos.z();
            if(u==0)return path.points[i];
            if(u==1)return b;
            a.yaw+=std::remainder(b.yaw-a.yaw,360.)*u;a.pitch+=(b.pitch-a.pitch)*u;a.lens+=(b.lens-a.lens)*u;
            return a;
        }
        t-=lengths[i];
    }
    if(tangent)*tangent=(vec(path.points.back())-vec(path.points[path.points.size()-2]))*sign;
    return path.closed?path.points.front():path.points.back();
}
bool Playback::start(const Path3D& p,PathBinding b,V player){
    Rail r;
    if(!r.load(p,b,player)){
        if(rail&&b.blocked==1){rail->paused=true;status="Recorrido inválido · pausa en el anterior";}
        else{stop();status="Recorrido inválido · se conserva la vista base";}
        return false;
    }
    stop();rail=std::move(r);dirty=true;status="Recorrido en curso";return true;
}
void Playback::stop(){rail.reset();point.reset();key.reset();look.reset();dirty=true;}
void Playback::blocked(bool hit){
    if(!hit||!rail)return;
    if(rail->binding.blocked==2){stop();status="Recorrido cancelado por bloqueo";}
    else if(rail->binding.blocked==1){rail->paused=true;status="Pausa por bloqueo";}
    else status="Recorrido condicionado por restricciones";
}
void Playback::launch(const ContextSequence& c,GameCamera& r){
    if(c.shots.empty()){status="Secuencia sin planos";return;}
    if(selected==c.id){runningShot.clear();stop();}
    returnTo.clear();
    requests[c.id]={c,r.active().identity};
    r.priorViews.try_emplace(r.active().identity,r.active());dirty=true;
}
void Playback::finish(const Uuid& id,GameCamera& r,bool skip){
    if(!requests.count(id))return;
    auto run=requests.at(id);auto& c=run.sequence;
    if(skip&&!c.skip){status="Omisión no autorizada";return;}
    requests.erase(id);dirty=true;
    if(selected==c.id){
        selected.clear();controls=0;runningShot.clear();stop();
        if(requests.empty()){
            returnTo=c.restore==1?run.previous:c.restore==2?c.recovery:c.restore==3?run.shot().camera:"";
            returnPriority=c.priority;
            if(c.restore!=1)r.priorViews.clear();
        }
    }
    status="Presentación finalizada · simulación lógica intacta";
}
void Playback::play(const ViewEffect& e,const Uuid& id,int mix){
    if(mix==4&&!pulses.empty()){status="Efecto exclusivo activo";return;}
    if(mix==3)pulses.clear();
    pulses.push_back({e,id});dirty=true;
}
bool Playback::tick(GameCamera& r,const Scene& scene,double dt,bool preview){
    auto& defs=scene.shows;auto& id=r.active().identity;
    bool repaint=dirty||rail||!requests.empty()||!pulses.empty();dirty=false;
    auto entity=[&](const Uuid& uid){return get(scene.entities(),uid);};
    auto path=[&](const Uuid& uid,PathBinding binding){
        if(auto p=get(defs.paths,uid))start(*p,binding,r.player);
        else{stop();status="Recorrido no disponible";}
    };
    if(!returnTo.empty()&&(!entity(returnTo)||!entity(returnTo)->camera)){status="Retorno imposible · cámara inválida";returnTo.clear();}
    if(owner!=id){
        if(rail&&rail->binding.interrupted)suspended[owner]=*rail;
        stop();owner=id;runningShot.clear();
        removeIf(pulses,[](auto& p){return p.effect.change==1;});
        if(suspended.count(id)){rail=suspended.at(id);suspended.erase(id);}
        else if(auto e=entity(id);e&&e->camera&&e->camera->travel.automatic&&!preview)
            path(e->camera->travel.path,e->camera->travel);
        if(rail&&rail->binding.automatic==2&&!rail->binding.entity.empty()){
            if(entity(rail->binding.entity))rail->origin=scenePoint(scene,rail->binding.entity);
            else{stop();status="Referencia de avance inválida";}
        }
    }
    controls=0;look.reset();
    std::vector<Uuid> done;
    for(auto& [k,run]:requests){
        auto& c=run.sequence;auto& s=run.shot();
        auto e=entity(s.camera);
        if(!e||!e->camera){done.push_back(k);continue;}
        bool active=r.director.chosen=="context"+k&&id==s.camera;
        if(!active){
            if(selected==k&&run.started&&!runningShot.empty()&&runningShot.find(k+":")==0){
                runningShot.clear();stop();
            }
            if(!run.started||!c.interrupt)continue;
            if(c.interrupt==1){done.push_back(k);continue;}
        }
        if(active){
            selected=k;controls=c.controls;run.started=true;
            auto token=k+":"+std::to_string(run.index);
            if(token!=runningShot){
                runningShot=token;stop();
                if(!s.path.empty())path(s.path,e->camera->travel);
            }
            if(s.aim){
                auto target=s.aim>=4?participant[s.aim-4]:s.entity;
                if(s.aim==3)look=V(s.x,s.y,s.z);
                else if(!missing&&(s.aim==1||(s.aim>=4&&target.empty())))look=r.player+V(0,s.y,0);
                else if(!missing&&entity(target))look=scenePoint(scene,target);
                else{
                    status="Objetivo contextual no disponible";
                    if(c.loss==0){done.push_back(k);continue;}
                    if(c.loss==2)run.time=s.seconds;
                }
            }
        }
        run.time+=dt;
        if(run.time>=s.seconds){
            if(run.index+1<c.shots.size()){++run.index;run.time=0;}
            else if(!c.end)done.push_back(k);
        }
    }
    for(auto k:done){
        auto target=entity(requests.at(k).shot().camera);
        finish(k,r);
        if(!target||!target->camera)status="Cámara contextual inválida";
    }
    if(rail){
        auto& a=*rail;auto& b=a.binding;
        if(!a.paused){
            if(b.automatic==2){
                auto pos=b.entity.empty()?r.player:entity(b.entity)?scenePoint(scene,b.entity):a.origin;
                double metres=0;for(size_t j=0;j<a.lengths.size();++j)
                    metres+=(vec(a.path.points[(j+1)%a.path.points.size()])-vec(a.path.points[j])).length();
                a.time=metres?a.total*std::clamp(double((pos-a.origin).length())/metres,0.,1.):0;
                if(a.sign<0)a.time=a.total-a.time;
            }else a.time+=dt*a.sign;
            if(a.time>a.total||a.time<0){
                if(!a.path.repeat){a.paused=true;a.time=std::clamp(a.time,0.,a.total);status="Fin del recorrido";}
                else if(a.path.repeat==1)a.time=std::fmod(std::fmod(a.time,a.total)+a.total,a.total);
                else{a.sign*=-1;a.time=std::clamp(a.time,0.,a.total);}
            }
        }
        key=a.sample(a.time,&tangent);point=vec(*key);
        if(!key->marker.empty())status="Marca · "+QString::fromStdString(key->marker);
        if(!look){
            if(b.aim==1)look=r.player+V(0,b.y,0);
            if(b.aim==2){
                if(entity(b.entity))look=scenePoint(scene,b.entity);
                else status="Referencia de orientación inválida";
            }
            if(b.aim==3)look=V(b.x,b.y,b.z);
            if(b.aim==4)look=*point+tangent;
        }
    }
    std::fill_n(offsets,7,0.);
    double best=-1,weight=0;int priority=-10001;
    for(auto& p:pulses){
        auto& e=p.effect;
        if(e.change==2&&p.owner!=id)continue;
        p.time+=dt;
        double end=p.stop>=0?p.stop+e.release:e.continuous?1e100:e.seconds;
        if(p.time>=end)continue;
        double amp=std::min(e.strength,e.limit)*reduction;
        if(e.attack)amp*=ease(p.time/e.attack,e.curve);
        if(e.release)amp*=ease((end-p.time)/e.release,e.curve);
        if((defs.mix==1&&amp<=best)||(defs.mix==2&&e.priority<=priority))continue;
        if(defs.mix==1||defs.mix==2){std::fill_n(offsets,7,0.);weight=0;}
        best=amp;priority=e.priority;weight+=amp;
        double phase=6.28318530718*e.hz*p.time;
        double v[]={e.x,e.y,e.z,e.yaw,e.pitch,e.roll,e.lens};
        for(int i=0;i<7;++i){
            double wave=e.type==0?(.65*std::sin(phase*1.73+i)+.35*std::sin(phase*2.31+i*2)):
                e.type==2?1:e.type==3?.5-.5*std::cos(phase):std::sin(phase);
            offsets[i]+=v[i]*wave*amp;
        }
        if(defs.mix==5)break;
    }
    if(weight>defs.maximum)for(auto& x:offsets)x*=defs.maximum/weight;
    removeIf(pulses,[](auto& p){return p.stop>=0?p.time>=p.stop+p.effect.release:!p.effect.continuous&&p.time>=p.effect.seconds;});
    return repaint;
}
EditorCamera Playback::frame(EditorCamera base)const{
    if(!point&&!look)return base;
    auto eye=point.value_or(base.view().inverted().map(V{}));
    if(look&&(*look-eye).lengthSquared()>0){
        auto v=eye-*look;
        base.yaw_=qRadiansToDegrees(std::atan2(v.x(),v.z()));
        base.pitch_=qRadiansToDegrees(std::atan2(v.y(),std::hypot(v.x(),v.z())));
    }else if(key&&rail&&rail->binding.aim==5){base.yaw_=key->yaw;base.pitch_=key->pitch;}
    if(key&&rail&&rail->binding.optics){
        if(base.vertical)base.vertical=key->lens;
        else base.fov=std::clamp(key->lens,10.,120.);
    }
    auto back=base.view().inverted().mapVector(V(0,0,1));
    if(look)base.distance_=std::max(.01f,(*look-eye).length());
    base.target_=eye-back*base.distance_;
    return base;
}
EditorCamera Playback::effectsOn(EditorCamera b)const{
    if(std::all_of(std::begin(offsets),std::end(offsets),[](double v){return v==0;}))return b;
    auto eye=b.view().inverted().map(V{})+V(offsets[0],offsets[1],offsets[2]);
    if(rotation){b.yaw_+=offsets[3];b.pitch_+=offsets[4];b.roll+=offsets[5];}
    if(optical){
        if(b.vertical)b.vertical=std::clamp(double(b.vertical)+offsets[6],.1,2000.);
        else b.fov=std::clamp(double(b.fov)+offsets[6],10.,120.);
    }
    if(offsets[0]||offsets[1]||offsets[2]||(rotation&&(offsets[3]||offsets[4]||offsets[5])))
        b.target_=eye-b.view().inverted().mapVector(V(0,0,1))*b.distance_;
    return b;
}
}
