#pragma once

#include "scene/Scene.h"
#include <QMatrix4x4>
#include <QPointF>
#include <array>
#include <unordered_set>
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
    Range grid, majorGrid, cube, sphere, cylinder, plane;
    std::array<Range, 3> axes;
    std::vector<Vertex> data;
    Geometry();
    Range mesh(const MeshRef& ref) const;
    Uuid pick(const Scene& scene, const QMatrix4x4& vp, QPointF ndc,
              const std::unordered_set<Uuid>& hidden = {}, QVector3D* point = nullptr) const;
};

} // namespace en
