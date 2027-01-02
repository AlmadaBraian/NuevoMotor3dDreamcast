// Reuse only the historical experimental adapter, never link the editor.
#define main unused_historical_main
#include "../7D3a_geometry/ampliacion/component_probe.cpp"
#undef main
#include <cstdlib>
static int pointClass(const Ring& r,Point q,double scale) {
    if (scale==1) {
        auto p=boostPolygon(r);
        P x(q.first,q.second);
        return bg::within(x,p)?1:bg::covered_by(x,p)?0:-1;
    }
    auto path=clipPath(r,scale);
    const auto x=clipPath({q},scale).front();
    const auto cls=cl::PointInPolygon(x,path);
    return cls==cl::PointInPolygonResult::IsInside?1:cls==cl::PointInPolygonResult::IsOn?0:-1;
}
static PROCESS_MEMORY_COUNTERS memory() {
    PROCESS_MEMORY_COUNTERS m{};
    if(!GetProcessMemoryInfo(GetCurrentProcess(),&m,sizeof(m))) throw std::runtime_error("memory");
    return m;
}
struct Row {double area; int cls; int pieces;};
int main(int argc,char** argv) {
    if(argc<3) return 2;
    const double scale=std::stod(argv[2]);
    std::cout<<std::setprecision(17);
    if(std::string(argv[1])=="class") {
        std::string id;
        Point q;
        while(std::cin>>id>>q.first>>q.second) {
            auto r=readRing();
            try {
                auto cls=pointClass(r,q,scale);
                std::cout<<id<<" "<<cls<<"\n";
            } catch(const std::exception& e) { std::cout<<id<<" blocked "<<e.what()<<"\n"; }
        }
        return 0;
    }
    if(argc!=6) return 2;
    int n=std::stoi(argv[3]),cancel=std::stoi(argv[4]),budget=std::stoi(argv[5]);
    if(n<=0||n>1000000||budget<0) return 3;
    auto start=Clock::now();
    const auto before=memory();
    std::vector<Row> rows;
    rows.reserve(std::min(n,budget));
    const Input rectangle{"R",{{{-.5,0},{.75,0},{.75,1},{-.5,1}}},{},{}};
    const Input fragments{"F",{{{0,0},{.5,0},{.5,1},{0,1}},{{.5,0},{1,0},{1,1},{.5,1}}},
        {{{.25,.25},{.375,.25},{.375,.375},{.25,.375}}},{}};
    double prep=0,boolean=0,extract=0,classification=0,check=0,fallback=0,sum=0;
    auto init=Clock::now();
    std::string state="complete";
    int failures=0;
    for(int i=0;i<n;++i) {
        if(i==cancel) {state="cancelled";break;}
        if(i>=budget) {state="resources";break;}
        auto& in=(i%2)?rectangle:fragments;
        auto r=scale==1?boostMethod(in):clipper(in,scale);
        prep+=r.prepare_us; boolean+=r.boolean_us; extract+=r.components_us;
        auto now=Clock::now();
        int cls=pointClass(in.support.front(),{.25,.5},scale);
        auto end=Clock::now();
        classification+=micros(now,end);
        bool valid=r.area==((i%2)?.75:.984375) && r.components.size()==1 && cls==1;
        failures+=!valid;
        rows.push_back({r.area,cls,int(r.components.size())});
        auto verified=Clock::now();
        check+=micros(end,verified);
        if(i%2) {
            auto& a=in.support[0];
            auto width=std::max(0.,std::min(1.,a[1].first)-std::max(0.,a[0].first));
            auto height=std::max(0.,std::min(1.,a[2].second)-std::max(0.,a[0].second));
            sum+=width*height;
        }
        fallback+=micros(verified,Clock::now());
    }
    auto last=memory();
    double checksum=sum;
    for(auto r:rows) checksum+=r.area+r.cls+r.pieces;
    std::cout<<state<<" "<<rows.size()<<" "<<failures<<" "<<micros(start,init)<<" "
             <<prep<<" "<<boolean<<" "<<extract<<" "<<classification<<" "<<check<<" "
             <<fallback<<" "<<micros(start,Clock::now())<<" "<<rows.capacity()*sizeof(Row)<<" "
             <<before.WorkingSetSize<<" "<<last.WorkingSetSize<<" "<<last.PeakWorkingSetSize<<" "<<checksum<<"\n";
}
