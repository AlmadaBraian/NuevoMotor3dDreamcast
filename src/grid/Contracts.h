#pragma once
#include "Model.h"
#include <atomic>

namespace en::grid {
// Horizontal regions can describe Q, S, holes, exclusion inputs and derived P, U, R.
using Contour = std::vector<Horizontal>;
struct Polygon { Contour shell; std::vector<Contour> holes; };
using Region = std::vector<Polygon>;
struct Bounds { Horizontal low, high; };
struct Validate { Region shape; };
struct Classify { Region shape; Horizontal point; };
struct Intersect { Region a,b; };
struct Difference { Region a,b; };
struct Unite { std::vector<Region> shapes; };
struct Area { Region shape; };
struct Components { Region shape; };
struct Height { Uuid surface; Horizontal point; };
struct Envelope { Region shape; };
using Operation = std::variant<Validate, Classify, Intersect, Difference, Unite,
                               Area, Components, Height, Envelope>;
enum class Location { Inside, Outside, Boundary };
using Value = std::variant<Validation, Location, Region, double, std::vector<Region>, Bounds>;
struct Options {
    bool metrics = false;
    std::optional<std::size_t> byteBudget{};
};
struct Request {
    const Snapshot& snapshot;
    std::uint64_t execution;
    Operation operation;
    Options options{};
    const std::atomic_bool& cancelled;
};
struct Metrics { std::uint64_t elapsedNs, bytes; };
struct Reply {
    Status status;
    Provenance origin;
    Property<Value> property{};
    std::optional<Metrics> metrics{};
};
class Provider {
public:
    virtual ~Provider() = default;
    virtual Provenance origin() const = 0;
    virtual bool supports(const Operation&) const = 0;
    virtual Reply evaluate(const Request&) const = 0;
};
Reply dispatch(const Provider&, const Request&);

enum class Change { Visual, Geometry, Configuration, Ancestor, General };
bool invalidates(Change, Mode); // Relevant confirmed changes, including closed scenes.
// H01 impact preview includes inherited scenes even when they are closed.
struct SceneDependency {
    Uuid scene;
    Declaration declaration;
    std::vector<CellKey> references;
};
struct Impact {
    Uuid scene;
    Resolution before, after;
    std::vector<CellKey> review;
};
std::vector<Impact> previewRemoval(const ProjectSettings&, const std::vector<SceneDependency>&);

struct View {
    Result result;
    std::uint64_t publication;
    Run indexSource;
    std::uint64_t indexPublication;
};
// Only the supplied records and revision stamps can be checked here.
enum class ScopeCoverage { Unverified, Partial, Complete };
struct PublicationCheck {
    bool structurallyConsistent;
    ScopeCoverage coverage = ScopeCoverage::Unverified;
};
PublicationCheck inspectPublication(const View&, const Run& expected, bool cancelled);
// Synthetic tests may exercise structural eligibility. Production also needs
// independent proof of scope, which this stage cannot supply.
enum class Audience { Product, Test };
bool publishable(const View&, const Run& expected, bool cancelled, Audience = Audience::Product);

struct ByIndex { Index index; };
struct Column { Horizontal point; };
struct PointSupport { Horizontal point; };
struct HeightRange { double low, high; }; // Equality queries use low == high.
struct Vertical {
    enum class Direction { Above, Below, Nearest };
    Horizontal point;
    double referenceHeight;
    Direction direction;
};
enum class VerticalOutcome { NoMatch, Unique, Tied };
enum class RegionalContact { PositiveAreaOnly, IncludeZeroArea };
enum class ContactKind { PositiveArea, EdgeOnly, PointOnly };
struct Within {
    enum class Match { NominalCenter, NominalIntersection, SupportIntersection };
    Region region;
    Match match;
    RegionalContact contacts;
};
using Selector = std::variant<CellKey, ByIndex, Column, PointSupport, HeightRange, Vertical, Within>;
struct Cursor {
    Run run;
    std::uint64_t publication;
    std::size_t next;
    bool matches(const View&) const;
};
struct Query {
    Selector selector;
    std::optional<Uuid> surface{}, level{};
    std::optional<HeightRange> heights{};
    std::optional<std::size_t> limit{};
    std::optional<Cursor> continuation{};
};
struct Hit {
    CellKey key;
    Property<double> height;
    Property<SupportClass> pointSupport;
    Property<ContactKind> contact{};
};
struct Page {
    Status status;
    std::vector<Hit> hits; // Preserve all ties. Coverage never implies point support.
    std::optional<Cursor> continuation;
    Property<VerticalOutcome> vertical{}; // Entire selection, even across pages.
};
class Queries {
public:
    virtual ~Queries() = default;
    virtual Page read(const View&, const Query&) const = 0;
};
} // namespace en::grid
