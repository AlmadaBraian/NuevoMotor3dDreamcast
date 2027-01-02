#include "Figures.h"
#include "Spatial.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>

namespace en::figures {
namespace {
using UV=std::array<double,2>;
void need(bool ok,const char* what){if(!ok)throw std::invalid_argument(what);}
Point sub(Point a,Point b){for(int k=0;k<3;++k)a[k]-=b[k];return a;}
Point normal(const Geometry& g,const Face& f){
    Point n{};
    auto origin=g.vertices.at(f.loop.front());
    for(size_t i=2;i<f.loop.size();++i){
        auto a=sub(g.vertices.at(f.loop[i-1]),origin),b=sub(g.vertices.at(f.loop[i]),origin);
        for(int k=0;k<3;++k)n[k]+=a[(k+1)%3]*b[(k+2)%3]-a[(k+2)%3]*b[(k+1)%3];
    }
    double length=std::hypot(n[0],n[1],n[2]);
    need(std::isfinite(length)&&length>0,"Cara degenerada");
    for(auto& v:n)v/=length;
    return n;
}
void mapFace(const Geometry& g,Face& f){
    auto n=normal(g,f);
    for(auto i:f.loop){
        auto v=g.vertices.at(i);
        f.uv.push_back(std::abs(n[1])<.5?UV{std::abs(n[0])>.7?v[2]:v[0],v[1]}:UV{v[0],v[2]});
    }
}
void compact(Geometry& g){
    std::map<size_t,size_t> ids;
    Ring points;
    for(auto& f:g.faces)for(auto& i:f.loop){
        if(ids.emplace(i,points.size()).second)points.push_back(g.vertices.at(i));
        i=ids.at(i);
    }
    g.vertices=std::move(points);
}
}

void validateMesh(const Geometry& g){
    need(g.vertices.size()>=3&&g.vertices.size()<=65536&&!g.faces.empty()&&g.faces.size()<=65536,
        "Cantidad de elementos fuera del dominio editable");
    std::set<Point> coords;
    for(auto v:g.vertices){
        for(auto x:v)need(std::isfinite(x)&&std::abs(x)<=1000000,"Coordenada fuera de rango");
        need(coords.insert(v).second,"Vértices coincidentes. Usá Fusión");
    }
    std::set<std::pair<size_t,size_t>> directed;
    std::vector<std::map<size_t,size_t>> links(g.vertices.size());
    std::set<std::set<size_t>> all;
    for(auto& f:g.faces){
        need(f.loop.size()>=3&&f.loop.size()<=1024&&f.loop.size()==f.uv.size(),"Bucle o UV incompleto");
        need(int(f.region)>=0&&int(f.region)<=2,"Región desconocida");
        std::set<size_t> seen;
        Support s;
        for(size_t j=0;j<f.loop.size();++j){
            size_t i=f.loop[j],next=f.loop[(j+1)%f.loop.size()],prev=f.loop[(j+f.loop.size()-1)%f.loop.size()];
            need(i<g.vertices.size()&&seen.insert(i).second,"Índice inválido o repetido");
            for(auto t:f.uv[j])need(std::isfinite(t),"UV no finita");
            need(directed.emplace(i,next).second,"Arista duplicada o caras mal orientadas");
            links[i].emplace(prev,next);
            s.points.push_back(g.vertices[i]);
        }
        need(all.insert(seen).second,"Cara duplicada");
        validateShape(s,false);
        normal(g,f);
    }
    bool closed=true;
    for(auto [i,j]:directed)if(!directed.count({j,i})){closed=false;break;}
    if(closed){
        long double volume=0;
        auto origin=g.vertices.front();
        for(auto& face:g.faces){
            auto a=sub(g.vertices[face.loop.front()],origin);
            for(size_t i=2;i<face.loop.size();++i){
                auto b=sub(g.vertices[face.loop[i-1]],origin),c=sub(g.vertices[face.loop[i]],origin);
                for(int k=0;k<3;++k)
                    volume+=static_cast<long double>(a[k])*(b[(k+1)%3]*c[(k+2)%3]-b[(k+2)%3]*c[(k+1)%3]);
            }
        }
        need(volume>0,"Volumen nulo o invertido");
    }
    for(auto& link:links){
        need(!link.empty(),"Vértice aislado");
        std::set<size_t> ends;
        for(auto [a,b]:link)ends.insert(b);
        auto start=link.begin()->first;
        for(auto [a,b]:link)if(!ends.count(a))start=a;
        while(link.count(start)){
            auto next=link.at(start);link.erase(start);start=next;
        }
        need(link.empty(),"Abanicos de caras desconectados en un vértice");
    }
}

Geometry editableGeometry(const Definition& d){
    auto g=evaluate(d);
    if(!d.direct)for(auto& f:g.faces)mapFace(g,f);
    validateMesh(g);
    return g;
}

Geometry modified(Geometry g,const Change& c){
    validateMesh(g);
    std::set<size_t> ids(c.points.begin(),c.points.end());
    need(c.axis>=0&&c.axis<=2,"Eje inválido");
    for(auto i:ids)need(i<g.vertices.size(),"Vértice inexistente");
    if(c.op==Operation::Extrude){
        auto& f=g.faces.at(c.face);
        auto n=normal(g,f);
        need(c.value>0,"La extrusión requiere una distancia positiva");
        auto old=f.loop;
        for(auto& id:f.loop){
            auto v=g.vertices[id];
            for(int k=0;k<3;++k)v[k]+=n[k]*c.value;
            id=g.vertices.size();g.vertices.push_back(v);
        }
        auto top=f.loop;
        for(size_t i=0;i<old.size();++i){
            size_t j=(i+1)%old.size();
            Face wall{Region::Side,{old[i],old[j],top[j],top[i]}};
            mapFace(g,wall);g.faces.push_back(std::move(wall));
        }
    }else if(c.op==Operation::RemoveFace){
        need(c.face<g.faces.size(),"Cara inexistente");
        g.faces.erase(g.faces.begin()+c.face);
        compact(g);
    }else if(c.op==Operation::Split||c.op==Operation::Merge){
        need(ids.size()==2,"Elegí un solo borde");
        auto a=c.points[0],b=c.points[1];
        Point mid{};
        for(int k=0;k<3;++k)mid[k]=(g.vertices[a][k]+g.vertices[b][k])/2;
        // A degree-two point inserted on a straight edge can collapse into
        // its neighbour without pulling the corner off adjacent planes.
        std::set<size_t> adjacent;
        for(auto& f:g.faces)for(size_t i=0;i<f.loop.size();++i)if(f.loop[i]==b){
            adjacent.insert(f.loop[(i+1)%f.loop.size()]);
            adjacent.insert(f.loop[(i+f.loop.size()-1)%f.loop.size()]);
        }
        bool collapse=false;
        if(c.op==Operation::Merge&&adjacent.size()==2&&adjacent.count(a)){
            adjacent.erase(a);
            auto other=g.vertices[*adjacent.begin()];
            collapse=true;
            for(int k=0;k<3;++k)collapse&=g.vertices[b][k]==(other[k]+g.vertices[a][k])/2;
            if(collapse)mid=g.vertices[a];
        }
        bool found=false;
        for(auto& f:g.faces){
            for(size_t i=0;i<f.loop.size();++i){
                auto j=(i+1)%f.loop.size();
                if(!ids.count(f.loop[i])||!ids.count(f.loop[j]))continue;
                found=true;
                UV uv{(f.uv[i][0]+f.uv[j][0])/2,(f.uv[i][1]+f.uv[j][1])/2};
                if(c.op==Operation::Split){
                    f.loop.insert(f.loop.begin()+i+1,g.vertices.size());
                    f.uv.insert(f.uv.begin()+i+1,uv);
                }else{
                    f.uv[i]=collapse?f.uv[f.loop[i]==a?i:j]:uv;f.loop[i]=a;
                    f.loop.erase(f.loop.begin()+j);f.uv.erase(f.uv.begin()+j);
                }
                break;
            }
        }
        need(found,"Los vértices no son vecinos");
        if(c.op==Operation::Split)g.vertices.push_back(mid);
        else{
            g.vertices[a]=mid;
            for(auto& f:g.faces)for(auto& i:f.loop)if(i==b)i=a;
            compact(g);
        }
    }else if(c.op==Operation::Remove){
        need(ids.size()==1,"Elegí un vértice");
        for(auto& f:g.faces)for(size_t j=0;j<f.loop.size();++j)if(ids.count(f.loop[j])){
            f.loop.erase(f.loop.begin()+j);f.uv.erase(f.uv.begin()+j);break;
        }
        compact(g);
    }else{
        need(!ids.empty(),"Sin selección");
        Point center{};
        for(auto i:ids)for(int k=0;k<3;++k)center[k]+=g.vertices[i][k]/ids.size();
        for(auto id:ids){
            auto& v=g.vertices[id];
            if(c.op==Operation::Move)for(int k=0;k<3;++k)v[k]+=c.delta[k];
            if(c.op==Operation::Align)v[c.axis]=center[c.axis];
            if(c.op==Operation::Scale){
                need(c.value>0,"Escala no positiva");
                for(int k=0;k<3;++k)v[k]=center[k]+(v[k]-center[k])*c.value;
            }
            if(c.op==Operation::Rotate){
                int a=(c.axis+1)%3,b=(c.axis+2)%3;
                double x=v[a]-center[a],y=v[b]-center[b],t=c.value*std::acos(-1.)/180;
                v[a]=center[a]+x*std::cos(t)-y*std::sin(t);
                v[b]=center[b]+x*std::sin(t)+y*std::cos(t);
            }
        }
    }
    validateMesh(g);
    return g;
}
}
