#pragma once
#include <vector>
#include <string>
namespace en {
struct Waypoint {
    double x=0,y=2,z=4,yaw=0,pitch=15,lens=50,pause=0;
    std::string marker;
};
struct Path3D {
    std::string id,name;
    std::vector<Waypoint> points;
    int curve=0,closed=0,repeat=0,reverse=0,ease=0;
    double duration=6,speed=0;
};
struct Shot {
    std::string camera,path,entity;
    double seconds=4,x=0,y=1,z=0;
    int aim=0;
};
struct ContextSequence {
    std::string id,name,recovery;
    std::vector<Shot> shots;
    int start=0,end=0,controls=0,skip=1,loss=0,interrupt=0,restore=0,priority=80;
};
struct ViewEffect {
    std::string id,name;
    int type=0,curve=1,continuous=0,priority=0,change=0;
    double x=.08,y=.05,z=0,yaw=0,pitch=0,roll=0,lens=0,
        strength=1,limit=2,hz=8,seconds=1,attack=.1,release=.35;
};
struct Presentations {
    std::vector<Path3D> paths;
    std::vector<ContextSequence> contexts;
    std::vector<ViewEffect> effects;
    double maximum=2;
    int mix=0;
    bool empty() const{return paths.empty()&&contexts.empty()&&effects.empty()&&maximum==2&&mix==0;}
};
struct PathBinding {
    std::string path,entity;
    int aim=0,automatic=0,blocked=0,interrupted=0,manual=1,optics=0;
    double x=0,y=1,z=0;
};
}
