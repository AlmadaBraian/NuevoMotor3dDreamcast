#pragma once
#include "../Generation.h"
#include "../Enclosure.h"
#include "Certificate.h"

namespace en::grid::detail {
struct Uncertified {};
struct Oblique {
    struct Vertex { Range x,z; };
    Rings shell,holes;
    std::array<std::optional<XY>,4> exactCorners;
    std::vector<std::vector<Vertex>> rings;
    Index first{},last{};
    Range cs,sn;
    PlaneBounds plane;
    const Support& source;
    R nominal,error;
    bool rationalFrame=false;
    R witnessScale=1;
    std::optional<R> constantHeight;
    std::size_t edges=0;
    Oblique(const Context&,const Prepared&,Guard&,const Limits&);
    void evaluate(CellEvidence&,Guard&,const Limits&) const;
};
inline bool oblique(const Prepared& p,const Context& c){
    return p.affine && (p.ready() || p.issue==Issue::Uncertain) &&
           (p.issue==Issue::Uncertain || std::remainder(c.signedDegrees(),90.)!=0);
}
}
