#include "Mapping.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace en::mapping {
void bind(Appearance& a,const figures::Geometry& g){
    a.topology.clear();
    for(auto& [key,value]:a.slotsByTarget)if(key>=0||!value.manual.empty()){
        for(auto& f:g.faces)a.topology.push_back(f.loop);
        break;
    }
}
void verify(const Appearance& a,const figures::Geometry& g){
    auto invalid=[](){throw std::invalid_argument("La topología no coincide con las caras o UV guardadas. Quitá las asignaciones afectadas antes de continuar.");};
    if(a.slotsByTarget.empty())invalid();
    bool detail=false;
    for(auto& [key,value]:a.slotsByTarget){
        if(key<Whole||key>=int(g.faces.size())||!value.material)invalid();
        detail|=key>=0||!value.manual.empty();
        if(value.manual.empty())continue;
        if(value.manual.size()!=g.faces.size())invalid();
        for(size_t i=0;i<g.faces.size();++i){
            if(value.manual[i].size()!=g.faces[i].loop.size())invalid();
            for(auto p:value.manual[i])for(double v:p)if(!std::isfinite(v)||std::abs(v)>1e7)invalid();
        }
    }
    if(detail){
        if(a.topology.size()!=g.faces.size())invalid();
        for(size_t i=0;i<g.faces.size();++i)if(a.topology[i]!=g.faces[i].loop)invalid();
    }else if(!a.topology.empty())invalid();
}
constexpr double pi=3.14159265358979323846;
UV transform(UV uv,const Projection& t){
    for(int i=0;i<2;++i){
        if(!(t.size[i]>0&&t.repeat[i]>0))throw std::invalid_argument("Escala UV inválida");
        uv[i]=(uv[i]-t.pivot[i])*t.repeat[i]/t.size[i];
    }
    if(t.mirrorU)uv[0]*=-1;
    if(t.mirrorV)uv[1]*=-1;
    double a=t.degrees*pi/180,c=std::cos(a),s=std::sin(a);
    UV result{uv[0]*c-uv[1]*s,uv[0]*s+uv[1]*c};
    for(int i=0;i<2;++i){
        result[i]+=t.pivot[i]+t.offset[i];
        if(!std::isfinite(result[i]))throw std::invalid_argument("Coordenada UV no finita");
    }
    return result;
}
Chart project(const figures::Geometry& g,const Projection& t,const Matrix& model){
    if(t.axis<0||t.axis>2||g.vertices.empty())throw std::invalid_argument("Marco UV inválido");
    auto vertices=g.vertices;
    for(auto& p:vertices){
        auto local=p;
        for(int k=0;k<3;++k){
            if(t.world)p[k]=model[4*k]*local[0]+model[4*k+1]*local[1]+model[4*k+2]*local[2]+model[4*k+3];
            p[k]-=t.origin[k];
        }
    }
    auto lo=vertices.front(),hi=lo;
    for(auto p:vertices)for(int k=0;k<3;++k){
        lo[k]=std::min(lo[k],p[k]);hi[k]=std::max(hi[k],p[k]);
    }
    Chart chart;
    for(auto& f:g.faces){
        auto& row=chart.emplace_back();
        int axis=t.axis;
        if(t.mode==Mode::Box||t.mode==Mode::Original){
            Point n{};
            for(size_t i=0;i<f.loop.size();++i){
                auto a=vertices.at(f.loop[i]),b=vertices.at(f.loop[(i+1)%f.loop.size()]);
                for(int k=0;k<3;++k)n[k]+=(a[(k+1)%3]-b[(k+1)%3])*(a[(k+2)%3]+b[(k+2)%3]);
            }
            axis=0;
            for(int k=1;k<3;++k)if(std::abs(n[k])>std::abs(n[axis]))axis=k;
        }
        const int u=axis==0?2:0,v=axis==1?2:1;
        bool circular=t.mode==Mode::Cylinder||t.mode==Mode::Sphere;
        for(auto id:f.loop){
            auto p=vertices.at(id);
            auto coord=[&](int i){return t.stretch&&hi[i]!=lo[i]?(p[i]-lo[i])/(hi[i]-lo[i]):p[i];};
            UV q{coord(u),coord(v)};
            if(circular){
                q[0]=.5+std::atan2(p[v],p[u])/(2*pi);
                q[1]=t.mode==Mode::Sphere?.5+std::atan2(p[axis],std::hypot(p[u],p[v]))/pi:coord(axis);
            }
            if(t.mode==Mode::Original&&!f.uv.empty())q=f.uv.at(row.size());
            row.push_back(q);
        }
        if(circular&&!row.empty()){
            auto limits=std::minmax_element(row.begin(),row.end());
            if((*limits.second)[0]-(*limits.first)[0]>.5)
                for(auto& q:row)if(q[0]<.5)q[0]+=1;
        }
        for(auto& q:row)q=transform(q,t);
    }
    return chart;
}
}
