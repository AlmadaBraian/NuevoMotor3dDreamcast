#pragma once
#include "Precision.h"
#include "Model.h"
#include <memory>

namespace en::grid {
namespace detail { struct ExactRing; }
using ExactCut=std::shared_ptr<const detail::ExactRing>;
using WidePoint = std::array<long double,3>;
struct Evaluation {
    WidePoint estimate{};
    Issue issue = Issue::None;
};
enum class Frame { Scene, Entity, Instance, ImportedNode, World };
struct Origin {
    Frame frame;
    Uuid entity{};
    // Explicit node-to-instance transforms, leaf first. Never inferred from a mesh.
    std::vector<Transform> nodes{};
    bool inheritedLoss = false;
};
Evaluation evaluatePoint(const Scene&, const Origin&, Point);

struct ProjectedRing {
    Uuid id;
    std::vector<std::array<long double,2>> xz;
};
struct Plane {
    WidePoint through, normal;
    // When present these are authoritative. normal is only a display estimate.
    std::optional<std::array<std::string,3>> exactNormal{};
};
// Conservative component bounds, not a substitute for a validated world shape.
struct PlaneBounds {
    WidePoint lowerPoint, upperPoint, lowerNormal, upperNormal;
};
struct PointBounds { WidePoint lower,upper; };
struct Prepared {
    SupportRef owner;
    Support definition;
    Revisions revisions;
    std::vector<Uuid> ancestors;
    std::vector<ExclusionRef> exclusions;
    std::vector<WidePoint> outline;
    std::vector<std::vector<WidePoint>> cuts; // Same order as definition.cuts
    std::vector<ProjectedRing> projection; // Outer followed by holes
    std::optional<Plane> plane;
    std::optional<PlaneBounds> enclosure;
    std::optional<long double> projectedArea;
    Issue issue = Issue::None;
    Diagnostics diagnostics;
    // Positive exact measure when the legacy long double field cannot carry it.
    std::optional<std::string> exactArea;
    // Present on certified snapshots only. Linear basis and translation are
    // enclosed separately to avoid cancellation at large world offsets.
    struct AffineBounds { PointBounds origin; std::array<PointBounds,3> axes; };
    std::optional<AffineBounds> affine;
    // Lossless linear XZ factorization R(-yaw) * diag(sx,sz).
    struct Horizontal { long double yaw=0,sx=1,sz=1,sy=1; };
    std::optional<Horizontal> horizontal;
    // When present, this is authoritative for the corresponding exclusion.
    // cuts retains display estimates and the original ordering.
    std::vector<ExactCut> exactCuts;
    ExactCut exactCut(size_t i) const {return i<exactCuts.size()?exactCuts[i]:nullptr;}
    // Independent vertex proofs survive uncertainty elsewhere in the ring.
    std::vector<std::optional<WidePoint>> vertices;
    std::array<std::optional<ConstructionPosition>,4> expressions{};
    std::vector<std::optional<PointBounds>> bounds;
    bool ready() const { return issue==Issue::None && plane &&
        ((projectedArea && *projectedArea>0) || exactArea); }
};
std::vector<Prepared> prepare(const Scene&, const Uuid& project, Revisions);
std::vector<Prepared> prepareCertified(const Scene&, const Uuid& project, Revisions);
std::optional<PointBounds> boundPoint(const Scene&,const Origin&,Point);
} // namespace en::grid
