#pragma once

#include "scene/Scene.h"
#include <QMatrix4x4>
#include <QPointF>
#include <array>
#include <vector>

namespace en {

struct Vertex {
    QVector3D position;
    QVector3D normal;
};

struct Range {
    int first = 0;
    int count = 0;
};

// Tramos de un único buffer del viewport. Las instancias comparten los vértices.
struct Geometry {
    Range grid, majorGrid, cube, sphere, cylinder;
    std::array<Range, 3> axes;
    std::vector<Vertex> data;
    Geometry();
    Range mesh(const MeshRef& ref) const;
    Uuid pick(const Scene& scene, const QMatrix4x4& vp, QPointF ndc) const;
};

} // namespace en
