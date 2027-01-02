#include "Figures.h"
#include <set>
#include "Spatial.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace en::figures {
namespace {
constexpr double pi = 3.14159265358979323846;
void require(bool ok, const char* message){
    if(!ok) throw std::invalid_argument(message);
}
void positive(double d){
    require(std::isfinite(d) && d>0, "Dimensión no positiva o no finita");
}
void segments(int n){
    require(n>=3 && n<=512, "Se requieren entre 3 y 512 segmentos");
}
void check(const Ring& ring){
    require(ring.size()>=3, "Perfil incompleto");
    for(auto p:ring)
        for(double d:p) require(std::isfinite(d),"Coordenada no finita");
    Support s;
    s.points=ring;
    validateShape(s,false);
}
void cap(Geometry& g, size_t first, size_t count, Region region){
    std::vector<size_t> ids(count);
    std::iota(ids.begin(),ids.end(),first);
    if(region==Region::Start) std::reverse(ids.begin(),ids.end());
    g.faces.push_back({region,std::move(ids)});
}
void join(Geometry& g,size_t a,size_t b,size_t count,bool bottomPole,bool topPole){
    for(size_t i=0;i<count;++i){
        size_t j=(i+1)%count;
        if(bottomPole) g.faces.push_back({Region::Side,{a,b+j,b+i}});
        else if(topPole) g.faces.push_back({Region::Side,{a+i,a+j,b}});
        else g.faces.push_back({Region::Side,{a+i,a+j,b+j,b+i}});
    }
}
}

// A sufficient certificate for edited solids. Match the entire boundary,
 // including every side strip, without rounding coordinates or trusting volume.
void checkDerived(const Definition& d){
    if(!d.direct)return;
    const auto& g=*d.direct;
    validateMesh(g);
    if(g.faces.size()==1)return;
    std::set<double> x,y,z;
    for(auto p:g.vertices){x.insert(p[0]);y.insert(p[1]);z.insert(p[2]);}
    const char* error="No se puede descartar autointersección en este sólido editado. Revisá el apoyo o usá un contorno manual independiente.";
    if(x.size()!=2||z.size()!=2||y.size()<2||g.vertices.size()!=4*y.size())throw std::invalid_argument(error);
    std::set<Ring> expected;
    auto add=[&](Ring r){
        std::sort(r.begin(),r.end());
        expected.insert(r);
    };
    Ring previous;
    for(double h:y){
        Ring r{{*x.begin(),h,*z.begin()},{*x.begin(),h,*z.rbegin()},
               {*x.rbegin(),h,*z.rbegin()},{*x.rbegin(),h,*z.begin()}};
        if(h==*y.begin()||h==*y.rbegin())add(r);
        if(!previous.empty())for(size_t i=0;i<4;++i){
            auto j=(i+1)%4;
            add({previous[i],previous[j],r[i],r[j]});
        }
        previous=r;
    }
    for(auto& f:g.faces){
        Ring r;
        for(auto i:f.loop)r.push_back(g.vertices.at(i));
        // Every edge of a rectangular face changes exactly one coordinate.
        for(size_t i=0;i<r.size();++i){
            auto a=r[i],b=r[(i+1)%r.size()];
            if((a[0]!=b[0])+(a[1]!=b[1])+(a[2]!=b[2])!=1)throw std::invalid_argument(error);
        }
        std::sort(r.begin(),r.end());
        if(!expected.erase(r))throw std::invalid_argument(error);
    }
    if(!expected.empty())throw std::invalid_argument(error);
}
Ring topFace(const Definition& d){
    checkDerived(d);
    auto g=evaluate(d);
    if(d.direct){
        double y=g.vertices.front()[1];
        for(auto v:g.vertices)y=std::max(y,v[1]);
        for(auto& f:g.faces){
            Ring r;
            for(auto i:f.loop)if(g.vertices[i][1]==y)r.push_back(g.vertices[i]);
            if(r.size()==f.loop.size())return r;
        }
        throw std::invalid_argument("La geometría editada no tiene una tapa horizontal superior");
    }
    bool reversed=d.kind==Kind::Extruded&&
        ((d.extrusion.direction[1]<0)!=(d.extrusion.growth==Growth::Reverse));
    auto region=reversed?Region::Start:Region::End;
    for(auto& f:g.faces)if(f.region==region){
        Ring points;
        for(auto i:f.loop)points.push_back(g.vertices.at(i));
        return points;
    }
    throw std::invalid_argument("No hay una tapa superior plana y cerrada");
}

Geometry evaluate(const Definition& d){
    if(d.direct){validateMesh(*d.direct);return *d.direct;}
    if(d.kind==Kind::Flat){
        Geometry g{profile(d.base),{}};
        cap(g,0,g.vertices.size(),Region::End);
        return g;
    }
    if(d.kind==Kind::Extruded) return extrude(d.base,d.extrusion);
    return ellipsoid({d.base.width/2,d.extrusion.length/2,d.base.depth/2},
                     d.base.segments,d.bands,d.kind==Kind::Hemisphere);
}

Ring profile(const Profile& p){
    Ring r;
    if(p.shape==Shape::Free){
        r=p.outline;
        for(auto v:r) require(v[1]==0,"El perfil local debe estar en XZ");
    }else{
        positive(p.width);
        double x=p.width/2,z=p.depth/2;
        switch(p.shape){
        case Shape::Square: z=x; [[fallthrough]];
        case Shape::Rectangle:
        case Shape::Trapezoid:{
            positive(z);
            double t=p.shape==Shape::Trapezoid?p.upperWidth/2:x;
            positive(t);
            r={{-x,0,z},{x,0,z},{t,0,-z},{-t,0,-z}};
            break;
        }
        case Shape::Triangle:
            positive(z);
            r={{-x,0,z},{x,0,z},{0,0,-z}};
            break;
        case Shape::Regular:
        case Shape::Circle:
        case Shape::Ellipse:
        case Shape::Semicircle:{
            segments(p.segments);
            bool half=p.shape==Shape::Semicircle;
            if(p.shape!=Shape::Ellipse) z=x;
            positive(z);
            for(int i=0;i<p.segments;++i){
                double angle=(half?pi:2*pi)*i/p.segments;
                r.push_back({x*std::cos(angle),0,-z*std::sin(angle)});
            }
            if(half) r.push_back({-x,0,0});
            break;
        }
        default: throw std::invalid_argument("Tipo de perfil desconocido");
        }
    }
    check(r);
    long double area=0;
    for(size_t i=0;i<r.size();++i){
        auto a=r[i],b=r[(i+1)%r.size()];
        area+=a[2]*b[0]-a[0]*b[2];
    }
    require(std::isfinite(area)&&area!=0,"Área inválida");
    if(area<0) std::reverse(r.begin(),r.end());
    return r;
}

Profile edit(const Profile& p,Edit op,size_t index,Point delta){
    require(p.shape==Shape::Free,"La edición directa requiere un perfil libre");
    profile(p);
    Profile result=p;
    auto& r=result.outline;
    require(index<r.size(),"Vértice inexistente");
    size_t next=(index+1)%r.size();
    auto move=[&](Point& v){
        for(int i=0;i<3;++i) v[i]+=delta[i];
    };
    auto midpoint=[&]{
        Point m{};
        for(int i=0;i<3;++i) m[i]=r[index][i]/2+r[next][i]/2;
        return m;
    };
    switch(op){
    case Edit::MoveVertex: move(r[index]); break;
    case Edit::MoveEdge: move(r[index]); move(r[next]); break;
    case Edit::InsertAfter: r.insert(r.begin()+index+1,midpoint()); break;
    case Edit::Remove: r.erase(r.begin()+index); break;
    case Edit::MergeNext:
        r[index]=midpoint();
        r.erase(r.begin()+next);
        break;
    case Edit::AlignX: r[next][0]=r[index][0]; break;
    case Edit::AlignZ: r[next][2]=r[index][2]; break;
    default: throw std::invalid_argument("Operación desconocida");
    }
    profile(result);
    return result;
}

Geometry extrude(const Profile& p,const Extrusion& e){
    auto r=profile(p);
    positive(e.length);
    require(std::isfinite(e.endScale)&&e.endScale>=0,"Escala final inválida");
    auto d=e.direction;
    double norm=std::hypot(d[0],d[1],d[2]);
    positive(norm);
    double shift=e.growth==Growth::Centered?-.5:0;
    for(auto& v:d) v=(v/norm)*(e.growth==Growth::Reverse?-e.length:e.length);
    require(d[1]!=0,"Dirección paralela al perfil");
    if(d[1]<0) std::reverse(r.begin(),r.end());
    Ring end;
    for(auto& v:r){
        Point q{};
        for(int k=0;k<3;++k){
            q[k]=v[k]*e.endScale+(1+shift)*d[k];
            v[k]+=shift*d[k];
        }
        if(e.endScale || end.empty()) end.push_back(q);
    }
    check(r);
    if(e.endScale) check(end);
    Geometry g{r,{}};
    size_t n=r.size();
    g.vertices.insert(g.vertices.end(),end.begin(),end.end());
    if(e.startCap) cap(g,0,n,Region::Start);
    if(e.endCap && e.endScale) cap(g,n,n,Region::End);
    join(g,0,n,n,false,!e.endScale);
    return g;
}

Geometry ellipsoid(Point radii,int count,int bands,bool half){
    for(double d:radii) positive(d);
    segments(count);
    require(bands>=2 && bands<=256,"Se requieren entre 2 y 256 franjas");
    Geometry g;
    size_t prev=0;
    for(int i=0;i<=bands;++i){
        size_t first=g.vertices.size();
        if((!half && !i)||i==bands)
            g.vertices.push_back({0,i?radii[1]:-radii[1],0});
        else{
            double a=half?pi*i/(2*bands):pi*(double(i)/bands-.5);
            for(int j=0;j<count;++j){
                double b=2*pi*j/count;
                g.vertices.push_back({radii[0]*std::cos(a)*std::cos(b),
                    radii[1]*std::sin(a),-radii[2]*std::cos(a)*std::sin(b)});
            }
            if(!i) cap(g,0,count,Region::Start);
        }
        if(i) join(g,prev,first,count,!half&&i==1,i==bands);
        prev=first;
    }
    return g;
}
}
