#pragma once
#include "Generation.h"
#include <map>

namespace en::grid {
enum class CenterAccess { Unknown, Blocked, Clear };
// Evidence on the straight segment only. No direction, cost or permission.
enum class Trace { Clear, Exclusion, Hole, Exterior, Unknown, Endpoint };
struct Segment { Index other; Trace result; };
struct Access {
    CenterAccess center=CenterAccess::Unknown;
    Compatibility compatibility=Compatibility::Unchecked;
    std::optional<Fraction> restrictedArea, restrictedShare;
    std::vector<ExclusionRef> affected, central;
    bool boundary=false;
    bool unsupported=false;
    std::vector<Segment> segments;
};
using Address=std::pair<Uuid,Index>;
struct AccessMap {
    std::map<Address,Access> cells;
};
Access classify(const Prepared&,const CellEvidence&,const std::atomic_bool&);
AccessMap assess(const std::vector<Prepared>&,const Generation&,const std::atomic_bool&);
}
