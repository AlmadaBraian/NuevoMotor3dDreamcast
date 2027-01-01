#include "Preparation.h"
#include "scene/Figures.h"
#include "Enclosure.h"
#include "detail/Rational.h"
#include <cmath>
#include <map>
#include <boost/multiprecision/cpp_int.hpp>
#include <limits>
#include <stdexcept>

namespace en::grid {
namespace {
using Real = long double;
struct Chain {
    std::vector<Transform> steps;
    std::vector<Uuid> ids;
    Issue issue=Issue::None;
};
Chain chain(const Scene& scene,const Origin& o) {
    Chain c;
    if (o.frame!=Frame::Scene && o.frame!=Frame::World && o.frame!=Frame::Entity &&
        o.frame!=Frame::Instance && o.frame!=Frame::ImportedNode) {
        c.issue=Issue::Unsupported;
        return c;
    }
    if (o.frame==Frame::Scene || o.frame==Frame::World) {
        if (!o.nodes.empty() || (o.frame==Frame::Scene && !o.entity.empty())) c.issue=Issue::InvalidInput;
        return c;
    }
    if (o.entity.empty() || (o.frame==Frame::ImportedNode)!=!o.nodes.empty()) {
        c.issue=Issue::InvalidInput;
        return c;
    }
    c.steps=o.nodes;
    try {
        for (auto id=o.entity;!id.empty();) {
            const auto& e=scene.entity(id);
            if (id==o.entity && (o.frame==Frame::Instance || o.frame==Frame::ImportedNode)) {
                if (e.instance.id.empty()) { c.issue=Issue::InvalidInput; return c; }
                c.steps.push_back(e.instance.offset);
            }
            c.steps.push_back(e.local);
            c.ids.push_back(id);
            id=e.parent;
        }
    } catch (const std::out_of_range&) { c.issue=Issue::InvalidInput; }
    for (const auto& t:c.steps)
        for (int i=0;i<3;++i)
            if (!std::isfinite(t.position[i]) || !std::isfinite(t.rotationDegrees[i]) ||
                !std::isfinite(t.scale[i]) || t.scale[i]<=0) c.issue=Issue::InvalidInput;
    return c;
}

// Track exact elementary steps under round-to-nearest. Rounded estimates
// remain inspectable but cannot enable a dependent property.
struct Arithmetic {
    Issue issue=Issue::None;
    Real add(Real x,Real y) {
        Real s=x+y, b=s-x;
        if (!std::isfinite(s)) issue=Issue::Unrepresentable;
        else if (issue==Issue::None && (x-(s-b))+(y-b)!=0) issue=Issue::CalculationLoss;
        return s;
    }
    Real mul(Real x,Real y) {
        Real p=x*y;
        if (!std::isfinite(p)) issue=Issue::Unrepresentable;
        else if (issue==Issue::None && x && y && (std::abs(p)<std::ldexp(std::numeric_limits<Real>::min(),
                 std::numeric_limits<Real>::digits*2) || std::fma(x,y,-p)!=0))
            issue=Issue::CalculationLoss;
        return p;
    }
    WidePoint apply(const Chain& c,Point source) {
        WidePoint p{source[0],source[1],source[2]};
        for (const auto& t:c.steps) {
            if(t.constructed)for(int i=0;i<3;i++)p[i]=add(p[i],-t.constructed->pivot[i]);
            for (int i=0;i<3;++i) p[i]=mul(p[i],t.scale[i]);
            for (int axis=0;axis<3;++axis) {
                int i=(axis+1)%3,j=(axis+2)%3;
                Real d=std::remainder(Real(t.rotationDegrees[axis]),360.L);
                Real x=p[i],y=p[j];
                if (!d || (!x && !y)) continue;
                if (d==90) { p[i]=-y; p[j]=x; }
                else if (d==-90) { p[i]=y; p[j]=-x; }
                else if (std::abs(d)==180) { p[i]=-x; p[j]=-y; }
                else {
                    Real a=d*std::acos(-1.L)/180;
                    p[i]=x*std::cos(a)-y*std::sin(a);
                    p[j]=x*std::sin(a)+y*std::cos(a);
                    issue=Issue::Uncertain;
                }
            }
            for (int i=0;i<3;++i) {
                if(t.constructed){
                    if(!t.constructed->terms.empty())issue=Issue::Uncertain;
                    p[i]=add(p[i],estimate(*t.constructed)[i]);
                }else p[i]=add(p[i],t.position[i]);
                if (!std::isfinite(p[i])) { issue=Issue::Unrepresentable; return p; }
            }
        }
        return p;
    }
    WidePoint normal(const std::vector<WidePoint>& r) {
        WidePoint n{};
        for (size_t k=2;k<r.size();++k) {
            WidePoint a{},b{};
            for (int j=0;j<3;++j) {
                a[j]=add(r[k-1][j],-r[0][j]);
                b[j]=add(r[k][j],-r[0][j]);
            }
            for (int j=0;j<3;++j) {
                int x=(j+1)%3,y=(j+2)%3;
                n[j]=add(n[j],add(mul(a[x],b[y]),-mul(a[y],b[x])));
            }
        }
        return n;
    }
};

// Bound the plane from the original outline, without differencing rounded
// world positions. Its oriented area vector transforms by the cofactor matrix.
std::optional<PlaneBounds> enclose(const Ring& r,const Chain& c) {
    using namespace detail;
    using Box=std::array<Range,3>;
    Box point{},normal{};
    for (int j=0;j<3;++j) point[j]=exact(r.front()[j]);
    for (size_t k=2;k<r.size();++k) {
        Box a{},b{};
        for (int j=0;j<3;++j) {
            a[j]=exact(r[k-1][j])+(-point[j]);
            b[j]=exact(r[k][j])+(-point[j]);
        }
        for (int j=0;j<3;++j) {
            int x=(j+1)%3,y=(j+2)%3;
            normal[j]=normal[j]+a[x]*b[y]+(-(a[y]*b[x]));
        }
    }
    for (const auto& t:c.steps) {
        for (int i=0;i<3;++i) {
            if(t.constructed)point[i]=point[i]+exact(-t.constructed->pivot[i]);
            point[i]=point[i]*exact(t.scale[i]);
            normal[i]=normal[i]*exact(t.scale[(i+1)%3])*exact(t.scale[(i+2)%3]);
        }
        for (int axis=0;axis<3;++axis) {
            Real d=std::remainder(Real(t.rotationDegrees[axis]),360.L);
            if (!d) continue;
            int i=(axis+1)%3,j=(axis+2)%3;
            auto angle=radians(d);
            Range a=series(angle,false), b=series(angle,true);
            for (Box* v:{&point,&normal}) {
                auto x=(*v)[i],y=(*v)[j];
                (*v)[i]=x*a+(-(y*b));
                (*v)[j]=x*b+y*a;
            }
        }
        if(t.constructed){
            auto& placement=*t.constructed;
            for(int i=0;i<3;i++)point[i]=point[i]+exact(placement.base[i]);
            for(auto& term:placement.terms){
                Box v{};
                for(int i=0;i<3;i++)v[i]=exact(term.vector[i]);
                for(auto turn:term.turns){
                    int i=(turn.axis+1)%3,j=(turn.axis+2)%3;
                    auto angle=radians(turn.degrees);
                    Range a=series(angle,false),b=series(angle,true),x=v[i],y=v[j];
                    v[i]=x*a+(-(y*b));v[j]=x*b+y*a;
                }
                for(int i=0;i<3;i++)point[i]=point[i]+v[i];
            }
        }else for (int i=0;i<3;++i) point[i]=point[i]+exact(t.position[i]);
    }
    PlaneBounds result{};
    for (int i=0;i<3;++i) {
        for (Real x:{point[i].lo,point[i].hi,normal[i].lo,normal[i].hi})
            if (!std::isfinite(x)) return {};
        result.lowerPoint[i]=point[i].lo;
        result.upperPoint[i]=point[i].hi;
        result.lowerNormal[i]=normal[i].lo;
        result.upperNormal[i]=normal[i].hi;
    }
    return result;
}

void stop(Prepared& r,Issue issue,std::string reason) {
    r.issue=issue;
    r.diagnostics.push_back({issue==Issue::InvalidInput ? Cause::InvalidInput : Cause::Numeric,
                             r.owner.surface,std::move(reason)});
}
// Retry only from the original, losslessly transformed dyadics.
void retryExact(Prepared& r,const Support& world,bool grid) {
    using Q=boost::multiprecision::cpp_rational;
    using V=std::array<Q,3>;
    auto normal=[](const Ring& ring){
        V n{};
        for(size_t k=0;k<ring.size();++k){
            auto& a=ring[k]; auto& b=ring[(k+1)%ring.size()];
            for(int i=0;i<3;++i){
                int x=(i+1)%3,y=(i+2)%3;
                n[i]+=Q(a[x])*b[y]-Q(a[y])*b[x];
            }
        }
        return n;
    };
    try { (grid?validateShape:validateLegacyShape)(world,false); }
    catch(const std::invalid_argument& e){ return stop(r,Issue::InvalidInput,e.what()); }
    V n=normal(world.points);
    if(n[1]==0) return stop(r,Issue::ZeroProjection,"Zero projection");
    auto coplanar=[&](const Ring& ring){
        for(auto& p:ring){
            Q d=0;
            for(int i=0;i<3;++i)d+=n[i]*(Q(p[i])-world.points.front()[i]);
            if(d!=0)return false;
        }
        return true;
    };
    if(!coplanar(world.points))return stop(r,Issue::Uncertain,"Nonplanar outline");
    Q twice=abs(n[1]);
    for(auto& cut:world.cuts) if(cut.hole){
        if(!coplanar(cut.points))return stop(r,Issue::Uncertain,"Hole off plane");
        twice-=abs(normal(cut.points)[1]);
    }
    if(twice<=0)return stop(r,Issue::Contradiction,"Invalid net area");
    WidePoint unit{};
    bool exact=true;
    for(int i=0;i<3;++i){
        Q v=n[i]/abs(n[1]);
        unit[i]=v.convert_to<Real>();
        if(!std::isfinite(unit[i]) || (!grid && Q(unit[i])!=v))
            return stop(r,Issue::Unrepresentable,"Normal needs rational coefficients");
        exact &= Q(unit[i])==v;
    }
    r.plane=Plane{r.outline.front(),unit};
    if(!exact)r.plane->exactNormal=std::array<std::string,3>{n[0].str(),n[1].str(),n[2].str()};
    Q area=twice/2;
    r.exactArea=area.str();
    Real a=area.convert_to<Real>();
    if(std::isfinite(a) && Q(a)==area) r.projectedArea=a;
}
// Positive scales and quarter turns are injective on a horizontal support.
// Re-evaluate the stored local exclusion, never a rounded world estimate.
ExactCut exactExclusion(const Support& s,const Cut& cut,const Chain& chain){
    if(chain.steps.size()!=1)return {};
    const auto& t=chain.steps.front();
    const auto yaw=std::remainder(t.rotationDegrees[1],360.);
    if(t.rotationDegrees[0]||t.rotationDegrees[2]||std::remainder(yaw,90.))return {};
    const double y=s.points.front()[1];
    for(auto& p:s.points)if(p[1]!=y)return {};
    auto ring=std::make_shared<detail::ExactRing>();
    using detail::R;
    for(auto& p:cut.points){
        if(p[1]!=y)return {};
        R x=R(p[0])*t.scale[0],z=R(p[2])*t.scale[2];
        if(yaw==90){std::swap(x,z);z=-z;}
        else if(yaw==-90){std::swap(x,z);x=-x;}
        else if(yaw){x=-x;z=-z;}
        ring->points.push_back({x+t.position[0],R(y)*t.scale[1]+t.position[1],z+t.position[2]});
    }
    return ring;
}

void build(Prepared& r,const Scene& scene,bool grid) {
    const auto& s=r.definition;
    auto c=chain(scene,{s.anchor.empty()?Frame::Scene:Frame::Entity,s.anchor});
    r.ancestors=c.ids;
    if (c.issue!=Issue::None) return stop(r,c.issue,"Invalid anchor or transform");
    try {
        if(!s.anchor.empty()&&s.source!="manual"){
            const auto& b=scene.entity(s.anchor).building;
            if(b&&b->figure)figures::checkDerived(*b->figure);
        }
        (grid?validateShape:validateLegacyShape)(s,false);
    }
    catch (const std::invalid_argument& e) { return stop(r,Issue::InvalidInput,e.what()); }

    r.enclosure=enclose(s.points,c);
    if(grid&&s.points.size()==4){
        for(auto point:s.points){
            Arithmetic a;
            auto value=a.apply(c,point);
            if(c.steps.size()==1){
                try{r.expressions[r.vertices.size()]=positionOf(c.steps.front(),point);}
                catch(const std::invalid_argument&){/* retain interval evidence */}
            }
            r.vertices.emplace_back();
            if(a.issue==Issue::None)r.vertices.back()=value;
            r.bounds.push_back(boundPoint(scene,{s.anchor.empty()?Frame::Scene:Frame::Entity,s.anchor},point));
        }
    }
    if(grid && r.enclosure){
        auto linear=c;
        for(auto& t:linear.steps){t.constructed.reset();t.position={0,0,0};}
        auto translation=enclose(Ring{Point{}},c);
        if(translation){
            Prepared::AffineBounds m{};
            m.origin={translation->lowerPoint,translation->upperPoint};
            Arithmetic verifier;
            auto origin=verifier.apply(c,Point{});
            if(verifier.issue==Issue::None)m.origin={origin,origin};
            bool valid=true;
            for(int k=0;k<3;++k){
                Point axis{};axis[k]=1;
                auto b=enclose(Ring{axis},linear);
                if(!b){valid=false;break;}
                m.axes[k]={b->lowerPoint,b->upperPoint};
            }
            if(valid)r.affine=m;
            if(valid && !c.steps.empty() && verifier.issue==Issue::None){
                Prepared::Horizontal h;
                Arithmetic proof;
                bool planar=true;
                for(const auto& t:c.steps){
                    // A nonuniform parent scale does not commute with yaw.
                    if(t.rotationDegrees[0] || t.rotationDegrees[2] ||
                       (h.yaw!=0 && t.scale[0]!=t.scale[2])){
                        planar=false;
                        break;
                    }
                    h.sx=proof.mul(h.sx,t.scale[0]);
                    h.sy=proof.mul(h.sy,t.scale[1]);
                    h.sz=proof.mul(h.sz,t.scale[2]);
                    h.yaw=proof.add(h.yaw,std::remainder(Real(t.rotationDegrees[1]),360.L));
                }
                if(planar && proof.issue==Issue::None)r.horizontal=h;
            }
        }
    }
    Support world=s;
    world.anchor.clear();
    Arithmetic transform;
    bool narrow=false;
    auto mapRing=[&](Ring& ring,const Uuid& id,bool projectRing) {
        std::vector<WidePoint> points;
        ProjectedRing projected{id,{}};
        for (auto& p:ring) {
            auto q=transform.apply(c,p);
            points.push_back(q);
            if (projectRing) projected.xz.push_back({q[0],q[2]});
            for (int j=0;j<3;++j) {
                if (!std::isfinite(q[j]) || std::abs(q[j])>std::numeric_limits<double>::max())
                    narrow=true;
                else {
                    p[j]=double(q[j]);
                    if (p[j]!=q[j]) narrow=true;
                }
            }
        }
        if (projectRing) r.projection.push_back(std::move(projected));
        return points;
    };
    r.outline=mapRing(world.points,s.id,true);
    for (size_t i=0;i<world.cuts.size();++i){
        auto& cut=world.cuts[i];
        bool eligible=grid&&!cut.hole&&!narrow&&transform.issue==Issue::None;
        r.cuts.push_back(mapRing(cut.points,cut.id,cut.hole));
        if(eligible&&(narrow||transform.issue==Issue::CalculationLoss)&&
           (transform.issue==Issue::None||transform.issue==Issue::CalculationLoss)){
            if(std::none_of(c.steps.begin(),c.steps.end(),[](auto& t){return bool(t.constructed);}))if(auto exact=exactExclusion(s,s.cuts[i],c)){
                r.exactCuts.resize(s.cuts.size());
                r.exactCuts[i]=std::move(exact);
                // Only this ring needed recovery. The world validation gate below
                // still rejects collapsed contours, crossings and contacts.
                narrow=false;
                transform.issue=Issue::None;
            }
        }
    }
    if (transform.issue!=Issue::None)
        return stop(r,transform.issue,"World estimates only; transform not certified");
    if (narrow){
        // Keep the original geometry and use the certified affine path.
        // A rounded world contour is only a validation gate, never input
        // to the clipping operation. Preserve legacy conversion diagnostics.
        if(grid && r.horizontal && r.affine){
            try{
                validateShape(evaluated(scene,s),true);
                return stop(r,Issue::Uncertain,"World conversion unsafe; use original affine coordinates");
            }catch(const std::invalid_argument&){
                return stop(r,Issue::UnsafeConversion,"World validation would lose coordinates");
            }
        }
        return stop(r,Issue::UnsafeConversion,"World validation would lose coordinates");
    }
    Arithmetic plane;
    auto n=plane.normal(r.outline);
    if (plane.issue!=Issue::None) return retryExact(r,world,grid);
    if (n==WidePoint{}) return stop(r,Issue::InvalidInput,"Degenerate plane");
    r.plane=Plane{r.outline.front(),n};
    try { (grid?validateShape:validateLegacyShape)(world,false); }
    catch (const std::invalid_argument& e) { return stop(r,Issue::InvalidInput,e.what()); }
    if (!n[1]) {
        r.projectedArea=0;
        return stop(r,Issue::ZeroProjection,"Zero XZ projection");
    }
    Arithmetic area;
    Real twice=std::abs(n[1]);
    for (size_t k=0;k<s.cuts.size();++k)
        if (s.cuts[k].hole) twice=area.add(twice,-std::abs(area.normal(r.cuts[k])[1]));
    Real value=area.mul(twice,.5L);
    if (area.issue!=Issue::None) return retryExact(r,world,grid);
    if (!(value>0)) return stop(r,Issue::Contradiction,"Inconsistent area after holes");
    r.projectedArea=value;
}
} // namespace

Evaluation evaluatePoint(const Scene& scene,const Origin& o,Point p) {
    for (auto x:p) if (!std::isfinite(x)) return {{},Issue::InvalidInput};
    auto c=chain(scene,o);
    if (c.issue!=Issue::None) return {{},c.issue};
    Arithmetic a;
    auto q=a.apply(c,p);
    return {q,o.inheritedLoss ? Issue::InheritedLoss : a.issue};
}

static std::vector<Prepared> prepareImpl(const Scene& scene,const Uuid& project,Revisions rev,bool grid) {
    std::vector<Prepared> out;
    std::map<Uuid,int> ids,holes,exclusions,levels;
    for (const auto& f:scene.space.floors) ++levels[f.id];
    for (const auto& s:scene.space.supports) {
        ++ids[s.id];
        for (const auto& cut:s.cuts) ++(cut.hole?holes:exclusions)[cut.id];
    }
    for (const auto& s:scene.space.supports) {
        auto& r=out.emplace_back();
        r.owner={project,scene.id(),s.id};
        r.definition=s;
        r.revisions=rev;
        bool invalid=project.empty() || s.id.empty() || ids[s.id]!=1 || s.name.empty() ||
            (!s.level.empty() && levels[s.level]!=1) ||
            (s.source!="manual" && s.source!="bounds" && s.source!="face");
        for (const auto& cut:s.cuts) {
            if (!cut.hole) r.exclusions.push_back({r.owner,cut.id});
            if (cut.id.empty() || (cut.hole?holes:exclusions)[cut.id]!=1) invalid=true;
        }
        if (invalid) stop(r,Issue::InvalidInput,"Invalid identity, level or source");
        else build(r,scene,grid);
    }
    return out;
}
std::vector<Prepared> prepare(const Scene& s,const Uuid& p,Revisions r){return prepareImpl(s,p,r,false);}
std::vector<Prepared> prepareCertified(const Scene& s,const Uuid& p,Revisions r){return prepareImpl(s,p,r,true);}
std::optional<PointBounds> boundPoint(const Scene& s,const Origin& o,Point p){
    auto c=chain(s,o);
    if(o.inheritedLoss || c.issue!=Issue::None)return {};
    for(auto x:p)if(!std::isfinite(x))return {};
    auto b=enclose(Ring{p},c);
    if(!b)return {};
    return PointBounds{b->lowerPoint,b->upperPoint};
}
} // namespace en::grid
