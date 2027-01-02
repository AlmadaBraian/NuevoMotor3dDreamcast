#include "grid/Bounded.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static Context gridFor(double angle,double x=0,Policy p=Policy::Minimum){
    return *resolvePrecise({Settings{1,x,0,angle,p,.75}},Declaration::inherited()).context;
}
static std::atomic_bool stop{false};
static void report(const BoundedLayer& layer){
    int count=0,unknown=0;
    for(auto& r:layer.candidates){
        count+=r.existence==Existence::Exists;
        unknown+=r.existence==Existence::Indeterminate;
        if(r.existence==Existence::Exists)CHECK(r.positive==true);
    }
    std::cout<<" examined "<<layer.candidates.size()<<" exists "<<count<<" unknown "<<unknown
             <<" decisions "<<layer.decisionsComplete<<std::endl;
    for(auto& d:layer.diagnostics)std::cout<<d.consequence<<std::endl;
}
int main(){
    Scene scene("s",{});
    Support a{"a","","","floor","manual",{{-2,0,-2},{2,0,-2},{2,0,2},{-2,0,2}},{}};
    scene.space.supports={a};
    SupportRef id{"p","s","a"};
    std::cout<<std::setprecision(22);
    for(double angle:{-.1,-10.1,45.}){
        auto layer=generateBounded(scene,id,gridFor(angle),stop);
        std::cout<<"rotation "<<angle;
        report(layer);
        CHECK(layer.decisionsComplete);
        for(auto& r:layer.candidates)
            std::cout<<"cell "<<angle<<" "<<r.key.index.i<<" "<<r.key.index.j<<" "
                     <<int(r.existence)<<" "<<r.coverage.lower.value<<" "<<r.coverage.upper.value<<"\n";
        CHECK(std::count_if(layer.candidates.begin(),layer.candidates.end(),
            [](auto& r){return r.existence==Existence::Exists;})>=4);
    }
    Limits l;
    l.candidates=1;
    CHECK(!generateBounded(scene,id,gridFor(45),stop,l).decisionsComplete);
    stop=true;
    CHECK(!generateBounded(scene,id,gridFor(45),stop).decisionsComplete);
    stop=false;
    a.points={{0,0,0},{10,0,0},{10,0,10},{8,0,10},{6.25,0,3},{3.75,0,3},{2.5,0,10},{0,0,10}};
    a.cuts={{"h",true,{{1.1,0,1.25},{3.2,0,1.33},{2.23,0,2.1}}}};
    scene.space.supports={a};
    auto prepared=prepareCertified(scene,"p",{1,2});
    CHECK(prepared.front().ready() && prepared.front().exactArea);
    std::cout<<"decimal "<<*prepared.front().exactArea<<std::endl;
    CHECK(generate(gridFor(0),prepared,stop).status.ready());
    CHECK(!generateBounded(scene,id,gridFor(45),stop).decisionsComplete);
    a.cuts.clear();
    double h=std::nextafter(.5,1.);
    a.points={{0,0,-1},{.4,0,-1},{.4,0,.5},{.6,0,.5},{.6,0,-1},{1,0,-1},
              {1,0,1},{.6,0,1},{.6,0,h},{.4,0,h},{.4,0,1},{0,0,1}};
    scene.space.supports={a};
    CHECK(!prepare(scene,"p",{1,2})[0].ready());
    prepared=prepareCertified(scene,"p",{1,2});
    CHECK(prepared[0].ready());
    auto r=inspect(gridFor(0),prepared[0],{0,0},stop);
    CHECK(known(r.components) && known(r.components)->areas.size()==1);
    std::cout<<"corridor "<<known(r.area)->value<<std::endl;
    for(auto z:{.5,std::nextafter(.5,0.)}){
        scene.space.supports[0].points[8][2]=scene.space.supports[0].points[9][2]=z;
        CHECK(!prepareCertified(scene,"p",{1,2})[0].ready());
    }
    Entity p{},c{},d{};
    p.id="p";c.id="c";d.id="d";c.parent=p.id;d.parent=c.id;
    p.local.position[0]=1e6f;p.local.rotationDegrees[2]=.1f;p.local.scale[0]=1.0001f;
    c.local.position[0]=.25f;c.local.rotationDegrees[2]=-.2f;d.local.position[0]=.125f;
    auto interval=boundPoint(Scene("s",{p,c,d}),{Frame::Entity,"d"},{0,0,0});
    CHECK(interval && interval->lower[0]>1e6L && interval->upper[0]<1000001.L);
    std::cout<<"three_level_scaled_rotated "<<interval->lower[0]<<" "<<interval->upper[0]<<std::endl;
    p.local=Transform{}; c.local=Transform{};
    p.local.position[0]=1e8f;c.local.position[0]=.25f;c.local.rotationDegrees[1]=15;c.local.scale={2,2,3};
    Scene tilted("s",{p,c});
    a.anchor="c";
    a.points={{0,0,0},{1,1,0},{1,1,1},{0,0,1}};
    tilted.space.supports={a};
    auto layer=generateBounded(tilted,id,gridFor(0,1e8),stop);
    std::cout<<"tilted";
    report(layer);
    CHECK(layer.decisionsComplete);
    for(auto& cell:layer.candidates)
        std::cout<<"tilt "<<cell.key.index.i<<" "<<cell.key.index.j<<" "<<int(cell.existence)
                 <<" "<<cell.coverage.lower.value<<" "<<cell.coverage.upper.value<<" "
                 <<cell.height.lower.value<<" "<<cell.height.upper.value<<"\n";
}
