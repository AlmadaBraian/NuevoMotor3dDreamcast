#include <CGAL/Exact_predicates_exact_constructions_kernel.h>
#include <CGAL/Polygon_set_2.h>
#include <chrono>
#include <iostream>
#include <vector>
#include <windows.h>
#include <psapi.h>
using K=CGAL::Exact_predicates_exact_constructions_kernel;
using Ring=CGAL::Polygon_2<K>;
using Set=CGAL::Polygon_set_2<K>;
using Group=std::vector<Ring>;
using Clock=std::chrono::steady_clock;

Group read(){
    Group g;
    int n;
    std::cin>>n;
    while(n--){
        Ring r;
        int m;
        std::cin>>m;
        while(m--){
            double x,y;
            std::cin>>x>>y;
            if(!std::isfinite(x)||!std::isfinite(y)) throw std::runtime_error("range");
            r.push_back({x,y});
        }
        if(r.size()<3 || !r.is_simple() || r.area()==0) throw std::runtime_error("ring");
        if(r.is_clockwise_oriented()) r.reverse_orientation();
        g.push_back(r);
    }
    return g;
}
Set combine(const Group& g){
    Set s;
    for(auto& r:g) s.join(r);
    return s;
}
void emit(const Ring& r){
    std::cout<<" "<<r.size();
    for(auto& p:r) std::cout<<" "<<CGAL::exact(p.x())<<" "<<CGAL::exact(p.y());
}
void report(const Set& s){
    std::vector<Set::Polygon_with_holes_2> polys;
    s.polygons_with_holes(std::back_inserter(polys));
    std::cout<<" "<<polys.size();
    for(auto& p:polys){
        emit(p.outer_boundary());
        std::cout<<" "<<p.number_of_holes();
        for(auto& h:p.holes()) emit(h);
    }
}
int main(){
    std::cin.exceptions(std::ios::badbit);
    Ring cell;
    for(auto p:{K::Point_2(0,0),K::Point_2(1,0),K::Point_2(1,1),K::Point_2(0,1)})
        cell.push_back(p);
    std::string id;
    while(std::cin>>id){
        auto s=read(),h=read(),e=read();
        double x,y;
        if(!(std::cin>>x>>y)) return 2;
        K::Point_2 center(x,y);
        auto t=Clock::now();
        Set p=combine(s), holes=combine(h), u=combine(e);
        std::cout<<id<<" "<<int(p.oriented_side(center))<<" "<<int(holes.oriented_side(center))
                 <<" "<<int(u.oriented_side(center));
        p.difference(holes);
        p.intersection(cell);
        Set r=p;
        r.intersection(u);
        report(p);
        report(r);
        auto us=std::chrono::duration<double,std::micro>(Clock::now()-t).count();
        PROCESS_MEMORY_COUNTERS mem{};
        if(!GetProcessMemoryInfo(GetCurrentProcess(),&mem,sizeof(mem))) return 3;
        std::cout<<" "<<us<<" "<<mem.PeakWorkingSetSize<<"\n";
    }
}
