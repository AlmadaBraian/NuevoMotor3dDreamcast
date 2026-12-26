#pragma once

#include "scene/Spatial.h"
#include <cstdint>
#include <optional>
#include <tuple>

namespace en::grid {

enum class Policy { Full, Center, Minimum };
enum class Mode { Disabled, Inherit, Own };
struct Settings {
    std::optional<double> side, x, z, degrees;
    std::optional<Policy> policy;
    std::optional<double> minimum; // Fraction, only meaningful for Minimum.
};
struct ProjectSettings {
    std::optional<Settings> general;
    static ProjectSettings fresh();
};
struct Declaration {
    int sceneVersion = 3;
    std::optional<Mode> mode;
    std::optional<Settings> own;
    static Declaration inherited();
    static Declaration customize(const ProjectSettings&);
};

struct Horizontal { double x, z; };
struct Continuous { double u, v; };
struct Index {
    std::int64_t i, j;
    bool operator==(Index b) const { return i == b.i && j == b.j; }
    bool operator<(Index b) const { return std::tie(i,j) < std::tie(b.i,b.j); }
};

enum class Resolution { Resolved, Disabled, Unresolved, Incomplete, Invalid, Unevaluable };
struct Effective;
class Context {
public:
    double side() const { return size; }
    Horizontal origin() const { return offset; }
    // Display only. The exact normalized value is angle + (angle < 0 ? 360 : 0)
    // as two separate terms. Never rebuild a key from the display value.
    double degrees() const;
    double signedDegrees() const { return angle; }
    bool angleBefore(const Context& b) const {
        return std::make_pair(angle < 0, angle) < std::make_pair(b.angle < 0, b.angle);
    }
    Policy policy() const { return rule; }
    std::optional<double> threshold() const { return minimum; }
    std::uint32_t version() const { return semantics; }
    bool operator==(const Context&) const;

private:
    friend Effective resolvePrecise(const ProjectSettings&, const Declaration&, std::uint32_t);
    Context(double, Horizontal, double, Policy, std::optional<double>, std::uint32_t);
    double size;
    Horizontal offset;
    double angle;
    Policy rule;
    std::optional<double> minimum;
    std::uint32_t semantics;
};
struct Effective {
    Resolution state;
    std::optional<Context> context;
};
Effective resolve(const ProjectSettings&, const Declaration&, std::uint32_t semantics = 1);

// Composite angular normalization for preparation. Legacy resolve still
// requires a reversible single-double value in [0,360).
Effective resolvePrecise(const ProjectSettings&, const Declaration&, std::uint32_t semantics = 1);

// A missing value indicates a non-finite or unrepresentable result.
std::optional<Continuous> project(const Context&, Horizontal);
std::optional<Index> locate(Continuous);
std::optional<Horizontal> center(const Context&, Index);

struct CellKey {
    SupportRef owner;
    Index index;
    Context context;
    bool identified() const;
    bool operator==(const CellKey&) const;
};

} // namespace en::grid
