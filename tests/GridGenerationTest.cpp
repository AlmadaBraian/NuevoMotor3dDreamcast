#include "grid/Generation.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <limits>
using namespace en;
using namespace en::grid;
#define REQUIRE(...) do { if(!(__VA_ARGS__)) throw std::runtime_error(#__VA_ARGS__); } while(false)

static std::atomic_bool stopped{false};
static Context frame(Policy rule=Policy::Minimum,double minimum=.75,double angle=0,
                     double origin=0,double side=1) {
    return resolvePrecise({Settings{side,origin,0,angle,rule,minimum}},
                          Declaration::inherited()).context.value();
}
static PathXZ box(long double x=0,long double y=0,long double u=1,long double v=1) {
    return {{x,y},{u,y},{u,v},{x,v}};
}
static CellEvidence cell(std::vector<PathXZ> fragments,std::vector<PathXZ> holes={},
                         Context ctx=frame(),Limits l={}) {
    return evaluateCell({{"project","scene","surface"},{0,0},ctx},
                        {fragments,holes,Plane{{0,1,0},{-1,1,0}}},stopped,l);
}
template<class T> static const T& getKnown(const Property<T>& p) {
    REQUIRE(known(p));
    return *known(p);
}
static void geometry() {
    auto whole=cell({box()});
    REQUIRE(getKnown(whole.full) && getKnown(whole.supported).y.value=="3/2");
    REQUIRE(std::holds_alternative<Unevaluated>(whole.restrictions));
    for(auto cut:{box(1,.25,1.5,.75),box(1,1,1.5,1.5)}) {
        auto r=cell({box(-1,-1,2,2)},{cut},frame(Policy::Full));
        REQUIRE(getKnown(r.coverage).value=="1" && !getKnown(r.full));
        REQUIRE(r.existence==Existence::Discarded);
    }
    for(auto p:{box(1,0,2,1),box(1,1,2,2)}) {
        auto r=cell({p},{},frame(Policy::Minimum,0));
        REQUIRE(getKnown(r.area).value=="0" && r.existence==Existence::Discarded);
    }
    REQUIRE(cell({box(0,0,.75,1)}).existence==Existence::Exists);
    REQUIRE(cell({box(0,0,std::nextafter(.75,0.),1)}).existence==Existence::Discarded);
    for(auto hole:{box(.5,.25,.75,.75),box(.5,.5,.75,.75),box(.375,.375,.625,.625)}) {
        auto r=cell({box()},{hole});
        REQUIRE(r.existence==Existence::Exists && known(r.height) && !known(r.supported));
        REQUIRE(getKnown(r.center)==(hole[0][0]==.5?SupportClass::HoleBoundary:SupportClass::Hole));
        REQUIRE(cell({box()},{hole},frame(Policy::Center)).existence==Existence::Discarded);
    }
    auto a=box(0,0,.5,.5), b=box(.5,.5,1,1);
    auto pinch=cell({a,b},{},frame(Policy::Center));
    auto& parts=getKnown(pinch.components);
    REQUIRE(pinch.existence==Existence::Exists && getKnown(pinch.center)==SupportClass::OuterBoundary);
    REQUIRE(parts.owners.size()==2 && !parts.uniqueArea && parts.areas.size()==2);
    auto seam=cell({{{0,0},{1,0},{1,1}},{{0,0},{1,1},{0,1}}});
    REQUIRE(getKnown(seam.components).areas.size()==1 && getKnown(seam.center)==SupportClass::Interior);
    auto corridor=cell({box(0,0,.4,1),box(.6,0,1,1),box(.4,.5,.6,std::nextafter(.5,1.))});
    REQUIRE(getKnown(corridor.components).areas.size()==1);
    auto gap=cell({box(0,0,.5-0x1p-40,1),box(.5+0x1p-40,0,1)});
    REQUIRE(getKnown(gap.components).areas.size()==2);
    auto notch=cell({{{0,-1},{1,-1},{1,1},{.75,1},{.5,0},{.25,1},{0,1}}});
    REQUIRE(getKnown(notch.components).areas.size()==2);
    for(auto& p:getKnown(notch.components).areas) REQUIRE(p.value=="3/8");
    Limits l;
    l.componentBands=0;
    auto partial=cell({box()},{},frame(),l);
    REQUIRE(!known(partial.components) && getKnown(partial.area).value=="1");
    REQUIRE(partial.existence==Existence::Exists && !partial.diagnostics.empty());
    auto bad=cell({{{0,0},{1,1},{0,1},{1,0}}});
    REQUIRE(!known(bad.area) && bad.existence==Existence::Indeterminate);
    auto shifted=cell({box(0,0,2,1)},{},frame(Policy::Full,0,0,.1));
    REQUIRE(getKnown(shifted.supported).x.value=="21617278211378381/36028797018963968");
    auto big=cell({box(0x1p51L,0,0x1p51L+1,1)},{},frame(Policy::Full,0,0,0x1p51,.75));
    REQUIRE(getKnown(big.supported).x.value=="18014398509481987/8");
}
static void generation() {
    Scene scene("s",{});
    Support a{"a","","","ramp","manual",{{-1,-1,0},{1,1,0},{1,1,1},{-1,-1,1}},
              {{"cut",false,{{.1,.1,.2},{.4,.4,.2},{.4,.4,.6},{.1,.1,.6}}}}};
    auto b=a;
    b.id="b"; b.cuts.clear();
    for(auto& p:b.points) p[1]+=4;
    scene.space.supports={b,a};
    auto shapes=prepare(scene,"p",{1,2});
    REQUIRE(shapes[0].ready() && shapes[1].ready());
    for(double d:{0.,90.,-90.,180.}) {
        auto r=generate(frame(Policy::Full,0,d),shapes,stopped);
        REQUIRE(r.status.completeness==Completeness::Complete && r.layers.size()==2);
        REQUIRE(r.status.currency==Currency::Current && r.status.ready());
        REQUIRE(r.layers[0].owner.surface=="a");
        for(auto& layer:r.layers) {
            REQUIRE(layer.status.currency==Currency::Current && layer.status.ready());
            REQUIRE(layer.revisions==Revisions{1,2});
            REQUIRE(layer.cells.size()==2 && layer.cells[0].key.index<layer.cells[1].key.index);
            REQUIRE(getKnown(layer.cells[0].coverage).value=="1");
        }
        if(!d) {
            REQUIRE(r.layers[0].cells[0].key.index==Index{-1,0});
            REQUIRE(getKnown(r.layers[0].cells[0].height).value=="-1/2");
            REQUIRE(getKnown(r.layers[1].cells[0].height).value=="7/2");
            REQUIRE(!(r.layers[0].cells[0].key==r.layers[1].cells[0].key));
        }
    }
    auto blocked=generate(frame(Policy::Full,0,45),shapes,stopped);
    REQUIRE(blocked.status.completeness==Completeness::Partial && blocked.layers[0].cells.empty());
    REQUIRE(!blocked.status.ready() && blocked.status.currency!=Currency::Current);
    REQUIRE(!blocked.layers[0].status.ready() && blocked.layers[0].status.currency!=Currency::Current);
    for(bool upper:{true,false}) {
        Scene edge("edge",{});
        double x=upper?-.5:0.;
        edge.space.supports={{"edge","","","limit","manual",
            {{x,0,0},{x+.5,0,0},{x+.5,0,1},{x,0,1}}, {}}};
        auto input=prepare(edge,"p",{1,1});
        auto boundary=generate(frame(Policy::Minimum,0,0,upper?-0x1p63:0x1p63),input,stopped);
        REQUIRE(boundary.status.completeness==Completeness::Complete);
        REQUIRE(boundary.layers[0].cells.size()==1);
        REQUIRE(boundary.layers[0].cells[0].key.index.i==(upper?INT64_MAX:INT64_MIN));
    }
    auto withHole=scene.space.supports[0];
    withHole.cuts={{"hole",true,{{-.75,3.25,.25},{-.25,3.75,.25},
                                {-.25,3.75,.75},{-.75,3.25,.75}}}};
    Scene cutScene("s",{});
    cutScene.space.supports={withHole};
    auto cutInput=prepare(cutScene,"p",{1,2});
    auto sparse=generate(frame(Policy::Full),cutInput,stopped);
    REQUIRE(sparse.status.completeness==Completeness::Complete);
    REQUIRE(sparse.layers[0].discarded==1 && sparse.layers[0].cells.size()==1);
    auto discarded=inspect(frame(Policy::Full),cutInput[0],{-1,0},stopped);
    REQUIRE(getKnown(discarded.coverage).value=="3/4" && !known(discarded.supported));
    Limits l;
    l.candidates=1;
    REQUIRE(generate(frame(),shapes,stopped,l).status.completeness==Completeness::Partial);
    l=Limits{}; l.bits=2;
    REQUIRE(!known(cell({box(0,0,.1,1)},{},frame(),l).area));
    l=Limits{}; l.work=0;
    REQUIRE(generate(frame(),shapes,stopped,l).status.completeness!=Completeness::Complete);
    l=Limits{}; l.bytes=0;
    REQUIRE(generate(frame(),shapes,stopped,l).status.completeness!=Completeness::Complete);
    REQUIRE(generate(frame(Policy::Full,0,0,1e30),shapes,stopped).status.completeness==Completeness::Partial);
    auto outside=inspect(frame(),shapes[0],{INT64_MAX,INT64_MIN},stopped);
    REQUIRE(outside.existence==Existence::Discarded);
    shapes[0].issue=Issue::InheritedLoss;
    auto r=generate(frame(),shapes,stopped);
    REQUIRE(r.status.completeness==Completeness::Partial && r.layers.front().cells.size()==2);
    REQUIRE(!r.status.ready() && r.status.currency!=Currency::Current);
    REQUIRE(r.layers.front().status.ready() && !r.layers.back().status.ready());
    REQUIRE(r.layers.back().status.currency!=Currency::Current);
    auto empty=generate(frame(),{},stopped);
    REQUIRE(empty.status.ready() && empty.layers.empty());
    stopped=true;
    auto cancelled=generate(frame(),shapes,stopped);
    REQUIRE(cancelled.status.execution==Execution::Cancelled);
    REQUIRE(!cancelled.status.ready() && cancelled.status.currency!=Currency::Current);
    stopped=false;
}
static std::vector<PathXZ> readPaths() {
    std::size_t n,m;
    std::cin>>n;
    std::vector<PathXZ> paths(n);
    for(auto& path:paths) {
        std::cin>>m;
        while(m--) {
            double x,y;
            std::cin>>x>>y;
            path.push_back({x,y});
        }
    }
    return paths;
}
int main(int argc,char**) {
    try {
        if(argc==1) {
            geometry(); generation();
            std::cout<<"PASS geometry and generation\n";
        } else {
            std::string id;
            while(std::cin>>id) {
                auto s=readPaths(),h=readPaths();
                auto r=cell(s,h);
                std::cout<<id<<" ";
                if(!known(r.components)) {std::cout<<"blocked\n"; continue;}
                auto& c=*known(r.components);
                std::cout<<getKnown(r.area).value<<" "<<int(getKnown(r.center))<<" "
                         <<getKnown(r.full)<<" "<<c.owners.size()<<" "
                         <<(c.uniqueArea?c.uniqueArea->value:"-");
                for(auto& p:c.areas) std::cout<<" "<<p.value;
                std::cout<<"\n";
            }
        }
    } catch(const std::exception& e) {std::cerr<<e.what()<<"\n"; return 1;}
}
