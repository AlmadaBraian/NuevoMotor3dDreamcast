#pragma once

#include "CameraFlow.h"
#include "Presentation.h"
#include "ViewRules.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace en {

using Uuid = std::string;
using Vec3 = std::array<float, 3>;
using Matrix = std::array<float, 16>; // Filas contiguas, vectores columna.

using Point = std::array<double,3>;
struct Turn {
    int axis;
    double degrees;
    bool operator==(const Turn& b)const{return axis==b.axis&&degrees==b.degrees;}
    bool operator<(const Turn& b)const{return axis==b.axis?degrees<b.degrees:axis<b.axis;}
};
struct Term {
    std::vector<Turn> turns;
    Point vector;
    bool operator==(const Term& b)const{return turns==b.turns&&vector==b.vector;}
};
struct ConstructionPosition {
    Point base{},pivot{};
    std::vector<Term> terms;
    bool operator==(const ConstructionPosition& b)const{return base==b.base&&pivot==b.pivot&&terms==b.terms;}
};
struct Transform {
    Vec3 position{};
    Vec3 rotationDegrees{};
    Vec3 scale{1, 1, 1};
    // When present, position is only the derived manipulator/render cache.
    std::optional<ConstructionPosition> constructed{};
};
ConstructionPosition positionOf(const Transform&,Point local);
Point estimate(const ConstructionPosition&);
void refreshPosition(Transform&);
void translateTo(Transform&,Vec3);
std::string exactDecimal(double);
bool constructedScene(const class Scene&);

// El tipo de la referencia identifica la clase de recurso (malla).
struct MeshRef {
    Uuid catalog;
    Uuid resource;

    bool operator==(const MeshRef& other) const {
        return catalog == other.catalog && resource == other.resource;
    }
};

// La definición compartida se referencia mediante Entity::mesh.
namespace mapping { struct InstanceStyle; }
struct ImportedHierarchyInstance {
    Uuid id;
    Transform offset;
    std::shared_ptr<const mapping::InstanceStyle> appearance{};
};

enum class CameraStyle { Fixed, Follow, Orbit };
struct Interest {
    Uuid id; // Empty for a world point
    Vec3 point{};
    double weight=1, radius=.25;
    int priority=0;
    bool required=false;
};
struct Tracking {
    int x=1,y=1,z=1,turn=0,leadMode=0,stop=0,reverse=0,jump=0;
    double speed=8,accel=24,brake=24,angular=150,delay=0,lead=0,gap=5,warp=6;
    double offsetX=0,offsetZ=0;
    int behind=0,shape=0,units=0,soft=1,hard=1,correction=0,reference=0;
    double width=.18,height=.15,left=.15,right=.2,up=.15,down=.15,cx=0,cy=0,outer=1.6;
    int fit=1,aim=0,fallback=0,loss=0,recover=0;
    double margin=.1,limit=100,wait=1,stable=.25,weight=1,radius=.25;
    int priority=10,required=1;
    Uuid substitute;
    std::vector<Interest> group;
};
struct CameraLink {
    Uuid catalog,series,revision;
    int version=0;
};
struct CameraComponent {
    CameraLink link{};
    PathBinding travel{};
    std::optional<CameraLimits> limits{};
    std::optional<CameraPolicy> policy{};
    std::optional<Tracking> tracking;
    CameraStyle style=CameraStyle::Fixed;
    bool ortho=false,volume=true;
    double distance=8,height=0,fov=48,size=10,nearPlane=.05,farPlane=300;
    Uuid target; // Empty means the session player in tracking modes.
    std::array<bool,2> assigned{};
    std::array<int,2> access{-1,-1}; // Inherit by style unless explicitly configured.
};
struct Finish {
    std::string tint="#ffffff", label, png;
    double repeat=1, scale=1, degrees=0;
};
namespace figures { struct Definition; }
namespace mapping { struct Appearance; }
struct Construction {
    bool wall=false;
    Uuid exclusion;
    std::shared_ptr<const figures::Definition> figure;
    std::shared_ptr<const mapping::Appearance> appearance;
    std::array<Finish,2> faces{}; // Principal y resto.
};

struct Entity {
    Uuid id;
    std::string name;
    Uuid parent; // Vacío para entidades raíz.
    MeshRef mesh; // Ambos UUID vacíos indican ausencia de malla.
    Transform local;
    ImportedHierarchyInstance instance{};
    std::optional<CameraComponent> camera{};
    std::optional<CameraZone> zone{};
    std::optional<Construction> building{};
};

// For transient root entities without a parent in the authored scene.
Matrix rootModelMatrix(const Entity&);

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
    Presentations shows;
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
