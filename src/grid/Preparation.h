#pragma once
#include "Precision.h"
#include "Model.h"

namespace en::grid {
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
struct Plane { WidePoint through, normal; };
// Conservative component bounds, not a substitute for a validated world shape.
struct PlaneBounds {
    WidePoint lowerPoint, upperPoint, lowerNormal, upperNormal;
};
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
    bool ready() const { return issue==Issue::None && plane && projectedArea && *projectedArea>0; }
};
std::vector<Prepared> prepare(const Scene&, const Uuid& project, Revisions);
} // namespace en::grid
