#include "grid/Motion.h"
#include "grid/Interior.h"
#include "scene/SampleScene.h"
#include <cmath>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Support strip(Uuid name,double x,double end,double y,double top,double width=2){
    return {name,{},{},name,"manual",{{x,y,-width},{end,top,-width},{end,top,width},{x,y,width}},{}};
}
static Walker walker(){return {.2,1.7,45,1,std::sqrt(2.),true,true,{}};}
static Network build(const Scene& scene,Walker w=walker(),bool transformedFrame=false){
    auto input=prepareCertified(scene,"test",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto g=generate(frame,input,stop);
    if(!transformedFrame)CHECK(g.status.ready());
    auto result=buildNetwork(input,g,assess(input,g,stop),w,stop);
    CHECK(result.unavailable.empty());
    return result;
}
static bool travel(const Scene& s,Uuid from,Uuid to,double x,double dx,Walker w=walker()){
    Exploration actor(prepareCertified(s,"test",{1,1}),w);
    if(!actor.place(from,x,.5)){std::cerr<<actor.message()<<std::endl;return false;}
    for(int i=0;i<8;++i)if(!actor.move(dx/8,0)){
        std::cerr<<actor.message()<<std::endl;return false;
    }
    return actor.surface()==to;
}
static Scene angled(bool interior,bool two){
    Entity a{"upper","Rampa alta",{},sample::cube,{}};
    a.local.rotationDegrees[2]=30;
    a.local.constructed=ConstructionPosition{};
    auto b=a;b.id="lower";b.local.rotationDegrees[2]=15;
    Scene s("junction",two?std::vector<Entity>{a,b}:std::vector<Entity>{a});
    s.space.supports={strip("base",-4,interior?2:0,0,0,3),strip("a",0,5,0,0)};
    s.space.supports[1].anchor=a.id;
    if(two){s.space.supports.push_back(strip("b",0,4,0,0,1.75));s.space.supports[2].anchor=b.id;}
    return s;
}

static void transformed(){
    auto pair=angled(false,true);
    auto host=angled(true,false);
    auto blocked=walker();
    blocked.isolated.insert("b");
    CHECK(travel(pair,"base","a",-.5,1,blocked));
    blocked.isolated={"a"};
    CHECK(!travel(pair,"base","b",-.5,1,blocked));
    auto interior=travel(host,"base","a",-.5,1);
    auto multiple=travel(pair,"base","a",-.5,1);
    CHECK(multiple);
    CHECK(interior);
    for(auto s:{host,pair}){
        auto net=build(s,walker(),true);
        Address a{"base",{-1,0}},b{"a",{0,0}};
        CHECK(!net.route(a,b).empty()&&!net.route(b,a).empty());
        CHECK(travel(s,"a","base",.5,-1));
    }
}
int main()try{
    transformed();
    Scene s("test",{});
    s.space.supports={strip("floor",-4,2,0,0,3),strip("slope",0,4,0,2),strip("top",3,8,2,2,3)};
    auto exact=prepareCertified(s,"test",{1,1});
    CHECK(interiorContacts(exact[1],exact[0]).size()==1);
    CHECK(interiorContacts(exact[1],exact[2]).size()==1);
    auto net=build(s);
    std::cerr<<"junctions "<<net.junctions.size()<<" places "<<net.places.size()<<std::endl;
    CHECK(travel(s,"floor","slope",-.5,1));
    CHECK(travel(s,"slope","floor",.5,-1));
    CHECK(!travel(s,"slope","top",3.5,1)); // ceiling intersects the walker
    s.space.supports[2]=strip("top",3,8,1,6,3);
    net=build(s);
    CHECK(travel(s,"slope","top",3.5,1));
    CHECK(travel(s,"top","slope",4.5,-1));
    Address a{"floor",{-1,0}},b{"top",{4,0}};
    CHECK(!net.route(a,b).empty()&&!net.route(b,a).empty());
    auto blocked=s;
    blocked.space.supports[0].cuts.push_back({"block",false,{{-.25,0,0},{.25,0,0},{.25,0,1},{-.25,0,1}}});
    CHECK(!travel(blocked,"floor","slope",-.5,1));
    auto w=walker();w.slope=10;
    CHECK(!travel(s,"floor","slope",-.5,1,w));
    auto gap=s;
    for(auto& p:gap.space.supports[1].points)p[1]+=.0001;
    CHECK(!travel(gap,"floor","slope",-.5,1));
    s.space.supports={strip("left",-4,0,0,0,3),strip("right",0,4,0,0)};
    for(int n=0;n<3;++n){
        auto graph=build(s);
        CHECK(!graph.route({"left",{-1,0}},{"right",{0,0}}).empty());
        CHECK(travel(s,"left","right",-.5,1));
        if(n<2)s.space.supports.push_back(strip("lower"+std::to_string(n),0,4,0,-1-n));
    }
    auto duplicate=strip("duplicate",0,4,0,0);
    s.space.supports.push_back(duplicate);
    CHECK(!travel(s,"left","right",-.5,1));
    CHECK(!travel(s,"left","duplicate",-.5,1));
    Scene diagonal("diagonal",{});
    diagonal.space.supports={strip("base",-4,4,0,0,4),
        {"ramp",{},{},"ramp","manual",{{-1,0,-1},{1,0,1},{3,1,-1},{1,1,-3}}, {}}};
    auto p=prepareCertified(diagonal,"test",{1,1});
    CHECK(interiorContacts(p[1],p[0]).size()==1);
    w=walker();w.isolated.insert("ramp");
    CHECK(!travel(diagonal,"base","ramp",0,1,w));
    CHECK(travel(diagonal,"base","ramp",0,1));
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
