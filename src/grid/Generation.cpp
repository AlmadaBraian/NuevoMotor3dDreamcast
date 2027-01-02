#include "Generation.h"
#include "detail/Oblique.h"
#include <algorithm>
#include <cmath>
#include <chrono>
#include <limits>
#include <set>

namespace en::grid {
namespace {
using namespace detail;
using Clock=std::chrono::steady_clock;
std::uint64_t elapsed(Clock::time_point t) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-t).count();
}
struct Unsupported {};
struct RangeError {};
constexpr std::size_t MiB=1024*1024;

R number(long double v,Guard& g) {
    static_assert(std::numeric_limits<long double>::radix==2);
    if(!std::isfinite(v)) throw std::invalid_argument("non-finite");
    // Extract the stored significand without a binary64 intermediate.
    if(!v) return 0;
    int e;
    long double m=std::frexp(std::abs(v),&e);
    if(std::size_t(std::abs(e))>g.bits) throw Budget{};
    boost::multiprecision::cpp_int n=0;
    while(m!=0) {
        n<<=1;
        m*=2;
        if(m>=1) { ++n; m-=1; }
        --e;
    }
    R r=n;
    if(e>=0) r*=boost::multiprecision::cpp_int(1)<<e;
    else r/=boost::multiprecision::cpp_int(1)<<(-e);
    g.check(r);
    return v<0?-r:r;
}
struct FrameMap {
    R side,x,z;
    int c=0,s=0;
    FrameMap(const Context& f,Guard& g)
        :side(number(f.side(),g)),x(number(f.origin().x,g)),z(number(f.origin().z,g)) {
        double a=f.signedDegrees();
        if(a==0) c=1;
        else if(a==90) s=1;
        else if(a==-90) s=-1;
        else if(a==180) c=-1;
        else throw Unsupported{};
    }
    XY project(const std::array<long double,2>& p,Guard& g) const {
        R dx=number(p[0],g)-x,dz=number(p[1],g)-z;
        return projectDelta(dx,dz,g);
    }
    XY projectDelta(const R& dx,const R& dz,Guard& g) const {
        XY v{(c*dx+s*dz)/side,(c*dz-s*dx)/side};
        g.check(v.x); g.check(v.y);
        return v;
    }
    XY center(Index k) const {
        R u=R(k.i)+R(1)/2,v=R(k.j)+R(1)/2;
        return {x+side*(c*u-s*v),z+side*(s*u+c*v)};
    }
};
Fraction value(const R& r,Guard& g) {
    g.check(r);
    return {r.str()};
}
void failure(CellEvidence& r,Cause why,const char* msg) {
    r.diagnostics.push_back({why,"cell",msg});
    if(r.existence==Existence::Candidate)
        r.existence=why==Cause::Cancelled?Existence::Unevaluated:Existence::Indeterminate;
    if(why!=Cause::Cancelled) {
        auto mark=[&](auto& p) {
            if(std::holds_alternative<Unevaluated>(p)) p=Indeterminate{why};
        };
        mark(r.center); mark(r.full); mark(r.area); mark(r.coverage);
        mark(r.components); mark(r.height); mark(r.supported);
    }
}
struct Domain {
    Rings support,holes;
    std::optional<Plane> plane;
};
void preflight(std::size_t count,const Limits& limits) {
    // One synchronous Boost call cannot be interrupted. Bound its input even
    // when a caller increases the ordinary run budget. Charge quadratic
    // potential intersections before allocating the arrangement.
    if(count>limits.vertices || count>512 || limits.bytes<MiB || limits.bits>16384)
        throw Budget{};
    if(count*count*(128+limits.bits/4)>limits.bytes) throw Budget{};
}
Domain convert(const Footprint& shape,const FrameMap& f,Guard& g,const Limits& limits) {
    if(shape.fragments.empty() && !shape.holes.empty()) throw std::invalid_argument("orphan holes");
    std::size_t count=0;
    auto map=[&](const auto& paths) {
        Rings rings;
        for(auto& path:paths) {
            if(path.size()<3) throw std::invalid_argument("short ring");
            preflight(path.size(),limits);
            count+=path.size();
            preflight(count,limits);
            g.spend(path.size());
            auto& loop=rings.emplace_back();
            for(auto p:path) loop.push_back(f.project(p,g));
        }
        return rings;
    };
    Domain result{map(shape.fragments),map(shape.holes),shape.plane};
    for(auto& ring:shape.exactHoles){
        if(!ring||ring->points.size()<3||result.support.empty())throw std::invalid_argument("invalid exact ring");
        count+=ring->points.size();
        preflight(count,limits);
        g.spend(ring->points.size());
        auto& loop=result.holes.emplace_back();
        for(auto& p:ring->points){
            g.check(p[0]);g.check(p[2]);
            loop.push_back(f.projectDelta(p[0]-f.x,p[2]-f.z,g));
        }
    }
    return result;
}
R coefficient(const Plane& plane,int axis,Guard& g){
    if(!plane.exactNormal)return number(plane.normal[axis],g);
    R q(plane.exactNormal->at(axis));g.check(q);return q;
}
void planeAt(CellEvidence& r,const FrameMap& frame,const Domain& d,Guard& g) {
    if(!d.plane) {
        r.height=Unevaluable{Cause::InsufficientData};
        r.diagnostics.push_back({Cause::InsufficientData,"plane","missing plane"});
        return;
    }
    auto& p=d.plane->through;
    try {
        auto center=frame.center(r.key.index);
        R ny=coefficient(*d.plane,1,g);
        if(ny==0) throw std::invalid_argument("zero vertical normal");
        R y=number(p[1],g)-(coefficient(*d.plane,0,g)*(center.x-number(p[0],g))
                             +coefficient(*d.plane,2,g)*(center.y-number(p[2],g)))/ny;
        r.height=value(y,g);
        if(auto loc=known(r.center)) {
            if(*loc==SupportClass::Interior || *loc==SupportClass::OuterBoundary)
                r.supported=Center3{value(center.x,g),value(y,g),value(center.y,g)};
            else r.supported=NotApplicable{};
        }
    } catch(const std::invalid_argument& ex) {
        r.height=Unevaluable{Cause::InvalidInput};
        r.diagnostics.push_back({Cause::InvalidInput,"plane",ex.what()});
    } catch(const Budget&) {
        r.diagnostics.push_back({Cause::Resources,"plane","rational size"});
        if(!known(r.height)) r.height=Indeterminate{Cause::Resources};
    }
}
void decide(CellEvidence& r,const FrameMap& frame,const Domain& d,Guard& g,const Limits& limits) {
    auto key=r.key.index;
    R nominal=frame.side*frame.side;
    r.nominal=value(nominal,g);
    auto shift=[&](Rings loops) {
        for(auto& loop:loops) for(auto& v:loop) {
            v.x-=key.i; v.y-=key.j;
            g.check(v.x); g.check(v.y);
        }
        return loops;
    };
    auto s=shift(d.support),h=shift(d.holes);
    auto metrics=limits.timings;
    auto t=metrics?Clock::now():Clock::time_point{};
    auto output=s.empty()?Faces{}:overlay(s,h,g);
    if(metrics) {metrics->overlay+=elapsed(t); t=Clock::now();}
    std::uint64_t centerNs=0;
    std::size_t edges=0;
    for(auto& face:output) {
        edges+=face.shell.size();
        for(auto& ring:face.holes) edges+=ring.size();
    }
    if(edges>2048 || edges*edges*(128+limits.bits/4)>limits.bytes) throw Budget{};
    auto proof=verify(s,h,output,g,std::min(limits.componentBands,limits.bytes/(128+limits.bits/4)),
                      metrics?&centerNs:nullptr);
    if(metrics) {
        metrics->center+=centerNs;
        metrics->verificationAndComponents+=elapsed(t)-centerNs;
    }
    r.area=value(proof.area*nominal,g);
    r.coverage=value(proof.area,g);
    r.full=proof.area==1 && !proof.holeContact;
    r.center=proof.hole==0?SupportClass::HoleBoundary:
             proof.hole>0?SupportClass::Hole:
             proof.shell<0?SupportClass::Outside:
             proof.shell==0?SupportClass::OuterBoundary:SupportClass::Interior;
    bool supported=proof.hole<0 && proof.shell>=0;
    bool accepted=false;
    switch(r.key.context.policy()) {
    case Policy::Center: accepted=supported; break;
    case Policy::Full: accepted=*known(r.full); break;
    case Policy::Minimum: accepted=proof.area>=number(*r.key.context.threshold(),g); break;
    }
    r.existence=proof.area>0 && accepted?Existence::Exists:Existence::Discarded;
    if(metrics) t=Clock::now();
    planeAt(r,frame,d,g);
    if(metrics) metrics->plane+=elapsed(t);
    if(proof.limited) {
        failure(r,Cause::Resources,"component band budget");
        return;
    }
    ComponentsEvidence components;
    components.owners=std::move(proof.owners);
    for(auto& a:proof.parts) components.areas.push_back(value(a*nominal,g));
    if(components.owners.size()==1)
        components.uniqueArea=components.areas.at(components.owners[0]);
    r.components=std::move(components);
}
template<class F> void guarded(CellEvidence& r,F action) {
    try { action(); }
    catch(const Cancel&) { failure(r,Cause::Cancelled,"cancelled"); }
    catch(const Budget&) { failure(r,Cause::Resources,"work, storage or arithmetic budget"); }
    catch(const Unsupported&) { failure(r,Cause::Unsupported,"uncertified orientation"); }
    catch(const Uncertified&) { failure(r,Cause::Numeric,"uncertified bounds or topology"); }
    catch(const Mismatch&) { failure(r,Cause::Numeric,"overlay contradicts source"); }
    catch(const std::invalid_argument& e) { failure(r,Cause::InvalidInput,e.what()); }
    catch(const std::bad_alloc&) { throw; }
    catch(const std::exception&) { failure(r,Cause::Internal,"geometry operation failed"); }
}
Footprint fromPrepared(const Prepared& p,Guard& g,const Limits& limits) {
    if(!p.ready() || p.projection.empty() || p.projection[0].id!=p.owner.surface ||
       p.definition.id!=p.owner.surface || p.cuts.size()!=p.definition.cuts.size())
        throw std::invalid_argument("inconsistent preparation");
    Footprint shape;
    shape.plane=p.plane;
    std::size_t k=0,n=0;
    auto append=[&](const auto& points,const Uuid& id,auto& dest) {
        if(k>=p.projection.size()) throw std::invalid_argument("missing projection");
        auto& path=p.projection[k++];
        if(path.id!=id || points.size()!=path.xz.size()) throw std::invalid_argument("projection id");
        preflight(points.size(),limits);
        n+=points.size();
        preflight(n,limits);
        for(std::size_t i=0;i<points.size();++i) {
            auto& v=points[i];
            R dot=0;
            for(int axis=0;axis<3;++axis)
                dot+=coefficient(*p.plane,axis,g)*
                     (number(v[axis],g)-number(p.plane->through[axis],g));
            if(dot!=0 || path.xz[i][0]!=v[0] || path.xz[i][1]!=v[2])
                throw std::invalid_argument("plane/projection mismatch");
        }
        dest.push_back(path.xz);
    };
    append(p.outline,p.owner.surface,shape.fragments);
    for(std::size_t i=0;i<p.cuts.size();++i)
        if(p.definition.cuts[i].hole) append(p.cuts[i],p.definition.cuts[i].id,shape.holes);
    if(k!=p.projection.size()) throw std::invalid_argument("unexpected projection");
    return shape;
}
std::int64_t bound(const R& x,bool upper) {
    auto n=numerator(x),d=denominator(x);
    boost::multiprecision::cpp_int i=n/d;
    // Lower = floor(x), upper = ceil(x)-1. Narrow only the final result.
    if((n<0 && n%d!=0) || (upper && n%d==0)) --i;
    if(i<INT64_MIN || i>INT64_MAX) throw RangeError{};
    return i.convert_to<std::int64_t>();
}
void partial(Status& s,Cause c,const char* msg) {
    s.validation=c==Cause::InvalidInput?Validation::Invalid:Validation::Incomplete;
    s.execution=c==Cause::Cancelled?Execution::Cancelled:Execution::Failed;
    s.completeness=Completeness::Partial;
    s.diagnostics.push_back({c,"generation",msg});
}
void finish(Status& s) {
    if(s.execution!=Execution::Running) return;
    s.validation=Validation::Valid;
    s.execution=Execution::Finished;
    s.completeness=Completeness::Complete;
    // Current for this immutable request only. Publication still requires
    // an independent comparison with the live run and its revisions.
    s.currency=Currency::Current;
}
std::size_t bytes(const CellEvidence& r) {
    std::size_t size=sizeof(r)*2+r.key.owner.project.size()+r.key.owner.scene.size()+r.key.owner.surface.size();
    for(auto p:{&r.nominal,&r.area,&r.coverage,&r.height}) if(auto x=known(*p)) size+=x->value.capacity();
    if(r.bounds){
        size+=sizeof(CertifiedBounds)+2*sizeof(void*);
        auto& b=*r.bounds;
        auto count=[&](const IntervalValue& x){size+=x.lower.value.capacity()+x.upper.value.capacity();};
        for(auto p:{&b.area,&b.coverage,&b.height,&b.x,&b.z})if(*p)count(**p);
        if(b.components){
            size+=b.components->capacity()*sizeof(IntervalValue);
            for(auto& x:*b.components)count(x);
        }
        if(b.owners)size+=b.owners->capacity()*sizeof(size_t);
    }
    if(auto p=known(r.supported)) size+=p->x.value.capacity()+p->y.value.capacity()+p->z.value.capacity();
    if(auto p=known(r.components)) {
        size+=p->areas.capacity()*sizeof(Fraction)+p->owners.capacity()*sizeof(std::size_t);
        for(auto& a:p->areas) size+=a.value.capacity();
        if(p->uniqueArea) size+=p->uniqueArea->value.capacity();
    }
    for(auto& d:r.diagnostics) size+=sizeof(d)+d.scope.capacity()+d.consequence.capacity();
    return size;
}
} // namespace

std::optional<Center3> cardinalInterior(const CellEvidence& cell){
    auto height=known(cell.height);
    if(auto xy=cardinalXZ(cell);xy&&height)return Center3{xy->first,*height,xy->second};
    return {};
}
std::optional<std::pair<Fraction,Fraction>> cardinalXZ(const CellEvidence& cell){
    auto cls=known(cell.center);
    if(!cls||*cls!=SupportClass::Interior||cell.existence!=Existence::Exists||
       !cell.diagnostics.empty()||std::remainder(cell.key.context.signedDegrees(),90.))return {};
    std::atomic_bool stop{false};
    Limits l;
    Guard guard{stop,l.work,l.bits};
    try{
        auto xy=FrameMap(cell.key.context,guard).center(cell.key.index);
        return std::make_pair(value(xy.x,guard),value(xy.y,guard));
    }catch(const Budget&){return {};}
    catch(const Unsupported&){return {};}
}
CellEvidence evaluateCell(const CellKey& k,const Footprint& p,const std::atomic_bool& stop,Limits l) {
    CellEvidence r{k};
    Guard g{stop,l.work,l.bits};
    guarded(r,[&] {
        g.spend();
        if(!k.identified()) throw std::invalid_argument("identity");
        FrameMap frame(k.context,g);
        decide(r,frame,convert(p,frame,g,l),g,l);
    });
    return r;
}
CellEvidence inspect(const Context& c,const Prepared& p,Index index,const std::atomic_bool& stop,Limits l) {
    CellEvidence r{{p.owner,index,c}};
    Guard g{stop,l.work,l.bits};
    if(oblique(p,c)){
        guarded(r,[&]{
            if(!r.key.identified())throw std::invalid_argument("identity");
            Oblique(c,p,g,l).evaluate(r,g,l);
        });
        return r;
    }
    if(!p.ready()) {
        r.diagnostics=p.diagnostics;
        failure(r,p.issue==Issue::InvalidInput?Cause::InvalidInput:Cause::Numeric,"preparation unresolved");
        return r;
    }
    guarded(r,[&] {
        g.spend();
        if(!r.key.identified()) throw std::invalid_argument("identity");
        FrameMap frame(c,g);
        decide(r,frame,convert(fromPrepared(p,g,l),frame,g,l),g,l);
    });
    return r;
}

Generation generate(const Context& c,const std::vector<Prepared>& input,
                    const std::atomic_bool& stop,Limits l) {
    Generation out;
    out.status.execution=Execution::Running;
    Guard g{stop,l.work,l.bits};
    std::size_t left=l.candidates;
    try {
        if(stop.load()) throw Cancel{};
        if(input.size()>l.bytes/(sizeof(Layer)+sizeof(Prepared*))) throw Budget{};
        std::vector<const Prepared*> order;
        for(auto& p:input) order.push_back(&p);
        std::sort(order.begin(),order.end(),[](auto a,auto b){return a->owner.surface<b->owner.surface;});
        out.retainedEstimate=input.size()*(sizeof(Layer)+sizeof(Prepared*));
        out.layers.reserve(input.size());
        for(std::size_t pos=0;pos<order.size();++pos) {
            auto& p=*order[pos];
            out.layers.push_back({p.owner,p.revisions,{},0,0,{}});
            auto& layer=out.layers.back();
            auto& status=layer.status;
            status.execution=Execution::Running;
            try {
                g.spend();
                auto& first=*order.front();
                if(!CellKey{p.owner,{},c}.identified() || p.owner.scene!=first.owner.scene ||
                   p.owner.project!=first.owner.project || !(p.revisions==first.revisions) ||
                   (pos && order[pos-1]->owner.surface==p.owner.surface) ||
                   (pos+1<order.size() && order[pos+1]->owner.surface==p.owner.surface))
                    throw std::invalid_argument("mixed snapshot or duplicate surface");
                if(!p.ready() && !oblique(p,c)) {
                    status.diagnostics=p.diagnostics;
                    partial(status,p.issue==Issue::InvalidInput?Cause::InvalidInput:Cause::Numeric,
                            "preparation unresolved");
                } else {
                    std::optional<FrameMap> frame;
                    std::optional<Oblique> certified;
                    Domain d;
                    Index start{},end{};
                    auto t=l.timings?Clock::now():Clock::time_point{};
                    if(oblique(p,c)){
                        certified.emplace(c,p,g,l);
                        start=certified->first;end=certified->last;
                    } else {
                        frame.emplace(c,g);
                        d=convert(fromPrepared(p,g,l),*frame,g,l);
                        XY lo=d.support.front().front(),hi=lo;
                        for(auto& v:d.support.front()) {
                            lo.x=std::min(lo.x,v.x); lo.y=std::min(lo.y,v.y);
                            hi.x=std::max(hi.x,v.x); hi.y=std::max(hi.y,v.y);
                        }
                        // Closed support. Cells touching only at the upper bound have zero area.
                        start={bound(lo.x,false),bound(lo.y,false)};
                        end={bound(hi.x,true),bound(hi.y,true)};
                    }
                    if(end.i<start.i || end.j<start.j) throw std::invalid_argument("empty envelope");
                    if((R(end.i)-start.i+1)*(R(end.j)-start.j+1)>left) throw Budget{};
                    if(l.timings) l.timings->envelope+=elapsed(t);
                    for(auto i=start.i;;++i) {
                        for(auto j=start.j;;++j) {
                            g.spend();
                            CellEvidence r{{p.owner,{i,j},c}};
                            auto available=l;
                            available.bytes-=out.retainedEstimate;
                            if(available.bytes<MiB) throw Budget{};
                            guarded(r,[&]{
                                if(certified)certified->evaluate(r,g,available);
                                else decide(r,*frame,d,g,available);
                            });
                            if(stop.load()) throw Cancel{};
                            if(!r.diagnostics.empty() && status.execution==Execution::Running)
                                partial(status,r.diagnostics.front().cause,"partial cell evidence");
                            if(r.existence==Existence::Discarded && r.diagnostics.empty()) ++layer.discarded;
                            else {
                                auto cost=bytes(r);
                                if(cost>l.bytes-out.retainedEstimate) throw Budget{};
                                out.retainedEstimate+=cost;
                                layer.cells.push_back(std::move(r));
                            }
                            ++layer.examined;
                            --left;
                            if(j==end.j) break;
                        }
                        if(i==end.i) break;
                    }
                }
                finish(status);
            } catch(const Unsupported&) {partial(status,Cause::Unsupported,"uncertified orientation");}
              catch(const Uncertified&) {partial(status,Cause::Numeric,"uncertified surface transform");}
              catch(const RangeError&) {partial(status,Cause::Numeric,"index outside int64");}
              catch(const Budget&) {partial(status,Cause::Resources,"surface budget exceeded");}
              catch(const std::invalid_argument& e) {partial(status,Cause::InvalidInput,e.what());}
            if(status.completeness!=Completeness::Complete)
                partial(out.status,status.diagnostics.back().cause,"incomplete surface");
        }
        if(stop.load()) throw Cancel{};
        finish(out.status);
    } catch(const Cancel&) {
        if(!out.layers.empty() && out.layers.back().status.execution==Execution::Running)
            partial(out.layers.back().status,Cause::Cancelled,"interrupted");
        partial(out.status,Cause::Cancelled,"interrupted");
    } catch(const Budget&) {partial(out.status,Cause::Resources,"layer storage");}
      catch(const std::bad_alloc&) {
        out.status.validation=Validation::Incomplete;
        out.status.execution=Execution::Failed;
        out.status.completeness=Completeness::Partial;
    }
    out.peakBits=g.peak;
    out.workUsed=l.work-g.remaining;
    return out;
}
} // namespace en::grid
