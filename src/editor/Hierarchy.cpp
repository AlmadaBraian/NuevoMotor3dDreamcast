#include "Hierarchy.h"
#include <QMatrix4x4>
#include <cmath>
#include <stdexcept>

namespace en {
Ids subtree(const Scene& scene, const Uuid& root)
{
    Ids ids{root};
    for (const auto& item : scene.entities())
        if (ids.count(item.parent))
            ids.insert(item.id);
    return ids;
}

namespace {
// Inversa provisional de T Rz Ry Rx S con escalas positivas (P-03).
Transform decompose(const QMatrix4x4& matrix)
{
    Transform t;
    QVector3D axes[3];
    for (int i = 0; i < 3; ++i) {
        t.position[i] = matrix(i,3);
        auto v = matrix.column(i).toVector3D();
        t.scale[i] = v.length();
        if (!(t.scale[i] >= .01f && t.scale[i] <= 100 && std::abs(t.position[i]) <= 9999))
            throw std::invalid_argument("La posición o escala local excedería los límites del inspector.");
        axes[i] = v / t.scale[i];
        for (int j = 0; j < i; ++j)
            if (std::abs(QVector3D::dotProduct(axes[i], axes[j])) > 1e-5f)
                throw std::invalid_argument("El cambio requiere cizallamiento, incompatible con Transform.");
    }
    const auto& x = axes[0];
    const auto& y = axes[1];
    const auto& z = axes[2];
    constexpr float deg = 180.f / 3.14159265f;
    const float cosY = std::hypot(x.x(), x.y());
    t.rotationDegrees[1] = deg * std::atan2(-x.z(), cosY);
    if (cosY > 1e-6f) {
        t.rotationDegrees[0] = deg * std::atan2(y.z(), z.z());
        t.rotationDegrees[2] = deg * std::atan2(x.y(), x.x());
    } else {
        t.rotationDegrees[2] = deg * std::atan2(-y.x(), y.y());
    }
    return t;
}
}

Scene reparent(const Scene& scene, const Uuid& root, const Uuid& parent)
{
    const auto branch = subtree(scene, root);
    if (branch.count(parent))
        throw std::invalid_argument("Una entidad no puede depender de sí misma ni de un descendiente.");
    auto moved = scene.entity(root);
    if (moved.parent == parent) return scene;
    if(moved.local.constructed)throw std::invalid_argument("No se puede cambiar el padre sin certificar la posición construida.");
    QMatrix4x4 inverse;
    if (!parent.empty()) {
        bool ok;
        inverse = QMatrix4x4(scene.worldMatrix(parent).data()).inverted(&ok);
        if (!ok) throw std::invalid_argument("La matriz del padre no es invertible.");
    }
    moved.local = decompose(inverse * QMatrix4x4(scene.worldMatrix(root).data()));
    moved.parent = parent;
    std::vector<Entity> items;
    for (const auto& e : scene.entities())
        if (!branch.count(e.id)) items.push_back(e);
    items.push_back(moved);
    for (const auto& e : scene.entities())
        if (branch.count(e.id) && e.id != root) items.push_back(e);
    Scene result(scene.id(), std::move(items));
    result.space=scene.space;result.shows=scene.shows;
    for (const auto& id : branch) {
        const auto a = scene.worldMatrix(id), b = result.worldMatrix(id);
        for (size_t i = 0; i < a.size(); ++i)
            if (!std::isfinite(a[i]) || !std::isfinite(b[i]) ||
                std::abs(a[i]-b[i]) > 1e-5f + 1e-6f * std::abs(a[i]))
                throw std::invalid_argument("No se conserva la transformación global con suficiente precisión.");
    }
    return result;
}
}
