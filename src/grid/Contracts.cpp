#include "Contracts.h"
#include <cmath>
#include <new>
#include <type_traits>

namespace en::grid {
static bool matches(const Operation& op, const Value& value) {
    return std::visit([&](const auto& item) {
        using T = std::decay_t<decltype(item)>;
        if constexpr (std::is_same_v<T, Validate>) return std::holds_alternative<Validation>(value);
        if constexpr (std::is_same_v<T, Classify>) return std::holds_alternative<Location>(value);
        if constexpr (std::is_same_v<T, Components>) return std::holds_alternative<std::vector<Region>>(value);
        if constexpr (std::is_same_v<T, Envelope>) return std::holds_alternative<Bounds>(value);
        if constexpr (std::is_same_v<T, Area> || std::is_same_v<T, Height>) {
            const auto number = std::get_if<double>(&value);
            return number && std::isfinite(*number) && (std::is_same_v<T, Height> || *number >= 0);
        }
        return std::holds_alternative<Region>(value);
    }, op);
}

Reply dispatch(const Provider& provider, const Request& request) {
    Reply reply{};
    auto fail = [&](Execution state, Cause reason) {
        reply.status.execution = state;
        reply.status.completeness = known(reply.property) ? Completeness::Partial : Completeness::None;
        reply.status.diagnostics.push_back({reason, "operation", "cannot publish"});
        return std::move(reply);
    };
    try {
        const auto source = provider.origin();
        reply.origin = source;
        if (request.cancelled) return fail(Execution::Cancelled, Cause::Cancelled);
        reply.status.validation = request.snapshot.get().conditions;
        if (reply.status.validation != Validation::Valid)
            return fail(Execution::Failed, reply.status.validation == Validation::Invalid ?
                        Cause::InvalidInput : Cause::InsufficientData);
        if (!provider.supports(request.operation))
            return fail(Execution::Unsupported, Cause::Unsupported);
        reply = provider.evaluate(request);
        reply.origin = source;
        // Check the reply before deciding what survives cancellation.
        const auto value = known(reply.property);
        if ((value && !matches(request.operation, *value)) ||
            (!value && reply.status.completeness == Completeness::Complete)) {
            reply.property = Unevaluable{Cause::Internal};
            reply.status.validation = Validation::Invalid;
            reply.status.diagnostics.push_back({Cause::Internal, "provider contract",
                                                "missing or incompatible result"});
            reply.status.completeness = Completeness::None;
            reply.status.execution = Execution::Failed;
        }
        if (request.cancelled) return fail(Execution::Cancelled, Cause::Cancelled);
        return reply;
    } catch (const std::bad_alloc&) {
        return fail(Execution::Failed, Cause::Resources);
    } catch (...) {
        return fail(Execution::Failed, Cause::Internal);
    }
}

bool invalidates(Change change, Mode mode) {
    if (change == Change::Visual) return false;
    return change != Change::General || mode == Mode::Inherit;
}

std::vector<Impact> previewRemoval(const ProjectSettings& project,
                                   const std::vector<SceneDependency>& scenes) {
    std::vector<Impact> affected;
    if (!project.general) return affected;
    for (const auto& scene : scenes) {
        const auto& declaration = scene.declaration;
        if (declaration.sceneVersion == 1 || declaration.sceneVersion == 2 ||
            declaration.mode == Mode::Inherit) {
            affected.push_back({scene.scene, resolve(project,declaration).state,
                                resolve({},declaration).state, scene.references});
        }
    }
    return affected;
}

static bool coherentRecords(const View& view, const Run& expected, bool cancelled) {
    const auto& scene = view.result;
    if (cancelled || !scene.status.ready() || !(scene.run == expected) ||
        !(view.indexSource == expected) || view.indexPublication != view.publication ||
        expected.project.empty() || expected.scene.empty()) return false;
    const Uuid* previous = nullptr;
    for (const auto& surface : scene.surfaces) {
        if (surface.origin.synthetic != scene.origin.synthetic ||
            !surface.status.ready() || surface.surface.empty() ||
            (previous && !(*previous < surface.surface))) return false;
        previous = &surface.surface;
        std::optional<Index> last;
        for (const auto& record : surface.records) {
            const auto& key = record.key;
            if (record.origin.synthetic != scene.origin.synthetic ||
                key.owner.project != expected.project || key.owner.scene != expected.scene ||
                key.owner.surface != surface.surface || !(key.context == expected.context) ||
                (last && !(*last < key.index)) || checkEvidence(record) != Validation::Valid)
                return false;
            last = key.index;
        }
    }
    return true;
}

PublicationCheck inspectPublication(const View& view, const Run& expected, bool cancelled) {
    return {coherentRecords(view,expected,cancelled), ScopeCoverage::Unverified};
}

bool publishable(const View& view, const Run& expected, bool cancelled, Audience audience) {
    const auto check = inspectPublication(view,expected,cancelled);
    return check.structurallyConsistent && (audience == Audience::Test ||
           (!view.result.origin.synthetic && check.coverage == ScopeCoverage::Complete));
}

bool Cursor::matches(const View& view) const {
    return publication == view.publication && inspectPublication(view,run,false).structurallyConsistent;
}
} // namespace en::grid
