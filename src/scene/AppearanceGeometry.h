#pragma once
#include "Mapping.h"

namespace en::mapping {
// Same six quads and winding as the legacy unit cube. This definition is
// only a render adapter and is never serialized as a figure.
inline std::shared_ptr<const figures::Definition> domain(const Construction& b){
    if(b.figure)return b.figure;
    auto build=[](int principal){
        auto d=std::make_shared<figures::Definition>();
        auto& g=d->direct.emplace();
        for(int k=0;k<3;++k)for(int sign:{-1,1}){
            figures::Face face{int(g.faces.size())==principal?figures::Region::End:figures::Region::Side,{}};
            for(auto ab:std::array<std::array<int,2>,4>{{{-1,-1},{1,-1},{1,1},{-1,1}}}){
                Point p{};p[k]=sign*.5;p[(k+1)%3]=ab[0]*.5;p[(k+2)%3]=ab[1]*sign*.5;
                size_t i=0;
                while(i<g.vertices.size()&&g.vertices[i]!=p)++i;
                if(i==g.vertices.size())g.vertices.push_back(p);
                face.loop.push_back(i);
                face.uv.push_back({.5+ab[0]*.5,.5-ab[1]*.5});
            }
            g.faces.push_back(face);
        }
        figures::validateMesh(g);return d;
    };
    static const auto floor=build(3),wall=build(5);
    return b.wall?wall:floor;
}
}
