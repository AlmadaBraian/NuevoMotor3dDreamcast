#include "grid/detail/Certificate.h"
#include <iostream>
using namespace en::grid::detail;
int main() {
    std::atomic_bool stop{false};
    Guard g{stop,100000,4096};
    R half=R(1)/2;
    Loop left{{0,0},{half,0},{half,1},{0,1}};
    Loop right{{half,0},{1,0},{1,1},{half,1}};
    for(const Faces& bad:std::vector<Faces>{{},{{right,{}}},{{left,{}},{left,{}}}}) {
        try { verify({left},{},bad,g,100); return 1; }
        catch(const Mismatch&) {}
    }
    auto result=verify({left,right},{},{{left,{}},{right,{}}},g,100);
    if(result.parts!=std::vector<R>{1} || result.shell!=1) return 2;
    std::cout<<"PASS missing, shifted equal area, duplicate, seam\n";
}
