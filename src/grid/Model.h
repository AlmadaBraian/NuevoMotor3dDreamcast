#pragma once
#include "Grid.h"
#include <variant>
#include <utility>

namespace en::grid {
enum class Validation { Valid, Invalid, Incomplete, Unevaluable, NotApplicable };
enum class Execution { Pending, Running, Finished, Unsupported, Cancelled, Failed };
enum class Completeness { None, Partial, Complete };
enum class Currency { Current, Pending, Stale, Provisional, Unknown };
enum class Compatibility { Unchecked, Compatible, Incompatible, Unknown };
enum class Continuity { Unverified, Established, Broken, NeedsReview };
enum class Existence { Candidate, Exists, Discarded, Indeterminate, Unevaluated };
enum class Cause {
    Numeric, InheritedLoss, InvalidInput, InsufficientData, Unsupported,
    Resources, Cancelled, Internal, Unknown
};
struct Diagnostic {
    Cause cause;
    std::string scope, consequence;
    std::optional<std::size_t> causedBy{}; // Earlier diagnostic in the same list.
};
using Diagnostics = std::vector<Diagnostic>;
struct Status {
    Validation validation = Validation::Unevaluable;
    Execution execution = Execution::Pending;
    Completeness completeness = Completeness::None;
    Currency currency = Currency::Unknown;
    Diagnostics diagnostics{};
    bool ready() const;
};

struct Reference {
    CellKey original;
    Continuity continuity = Continuity::Unverified;
    Compatibility compatibility = Compatibility::Unchecked;
    Existence existence = Existence::Unevaluated;
    Currency currency = Currency::Unknown;
    Diagnostics diagnostics{};
};

// A missing or indeterminate property never contains a fallback value.
struct Unevaluated {};
struct Indeterminate { Cause cause; };
struct Unevaluable { Cause cause; };
struct NotApplicable {};
template<class T> using Property = std::variant<Unevaluated, Indeterminate, Unevaluable, NotApplicable, T>;
template<class T> const T* known(const Property<T>& value) { return std::get_if<T>(&value); }

struct Revisions {
    std::uint64_t authoring, geometry;
    bool operator==(Revisions b) const {
        return authoring == b.authoring && geometry == b.geometry;
    }
};
struct Provenance {
    std::string source;
    std::uint64_t generatorRevision = 0;
    bool synthetic = false;
};
struct Dependency {
    enum class Kind { Surface, Cut, Ancestor, Settings };
    Kind kind;
    Uuid id;
    std::uint64_t revision;
};
struct WorldShape {
    Ring outline;
    std::vector<Cut> cuts;
    Property<std::array<double,4>> plane{}; // World plane coefficients.
    Diagnostics diagnostics{}; // Includes known upstream precision loss.
};
struct SurfaceInput {
    Support definition; // Scene space or anchor-local. Never transform world again.
    Property<WorldShape> world;
    std::vector<Dependency> dependencies;
};
struct Association {
    ExclusionRef exclusion;
    SupportRef appliesTo;
    std::optional<Uuid> entity;
};
struct Input {
    Uuid project, scene;
    Context context;
    Mode mode;
    Revisions revisions;
    Provenance origin;
    std::vector<SurfaceInput> surfaces;
    std::vector<Association> associations;
    Validation conditions;
};
class Snapshot {
public:
    explicit Snapshot(Input input) : data(std::move(input)) {}
    const Input& get() const { return data; }
private:
    const Input data;
};

enum class SupportClass { Outside, Interior, OuterBoundary, Hole, HoleBoundary };
enum class Restriction { Outside, Interior, Boundary };
struct RestrictedFraction { double overPositiveSupport; };
struct Candidate {
    CellKey key;
    Existence existence = Existence::Unevaluated;
    Property<Horizontal> horizontal{};
    Property<double> planeHeight{};
    Property<SupportClass> supportAtCenter{};
    Property<Restriction> restrictionAtCenter{};
    Property<double> nominalArea{}, supportArea{}, coverageOverNominal{};
    Property<std::size_t> componentCount{};
    Property<std::vector<double>> componentAreas{};
    Property<double> centralComponentArea{}, restrictedArea{};
    Property<RestrictedFraction> restrictedFraction{};
    Property<std::vector<ExclusionRef>> responsible{};
    Compatibility compatibility = Compatibility::Unchecked;
    Diagnostics diagnostics{};
    Provenance origin{};

    std::optional<Point> supportedPosition() const;
};
// Checks supplied evidence only. No polygons are evaluated here.
Validation checkEvidence(const Candidate&);
struct SurfaceResult {
    Uuid surface, level;
    std::vector<Candidate> records; // Sparse, strictly ordered by Index.
    Status status;
    Provenance origin;
};
struct Run {
    Uuid project, scene;
    Context context;
    Revisions revisions;
    std::uint64_t execution;
    bool operator==(const Run&) const;
};
struct Result {
    Run run;
    std::vector<SurfaceResult> surfaces;
    Status status;
    Provenance origin;
};
} // namespace en::grid
