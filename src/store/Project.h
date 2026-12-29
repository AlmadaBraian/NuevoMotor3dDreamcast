#pragma once
#include "scene/StaticModel.h"
#include "scene/SampleScene.h"
#include <map>
#include <unordered_set>
#include <memory>
namespace en {
struct PrimitiveDefinition { MeshRef ref; std::string generator; int version=1; };
inline const std::array<PrimitiveDefinition,4> basic{{
    {sample::cube,"cube"}, {sample::sphere,"sphere"},
    {sample::cylinder,"cylinder"}, {sample::plane,"plane"}
}};
struct TemplateVersion {
    CameraLink link;
    CameraComponent defaults;
    std::optional<Path3D> path;
};
struct Resource {
    std::shared_ptr<const TemplateVersion> blueprint{};
    MeshRef ref;
    std::string source, digest;
    std::map<std::string,std::string> originals;
    std::map<std::string,PartId> mapping;
    std::shared_ptr<const StaticModel> preview;
};
struct Authority {
    Uuid id;
    std::string name, type, root, diagnostic;
    int version=1;
    bool readable=false, writable=false;
};
struct Catalog : Authority {
    std::vector<Resource> resources;
    std::map<Uuid,std::string> unavailable;
    std::vector<std::string> locations;
};
struct SceneDocument {
    Uuid project;
    std::string name;
    Scene scene;
    std::unordered_set<Uuid> hidden{}, locked{};
    int version=2;
    static constexpr const char* type="scene";
};
struct Project : Authority {
    std::vector<Catalog> catalogs;
    std::vector<SceneDocument> scenes;
};
}