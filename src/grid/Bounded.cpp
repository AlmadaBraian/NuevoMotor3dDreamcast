#include "Bounded.h"
#include "Enclosure.h"
#include <boost/multiprecision/cpp_int.hpp>
#include <algorithm>
#include <stdexcept>

namespace en::grid {
namespace {
using Q=boost::multiprecision::cpp_rational;
using namespace detail;
struct V {Range x,z;};
V operator+(V a,V b){return {a.x+b.x,a.z+b.z};}
V operator-(V a,V b){return {a.x+(-b.x),a.z+(-b.z)};}
V operator*(V a,Range b){return {a.x*b,a.z*b};}
Range cross(V a,V b){return a.x*b.z+(-(a.z*b.x));}
struct Unresolved {};
Range inverse(Range a){
    if(!(a.lo>0 || a.hi<0))throw Unresolved{};
    return {down(1/a.hi),up(1/a.lo)};
}
struct P {Q x,y;};
struct Half {Range a,b,c;};
using Planes=std::array<Half,4>;
struct Limit {};
struct Stopped {};
struct Control {
    const std::atomic_bool& stop;
    size_t bits,work;
    void tick(){
        if(stop.load())throw Stopped{};
        if(!work--)throw Limit{};
    }
    Q check(Q q){
        tick();
        auto n=numerator(q);
        if((n!=0 && boost::multiprecision::msb(abs(n))>=bits) ||
           boost::multiprecision::msb(denominator(q))>=bits)throw Limit{};
        return q;
    }
    Q number(long double v){
        if(!std::isfinite(v))throw Unresolved{};
        return check(Q(v));
    }
};
// The cell coordinates u,v are nonnegative. Replacing each coefficient by
// its lower (upper) bound gives an inner (outer) intersection of half-planes.
Q clipped(const Planes& planes,bool inner,Control& g){
    std::vector<P> ring{{0,0},{1,0},{1,1},{0,1}};
    for(auto h:planes){
        auto pick=[&](Range t){return g.number(inner?t.lo:t.hi);};
        Q a=pick(h.a),b=pick(h.b),c=pick(h.c);
        auto eval=[&](const P& p){return g.check(a*p.x+b*p.y+c);};
        std::vector<P> next;
        if(ring.empty())return 0;
        auto prev=ring.back();
        Q f=eval(prev);
        for(auto& p:ring){
            Q v=eval(p);
            if((v<0)!=(f<0)){
                Q t=g.check(f/(f-v));
                next.push_back({g.check(prev.x+t*(p.x-prev.x)),g.check(prev.y+t*(p.y-prev.y))});
            }
            if(v>=0)next.push_back(p);
            prev=p;
            f=v;
        }
        ring.swap(next);
    }
    Q twice=0;
    for(size_t k=0;k<ring.size();++k){
        auto& a=ring[k]; auto& b=ring[(k+1)%ring.size()];
        twice=g.check(twice+a.x*b.y-a.y*b.x);
    }
    return g.check(abs(twice)/2);
}
IntervalValue bounds(const Q& a,const Q& b){return {{a.str()},{b.str()}};}
std::optional<bool> contains(const Planes& planes){
    bool sure=true;
    for(auto p:planes){
        auto f=(p.a+p.b)*exact(.5L)+p.c;
        if(f.hi<0)return false;
        if(!(f.lo>=0))sure=false;
    }
    return sure?std::optional<bool>(true):std::nullopt;
}
struct UnsupportedShape {};
} // namespace

BoundedLayer generateBounded(const Scene& scene,const SupportRef& id,const Context& ctx,
                             const std::atomic_bool& stop,Limits limit){
    BoundedLayer out;
    auto fail=[&](Cause cause,const char* why){
        out.diagnostics.push_back({cause,id.surface,why});
    };
    try {
        Control g{stop,std::min<size_t>(limit.bits,4096),limit.work};
        g.tick();
        if(!CellKey{id,{},ctx}.identified())throw std::invalid_argument("identity");
        const auto& s=resolve(scene,id.project,id);
        if(std::count_if(scene.space.supports.begin(),scene.space.supports.end(),
             [&](const Support& a){return a.id==id.surface;})!=1 || s.name.empty())
            throw std::invalid_argument("ambiguous surface");
        if(s.points.size()!=4 || !s.cuts.empty() || !s.level.empty() ||
           (s.source!="manual" && s.source!="face" && s.source!="bounds"))throw UnsupportedShape{};
        if(limit.vertices<4 || limit.bytes<(1u<<20))throw Limit{};
        validateShape(s,false);
        // Opposite corners of the authored parallelogram must agree exactly.
        for(int i=0;i<3;++i)
            if(Q(s.points[0][i])+s.points[2][i]!=Q(s.points[1][i])+s.points[3][i])
                throw UnsupportedShape{};
        Origin origin{s.anchor.empty()?Frame::Scene:Frame::Entity,s.anchor};
        Range angle=radians(ctx.signedDegrees()),cs=series(angle,false),sn=series(angle,true);
        Range size=exact(ctx.side());
        V offset{exact(ctx.origin().x),exact(ctx.origin().z)};
        V u=V{cs,sn}*size,v=V{-sn,cs}*size;
        V pts[4];
        Range heights[4];
        long double lx=HUGE_VALL,hx=-HUGE_VALL,lz=lx,hz=hx;
        for(int k=0;k<4;++k){
            auto b=boundPoint(scene,origin,s.points[k]);
            if(!b)throw Unresolved{};
            pts[k]={{b->lower[0],b->upper[0]},{b->lower[2],b->upper[2]}};
            heights[k]={b->lower[1],b->upper[1]};
            auto d=pts[k]-offset;
            Range i=quotient(d.x*cs+d.z*sn,ctx.side());
            Range j=quotient(d.z*cs+(-(d.x*sn)),ctx.side());
            for(auto t:{i.lo,i.hi,j.lo,j.hi})
                if(!std::isfinite(t)||std::abs(t)>=0x1p51L)throw Unresolved{};
            lx=std::min(lx,i.lo);hx=std::max(hx,i.hi);
            lz=std::min(lz,j.lo);hz=std::max(hz,j.hi);
        }
        V a=pts[1]-pts[0],b=pts[3]-pts[0];
        Range inv=inverse(cross(a,b));
        auto first=[&](V p){return cross(p,b)*inv;};
        auto second=[&](V p){return cross(a,p)*inv;};
        auto complement=[](Half p){return Half{-p.a,-p.b,exact(1)+(-p.c)};};
        Q nominal=g.check(Q(ctx.side())*ctx.side());
        bool all=true;
        for(int64_t i=std::floor(lx);i<std::ceil(hx);++i){
            for(int64_t j=std::floor(lz);j<std::ceil(hz);++j){
                g.tick();
                // Reserve room for strings, key copies and vector growth.
                auto per=16384+2*(id.project.size()+id.scene.size()+id.surface.size());
                if(out.candidates.size()>=std::min(limit.candidates,(limit.bytes-(1u<<20))/per))throw Limit{};
                V d=(offset-pts[0])+u*exact(i)+v*exact(j);
                Half x{first(u),first(v),first(d)},z{second(u),second(v),second(d)};
                Planes planes{x,complement(x),z,complement(z)};
                Q lo=clipped(planes,true,g),hi=clipped(planes,false,g);
                if(lo>hi || hi>1)throw Unresolved{};
                Range y=heights[0]+(heights[1]+(-heights[0]))*first(d+(u+v)*exact(.5L))
                                  +(heights[3]+(-heights[0]))*second(d+(u+v)*exact(.5L));
                BoundedCell r{{id,{i,j},ctx},{},{},{},{},{},Existence::Indeterminate,{}};
                r.coverage=bounds(lo,hi);
                r.area=bounds(g.check(lo*nominal),g.check(hi*nominal));
                // The untransformed horizontal plane has constant exact height.
                // Do not manufacture subnormal endpoints from repeated 0 +/- 0.
                if(s.anchor.empty() && s.points[0][1]==s.points[1][1] &&
                   s.points[0][1]==s.points[3][1])y=exact(s.points[0][1]);
                r.height=bounds(g.number(y.lo),g.number(y.hi));
                r.supported=contains(planes);
                if(lo==1)r.full=true;
                else if(hi<1)r.full=false;
                if(lo>0)r.positive=true;
                else if(hi==0)r.positive=false;
                std::optional<bool> accept;
                if(ctx.policy()==Policy::Full)accept=r.full;
                else if(ctx.policy()==Policy::Center)accept=r.supported;
                else {
                    Q t=*ctx.threshold();
                    if(lo>=t)accept=true;
                    else if(hi<t)accept=false;
                }
                if(hi==0 || accept==false)r.existence=Existence::Discarded;
                else if(lo>0 && accept==true)r.existence=Existence::Exists;
                else all=false;
                out.candidates.push_back(std::move(r));
            }
        }
        out.decisionsComplete=all;
        if(!all)fail(Cause::Numeric,"unresolved boundary or threshold");
    } catch(const Stopped&){fail(Cause::Cancelled,"cancelled");}
      catch(const Limit&){fail(Cause::Resources,"bounded generation limit");}
      catch(const std::bad_alloc&){fail(Cause::Resources,"allocation");}
      catch(const Unresolved&){fail(Cause::Numeric,"unverified domain or transform");}
      catch(const UnsupportedShape&){fail(Cause::Unsupported,"requires isolated parallelogram");}
      catch(const std::invalid_argument& e){fail(Cause::InvalidInput,e.what());}
    return out;
}
} // namespace en::grid