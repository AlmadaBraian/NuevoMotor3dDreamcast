#pragma once
#include "Mapping.h"
#include <set>
#include <tuple>
#include <map>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace en::mapping {
enum class OperationUV { Cut, Stitch, Separate, Unfold, Pack, Density, Atlas };
using Corners=std::set<std::pair<int,int>>;
inline Chart editUV(const figures::Geometry& g,const Chart& original,const Corners& selected,
                    OperationUV op,double width=1,double height=1,double density=128){
    if(selected.empty())throw std::invalid_argument("Seleccioná esquinas o caras primero.");
    auto output=original;
    std::set<int> faces;
    for(auto [i,j]:selected)faces.insert(i);
    auto sub=[](Point a,Point b){for(int k=0;k<3;++k)a[k]-=b[k];return a;};
    auto dot=[](Point a,Point b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];};
    auto cross=[](Point a,Point b){return Point{a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};};
    auto length=[&](Point a){return std::sqrt(dot(a,a));};
    auto unit=[&](Point a){
        double n=length(a);
        if(!n)throw std::invalid_argument("Cara degenerada. No se puede desplegar.");
        for(auto& x:a)x/=n;
        return a;
    };
    auto area=[](const std::vector<UV>& row){
        double result=0;
        for(size_t j=0;j<row.size();++j){
            auto a=row[j],b=row[(j+1)%row.size()];
            result+=a[0]*b[1]-a[1]*b[0];
        }
        return result*.5;
    };
    if(op==OperationUV::Cut||op==OperationUV::Stitch){
        if(faces.size()!=1||selected.size()!=2)throw std::invalid_argument("Elegí un solo borde de una cara.");
        int i=*faces.begin();auto& loop=g.faces.at(i).loop;
        int a=selected.begin()->second,b=selected.rbegin()->second;
        if((a+1)%loop.size()!=size_t(b))std::swap(a,b);
        if((a+1)%loop.size()!=size_t(b))throw std::invalid_argument("Las esquinas no forman un borde.");
        int count=0;
        for(size_t k=0;k<g.faces.size();++k){
            auto& other=g.faces[k].loop;
            for(size_t j=0;j<other.size();++j){
                auto n=(j+1)%other.size();
                if(k==size_t(i)||other[j]!=loop[b]||other[n]!=loop[a])continue;
                ++count;
                if(op==OperationUV::Stitch){
                    output[i][a]=original[k][n];output[i][b]=original[k][j];
                }else{
                    if(original[i][a]!=original[k][n]||original[i][b]!=original[k][j])
                        throw std::invalid_argument("El borde ya es una costura.");
                    output[i][a][0]+=1/width;output[i][b][0]+=1/width;
                }
            }
        }
        if(count!=1)throw std::invalid_argument("Se requiere un vecino único con arista opuesta.");
        if(area(original[i])*area(output[i])<=0)throw std::invalid_argument("El ajuste colapsaría o invertiría la cara UV.");
    }else if(op==OperationUV::Separate){
        for(int i:faces)for(auto& q:output[i])q[0]+=1;
    }else if(op==OperationUV::Unfold||op==OperationUV::Density||op==OperationUV::Atlas){
        double cursor=0;
        for(int i:faces){
            auto& loop=g.faces.at(i).loop;
            auto origin=g.vertices.at(loop.front());
            auto axis=unit(sub(g.vertices.at(loop[1]),origin));
            Point n{};
            for(size_t j=1;j+1<loop.size();++j){
                auto c=cross(sub(g.vertices[loop[j]],origin),sub(g.vertices[loop[j+1]],origin));
                for(int k=0;k<3;++k)n[k]+=c[k];
            }
            if(op==OperationUV::Density){
                double pixels=std::abs(area(original[i]))*width*height;
                if(!pixels||!length(n))throw std::invalid_argument("Desplegá primero las caras sin área UV.");
                double scale=density*std::sqrt(length(n)*.5/pixels);
                auto base=original[i].front();
                for(auto& p:output[i])for(int k=0;k<2;++k)p[k]=base[k]+(p[k]-base[k])*scale;
            }else{
                auto up=unit(cross(unit(n),axis));double lo=0,hi=0;
                for(size_t j=0;j<loop.size();++j){
                    auto delta=sub(g.vertices[loop[j]],origin);
                    auto& q=output[i][j];q={dot(delta,axis),dot(delta,up)};
                    lo=std::min(lo,q[0]);hi=std::max(hi,q[0]);
                }
                for(auto& q:output[i])q[0]+=cursor-lo;
                cursor+=hi-lo+.05;
            }
        }
    }
    if(op==OperationUV::Pack||op==OperationUV::Atlas){
        std::vector<std::set<int>> islands;
        using Edge=std::tuple<size_t,size_t,UV,UV>;
        std::map<Edge,int> edges;
        std::map<int,std::set<int>> links;
        if(op==OperationUV::Pack)for(int i:faces){
            auto& loop=g.faces[i].loop;
            for(size_t j=0;j<loop.size();++j){
                auto k=(j+1)%loop.size();
                auto a=output[i][j],b=output[i][k];
                auto found=edges.find({loop[k],loop[j],b,a});
                if(found!=edges.end()){
                    links[i].insert(found->second);links[found->second].insert(i);
                }
                edges[{loop[j],loop[k],a,b}]=i;
            }
        }
        while(!faces.empty()){
            auto& island=islands.emplace_back();
            std::vector<int> pending{*faces.begin()};
            while(!pending.empty()){
                int i=pending.back();pending.pop_back();
                if(!faces.erase(i))continue;
                island.insert(i);
                for(auto other:links[i])pending.push_back(other);
            }
        }
        int cols=int(std::ceil(std::sqrt(double(islands.size()))));
        double cell=1./cols,pad=std::min(cell*.1,2/std::min(width,height));
        for(int id=0;id<int(islands.size());++id){
            auto& island=islands[id];UV lo{1e30,1e30},hi{-1e30,-1e30};
            for(int i:island){
                if(!area(output[i]))throw std::invalid_argument("Isla UV degenerada. Usá Desplegar.");
                for(auto q:output[i])for(int k=0;k<2;++k){lo[k]=std::min(lo[k],q[k]);hi[k]=std::max(hi[k],q[k]);}
            }
            double factor=(cell-2*pad)/std::max(hi[0]-lo[0],hi[1]-lo[1]);
            for(int i:island)for(auto& q:output[i])for(int k=0;k<2;++k)
                q[k]=(q[k]-lo[k])*factor+pad+(k?id/cols:id%cols)*cell;
        }
    }
    for(auto& row:output)for(auto p:row)for(auto x:p)if(!std::isfinite(x)||std::abs(x)>1e7)
        throw std::invalid_argument("Resultado UV fuera de rango.");
    return output;
}
}
