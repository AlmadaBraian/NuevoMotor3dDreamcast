#include "Motion.h"
#include "detail/Rational.h"
#include "Enclosure.h"
#include <queue>
#include <algorithm>

namespace en::grid {
namespace {
using detail::R;
using V=detail::XY;
struct Line {V a,b;};
V operator-(const V&a,const V&b){return {a.x-b.x,a.y-b.y};}
V along(Line l,R t){return {l.a.x+t*(l.b.x-l.a.x),l.a.y+t*(l.b.y-l.a.y)};}
R dot(V a,V b){return a.x*b.x+a.y*b.y;}
R cross(V a,V b){return a.x*b.y-a.y*b.x;}
R side(Line s,V p){return cross(s.b-s.a,p-s.a);}
R distance2(V p,Line s){
    V d=s.b-s.a,v=p-s.a;
    R length=dot(d,d),t=dot(v,d);
    if(t<=0)return dot(v,v);
    if(t>=length)return dot(p-s.b,p-s.b);
    return dot(v,v)-t*t/length;
}
// A translated horizontal disk sweeps a capsule. For disjoint segments
// the closest pair includes an endpoint, even in the parallel case.
bool touches(Line a,Line b,const R& radius2){
    if(side(a,b.a)*side(a,b.b)<0 && side(b,a.a)*side(b,a.b)<0)return true;
    return distance2(a.a,b)<=radius2||distance2(a.b,b)<=radius2||
           distance2(b.a,a)<=radius2||distance2(b.b,a)<=radius2;
}
struct FloorShape {
    std::vector<Line> walls,cuts;
    bool positiveWinding=false;
    size_t holes=0;
    bool enabled=false;
    SlopeCheck grade;
    R x,z,y,nx,ny,nz,left,right,low,high,bottom,top;
    explicit FloorShape(const Prepared& p){
        auto& n=p.plane->normal;auto& o=p.plane->through;
        x=o[0];z=o[2];y=o[1];nx=n[0];ny=n[1];nz=n[2];
        if(auto& coefficients=p.plane->exactNormal){
            nx=R(coefficients->at(0));ny=R(coefficients->at(1));nz=R(coefficients->at(2));
        }
        left=right=x;low=high=z;bottom=top=y;
        auto append=[&](auto& ring,auto& edges){
            for(size_t i=0;i<ring.size();++i){
                auto& m=ring[i];auto& k=ring[(i+1)%ring.size()];
                edges.push_back({{R(m[0]),R(m[2])},{R(k[0]),R(k[2])}});
                left=std::min(left,R(m[0]));right=std::max(right,R(m[0]));
                low=std::min(low,R(m[2]));high=std::max(high,R(m[2]));
                bottom=std::min(bottom,R(m[1]));top=std::max(top,R(m[1]));
            }
        };
        append(p.outline,walls);
        R winding=0;
        for(auto& edge:walls)winding+=cross(edge.a,edge.b);
        positiveWinding=winding>0;
        // Work on the derived boundary only. A collinear authoring vertex
        // inside one straight wall is not the end of the shared segment.
        auto raw=walls;
        walls.clear();
        for(size_t i=0;i<raw.size();++i){
            auto prev=raw[(i+raw.size()-1)%raw.size()],next=raw[i];
            if(side(prev,next.b)==0&&dot(prev.b-prev.a,next.b-next.a)>0)continue;
            if(!walls.empty())walls.back().b=next.a;
            walls.push_back(next);
        }
        if(!walls.empty())walls.back().b=walls.front().a;
        for(size_t i=0;i<p.cuts.size();++i)if(p.definition.cuts[i].hole)append(p.cuts[i],cuts);
        holes=cuts.size();
        for(size_t i=0;i<p.cuts.size();++i)if(!p.definition.cuts[i].hole)append(p.cuts[i],cuts);
    }
    R height(V a)const{return y-((a.x-x)*nx+(a.y-z)*nz)/ny;}
    SlopeCheck slope(double degrees)const{
        R h=nx*nx+nz*nz,v=ny*ny;
        if(v==0)return {SlopeState::Uncertified,{},degrees};
        // The displayed angle is not used for eligibility. Compare the
        // exact squared gradient with certified bounds on tan²(maximum).
        R ratio=h/v;
        double display=double(std::atan(std::sqrt(ratio.convert_to<long double>()))*180/std::acos(-1.L));
        auto result=[&](bool allowed){
            return SlopeCheck{allowed?SlopeState::Within:SlopeState::Exceeds,display,degrees};
        };
        if(h==0||degrees==90)return result(true);
        if(degrees==0)return result(false);
        if(degrees==30)return result(3*h<=v);
        if(degrees==45)return result(h<=v);
        if(degrees==60)return result(h<=3*v);
        auto angle=detail::radians(degrees);
        auto s=detail::series(angle,true),c=detail::series(angle,false);
        if(s.lo>0&&h*R(c.hi)*R(c.hi)<=v*R(s.lo)*R(s.lo))return result(true);
        if(c.lo>0&&h*R(c.lo)*R(c.lo)>v*R(s.hi)*R(s.hi))return result(false);
        return {SlopeState::Uncertified,display,degrees};
    }
    bool clear(Line path,const R& r2,const Line* portal=nullptr)const{
        for(auto& cut:cuts)if(touches(path,cut,r2))return false;
        for(auto& edge:walls)if(&edge!=portal&&touches(path,edge,r2))return false;
        return true;
    }
};
struct Site {const FloorShape* floor; V p; R y;};
using Floors=std::map<Uuid,FloorShape>;
bool sameElevation(const FloorShape& a,const FloorShape& b,Line t){
    return a.height(t.a)==b.height(t.a)&&a.height(t.b)==b.height(t.b);
}
// The footprint remains on the original support. Its closed boundary
// may touch a certified interior seam, never a gap, cut or free edge.
bool tangent(const FloorShape& f,const FloorShape& other,Line path,Line wall,const R& r2){
    if(!f.enabled||!other.enabled||!touches(path,wall,r2))return false;
    R a=side(wall,path.a),b=side(wall,path.b);
    V d=wall.b-wall.a;
    if(a*b<=0||std::min(a*a,b*b)!=r2*dot(d,d))return false;
    if(distance2(wall.a,path)<=r2||distance2(wall.b,path)<=r2)return false;
    for(auto& t:other.walls)if(side(wall,t.a)*a>0)return false;
    for(auto& cut:other.cuts)if(touches(path,cut,r2))return false;
    for(auto& t:other.walls){
        if(side(wall,t.a)!=0||side(wall,t.b)!=0||!touches(path,t,r2))continue;
        if(distance2(t.a,path)<=r2||distance2(t.b,path)<=r2)continue;
        if(sameElevation(f,other,t))return true;
    }
    return false;
}
std::string obstruction(const Floors& floors,const FloorShape& f,Line path,const R& r2){
    for(size_t i=0;i<f.cuts.size();++i)if(touches(path,f.cuts[i],r2))
        return i<f.holes?"La huella toca un hueco":"La huella toca una exclusión";
    for(auto& wall:f.walls)if(touches(path,wall,r2)){
        bool internal=false;
        for(auto& [id,other]:floors)if(&f!=&other&&tangent(f,other,path,wall,r2)){internal=true;break;}
        if(!internal)return "El radio no cabe junto al borde. Revisá el origen de la cuadrícula.";
    }
    return {};
}
bool overhead(const Floors& floors,const Site& a,const Site& b,const Walker& profile){
    // Conservative broad phase for other supports. An unresolved overlap
    // is never used as permission to pass under a floor.
    for(auto& entry:floors){
        auto& f=entry.second;
        if(&f==a.floor||&f==b.floor)continue;
        if(f.left>std::max(a.p.x,b.p.x)+profile.radius||f.right<std::min(a.p.x,b.p.x)-profile.radius||
           f.low>std::max(a.p.y,b.p.y)+profile.radius||f.high<std::min(a.p.y,b.p.y)-profile.radius)continue;
        if(f.bottom>std::max(a.y,b.y)+profile.height||f.top<std::min(a.y,b.y))continue;
        if(a.floor==b.floor){
            bool seam=false;
            for(auto& wall:a.floor->walls)if(tangent(*a.floor,f,{a.p,b.p},wall,R(profile.radius)*R(profile.radius))){
                seam=true;break;
            }
            if(seam)continue;
        }
        return true;
    }
    return false;
}
Point displayPoint(V v,R y){return {v.x.convert_to<double>(),y.convert_to<double>(),v.y.convert_to<double>()};}
void recordJunctions(const Floors& floors,Network& net,const Walker& w,const std::atomic_bool& stop){
    for(auto& [id,a]:floors)for(auto& [other,b]:floors){
        if(stop)return;
        if(id>=other||a.left>b.right||b.left>a.right||a.low>b.high||b.low>a.high)continue;
        for(auto& s:a.walls)for(auto& t:b.walls){
            if(side(s,t.a)!=0||side(s,t.b)!=0)continue;
            V d=s.b-s.a;
            R u=dot(t.a-s.a,d),v=dot(t.b-s.a,d);
            R lo=std::max(R(0),std::min(u,v)),hi=std::min(dot(d,d),std::max(u,v));
            if(lo>=hi)continue;
            auto& j=net.junctions[{id,other}];
            if(!sameElevation(a,b,t))continue;
            // On a crossing the interiors are on opposite sides. Two
            // overlapping outlines can share a line on the same side.
            if((a.positiveWinding==b.positiveWinding)==(v>u)){
                if(!j.level)j.obstacles.insert("Ambos apoyos quedan del mismo lado del borde. Revisá la superposición.");
                continue;
            }
            j.obstacles.clear();
            auto start=along(s,lo/dot(d,d));
            j.origin=displayPoint(start,a.height(start));j.level=true;
            auto mid=along(s,(lo+hi)/(2*dot(d,d)));
            j.middle=displayPoint(mid,a.height(mid));
        }
        auto entry=net.junctions.find({id,other});
        if(entry==net.junctions.end())continue;
        auto& j=entry->second;
        if(!j.level&&j.obstacles.empty())j.obstacles.insert("Los bordes tienen alturas distintas.");
        if(!w.join||w.isolated.count(id)||w.isolated.count(other))j.obstacles.insert("Conexión desactivada en el perfil.");
        for(auto f:{&a,&b}){
            if(f->grade.state==SlopeState::Exceeds)j.obstacles.insert("Pendiente superior al máximo permitido.");
            if(f->grade.state==SlopeState::Uncertified)j.obstacles.insert("No se pudo certificar la pendiente frente al límite.");
        }
        net.junctions[{other,id}]=j;
    }
}
std::optional<Point> crossing(const Site& a,const Site& b,const R& r2,std::string& reason){
    reason="El segmento entre centros no atraviesa el borde común.";
    Line path{a.p,b.p};
    for(auto& s:a.floor->walls){
        R start=side(s,a.p),finish=side(s,b.p);
        if(start*finish>=0)continue;
        V q=along(path,start/(start-finish));
        for(auto& t:b.floor->walls){
            if(side(s,t.a)!=0||side(s,t.b)!=0)continue;
            if(distance2(q,s)!=0||distance2(q,t)!=0)continue;
            // Equal affine heights at two distinct points prove equality
            // along the shared line. The capsule must clear both ends.
            if(!sameElevation(*a.floor,*b.floor,t)){
                reason="Los bordes tienen alturas distintas.";continue;
            }
            if(distance2(s.a,path)<=r2||distance2(s.b,path)<=r2||
               distance2(t.a,path)<=r2||distance2(t.b,path)<=r2){
                reason="El radio alcanza un extremo del borde común.";continue;
            }
            if(a.floor->clear(path,r2,&s)&&b.floor->clear(path,r2,&t))
                return displayPoint(q,a.floor->height(q));
            reason="La huella alcanza otro borde durante el cruce.";
            for(auto f:{a.floor,b.floor})for(size_t k=0;k<f->cuts.size();++k)
                if(touches(path,f->cuts[k],r2))reason=k<f->holes?"La trayectoria toca un hueco.":"La trayectoria toca una exclusión.";
        }
    }
    return {};
}
}
namespace {
bool inside(const std::vector<Line>& ring,V p,size_t start=0,size_t count=SIZE_MAX){
    bool in=false;
    for(size_t i=start;i<ring.size()&&i-start<count;++i){
        auto& edge=ring[i];
        if((edge.a.y>p.y)==(edge.b.y>p.y))continue;
        if((side(edge,p)>0)==(edge.b.y>edge.a.y))in=!in;
    }
    return in;
}
}
struct Exploration::State {
    Walker profile;
    Floors floors;
    std::map<Uuid,std::vector<size_t>> cuts;
    Uuid owner;
    V pos{};
    R radius2;
    std::string why;
    explicit State(const Walker& w):profile(w),radius2(R(w.radius)*R(w.radius)){}
    bool reject(std::string reason){why=std::move(reason);return false;}
    bool sweep(const Uuid& id,Line path,bool placing=false,bool preview=false){
        auto& f=floors.at(id);
        if(f.grade.state!=SlopeState::Within)return reject(f.grade.state==SlopeState::Exceeds?
            "Pendiente superior al máximo.":"Pendiente sin certificar.");
        if(placing){
            if(!inside(f.walls,path.a))return reject("Inicio fuera del apoyo.");
            size_t start=0;
            for(auto count:cuts.at(id)){
                if(inside(f.cuts,path.a,start,count))return reject("Inicio en hueco o exclusión.");
                start+=count;
            }
        }
        for(size_t i=0;i<f.cuts.size();++i)if(touches(path,f.cuts[i],radius2))
            return reject(i<f.holes?"Hueco":"Exclusión");
        const Line* wall=nullptr;
        for(auto& edge:f.walls)if(touches(path,edge,radius2)){
            if(wall)return reject("La huella alcanza una esquina.");
            wall=&edge;
        }
        Uuid next=id;
        const FloorShape* neighbor=nullptr;
        R y0=f.height(path.a),y1=f.height(path.b);
        R low=std::min(y0,y1),high=std::max(y0,y1);
        if(wall){
            if(!f.enabled)return reject("Conexión desactivada.");
            if(distance2(wall->a,path)<=radius2||distance2(wall->b,path)<=radius2)
                return reject("Extremo del borde.");
            // The disk can straddle a seam before and after the center crosses it.
            // Require one common straight interval, opposite interiors and clear
            // swept capsules on both sides, even while walking along the seam.
            for(auto& [key,g]:floors){
                if(&g==&f||!g.enabled)continue;
                for(auto& t:g.walls){
                    if(side(*wall,t.a)!=0||side(*wall,t.b)!=0||!touches(path,t,radius2))continue;
                    if((dot(wall->b-wall->a,t.b-t.a)>0)==(f.positiveWinding==g.positiveWinding))continue;
                    if(distance2(t.a,path)<=radius2||distance2(t.b,path)<=radius2||
                       !sameElevation(f,g,t)||!g.clear(path,radius2,&t))continue;
                    if(neighbor)return reject("Unión ambigua.");
                    neighbor=&g;
                    R a=side(*wall,path.a),b=side(*wall,path.b);
                    if((b>0)!=f.positiveWinding&&b!=0){
                        next=key;
                        R seam=f.height(along(path,a/(a-b)));
                        y1=g.height(path.b);
                        low=std::min({y0,seam,y1});high=std::max({y0,seam,y1});
                    }
                }
            }
            if(!neighbor)return reject("Límite o unión incompatible con el perfil.");
        }
        // Conservative clearance over the entire segment, including the seam.
        for(auto& [key,g]:floors){
            if(&g==&f||&g==neighbor)continue;
            if(g.left>std::max(path.a.x,path.b.x)+profile.radius||g.right<std::min(path.a.x,path.b.x)-profile.radius||
               g.low>std::max(path.a.y,path.b.y)+profile.radius||g.high<std::min(path.a.y,path.b.y)-profile.radius||
               g.bottom>high+profile.height||g.top<low)continue;
            return reject("Espacio vertical sin certificar.");
        }
        if(preview)return next==id;
        owner=next;pos=path.b;why.clear();return true;
    }
};
Exploration::Exploration(const std::vector<Prepared>& input,const Walker& w){
    if(!(w.radius>0&&w.height>0&&w.slope>=0&&w.slope<=90&&std::isfinite(w.radius+w.height)))
        throw std::invalid_argument("Perfil inválido.");
    state=std::make_unique<State>(w);
    for(auto& p:input){
        if(!p.ready()||p.plane->normal[1]==0)throw std::invalid_argument("Plano sin certificar: "+p.definition.name);
        auto& f=state->floors.try_emplace(p.owner.surface,p).first->second;
        auto& sizes=state->cuts[p.owner.surface];
        for(bool hole:{true,false})for(size_t i=0;i<p.cuts.size();++i)
            if(p.definition.cuts[i].hole==hole)sizes.push_back(p.cuts[i].size());
        f.grade=f.slope(w.slope);
        f.enabled=w.join&&!w.isolated.count(p.owner.surface)&&f.grade.state==SlopeState::Within;
    }
}
Exploration::Exploration(const Exploration& source):state(std::make_unique<State>(*source.state)){}
Exploration::~Exploration()=default;
bool Exploration::place(const Uuid& id,double x,double z){
    if(!state->floors.count(id)||!std::isfinite(x)||!std::isfinite(z))return state->reject("Inicio no válido.");
    V p{R(x),R(z)};
    return state->sweep(id,{p,p},true);
}
bool Exploration::move(double dx,double dz){
    if(state->owner.empty()||!std::isfinite(dx)||!std::isfinite(dz))return state->reject("Elegí un inicio.");
    auto p=state->pos;
    return state->sweep(state->owner,{p,{p.x+R(dx),p.y+R(dz)}});
}
bool Exploration::resume(const Address& id,const Network& net){
    auto it=net.places.find(id);
    if(it==net.places.end()||!state->floors.count(id.first))
        return state->reject("Centro sin apoyo certificado.");
    const auto& c=it->second.center;
    V p{R(c.x.value),R(c.z.value)};
    if(state->floors.at(id.first).height(p)!=R(c.y.value))
        return state->reject("La altura del centro no coincide con el apoyo.");
    return state->sweep(id.first,{p,p},true);
}
std::optional<Address> Exploration::entry(const Network& net)const{
    state->why.clear();
    if(state->owner.empty()||!net.unavailable.empty())return {};
    // Rank in 3D using the exact center, never the rounded viewport point.
    auto& f=state->floors.at(state->owner);
    auto from=state->pos;
    auto height=f.height(from);
    std::vector<std::pair<R,Address>> options;
    for(auto& [id,place]:net.places)if(id.first==state->owner){
        const auto& c=place.center;
        V p{R(c.x.value),R(c.z.value)};
        R y(c.y.value);
        if(f.height(p)!=y)continue;
        auto d=p-from;
        options.emplace_back(dot(d,d)+(y-height)*(y-height),id);
    }
    std::sort(options.begin(),options.end());
    for(auto& option:options){
        const auto& c=net.places.at(option.second).center;
        V to{R(c.x.value),R(c.z.value)};
        if(state->sweep(state->owner,{from,to},false,true))return option.second;
    }
    return {};
}
Point Exploration::position()const{
    return displayPoint(state->pos,state->floors.at(state->owner).height(state->pos));
}
Uuid Exploration::surface()const{return state->owner;}
std::string Exploration::message()const{return state->why;}
const Step* Network::edge(const Address& a,const Address& b)const{
    auto it=places.find(a);
    if(it!=places.end())for(auto& e:it->second.edges)if(e.to==b)return &e;
    return nullptr;
}
Network buildNetwork(const std::vector<Prepared>& input,const Generation& result,const AccessMap& access,
                     const Walker& w,const std::atomic_bool& stop){
    Network net;
    for(auto& p:input)net.slopes[p.owner.surface]={SlopeState::Uncertified,{},w.slope};
    if(!result.status.ready()||!(w.radius>0&&w.height>0&&w.slope>=0&&w.slope<=90&&
        w.orthogonal>0&&w.diagonal>0)||!std::isfinite(w.radius+w.height+w.orthogonal+w.diagonal)){
        net.unavailable="Generación parcial o perfil no válido. Revisá los diagnósticos.";return net;
    }
    net.minimumCost=std::min(w.orthogonal,w.diagonal);
    R r2=R(w.radius)*R(w.radius);
    Floors floors;
    for(auto& p:input){
        if(!p.ready()||p.plane->normal[1]==0){net.unavailable="Plano sin certificar: "+p.definition.name;return net;}
        floors.try_emplace(p.owner.surface,p);
        auto& f=floors.at(p.owner.surface);
        f.grade=f.slope(w.slope);
        net.slopes[p.owner.surface]=f.grade;
        f.enabled=w.join&&!w.isolated.count(p.owner.surface)&&f.grade.state==SlopeState::Within;
    }
    recordJunctions(floors,net,w,stop);
    std::map<Address,Site> sites;
    std::map<Index,std::vector<Address>> at;
    for(auto& layer:result.layers){
        auto& f=floors.at(layer.owner.surface);
        for(auto& c:layer.cells){
            if(stop)return {};
            Address id{layer.owner.surface,c.key.index};
            auto center=known(c.supported);
            auto it=access.cells.find(id);
            if(!center||c.existence!=Existence::Exists||!c.diagnostics.empty()||it==access.cells.end()||
               it->second.center!=CenterAccess::Clear){net.refused[id]="Centro bloqueado o sin certificar";continue;}
            if(f.grade.state!=SlopeState::Within){
                net.refused[id]=f.grade.state==SlopeState::Exceeds?"Pendiente superior al máximo permitido.":"Pendiente sin certificar.";
                continue;
            }
            Site a{&f,{R(center->x.value),R(center->z.value)},R(center->y.value)};
            auto issue=obstruction(floors,f,{a.p,a.p},r2);
            if(!issue.empty()){net.refused[id]=issue;continue;}
            if(overhead(floors,a,a,w)){net.refused[id]="Espacio vertical sin certificar";continue;}
            net.places.emplace(id,Place{displayPoint(a.p,a.y),{},*center});
            sites.emplace(id,a);at[id.second].push_back(id);
        }
    }
    // Orthogonal edges come first. Each diagonal requires two complete
    // compatible corner alternatives on the same pair of supports.
    for(int diagonal=0;diagonal<=(w.eight?1:0);++diagonal)for(auto& [id,a]:sites){
        if(stop)return {};
        auto [i,j]=id.second;
        for(int dx=-1;dx<=1;++dx)for(int dz=-1;dz<=1;++dz){
            if(std::abs(dx)+std::abs(dz)!=1+diagonal)continue;
            if((dx>0&&i==INT64_MAX)||(dx<0&&i==INT64_MIN)||(dz>0&&j==INT64_MAX)||(dz<0&&j==INT64_MIN))continue;
            auto group=at.find({i+dx,j+dz});
            if(group==at.end())continue;
            for(auto& dest:group->second){
                auto& b=sites.at(dest);
                auto pair=net.junctions.find({id.first,dest.first});
                auto reject=[&](const std::string& reason){
                    if(pair!=net.junctions.end())pair->second.obstacles.insert(reason);
                    else if(a.floor==b.floor)net.issues[id.first].insert(reason);
                };
                if(overhead(floors,a,b,w)){reject("Altura libre sin certificar frente a otro piso.");continue;}
                std::optional<Point> seam;
                if(a.floor==b.floor){
                    auto issue=obstruction(floors,*a.floor,{a.p,b.p},r2);
                    if(!issue.empty()){reject(issue);continue;}
                }else{
                    if(!w.join||w.isolated.count(id.first)||w.isolated.count(dest.first))continue;
                    std::string why;
                    seam=crossing(a,b,r2,why);
                    if(!seam){reject(why);continue;}
                }
                auto compatible=[&](Index k){
                    for(auto& surface:{id.first,dest.first}){
                        Address mid{surface,k};
                        if(net.edge(id,mid)&&net.edge(mid,dest))return true;
                    }
                    return false;
                };
                if(diagonal&&(!compatible({i+dx,j})||!compatible({i,j+dz}))){
                    reject("Diagonal sin ambos pasos laterales compatibles.");continue;
                }
                net.places.at(id).edges.push_back({dest,diagonal?w.diagonal:w.orthogonal,seam});
                if(pair!=net.junctions.end())++pair->second.passages;
            }
        }
    }
    for(auto& [id,cause]:net.refused)net.issues[id.first].insert(cause);
    for(auto& [pair,j]:net.junctions)if(!j.passages&&j.obstacles.empty()){
        j.obstacles.insert("No hay centros vecinos compatibles. Revisá cobertura, origen y radio.");
        j.canAlign=j.level;
    }
    return net;
}
std::set<Address> Network::reachable(const Address& start)const{
    if(!places.count(start))return {};
    std::set<Address> seen{start};
    std::vector<Address> queue{start};
    for(size_t k=0;k<queue.size();++k)for(auto& e:places.at(queue[k]).edges)
        if(seen.insert(e.to).second)queue.push_back(e.to);
    return seen;
}
std::vector<Address> Network::route(const Address& start,const Address& goal)const{
    if(!places.count(start)||!places.count(goal))return {};
    using Entry=std::tuple<double,double,Address>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> open;
    std::map<Address,Address> parent;
    std::map<Address,double> best{{start,0}};
    open.emplace(0,0,start);
    while(!open.empty()){
        auto [estimate,g,id]=open.top();open.pop();
        if(g>best.at(id))continue;
        if(id==goal){
            std::vector<Address> path{id};
            while(path.back()!=start)path.push_back(parent.at(path.back()));
            std::reverse(path.begin(),path.end());return path;
        }
        for(auto& e:places.at(id).edges){
            double cost=g+e.cost;
            if(best.count(e.to)&&cost>=best.at(e.to))continue;
            best[e.to]=cost;parent[e.to]=id;
            auto [i,j]=e.to.second;
            auto h=std::max(std::abs((long double)i-goal.second.i),std::abs((long double)j-goal.second.j));
            open.emplace(cost+minimumCost*h,cost,e.to);
        }
    }
    return {};
}
}
