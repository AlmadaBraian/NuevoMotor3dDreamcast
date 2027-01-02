#include "grid/Generation.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <cmath>
#include <stdexcept>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#endif
using namespace en;
using namespace en::grid;
using Clock=std::chrono::steady_clock;
#define CHECK(x) do { if(!(x))throw std::runtime_error(#x); }while(false)
static std::atomic_bool stop{false};
static Context frame(double angle,double x,double z,int policy=2){
    return *resolvePrecise({Settings{1,x,z,angle,Policy(policy),.75}},Declaration::inherited()).context;
}
static std::string show(const IntervalValue& v){return v.lower.value+":"+v.upper.value;}
static std::string fields(const CellEvidence& r){
    std::ostringstream o;
    auto b=r.bounds;
    o<<int(r.existence)<<" "<<(known(r.center)?int(*known(r.center)):-1)
     <<" "<<(known(r.full)?int(*known(r.full)):-1)<<" ";
    if(auto q=known(r.coverage))o<<q->value;
    else if(b && b->coverage)o<<show(*b->coverage);
    else o<<"?";
    o<<" ";
    if(auto y=known(r.height))o<<y->value;
    else if(b && b->height)o<<show(*b->height);
    else o<<"?";
    o<<" ";
    if(auto p=known(r.components)){
        o<<p->owners.size()<<" "<<p->areas.size();
        for(auto& a:p->areas)o<<" "<<a.value;
    }else if(b && b->components){
        o<<(b->owners?int(b->owners->size()):-1)<<" "<<b->components->size();
        for(auto& a:*b->components)o<<" "<<show(a);
    }else o<<"-1 -1";
    CHECK(std::holds_alternative<Unevaluated>(r.restrictions));
    return o.str();
}
static void probe(){
    std::string id;
    while(std::cin>>id){
        int policy,anchored,n;
        double angle,x,z;
        std::cin>>angle>>x>>z>>policy>>anchored>>n;
        Entity e{},child{};e.id="e";child.id="c";child.parent=e.id;
        e.local.position[0]=1e8f;child.local.position[0]=.25f;
        child.local.rotationDegrees[1]=15;child.local.scale={2,2,3};
        Scene scene("s",{e,child});
        Support a{"a", "", "", "test","manual",{},{}};
        if(anchored)a.anchor="c";
        for(int k=0;k<n;++k){
            int m;std::cin>>m;
            Ring points(m);
            for(auto& p:points)std::cin>>p[0]>>p[1]>>p[2];
            if(!k)a.points=points;
            else a.cuts.push_back({std::to_string(k),true,points});
        }
        CHECK(std::cin);
        scene.space.supports={a};
        auto input=prepareCertified(scene,"p",{1,2});
        auto ctx=frame(angle,x,z,policy);
        auto result=generate(ctx,input,stop);
        auto& layer=result.layers.at(0);
        std::cout<<"run "<<id<<" "<<result.status.ready()<<" "<<layer.examined<<" "<<layer.discarded<<" "<<layer.cells.size()<<"\n";
        for(auto& r:layer.cells){
            auto k=r.key.index;
            auto v=inspect(ctx,input.front(),k,stop);
            CHECK(v.key==r.key && fields(v)==fields(r));
            std::cout<<id<<" "<<k.i<<" "<<k.j<<" "<<fields(r)<<"\n";
            for(auto& d:r.diagnostics)std::cerr<<id<<" "<<k.i<<" "<<k.j<<" "<<d.consequence<<"\n";
        }
        for(auto& d:layer.status.diagnostics)std::cerr<<id<<" "<<d.consequence<<"\n";
    }
}
static void relativeFrames(){
    Entity parent{},child{};
    parent.id="parent";child.id="child";child.parent=parent.id;
    parent.local.position[0]=1e8f;
    parent.local.rotationDegrees[1]=11;
    child.local.rotationDegrees[1]=16;
    child.local.scale={2,1,1};
    Scene s("s",{parent,child});
    Support a{"a",child.id,"","test","manual",{{0,0,0},{.375,0,0},{.375,0,1},{0,0,1}},{}};
    s.space.supports={a};
    auto input=prepareCertified(s,"p",{1,2});
    for(double t:{std::nextafter(.75,0.),.75,std::nextafter(.75,1.)}){
        auto c=*resolvePrecise({Settings{1,1e8,0,-27,Policy::Minimum,t}},Declaration::inherited()).context;
        auto r=inspect(c,input.front(),{0,0},stop);
        CHECK(known(r.coverage) && known(r.coverage)->value=="3/4");
        CHECK(r.existence==(t<=.75?Existence::Exists:Existence::Discarded));
        CHECK(known(r.components) && known(r.components)->owners.size()==1);
        Limits l;l.componentBands=0;
        auto partial=inspect(c,input.front(),{0,0},stop,l);
        CHECK(known(partial.coverage) && !known(partial.components));
        CHECK(partial.existence==r.existence);
    }
    a.anchor.clear();
    a.points={{.25,0,.25},{.5,0,.25},{.5,0,.5},{.25,0,.5}};
    s.space.supports={a};
    auto small=prepareCertified(s,"p",{1,2});
    for(double t:{std::nextafter(.0625,0.),.0625,std::nextafter(.0625,1.)}){
        auto c=*resolvePrecise({Settings{1,0,0,13,Policy::Minimum,t}},Declaration::inherited()).context;
        auto r=inspect(c,small.front(),{0,0},stop);
        CHECK(known(r.coverage) && known(r.coverage)->value=="1/16");
        CHECK(r.existence==(t<=.0625?Existence::Exists:Existence::Discarded));
    }
}
static void contracts(){
    relativeFrames();
    Scene s("s",{});
    Support a{"a","","","test","manual",{{-2,0,-2},{2,0,-2},{2,0,2},{-2,0,2}},{}};
    s.space.supports={a};
    auto input=prepareCertified(s,"p",{1,2});
    auto c=frame(-10.1,0,0);
    auto r=generate(c,input,stop);
    CHECK(r.status.ready() && r.layers.at(0).cells.size()==16);
    for(auto& cell:r.layers[0].cells){
        CHECK(cell.bounds && cell.bounds->height && cell.existence==Existence::Exists);
        CHECK(!known(cell.coverage) || !cell.bounds->coverage);
    }
    // A hole touches the lower corner of the rotated cell from outside.
    s.space.supports[0].cuts={{"h",true,{{0,0,0},{-.25,0,-.5},{.25,0,-.5}}}};
    auto touch=prepareCertified(s,"p",{1,2});
    auto edge=inspect(frame(45,0,0,0),touch.front(),{0,0},stop);
    CHECK(known(edge.coverage) && known(edge.coverage)->value=="1");
    CHECK(known(edge.full) && !*known(edge.full) && edge.existence==Existence::Discarded);
    s.space.supports[0].cuts.clear();
    s.space.supports[0].points={{0,0,-2},{2,0,-2},{2,0,2},{0,0,2}};
    auto cut=prepareCertified(s,"p",{1,2});
    for(double t:{std::nextafter(.5,0.),.5,std::nextafter(.5,1.),.75}){
        auto context=*resolvePrecise({Settings{1,0,0,45,Policy::Minimum,t}},Declaration::inherited()).context;
        auto v=inspect(context,cut.front(),{0,0},stop);
        CHECK(known(v.coverage) && known(v.coverage)->value=="1/2");
        CHECK(known(v.components) && known(v.components)->owners.size()==1);
        CHECK(known(v.components)->areas.at(0).value=="1/2");
        CHECK(v.existence==(t<=.5?Existence::Exists:Existence::Discarded));
    }
    auto hole=a;
    for(auto& p:hole.points){p[0]*=2;p[2]*=2;}
    hole.cuts={{"h",true,s.space.supports.front().points}};
    s.space.supports={hole};
    auto excluded=prepareCertified(s,"p",{1,2});
    auto half=inspect(frame(45,0,0,1),excluded.front(),{0,0},stop);
    CHECK(known(half.center) && *known(half.center)==SupportClass::HoleBoundary);
    CHECK(known(half.coverage) && known(half.coverage)->value=="1/2");
    CHECK(known(half.components) && known(half.components)->owners.empty());
    CHECK(half.existence==Existence::Discarded);
    s.space.supports={a};
    auto exact=generate(frame(0,0,0),input,stop);
    CHECK(exact.status.ready() && !exact.layers[0].cells[0].bounds);
    Limits l;l.candidates=1;
    CHECK(!generate(c,input,stop,l).status.ready());
    l=Limits{};l.bits=4;
    CHECK(!generate(c,input,stop,l).status.ready());
    stop=true;
    CHECK(generate(c,input,stop).status.execution==Execution::Cancelled);
    stop=false;
    a.points={{0,0,0},{1,0,0},{1,0,1},{2,0,1},{2,0,0},{3,0,0},
              {3,0,3},{2,0,3},{2,0,std::nextafter(1.,2.)},{1,0,std::nextafter(1.,2.)},{1,0,3},{0,0,3}};
    s.space.supports={a};
    validate(s);
    CHECK(prepareCertified(s,"p",{1,2})[0].ready());
    for(int axis:{0,2})for(int sign:{-1,1}){
        auto ramp=a;
        for(auto& p:ramp.points)p[1]=sign*p[axis];
        s.space.supports={ramp};
        validate(s);
        CHECK(prepareCertified(s,"p",{1,2})[0].ready());
        for(auto& p:ramp.points)p[1]=sign*.5*p[axis];
        s.space.supports={ramp};
        validate(s);
        CHECK(prepareCertified(s,"p",{1,2})[0].ready());
    }
    s.space.supports={a};
    auto rejects=[](const Support& b){
        try{validateShape(b,true);return false;}catch(const std::invalid_argument&){return true;}
    };
    for(double z:{1.,std::nextafter(1.,0.)}){
        a.points[8][2]=a.points[9][2]=z;
        CHECK(rejects(a));
    }
    a.points={{0,0,0},{3,0,0},{3,0,3},{0,0,3}};
    a.cuts={{"h",true,{{0,0,1},{1,0,1},{1,0,2}}}};
    CHECK(rejects(a));
    a.cuts.clear();a.points[2]=a.points[1];CHECK(rejects(a));
    std::cout<<"PASS certified generation, exact route, limits, cancellation, validation\n";
}
#ifdef _WIN32
static PROCESS_MEMORY_COUNTERS memory(){
    PROCESS_MEMORY_COUNTERS p{};
    CHECK(GetProcessMemoryInfo(GetCurrentProcess(),&p,sizeof p));
    return p;
}
static void bench(std::string name,int n,bool extended){
    const double rad=.17453292519943295;
    int w=n==100?10:n==1000?25:n==10000?100:250,h=n/w;
    double co=std::cos(rad),si=std::sin(rad),den=co*co-si*si;
    double a=((w-.6)*co-(h-.6)*si)/den/2,b=((h-.6)*co-(w-.6)*si)/den/2;
    double x=name=="regional"?1e8:0,z=-x;
    double ox=x-co*w/2+si*h/2,oz=z-si*w/2-co*h/2;
    Scene scene("s",{});
    Support f{"a","","","bench","manual",{{x-a,0,z-b},{x+a,0,z-b},{x+a,0,z+b},{x-a,0,z+b}},{}};
    if(name=="complex"||name=="hole"||name=="regional"){
        f.points.insert(f.points.begin()+3,{{x+a/3,0,z+b},{x+a/4,0,z+b/3},
                                           {x-a/4,0,z+b/3},{x-a/3,0,z+b}});
        if(name!="complex")f.cuts.push_back({"h",true,{{x-a/2,0,z-b/2},{x+a/2,0,z-b/2},{x+.1,0,z+.1}}});
    }
    scene.space.supports={f};
    auto c=frame(10,ox,oz);
    auto before=memory();
    auto t=Clock::now();
    auto input=prepareCertified(scene,"p",{1,2});
    auto u=Clock::now();
    Timings m;
    Limits l;l.work=500000000;l.timings=&m;
    if(name=="budget")l.work=1000;
    std::thread th;
    if(name=="cancel")th=std::thread([]{std::this_thread::sleep_for(std::chrono::milliseconds(20));stop=true;});
    auto result=generate(c,input,stop,l);
    auto v=Clock::now();
    if(th.joinable())th.join();
    auto after=memory();
    auto& layer=result.layers.at(0);
    size_t unresolved=0;
    for(auto& r:layer.cells)if(!r.diagnostics.empty()){
        if(!unresolved)std::cerr<<r.diagnostics.front().consequence<<"\n";
        ++unresolved;
    }
    for(auto& d:layer.status.diagnostics)std::cerr<<d.consequence<<"\n";
    std::cout<<name<<","<<n<<","<<layer.examined<<","<<result.status.ready()<<","<<int(result.status.execution)
             <<","<<unresolved<<","<<std::chrono::duration<double,std::milli>(u-t).count()
             <<","<<std::chrono::duration<double,std::milli>(v-u).count()
             <<","<<m.envelope<<","<<m.overlay<<","<<m.center<<","<<m.verificationAndComponents<<","<<m.plane
             <<","<<result.peakBits<<","<<result.workUsed<<","<<result.retainedEstimate
             <<","<<before.WorkingSetSize<<","<<after.WorkingSetSize<<","<<after.PeakWorkingSetSize;
    if(extended){
        result=Generation{};
        auto released=memory();
        std::cout<<","<<before.PagefileUsage<<","<<after.PagefileUsage<<","<<after.PeakPagefileUsage
                 <<","<<released.PagefileUsage<<","<<released.WorkingSetSize;
    }
    std::cout<<"\n";
}
#endif
int main(int argc,char** argv){
    if(argc==1)contracts();
    else if(argc==2)probe();
#ifdef _WIN32
    else bench(argv[1],std::stoi(argv[2]),argc==4);
#endif
}
