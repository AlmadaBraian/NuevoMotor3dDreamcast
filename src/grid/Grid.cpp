#include "Grid.h"
#include <cmath>

namespace en::grid {
ProjectSettings ProjectSettings::fresh() {
    return {Settings{1, 0, 0, 0, Policy::Minimum, .75}};
}

Declaration Declaration::inherited() { return {3, Mode::Inherit, {}}; }
Declaration Declaration::customize(const ProjectSettings& project) {
    return {3, Mode::Own, project.general};
}

Context::Context(double s, Horizontal o, double d, Policy p, std::optional<double> m,
                 std::uint32_t version)
    : size(s), offset(o), angle(d), rule(p), minimum(m), semantics(version) {}

bool Context::operator==(const Context& b) const {
    return size == b.size && offset.x == b.offset.x && offset.z == b.offset.z &&
           angle == b.angle && rule == b.rule && minimum == b.minimum && semantics == b.semantics;
}

Effective resolve(const ProjectSettings& project, const Declaration& scene, std::uint32_t semantics) {
    auto result = resolvePrecise(project,scene,semantics);
    if (result.context) {
        const auto d = result.context->signedDegrees();
        if (d<0 && result.context->degrees()-360 != d) return {Resolution::Unevaluable,{}};
    }
    return result;
}

Effective resolvePrecise(const ProjectSettings& project, const Declaration& scene, std::uint32_t semantics) {
    if (scene.sceneVersion < 1 || scene.sceneVersion > 3 || !semantics)
        return {Resolution::Unevaluable, {}};
    auto mode = scene.sceneVersion < 3 ? Mode::Inherit : scene.mode;
    if (!mode) return {Resolution::Incomplete, {}};
    if (*mode == Mode::Disabled) return {Resolution::Disabled, {}};
    if (*mode != Mode::Own && *mode != Mode::Inherit) return {Resolution::Invalid, {}};
    const auto& source = *mode == Mode::Own ? scene.own : project.general;
    if (!source)
        return {*mode == Mode::Own ? Resolution::Incomplete : Resolution::Unresolved, {}};
    const Settings& s = *source;
    if (!s.side || !s.x || !s.z || !s.degrees || !s.policy ||
        (*s.policy == Policy::Minimum && !s.minimum))
        return {Resolution::Incomplete, {}};
    if (!std::isfinite(*s.side) || *s.side <= 0 || !std::isfinite(*s.x) ||
        !std::isfinite(*s.z) || !std::isfinite(*s.degrees))
        return {Resolution::Invalid, {}};
    std::optional<double> threshold;
    switch (*s.policy) {
    case Policy::Minimum:
        if (!std::isfinite(*s.minimum) || *s.minimum < 0 || *s.minimum > 1)
            return {Resolution::Invalid, {}};
        threshold = s.minimum;
        break;
    case Policy::Center:
    case Policy::Full: break;
    default: return {Resolution::Invalid, {}};
    }
    // IEEE remainder is exact. Canonicalize both ties to +180.
    double d = std::remainder(*s.degrees, 360.);
    if (d == -180) d = 180;
    return {Resolution::Resolved, Context(*s.side, {*s.x,*s.z}, d == 0 ? 0 : d,
                                         *s.policy, threshold, semantics)};
}

double Context::degrees() const {
    const double d = angle < 0 ? angle + 360 : angle;
    return d == 360 ? 0 : d;
}

static Horizontal axis(double d) {
    if (d == 0) return {1,0};
    if (d == 90) return {0,1};
    if (d == 180) return {-1,0};
    if (d == -90) return {0,-1};
    const double radians = d * (std::acos(-1.) / 180.);
    return {std::cos(radians), std::sin(radians)};
}

// TwoSum residual for finite operands under round-to-nearest.
static double residual(double a, double b, double sum) {
    const double part = sum - a;
    return (a - (sum - part)) + (b - part);
}

std::optional<Continuous> project(const Context& c, Horizontal p) {
    const auto u = axis(c.signedDegrees());
    const double x = p.x - c.origin().x, z = p.z - c.origin().z;
    const double a = x*u.x + z*u.z, b = -x*u.z + z*u.x;
    Continuous result{a / c.side(), b / c.side()};
    if (!std::isfinite(result.u) || !std::isfinite(result.v) ||
        (a != 0 && result.u == 0) || (b != 0 && result.v == 0)) return {};
    // At an integer, a lost low part can change floor(). Do not nudge the point.
    const double dx = residual(p.x, -c.origin().x, x);
    const double dz = residual(p.z, -c.origin().z, z);
    auto uncertainBoundary = [&](double coordinate, double numerator, double ux, double uz) {
        if (std::floor(coordinate) != coordinate) return false;
        return (ux != 0 && dx != 0) || (uz != 0 && dz != 0) ||
               std::fma(-coordinate, c.side(), numerator) != 0;
    };
    if (uncertainBoundary(result.u,a,u.x,u.z) || uncertainBoundary(result.v,b,-u.z,u.x))
        return {};
    return result;
}

std::optional<Index> locate(Continuous p) {
    // INT64_MAX rounds up to 2^63 in double. The upper bound is exclusive.
    auto fits = [](double x) { return x >= -0x1p63 && x < 0x1p63; };
    if (!fits(p.u) || !fits(p.v)) return {};
    return Index{static_cast<std::int64_t>(std::floor(p.u)),
                 static_cast<std::int64_t>(std::floor(p.v))};
}

std::optional<Horizontal> center(const Context& c, Index k) {
    constexpr std::int64_t limit = std::int64_t{1} << 52;
    if (k.i < -limit || k.i >= limit || k.j < -limit || k.j >= limit) return {};
    const auto u = axis(c.signedDegrees());
    const double a = k.i + .5, b = k.j + .5;
    const double dx = c.side()*(a*u.x - b*u.z);
    const double dz = c.side()*(a*u.z + b*u.x);
    Horizontal p{c.origin().x + dx, c.origin().z + dz};
    // An interior point is not necessarily the nominal center. A nonzero
    // addition residual proves that translation changed the computed offset.
    if (!std::isfinite(p.x) || !std::isfinite(p.z) ||
        residual(c.origin().x, dx, p.x) != 0 || residual(c.origin().z, dz, p.z) != 0)
        return {};
    const auto back = project(c, p);
    // Reject centers that collapsed onto a boundary or into another cell.
    if (!back || !(back->u > k.i && back->u < k.i+1 &&
                   back->v > k.j && back->v < k.j+1)) return {};
    if (std::fmod(c.signedDegrees(),90.) == 0 && (back->u != a || back->v != b)) return {};
    return p;
}

bool CellKey::identified() const {
    return !owner.project.empty() && !owner.scene.empty() && !owner.surface.empty();
}
bool CellKey::operator==(const CellKey& b) const {
    return owner.project == b.owner.project && owner.scene == b.owner.scene &&
           owner.surface == b.owner.surface && index == b.index && context == b.context;
}
} // namespace en::grid
