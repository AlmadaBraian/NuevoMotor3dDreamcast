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
    double degrees() const { return angle; }
    Policy policy() const { return rule; }
    std::optional<double> threshold() const { return minimum; }
    std::uint32_t version() const { return semantics; }
    bool operator==(const Context&) const;

private:
    friend Effective resolve(const ProjectSettings&, const Declaration&, std::uint32_t);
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
