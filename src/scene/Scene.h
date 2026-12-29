#pragma once

#include <array>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace en {

using Uuid = std::string;
using Vec3 = std::array<float, 3>;
using Matrix = std::array<float, 16>; // Filas contiguas, vectores columna.

struct Transform {
    Vec3 position{};
    Vec3 rotationDegrees{};
    Vec3 scale{1, 1, 1};
};

// El tipo de la referencia identifica la clase de recurso (malla).
struct MeshRef {
    Uuid catalog;
    Uuid resource;

    bool operator==(const MeshRef& other) const {
        return catalog == other.catalog && resource == other.resource;
    }
};

// La definición compartida se referencia mediante Entity::mesh.
struct ImportedHierarchyInstance {
    Uuid id;
    Transform offset;
};

enum class CameraStyle { Fixed, Follow, Orbit };
struct CameraComponent {
    CameraStyle style=CameraStyle::Fixed;
    bool ortho=false,volume=true;
    double distance=8,height=0,fov=48,size=10,nearPlane=.05,farPlane=300;
    Uuid target; // Empty means the session player in tracking modes.
    std::array<bool,2> assigned{};
    std::array<int,2> access{-1,-1}; // Inherit by style unless explicitly configured.
};
struct Entity {
    Uuid id;
    std::string name;
    Uuid parent; // Vacío para entidades raíz.
    MeshRef mesh; // Ambos UUID vacíos indican ausencia de malla.
    Transform local;
    ImportedHierarchyInstance instance{};
    std::optional<CameraComponent> camera{};
};

// For transient root entities without a parent in the authored scene.
Matrix rootModelMatrix(const Entity&);

using Point = std::array<double,3>;
using Ring = std::vector<Point>;
struct Cut { Uuid id; bool hole; Ring points; };
struct Support {
    Uuid id,anchor,level;
    std::string name,source; // manual, face, bounds
    Ring points;
    std::vector<Cut> cuts;
    bool edited=false;
};
struct Floor {
    Uuid id;
    std::string name;
    double height;
    std::vector<Uuid> members;
};
struct Space {
    std::vector<Support> supports;
    std::vector<Floor> floors;
    bool empty() const {return supports.empty() && floors.empty();}
};

class Scene {
public:
    Space space;
    // Cada padre precede a sus hijos.
    Scene(Uuid id, std::vector<Entity> entities);
    const Uuid& id() const { return id_; }
    const std::vector<Entity>& entities() const { return entities_; }
    const Entity& entity(const Uuid& id) const;
    void setTransform(const Uuid& id, const Transform& local);
    Matrix modelMatrix(const Uuid& id) const;
    Matrix worldMatrix(const Uuid& id) const;

private:
    Uuid id_;
    std::vector<Entity> entities_;
    std::unordered_map<Uuid, std::size_t> index_;
};

} // namespace en
