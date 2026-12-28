#include "Spatial.h"
#include <cmath>
#include <stdexcept>
#include <set>
#include <algorithm>

namespace en {
namespace {
constexpr double edge=1e-6, plane=1e-7, area=1e-10, contact=1e-8, slope=1e-6;
void require(bool ok,const char* why){if(!ok)throw std::invalid_argument(why);}
Point sub(Point a,Point b){for(int i=0;i<3;i++)a[i]-=b[i];return a;}
Point cross(Point a,Point b){
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
double dot(Point a,Point b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
double length(Point a){return std::sqrt(dot(a,a));}
Point normal(const Ring& r){
    require(r.size()>=3,"Faltan vértices");
    Point n{};
    for(size_t i=0;i<r.size();++i){
        for(double v:r[i])require(std::isfinite(v),"Coordenada no finita");
        auto c=cross(sub(r[i],r.front()),sub(r[(i+1)%r.size()],r.front()));
        for(int j=0;j<3;++j)n[j]+=c[j];
    }
    auto l=length(n);
    require(std::isfinite(l)&&l>2*area,"Área degenerada o contorno cruzado");
    for(auto& v:n)v/=l;
    return n;
}
int side(Point a,Point b,Point p,Point n){
    auto d=sub(b,a);
    double v=dot(cross(d,sub(p,a)),n)/length(d);
    return (v>contact)-(v< -contact);
}
bool hit(Point a,Point b,Point c,Point d,Point n){
    auto on=[](Point x,Point y,Point p){
        auto v=sub(y,x);
        return dot(sub(p,x),v)>=-contact*length(v)&&dot(sub(p,y),v)<=contact*length(v);
    };
    int x=side(a,b,c,n),y=side(a,b,d,n),u=side(c,d,a,n),v=side(c,d,b,n);
    return (x*y<0&&u*v<0)||(!x&&on(a,b,c))||(!y&&on(a,b,d))||
           (!u&&on(c,d,a))||(!v&&on(c,d,b));
}
bool inside(const Ring& r,Point p,Point n){
    double angle=0;
    for(size_t i=0;i<r.size();i++){
        auto a=sub(r[i],p),b=sub(r[(i+1)%r.size()],p);
        angle+=std::atan2(dot(n,cross(a,b)),dot(a,b));
    }
    return std::abs(angle)>3;
}
}
// Distinguish two opposing walls of a positive-width corridor from
// a single vertex approaching an edge (the existing 7C.1 proximity rule).
// A tested segment can also be the incident continuation at either end.
// Strict separation of its own coordinate interval is always required.
static bool corridor(const Ring& r,size_t i,size_t j,int axis,double winding){
    int other=2-axis;
    size_t n=r.size();
    auto range=[&](size_t k,int d){
        double a=r[k][d],b=r[(k+1)%n][d];
        return std::make_pair(std::min(a,b),std::max(a,b));
    };
    auto x=range(i,axis),y=range(j,axis);
    if(y.second<x.first){std::swap(i,j);std::swap(x,y);}
    if(!(x.second<y.first))return false;
    // In XZ, the Y normal is the negative of the signed shoelace sum.
    auto wall=[&](size_t k,double limit,int sign){
        auto a=r[k],b=r[(k+1)%n];
        return a[axis]==limit && b[axis]==limit &&
            (b[other]-a[other])*winding*(axis==2?-1:1)*sign>0;
    };
    for(auto u:{(i+n-1)%n,i,(i+1)%n})if(wall(u,x.second,1))
        for(auto v:{(j+n-1)%n,j,(j+1)%n})if(wall(v,y.first,-1)){
            auto a=range(u,other),b=range(v,other);
            if(std::max(a.first,b.first)<std::min(a.second,b.second))return true;
        }
    return false;
}
static void validateContours(const Support& s,bool world,bool grid,const Ring* original=nullptr){
    auto n=normal(s.points);
    const double winding=original?normal(*original)[1]:0;
    if(world)require(std::abs(n[1])>slope,"Plano vertical incompatible con apoyo");
    std::vector<const Ring*> rings{&s.points};
    for(auto& c:s.cuts)rings.push_back(&c.points);
    for(size_t k=0;k<rings.size();++k){
        const auto& r=*rings[k];
        normal(r);
        for(size_t i=0;i<r.size();++i){
            auto a=r[i],b=r[(i+1)%r.size()],prev=r[(i+r.size()-1)%r.size()];
            require(std::abs(dot(n,sub(a,s.points.front())))<=plane,"Fuera del plano");
            require(length(sub(a,b))>edge,"Arista degenerada");
            require(side(a,b,prev,n)||dot(sub(prev,a),sub(b,a))<=0,"Aristas solapadas");
            for(size_t h=0;h<=k;h++){
                auto& q=*rings[h];
                for(size_t j=0;j<q.size();j++){
                    if(h==k&&(i==j||(i+1)%r.size()==j||(j+1)%r.size()==i))continue;
                    // Strict separation of closed coordinate intervals is
                    // sufficient even when the distance rounds below contact.
                    // Only within one certified graph over XZ, never between cuts.
                    if(!hit(a,b,q[j],q[(j+1)%q.size()],n))continue;
                    if(grid && !k && std::abs(n[1])>slope &&
                       (corridor(r,i,j,0,n[1])||corridor(r,i,j,2,n[1])))continue;
                    // Positive scales and yaw are injective on XZ. A strictly
                    // separated pair of opposing walls stays disjoint even
                    // if its two world projections round to the same line.
                    if(original && !k && (corridor(*original,i,j,0,winding) ||
                                          corridor(*original,i,j,2,winding)))continue;
                    require(false,"Cruce o contacto de contornos");
                }
            }
        }
        if(k)require(inside(s.points,r.front(),n),"Región fuera de superficie");
        for(size_t h=1;h<k;h++)
            require(!inside(*rings[h],r.front(),n)&&!inside(r,rings[h]->front(),n),"Regiones anidadas");
    }
}
void validateLegacyShape(const Support& s,bool world){ validateContours(s,world,false); }
void validateShape(const Support& s,bool world){ validateGridShape(s,world); }
// Prove y = m*x + b (or y = m*z + b) without fitting or dividing.
// Require exact differences and compare both halves of each product.
static bool rampGraph(const Ring& ring,int axis){
    if(ring.empty())return false;
    auto& o=ring.front();
    auto d=std::find_if(ring.begin(),ring.end(),[&](const Point& p){return p[axis]!=o[axis];});
    if(d==ring.end())return false;
    bool exact=true;
    auto delta=[&](const Point& p,int k){
        long double a=p[k],b=-o[k],s=a+b,t=s-a;
        if(!std::isfinite(s) || (a-(s-t))+(b-t)!=0)exact=false;
        return s;
    };
    auto dx=delta(*d,axis),dy=delta(*d,1);
    for(auto& p:ring){
        auto x=delta(p,axis),y=delta(p,1);
        long double a=dx*y,b=dy*x;
        if(!exact || !std::isfinite(a) || a!=b)return false;
        if(a==0){
            if(y!=0 || (dy!=0 && x!=0))return false;
        }else if(std::abs(a)<0x1p-850L ||
                 std::fma(dx,y,-a)!=std::fma(dy,x,-b))return false;
    }
    return true;
}
void validateGridShape(const Support& s,bool world){
    bool horizontal=!s.points.empty() && std::all_of(s.points.begin(),s.points.end(),
        [&](const Point& p){ return p[1]==s.points.front()[1]; });
    // Exact graph identity in binary input. Projection to XZ is injective
    // and preserves the opposing walls and their strict separation.
    bool graph=horizontal || rampGraph(s.points,0) || rampGraph(s.points,2);
    validateContours(s,world,graph);
}
const Support& resolve(const Scene& s,const Uuid& project,const SupportRef& ref){
    if(project==ref.project&&s.id()==ref.scene)
        for(auto& v:s.space.supports)if(v.id==ref.surface)return v;
    throw std::invalid_argument("Referencia de superficie inválida");
}
const Floor& resolve(const Scene& s,const Uuid& project,const LevelRef& ref){
    if(project==ref.project&&s.id()==ref.scene)
        for(auto& f:s.space.floors)if(f.id==ref.level)return f;
    throw std::invalid_argument("Nivel fuera de contexto");
}
const Cut& resolve(const Scene& s,const Uuid& project,const HoleRef& ref){
    for(auto& c:resolve(s,project,ref.owner).cuts)if(c.hole&&c.id==ref.hole)return c;
    throw std::invalid_argument("Hueco fuera de contexto");
}
const Cut& resolve(const Scene& s,const Uuid& project,const ExclusionRef& ref){
    for(auto& c:resolve(s,project,ref.owner).cuts)if(!c.hole&&c.id==ref.exclusion)return c;
    throw std::invalid_argument("Exclusión fuera de contexto");
}
bool equivalent(Point a,Point b){return length(sub(a,b))<=1e-7;}
Point mapped(const Matrix& m,Point p){
    Point out{};
    for(int i=0;i<3;i++){
        out[i]=m[4*i+3];
        for(int j=0;j<3;j++)out[i]+=m[4*i+j]*p[j];
    }
    return out;
}
template<class F> static void transformShape(Support& v,F fn){
    for(auto& p:v.points)p=fn(p);
    for(auto& c:v.cuts)for(auto& p:c.points)p=fn(p);
}
static Matrix frame(const Scene& s,const Uuid& id){
    for(auto key=id;!key.empty();){
        const auto& e=s.entity(key);
        for(float value:e.local.scale)require(std::isfinite(value)&&value>0,"Escala no positiva");
        key=e.parent;
    }
    return s.worldMatrix(id);
}
Support evaluated(const Scene& s,Support v){
    if(!v.anchor.empty()){
        auto m=frame(s,v.anchor);
        transformShape(v,[&](Point p){return mapped(m,p);});
    }
    return v;
}
static void validateWorld(const Scene& s,const Support& v){
    auto world=evaluated(s,v);
    bool horizontal=!v.anchor.empty() && !v.points.empty() &&
        std::all_of(v.points.begin(),v.points.end(),[&](const auto& p){return p[1]==v.points[0][1];});
    for(auto id=v.anchor;horizontal && !id.empty();){
        const auto& e=s.entity(id);
        horizontal=!e.local.rotationDegrees[0] && !e.local.rotationDegrees[2] &&
                   std::isfinite(e.local.rotationDegrees[1]);
        id=e.parent;
    }
    if(horizontal)validateContours(world,true,true,&v.points);
    else validateShape(world,true);
}
Support attached(const Scene& s,const Support& from,Uuid target){
    auto result=evaluated(s,from);
    result.anchor=target;
    if(!target.empty()){
        auto m=frame(s,target);
        Point a{m[0],m[4],m[8]},b{m[1],m[5],m[9]},c{m[2],m[6],m[10]};
        double det=dot(a,cross(b,c));
        require(std::isfinite(det)&&det>1e-12*length(a)*length(b)*length(c),"Transformación no invertible");
        transformShape(result,[&](Point p){
            auto v=sub(p,{m[3],m[7],m[11]});
            Point q{dot(v,cross(b,c))/det,dot(v,cross(c,a))/det,dot(v,cross(a,b))/det};
            require(equivalent(mapped(m,q),p),"Conversión no representable");
            return q;
        });
    }
    validateShape(result,false);
    validateWorld(s,result);
    return result;
}
void validate(const Scene& s){
    std::set<Uuid> levels,surfaces,holes,excluded;
    for(auto& f:s.space.floors){
        require(!f.id.empty()&&levels.insert(f.id).second&&!f.name.empty()&&std::isfinite(f.height),"Nivel inválido");
        for(auto& id:f.members)s.entity(id);
    }
    for(auto& v:s.space.supports){
        require(!v.id.empty()&&surfaces.insert(v.id).second&&!v.name.empty(),"Identidad de superficie inválida");
        require(v.level.empty()||levels.count(v.level),"Nivel inexistente");
        for(auto& c:v.cuts)require(!c.id.empty()&&(c.hole?holes:excluded).insert(c.id).second,"Región duplicada");
        validateShape(v,false);
        validateWorld(s,v);
    }
}
}
