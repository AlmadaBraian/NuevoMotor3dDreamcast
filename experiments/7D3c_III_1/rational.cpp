#define NOMINMAX
#include <boost/geometry.hpp>
#include <boost/multiprecision/cpp_int.hpp>
#include <chrono>
#include <iostream>
#include <windows.h>
#include <psapi.h>
namespace bg=boost::geometry;
using Num=boost::multiprecision::cpp_rational;
using Point=bg::model::d2::point_xy<Num>;
using Poly=bg::model::polygon<Point>;
using Set=bg::model::multi_polygon<Poly>;
using Clock=std::chrono::steady_clock;
Set read(){
    Set s;
    int n;
    std::cin>>n;
    while(n--){
        Poly r;
        int m;
        std::cin>>m;
        while(m--){
            double x,y;
            std::cin>>x>>y;
            r.outer().emplace_back(x,y);
        }
        bg::correct(r);
        if(!bg::is_valid(r)) throw std::runtime_error("invalid ring");
        s.push_back(r);
    }
    return s;
}
Set combine(const Set& input){
    Set s;
    for(auto& p:input){
        if(s.empty()) s.push_back(p);
        else{
            Set t;
            bg::union_(s,p,t);
            s.swap(t);
        }
    }
    return s;
}
void emit(const Poly::ring_type& r){
    std::cout<<" "<<r.size()-1;
    for(size_t i=1;i<r.size();++i) std::cout<<" "<<r[i].x()<<" "<<r[i].y();
}
void report(const Set& s){
    std::cout<<" "<<s.size();
    for(auto& p:s){
        emit(p.outer());
        std::cout<<" "<<p.inners().size();
        for(auto& h:p.inners()) emit(h);
    }
}
int main(){
    Poly cell;
    cell.outer()={{0,0},{0,1},{1,1},{1,0},{0,0}};
    std::string id;
    while(std::cin>>id){
        auto s=read(),h=read(),e=read();
        double x,y;
        if(!(std::cin>>x>>y)) return 2;
        Point center(x,y);
        auto t=Clock::now();
        auto a=combine(s),b=combine(h),u=combine(e);
        std::cout<<id;
        for(auto group:{&a,&b,&u})
            std::cout<<" "<<(bg::within(center,*group)?1:bg::covered_by(center,*group)?0:-1);
        Set d,p,r;
        bg::difference(a,b,d);
        bg::intersection(d,cell,p);
        bg::intersection(p,u,r);
        report(p);
        report(r);
        auto us=std::chrono::duration<double,std::micro>(Clock::now()-t).count();
        PROCESS_MEMORY_COUNTERS mem{};
        if(!GetProcessMemoryInfo(GetCurrentProcess(),&mem,sizeof(mem))) return 3;
        std::cout<<" "<<us<<" "<<mem.PeakWorkingSetSize<<"\n";
    }
}
