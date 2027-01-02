#include "Oblique.h"
#include <chrono>

namespace en::grid::detail {
namespace {
using V=Oblique::Vertex;
using Clock=std::chrono::steady_clock;
auto ns(Clock::time_point t){
    return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-t).count();
}
Range finite(Range x){
    if(!std::isfinite(x.lo)||!std::isfinite(x.hi)||x.lo>x.hi)throw Uncertified{};
    return x;
}
bool strict(Range r){return r.lo>0 || r.hi<0;}
// Ratio sin/cos on the four diagonals, zero outside this exact family.
int diagonalRatio(double degrees){
    if(degrees==45 || degrees==-135)return 1;
    if(degrees==-45 || degrees==135)return -1;
    return 0;
}
Range diff(Range a,Range b){return a+(-b);}
Range cross(V a,V b,V p){
    return diff(diff(b.x,a.x)*diff(p.z,a.z),diff(b.z,a.z)*diff(p.x,a.x));
}
R mid(Range v){finite(v);return (R(v.lo)+R(v.hi))/2;}
// Exact cancellations in a chain can leave subnormal interval endpoints
// around zero. Choose an enclosed witness coefficient for the homotopy.
// The original endpoints remain authoritative for every predicate.
R coefficient(Range v){
    finite(v);
    if(v.lo<=0 && v.hi>=0)return 0;
    return mid(v);
}
IntervalValue interval(const R& lo,const R& hi,Guard& g){
    if(lo>hi)throw Uncertified{};
    g.check(lo);g.check(hi);
    return {{lo.str()},{hi.str()}};
}
IntervalValue interval(Range v,Guard& g){
    finite(v);return interval(R(v.lo),R(v.hi),g);
}
Range at(const PointBounds& a,int k){return {a.lower[k],a.upper[k]};}
bool outside(Range a,Range b,Real lo,Real hi){
    return std::max(a.hi,b.hi)<lo || std::min(a.lo,b.lo)>hi;
}
// A ray is used only for the cell interior, never to promote an
// ambiguous contact to a known boundary. The exact path handles cardinals.
std::optional<bool> inside(const std::vector<V>& ring,V p){
    auto a=ring.back();
    bool odd=false;
    for(auto b:ring){
        if(std::max(a.x.hi,b.x.hi)>=p.x.lo && !outside(a.z,b.z,p.z.lo,p.z.hi)){
            auto y=diff(a.z,p.z),z=diff(b.z,p.z);
            if(!strict(y)||!strict(z))return {};
            if((y.lo>0)!=(z.lo>0)){
                auto d=cross(a,b,p);
                if(!strict(d))return {};
                if((d.lo>0)==(z.lo>0))odd=!odd;
            }
        }
        a=b;
    }
    return odd;
}
void requirePlanar(const Support& s,Guard& g){
    using Triple=std::array<R,3>;
    auto delta=[&](Point p){
        Triple t;
        for(int i=0;i<3;++i)t[i]=R(p[i])-s.points.front()[i];
        return t;
    };
    Triple n{};
    auto a=delta(s.points[1]);
    for(size_t k=2;k<s.points.size() && n==Triple{};++k){
        auto b=delta(s.points[k]);
        for(int i=0;i<3;++i){
            int j=(i+1)%3,l=(i+2)%3;
            n[i]=a[j]*b[l]-a[l]*b[j];
            g.check(n[i]);
        }
    }
    if(n==Triple{})throw Uncertified{};
    auto test=[&](const Ring& r){
        for(auto p:r){
            auto t=delta(p);
            R d=n[0]*t[0]+n[1]*t[1]+n[2]*t[2];
            g.check(d);
            if(d!=0)throw Uncertified{};
        }
    };
    test(s.points);
    for(auto& cut:s.cuts)if(cut.hole)test(cut.points);
}
}
Oblique::Oblique(const Context& c,const Prepared& p,Guard& g,const Limits& l):source(p.definition){
    auto& s=p.definition;
    if(!p.enclosure || !p.affine || s.id!=p.owner.surface || s.points.size()<3)
        throw Uncertified{};
    edges=s.points.size();
    for(auto& cut:s.cuts)if(cut.hole)edges+=cut.points.size();
    if(edges>std::min<size_t>(512,l.vertices)||l.bits>16384 ||
       l.bytes<(1u<<20) || edges*edges*(128+l.bits/4)>l.bytes)throw Budget{};
    g.spend(edges*edges);
    validateGridShape(s,false);
    requirePlanar(s,g);
    plane=*p.enclosure;
    if(!strict({plane.lowerNormal[1],plane.upperNormal[1]}))throw Uncertified{};
    auto& m=*p.affine;
    if(p.vertices.size()==4&&s.cuts.empty()&&std::remainder(c.signedDegrees(),90.)==0){
        for(size_t i=0;i<4;i++)if(auto point=p.vertices[i]){
            R x=(R((*point)[0])-c.origin().x)/c.side(),z=(R((*point)[2])-c.origin().z)/c.side();
            for(int n=0;n<(int(c.signedDegrees()/90)+4)%4;n++){R prev=x;x=z;z=-prev;}
            g.check(x);g.check(z);
            exactCorners[i]=XY{x,z};
        }
    }
    auto d=radians(c.signedDegrees());
    cs=series(d,false); sn=series(d,true);
    if(c.signedDegrees()==0){cs=exact(1);sn=exact(0);}
    const auto angle=std::abs(c.signedDegrees());
    const bool halfSin=angle==30 || angle==150;
    const bool halfCos=angle==60 || angle==120;
    if(halfSin)sn=exact(c.signedDegrees()>0?.5L:-.5L);
    if(halfCos)cs=exact(angle==60?.5L:-.5L);
    R co=mid(cs),si=mid(sn),side=c.side();
    const int ratio=diagonalRatio(c.signedDegrees());
    if(ratio){
        auto pos=ratio>0?sn:-sn;
        co=mid({std::max(pos.lo,cs.lo),std::min(pos.hi,cs.hi)});
        si=ratio>0?co:-co;
    }
    nominal=side*side; g.check(nominal);
    int quarter=0;
    if(p.horizontal && m.origin.lower==m.origin.upper &&
       m.origin.lower[0]==c.origin().x && m.origin.lower[2]==c.origin().z){
        R turns=(R(p.horizontal->yaw)+R(c.signedDegrees()))/90;
        g.check(turns);
        if(denominator(turns)==1){
            quarter=(numerator(turns)%4).convert_to<int>();
            rationalFrame=true;
        }
    }
    if(s.anchor.empty() || p.horizontal){
        if(std::all_of(s.points.begin(),s.points.end(),[&](const auto& v){return v[1]==s.points.front()[1];})){
            R y=s.points.front()[1];
            if(p.horizontal)y=y*R(p.horizontal->sy)+R(m.origin.lower[1]);
            g.check(y);
            constantHeight=y;
        }
    }
    if(s.anchor.empty()){
        witnessScale=co*co+si*si;
    }
    Real minX=HUGE_VALL,maxX=-HUGE_VALL,minZ=minX,maxZ=maxX;
    R radius=0;
    // One affine witness for every vertex and hole. Never snap individual
    // vertices. Its homotopy to the actual map preserves incidence provided
    // the restriction to the support plane remains nonsingular.
    auto append=[&](const Ring& path,Rings& dest){
        auto& r=rings.emplace_back();
        auto& w=dest.emplace_back();
        for(auto v:path){
            auto world=[&](int k,double origin){
                Range x=diff(at(m.origin,k),exact(origin));
                R q=coefficient(at(m.origin,k))-R(origin);
                for(int i=0;i<3;++i){
                    x=x+at(m.axes[i],k)*exact(v[i]);
                    q+=coefficient(at(m.axes[i],k))*R(v[i]);
                }
                g.check(q);
                return std::make_pair(x,q);
            };
            auto [x,u]=world(0,c.origin().x);
            auto [z,t]=world(2,c.origin().z);
            V a{finite(quotient(cs*x+sn*z,c.side())),finite(quotient(diff(cs*z,sn*x),c.side()))};
            XY b{(co*u+si*t)/side,(co*t-si*u)/side};
            if(rationalFrame){
                R X=R(v[0])*R(p.horizontal->sx)/side;
                R Z=R(v[2])*R(p.horizontal->sz)/side;
                for(int n=0;n<(quarter+4)%4;++n){R prev=X;X=Z;Z=-prev;}
                auto encloseExact=[&](const R& q){
                    g.check(q);
                    Real t=q.convert_to<Real>();
                    if(!std::isfinite(t))throw Uncertified{};
                    return Range{R(t)>q?down(t):t,R(t)<q?up(t):t};
                };
                b={X,Z};
                a={encloseExact(X),encloseExact(Z)};
            }
            // An axis vertex may lose the irrational term entirely. Keep a
            // singleton only if the rational result round-trips exactly.
            if(s.anchor.empty() && (halfSin || halfCos)){
                auto singleton=[](Range& bound,const R& q){
                    auto value=q.convert_to<Real>();
                    if(std::isfinite(value) && R(value)==q)bound=exact(value);
                };
                if((halfSin && u==0)||(halfCos && t==0))singleton(a.x,b.x);
                if((halfSin && t==0)||(halfCos && u==0))singleton(a.z,b.y);
            }
            // The image of the local origin is independent of the linear part.
            if(v==Point{} && m.origin.lower==m.origin.upper){
                if(u==0 && t==0)a={exact(0),exact(0)};
                else if(c.signedDegrees()==0 && t==0)a.z=exact(0);
            }
            // Exact cancellations at unanchored diagonal orientations.
            if(s.anchor.empty() && ratio){
                if(b.x==0 && u==(ratio>0?-t:t))a.x=exact(0);
                if(b.y==0 && t==(ratio>0?u:-u))a.z=exact(0);
            }
            auto check=[&](Range val,const R& q){
                g.check(q);
                if(R(val.lo)>q || R(val.hi)<q || std::max(std::abs(val.lo),std::abs(val.hi))>=0x1p51L)
                    throw Uncertified{};
                // A wider upper bound on displacement also bounds a swept strip.
                R width=std::max(0x1p-512L,up(val.hi-val.lo));
                radius=std::max(radius,width);
            };
            check(a.x,b.x);check(a.z,b.y);
            r.push_back(a);w.push_back(b);
            minX=std::min(minX,a.x.lo);maxX=std::max(maxX,a.x.hi);
            minZ=std::min(minZ,a.z.lo);maxZ=std::max(maxZ,a.z.hi);
        }
    };
    append(s.points,shell);
    for(auto& h:s.cuts)if(h.hole)append(h.points,holes);
    bool rank=false;
    for(auto v:rings.front())if(strict(cross(rings[0][0],rings[0][1],v)))rank=true;
    if(!rank)throw Uncertified{};
    // Within a unit square each swept edge lies in a strip of width
    // <=4*radius along its minor axis (dominant-axis slope <=1).
    error=4*radius*edges;g.check(error);
    first={int64_t(std::floor(minX)),int64_t(std::floor(minZ))};
    last={int64_t(std::ceil(maxX))-1,int64_t(std::ceil(maxZ))-1};
}
void Oblique::evaluate(CellEvidence& r,Guard& g,const Limits& l) const {
    auto& c=r.key.context;
    auto k=r.key.index;
    if(k.i<=-INT64_C(4503599627370496)||k.i>=INT64_C(4503599627370496)||
       k.j<=-INT64_C(4503599627370496)||k.j>=INT64_C(4503599627370496))throw Uncertified{};
    auto metrics=l.timings;
    auto start=Clock::now();
    auto storage=std::make_shared<CertifiedBounds>();
    r.bounds=storage;
    auto& bounds=*storage;
    r.nominal=Fraction{nominal.str()};
    Real i=k.i,j=k.j;
    V center{exact(i+.5L),exact(j+.5L)};
    auto u=center.x*exact(c.side()),v=center.z*exact(c.side());
    auto x=finite(exact(c.origin().x)+diff(cs*u,sn*v));
    auto z=finite(exact(c.origin().z)+sn*u+cs*v);
    auto pt=[&](int a){return Range{plane.lowerPoint[a],plane.upperPoint[a]};};
    auto n=[&](int a){return Range{plane.lowerNormal[a],plane.upperNormal[a]};};
    auto y=diff(pt(1),(n(0)*diff(x,pt(0))+n(2)*diff(z,pt(2)))*
                       Range{down(1/n(1).hi),up(1/n(1).lo)});
    // Avoid subnormal endpoint blowup: widen around zero to a dyadic
    // enclosure within the output budget. Never use it in a predicate.
    auto output=[&](Range t){
        auto unit=std::ldexp(1.L,-int(std::min<size_t>(l.bits/2,1024)));
        if(std::abs(t.lo)<unit)t.lo=-unit;
        if(std::abs(t.hi)<unit)t.hi=unit;
        return interval(t,g);
    };
    if(constantHeight){
        bounds.height=interval(*constantHeight,*constantHeight,g);
        r.height=bounds.height->lower;
    }else bounds.height=output(y);
    bounds.x=output(x);bounds.z=output(z);
    if(metrics)metrics->plane+=ns(start);
    g.spend(edges);
    start=Clock::now();
    auto in=inside(rings.front(),center);
    if(in){
        r.center=*in?SupportClass::Interior:SupportClass::Outside;
        if(*in)for(size_t n=1;n<rings.size();++n){
            auto h=inside(rings[n],center);
            if(!h){in.reset();r.center=Indeterminate{Cause::Numeric};break;}
            if(*h){r.center=SupportClass::Hole;in=false;break;}
        }
    }
    // On diagonal orientations, equal half-index terms cancel on one
    // world axis. Prove boundary incidence on an axis-aligned input edge.
    const int sign=diagonalRatio(c.signedDegrees());
    if(!in && source.anchor.empty() && sign){
        auto on=[&](const Ring& ring){
            auto a=ring.back();
            for(auto b:ring){
                auto spans=[](double p,double q,Range t){
                    return std::min(p,q)<t.lo && std::max(p,q)>t.hi;
                };
                if(i+.5L==sign*(j+.5L) && a[0]==c.origin().x && b[0]==a[0] && spans(a[2],b[2],z))
                    return true;
                if(j+.5L==-sign*(i+.5L) && a[2]==c.origin().z && b[2]==a[2] && spans(a[0],b[0],x))
                    return true;
                a=b;
            }
            return false;
        };
        if(on(source.points)){in=true;r.center=SupportClass::OuterBoundary;}
        for(auto& h:source.cuts)if(h.hole && on(h.points)){
            in=false;r.center=SupportClass::HoleBoundary;
        }
    }
    if(metrics)metrics->center+=ns(start);
    start=Clock::now();
    V corners[]={{{i,i},{j,j}},{{i+1,i+1},{j,j}},{{i,i},{j+1,j+1}},{{i+1,i+1},{j+1,j+1}}};
    bool boundary=false,stable=true;
    // On diagonals without an anchor the witness differs only by a positive
    // uniform scale about (0,0). Lines through that point are invariant.
    const bool diagonal=source.anchor.empty() && sign;
    size_t pathIndex=0, candidates=0;
    bool bisector=false;
    for(auto& path:rings){
        auto& loop=pathIndex?holes[pathIndex-1]:shell.front();
        ++pathIndex;
        size_t index=0;
        auto a=path.back();
        for(auto b:path){
            auto& A=index?loop[index-1]:loop.back();
            auto& B=loop[index++];
            if(!outside(a.x,b.x,i,i+1) && !outside(a.z,b.z,j,j+1)){
                bool radial=false;
                // For other angles only the origin itself stays fixed.
                const bool atOrigin=(i==0 || i==-1) && (j==0 || j==-1);
                if(diagonal || (source.anchor.empty() && atOrigin)){
                    g.spend();
                    R determinant=A.x*B.y-A.y*B.x;
                    g.check(determinant);
                    radial=determinant==0;
                }
                auto incident=[&](V point){
                    if(!radial || (!diagonal && (point.x.lo!=0 || point.z.lo!=0)))return false;
                    R value=(B.x-A.x)*R(point.z.lo)-(B.y-A.y)*R(point.x.lo);
                    g.check(value);
                    return value==0;
                };
                int signs=0;
                bool corner=false;
                for(auto p:corners){
                    auto t=cross(a,b,p);
                    if(t.lo>0)++signs;
                    else if(t.hi<0)--signs;
                    else if(!outside(a.x,b.x,p.x.lo,p.x.hi)&&!outside(a.z,b.z,p.z.lo,p.z.hi))
                    {
                        // An endpoint fixed at the corner cannot cross it.
                        // Its other endpoint must stay in a strict quadrant.
                        auto fixed=[&](V v,V other){
                            return v.x.lo==p.x.lo && v.x.hi==p.x.lo &&
                                   v.z.lo==p.z.lo && v.z.hi==p.z.lo &&
                                   strict(diff(other.x,p.x)) && strict(diff(other.z,p.z));
                        };
                        if(!incident(p)&&!fixed(a,b)&&!fixed(b,a))corner=true;
                    }
                }
                if(std::abs(signs)!=4){
                    ++candidates;
                    bisector=incident(center);
                    boundary=true;
                    if(corner)stable=false;
                }
            }
            auto straddles=[](Range q,Real m){return q.lo!=q.hi && q.lo<=m && q.hi>=m;};
            if(!outside(b.x,b.x,i,i+1)&&!outside(b.z,b.z,j,j+1) &&
               (straddles(b.x,i)||straddles(b.x,i+1)||straddles(b.z,j)||straddles(b.z,j+1)))
                stable=false;
            a=b;
        }
    }
    if(metrics)metrics->verificationAndComponents+=ns(start);
    auto finishExact=[&](bool live){
        r.area=Fraction{live?nominal.str():"0"};
        r.coverage=Fraction{live?"1":"0"};
        r.full=live;
        r.existence=live?Existence::Exists:Existence::Discarded;
        ComponentsEvidence comp;
        if(live){
            comp.areas.push_back({nominal.str()});comp.owners.push_back(0);
            comp.uniqueArea=comp.areas.front();
        }
        r.components=std::move(comp);
    };
    if(!boundary && in){finishExact(*in);return;}
    // A cell can share an entire side with the fixed edge of a tilted
    // rectangle. Prove inclusion in all four half-planes independently
    // of the rounded witness used by the general overlay.
    if(in&&*in&&edges==4&&rings.size()==1&&
       std::any_of(exactCorners.begin(),exactCorners.end(),[](auto& p){return bool(p);})){
        const auto& ring=rings.front();
        auto full=[&]{
            int orientation=0;
            for(int a=0;a<4;a++){
                int b=(a+1)%4;
                auto turn=cross(ring[a],ring[b],ring[(a+2)%4]);
                if(!strict(turn))return false;
                int sign=turn.lo>0?1:-1;
                if(orientation&&orientation!=sign)return false;
                orientation=sign;
                for(auto q:corners){
                    g.spend();
                    auto d=cross(ring[a],ring[b],q);
                    if(sign>0?d.lo>=0:d.hi<=0)continue;
                    if(!exactCorners[a]||!exactCorners[b])return false;
                    auto& u=*exactCorners[a];auto& v=*exactCorners[b];
                    R area=(v.x-u.x)*(R(q.z.lo)-u.y)-(v.y-u.y)*(R(q.x.lo)-u.x);
                    g.check(area);
                    if(area*sign<0)return false;
                }
            }
            return true;
        };
        if(full()){finishExact(true);return;}
    }
    if(!in)r.center=Indeterminate{Cause::Numeric};
    if(!stable && !rationalFrame){
        // No topology claim. Only an interior center proves positive area.
        if(in && c.policy()==Policy::Center)
            r.existence=*in?Existence::Exists:Existence::Discarded;
        throw Uncertified{};
    }
    start=Clock::now();
    auto shift=[&](Rings a){
        for(auto& ring:a)for(auto& p:ring){p.x-=k.i;p.y-=k.j;}
        return a;
    };
    auto s=shift(shell),h=shift(holes);
    auto faces=overlay(s,h,g);
    if(metrics)metrics->overlay+=ns(start);
    start=Clock::now();
    auto proof=verify(s,h,faces,g,std::min(l.componentBands,l.bytes/(128+l.bits/4)));
    if(metrics)metrics->verificationAndComponents+=ns(start);
    // Center incidence must be invariant separately from the topology.
    if(rationalFrame){
        in=proof.shell>=0 && proof.hole<0;
        r.center=proof.hole==0?SupportClass::HoleBoundary:
                 proof.hole>0?SupportClass::Hole:proof.shell<0?SupportClass::Outside:
                 proof.shell==0?SupportClass::OuterBoundary:SupportClass::Interior;
    }
    if(in && *in!=(proof.shell>=0 && proof.hole<0))throw Mismatch{};
    if(proof.area==0 || proof.area==1){
        bool full=proof.area==1;
        r.center=full?SupportClass::Interior:proof.hole>0?SupportClass::Hole:SupportClass::Outside;
        finishExact(full);
        if(full && proof.holeContact){
            // The fixed contact is excluded even though it has zero area.
            r.full=false;
            if(c.policy()==Policy::Full)r.existence=Existence::Discarded;
        }
        return;
    }
    // If the entire unanchored domain lies inside the cell, clipping is
    // identity. Correct the witness determinant to the true unit rotation.
    if(rationalFrame || (source.anchor.empty() && first==k && last==k)){
        g.check(witnessScale);
        R coverage=proof.area/witnessScale,area=coverage*nominal;
        g.check(coverage);g.check(area);
        if(coverage<=0 || coverage>=1)throw Mismatch{};
        r.coverage=Fraction{coverage.str()};
        r.area=Fraction{area.str()};
        r.full=false;
        if(c.policy()!=Policy::Center || in){
            bool live=c.policy()==Policy::Center?*in:
                c.policy()==Policy::Minimum && coverage>=R(*c.threshold());
            r.existence=live?Existence::Exists:Existence::Discarded;
        }
        if(proof.limited)throw Budget{};
        if(!in)throw Uncertified{};
        ComponentsEvidence parts;
        for(auto& size:proof.parts){
            R value=size*nominal/witnessScale;
            g.check(value);
            parts.areas.push_back({value.str()});
        }
        parts.owners=proof.owners;
        if(parts.owners.size()==1)parts.uniqueArea=parts.areas.at(parts.owners.front());
        r.components=std::move(parts);
        return;
    }
    // A single boundary chord through the center divides the square
    // into congruent halves by central reflection. Check the witness too.
    if(candidates==1 && bisector && in && proof.area==R(1)/2){
        R area=nominal/2;
        g.check(area);
        r.area=Fraction{area.str()};
        r.coverage=Fraction{"1/2"};
        r.full=false;
        bool live=c.policy()==Policy::Center?*in:
            c.policy()==Policy::Minimum && R(*c.threshold())<=proof.area;
        r.existence=live?Existence::Exists:Existence::Discarded;
        if(proof.limited)throw Budget{};
        if(proof.parts.size()!=1 || proof.parts.front()!=proof.area)throw Mismatch{};
        ComponentsEvidence part;
        part.areas.push_back({area.str()});
        if(*in){part.owners.push_back(0);part.uniqueArea=part.areas.front();}
        r.components=std::move(part);
        return;
    }
    auto range=[&](const R& a,const R& scale){
        R lo=a-error,hi=a+error;
        return interval(std::max(R(0),lo)*scale,std::min(R(1),hi)*scale,g);
    };
    bounds.coverage=range(proof.area,1);
    bounds.area=range(proof.area,nominal);
    r.full=false;
    switch(c.policy()){
        case Policy::Full:r.existence=Existence::Discarded;break;
        case Policy::Center:
            if(in)r.existence=*in?Existence::Exists:Existence::Discarded;
            break;
        case Policy::Minimum:{
            R threshold=*c.threshold();
            if(proof.area-error>=threshold)r.existence=Existence::Exists;
            if(proof.area+error<threshold)r.existence=Existence::Discarded;
            break;
        }
    }
    if(proof.limited)throw Budget{};
    auto& parts=bounds.components.emplace();
    for(auto& area:proof.parts)parts.push_back(range(area,nominal));
    if(in)bounds.owners=proof.owners;
    if(!in || r.existence==Existence::Candidate)throw Uncertified{};
}
} // namespace en::grid::detail
