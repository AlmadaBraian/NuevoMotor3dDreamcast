#pragma once

#include "scene/StaticModel.h"
#include <QVector2D>
#include <memory>
#include <map>
#include <QMatrix4x4>
#include <QPointF>
#include <array>
#include <unordered_set>
#include <vector>

namespace en {

struct Vertex {
    QVector3D position;
    QVector3D normal;
    QVector2D uv{};
};

struct Range {
    int first = 0;
    int count = 0;
};

namespace mapping {struct Surface;}
struct Section {
    Range range;
    int material;
    QVector3D center;
    bool reversed=false;
    int uvFirst=-1;
    std::shared_ptr<const mapping::Surface> overrideMaterial{};
};

struct ModelGeometry {
    std::shared_ptr<const StaticModel> source;
    Range range;
    std::vector<Section> sections;
    QVector3D center;
    float radius{};
};

// Tramos de un único buffer del viewport. Las instancias comparten los vértices.
struct Geometry {
    Range grid, majorGrid, cube, sphere, cylinder, plane;
    std::array<Range, 3> axes;
    std::vector<Vertex> data;
    Geometry();
    struct Generated {
        std::shared_ptr<const figures::Definition> definition;
        Range all, top, rest;
        std::shared_ptr<const mapping::Appearance> appearance;
        Matrix model{};
        std::vector<Range> faces;
        std::vector<bool> caps;
    };
    std::map<Uuid,Generated> generated;
    std::map<Uuid,std::shared_ptr<const mapping::InstanceStyle>> styles;
    std::map<Uuid,std::vector<Section>> styledSections;
    std::vector<QVector2D> instanceUV;
    bool syncFigures(const Scene&);
    Range entityMesh(const Entity&) const;
    std::vector<ModelGeometry> models;
    const ModelGeometry* find(const MeshRef& ref) const;
    void append(std::shared_ptr<const StaticModel> source);
    Range mesh(const MeshRef& ref) const;
    Uuid pick(const Scene& scene, const QMatrix4x4& vp, QPointF ndc,
              const std::unordered_set<Uuid>& hidden = {}, QVector3D* point = nullptr,
              bool includeMarkers = false, const Entity* preview = nullptr) const;
};

} // namespace en
