#pragma once
#include "Scene.h"

namespace en::figures {
enum class Shape { Rectangle, Square, Triangle, Circle, Ellipse, Regular, Free, Trapezoid, Semicircle };
// Local profile in XZ, positive winding about Y. Width is the diameter for round shapes.
struct Profile {
    Shape shape = Shape::Rectangle;
    double width = 1, depth = 1, upperWidth = .5;
    int segments = 24;
    Ring outline;
};
enum class Growth { Forward, Reverse, Centered };
struct Extrusion {
    Point direction{0,1,0};
    double length = 1, endScale = 1;
    Growth growth = Growth::Forward;
    bool startCap = true, endCap = true;
};
enum class Region { Start, End, Side };
struct Face {
    Region region;
    std::vector<size_t> loop;
    std::vector<std::array<double,2>> uv{};
};
struct Geometry {
    Ring vertices;
    std::vector<Face> faces;
};
enum class Kind { Flat, Extruded, Ellipsoid, Hemisphere };
struct Definition {
    Kind kind=Kind::Flat;
    Profile base;
    Extrusion extrusion;
    int bands=12;
    std::optional<Geometry> direct;
};
void checkDerived(const Definition&);
Geometry evaluate(const Definition&);
void validateMesh(const Geometry&);
Geometry editableGeometry(const Definition&);
enum class Operation { Move, Rotate, Scale, Split, Remove, Merge, Align, Extrude, RemoveFace };
struct Change {
    Operation op=Operation::Move;
    std::vector<size_t> points;
    size_t face=0;
    Point delta{};
    int axis=1;
    double value=0;
};
Geometry modified(Geometry,const Change&);
Ring topFace(const Definition&);
Ring profile(const Profile&);
enum class Edit { MoveVertex, MoveEdge, InsertAfter, Remove, MergeNext, AlignX, AlignZ };
// Operate on the authored free outline, never the normalized render order.
Profile edit(const Profile&, Edit, size_t index, Point delta = {});
Geometry extrude(const Profile&, const Extrusion&);
Geometry ellipsoid(Point radii, int segments, int bands, bool half);
}
