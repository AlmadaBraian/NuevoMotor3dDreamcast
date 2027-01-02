#include "grid/Generation.h"
#include <chrono>
#include <iostream>
#include <thread>
#include <windows.h>
#include <psapi.h>
using namespace en;
using namespace en::grid;
using Clock=std::chrono::steady_clock;
static PROCESS_MEMORY_COUNTERS memory() {
    PROCESS_MEMORY_COUNTERS p{};
    if(!GetProcessMemoryInfo(GetCurrentProcess(),&p,sizeof(p))) throw std::runtime_error("memory");
    return p;
}
int main(int argc,char** argv) {
    if(argc!=3) return 2;
    int n=std::stoi(argv[1]);
    std::string kind=argv[2];
    double w=n/10;
    if(kind=="offset") w-=.125;
    Scene scene("s",{});
    Support a{"a","","","bench","manual",{{0,0,0},{w,0,0},{w,0,10},{0,0,10}},{}};
    if(kind=="complex" || kind=="decimal" || kind=="offset") {
        a.points={{0,0,0},{w,0,0},{w,0,10},{.8*w,0,10},{.625*w,0,3},
                  {.375*w,0,3},{.25*w,0,10},{0,0,10}};
        a.cuts={{"h",true,{{1,0,1},{3,0,1},{2,0,2}}}};
        if(kind=="decimal") a.cuts[0].points={{1.1,0,1.25},{3.2,0,1.33},{2.23,0,2.1}};
    }
    scene.space.supports.push_back(a);
    auto settings=ProjectSettings::fresh();
    if(kind=="offset") settings.general->x=-.1;
    auto context=*resolvePrecise(settings,Declaration::inherited()).context;
    std::atomic_bool cancel{false};
    Timings timing;
    Limits limits;
    limits.timings=&timing;
    limits.work=500000000;
    auto before=memory();
    auto t=Clock::now();
    auto shapes=prepare(scene,"p",{1,1});
    auto u=Clock::now();
    std::thread thread;
    if(kind=="cancel") thread=std::thread([&]{
        std::this_thread::sleep_for(std::chrono::milliseconds(20)); cancel=true;
    });
    auto result=generate(context,shapes,cancel,limits);
    auto v=Clock::now();
    if(thread.joinable()) thread.join();
    auto after=memory();
    auto count=result.layers.empty()?0:result.layers.front().examined;
    std::cout<<kind<<","<<n<<","<<count<<","<<int(result.status.execution)<<","
        <<std::chrono::duration<double,std::milli>(u-t).count()<<","
        <<std::chrono::duration<double,std::milli>(v-u).count()<<","
        <<timing.envelope<<","<<timing.overlay<<","<<timing.center<<","
        <<timing.verificationAndComponents<<","<<timing.plane<<","
        <<result.peakBits<<","<<result.workUsed<<","<<result.retainedEstimate<<","
        <<before.WorkingSetSize<<","<<after.WorkingSetSize<<","<<after.PeakWorkingSetSize<<",";
    for(const auto& p:shapes) for(auto& d:p.diagnostics) std::cout<<d.consequence<<" ";
    std::cout<<"end\n";
    if(kind=="cancel") return result.status.execution!=Execution::Cancelled;
    return count!=std::size_t(n) || result.status.completeness!=Completeness::Complete;
}
