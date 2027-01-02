// Independent driver for V. No geometry implementation or fallback here.
#include "grid/Generation.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
using namespace en;
using namespace en::grid;
static std::atomic_bool stop{false};

static Ring readRing() {
    unsigned n;
    std::cin>>n;
    Ring r(n);
    for(auto& v:r) std::cin>>v[0]>>v[1]>>v[2];
    return r;
}
static PathXZ projectRing(const Ring& r) {
    PathXZ p;
    for(auto v:r) p.push_back({v[0],v[2]});
    return p;
}
static std::string val(const Property<Fraction>& f) {
    return known(f)?known(f)->value:"-";
}
static void write(const CellEvidence& r) {
    std::cout<<int(r.existence)<<" "<<val(r.coverage)<<" "<<val(r.area)<<" "
             <<val(r.height)<<" "<<(known(r.center)?int(*known(r.center)):-1)<<" "
             <<(known(r.full)?int(*known(r.full)):-1)<<" ";
    if(auto p=known(r.supported)) std::cout<<p->x.value<<" "<<p->y.value<<" "<<p->z.value;
    else std::cout<<"- - -";
    if(auto p=known(r.components)) {
        std::cout<<" "<<p->owners.size()<<" "<<(p->uniqueArea?p->uniqueArea->value:"-")<<" ";
        if(p->areas.empty()) std::cout<<"empty";
        for(std::size_t i=0;i<p->areas.size();++i)
            std::cout<<(i?";":"")<<p->areas[i].value;
    } else std::cout<<" - - -";
    std::cout<<" "<<std::holds_alternative<Unevaluated>(r.restrictions)<<" "<<r.diagnostics.size();
}
static void probe(std::string id) {
    int policy,ncuts;
    double x,z,side,angle,threshold,slopeX,slopeZ,y;
    Index k{};
    std::cin>>x>>z>>side>>angle>>k.i>>k.j>>policy>>threshold>>slopeX>>slopeZ>>y;
    auto settings=Settings{side,x,z,angle,Policy(policy),threshold};
    auto cfg=resolvePrecise({settings},Declaration::inherited());
    if(!cfg.context) throw std::runtime_error(id+" context");
    auto c=*cfg.context;
    Support a{"base","","","test","manual",readRing(),{}};
    Footprint shape{{projectRing(a.points)},{},Plane{{0,y,0},{-slopeX,1,-slopeZ}}};
    std::cin>>ncuts;
    for(int t=0;t<ncuts;++t) {
        bool hole;
        std::cin>>hole;
        a.cuts.push_back({"cut"+std::to_string(t),hole,readRing()});
        if(hole) shape.holes.push_back(projectRing(a.cuts.back().points));
    }
    if(!std::cin) throw std::runtime_error(id+" bad input");
    std::cout<<id<<" planar ";
    write(evaluateCell({{"p","s","base"},k,c},shape,stop));
    std::cout<<"\n";
    Entity parent{},child{};
    parent.id="parent"; child.id="child"; child.parent=parent.id;
    if(id=="anchored" || id=="tilted") {
        a.anchor=child.id;
        parent.local.position[0]=1e8f;
        child.local.position[0]=.25f;
        child.local.scale={2,2,3};
        if(id=="tilted") child.local.rotationDegrees[1]=15;
    }
    Scene scene("s",{parent,child});
    scene.space.supports={a};
    if(id=="stack" || id=="partial") {
        auto upper=a; upper.id="upper";
        for(auto& v:upper.points) v[1]+=5;
        if(id=="partial") upper.points[1]=upper.points.front();
        scene.space.supports.insert(scene.space.supports.begin(),upper);
    }
    auto snapshot=prepare(scene,"p",{12,34});
    Limits l;
    l.candidates=2000;
    if(id=="bands") l.componentBands=0;
    if(id=="budget") l.candidates=1;
    stop=id=="cancel";
    auto result=generate(c,snapshot,stop,l);
    std::cout<<id<<" run "<<result.status.ready()<<" "<<int(result.status.execution)
             <<" "<<int(result.status.completeness)<<" "<<result.layers.size()<<"\n";
    for(auto& layer:result.layers) {
        auto p=std::find_if(snapshot.begin(),snapshot.end(),[&](const auto& b){
            return b.owner.surface==layer.owner.surface;
        });
        std::cout<<id<<" "<<layer.owner.surface<<" ";
        write(inspect(c,*p,k,stop,l));
        std::cout<<" "<<int(p->issue)<<" "<<layer.status.ready()<<" "<<layer.examined
                 <<" "<<layer.discarded<<" "<<layer.cells.size()<<" "<<p->exclusions.size();
        for(auto& cell:layer.cells) {
            if(cell.key.owner.surface!=layer.owner.surface || cell.key.owner.scene!="s" ||
               cell.key.owner.project!="p" || !(cell.key.context==c)) throw std::runtime_error("key");
            std::cout<<" "<<cell.key.index.i<<":"<<cell.key.index.j<<":"<<int(cell.existence)
                     <<":"<<val(cell.coverage)<<":"<<val(cell.height);
        }
        std::cout<<"\n";
        for(auto& d:layer.status.diagnostics)
            std::cerr<<id<<" "<<layer.owner.surface<<" "<<int(d.cause)<<" "<<d.consequence<<"\n";
    }
    stop=false;
}
int main() {
    std::string id;
    while(std::cin>>id) probe(id);
}
