#include "grid/detail/Oblique.h"
#include <iostream>
#include <stdexcept>
using namespace en;
using namespace en::grid;
using namespace en::grid::detail;
#define REQUIRE(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(){
    Entity e{};e.id="e";e.local.rotationDegrees[1]=27;
    Scene scene("s",{e});
    Context ctx=*resolvePrecise({Settings{1,0,0,-27,Policy::Minimum,.75}},Declaration::inherited()).context;
    std::atomic_bool stop{false};
    Guard g{stop,5000000,4096};
    Limits limits;
    Support s{"a","e","","sample","manual",{{0,0,0},{.375,0,0},{.375,0,2},
        {.625,0,2},{.625,0,0},{1,0,0},{1,0,3},{0,0,3}},{}};
    scene.space.supports={s};
    auto input=prepareCertified(scene,"p",{1,2});
    auto result=generate(ctx,input,stop);
    REQUIRE(result.status.ready());
    for(const auto& cell:result.layers.at(0).cells){
        auto k=cell.key.index;
        auto again=inspect(ctx,input.front(),k,stop);
        REQUIRE(again.key==cell.key && known(again.components));
        Oblique reconstructed(ctx,input.front(),g,limits);
        REQUIRE(reconstructed.rationalFrame);
        for(auto& loop:reconstructed.shell)for(auto& point:loop){point.x-=k.i;point.y-=k.j;}
        auto faces=overlay(reconstructed.shell,{},g);
        auto check=verify(reconstructed.shell,{},faces,g,limits.componentBands);
        REQUIRE(known(cell.coverage) && check.area.str()==known(cell.coverage)->value);
        REQUIRE(check.parts.size()==known(again.components)->areas.size());
        REQUIRE(faces.size()==(k.j==2?1u:2u));
        for(auto& face:faces){
            REQUIRE(face.holes.empty());
            for(auto& point:face.shell){
                REQUIRE(point.x==0 || point.x==1 || point.x==R(3)/8 || point.x==R(5)/8);
                REQUIRE(point.y==0 || point.y==1);
            }
        }
        std::cout<<"cell "<<k.i<<" "<<k.j<<" faces "<<faces.size()<<" area "<<check.area<<"\n";
    }
    REQUIRE(result.layers.at(0).cells.size()==3);
    // A neutral union can have two owners even though an authoring ring
    // must not touch itself. Reconstruct both from the same rotated frame.
    Rings unionInput;
    for(double lo:{0.,.5}){
        double hi=lo+.5;
        s.points={{lo,0,lo},{hi,0,lo},{hi,0,hi},{lo,0,hi}};
        scene.space.supports={s};
        auto part=prepareCertified(scene,"p",{1,2});
        Oblique view(ctx,part.front(),g,limits);
        REQUIRE(view.rationalFrame);
        unionInput.push_back(view.shell.at(0));
    }
    auto clipped=overlay(unionInput,{},g);
    auto proof=verify(unionInput,{},clipped,g,limits.componentBands);
    REQUIRE(proof.shell==0 && proof.parts.size()==2 && proof.owners.size()==2);
    REQUIRE(proof.parts[0]==R(1)/4 && proof.parts[1]==R(1)/4);
    std::cout<<"point contact in rotated frame: two central owners, two quarters\n";
}
