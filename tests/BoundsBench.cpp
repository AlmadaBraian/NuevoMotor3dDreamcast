#include "grid/Bounded.h"
#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <windows.h>
#include <psapi.h>
using namespace en;
using namespace en::grid;
using Clock=std::chrono::steady_clock;
static size_t peak(){
    PROCESS_MEMORY_COUNTERS m{};
    if(!GetProcessMemoryInfo(GetCurrentProcess(),&m,sizeof m))throw std::runtime_error("memory");
    return m.PeakWorkingSetSize;
}
int main(int argc,char**){
    Scene s("s",{});
    Support a{"a","","","floor","manual",{{-2,0,-2},{2,0,-2},{2,0,2},{-2,0,2}},{}};
    if(argc==2)a.points={{-2,0,-2},{3,0,-2},{3,0,3},{-2,0,3}};
    s.space.supports={a};
    std::atomic_bool stop{false};
    std::cout<<"angle,policy,examined,exists,unknown,complete,microseconds,peak_process_bytes\n";
    for(double angle:{-.1,-10.1,45.,33.})for(auto p:{Policy::Full,Policy::Center,Policy::Minimum}){
        if(argc==2 && angle!=33.)continue;
        auto c=*resolvePrecise({Settings{1,0,0,angle,p,.75}},Declaration::inherited()).context;
        auto t=Clock::now();
        auto layer=generateBounded(s,{"p","s","a"},c,stop);
        auto us=std::chrono::duration_cast<std::chrono::microseconds>(Clock::now()-t).count();
        size_t n=0,u=0;
        for(auto& r:layer.candidates){
            n+=r.existence==Existence::Exists;
            u+=r.existence==Existence::Indeterminate;
        }
        std::cout<<angle<<","<<int(p)<<","<<layer.candidates.size()<<","<<n<<","<<u
                 <<","<<layer.decisionsComplete<<","<<us<<","<<peak()<<std::endl;
        if(!layer.decisionsComplete || !n || u)return 1;
        if(argc==2){
            bool found=false;
            for(const auto& r:layer.candidates) if(r.key.index==Index{0,0}){
                if(r.coverage.lower.value!="1" || r.full!=true || r.supported!=true ||
                   r.height.lower.value!="0" || r.height.upper.value!="0")return 4;
                found=true;
            }
            if(!found)return 5;
        }
    }
    auto& r=s.space.supports.front().points;
    double h=std::nextafter(1.,2.);
    r={{0,0,0},{1,0,0},{1,0,1},{2,0,1},{2,0,0},{3,0,0},
       {3,0,3},{2,0,3},{2,0,h},{1,0,h},{1,0,3},{0,0,3}};
    auto t=prepareCertified(s,"p",{1,2});
    if(!t[0].ready() || t[0].projectedArea!=6.L+0x1p-52L)return 2;
    if(prepare(s,"p",{1,2})[0].ready())return 3;
    std::cerr<<"1 + one ULP, certified area 6 + 2^-52, legacy rejection preserved\n";
}
