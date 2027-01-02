#include "scene/Spatial.h"
#include <iostream>
#include <stdexcept>
using namespace en;
#define EXPECT(x) if(!(x))throw std::runtime_error(#x)
template<class F> void reject(F f){try{f();}catch(const std::exception&){return;}throw std::runtime_error("accepted");}
int main(){
    Scene s("scene",{});
    Support v{"a","","","Plano","manual",{{0,0,0},{4,0,0},{4,0,4},{2,0,3},{0,0,4}},{}};
    v.cuts={{"h",true,{{1,0,1},{2,0,1},{1,0,2}}},{"e",false,{{3,0,1},{3.5,0,1},{3,0,2}}}};
    for(double y:{-3.,0.,7.}){
        auto a=v;a.id=std::to_string(y);
        for(auto& p:a.points)p[1]=y;
        for(auto& c:a.cuts){c.id+=a.id;for(auto& p:c.points)p[1]=y;}
        s.space.supports.push_back(a);
    }
    validate(s);
    SupportRef ref{"p","scene",s.space.supports.front().id};
    EXPECT(resolve(s,"p",ref).points.front()[1]==-3);
    reject([&]{resolve(s,"q",ref);});
    auto& cuts=s.space.supports[0].cuts;
    EXPECT(resolve(s,"p",HoleRef{ref,cuts[0].id}).hole);
    EXPECT(!resolve(s,"p",ExclusionRef{ref,cuts[1].id}).hole);
    reject([&]{resolve(s,"p",ExclusionRef{ref,cuts[0].id});});
    s.space.floors.push_back({"f","Nivel",0,{}});
    EXPECT(resolve(s,"p",LevelRef{"p","scene","f"}).name=="Nivel");
    EXPECT(equivalent({},{0,0,0.5e-7}));
    EXPECT(!equivalent({},{0,0,2e-7}));
    auto bad=v;bad.cuts[0].points[0][0]=-1;
    reject([&]{validateShape(bad,true);});
    v.cuts.clear();
    std::swap(v.points[1],v.points[2]);
    reject([&]{validateShape(v,true);});
    auto probe=[&](Ring r,bool ok){v.points=r;if(ok)validateShape(v,true);else reject([&]{validateShape(v,true);});};
    for(double t:{.5,2.}){
        probe({{0,0,0},{t*1e-6,0,0},{0,0,1}},t>1);
        probe({{0,0,0},{1e-5,0,0},{0,0,t*2e-5}},t>1);
        probe({{0,0,0},{1,0,0},{0,1,t*1e-6}},t>1);
        probe({{0,0,0},{1,0,0},{1,t*2e-7,1},{0,0,1}},t<1);
        probe({{0,0,0},{2,0,0},{2,0,2},{1,0,t*1e-8},{0,0,2}},t>1);
    }
    Entity parent{},child{};
    parent.id="parent";child.id="child";child.parent=parent.id;
    parent.local.scale={2,3,4};parent.local.rotationDegrees={12,23,4};
    child.local.position={1,2,3};child.instance.id="instance";
    child.instance.offset.position={0,5,0};
    Scene tree("t",{parent,child});
    auto src=s.space.supports[0];
    auto local=attached(tree,src,"child");
    auto again=attached(tree,local,"parent");
    auto back=attached(tree,again,"");
    EXPECT(back.id==src.id);
    for(size_t i=0;i<src.points.size();i++)for(int j=0;j<3;j++){
        auto delta=back.points[i][j]-src.points[i][j];
        EXPECT(delta<1e-7&&delta> -1e-7);
    }
    auto pt=mapped(tree.modelMatrix("child"),{0,0,0});
    auto once=mapped(tree.worldMatrix("child"),{0,5,0});
    EXPECT(std::abs(pt[1]-once[1])<1e-5);
    for(float scale:{0.f,-1.f}){
        parent.local.scale={scale,scale,1};
        Scene invalid("t",{parent,child});
        reject([&]{attached(invalid,src,"child");});
    }
    std::cout<<"PASS shape, layers, cuts, references, 10 boundary cases\n";
}
