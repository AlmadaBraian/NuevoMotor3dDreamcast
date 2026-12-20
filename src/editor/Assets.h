#pragma once
#include "scene/Scene.h"
#include <QString>
#include <array>

namespace en {
struct Asset {
    QString name, category;
    MeshRef mesh;
    QByteArray key() const { return QByteArray::fromStdString(mesh.catalog + "/" + mesh.resource); }
};
const std::array<Asset, 4>& assets();
inline constexpr auto assetMime = "application/x-enlace-mesh";

enum class PlacementMode { Free, Grid, Surface };
struct Placement {
    PlacementMode mode = PlacementMode::Free;
    float height = 0, step = 1;
    bool continuous = false;
};
}
