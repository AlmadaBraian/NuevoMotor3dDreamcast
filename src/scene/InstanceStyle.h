#pragma once
#include "Mapping.h"
#include "StaticModel.h"
#include <tuple>

namespace en::mapping {
struct RegionKey {
    Uuid node,mesh,material;
    bool whole()const{return node.empty()&&mesh.empty()&&material.empty();}
    bool operator<(const RegionKey& r)const{
        return std::tie(node,mesh,material)<std::tie(r.node,r.mesh,r.material);
    }
};
struct CornerMap {
    std::string topology,sourceUV;
    Chart chart;
};
struct Override {
    std::shared_ptr<const Surface> material;
    std::optional<Projection> transform;
    std::shared_ptr<const CornerMap> uv;
    bool empty()const{return !material&&!transform&&!uv;}
};
struct InstanceStyle {
    std::map<RegionKey,Override> bindings;
    Override resolve(const RegionKey& key)const{
        Override result;
        if(auto it=bindings.find({});it!=bindings.end())result=it->second;
        if(auto it=bindings.find(key);it!=bindings.end()){
            auto& b=it->second;
            if(b.material)result.material=b.material;
            if(b.transform)result.transform=b.transform;
            result.uv=b.uv;
        }
        return result;
    }
};
struct Region {
    const Primitive* first=nullptr;
    std::vector<size_t> sections;
    bool unique()const{return sections.size()==1;}
};
inline std::map<RegionKey,Region> regions(const StaticModel& model){
    std::map<RegionKey,Region> out;
    size_t section=0;
    for(auto& node:model.nodes)if(node.mesh>=0){
        auto& mesh=model.meshes.at(node.mesh);
        for(auto& p:mesh.primitives){
            auto& group=out[{node.id.local,mesh.id.local,model.materials.at(p.material).id.local}];
            if(!group.first)group.first=&p;
            group.sections.push_back(section++);
        }
    }
    return out;
}
inline Chart originalUV(const Primitive& p){
    Chart chart;
    for(auto i:p.indices){
        if(chart.empty()||chart.back().size()==3)chart.emplace_back();
        auto uv=p.vertices.at(i).uv;
        chart.back().push_back({uv[0],uv[1]});
    }
    return chart;
}
}
