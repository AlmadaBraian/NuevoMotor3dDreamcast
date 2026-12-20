#include "Geometry.h"
#include "scene/SampleScene.h"

#include <cmath>

namespace en {

Geometry::Geometry()
{
    int first = 0;
    auto finish = [&] {
        const int next = int(data.size());
        const Range range{first, next - first};
        first = next;
        return range;
    };
    auto line = [&](QVector3D a, QVector3D b) {
        data.push_back({a, {}});
        data.push_back({b, {}});
    };
    auto quad = [&](Vertex a, Vertex b, Vertex c, Vertex d) {
        data.insert(data.end(), {a, b, c, a, c, d});
    };

    for (bool major : {false, true}) {
        for (int i = -50; i <= 50; ++i) {
            if ((i % 5 == 0) != major)
                continue;
            const float p = float(i);
            line({p, 0, -50}, {p, 0, 50});
            line({-50, 0, p}, {50, 0, p});
        }
        (major ? majorGrid : grid) = finish();
    }

    const QVector3D unit[] = {{1,0,0}, {0,1,0}, {0,0,1}};
    for (int i = 0; i < 3; ++i) {
        line({}, unit[i] * (i == 1 ? 3 : 8));
        axes[i] = finish();
    }
    for (int i = 0; i < 3; ++i) {
        for (float sign : {-1.f, 1.f}) {
            const QVector3D n = unit[i] * sign;
            const QVector3D u = unit[(i+1) % 3] * 0.5f;
            const QVector3D v = QVector3D::crossProduct(n, u);
            const QVector3D p = n * 0.5f;
            quad({p-u-v, n}, {p+u-v, n}, {p+u+v, n}, {p-u+v, n});
        }
    }
    cube = finish();

    constexpr int slices = 48;
    constexpr float pi = 3.14159265f;
    auto radial = [](int i) {
        const float angle = 2 * pi * i / slices;
        return QVector3D(std::cos(angle), 0, std::sin(angle));
    };
    auto point = [&](int i, int j) {
        const float angle = pi * (float(j) / (slices / 2) - 0.5f);
        const auto n = radial(i) * std::cos(angle) + unit[1] * std::sin(angle);
        return Vertex{n * 0.5f, n};
    };
    for (int i = 0; i < slices; ++i)
        for (int j = 0; j < slices / 2; ++j)
            quad(point(i,j), point(i,j+1), point(i+1,j+1), point(i+1,j));
    sphere = finish();

    const auto up = unit[1];
    const auto h = up * 0.5f;
    for (int i = 0; i < slices; ++i) {
        const auto a = radial(i);
        const auto b = radial(i+1);
        const auto p = a * 0.5f;
        const auto q = b * 0.5f;
        quad({p-h, a}, {p+h, a}, {q+h, b}, {q-h, b});
        data.insert(data.end(), {{h, up}, {q+h, up}, {p+h, up},
                                 {-h, -up}, {p-h, -up}, {q-h, -up}});
    }
    cylinder = finish();
    const QVector3D x(.5f,0,0), z(0,0,.5f);
    for (auto n : {up, -up}) {
        const auto v = n.y() * z;
        quad({-x-v,n}, {-x+v,n}, {x+v,n}, {x-v,n});
    }
    plane = finish();
}

Range Geometry::mesh(const MeshRef& ref) const
{
    if (ref == sample::plane) return plane;
    if (ref == sample::cube) return cube;
    if (ref == sample::sphere) return sphere;
    if (ref == sample::cylinder) return cylinder;
    return {};
}

Uuid Geometry::pick(const Scene& scene, const QMatrix4x4& vp, QPointF ndc,
              const std::unordered_set<Uuid>& hidden, QVector3D* point) const
{
    // Segmento entre los planos de recorte. Su parámetro se conserva al
    // llevarlo a cada espacio local, incluso con escalas distintas.
    const auto inverse = vp.inverted();
    const auto nearPoint = inverse.map(QVector3D(ndc.x(), ndc.y(), -1));
    const auto farPoint = inverse.map(QVector3D(ndc.x(), ndc.y(), 1));
    float closest = 1;
    Uuid hit;
    for (const auto& entity : scene.entities()) {
        if (hidden.count(entity.id)) continue;
        const auto range = mesh(entity.mesh);
        bool ok;
        const auto local = QMatrix4x4(scene.worldMatrix(entity.id).data()).inverted(&ok);
        if (!ok || !range.count)
            continue;
        const auto origin = local.map(nearPoint);
        const auto ray = local.mapVector(farPoint - nearPoint);
        for (int i = range.first; i < range.first + range.count; i += 3) {
            // Möller-Trumbore, con el mismo descarte de caras traseras que OpenGL.
            const auto& a = data[i].position;
            const auto ab = data[i+1].position - a;
            const auto ac = data[i+2].position - a;
            const auto p = QVector3D::crossProduct(ray, ac);
            const float det = QVector3D::dotProduct(ab, p);
            if (det <= 0)
                continue;
            const auto offset = origin - a;
            const float u = QVector3D::dotProduct(offset, p);
            const auto q = QVector3D::crossProduct(offset, ab);
            const float v = QVector3D::dotProduct(ray, q);
            if (u < 0 || v < 0 || u + v > det)
                continue;
            const float t = QVector3D::dotProduct(ac, q) / det;
            if (t >= 0 && t <= closest) {
                closest = t;
                hit = entity.id;
            }
        }
    }
    if (point && !hit.empty()) *point = nearPoint + closest * (farPoint - nearPoint);
    return hit;
}

} // namespace en
