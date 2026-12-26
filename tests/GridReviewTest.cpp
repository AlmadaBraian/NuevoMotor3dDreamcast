#include "grid/Contracts.h"
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace en::grid;

static Effective resolveFrame(double origin = 0, double side = 1, double degrees = 0) {
    return resolve({Settings{side,origin,0,degrees,Policy::Minimum,.75}}, Declaration::inherited());
}

static Candidate evidence(double area, SupportClass classification, std::vector<double> components) {
    Candidate c{{{"project","scene","support"},{0,0},resolveFrame().context.value()}};
    c.existence = area > 0 ? Existence::Exists : Existence::Discarded;
    c.horizontal = Horizontal{.5,.5};
    c.planeHeight = 1.;
    c.supportAtCenter = classification;
    c.nominalArea = 1.;
    c.supportArea = c.coverageOverNominal = area;
    c.componentCount = components.size();
    c.componentAreas = std::move(components);
    c.restrictionAtCenter = Restriction::Outside;
    c.restrictedArea = 0.;
    if (area > 0) c.restrictedFraction = RestrictedFraction{0.};
    c.responsible = std::vector<en::ExclusionRef>{};
    return c;
}

class WrongAndCancelled final : public Provider {
public:
    explicit WrongAndCancelled(std::atomic_bool& flag) : cancel(flag) {}
    Provenance origin() const override { return {"test",0,true}; }
    bool supports(const Operation& op) const override { return std::holds_alternative<Area>(op); }
    Reply evaluate(const Request&) const override {
        cancel.store(true);
        return {{Validation::Valid,Execution::Finished,Completeness::Complete,Currency::Current,
                 {{Cause::Unknown,"provider","preserve"}}},origin(),Value{Location::Inside}};
    }
private:
    std::atomic_bool& cancel;
};

int main() {
    int failures = 0;
    auto check = [&](const char* name, bool passed) {
        std::cout << " " << name << (passed ? " PASS" : " FAIL") << '\n';
        if (!passed) ++failures;
    };
    std::cout << std::setprecision(17);
    const auto projection = project(resolveFrame(0x1p-54).context.value(),{1,0});
    std::cout << "U=" << (projection ? std::to_string(projection->u) : "unevaluable");
    check("H01", !projection || locate(*projection) == Index{0,0});

    const auto point = center(resolveFrame(0x1p51,.75).context.value(),{0,0});
    std::cout << "center known=" << bool(point);
    if (point) std::cout << " dx=" << point->x - 0x1p51;
    check("H02", !point || point->x - 0x1p51 == .375);

    const auto first = resolveFrame(0,1,-1);
    const auto second = resolveFrame(0,1,std::nextafter(-1.,0.));
    std::cout << "same context=" << (first.context == second.context);
    check("H03", first.context && first.context->degrees() == 359 &&
          ((!second.context && second.state == Resolution::Unevaluable) ||
           (second.context && !(second.context == first.context))));

    auto assess = [&](const char* name, const Candidate& c, Validation expected) {
        const auto result = checkEvidence(c);
        std::cout << "valid=" << (result == Validation::Valid);
        check(name,result == expected);
    };
    assess("H04",evidence(1,SupportClass::Hole,{1}),Validation::Invalid);
    assess("H05",evidence(0,SupportClass::Interior,{}),Validation::Invalid);
    assess("H06",evidence(.75,SupportClass::Interior,{.25,.5}),Validation::Incomplete);

    std::atomic_bool flag{false};
    const Snapshot snapshot({"project","scene",first.context.value(),Mode::Own,{1,1},
                             {"test",0,true},{},{},Validation::Valid});
    auto reply = dispatch(WrongAndCancelled(flag),{snapshot,1,Area{}, {},flag});
    bool cancelled = false, mismatch = false, preserved = false;
    for (const auto& d : reply.status.diagnostics) {
        cancelled |= d.cause == Cause::Cancelled;
        mismatch |= d.cause == Cause::Internal;
        preserved |= d.scope == "provider";
    }
    std::cout << "known=" << bool(known(reply.property)) << " contract error=" << mismatch;
    check("H07", cancelled && mismatch && preserved && reply.status.execution == Execution::Cancelled &&
          !known(reply.property) && reply.status.completeness == Completeness::None);
    // Independent controls for representable neighbors and exact equivalence.
    const auto lower = project(resolveFrame(0x1p-53).context.value(),{1,0});
    check("boundary neighbor",lower && lower->u == std::nextafter(1.,0.));
    const auto exact = center(resolveFrame(0x1p51,1).context.value(),{0,0});
    check("representable center",exact && exact->x - 0x1p51 == .5);
    check("equivalent angle",first.context == resolveFrame(0,1,359).context);

    auto c = evidence(.75,SupportClass::Interior,{.25,.5});
    c.centralComponentArea = Indeterminate{Cause::Numeric};
    check("numeric",!known(c.centralComponentArea) && checkEvidence(c) == Validation::Incomplete &&
          std::get<Indeterminate>(c.centralComponentArea).cause == Cause::Numeric);
    c.centralComponentArea = Unevaluable{Cause::InsufficientData};
    check("unevaluable",!known(c.centralComponentArea) && checkEvidence(c) == Validation::Incomplete);
    c.centralComponentArea = NotApplicable{};
    check("required",!known(c.centralComponentArea) && checkEvidence(c) == Validation::Incomplete);
    c.centralComponentArea = .25;
    check("complete components",checkEvidence(c) == Validation::Valid);
    c.supportAtCenter = SupportClass::Hole;
    c.centralComponentArea = NotApplicable{};
    check("not applicable",checkEvidence(c) == Validation::Valid);
    c.supportAtCenter = Indeterminate{Cause::Numeric};
    check("partial classification",checkEvidence(c) == Validation::Incomplete && known(c.supportArea));
    check("zero area position",!evidence(0,SupportClass::Interior,{}).supportedPosition());

    Status status{Validation::Valid,Execution::Running,Completeness::Complete,Currency::Current};
    check("running",!status.ready());
    status.execution = Execution::Finished;
    Run run{"project","scene",c.key.context,{1,1},1};
    View empty{{run,{},status,{"source",1,false}},1,run,1};
    const auto inspection = inspectPublication(empty,run,false);
    check("unverified scope",inspection.structurallyConsistent &&
          inspection.coverage == ScopeCoverage::Unverified && !publishable(empty,run,false));
    for (auto direction : {Vertical::Direction::Above, Vertical::Direction::Below,
                           Vertical::Direction::Nearest}) {
        Query query{Vertical{{.5,.5},1,direction}};
        check("vertical request",std::get<Vertical>(query.selector).direction == direction);
    }
    auto other = c.key;
    other.owner.surface = "second";
    Page page{status,{{c.key,2.,Unevaluated{}},{other,2.,Unevaluated{}}},{},VerticalOutcome::Tied};
    check("tie",page.hits.size() == 2 && *known(page.vertical) == VerticalOutcome::Tied);
    page.vertical = Indeterminate{Cause::Numeric};
    page.status.completeness = Completeness::Partial;
    check("uncertain vertical",!known(page.vertical) && !page.status.ready());
    Within region{{},Within::Match::SupportIntersection,RegionalContact::IncludeZeroArea};
    page.hits[0].contact = ContactKind::PointOnly;
    page.hits[1].contact = ContactKind::EdgeOnly;
    check("contacts",region.contacts != RegionalContact::PositiveAreaOnly &&
          *known(page.hits[0].contact) != *known(page.hits[1].contact));
    return failures ? 1 : 0;
}
