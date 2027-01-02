#include "grid/Motion.h"
#include <iostream>
#include <cmath>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Scene example(int axis,float degrees,bool valley=false){
    int k=2-axis;
    Entity pivot{"pivot","Pivot",{},{},{}},opposite{"other","Other",{},{},{}},
           a{"a","A",{},{},{}},b{"b","B","pivot",{}, {}};
    pivot.local.rotationDegrees[axis]=degrees;
    if(valley){opposite.local.rotationDegrees[axis]=-degrees;a.parent="other";}
    a.local.position[k]=-2;b.local.position[k]=2;
    a.local.scale=b.local.scale={4,1,4};
    Scene s("scene",{pivot,opposite,a,b});
    Ring ring{{-.5,0,-.5},{.5,0,-.5},{.5,0,.5},{-.5,0,.5}};
    s.space.supports={{"A","a",{},"A","face",ring,{}},{"B","b",{},"B","face",ring,{}}};
    return s;
}
static void travel(Scene s,int axis,bool expected,float limit=45){
    auto p=prepareCertified(s,"P",{1,1});
    Walker w{.25,1.75,limit,1,std::sqrt(2.),true,true,{}};
    std::atomic_bool stop{false};
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    auto g=generate(frame,p,stop);
    auto n=buildNetwork(p,g,assess(p,g,stop),w,stop);
    Address a{"A",axis?Index{-1,0}:Index{0,-1}},b{"B",{0,0}};
    CHECK(n.unavailable.empty());
    if(expected&&!n.edge(a,b)){
        std::cerr<<axis<<" "<<s.entity("pivot").local.rotationDegrees[axis]<<" "<<n.places.size()<<"\n";
        for(auto& [key,v]:n.places)std::cerr<<key.first<<key.second.i<<","<<key.second.j<<" ";
        for(auto& m:n.junctions[{"A","B"}].obstacles)std::cerr<<m<<"\n";
        for(auto& c:g.layers[1].cells)if(c.key.index.i==0&&c.key.index.j==0)
            std::cerr<<"diagnostics "<<c.diagnostics.size()<<" xy "<<bool(cardinalXZ(c))<<" refused "<<n.refused[b]<<"\n";
    }
    CHECK(bool(n.edge(a,b))==expected&&bool(n.edge(b,a))==expected);
    CHECK(n.route(a,b).empty()!=expected&&n.route(b,a).empty()!=expected);
    for(int dir:{1,-1}){
        Exploration e(p,w);
        auto start=dir==1?a:b;
        if(!e.place(start.first,axis?-.5*dir:.5,axis?.5:-.5*dir)){CHECK(!expected);continue;}
        bool moved=true;
        for(int k=0;k<8&&moved;k++)moved=e.move(axis?dir*.125:0,axis?0:dir*.125);
        CHECK((moved&&e.surface()!=start.first)==expected);
        if(expected)CHECK(e.entry(n));
    }
}
static void multiple(){
    auto s=example(2,30);
    auto entities=s.entities();
    auto pivot=s.entity("pivot"),child=s.entity("b");
    pivot.id="left";pivot.local.position[0]=-4;pivot.local.rotationDegrees[2]=-30;
    child.id="c";child.parent=pivot.id;child.local.position[0]=-2;
    entities.push_back(pivot);entities.push_back(child);
    Scene route("multi",entities);route.space=s.space;
    auto other=s.space.supports.back();other.id="C";other.anchor=child.id;
    route.space.supports.push_back(other);
    for(bool turn:{false,true}){
        auto current=route;
        if(turn){
            auto list=route.entities();
            Entity root{"root","Group",{},{},{{3,1,2},{0,90,0},{1,1,1}}};
            for(auto& e:list)if(e.parent.empty())e.parent=root.id;
            list.insert(list.begin(),root);
            current=Scene("rotated",list);current.space=route.space;
        }
        auto p=prepareCertified(current,"P",{1,1});
        Walker w{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
        std::atomic_bool stop{false};
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        auto g=generate(frame,p,stop);
        auto n=buildNetwork(p,g,assess(p,g,stop),w,stop);
        Address a{"C",turn?Index{3,6}:Index{-5,0}},b{"B",turn?Index{3,1}:Index{0,0}};
        CHECK(!n.route(a,b).empty()&&!n.route(b,a).empty());
        Exploration e(p,w);
        CHECK(e.place("C",turn?3.5:-4.5,turn?6.5:.5));
        for(int dir:{1,-1}){
            for(int i=0;i<20;i++)CHECK(e.move(turn?0:dir*.25,turn?-dir*.25:0));
            CHECK(e.surface()==(dir==1?"B":"C"));
        }
    }
}
static void chain(float angle,bool reverse,int length=8){
    auto original=example(2,angle);
    auto entities=original.entities();
    auto& ramp=entities.back();
    ramp.parent.clear();
    auto& t=ramp.local;
    t.rotationDegrees[2]=angle;t.scale[0]=float(length);
    t.constructed=ConstructionPosition{};
    t.constructed->pivot={reverse?.5:-.5,0,0};
    refreshPosition(t);
    auto& a=entities[2];
    auto b=a;b.id="end";b.name="End";
    for(auto piece:{&a,&b}){
        bool right=piece==&b;
        auto& u=piece->local;
        u.constructed=positionOf(t,{right?.5:-.5,0,0});
        u.constructed->pivot={right?-.5:.5,0,0};refreshPosition(u);
    }
    entities.push_back(b);
    Scene s("chain",entities);s.space=original.space;
    auto top=s.space.supports[0];top.id="T";top.anchor=b.id;s.space.supports.push_back(top);
    auto p=prepareCertified(s,"P",{1,1});
    CHECK(edgeContact(p[0],1,p[1],3)==Contact::Certified&&edgeContact(p[1],1,p[2],3)==Contact::Certified);
    Walker w{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
    std::atomic_bool stop{false};
    auto settings=ProjectSettings::fresh();
    if(length==4){settings.general->policy=Policy::Center;settings.general->minimum.reset();}
    auto frame=*resolvePrecise(settings,Declaration::inherited()).context;
    auto g=generate(frame,p,stop);
    auto n=buildNetwork(p,g,assess(p,g,stop),w,stop);
    int span=length==4?3:6;
    Address low{"A",{reverse?-(span+3):-2,0}},high{"T",{reverse?1:span+2,0}};
    std::cout<<"chain "<<angle<<" reverse "<<reverse<<" sites "<<n.places.size()<<" steps "<<n.route(low,high).size()<<std::endl;
    if(n.route(low,high).empty()){
        for(auto& [id,j]:n.junctions){std::cerr<<id.first<<id.second<<":"<<j.passages;
            for(auto& v:j.obstacles)std::cerr<<" "<<v;
            std::cerr<<std::endl;}
        for(auto& [id,x]:n.refused)if(id.second.j==0)std::cerr<<id.first<<id.second.i<<x<<"\n";
        for(auto& layer:g.layers)for(auto& c:layer.cells)if(c.key.index.j==0&&c.key.index.i==3)
            std::cerr<<layer.owner.surface<<" diag "<<c.diagnostics.size()<<" exist "<<int(c.existence)<<" xy "<<bool(cardinalXZ(c))<<"\n";
        for(auto& [id,x]:n.places)if(id.second.j==0)std::cerr<<id.first<<" "<<id.second.i<<" ";
    }
    CHECK(!n.route(low,high).empty()&&!n.route(high,low).empty());
    Exploration e(p,w);CHECK(e.place("A",reverse?-span-2.5:-1.5,.5));
    for(int dir:{1,-1}){
        for(int i=0;i<(span+4)*4;i++)CHECK(e.move(dir*.25,0));
        CHECK(e.surface()==(dir==1?"T":"A"));
    }
    auto separated=s.entity("end").local;
    auto desired=separated.position;desired[0]+=.125f;translateTo(separated,desired);
    s.setTransform("end",separated);p=prepareCertified(s,"P",{1,1});
    CHECK(edgeContact(p[1],1,p[2],3)==Contact::Incompatible);
    Exploration denied(p,w);CHECK(denied.place("B",reverse?-1.:span,.5)&&!denied.move(1.25,0));
}
int main()try{
    for(bool reverse:{false,true})for(float angle:{30.f,-29.48158f})chain(angle,reverse);
    chain(30,false,4);
    for(int axis:{2,0})for(float angle:{30.f,-29.48158f})for(bool both:{false,true}){
        auto s=example(axis,angle,both);
        auto inspect=[&]{
            auto p=prepareCertified(s,"P",{1,1});
            return edgeContact(p[0],axis?1:2,p[1],axis?3:0);
        };
        CHECK(inspect()==Contact::Certified);
        travel(s,axis,true);
        travel(s,axis,false,15);
        auto uncertain=prepareCertified(s,"P",{1,1});
        uncertain[1].vertices[axis?3:0].reset();
        CHECK(edgeContact(uncertain[0],axis?1:2,uncertain[1],axis?3:0)==Contact::Indeterminate);
        auto t=s.entity("pivot").local;
        t.position[2-axis]=.000001f;s.setTransform("pivot",t);
        CHECK(inspect()==Contact::Incompatible);
        travel(s,axis,false);
        t.position={};t.position[1]=.125f;s.setTransform("pivot",t);
        CHECK(inspect()==Contact::Incompatible);
        travel(s,axis,false);
        t.position={};t.position[axis]=4;s.setTransform("pivot",t);
        CHECK(inspect()==Contact::Incompatible);
        travel(s,axis,false);
    }
    multiple();
    auto blocked=example(2,30);
    blocked.space.supports.front().cuts.push_back({"stop",false,{{.45,0,-.49},{.475,0,-.49},{.475,0,.49},{.45,0,.49}}});
    travel(blocked,2,false);
    auto narrow=example(2,30);
    auto t=narrow.entity("pivot").local;t.position[2]=3.75f;narrow.setTransform("pivot",t);
    travel(narrow,2,false);
    std::cout<<"PASS exact edges X/Z, two slopes, gap, height and point contact\n";
}catch(std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
