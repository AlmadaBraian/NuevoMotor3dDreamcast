#include "grid/Contracts.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace en::grid;
#define CHECK(...) do { if (!(__VA_ARGS__)) throw std::runtime_error(#__VA_ARGS__); } while (false)

static Context config(Policy policy = Policy::Minimum, double threshold = .75) {
    ProjectSettings p{Settings{1,0,0,0,policy,threshold}};
    return resolve(p,Declaration::inherited()).context.value();
}
static const Status done{Validation::Valid,Execution::Finished,Completeness::Complete,Currency::Current};
static const Provenance synthetic{"fixture",1,true};
static Candidate fixture(std::string id = "a") {
    Candidate c{{{"p","s",id},{0,0},config()}};
    c.existence = Existence::Exists;
    c.horizontal = Horizontal{.5,.5};
    c.planeHeight = 4.;
    c.supportAtCenter = SupportClass::Hole;
    c.restrictionAtCenter = Restriction::Outside;
    c.nominalArea = 1.;
    c.supportArea = .75;
    c.coverageOverNominal = .75;
    c.componentCount = std::size_t{2};
    c.componentAreas = std::vector<double>{.5,.25};
    c.restrictedArea = .375;
    c.restrictedFraction = RestrictedFraction{.5};
    c.responsible = std::vector<en::ExclusionRef>{{c.key.owner,"cut"}};
    c.origin = synthetic;
    return c;
}

static void evidence() {
    auto c = fixture();
    CHECK(checkEvidence(c) == Validation::Valid && !c.supportedPosition());
    CHECK(c.compatibility == Compatibility::Unchecked);
    c.supportAtCenter = SupportClass::OuterBoundary;
    c.centralComponentArea = .5;
    CHECK(c.supportedPosition().value() == en::Point{.5,4,.5});
    c.restrictionAtCenter = Restriction::Boundary;
    CHECK(checkEvidence(c) == Validation::Valid);
    c.key.context = config(Policy::Full);
    CHECK(checkEvidence(c) == Validation::Invalid);
    c.existence = Existence::Discarded;
    CHECK(checkEvidence(c) == Validation::Valid);
    c.key.context = config(Policy::Center);
    CHECK(checkEvidence(c) == Validation::Invalid);
    c.supportAtCenter = SupportClass::HoleBoundary;
    c.centralComponentArea = Unevaluated{};
    CHECK(checkEvidence(c) == Validation::Valid && !c.supportedPosition());

    c = fixture();
    c.key.context = config(Policy::Minimum,0);
    c.supportArea = c.coverageOverNominal = c.restrictedArea = 0.;
    c.componentCount = std::size_t{0};
    c.componentAreas = std::vector<double>{};
    c.restrictedFraction = Unevaluated{};
    c.responsible = std::vector<en::ExclusionRef>{};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c.existence = Existence::Discarded;
    CHECK(checkEvidence(c) == Validation::Valid);

    for (double value : {-1.,1.25}) {
        c = fixture(); c.supportArea = value;
        CHECK(checkEvidence(c) == Validation::Invalid);
        c = fixture(); c.restrictedArea = value;
        CHECK(checkEvidence(c) == Validation::Invalid);
        c = fixture(); c.coverageOverNominal = value;
        CHECK(checkEvidence(c) == Validation::Invalid);
    }
    c = fixture(); c.responsible = std::vector<en::ExclusionRef>{};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c = fixture(); c.restrictedArea = .875;
    CHECK(checkEvidence(c) == Validation::Invalid);
    c = fixture(); c.restrictedFraction = RestrictedFraction{.375};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c = fixture(); c.componentAreas = std::vector<double>{.5,.125};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c = fixture(); c.componentCount = std::size_t{1};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c = fixture(); c.horizontal = Horizontal{.4,.5};
    CHECK(checkEvidence(c) == Validation::Invalid);
    c.horizontal = Unevaluated{};
    CHECK(checkEvidence(c) == Validation::Incomplete);
    c = fixture(); c.componentAreas = Indeterminate{Cause::Numeric};
    c.diagnostics = {{Cause::InheritedLoss,"ancestor","coordinates rounded"},
                     {Cause::Numeric,"components","no count available",0}};
    CHECK(!known(c.componentAreas) && *known(c.coverageOverNominal) == .75);
    CHECK(checkEvidence(c) == Validation::Incomplete && c.diagnostics[1].causedBy == 0);
    Reference saved{c.key};
    c.planeHeight = 7.; c.origin.generatorRevision++; c.existence = Existence::Indeterminate;
    saved.currency = Currency::Stale;
    CHECK(saved.original == c.key && saved.continuity == Continuity::Unverified);
    CHECK(saved.existence == Existence::Unevaluated);
}

class Double final : public Provider {
public:
    bool throws = false, wrong = false;
    std::atomic_bool* cancelDuring = nullptr;
    Provenance origin() const override { return synthetic; }
    bool supports(const Operation& op) const override { return std::holds_alternative<Area>(op); }
    Reply evaluate(const Request& r) const override {
        if (throws) throw std::runtime_error("controlled");
        if (cancelDuring) cancelDuring->store(true);
        CHECK(r.snapshot.get().surfaces.front().definition.id == "a");
        return {done,synthetic,wrong ? Value{Location::Outside} : Value{.75}};
    }
};

static void providers() {
    Input input{"p","s",config(),Mode::Inherit,{1,2},synthetic,{}, {},Validation::Valid};
    en::Support support{};
    support.id = "a"; support.anchor = "parent";
    input.surfaces.push_back({support,Indeterminate{Cause::InheritedLoss},
                              {{Dependency::Kind::Ancestor,"parent",9}}});
    Snapshot snapshot(input);
    static_assert(std::is_same_v<decltype(snapshot.get()),const Input&>);
    input.surfaces.clear();
    CHECK(snapshot.get().surfaces.size() == 1);
    std::atomic_bool cancelled{false};
    Request request{snapshot,3,Area{}, {},cancelled};
    Double test;
    auto reply = dispatch(test,request);
    CHECK(reply.origin.synthetic && reply.status.ready() && std::get<double>(*known(reply.property)) == .75);
    for (const Operation& op : std::vector<Operation>{Validate{},Classify{},Intersect{},Difference{},
                                                      Unite{},Components{},Height{},Envelope{}}) {
        request.operation = op;
        reply = dispatch(test,request);
        CHECK(reply.status.execution == Execution::Unsupported && !known(reply.property));
    }
    request.operation = Area{};
    test.throws = true;
    CHECK(dispatch(test,request).status.diagnostics.at(0).cause == Cause::Internal);
    test.throws = false; test.wrong = true;
    CHECK(dispatch(test,request).status.execution == Execution::Failed);
    test.wrong = false; test.cancelDuring = &cancelled;
    reply = dispatch(test,request);
    CHECK(!reply.status.ready() && known(reply.property) && reply.status.execution == Execution::Cancelled);
    CHECK(!known(dispatch(test,request).property));
    cancelled = false;
    input.conditions = Validation::Invalid;
    Snapshot invalid(input);
    CHECK(dispatch(test,{invalid,4,Area{}, {},cancelled}).status.diagnostics.at(0).cause == Cause::InvalidInput);
}

static bool eligible(const View& v, const Run& run, bool cancelled) {
    return publishable(v,run,cancelled,Audience::Test);
}

static void lifecycle() {
    Run run{"p","s",config(),{2,3},4};
    SurfaceResult a{"a","level1",{fixture()},done,synthetic};
    SurfaceResult b{"b","level2",{fixture("b")},done,synthetic};
    View view{{run,{a,b},done,synthetic},5,run,5};
    CHECK(!publishable(view,run,false));
    CHECK(eligible(view,run,false) && !eligible(view,run,true));
    const auto project = ProjectSettings::fresh();
    const auto impact = previewRemoval(project, {{"s",Declaration::inherited(),{fixture().key}},
        {"closed",{1,{},{}},{}},{"own",Declaration::customize(project),{}},
        {"off",{3,Mode::Disabled,{}},{}}});
    CHECK(previewRemoval({},{{"s",Declaration::inherited(),{}}}).empty());
    CHECK(impact.size() == 2 && impact[1].scene == "closed");
    CHECK(impact[0].before == Resolution::Resolved && impact[0].after == Resolution::Unresolved);
    CHECK(impact[0].review.at(0) == fixture().key && project.general);
    CHECK(!(a.records[0].key == b.records[0].key));
    auto late = run; ++late.revisions.geometry;
    CHECK(!eligible(view,late,false));
    late = run; ++late.execution;
    CHECK(!eligible(view,late,false));
    CHECK(invalidates(Change::Ancestor,Mode::Own) && invalidates(Change::Geometry,Mode::Own));
    CHECK(invalidates(Change::General,Mode::Inherit) && !invalidates(Change::General,Mode::Own));
    CHECK(!invalidates(Change::Visual,Mode::Inherit) && invalidates(Change::Configuration,Mode::Disabled));
    Query query{Column{{.5,.5}}};
    query.limit = 1;
    query.continuation = Cursor{run,5,1};
    CHECK(query.continuation->matches(view));
    Page ties{done,{{a.records[0].key,4.,Unevaluated{}},{b.records[0].key,4.,Unevaluated{}}},{}};
    CHECK(ties.hits.size() == 2 && !known(ties.hits[0].pointSupport));
    ++view.indexPublication;
    CHECK(!query.continuation->matches(view) && !eligible(view,run,false));
    --view.indexPublication;
    auto& status = view.result.status;
    for (auto currency : {Currency::Provisional,Currency::Pending,Currency::Stale,Currency::Unknown}) {
        status.currency = currency;
        CHECK(!eligible(view,run,false));
    }
    status = done; status.completeness = Completeness::Partial;
    CHECK(!eligible(view,run,false));
    status = done; status.validation = Validation::Invalid;
    CHECK(!eligible(view,run,false));
    status = done; status.execution = Execution::Cancelled;
    CHECK(!eligible(view,run,false));
    status = done;
    auto& surfaces = view.result.surfaces;
    std::swap(surfaces[0],surfaces[1]);
    CHECK(!eligible(view,run,false));
    std::swap(surfaces[0],surfaces[1]);
    auto& records = surfaces[0].records;
    records.push_back(fixture());
    CHECK(!eligible(view,run,false));
    records[1].key.index.i = -1;
    records[1].horizontal = Horizontal{-.5,.5};
    CHECK(!eligible(view,run,false));
    std::swap(records[0],records[1]);
    CHECK(eligible(view,run,false));
    records[0].supportAtCenter = Indeterminate{Cause::Numeric};
    CHECK(!eligible(view,run,false));
    CHECK(!query.continuation->matches(view));
}

int main() {
    evidence();
    providers();
    lifecycle();
    std::cout << "synthetic evidence providers lifecycle queries OK\n";
}
