#pragma once
#include "Scene.h"
#include <cstdint>

namespace en {
// Los índices son enlaces internos de esta representación, nunca UUID.
struct PartId { Uuid parent, local; };
struct ImageData {
    PartId id;
    int width{}, height{};
    std::vector<uint8_t> rgba;
};
enum class Wrap { Repeat, Mirror, Clamp };
enum class Alpha { Opaque, Mask, Blend };
struct Material {
    PartId id;
    std::array<float,4> color{1,1,1,1};
    int image = -1;
    Alpha alpha = Alpha::Opaque;
    float cutoff = .5f;
    bool twoSided = false;
    bool unlit = false;
    Wrap wrapS = Wrap::Repeat, wrapT = Wrap::Repeat;
};
struct ModelVertex {
    Vec3 position{}, normal{};
    std::array<float,2> uv{};
};
struct Primitive {
    int material{};
    std::vector<ModelVertex> vertices;
    std::vector<uint32_t> indices;
};
struct ModelMesh {
    PartId id;
    std::vector<Primitive> primitives;
};
struct ModelNode {
    PartId id;
    int parent = -1, mesh = -1;
    Matrix local{};
};
struct StaticModel {
    MeshRef ref;
    std::vector<ImageData> images;
    std::vector<Material> materials;
    std::vector<ModelMesh> meshes;
    std::vector<ModelNode> nodes; // Padre antes de sus hijos.
    std::vector<std::string> warnings;
};
}
