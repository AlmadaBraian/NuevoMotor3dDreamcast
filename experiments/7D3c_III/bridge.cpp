#include "grid/Preparation.h"
#include <cmath>
#include <cfenv>
#include <iomanip>
#include <iostream>
#include <limits>
using namespace en;
using namespace en::grid;
int main() {
    std::cout << std::setprecision(24);
    std::cout << "env " << std::numeric_limits<double>::digits << " "
              << std::numeric_limits<long double>::digits << " " << (std::fegetround()==FE_TONEAREST)
              << " " << (std::nextafter(0.,1.)>0.) << "\n";
    auto frame=[](double x,double d,double s=1.) {
        return resolvePrecise({Settings{s,x,0,d,Policy::Minimum,.75}},Declaration::inherited()).context.value();
    };
    for(double x:{0.,.1,.25,.5,1.1,10.1,0x1p51,1e16,-1e16}) {
        for(int k=-10;k<10;k++) {
            Nominal n{frame(x,0,x==0x1p51?.75:1.),{k,0}};
            auto off=n.localOffsets().value();
            std::cout<<"center "<<x<<" "<<k<<" "<<off.x<<" "<<x+off.x<<" "<<off.z<<"\n";
        }
    }
    for (double d:{-1.,std::nextafter(-1.,0.),359.,-.1,-10.1,0.,90.,180.,270.,360.,45.,-90.}) {
        auto c=frame(.1,d);
        auto idx=verifiedIndex(c,{1.,1.});
        auto view=display({c,{0,0}}).value();
        std::cout<<"angle "<<d<<" "<<c.signedDegrees()<<" "<<c.degrees()<<" "
                 <<(c==frame(.1,359))<<" "<<c.angleBefore(frame(.1,359))<<" "
                 <<view.x<<" "<<view.z<<" "<<int(idx.i.issue)<<" "<<int(idx.j.issue)<<"\n";
    }
    Entity a{},b{};
    a.id="a"; b.id="b"; b.parent="a"; b.local.position={.25f,0,0};
    for(float offset:{1e8f,-1e8f,1e6f,1e16f,1e30f}) {
        a.local.position[0]=offset;
        Scene scene("s",{a,b});
        auto world=evaluatePoint(scene,{Frame::Entity,"b"},{0,0,0});
        auto local=evaluatePoint(Scene("local",{Entity{"r","",{}, {},b.local}}),{Frame::Entity,"r"},{0,0,0});
        std::cout<<"chain "<<offset<<" "<<world.estimate[0]<<" "<<double(world.estimate[0])<<" "
                 <<local.estimate[0]<<" "<<int(world.issue)<<" "<<scene.worldMatrix("b")[3]<<"\n";
    }
    Scene scene("s",{});
    for(double hi:{std::nextafter(.5,1.),.5+0x1p-16}) {
        Support s{"corridor","","","corridor","manual",
            {{0,0,0},{.4,0,0},{.4,0,.5},{.6,0,.5},{.6,0,0},{1,0,0},{1,0,1},
             {.6,0,1},{.6,0,hi},{.4,0,hi},{.4,0,1},{0,0,1}},{}};
        scene.space.supports={s};
        auto p=prepare(scene,"project",{1,1}).at(0);
        std::cout<<"validator "<<hi<<" "<<p.ready()<<" "<<int(p.issue)<<" "
                 <<(p.diagnostics.empty()?"OK":p.diagnostics.front().consequence)<<"\n";
    }
}
