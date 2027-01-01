#include "Motion.h"
#include "Interior.h"
#include "detail/Rational.h"
#include "Enclosure.h"
#include <queue>
#include <algorithm>

namespace en::grid {
namespace {
using detail::R;
using V=detail::XY;
// A constructed horizontal edge has a fixed transverse span. Its other
// coordinates share one canonical expression, copied by value, never an ID.
struct EdgeProof {
    ConstructionPosition key;
    int axis;
    R lower,upper;
};
struct Line {V a,b;std::shared_ptr<const EdgeProof> proof{};};
bool undecided(const Line& edge,const V& p){
    if(!edge.proof)return false;
    auto& v=edge.proof->axis==0?p.x:p.y;
    return v>=edge.proof->lower&&v<=edge.proof->upper;
}
std::optional<Line> constructedEdge(const Prepared& p,size_t i){
    if(i>=4||p.bounds.size()!=4||!p.bounds[i]||!p.expressions[i]||!p.expressions[(i+1)%4])return {};
    auto a=*p.expressions[i],b=*p.expressions[(i+1)%4];
    if(a.terms.empty()||a.terms!=b.terms||a.base[1]!=b.base[1])return {};
    int k=a.base[0]==b.base[0]?0:2,along=2-k;
    if(a.base[k]!=b.base[k]||a.base[along]==b.base[along])return {};
    for(auto& term:a.terms)if(term.turns.size()!=1||term.turns[0].axis!=along)return {};
    auto key=a;key.base[along]=0;
    auto proof=std::make_shared<EdgeProof>(EdgeProof{key,k,R(p.bounds[i]->lower[k]),R(p.bounds[i]->upper[k])});
    // The representative is used for drawing/interpolation only. Identity
    // and sidedness use the expression and outward-rounded interval.
    R x=estimate(key)[k];
    proof->lower=std::min(proof->lower,x);proof->upper=std::max(proof->upper,x);
    auto point=[&](auto& v)->V{return k==0?V{x,R(v.base[2])}:V{R(v.base[0]),x};};
    return Line{point(a),point(b),proof};
}
V operator-(const V&a,const V&b){return {a.x-b.x,a.y-b.y};}
V along(Line l,R t){return {l.a.x+t*(l.b.x-l.a.x),l.a.y+t*(l.b.y-l.a.y)};}
R dot(V a,V b){return a.x*b.x+a.y*b.y;}
R cross(V a,V b){return a.x*b.y-a.y*b.x;}
R side(Line s,V p){return cross(s.b-s.a,p-s.a);}
R distance2(V p,Line s){
    V d=s.b-s.a,v=p-s.a;
    R length=dot(d,d),t=dot(v,d);
    if(t<=0)return dot(v,v);
    if(t>=length)return dot(p-s.b,p-s.b);
    return dot(v,v)-t*t/length;
}
// A translated horizontal disk sweeps a capsule. For disjoint segments
// the closest pair includes an endpoint, even in the parallel case.
bool touches(Line a,Line b,const R& radius2){
    if(b.proof){
        // Intersect the swept center bounding box with the entire enclosure.
        auto& e=*b.proof;
        auto close=[&](R u,R v,R low,R high){
            R d=std::max(R(low-std::max(u,v)),R(std::min(u,v)-high));
            return d<=0||d*d<=radius2;
        };
        return e.axis==0?
            close(a.a.x,a.b.x,e.lower,e.upper)&&close(a.a.y,a.b.y,std::min(b.a.y,b.b.y),std::max(b.a.y,b.b.y)):
            close(a.a.y,a.b.y,e.lower,e.upper)&&close(a.a.x,a.b.x,std::min(b.a.x,b.b.x),std::max(b.a.x,b.b.x));
    }
    if(side(a,b.a)*side(a,b.b)<0 && side(b,a.a)*side(b,a.b)<0)return true;
    return distance2(a.a,b)<=radius2||distance2(a.b,b)<=radius2||
           distance2(b.a,a)<=radius2||distance2(b.b,a)<=radius2;
}
// A local horizontal rectangle under yaw has orthogonal world axes. The
// interval bounds enclose their components, even when no single binary
// world outline represents the rotation. A disk must clear every bound.
struct RectangleProof {
    struct Axis { R lo,hi,scale; V lower,upper; };
    V origin;
    std::array<Axis,2> axes;
    bool contains(const V& p,const R& r2)const{
        auto delta=p-origin;
        for(auto& a:axes){
            R x1=delta.x*a.lower.x,x2=delta.x*a.upper.x;
            R z1=delta.y*a.lower.y,z2=delta.y*a.upper.y;
            R l=std::min(x1,x2)+std::min(z1,z2)-a.lo;
            R h=a.hi-std::max(x1,x2)-std::max(z1,z2);
            if(l<=0||h<=0||std::min(l*l,h*h)<=r2*a.scale*a.scale)return false;
        }
        return true;
    }
};
bool rectangleProofAvailable(const Prepared& p){
    if(p.issue!=Issue::Uncertain||!p.horizontal||!p.affine||!p.definition.cuts.empty()||
       p.affine->origin.lower!=p.affine->origin.upper)return false;
    const auto& ring=p.definition.points;
    if(ring.size()!=4)return false;
    for(size_t i=0;i<4;++i){
        auto& a=ring[i];auto& b=ring[(i+1)%4];
        if(a[1]!=b[1]||((a[0]==b[0])==(a[2]==b[2])))return false;
    }
    return true;
}
// Convex image of a rectangular face. The four inward half-planes
// enclose the original affine transform, including its roundoff bounds.
// A positive lower bound on every signed distance proves the entire disk.
// Rational interval arithmetic over the existing certified plane bounds.
// No comparison here depends on the display plane of a rotated support.
struct Span {
    R lo,hi;
    Span operator+(const Span& b)const{return {lo+b.lo,hi+b.hi};}
    Span operator-(const Span& b)const{return {lo-b.hi,hi-b.lo};}
    Span operator*(const Span& b)const{
        R a1=lo*b.lo,a2=lo*b.hi,a3=hi*b.lo,a4=hi*b.hi;
        return {std::min({a1,a2,a3,a4}),std::max({a1,a2,a3,a4})};
    }
    R squaredUpper()const{return std::max(R(lo*lo),R(hi*hi));}
};
struct RampInterior {
    Span dx,dz,constant;
    struct Limit {detail::Range a,b,c; R norm2;};
    std::array<Limit,4> sides;
    R minGrade,maxGrade;
    // Only the exact finite edge is checked by the common wall machinery.
    // The remaining three half-planes must contain the full swept disk.
    unsigned portals=0;
    bool contains(const V& p,const R& radius2)const{
        for(size_t i=0;i<sides.size();++i){
            if(portals&(1u<<i))continue;
            auto& side=sides[i];
            auto lower=[](const R& v,detail::Range coefficient)->R{
                return v*R(v<0?coefficient.hi:coefficient.lo);
            };
            R gap=lower(p.x,side.a)+lower(p.y,side.b)+R(side.c.lo);
            if(gap<=0||gap*gap<=radius2*side.norm2)return false;
        }
        return true;
    }
};
std::optional<RampInterior> rampInterior(const Prepared& p){
    using detail::Range;
    auto& r=p.definition.points;
    if(p.issue!=Issue::Uncertain||!p.enclosure||!p.affine||!p.definition.cuts.empty()||
       r.size()!=4||p.definition.anchor.empty())return {};
    const auto& plane=*p.enclosure;
    if(plane.lowerNormal[1]<=0&&plane.upperNormal[1]>=0)return {};
    auto square=[&](int k,bool upper)->R{
        R a=plane.lowerNormal[k],b=plane.upperNormal[k];
        if(!upper&&a<=0&&b>=0)return 0;
        return upper?std::max(a*a,b*b):std::min(a*a,b*b);
    };
    RampInterior proof;
    const Span reciprocal{R(1)/R(plane.upperNormal[1]),R(1)/R(plane.lowerNormal[1])};
    auto gradient=[&](int axis){
        return Span{-R(plane.upperNormal[axis]),-R(plane.lowerNormal[axis])}*reciprocal;
    };
    auto pointBounds=[&](int axis){return Span{R(plane.lowerPoint[axis]),R(plane.upperPoint[axis])};};
    proof.dx=gradient(0);proof.dz=gradient(2);
    proof.constant=pointBounds(1)-proof.dx*pointBounds(0)-proof.dz*pointBounds(2);
    proof.maxGrade=(square(0,true)+square(2,true))/square(1,false);
    proof.minGrade=(square(0,false)+square(2,false))/square(1,true);
    auto coord=[&](size_t i,int k){
        auto& m=*p.affine;
        Range value{m.origin.lower[k],m.origin.upper[k]};
        for(int j=0;j<3;j++)if(r[i][j]!=0)
            value=value+Range{m.axes[j].lower[k],m.axes[j].upper[k]}*detail::exact(r[i][j]);
        return value;
    };
    for(size_t i=0;i<4;i++){
        auto j=(i+1)%4;
        if(r[i][1]!=r[j][1]||((r[i][0]==r[j][0])==(r[i][2]==r[j][2])))return {};
        auto x=coord(i,0),z=coord(i,2);
        auto a=z+(-coord(j,2)),b=coord(j,0)+(-x);
        auto c=-(a*x+b*z);
        auto test=a*coord((i+2)%4,0)+b*coord((i+2)%4,2)+c;
        if(test.hi<0){a=-a;b=-b;c=-c;}
        else if(!(test.lo>0))return {};
        auto norm=a*a+b*b;
        if(!std::isfinite(norm.hi)||!std::isfinite(c.lo)||!std::isfinite(c.hi))return {};
        proof.sides[i]={a,b,c,R(norm.hi)};
    }
    return proof;
}
struct FloorShape {
    std::optional<RampInterior> ramp;
    std::optional<RectangleProof> rectangle;
    std::vector<Line> walls,cuts;
    bool positiveWinding=false;
    size_t holes=0;
    std::vector<size_t> contours;
    bool enabled=false,obstacleOnly=false;
    SlopeCheck grade;
    R x,z,y,nx,ny,nz,left,right,low,high,bottom,top;
    explicit FloorShape(const Prepared& p){
        if(!p.ready()&&!rectangleProofAvailable(p)){
            // Unresolved supports remain obstacles. Only an independent interior proof can supply sites.
            // Enclose every vertex from the certified affine frame, not the
            // rounded display polygon. Without bounds no isolation is safe.
            if(!p.affine||p.definition.points.empty())throw std::invalid_argument("Sin cotas seguras: "+p.definition.name);
            obstacleOnly=true;
            auto& m=*p.affine;
            std::array<R*,3> minima{&left,&bottom,&low},maxima{&right,&top,&high};
            for(auto& point:p.definition.points)for(int k=0;k<3;k++){
                R lo=m.origin.lower[k],hi=m.origin.upper[k];
                for(int j=0;j<3;j++){
                    R u=R(point[j])*m.axes[j].lower[k],v=R(point[j])*m.axes[j].upper[k];
                    lo+=std::min(u,v);hi+=std::max(u,v);
                }
                if(&point==&p.definition.points.front()||lo<*minima[k])*minima[k]=lo;
                if(&point==&p.definition.points.front()||hi>*maxima[k])*maxima[k]=hi;
            }
            ramp=rampInterior(p);
            if(ramp){
                obstacleOnly=false;
                // Representative for drawing and ranking only. Clearance uses
                // the complete height enclosure, never the midpoint plane.
                auto& e=*p.enclosure;
                auto mid=[](long double a,long double b)->R{return (R(a)+R(b))/2;};
                x=mid(e.lowerPoint[0],e.upperPoint[0]);y=mid(e.lowerPoint[1],e.upperPoint[1]);
                z=mid(e.lowerPoint[2],e.upperPoint[2]);nx=mid(e.lowerNormal[0],e.upperNormal[0]);
                ny=mid(e.lowerNormal[1],e.upperNormal[1]);nz=mid(e.lowerNormal[2],e.upperNormal[2]);
                for(size_t i=0;i<p.vertices.size();++i){
                    auto& first=p.vertices[i];auto& last=p.vertices[(i+1)%p.vertices.size()];
                    if(!first||!last||(*first)[1]!=(*last)[1])continue;
                    auto a=*first,b=*last;
                    if((a[0]==b[0])==(a[2]==b[2]))continue;
                    ramp->portals|=1u<<i;
                    positiveWinding=e.upperNormal[1]<0;
                    walls.push_back({{R(a[0]),R(a[2])},{R(b[0]),R(b[2])}});
                    // Anchor the representative on the proven horizontal line.
                    // Its transverse grade is never evidence of equality.
                    x=a[0];y=a[1];z=a[2];
                    if(a[0]==b[0])nz=0;else nx=0;
                    break;
                }
                for(size_t i=0;i<4;i++)if(auto wall=constructedEdge(p,i)){
                    if(!walls.empty()&&((walls.front().a.x==walls.front().b.x)!=(wall->a.x==wall->b.x)))continue;
                    positiveWinding=e.upperNormal[1]<0;
                    walls.push_back(*wall);
                    ramp->portals|=1u<<i;
                }
            }
            return;
        }
        if(!p.ready()){
            auto& proof=rectangle.emplace();
            auto& origin=p.affine->origin.lower;
            auto& h=*p.horizontal;
            auto& ring=p.definition.points;
            x=origin[0];z=origin[2];y=R(origin[1])+R(ring.front()[1])*h.sy;
            proof.origin={x,z};
            ny=1;nx=nz=0;bottom=top=y;
            left=right=x;low=high=z;
            for(int i:{0,2}){
                auto& axis=proof.axes[i/2];
                auto& basis=p.affine->axes[i];
                axis.scale=i==0?h.sx:h.sz;
                axis.lower={R(basis.lower[0]),R(basis.lower[2])};
                axis.upper={R(basis.upper[0]),R(basis.upper[2])};
                R a=std::min(ring[0][i],ring[2][i]),b=std::max(ring[0][i],ring[2][i]);
                axis.lo=a*axis.scale*axis.scale;axis.hi=b*axis.scale*axis.scale;
                auto extend=[&](R& lo,R& hi,const R& u,const R& v){
                    lo+=std::min({a*u,a*v,b*u,b*v});
                    hi+=std::max({a*u,a*v,b*u,b*v});
                };
                extend(left,right,axis.lower.x,axis.upper.x);
                extend(low,high,axis.lower.y,axis.upper.y);
            }
            return;
        }
        auto& n=p.plane->normal;auto& o=p.plane->through;
        x=o[0];z=o[2];y=o[1];nx=n[0];ny=n[1];nz=n[2];
        if(auto& coefficients=p.plane->exactNormal){
            nx=R(coefficients->at(0));ny=R(coefficients->at(1));nz=R(coefficients->at(2));
        }
        left=right=x;low=high=z;bottom=top=y;
        auto append=[&](auto& ring,auto& edges){
            for(size_t i=0;i<ring.size();++i){
                auto& m=ring[i];auto& k=ring[(i+1)%ring.size()];
                edges.push_back({{R(m[0]),R(m[2])},{R(k[0]),R(k[2])}});
                left=std::min(left,R(m[0]));right=std::max(right,R(m[0]));
                low=std::min(low,R(m[2]));high=std::max(high,R(m[2]));
                bottom=std::min(bottom,R(m[1]));top=std::max(top,R(m[1]));
            }
        };
        append(p.outline,walls);
        for(bool hole:{true,false})for(size_t i=0;i<p.cuts.size();++i)
            if(p.definition.cuts[i].hole==hole)contours.push_back(p.cuts[i].size());
        R winding=0;
        for(auto& edge:walls)winding+=cross(edge.a,edge.b);
        positiveWinding=winding>0;
        // Work on the derived boundary only. A collinear authoring vertex
        // inside one straight wall is not the end of the shared segment.
        auto raw=walls;
        walls.clear();
        for(size_t i=0;i<raw.size();++i){
            auto prev=raw[(i+raw.size()-1)%raw.size()],next=raw[i];
            if(side(prev,next.b)==0&&dot(prev.b-prev.a,next.b-next.a)>0)continue;
            if(!walls.empty())walls.back().b=next.a;
            walls.push_back(next);
        }
        if(!walls.empty())walls.back().b=walls.front().a;
        for(size_t i=0;i<p.cuts.size();++i)if(p.definition.cuts[i].hole)append(p.cuts[i],cuts);
        holes=cuts.size();
        for(size_t i=0;i<p.cuts.size();++i)if(!p.definition.cuts[i].hole){
            if(auto exact=p.exactCut(i))append(exact->points,cuts);
            else append(p.cuts[i],cuts);
        }
    }
    R height(V a)const{return y-((a.x-x)*nx+(a.y-z)*nz)/ny;}
    Span derivative(int axis)const{
        if(ramp)return axis==0?ramp->dx:ramp->dz;
        R v=-(axis==0?nx:nz)/ny;
        return {v,v};
    }
    Span heights(V p)const{
        if(!ramp){R h=height(p);return {h,h};}
        return ramp->constant+ramp->dx*Span{p.x,p.x}+ramp->dz*Span{p.y,p.y};
    }
    SlopeCheck slope(double degrees)const{
        R h=nx*nx+nz*nz,v=ny*ny;
        if(v==0)return {SlopeState::Uncertified,{},degrees};
        // The displayed angle is not used for eligibility. Compare the
        // exact squared gradient with certified bounds on tan²(maximum).
        R ratio=h/v;
        double display=double(std::atan(std::sqrt(ratio.convert_to<long double>()))*180/std::acos(-1.L));
        auto result=[&](bool allowed){
            return SlopeCheck{allowed?SlopeState::Within:SlopeState::Exceeds,display,degrees};
        };
        if(ramp){
            if(degrees==90)return result(true);
            if(degrees==0)return ramp->minGrade>0?result(false):SlopeCheck{SlopeState::Uncertified,display,degrees};
            auto rad=detail::radians(degrees);
            auto s=detail::series(rad,true),c=detail::series(rad,false);
            if(s.lo>0&&ramp->maxGrade*R(c.hi)*R(c.hi)<=R(s.lo)*R(s.lo))return result(true);
            if(c.lo>0&&ramp->minGrade*R(c.lo)*R(c.lo)>R(s.hi)*R(s.hi))return result(false);
            return {SlopeState::Uncertified,display,degrees};
        }
        if(h==0||degrees==90)return result(true);
        if(degrees==0)return result(false);
        if(degrees==30)return result(3*h<=v);
        if(degrees==45)return result(h<=v);
        if(degrees==60)return result(h<=3*v);
        auto angle=detail::radians(degrees);
        auto s=detail::series(angle,true),c=detail::series(angle,false);
        if(s.lo>0&&h*R(c.hi)*R(c.hi)<=v*R(s.lo)*R(s.lo))return result(true);
        if(c.lo>0&&h*R(c.lo)*R(c.lo)>v*R(s.hi)*R(s.hi))return result(false);
        return {SlopeState::Uncertified,display,degrees};
    }
    bool clear(Line path,const R& r2,const Line* portal=nullptr)const{
        if(ramp&&(!ramp->contains(path.a,r2)||!ramp->contains(path.b,r2)))return false;
        for(auto& cut:cuts)if(touches(path,cut,r2))return false;
        for(auto& edge:walls)if(&edge!=portal&&touches(path,edge,r2))return false;
        return true;
    }
};
struct Site {const FloorShape* floor; V p; R y;};
using Floors=std::map<Uuid,FloorShape>;
// Use the whole certified interval for each endpoint, even on diagonal sweeps.
bool reachesEnd(const Line& edge,Line path,const R& radius2){
    if(!edge.proof)return distance2(edge.a,path)<=radius2||distance2(edge.b,path)<=radius2;
    return touches(path,{edge.a,edge.a,edge.proof},radius2)||
           touches(path,{edge.b,edge.b,edge.proof},radius2);
}
bool sameElevation(const FloorShape& a,const FloorShape& b,Line t){
    for(auto& s:a.walls)if((s.proof||t.proof)&&side(s,t.a)==0&&side(s,t.b)==0)
        return s.proof&&t.proof&&s.proof->key==t.proof->key;
    if(t.proof)return false;
    return a.height(t.a)==b.height(t.a)&&a.height(t.b)==b.height(t.b);
}
// The footprint remains on the original support. Its closed boundary
// may touch a certified interior seam, never a gap, cut or free edge.
bool tangent(const FloorShape& f,const FloorShape& other,Line path,Line wall,const R& r2){
    if(!f.enabled||!other.enabled||!touches(path,wall,r2))return false;
    R a=side(wall,path.a),b=side(wall,path.b);
    V d=wall.b-wall.a;
    if(a*b<=0||undecided(wall,path.a)||undecided(wall,path.b))return false;
    if(!f.ramp&&!other.ramp&&std::min(a*a,b*b)!=r2*dot(d,d))return false;
    if(reachesEnd(wall,path,r2))return false;
    for(auto& t:other.walls)if(side(wall,t.a)*a>0)return false;
    for(auto& cut:other.cuts)if(touches(path,cut,r2))return false;
    for(auto& t:other.walls){
        if(side(wall,t.a)!=0||side(wall,t.b)!=0||!touches(path,t,r2))continue;
        if(reachesEnd(t,path,r2))continue;
        if((dot(d,t.b-t.a)>0)==(f.positiveWinding==other.positiveWinding))continue;
        if(sameElevation(f,other,t)&&other.clear(path,r2,&t))return true;
    }
    return false;
}
std::string obstruction(const Floors& floors,const FloorShape& f,Line path,const R& r2){
    // Convexity certifies the whole swept capsule from both endpoint disks.
    if(f.ramp&&(!f.ramp->contains(path.a,r2)||!f.ramp->contains(path.b,r2)))
        return "Disco fuera del interior certificado de la pendiente.";
    if(f.rectangle&&(!f.rectangle->contains(path.a,r2)||!f.rectangle->contains(path.b,r2)))
        return "Radio fuera del interior certificado del apoyo girado.";
    for(size_t i=0;i<f.cuts.size();++i)if(touches(path,f.cuts[i],r2))
        return i<f.holes?"La huella toca un hueco":"La huella toca una exclusión";
    for(auto& wall:f.walls)if(touches(path,wall,r2)){
        bool internal=false;
        for(auto& [id,other]:floors)if(&f!=&other&&tangent(f,other,path,wall,r2)){internal=true;break;}
        if(!internal)return "El radio no cabe junto al borde. Revisá el origen de la cuadrícula.";
    }
    return {};
}
bool inside(const std::vector<Line>&,V,size_t=0,size_t=SIZE_MAX);
bool material(const FloorShape& f,V p){
    if(!inside(f.walls,p))return false;
    size_t first=0;
    for(auto count:f.contours){
        if(inside(f.cuts,p,first,count))return false;
        first+=count;
    }
    return true;
}
// Exact clipping of an authored edge by the other support. Only open
// intervals of positive length can be portals. Never mutate either outline.
Span inwardDifference(const FloorShape& edge,const FloorShape& host,Line s){
    V d=s.b-s.a;
    R x=edge.positiveWinding?-d.y:d.y,z=edge.positiveWinding?d.x:-d.x;
    return (edge.derivative(0)-host.derivative(0))*Span{x,x}+
           (edge.derivative(2)-host.derivative(2))*Span{z,z};
}
std::vector<Line> interiorParts(const FloorShape& edge,const FloorShape& host,const Line& s){
    std::vector<Line> out;
    if(edge.obstacleOnly||host.obstacleOnly||s.proof||edge.rectangle||host.rectangle||
       host.ramp||!edge.ny||!host.ny||!sameElevation(edge,host,s))return out;
    // For an uncertain ramp only an independently proven, finite horizontal
    // portal is in walls without a symbolic proof. Its two heights are exact.
    if(edge.ramp){
        auto grade=inwardDifference(edge,host,s);
        if(grade.lo<=0&&grade.hi>=0)return out;
    }
    // Coincident planes overlap over an area, not just a seam. Preserve
    // the existing overlap diagnostic instead of inventing an interior edge.
    if(!edge.ramp&&edge.nx*host.ny==host.nx*edge.ny&&edge.nz*host.ny==host.nz*edge.ny)return out;
    V d=s.b-s.a;
    if(!dot(d,d))return out;
    std::set<R> split{0,1};
    for(auto edges:{&host.walls,&host.cuts,&edge.cuts})for(auto& t:*edges){
        auto e=t.b-t.a;
        auto denom=cross(d,e);
        if(!denom){
            if(side(s,t.a)==0)for(auto v:{t.a,t.b}){
                R u=dot(v-s.a,d)/dot(d,d);
                if(u>0&&u<1)split.insert(u);
            }
            continue;
        }
        R u=cross(t.a-s.a,e)/denom,v=cross(t.a-s.a,d)/denom;
        if(u>0&&u<1&&v>=0&&v<=1)split.insert(u);
    }
    for(auto i=split.begin(),j=std::next(i);j!=split.end();++i,++j){
        auto p=along(s,(*i+*j)/2);
        if(!material(host,p))continue;
        bool boundary=false;
        for(auto& t:host.walls)if(!distance2(p,t))boundary=true;
        if(!boundary)out.push_back({along(s,*i),along(s,*j)});
    }
    return out;
}
bool interiorPass(const FloorShape& edge,const FloorShape& host,const Line& s,Line path,const R& r2){
    if(!edge.enabled||!host.enabled||!touches(path,s,r2)||!edge.clear(path,r2,&s)||
       !host.clear(path,r2)||!material(host,path.a))return false;
    if(edge.obstacleOnly||host.obstacleOnly||!edge.ny||!host.ny)return false;
    if(inwardDifference(edge,host,s).lo<0)return false;
    for(auto& part:interiorParts(edge,host,s))
        if(touches(path,part,r2)&&!reachesEnd(part,path,r2))return true;
    return false;
}
// A planar support that is entirely below the swept disk cannot be a ceiling.
// The difference of the affine height fields attains its minimum on the
// capsule at one endpoint disk. Compare the squared gradient without sqrt.
bool underneath(const FloorShape& f,const FloorShape& other,Line path,const R& r2){
    if(!f.ny||!other.ny||f.obstacleOnly||other.obstacleOnly||f.rectangle||other.rectangle)return false;
    if(f.ramp||other.ramp){
        auto dx=f.derivative(0)-other.derivative(0),dz=f.derivative(2)-other.derivative(2);
        R limit=r2*(dx.squaredUpper()+dz.squaredUpper());
        for(auto p:{path.a,path.b}){
            R h=f.heights(p).lo-other.heights(p).hi;
            if(h<=0||h*h<=limit)return false;
        }
        return true;
    }
    R dx=f.nx/f.ny-other.nx/other.ny,dz=f.nz/f.ny-other.nz/other.ny;
    for(auto p:{path.a,path.b}){
        R h=f.height(p)-other.height(p);
        if(h<=0||h*h<=r2*(dx*dx+dz*dz))return false;
    }
    return true;
}
// A third patch can meet this seam from the same side as one active
// patch. Require its whole local half-plane to lie at or below that patch.
bool coveredBranch(const FloorShape& active,const FloorShape& third,Line path,const R& r2){
    if(!active.enabled||active.obstacleOnly||third.obstacleOnly||
       active.rectangle||third.rectangle||!active.ny||!third.ny)return false;
    for(auto& s:active.walls){
        if(!touches(path,s,r2)||reachesEnd(s,path,r2)||!active.clear(path,r2,&s))continue;
        V d=s.b-s.a;
        for(auto& t:third.walls){
            if(side(s,t.a)!=0||side(s,t.b)!=0||
               (dot(d,t.b-t.a)>0)!=(active.positiveWinding==third.positiveWinding)||
               !touches(path,t,r2)||reachesEnd(t,path,r2)||!third.clear(path,r2,&t)||
               !sameElevation(active,third,t))continue;
            auto diff=inwardDifference(active,third,s);
            if(diff.lo>0)return true;
        }
    }
    return false;
}
bool overhead(const Floors& floors,const Site& a,const Site& b,const Walker& profile){
    // Conservative broad phase for other supports. An unresolved overlap
    // is never used as permission to pass under a floor.
    for(auto& entry:floors){
        auto& f=entry.second;
        if(&f==a.floor||&f==b.floor)continue;
        if(f.left>std::max(a.p.x,b.p.x)+profile.radius||f.right<std::min(a.p.x,b.p.x)-profile.radius||
           f.low>std::max(a.p.y,b.p.y)+profile.radius||f.high<std::min(a.p.y,b.p.y)-profile.radius)continue;
        if(f.bottom>std::max(a.floor->ramp?a.floor->top:a.y,b.floor->ramp?b.floor->top:b.y)+profile.height||
           f.top<std::min(a.floor->ramp?a.floor->bottom:a.y,b.floor->ramp?b.floor->bottom:b.y))continue;
        R radius2=R(profile.radius)*R(profile.radius);
        if(underneath(*a.floor,f,{a.p,b.p},radius2)&&
           underneath(*b.floor,f,{a.p,b.p},radius2))continue;
        if(coveredBranch(*a.floor,f,{a.p,b.p},radius2)||coveredBranch(*b.floor,f,{a.p,b.p},radius2))continue;
        if(a.floor==b.floor){
            bool seam=false;
            for(auto& wall:a.floor->walls)if(tangent(*a.floor,f,{a.p,b.p},wall,R(profile.radius)*R(profile.radius))){
                seam=true;break;
            }
            if(seam)continue;
        }
        return true;
    }
    return false;
}
Point displayPoint(V v,R y){return {v.x.convert_to<double>(),y.convert_to<double>(),v.y.convert_to<double>()};}
void recordJunctions(const Floors& floors,Network& net,const Walker& w,const std::atomic_bool& stop){
    for(auto& [id,a]:floors)for(auto& [other,b]:floors){
        if(stop)return;
        if(id>=other||a.left>b.right||b.left>a.right||a.low>b.high||b.low>a.high)continue;
        for(auto& s:a.walls)for(auto& t:b.walls){
            if(side(s,t.a)!=0||side(s,t.b)!=0)continue;
            V d=s.b-s.a;
            R u=dot(t.a-s.a,d),v=dot(t.b-s.a,d);
            R lo=std::max(R(0),std::min(u,v)),hi=std::min(dot(d,d),std::max(u,v));
            if(lo>=hi)continue;
            auto& j=net.junctions[{id,other}];
            if(!sameElevation(a,b,t))continue;
            // On a crossing the interiors are on opposite sides. Two
            // overlapping outlines can share a line on the same side.
            if((a.positiveWinding==b.positiveWinding)==(v>u)){
                if(!j.level)j.obstacles.insert("Ambos apoyos quedan del mismo lado del borde. Revisá la superposición.");
                continue;
            }
            j.obstacles.clear();
            auto start=along(s,lo/dot(d,d));
            j.origin=displayPoint(start,a.height(start));j.level=true;
            auto mid=along(s,(lo+hi)/(2*dot(d,d)));
            j.middle=displayPoint(mid,a.height(mid));
        }
        for(auto edge:{&a,&b}){
            auto& host=edge==&a?b:a;
            for(auto& s:edge->walls)for(auto& part:interiorParts(*edge,host,s)){
                auto& j=net.junctions[{id,other}];
                auto m=along(part,R(1)/2);
                j.origin=displayPoint(part.a,edge->height(part.a));
                j.middle=displayPoint(m,edge->height(m));
                j.level=true;j.obstacles.clear();
            }
        }
        auto entry=net.junctions.find({id,other});
        if(entry==net.junctions.end())continue;
        auto& j=entry->second;
        if(!j.level&&j.obstacles.empty())j.obstacles.insert("Los bordes tienen alturas distintas.");
        if(!w.join||w.isolated.count(id)||w.isolated.count(other))j.obstacles.insert("Conexión desactivada en el perfil.");
        for(auto f:{&a,&b}){
            if(f->grade.state==SlopeState::Exceeds)j.obstacles.insert("Pendiente superior al máximo permitido.");
            if(f->grade.state==SlopeState::Uncertified)j.obstacles.insert("No se pudo certificar la pendiente frente al límite.");
        }
        net.junctions[{other,id}]=j;
    }
}
std::optional<Point> crossing(const Site& a,const Site& b,const R& r2,std::string& reason,
                              const Floors& floors,const Walker& profile){
    reason="El segmento entre centros no atraviesa el borde común.";
    Line path{a.p,b.p};
    for(auto edge:{a.floor,b.floor}){
        auto host=edge==a.floor?b.floor:a.floor;
        for(auto& s:edge->walls){
            R u=side(s,a.p),v=side(s,b.p);
            if(u*v>=0||((u>0)==edge->positiveWinding)!=(edge==a.floor))continue;
            auto q=along(path,u/(u-v));
            if(distance2(q,s)!=0||!interiorPass(*edge,*host,s,path,r2))continue;
            R y=edge->height(q);
            if(overhead(floors,{a.floor,a.p,std::min({a.y,b.y,y})},
                               {b.floor,b.p,std::max({a.y,b.y,y})},profile))continue;
            return displayPoint(q,edge->height(q));
        }
    }
    for(auto& s:a.floor->walls){
        R start=side(s,a.p),finish=side(s,b.p);
        if(start*finish>=0||undecided(s,path.a)||undecided(s,path.b))continue;
        V q=along(path,start/(start-finish));
        for(auto& t:b.floor->walls){
            if(side(s,t.a)!=0||side(s,t.b)!=0)continue;
            if(distance2(q,s)!=0||distance2(q,t)!=0)continue;
            // Equal affine heights at two distinct points prove equality
            // along the shared line. The capsule must clear both ends.
            if(undecided(t,path.a)||undecided(t,path.b))continue;
            if(!sameElevation(*a.floor,*b.floor,t)){
                reason="Los bordes tienen alturas distintas.";continue;
            }
            if(reachesEnd(s,path,r2)||
               reachesEnd(t,path,r2)){
                reason="El radio alcanza un extremo del borde común.";continue;
            }
            if(a.floor->clear(path,r2,&s)&&b.floor->clear(path,r2,&t)){
                R y=a.floor->height(q);
                // A crest or valley can extend beyond both endpoint heights.
                if((y>std::max(a.y,b.y)||y<std::min(a.y,b.y))&&
                   overhead(floors,{a.floor,a.p,std::min({a.y,b.y,y})},
                                   {b.floor,b.p,std::max({a.y,b.y,y})},profile)){
                    reason="Altura libre sin certificar en la unión.";continue;
                }
                return displayPoint(q,y);
            }
            reason="La huella alcanza otro borde durante el cruce.";
            for(auto f:{a.floor,b.floor})for(size_t k=0;k<f->cuts.size();++k)
                if(touches(path,f->cuts[k],r2))reason=k<f->holes?"La trayectoria toca un hueco.":"La trayectoria toca una exclusión.";
        }
    }
    return {};
}
}
std::set<size_t> interiorContacts(const Prepared& edge,const Prepared& host){
    std::set<size_t> result;
    if(!host.ready()||(!edge.ready()&&!rampInterior(edge)))return result;
    FloorShape a(edge),b(host);
    if(a.right<b.left||b.right<a.left||a.high<b.low||b.high<a.low)return result;
    for(size_t i=0;i<a.walls.size();++i)
        if(!interiorParts(a,b,a.walls[i]).empty())result.insert(i);
    return result;
}

Contact edgeContact(const Prepared& a,size_t i,const Prepared& b,size_t j){
    if(i>=a.vertices.size()||j>=b.vertices.size()||!a.enclosure||!b.enclosure)
        return Contact::Indeterminate;
    auto k=(i+1)%a.vertices.size(),l=(j+1)%b.vertices.size();
    auto winding=[](const Prepared& p){
        return p.enclosure->upperNormal[1]<0?1:p.enclosure->lowerNormal[1]>0?-1:0;
    };
    if(!winding(a)||!winding(b))return Contact::Indeterminate;
    if(!a.vertices[i]||!a.vertices[k]||!b.vertices[j]||!b.vertices[l]){
        auto s=constructedEdge(a,i),t=constructedEdge(b,j);
        if(s&&t&&s->proof->key==t->proof->key){
            V d=s->b-s->a;
            R u=dot(t->a-s->a,d),v=dot(t->b-s->a,d);
            return std::max(R(0),std::min(u,v))<std::min(dot(d,d),std::max(u,v))&&
                ((v>u)!=(winding(a)==winding(b)))?Contact::Certified:Contact::Incompatible;
        }
        if(a.bounds[i]&&a.bounds[k]&&b.bounds[j]&&b.bounds[l]){
            for(int d=0;d<3;d++){
                auto lo=[d](auto& p,auto& q){return std::min(p->lower[d],q->lower[d]);};
                auto hi=[d](auto& p,auto& q){return std::max(p->upper[d],q->upper[d]);};
                if(hi(a.bounds[i],a.bounds[k])<lo(b.bounds[j],b.bounds[l])||
                   hi(b.bounds[j],b.bounds[l])<lo(a.bounds[i],a.bounds[k]))return Contact::Incompatible;
            }
        }
        return Contact::Indeterminate;
    }
    auto x=*a.vertices[i],y=*a.vertices[k],u=*b.vertices[j],v=*b.vertices[l];
    auto proj=[](WidePoint p)->V{return {R(p[0]),R(p[2])};};
    Line line{proj(x),proj(y)};
    auto d=line.b-line.a;
    R length=dot(d,d),t=dot(proj(u)-line.a,d),s=dot(proj(v)-line.a,d);
    if(!length||side(line,proj(u))!=0||side(line,proj(v))!=0||
       std::max(R(0),std::min(t,s))>=std::min(length,std::max(t,s))||
       ((s>t)==(winding(a)==winding(b))))return Contact::Incompatible;
    auto level=[&](WidePoint p,const R& f){
        return (R(p[1])-R(x[1]))*length==(R(y[1])-R(x[1]))*f;
    };
    return level(u,t)&&level(v,s)?Contact::Certified:Contact::Incompatible;
}
namespace {
bool inside(const std::vector<Line>& ring,V p,size_t start,size_t count){
    bool in=false;
    for(size_t i=start;i<ring.size()&&i-start<count;++i){
        auto& edge=ring[i];
        if((edge.a.y>p.y)==(edge.b.y>p.y))continue;
        if((side(edge,p)>0)==(edge.b.y>edge.a.y))in=!in;
    }
    return in;
}
}
struct Exploration::State {
    Walker profile;
    Floors floors;
    std::map<Uuid,std::vector<size_t>> cuts;
    Uuid owner;
    V pos{};
    R radius2;
    std::string why;
    explicit State(const Walker& w):profile(w),radius2(R(w.radius)*R(w.radius)){}
    bool reject(std::string reason){why=std::move(reason);return false;}
    bool sweep(const Uuid& id,Line path,bool placing=false,bool preview=false){
        auto& f=floors.at(id);
        if(f.grade.state!=SlopeState::Within)return reject(f.grade.state==SlopeState::Exceeds?
            "Pendiente superior al máximo.":"Pendiente sin certificar.");
        if(f.ramp&&(!f.ramp->contains(path.a,radius2)||!f.ramp->contains(path.b,radius2)))
            return reject("Disco fuera del interior certificado de la pendiente.");
        if(f.ramp&&placing)for(auto& edge:f.walls){
            if(undecided(edge,path.a))return reject("Posición indeterminada sobre la unión.");
            R d=side(edge,path.a);
            if(d!=0&&(d>0)!=f.positiveWinding)return reject("Inicio fuera del apoyo.");
        }
        if(f.rectangle){
            if(!f.rectangle->contains(path.a,radius2)||!f.rectangle->contains(path.b,radius2))
                return reject("Radio fuera del interior certificado del apoyo girado.");
        }else if(placing&&!f.ramp){
            if(!inside(f.walls,path.a))return reject("Inicio fuera del apoyo.");
            size_t start=0;
            for(auto count:cuts.at(id)){
                if(inside(f.cuts,path.a,start,count))return reject("Inicio en hueco o exclusión.");
                start+=count;
            }
        }
        for(size_t i=0;i<f.cuts.size();++i)if(touches(path,f.cuts[i],radius2))
            return reject(i<f.holes?"Hueco":"Exclusión");
        const Line* wall=nullptr;
        for(auto& edge:f.walls)if(touches(path,edge,radius2)){
            if(undecided(edge,path.a)||undecided(edge,path.b))return reject("Posición indeterminada sobre la unión.");
            if(wall)return reject("La huella alcanza una esquina.");
            wall=&edge;
        }
        Uuid next=id;
        const FloorShape* neighbor=nullptr;
        R y0=f.height(path.a),y1=f.height(path.b);
        R low=std::min(y0,y1),high=std::max(y0,y1);
        if(wall){
            if(!f.enabled)return reject("Conexión desactivada.");
            if(reachesEnd(*wall,path,radius2))
                return reject("Extremo del borde.");
            // The disk can straddle a seam before and after the center crosses it.
            // Require one common straight interval, opposite interiors and clear
            // swept capsules on both sides, even while walking along the seam.
            for(auto& [key,g]:floors){
                if(&g==&f||!g.enabled)continue;
                for(auto& t:g.walls){
                    if(side(*wall,t.a)!=0||side(*wall,t.b)!=0||!touches(path,t,radius2))continue;
                    if((dot(wall->b-wall->a,t.b-t.a)>0)==(f.positiveWinding==g.positiveWinding))continue;
                    if(reachesEnd(t,path,radius2)||
                       !sameElevation(f,g,t)||!g.clear(path,radius2,&t))continue;
                    if(undecided(t,path.a)||undecided(t,path.b))continue;
                    if(neighbor){
                        if(coveredBranch(*neighbor,g,path,radius2))continue;
                        if(!coveredBranch(g,*neighbor,path,radius2))return reject("Unión ambigua.");
                    }
                    neighbor=&g;
                    R a=side(*wall,path.a),b=side(*wall,path.b);
                    if((b>0)!=f.positiveWinding&&b!=0){
                        next=key;
                        R seam=f.height(along(path,a/(a-b)));
                        y1=g.height(path.b);
                        low=std::min({y0,seam,y1});high=std::max({y0,seam,y1});
                    }
                }
            }
            if(!neighbor)for(auto& [key,g]:floors){
                if(&g==&f||!interiorPass(f,g,*wall,path,radius2))continue;
                if(neighbor)return reject("Unión interior ambigua.");
                neighbor=&g;
                R b=side(*wall,path.b);
                if(b!=0&&(b>0)!=f.positiveWinding)next=key;
            }
            if(!neighbor)return reject("Límite o unión incompatible con el perfil.");
        }
        if(!wall&&f.enabled){
            for(auto& [key,g]:floors)if(&g!=&f&&g.enabled)for(auto& s:g.walls){
                if(!touches(path,s,radius2)||!interiorPass(g,f,s,path,radius2))continue;
                R a=side(s,path.a),b=side(s,path.b);
                if(a!=0&&(a>0)==g.positiveWinding)continue;
                if(neighbor&&neighbor!=&g){
                    if(coveredBranch(*neighbor,g,path,radius2))continue;
                    if(!coveredBranch(g,*neighbor,path,radius2))return reject("Unión interior ambigua.");
                }
                neighbor=&g;
                if(b!=0&&(b>0)==g.positiveWinding)next=key;
            }
        }
        if(neighbor&&next!=id){
            y1=neighbor->height(path.b);
            low=std::min(low,y1);high=std::max(high,y1);
        }
        if(f.ramp){low=std::min(low,f.bottom);high=std::max(high,f.top);}
        if(neighbor&&neighbor->ramp){
            low=std::min(low,neighbor->bottom);high=std::max(high,neighbor->top);
        }
        // Conservative clearance over the entire segment, including the seam.
        for(auto& [key,g]:floors){
            if(&g==&f||&g==neighbor)continue;
            if(g.left>std::max(path.a.x,path.b.x)+profile.radius||g.right<std::min(path.a.x,path.b.x)-profile.radius||
               g.low>std::max(path.a.y,path.b.y)+profile.radius||g.high<std::min(path.a.y,path.b.y)-profile.radius||
               g.bottom>high+profile.height||g.top<low)continue;
            if(coveredBranch(f,g,path,radius2)||(neighbor&&coveredBranch(*neighbor,g,path,radius2)))continue;
            if(underneath(f,g,path,radius2)&&(!neighbor||underneath(*neighbor,g,path,radius2)))continue;
            return reject("Espacio vertical sin certificar.");
        }
        if(preview)return next==id;
        owner=next;pos=path.b;why.clear();return true;
    }
};
Exploration::Exploration(const std::vector<Prepared>& input,const Walker& w){
    if(!(w.radius>0&&w.height>0&&w.slope>=0&&w.slope<=90&&std::isfinite(w.radius+w.height)))
        throw std::invalid_argument("Perfil inválido.");
    state=std::make_unique<State>(w);
    for(auto& p:input){
        if(state->floors.count(p.owner.surface))throw std::invalid_argument("Apoyo duplicado");
        auto& f=state->floors.try_emplace(p.owner.surface,p).first->second;
        auto& sizes=state->cuts[p.owner.surface];
        for(bool hole:{true,false})for(size_t i=0;i<p.cuts.size();++i)
            if(p.definition.cuts[i].hole==hole)sizes.push_back(p.cuts[i].size());
        f.grade=f.slope(w.slope);
        f.enabled=w.join&&!w.isolated.count(p.owner.surface)&&f.grade.state==SlopeState::Within;
    }
}
Exploration::Exploration(const Exploration& source):state(std::make_unique<State>(*source.state)){}
Exploration::~Exploration()=default;
bool Exploration::place(const Uuid& id,double x,double z){
    if(!state->floors.count(id)||!std::isfinite(x)||!std::isfinite(z))return state->reject("Inicio no válido.");
    V p{R(x),R(z)};
    return state->sweep(id,{p,p},true);
}
bool Exploration::move(double dx,double dz){
    if(state->owner.empty()||!std::isfinite(dx)||!std::isfinite(dz))return state->reject("Elegí un inicio.");
    auto p=state->pos;
    return state->sweep(state->owner,{p,{p.x+R(dx),p.y+R(dz)}});
}
bool Exploration::resume(const Address& id,const Network& net){
    auto it=net.places.find(id);
    if(it==net.places.end()||!state->floors.count(id.first))
        return state->reject("Centro sin apoyo certificado.");
    const auto& c=it->second.center;
    V p{R(c.x.value),R(c.z.value)};
    if(state->floors.at(id.first).height(p)!=R(c.y.value))
        return state->reject("La altura del centro no coincide con el apoyo.");
    return state->sweep(id.first,{p,p},true);
}
std::optional<Address> Exploration::entry(const Network& net)const{
    state->why.clear();
    if(state->owner.empty()||!net.unavailable.empty())return {};
    // Rank in 3D using the exact center, never the rounded viewport point.
    auto& f=state->floors.at(state->owner);
    auto from=state->pos;
    auto height=f.height(from);
    std::vector<std::pair<R,Address>> options;
    for(auto& [id,place]:net.places)if(id.first==state->owner){
        const auto& c=place.center;
        V p{R(c.x.value),R(c.z.value)};
        R y(c.y.value);
        if(f.height(p)!=y)continue;
        auto d=p-from;
        options.emplace_back(dot(d,d)+(y-height)*(y-height),id);
    }
    std::sort(options.begin(),options.end());
    for(auto& option:options){
        const auto& c=net.places.at(option.second).center;
        V to{R(c.x.value),R(c.z.value)};
        if(state->sweep(state->owner,{from,to},false,true))return option.second;
    }
    return {};
}
Point Exploration::position()const{
    return displayPoint(state->pos,state->floors.at(state->owner).height(state->pos));
}
Uuid Exploration::surface()const{return state->owner;}
std::string Exploration::message()const{return state->why;}
const Step* Network::edge(const Address& a,const Address& b)const{
    auto it=places.find(a);
    if(it!=places.end())for(auto& e:it->second.edges)if(e.to==b)return &e;
    return nullptr;
}
Network buildNetwork(const std::vector<Prepared>& input,const Generation& result,const AccessMap& access,
                     const Walker& w,const std::atomic_bool& stop){
    Network net;
    for(auto& p:input)net.slopes[p.owner.surface]={SlopeState::Uncertified,{},w.slope};
    // A partial run is usable only for local geometric uncertainty.
    // Preserve all global failures, including cancellation and resource limits.
    auto local=[](const Status& s){
        return s.ready()||(s.currency==Currency::Unknown&&s.validation==Validation::Incomplete&&
            s.completeness==Completeness::Partial&&s.execution==Execution::Failed&&
            !s.diagnostics.empty()&&std::all_of(s.diagnostics.begin(),s.diagnostics.end(),[](auto& d){
                return d.cause==Cause::Numeric||d.cause==Cause::Unsupported;
            }));
    };
    if(stop||!local(result.status)||result.layers.size()!=input.size()||
       !std::all_of(result.layers.begin(),result.layers.end(),[&](auto& layer){
           return local(layer.status)&&std::any_of(input.begin(),input.end(),[&](auto& p){
               return p.owner.surface==layer.owner.surface&&p.owner.scene==layer.owner.scene&&p.owner.project==layer.owner.project&&p.revisions==layer.revisions;
           });
       })||!(w.radius>0&&w.height>0&&w.slope>=0&&w.slope<=90&&
        w.orthogonal>0&&w.diagonal>0)||!std::isfinite(w.radius+w.height+w.orthogonal+w.diagonal)){
        net.unavailable="Generación parcial o perfil no válido. Revisá los diagnósticos.";return net;
    }
    net.minimumCost=std::min(w.orthogonal,w.diagonal);
    R r2=R(w.radius)*R(w.radius);
    Floors floors;
    for(auto& p:input){
        if(!p.ready()&&(!p.affine||p.definition.points.empty())){
            net.unavailable="Sin cotas seguras: "+p.definition.name;return net;
        }
        floors.try_emplace(p.owner.surface,p);
        auto& f=floors.at(p.owner.surface);
        f.grade=f.slope(w.slope);
        if(f.ramp)net.issues[p.owner.surface].insert(f.walls.empty()?
            "Interior por intervalos · Uniones sin certificar":"Interior por intervalos · Borde exacto disponible");
        if(f.obstacleOnly)net.issues[p.owner.surface].insert("Plano sin certificar · Se conserva como posible interferencia");
        net.slopes[p.owner.surface]=f.grade;
        f.enabled=w.join&&!w.isolated.count(p.owner.surface)&&f.grade.state==SlopeState::Within;
    }
    recordJunctions(floors,net,w,stop);
    std::map<Address,Site> sites;
    std::map<Index,std::vector<Address>> at;
    for(auto& layer:result.layers){
        auto& f=floors.at(layer.owner.surface);
        if(f.obstacleOnly)continue;
        for(auto& c:layer.cells){
            if(stop)return {};
            Address id{layer.owner.surface,c.key.index};
            auto center=known(c.supported);
            std::optional<Center3> derived;
            if(f.ramp){
                center=nullptr;
                if(auto xy=cardinalXZ(c);xy&&c.bounds&&c.bounds->height){
                    R h=f.height({R(xy->first.value),R(xy->second.value)});
                    derived=Center3{xy->first,Fraction{h.str()},xy->second};
                    center=&*derived;
                }
            }
            if(!center&&f.rectangle){
                derived=cardinalInterior(c);
                if(derived&&R(derived->y.value)==f.y)center=&*derived;
            }
            auto it=access.cells.find(id);
            if(!center||c.existence!=Existence::Exists||!c.diagnostics.empty()||it==access.cells.end()||
               it->second.center!=CenterAccess::Clear){net.refused[id]="Centro bloqueado o sin certificar";continue;}
            if(f.grade.state!=SlopeState::Within){
                net.refused[id]=f.grade.state==SlopeState::Exceeds?"Pendiente superior al máximo permitido.":"Pendiente sin certificar.";
                continue;
            }
            Site a{&f,{R(center->x.value),R(center->z.value)},R(center->y.value)};
            auto issue=obstruction(floors,f,{a.p,a.p},r2);
            if(!issue.empty()){net.refused[id]=issue;continue;}
            if(overhead(floors,a,a,w)){net.refused[id]="Espacio vertical sin certificar";continue;}
            net.places.emplace(id,Place{displayPoint(a.p,a.y),{},*center});
            sites.emplace(id,a);at[id.second].push_back(id);
        }
    }
    // Orthogonal edges come first. Each diagonal requires two complete
    // compatible corner alternatives on the same pair of supports.
    for(int diagonal=0;diagonal<=(w.eight?1:0);++diagonal)for(auto& [id,a]:sites){
        if(stop)return {};
        auto [i,j]=id.second;
        for(int dx=-1;dx<=1;++dx)for(int dz=-1;dz<=1;++dz){
            if(std::abs(dx)+std::abs(dz)!=1+diagonal)continue;
            if((dx>0&&i==INT64_MAX)||(dx<0&&i==INT64_MIN)||(dz>0&&j==INT64_MAX)||(dz<0&&j==INT64_MIN))continue;
            auto group=at.find({i+dx,j+dz});
            if(group==at.end())continue;
            for(auto& dest:group->second){
                auto& b=sites.at(dest);
                auto pair=net.junctions.find({id.first,dest.first});
                auto reject=[&](const std::string& reason){
                    if(pair!=net.junctions.end())pair->second.obstacles.insert(reason);
                    else if(a.floor==b.floor)net.issues[id.first].insert(reason);
                };
                if(overhead(floors,a,b,w)){reject("Altura libre sin certificar frente a otro piso.");continue;}
                std::optional<Point> seam;
                if(a.floor==b.floor){
                    auto issue=obstruction(floors,*a.floor,{a.p,b.p},r2);
                    if(!issue.empty()){reject(issue);continue;}
                }else{
                    if(!w.join||w.isolated.count(id.first)||w.isolated.count(dest.first))continue;
                    std::string why;
                    seam=crossing(a,b,r2,why,floors,w);
                    if(!seam){reject(why);continue;}
                }
                auto compatible=[&](Index k){
                    for(auto& surface:{id.first,dest.first}){
                        Address mid{surface,k};
                        if(net.edge(id,mid)&&net.edge(mid,dest))return true;
                    }
                    return false;
                };
                if(diagonal&&(!compatible({i+dx,j})||!compatible({i,j+dz}))){
                    reject("Diagonal sin ambos pasos laterales compatibles.");continue;
                }
                net.places.at(id).edges.push_back({dest,diagonal?w.diagonal:w.orthogonal,seam});
                if(pair!=net.junctions.end())++pair->second.passages;
            }
        }
    }
    for(auto& [id,cause]:net.refused)net.issues[id.first].insert(cause);
    for(auto& [pair,j]:net.junctions)if(!j.passages&&j.obstacles.empty()){
        j.obstacles.insert("No hay centros vecinos compatibles. Revisá cobertura, origen y radio.");
        j.canAlign=j.level;
    }
    return net;
}
std::set<Address> Network::reachable(const Address& start)const{
    if(!places.count(start))return {};
    std::set<Address> seen{start};
    std::vector<Address> queue{start};
    for(size_t k=0;k<queue.size();++k)for(auto& e:places.at(queue[k]).edges)
        if(seen.insert(e.to).second)queue.push_back(e.to);
    return seen;
}
std::vector<Address> Network::route(const Address& start,const Address& goal)const{
    if(!places.count(start)||!places.count(goal))return {};
    using Entry=std::tuple<double,double,Address>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> open;
    std::map<Address,Address> parent;
    std::map<Address,double> best{{start,0}};
    open.emplace(0,0,start);
    while(!open.empty()){
        auto [estimate,g,id]=open.top();open.pop();
        if(g>best.at(id))continue;
        if(id==goal){
            std::vector<Address> path{id};
            while(path.back()!=start)path.push_back(parent.at(path.back()));
            std::reverse(path.begin(),path.end());return path;
        }
        for(auto& e:places.at(id).edges){
            double cost=g+e.cost;
            if(best.count(e.to)&&cost>=best.at(e.to))continue;
            best[e.to]=cost;parent[e.to]=id;
            auto [i,j]=e.to.second;
            auto h=std::max(std::abs((long double)i-goal.second.i),std::abs((long double)j-goal.second.j));
            open.emplace(cost+minimumCost*h,cost,e.to);
        }
    }
    return {};
}
}
