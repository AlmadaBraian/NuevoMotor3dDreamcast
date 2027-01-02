#include "Rational.h"
#include <boost/geometry.hpp>
#include <boost/version.hpp>
static_assert(BOOST_VERSION==109300, "Requires audited Boost 1.93.0");

namespace en::grid::detail {
namespace bg=boost::geometry;
using Point=bg::model::d2::point_xy<R>;
using Polygon=bg::model::polygon<Point>;
using Set=bg::model::multi_polygon<Polygon>;

static Set combine(const Rings& rings,Guard& guard) {
    Set out;
    for(const auto& r:rings) {
        guard.spend(r.size());
        Polygon p;
        for(const auto& v:r) p.outer().emplace_back(v.x,v.y);
        bg::correct(p);
        if(!bg::is_valid(p)) throw std::invalid_argument("invalid contour");
        if(out.empty()) out.push_back(p);
        else {
            Set merged;
            bg::union_(out,p,merged);
            if(merged.empty()) throw Mismatch{};
            out.swap(merged);
        }
    }
    return out;
}

Faces overlay(const Rings& support,const Rings& holes,Guard& guard) {
    auto s=combine(support,guard);
    auto h=combine(holes,guard);
    Set diff,clipped;
    Polygon q;
    q.outer()={{0,0},{0,1},{1,1},{1,0},{0,0}};
    guard.spend();
    if(h.empty()) diff.swap(s);
    else bg::difference(s,h,diff);
    guard.spend();
    bg::intersection(diff,q,clipped);
    auto read=[&](const auto& ring) {
        guard.spend(ring.size());
        if(ring.size()<4 || !bg::equals(ring.front(),ring.back())) throw Mismatch{};
        Loop result;
        for(std::size_t i=1;i<ring.size();++i) {
            const auto& p=ring[i];
            guard.check(p.x()); guard.check(p.y());
            if(p.x()<0 || p.x()>1 || p.y()<0 || p.y()>1) throw Mismatch{};
            result.push_back({p.x(),p.y()});
        }
        return result;
    };
    Faces result;
    for(const auto& p:clipped) {
        if(!bg::is_valid(p)) throw Mismatch{};
        Face f{read(p.outer()),{}};
        for(const auto& cut:p.inners()) f.holes.push_back(read(cut));
        result.push_back(std::move(f));
    }
    return result;
}
}
