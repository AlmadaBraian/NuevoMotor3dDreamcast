#include "grid/Preparation.h"
#include <cmath>
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>

using namespace en;
using namespace en::grid;
#define CHECK(...) do { if (!(__VA_ARGS__)) throw std::runtime_error(#__VA_ARGS__); } while(false)

static Context frame(double d=0,double x=0,double s=1) {
    return resolvePrecise({Settings{s,x,0,d,Policy::Center,{}}},Declaration::inherited()).context.value();
}

static void coordinates() {
    for (double x:{0.,.1,.25,.5,1.1,10.1}) for (int k=-10;k<10;++k) {
        Nominal n{frame(0,x),{k,0}};
        auto delta=n.localOffsets().value();
        CHECK(delta.x==k+.5 && delta.z==.5 && n.frame.origin().x==x);
        std::cout<<"center "<<n.frame.origin().x<<" "<<k<<" "<<delta.x<<" "<<delta.z<<"\n";
    }
    auto tiny=std::numeric_limits<double>::denorm_min();
    auto huge=std::numeric_limits<double>::max();
    CHECK(verifiedIndex(frame(0,-huge,huge),{huge,0}).i.value==2);
    CHECK(verifiedIndex(frame(0,0,tiny),{-tiny,tiny}).i.value==-1);
    CHECK(verifiedIndex(frame(0,0,tiny),{huge,0}).i.issue==Issue::UnsafeConversion);
    CHECK(verifiedIndex(frame(0,0,huge),{-tiny,0}).i.value==-1);
    CHECK(verifiedIndex(frame(0,1),{0x1p63,0}).i.value==INT64_MAX);
    auto near=std::nextafter(-1.,0.);
    for (double d:{-.1,-10.1,0.,90.,180.,270.,360.,-90.,-360.,-1.,near,359.})
        std::cout<<"angle "<<d<<" "<<frame(d).signedDegrees()<<"\n";
    CellKey key{{"p","s","f"},{-2,1},frame(-1)};
    CHECK(key==CellKey{key.owner,key.index,frame(359)});
    CHECK(!(key==CellKey{key.owner,key.index,frame(near)}));
    CHECK(frame(-1).angleBefore(frame(near)) && frame(0).angleBefore(frame(-.1)));
    CHECK(frame(-1)==resolve({Settings{1,0,0,359,Policy::Center,{}}},Declaration::inherited()).context.value());
    CHECK(frame(-1e-20).signedDegrees()==-1e-20);
    CHECK(frame(-180)==frame(540) && frame(-.25)==frame(359.75));
    CHECK(!(frame(-std::numeric_limits<double>::denorm_min())==frame(0)));
    CHECK(frame(std::numeric_limits<double>::max())==frame(128));
    CHECK(frame(-.1).signedDegrees()==-.1 && frame(-10.1).signedDegrees()==-10.1);
    CHECK(verifiedIndex(frame(0,0x1p-54),{1,0}).i.value==0);
    CHECK(Nominal{frame(0,0x1p51,.75),{0,0}}.localOffsets()->x==.375);
    CHECK(!Nominal{frame(),{INT64_MIN,INT64_MAX}}.localOffsets());
    CHECK(display({frame(-.1,.1),{-1,2}}).has_value());
    CHECK(verifiedIndex(frame(0,1),{0x1p63,-0x1p63}).i.value==INT64_MAX);
    CHECK(verifiedIndex(frame(),{-0x1p63,0x1p63}).i.value==INT64_MIN);
    CHECK(verifiedIndex(frame(0,1),{-0x1p63,0}).i.issue==Issue::UnsafeConversion);
    CHECK(verifiedIndex(frame(),{0x1p63,0}).i.issue==Issue::UnsafeConversion);
    CHECK(verifiedIndex(frame(),{std::nextafter(0.,-1.),-1}).i.value==-1);
    CHECK(verifiedIndex(frame(0,0,.1),{1,0}).i.value==9);
    CHECK(verifiedIndex(frame(90),{1,-2}).j.value==-1);
    CHECK(verifiedIndex(frame(-90),{1,-2}).i.value==2);
    CHECK(verifiedIndex(frame(180),{-2,0}).i.value==2);
    CHECK(verifiedIndex(frame(),{NAN,2}).j.value==2);
    CHECK(verifiedIndex(frame(),{NAN,2}).i.issue==Issue::InvalidInput);
    CHECK(verifiedIndex(frame(45),{1,1}).j.issue==Issue::Uncertain);
    CHECK(verifiedIndex(frame(45),{1,1}).i.value==1);
    CHECK(verifiedIndex(frame(45),{1,.99}).j.value==-1);
    CHECK(verifiedIndex(frame(45),{1,1.01}).j.value==0);
    for (double x:{std::nextafter(1.,0.),std::nextafter(1.,2.)}) {
        CHECK(verifiedIndex(frame(),{x,0}).i.value==(x<1?0:1));
        auto j=verifiedIndex(frame(45),{1,x}).j;
        CHECK(j.issue==Issue::Uncertain || j.value==(x<1?-1:0));
        std::cout<<"oblique "<<x<<" "<<(j.value?std::to_string(*j.value):"uncertain")<<"\n";
    }
}

static Transform moveX(float x,float rz=0,float sx=1) {
    return {{x,0,0},{0,0,rz},{sx,1,1}};
}
static void sample(std::string name,std::vector<Transform> chain,double x,std::optional<double> expected) {
    std::vector<Entity> entities;
    Uuid parent;
    for (auto t:chain) {
        Entity e{};
        e.id=std::to_string(entities.size());
        e.parent=parent;
        e.local=t;
        entities.push_back(e);
        parent=e.id;
    }
    auto q=evaluatePoint(Scene("s",entities),{Frame::Entity,parent},{x,0,0});
    std::cout<<"hierarchy "<<name<<" "<<q.estimate[0]<<" "<<(q.issue==Issue::None?"exact":"uncertain")<<"\n";
    if (expected) CHECK(q.issue==Issue::None && q.estimate[0]==*expected);
    else CHECK(q.issue==Issue::Uncertain);
}

static void hierarchy() {
    auto big=moveX(1e8), neg=moveX(-1e8), quarter=moveX(.25);
    sample("positive_1e8_child_quarter",{big,quarter},0,100000000.25);
    sample("negative_1e8_child_quarter",{neg,quarter},0,-99999999.75);
    sample("positive_1e6_child_quarter",{moveX(1e6),quarter},0,1000000.25);
    sample("positive_1e8_local_point_quarter",{big},.25,100000000.25);
    sample("positive_1e8_rotated_child",{big,moveX(.25,.0001f)},0,100000000.25);
    sample("three_level_scaled_rotated",{moveX(1e6,.1f,1.0001f),moveX(.25,-.2f),moveX(.125)},0,{});
    sample("cancellation_two_parents",{moveX(1e7),moveX(-1e7),quarter},0,.25);
    sample("large_then_cancel",{big,quarter,neg},0,.25);
    sample("negative_large_then_cancel",{neg,quarter,big},0,.25);
}

static void geometry() {
    Entity root{},child{};
    root.id="r"; root.local=moveX(1e8);
    child.id="e"; child.parent="r"; child.local=moveX(.25,0,2);
    child.local.scale[2]=3;
    child.instance={"i",moveX(5)};
    Scene scene("s",{root,child});
    auto eval=[&](Origin o){return evaluatePoint(scene,o,{1,0,0});};
    CHECK(eval({Frame::Entity,"e"}).estimate[0]==100000002.25);
    CHECK(eval({Frame::Instance,"e"}).estimate[0]==100000012.25);
    CHECK(eval({Frame::ImportedNode,"e",{moveX(1)}}).estimate[0]==100000014.25);
    CHECK(eval({Frame::World,"e"}).estimate[0]==1);
    CHECK(eval({Frame::World,"e",{},true}).issue==Issue::InheritedLoss);
    Support a{"a","","","floor","face",{{0,0,0},{4,4,0},{4,4,4},{0,0,4}},
              {{"h",true,{{1,1,1},{2,2,1},{2,2,2},{1,1,2}}},
               {"x",false,{{3,3,1},{3.5,3.5,1},{3.5,3.5,2},{3,3,2}}}}};
    auto b=a; b.id="b"; b.anchor="e"; b.source="bounds"; b.cuts.clear();
    auto clone=b; clone.id="c"; clone.source="manual";
    scene.space.supports={a,b,clone};
    auto run=[&](){return prepare(scene,"p",{3,4});};
    auto all=run();
    CHECK(all.size()==3 && all[0].ready() && all[1].ready() && all[2].ready());
    CHECK(all[0].projectedArea==15 && all[0].projection[1].id=="h");
    CHECK(all[0].exclusions[0].owner.surface=="a" && all[0].exclusions[0].exclusion=="x");
    CHECK(all[1].projectedArea==96 && all[1].outline[0][0]==100000000.25);
    CHECK(all[1].plane->normal[0]==-all[1].plane->normal[1]/2);
    CHECK(all[2].outline==all[1].outline && all[2].owner.surface!=all[1].owner.surface);
    std::cout<<"geometry inclined_hole "<<*all[0].projectedArea<<" scaled "<<*all[1].projectedArea<<"\n";
    child.instance.offset=moveX(-2); child.mesh={"catalog","visual"};
    Scene visual("s",{root,child}); visual.space=scene.space;
    CHECK(prepare(visual,"p",{4,4})[1].outline==all[1].outline);
    auto& first=scene.space.supports.front();
    first.cuts.push_back(first.cuts.front()); first.cuts.back().id="h2";
    CHECK(run()[0].issue==Issue::InvalidInput && run()[1].ready());
    first=a; first.points[0][1]=1;
    CHECK(run()[0].issue==Issue::InvalidInput);
    first.points[0][1]=NAN;
    CHECK(run()[0].issue==Issue::InvalidInput);
    first.cuts.clear();
    first.points={{0,0,0},{0,1,0},{0,1,1},{0,0,1}};
    CHECK(run()[0].issue==Issue::ZeroProjection && run()[0].plane);
    first.points={{0,0,0},{1,0,0},{1,0,1},{2,0,1},{2,0,0},{3,0,0},
                  {3,0,3},{2,0,3},{2,0,1+0x1p-16},{1,0,1+0x1p-16},{1,0,3},{0,0,3}};
    CHECK(run()[0].projectedArea==6+0x1p-16);
    std::cout<<"geometry corridor "<<*run()[0].projectedArea<<"\n";
    first.points[8][2]=first.points[9][2]=std::nextafter(1.,2.);
    CHECK(!run()[0].ready());
    std::cout<<"geometry one_ulp blocked "<<run()[0].diagnostics.front().consequence<<"\n";
    first=a;
    scene.setTransform("e",moveX(.1f,0,.1f));
    CHECK(!run()[1].ready() && run()[1].issue==Issue::UnsafeConversion);
    scene.setTransform("e",moveX(1e30f));
    CHECK(run()[1].issue==Issue::CalculationLoss);
    for (float scale:{0.f,-1.f}) {
        scene.setTransform("e",moveX(0,0,scale));
        CHECK(run()[0].ready() && run()[1].issue==Issue::InvalidInput);
    }
    scene.setTransform("e",moveX(0,15));
    CHECK(!run()[1].ready() && !run()[1].diagnostics.empty() && run()[0].ready());
    auto rotated=run();
    CHECK(rotated[1].enclosure && !rotated[1].plane && !rotated[1].projectedArea);
    CHECK(rotated[1].enclosure->upperNormal[1]<0);
    scene.setTransform("e",moveX(0,90));
    CHECK(run()[1].ready());
}
int main(int argc,char**) {
    if (argc>1) {
        double p,o,s;
        while (std::cin>>p>>o>>s) {
            auto i=verifiedIndex(frame(0,o,s),{p,0}).i;
            if (i.value) std::cout<<*i.value<<'\n';
            else std::cout<<(i.issue==Issue::UnsafeConversion?"range":"error")<<'\n';
        }
        return 0;
    }
    std::cout<<std::setprecision(21);
    coordinates();
    hierarchy();
    geometry();
    std::cout<<"precision PASS\n";
}
