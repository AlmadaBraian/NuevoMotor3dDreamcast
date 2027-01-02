#pragma once
#include "Preparation.h"
#include <atomic>
#include <memory>

namespace en::grid {
// Exact decimal integers or reduced numerator/denominator. Derived only.
struct Fraction { std::string value; };
struct Center3 { Fraction x,y,z; };
struct ComponentsEvidence {
    std::vector<Fraction> areas;
    // Zero, one or multiple owners. Indices local to this evidence only.
    std::vector<std::size_t> owners;
    std::optional<Fraction> uniqueArea;
};
struct IntervalValue { Fraction lower, upper; };
struct CertifiedBounds {
    std::optional<IntervalValue> coverage,area,height,x,z;
    std::optional<std::vector<IntervalValue>> components;
    std::optional<std::vector<std::size_t>> owners;
};
struct CellEvidence {
    CellKey key;
    Existence existence=Existence::Candidate;
    Property<Fraction> nominal{},area{},coverage{},height{};
    Property<Center3> supported{};
    Property<SupportClass> center{};
    Property<bool> full{};
    Property<ComponentsEvidence> components{};
    Property<Restriction> restrictions{};
    Diagnostics diagnostics{};
    // Exact fields remain unknown when only an enclosure is available.
    std::shared_ptr<const CertifiedBounds> bounds{};
    Nominal nominalCenter() const { return {key.context,key.index}; }
};
struct Timings {
    std::uint64_t envelope=0,overlay=0,center=0,verificationAndComponents=0,plane=0; // ns
};
struct Limits {
    std::size_t candidates=100000, bytes=256u<<20, vertices=128;
    std::size_t work=50000000, bits=4096, componentBands=8192;
    Timings* timings=nullptr; // Optional accumulator, owned by this caller.
};
struct Layer {
    SupportRef owner;
    Revisions revisions;
    std::vector<CellEvidence> cells; // Existing or unresolved, sorted by Index.
    std::size_t examined=0, discarded=0;
    Status status{};
};
struct Generation {
    std::vector<Layer> layers;
    Status status{};
    std::size_t peakBits=0, workUsed=0, retainedEstimate=0;
};
// Current refers only to the supplied snapshot, independently for each layer
// and the whole request. Retain the same data and context for inspection.
// A ready layer cannot certify a partial run or authorize publication.
Generation generate(const Context&,const std::vector<Prepared>&,
                    const std::atomic_bool&, Limits={});
CellEvidence inspect(const Context&,const Prepared&,Index,const std::atomic_bool&,Limits={});

// Single-surface planar operation, including equivalent decompositions.
// Inputs are evaluated XZ (not authoring data). An explicit empty union
// means known empty support. Never pass unavailable geometry as an empty union.
using PathXZ=std::vector<std::array<long double,2>>;
struct Footprint {
    std::vector<PathXZ> fragments,holes;
    std::optional<Plane> plane;
    std::vector<ExactCut> exactHoles{};
};
// Derive exact coordinates only for an already certified interior center.
std::optional<std::pair<Fraction,Fraction>> cardinalXZ(const CellEvidence&);
std::optional<Center3> cardinalInterior(const CellEvidence&);
CellEvidence evaluateCell(const CellKey&,const Footprint&,const std::atomic_bool&,Limits={});
}
