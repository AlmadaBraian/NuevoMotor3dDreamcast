#pragma once
#include <array>
#include <string>
#include <vector>
namespace en {
struct ViewRule {
    std::string id,region;
    int category=0,collision=0,visual=0,group=0;
};
struct Bound {
    bool on=false;
    double low=-20,high=20;
};
struct ViewRules {
    bool collision=false,diagram=false;
    int strategy=0,alternative=0,obstacles=31,occluders=31,effect=0,frame=0,group=0;
    double radius=.16,padding=.04,minimum=.5,returnSpeed=3,alpha=.28,fade=.25,cut=80,angle=0;
    std::string reference,target;
    // X Y Z, yaw, pitch, distance, vertical FOV, orthographic span, additional box XYZ
    std::array<Bound,11> ranges{{{},{},{},{false,-180,180},{false,-85,85},
        {false,.5,10},{false,20,80},{false,2,20},{},{},{}}};
    std::vector<ViewRule> objects;
};
using CameraLimits=std::array<ViewRules,2>;
template<class Map> void remapLimits(CameraLimits& limits,const Map& ids){
    auto fix=[&](auto& key){if(ids.count(key))key=ids.at(key);};
    for(auto& p:limits){
        fix(p.reference);fix(p.target);
        for(auto& r:p.objects){fix(r.id);fix(r.region);}
    }
}
}
