#include "Model.h"
#include <algorithm>
#include <cmath>

namespace en::grid {
bool Status::ready() const {
    return validation == Validation::Valid && execution == Execution::Finished &&
           completeness == Completeness::Complete && currency == Currency::Current;
}

bool Run::operator==(const Run& b) const {
    return project == b.project && scene == b.scene && context == b.context &&
           revisions == b.revisions && execution == b.execution;
}

static bool supported(SupportClass value) {
    return value == SupportClass::Interior || value == SupportClass::OuterBoundary;
}

std::optional<Point> Candidate::supportedPosition() const {
    const auto p = known(horizontal);
    const auto h = known(planeHeight);
    const auto classification = known(supportAtCenter);
    if (!p || !h || !std::isfinite(*h) || !classification || !supported(*classification)) return {};
    if (const auto area = known(supportArea); area && !(*area > 0)) return {};
    const auto expected = center(key.context, key.index);
    if (!expected || expected->x != p->x || expected->z != p->z) return {};
    return Point{p->x, *h, p->z};
}

Validation checkEvidence(const Candidate& c) {
    const auto& context = c.key.context;
    const auto q = known(c.nominalArea), p = known(c.supportArea);
    const auto r = known(c.restrictedArea), fraction = known(c.coverageOverNominal);
    const auto restricted = known(c.restrictedFraction);
    const auto areas = known(c.componentAreas);
    const auto count = known(c.componentCount);
    const auto central = known(c.centralComponentArea);
    const auto point = known(c.horizontal);
    const auto classification = known(c.supportAtCenter);
    const auto height = known(c.planeHeight);
    const auto expected = center(context, c.key.index);
    const auto nonnegative = [](double a) { return std::isfinite(a) && a >= 0; };
    if (!c.key.identified() || (q && (!nonnegative(*q) || !*q || *q != context.side()*context.side())) ||
        (p && (!nonnegative(*p) || (q && *p > *q))) ||
        (r && (!nonnegative(*r) || (p && *r > *p))) ||
        (fraction && (!nonnegative(*fraction) || *fraction > 1 || (p && q && *fraction != *p / *q))) ||
        (restricted && (!nonnegative(restricted->overPositiveSupport) ||
                        restricted->overPositiveSupport > 1 ||
                        (p && (!*p || (r && restricted->overPositiveSupport != *r / *p))))) ||
        (point && expected && (point->x != expected->x || point->z != expected->z)) ||
        (height && !std::isfinite(*height))) return Validation::Invalid;

    // For a valid positive square the nominal center is strictly inside Q.
    // Only compare determined facts. Numeric doubt stays on the property.
    if (classification) {
        if (p && *p == 0 && supported(*classification)) return Validation::Invalid;
        if (((p && q && *p == *q) || (fraction && *fraction == 1)) &&
            *classification != SupportClass::Interior) return Validation::Invalid;
    }
    if (areas) {
        double sum = 0;
        for (double area : *areas) {
            if (!nonnegative(area) || !area) return Validation::Invalid;
            sum += area;
        }
        if (!std::isfinite(sum) || (p && sum != *p) || (count && *count != areas->size()))
            return Validation::Invalid;
    }
    if (central && (!nonnegative(*central) || !*central || (p && *central > *p) ||
                    (classification && !supported(*classification)) ||
                    (areas && std::find(areas->begin(), areas->end(), *central) == areas->end())))
        return Validation::Invalid;
    if (count && p && ((*count == 0) != (*p == 0))) return Validation::Invalid;
    const auto exclusions = known(c.responsible);
    if (exclusions) {
        if (r && *r > 0 && exclusions->empty()) return Validation::Invalid;
        for (const auto& ref : *exclusions) {
            if (ref.exclusion.empty() || ref.owner.surface.empty() ||
                ref.owner.project != c.key.owner.project || ref.owner.scene != c.key.owner.scene)
                return Validation::Invalid;
        }
    }
    if (!expected) return Validation::Unevaluable;
    if (!q || !p || !fraction || !point || !classification ||
        (c.existence != Existence::Exists && c.existence != Existence::Discarded))
        return Validation::Incomplete;

    // Compare a supplied synthetic verdict with its own evidence, never infer geometry.
    bool passes = false;
    switch (context.policy()) {
    case Policy::Full: passes = *p == *q; break;
    case Policy::Center: passes = supported(*classification); break;
    case Policy::Minimum: passes = *fraction >= *context.threshold(); break;
    }
    if ((c.existence == Existence::Exists) != (*p > 0 && passes)) return Validation::Invalid;
    if (!areas || !count || !r || (*p > 0 && !restricted) || !height ||
        !known(c.restrictionAtCenter) || !exclusions ||
        std::holds_alternative<Indeterminate>(c.centralComponentArea) ||
        std::holds_alternative<Unevaluable>(c.centralComponentArea) ||
        (supported(*classification) && !central &&
         (*classification == SupportClass::Interior || *count == 1)))
        return Validation::Incomplete;
    return Validation::Valid;
}
} // namespace en::grid
