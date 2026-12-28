// Diagnostic comparison. Keep the scene and origin identical for both routes.
#include "grid/Generation.h"
#include <iostream>
#include <cmath>
using namespace en;
using namespace en::grid;
int main(){
    std::atomic_bool stop{false};
    std::cout<<"angle,offset,width,local,world,ready,examined,reason\n";
    for(float angle:{0.f,15.f})for(float offset:{0.f,1e8f})
    for(double high:{.125,std::nextafter(.125,1.),.25}){
        Entity e{};e.id="e";e.local.rotationDegrees[1]=angle;
        e.local.position[0]=offset;e.local.scale={2,1,3};
        Scene s("s",{e});
        double a=.1875,b=.3125;
        Support shape{"a","e","","test","manual",{{0,0,0},{a,0,0},{a,0,.125},{b,0,.125},
            {b,0,0},{.5,0,0},{.5,0,1},{b,0,1},{b,0,high},{a,0,high},{a,0,1},{0,0,1}},{}};
        s.space.supports={shape};
        bool local=true,world=true;
        std::string why;
        try{validateShape(shape,false);}catch(const std::invalid_argument&){local=false;}
        try{validate(s);}catch(const std::invalid_argument& ex){world=false;why=ex.what();}
        auto input=prepareCertified(s,"p",{1,2});
        auto ctx=*resolvePrecise({Settings{1,offset,0,-angle,Policy::Minimum,.75}},Declaration::inherited()).context;
        auto result=generate(ctx,input,stop);
        std::cout<<angle<<","<<offset<<","<<(high==.125?"zero":high==.25?"wide":"ulp")<<","
                 <<local<<","<<world<<","<<result.status.ready()<<","<<result.layers.at(0).examined<<","<<why<<"\n";
        if(high==.125 && (world||local||result.status.ready()))return 1;
        if(high==.25 && (!world||!local||!result.status.ready()))return 2;
        if(high>.125 && high<.25){
            if(!local || !world || !result.status.ready())return 3;
            auto& cells=result.layers.at(0).cells;
            if(cells.size()!=3)return 4;
            for(size_t j=0;j<3;++j){
                auto parts=known(cells[j].components);
                if(!parts || parts->areas.size()!=(j?2u:1u))return 5;
            }
        }
    }
}
