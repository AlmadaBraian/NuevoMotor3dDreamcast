#pragma once
#include <string>
#include <vector>
#include "ViewRules.h"
#include <array>
#include <optional>
namespace en {
struct Blend {
    int kind=0,curve=1,interrupt=0,fallback=1;
    double seconds=.65,a=.2,b=.8;
    bool camera=true,character=true,hold=false;
};
struct Directional {
    std::string from;
    Blend blend;
};
struct CameraPolicy {
    int priority=0;
    std::string backup;
    std::optional<Blend> entry;
    std::vector<Directional> pairs;
};
struct DirectorSettings {
    Blend blend;
    int mode=0,manual=1,recovery=1,tie=0;
    double minimum=0;
    bool allowForce=false;
};
struct CameraZone {
    std::string camera,surface,alternative;
    int shape=0,mode=0,direction=0,trigger=0,leave=0,priority=1,order=0;
    double width=4,length=4,height=2,margin=.1,dwell=0,duration=1;
    bool enabled=true,guide=true,lock=false,force=false;
    std::vector<std::array<double,2>> vertices{{-2,-2},{2,-2},{0,2}};
};
template<class Map,class E> void remapFlow(E& e,const Map& ids){
    auto fix=[&](auto& id){if(ids.count(id))id=ids.at(id);};
    if(e.zone){fix(e.zone->camera);fix(e.zone->alternative);fix(e.zone->surface);}
    if(e.camera&&ids.count(e.camera->travel.entity))e.camera->travel.entity=ids.at(e.camera->travel.entity);
    if(e.camera&&e.camera->limits)remapLimits(*e.camera->limits,ids);
    if(e.camera&&e.camera->policy){
        auto& p=*e.camera->policy;
        fix(p.backup);
        for(auto& pair:p.pairs)fix(pair.from);
    }
}
}
