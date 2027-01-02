#include "Certificate.h"
#include <algorithm>
#include <map>
#include <set>
#include <numeric>
#include <chrono>

namespace en::grid::detail {
namespace {
const R half=R(1)/2;
struct Line {
    R start,end,m,b;
    R at(const R& x) const { return m*x+b; }
};
struct Band {
    R leftLow,leftHigh,rightLow,rightHigh;
    std::size_t id;
};
struct Partition {
    std::vector<std::size_t> parents;
    std::vector<R> areas;
    std::set<std::size_t> central;
    std::size_t root(std::size_t n) {
        while(parents[n]!=n) {
            parents[n]=parents[parents[n]];
            n=parents[n];
        }
        return n;
    }
    void join(std::size_t a,std::size_t b) {
        a=root(a); b=root(b);
        if(a!=b) parents[std::max(a,b)]=std::min(a,b);
    }
};

// Point-in-ring with a half-open ray. No division or floating predicate.
int locateRing(const Loop& ring,const XY& p) {
    bool inside=false;
    auto a=&ring.back();
    for(const auto& b:ring) {
        R cross=(b.x-a->x)*(p.y-a->y)-(b.y-a->y)*(p.x-a->x);
        if(!cross && std::min(a->x,b.x)<=p.x && p.x<=std::max(a->x,b.x)
                  && std::min(a->y,b.y)<=p.y && p.y<=std::max(a->y,b.y)) return 0;
        if((a->y>p.y)!=(b.y>p.y) && ((cross>0)==(b.y>a->y))) inside=!inside;
        a=&b;
    }
    return inside?1:-1;
}
int locateGroup(const Rings& rings,const XY& p) {
    int best=-1;
    for(const auto& ring:rings) best=std::max(best,locateRing(ring,p));
    return best;
}

bool hitsSquare(const Loop& r) {
    if(locateRing(r,{0,0})>=0) return true;
    auto a=&r.back();
    for(const auto& b:r) {
        R lo=0,hi=1;
        auto clip=[&](const R& x,const R& y) {
            if(x==y) return x>=0 && x<=1;
            R u=-x/(y-x),v=(1-x)/(y-x);
            lo=std::max(lo,std::min(u,v));
            hi=std::min(hi,std::max(u,v));
            return lo<=hi;
        };
        if(clip(a->x,b.x) && clip(a->y,b.y)) return true;
        a=&b;
    }
    return false;
}
R magnitude(const Loop& r) {
    R sum=0;
    auto a=&r.back();
    for(const auto& b:r) {
        sum+=a->x*b.y-a->y*b.x;
        a=&b;
    }
    return abs(sum)/2;
}
} // namespace

Certificate verify(const Rings& s,const Rings& h,const Faces& output,
                   Guard& guard,std::size_t maxBands,std::uint64_t* timing) {
    Certificate result{};
    XY center{half,half};
    auto start=timing?std::chrono::steady_clock::now():std::chrono::steady_clock::time_point{};
    result.shell=locateGroup(s,center);
    result.hole=locateGroup(h,center);
    if(timing) *timing+=std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now()-start).count();
    result.holeContact=std::any_of(h.begin(),h.end(),hitsSquare);
    // All segment endpoints and pairwise crossings (including Q) are cuts.
    std::vector<Line> lines{{0,1,0,0},{0,1,0,1}};
    std::set<R> cuts{0,half,1};
    std::size_t vertices=0;
    auto add=[&](const Loop& r) {
        if(r.size()<3) throw Mismatch{};
        vertices+=r.size();
        auto a=&r.back();
        for(const auto& b:r) {
            if(b.x>0 && b.x<1) cuts.insert(b.x);
            if(a->x!=b.x) {
                R m=(b.y-a->y)/(b.x-a->x),k=a->y-m*a->x;
                guard.check(m); guard.check(k);
                lines.push_back({std::min(a->x,b.x),std::max(a->x,b.x),m,k});
            }
            a=&b;
        }
    };
    for(auto& l:s) add(l);
    for(auto& l:h) add(l);
    R reported=0;
    for(auto& f:output) {
        add(f.shell);
        reported+=magnitude(f.shell);
        for(auto& l:f.holes) {add(l); reported-=magnitude(l);}
    }
    for(std::size_t i=0;i<lines.size();++i) {
        guard.spend(i+1);
        for(std::size_t j=0;j<i;++j) {
            auto& a=lines[i]; auto& b=lines[j];
            if(a.m==b.m) continue;
            R x=(a.b-b.b)/(b.m-a.m);
            if(x>0 && x<1 && x>std::max(a.start,b.start) && x<std::min(a.end,b.end)) {
                guard.check(x);
                cuts.insert(x);
            }
        }
    }
    Partition graph;
    std::vector<Band> previous;
    bool centralInterior=true;
    for(auto it=cuts.begin();std::next(it)!=cuts.end();++it) {
        guard.spend(lines.size());
        R left=*it,right=*std::next(it),mid=(left+right)/2;
        std::map<R,const Line*> order;
        for(auto& l:lines) if(l.start<mid && mid<l.end) {
            R y=l.at(mid);
            if(y>=0 && y<=1) order.emplace(y,&l);
        }
        std::vector<Band> current;
        bool adjacent=false;
        for(auto lo=order.begin();std::next(lo)!=order.end();++lo) {
            guard.spend(vertices);
            auto hi=std::next(lo);
            XY sample{mid,(lo->first+hi->first)/2};
            bool live=locateGroup(s,sample)>0 && locateGroup(h,sample)<0;
            unsigned count=0;
            for(auto& f:output)
                if(locateRing(f.shell,sample)>0 && locateGroup(f.holes,sample)<0) ++count;
            if(count!=unsigned(live)) throw Mismatch{};
            Band band{lo->second->at(left),hi->second->at(left),
                      lo->second->at(right),hi->second->at(right),graph.parents.size()};
            bool incident=(left==half && band.leftLow<=half && half<=band.leftHigh) ||
                          (right==half && band.rightLow<=half && half<=band.rightHigh);
            if(!live) {
                adjacent=false;
                if(incident) centralInterior=false;
                continue;
            }
            R area=(hi->first-lo->first)*(right-left);
            result.area+=area;
            guard.check(result.area);
            if(graph.parents.size()>=maxBands) {
                result.limited=true;
                continue;
            }
            graph.parents.push_back(band.id);
            graph.areas.push_back(area);
            if(incident) graph.central.insert(band.id);
            if(adjacent) graph.join(current.back().id,band.id);
            adjacent=true;
            for(auto& prior:previous) {
                guard.spend();
                if(std::max(prior.rightLow,band.leftLow)<std::min(prior.rightHigh,band.leftHigh))
                    graph.join(prior.id,band.id);
            }
            current.push_back(band);
        }
        previous.swap(current);
    }
    if(reported!=result.area || reported<0 || reported>1) throw Mismatch{};
    if(centralInterior && result.shell==0 && result.hole<0) result.shell=1;
    if(result.limited) return result;
    std::map<std::size_t,R> sizes;
    for(std::size_t i=0;i<graph.areas.size();++i) sizes[graph.root(i)]+=graph.areas[i];
    std::set<std::size_t> owners;
    if(result.shell>=0 && result.hole<0)
        for(auto id:graph.central) owners.insert(graph.root(id));
    R sum=0;
    for(auto& [id,size]:sizes) {
        guard.check(size);
        sum+=size;
        if(owners.count(id)) result.owners.push_back(result.parts.size());
        result.parts.push_back(size);
    }
    if(sum!=reported) throw Mismatch{};
    return result;
}
}
