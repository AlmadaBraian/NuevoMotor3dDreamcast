// Include the functions before main from the pinned historical source, see trace.py.
#include "adapter.inc"
static void show(const std::string& key,const std::string& phase,const Multi& x) {
    std::cout<<key<<" "<<phase<<" "<<x.size()<<" "<<bg::area(x)<<"\n";
}
int main(int argc,char** argv) {
    if(argc!=2) return 2;
    const double scale=std::stod(argv[1]);
    const Rings Q{{{0,0},{1,0},{1,1},{0,1}}};
    std::cout<<std::setprecision(17);
    std::string id;
    while(std::cin>>id) {
        auto s=readRings(),h=readRings(),e=readRings();
        if(scale==1) {
            Multi cell=boostUnion(Q),a,b,c,u,r;
            Rings prefix;
            for(auto& ring:s) {
                prefix.push_back(ring);
                a=boostUnion(prefix);
                show(id,"U"+std::to_string(prefix.size()),a);
            }
            bg::intersection(a,cell,b);
            show(id,"intersection",b);
            if(h.empty()) c=b; else bg::difference(b,boostUnion(h),c);
            show(id,"after_holes",c);
            if(!e.empty()) {
                u=boostUnion(e);
                show(id,"exclusion_union",u);
                bg::intersection(c,u,r);
                show(id,"restriction",r);
            }
        } else {
            auto rule=cl::FillRule::NonZero;
            auto emitArea=[&](std::string stage,const cl::Paths64& rings) {
                std::cout<<id<<" "<<stage<<" "<<rings.size()<<" "<<signedArea(rings)/(scale*scale)<<"\n";
            };
            auto a=clipUnion(clipPaths(s,scale));
            emitArea("union",a);
            auto b=cl::Intersect(a,clipPaths(Q,scale),rule);
            emitArea("intersection",b);
            auto c=h.empty()?b:cl::Difference(b,clipUnion(clipPaths(h,scale)),rule);
            emitArea("after_holes",c);
            if(!e.empty()) {
                auto u=clipUnion(clipPaths(e,scale));
                emitArea("exclusion_union",u);
                emitArea("restriction",cl::Intersect(c,u,rule));
            }
        }
    }
}
