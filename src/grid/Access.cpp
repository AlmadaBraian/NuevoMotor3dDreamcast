#include "Access.h"
#include "detail/Rational.h"
#include <cmath>
#include <limits>
#include <algorithm>

namespace en::grid {
using detail::R;
namespace {
struct Box {R left,right,low,high;};
std::optional<Box> centerBox(const CellEvidence& c){
    if(auto v=known(c.supported))
        return Box{R(v->x.value),R(v->x.value),R(v->z.value),R(v->z.value)};
    if(!c.bounds||!c.bounds->x||!c.bounds->z)return {};
    auto& a=*c.bounds->x;
    auto& b=*c.bounds->z;
    return Box{R(a.lower.value),R(a.upper.value),R(b.lower.value),R(b.upper.value)};
}
template<class Ring> bool outside(const Box& b,const Ring& ring,const R& pad){
    if(ring.empty())return false;
    bool left=true,right=true,low=true,high=true;
    for(auto& p:ring){
        left&=R(p[0])<b.left-pad;right&=R(p[0])>b.right+pad;
        low&=R(p[2])<b.low-pad;high&=R(p[2])>b.high+pad;
    }
    return left||right||low||high;
}
}
Access classify(const Prepared& p,const CellEvidence& c,const std::atomic_bool& stop){
    Access out{};
    if(stop || c.key.owner.surface!=p.owner.surface || c.key.owner.project!=p.owner.project ||
       c.key.owner.scene!=p.owner.scene || c.existence!=Existence::Exists)return out;
    auto cls=known(c.center);
    out.unsupported=cls && *cls!=SupportClass::Interior && *cls!=SupportClass::OuterBoundary;
    if(out.unsupported)out.center=CenterAccess::Blocked;
    if(!p.exclusions.empty() && (!p.ready()||p.cuts.size()!=p.definition.cuts.size()||
       p.projection.empty()))return out;
    bool separated=true,centerSeparated=true;
    if(!p.exclusions.empty()){
        auto box=centerBox(c);
        // A square at any orientation fits inside the side-length radius.
        for(size_t i=0;i<p.cuts.size();++i)if(!p.definition.cuts[i].hole){
            auto check=[&](const auto& ring){
                separated&=box && outside(*box,ring,R(c.key.context.side()));
                centerSeparated&=box && outside(*box,ring,0);
            };
            if(auto exact=p.exactCut(i))check(exact->points);
            else check(p.cuts[i]);
        }
    }
    if(centerSeparated && cls&&!out.unsupported)out.center=CenterAccess::Clear;
    if(separated){
        out.restrictedArea.emplace(Fraction{"0"});
        out.restrictedShare.emplace(Fraction{"0"});
        return out;
    }
    if(std::remainder(c.key.context.signedDegrees(),90.)!=0)return out;
    Footprint base;
    base.fragments.push_back(p.projection.front().xz);
    base.plane=p.plane;
    for(size_t n=1;n<p.projection.size();++n)base.holes.push_back(p.projection[n].xz);
    Footprint free=base;
    auto original=known(c.area);
    bool complete=true;
    // Compute A(S) - A(S \ union(E)) on copies. Never replace the support evidence.
    auto difference=[&](const CellEvidence& remainder)->std::optional<R>{
        auto a=known(remainder.area);
        if(!original||!a)return {};
        R delta=R(original->value)-R(a->value);
        if(delta<0 || delta>R(original->value))return {};
        return delta;
    };
    for(size_t i=0;i<p.cuts.size();++i){
        auto& cut=p.definition.cuts[i];
        if(cut.hole)continue;
        if(stop)return {};
        auto exact=p.exactCut(i);
        if(exact){
            free.exactHoles.push_back(exact);
            base.exactHoles.push_back(exact);
        }else{
            PathXZ path;
            for(auto& v:p.cuts[i])path.push_back({v[0],v[2]});
            free.holes.push_back(path);
            base.holes.push_back(std::move(path));
        }
        auto single=evaluateCell(c.key,base,stop);
        if(exact)base.exactHoles.pop_back();
        else base.holes.pop_back();
        auto delta=difference(single);
        auto location=known(single.center);
        if(!location)complete=false;
        bool atCenter=cls&&!out.unsupported&&location&&
                      (*location==SupportClass::Hole||*location==SupportClass::HoleBoundary);
        ExclusionRef ref{p.owner,cut.id};
        if(atCenter){
            out.central.push_back(ref);
            out.boundary|=*location==SupportClass::HoleBoundary;
            out.center=CenterAccess::Blocked;
        }
        if(atCenter||(delta&&*delta>0))out.affected.push_back(ref);
        if(p.exclusions.size()==1 && delta)out.restrictedArea=Fraction{delta->str()};
    }
    if(complete && cls && !out.unsupported && out.central.empty())out.center=CenterAccess::Clear;
    if(p.exclusions.size()>1 && !stop){
        auto delta=difference(evaluateCell(c.key,free,stop));
        if(delta)out.restrictedArea=Fraction{delta->str()};
    }
    if(out.restrictedArea && original && R(original->value)>0){
        R share=R(out.restrictedArea->value)/R(original->value);
        out.restrictedShare=Fraction{share.str()};
    }
    return out;
}

namespace {
using detail::XY;
R cross(const XY& a,const XY& b,const XY& p){
    return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);
}
bool separate(const R& a,const R& b,const R& c,const R& d){
    return std::max(a,b)<std::min(c,d)||std::max(c,d)<std::min(a,b);
}
Trace examine(const Prepared& p,const CellEvidence& a,const CellEvidence& b,
              const Access& first,const Access& second){
    if(first.center==CenterAccess::Blocked||second.center==CenterAccess::Blocked)return Trace::Endpoint;
    auto u=known(a.supported),v=known(b.supported);
    if(!p.ready()||!u||!v||first.center!=CenterAccess::Clear||second.center!=CenterAccess::Clear)
        return Trace::Unknown;
    XY x{R(u->x.value),R(u->z.value)},y{R(v->x.value),R(v->z.value)};
    auto contact=[&](const auto& ring){
        bool touch=false;
        for(size_t i=0;i<ring.size();++i){
            auto& m=ring[i];auto& n=ring[(i+1)%ring.size()];
            XY s{R(m[0]),R(m[2])},t{R(n[0]),R(n[2])};
            if(separate(x.x,y.x,s.x,t.x)||separate(x.y,y.y,s.y,t.y))continue;
            R left=cross(x,y,s)*cross(x,y,t),right=cross(s,t,x)*cross(s,t,y);
            if(left<0&&right<0)return 2;
            if(left<=0&&right<=0)touch=true;
        }
        return touch?1:0;
    };
    for(size_t i=0;i<p.cuts.size();++i){
        auto exact=p.exactCut(i);
        if(exact?contact(exact->points):contact(p.cuts[i]))
            return p.definition.cuts[i].hole?Trace::Hole:Trace::Exclusion;
    }
    // A proper crossing leaves support. Tangencies need a separate proof.
    int edge=contact(p.outline);
    return edge==2?Trace::Exterior:edge==1?Trace::Unknown:Trace::Clear;
}
}
AccessMap assess(const std::vector<Prepared>& input,const Generation& result,const std::atomic_bool& stop){
    AccessMap out;
    for(auto& layer:result.layers){
        auto it=std::find_if(input.begin(),input.end(),[&](auto& p){
            return p.owner.surface==layer.owner.surface&&p.revisions==layer.revisions;
        });
        if(it==input.end())continue;
        std::map<Index,const CellEvidence*> ordered;
        for(auto& c:layer.cells){
            if(stop)return {};
            out.cells.emplace(Address{layer.owner.surface,c.key.index},classify(*it,c,stop));
            ordered.emplace(c.key.index,&c);
        }
        for(auto& c:layer.cells){
            if(stop)return {};
            auto k=c.key.index;
            for(Index d:{Index{1,0},Index{0,1},Index{1,1},Index{1,-1}}){
                constexpr auto hi=std::numeric_limits<std::int64_t>::max();
                if((d.i&&k.i==hi)||(d.j>0&&k.j==hi)||(d.j<0&&k.j==std::numeric_limits<std::int64_t>::min()))continue;
                Index other{k.i+d.i,k.j+d.j};
                auto target=ordered.find(other);
                if(target==ordered.end())continue;
                auto& a=out.cells.at({layer.owner.surface,k});
                auto& b=out.cells.at({layer.owner.surface,other});
                auto reason=examine(*it,c,*target->second,a,b);
                a.segments.push_back({other,reason});
                b.segments.push_back({k,reason});
            }
        }
    }
    return out;
}
}
