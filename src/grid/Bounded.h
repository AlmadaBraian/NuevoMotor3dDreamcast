#pragma once
#include "Generation.h"

namespace en::grid {
// Derived bounds are not exact Fraction values and cannot be published as such.
// One rectangular surface, ordered corners, no cuts. No implicit scene currency.
struct IntervalValue { Fraction lower, upper; };
struct BoundedCell {
    CellKey key;
    IntervalValue coverage, area, height;
    std::optional<bool> full, supported;
    Existence existence=Existence::Indeterminate;
    // In a convex intersection positive area proves a single component.
    std::optional<bool> positive;
};
struct BoundedLayer {
    std::vector<BoundedCell> candidates;
    Diagnostics diagnostics;
    bool decisionsComplete=false; // existence only, never a publication token
};
BoundedLayer generateBounded(const Scene&, const SupportRef&, const Context&,
                             const std::atomic_bool&, Limits={});
}
