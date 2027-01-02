#pragma once
#include "Grid.h"

namespace en::grid {
enum class Issue { None, InvalidInput, InheritedLoss, CalculationLoss, Unrepresentable,
                   UnsafeConversion, Uncertain, Contradiction, ZeroProjection, Unsupported };

// Exact local half-steps, including indices whose half-step cannot fit in double.
// The origin and the two rotated terms are intentionally never summed here.
struct Nominal {
    Context frame;
    Index whole;
    static constexpr double fraction = .5;
    // Exact offsets along the two grid axes when representable separately.
    std::optional<Horizontal> localOffsets() const;
};
struct DisplayPoint { long double x, z; };
std::optional<DisplayPoint> display(const Nominal&);

struct AxisIndex {
    Issue issue;
    std::optional<std::int64_t> value;
};
struct Position { AxisIndex i, j; };
Position verifiedIndex(const Context&, Horizontal);
} // namespace en::grid
