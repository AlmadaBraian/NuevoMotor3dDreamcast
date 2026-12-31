#include "Manipulator.h"

#include <QPainter>
#include <QtMath>
#include <algorithm>
#include <cmath>

namespace en {
namespace {
constexpr double length = 94;
constexpr double radius = 78;
constexpr int segments = 96;

double norm(QPointF p) { return std::hypot(p.x(), p.y()); }
double cross(QPointF a, QPointF b) { return a.x()*b.y() - a.y()*b.x(); }

double distanceToSegment(QPointF p, QPointF a, QPointF b)
{
    const auto d = b - a;
    const double len2 = QPointF::dotProduct(d, d);
    if (!len2)
        return norm(p - a);
    const double t = std::clamp(QPointF::dotProduct(p-a, d) / len2, 0., 1.);
    return norm(p - a - d*t);
}

QVector3D unit(int i)
{
    QVector3D v;
    v[i] = 1;
    return v;
}
} // namespace

Manipulator::Manipulator(const Scene& scene, const Uuid& id, Tool tool,
                         const QMatrix4x4& vp, QSize size) : tool_(tool)
{
    if (id.empty())
        return;
    const auto& entity = scene.entity(id);
    initial_ = entity.local;
    const QMatrix4x4 world(scene.worldMatrix(id).data());
    pivot_ = world.column(3).toVector3D();
    const auto clip = vp * QVector4D(pivot_, 1);
    if (clip.w() <= 0 || std::abs(clip.z()) > clip.w())
        return;
    const auto ndc = clip.toVector3DAffine();
    center_ = {(1 + ndc.x()) * size.width()/2., (1 - ndc.y()) * size.height()/2.};

    // Derivada de la proyección en el pivote. Incluye la división por W
    // para que también sirva lejos del centro en perspectiva.
    auto project = [&](QVector3D d) {
        const auto v = vp * QVector4D(d, 0);
        return QPointF((v.x() - ndc.x()*v.w()) * size.width(),
                       (ndc.y()*v.w() - v.y()) * size.height()) / (2*clip.w());
    };
    QMatrix4x4 parent;
    if (!entity.parent.empty())
        parent = QMatrix4x4(scene.worldMatrix(entity.parent).data());
    parentInverse_ = parent.inverted();

    // En Rz Ry Rx cada aro corresponde al campo Euler que se va a modificar.
    QMatrix4x4 basis = parent;
    for (int i = 2; i >= 0; --i) {
        auto& h = handles_[i];
        if (tool == Tool::Rotate) {
            const auto u = basis.mapVector(unit((i+1)%3));
            const auto v = basis.mapVector(unit((i+2)%3));
            h.u = project(u);
            h.v = project(v);
            // Cerca de la singularidad Euler los aros de X y Z coinciden.
            const bool overlap = i == 0 && std::abs(std::cos(qDegreesToRadians(initial_.rotationDegrees[1]))) < .15;
            const double factor = (overlap ? radius-16 : radius) / std::max({norm(h.u), norm(h.v), 1.e-9});
            h.u *= factor;
            h.v *= factor;
            for (int n = 0; n <= segments; ++n) {
                const double a = qDegreesToRadians(360. * n / segments);
                h.path << center_ + h.u*std::cos(a) + h.v*std::sin(a);
            }
            // Aro visto de canto. Usar la tangente de la mitad más cercana.
            if (std::abs(cross(h.u, h.v)) < 0.1 * radius * radius) {
                h.endOn = true;
                if (norm(h.u) >= norm(h.v))
                    h.u *= std::copysign(1., (vp * QVector4D(v, 0)).z()) / norm(h.u);
                else
                    h.u = h.v * (-std::copysign(1., (vp * QVector4D(u, 0)).z()) / norm(h.v));
            }
            basis.rotate(initial_.rotationDegrees[i], unit(i));
            continue;
        }

        const auto axis = tool == Tool::Move ? unit(i) : world.column(i).toVector3D().normalized();
        const auto direction = project(axis);
        h.pixels = norm(direction);
        h.depth = (vp * QVector4D(axis, 0)).w() / clip.w();
        if (h.pixels > 0)
            h.u = direction / h.pixels;
    }

    if (tool == Tool::Rotate)
        return;

    // Si dos ejes apuntan al mismo píxel, reservar un botón para el más
    // escorzado. También permite editar la profundidad sin cambiar de vista.
    const double reference = size.height() * vp.row(1).toVector3D().length() / (2*clip.w());
    for (int i = 0; i < 3; ++i) {
        auto& h = handles_[i];
        h.endOn = h.pixels < reference * .12;
        for (int j = 0; j < i; ++j) {
            auto& other = handles_[j];
            if (!h.endOn && !other.endOn && norm(h.u-other.u)*length < 18)
                (h.pixels < other.pixels ? h : other).endOn = true;
        }
    }
    int button = 0;
    for (auto& h : handles_) {
        if (h.endOn) {
            h.u = {0, -1};
            h.pixels = reference;
            h.depth = 0;
            h.path << center_ + QPointF(-36 - 24*button++, -36);
        } else {
            h.path << center_ + 9*h.u << center_ + length*h.u;
        }
    }
}

int Manipulator::hit(QPointF point) const
{
    int closest = -1;
    double best = 8;
    for (int i = 0; i < 3; ++i) {
        const auto& path = handles_[i].path;
        if (tool_ != Tool::Rotate && !path.isEmpty() && norm(point-path.last()) <= 10)
            return i;
        for (int j = 1; j < path.size(); ++j) {
            const double d = distanceToSegment(point, path[j-1], path[j]);
            if (d < best) {
                closest = i;
                best = d;
            }
        }
    }
    return closest;
}

void Manipulator::draw(QPainter& p, int highlight) const
{
    if (handles_[0].path.isEmpty())
        return;
    const QColor border("#141c2a");
    p.setRenderHint(QPainter::Antialiasing);
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < 3; ++i) {
            if ((i == highlight) != (pass == 1))
                continue;
            const auto& h = handles_[i];
            const auto color = i == highlight ? QColor("#ffda86") : axisColors[i];
            p.setPen(QPen(border, 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPolyline(h.path);
            p.setPen(QPen(color, 2.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPolyline(h.path);
            if (tool_ == Tool::Rotate)
                continue;

            const auto tip = h.path.last();
            p.setBrush(color);
            p.setPen(QPen(border, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            if (h.endOn) {
                p.drawEllipse(tip, 9, 9);
                p.drawText(QRectF(-9, -9, 18, 18).translated(tip), Qt::AlignCenter, QString("XYZ").at(i));
            } else if (tool_ == Tool::Move) {
                const QPointF side(-h.u.y(), h.u.x());
                p.drawPolygon(QPolygonF{tip + h.u*5, tip - h.u*12 + side*7, tip - h.u*12 - side*7});
            } else {
                p.drawRect(QRectF(-6,-6,12,12).translated(tip));
            }
        }
    }
    p.setBrush(QColor("#e2e7f2"));
    p.setPen(QPen(border, 1.5));
    p.drawEllipse(center_, 4, 4);
}

void Manipulator::begin(int axis, QPointF point)
{
    axis_ = axis;
    start_ = previous_ = point;
}

Transform Manipulator::drag(QPointF point, float snap)
{
    auto result = initial_;
    const auto& h = handles_[axis_];
    const double delta = QPointF::dotProduct(point - start_, h.u);
    if (tool_ == Tool::Move) {
        if (std::abs(delta) < 0.5)
            return result;
        // Invertir la proyección a lo largo de la recta, sin cruzar su punto de fuga.
        double distance = delta / std::max(h.pixels - h.depth*delta, 0.05*h.pixels);
        if (snap > 0)
            distance = std::round((pivot_[axis_] + distance)/snap)*snap - pivot_[axis_];
        const auto direction = parentInverse_.mapVector(unit(axis_));
        auto desired=result.position;
        for (int i = 0; i < 3; ++i)
            desired[i] = std::clamp(float(initial_.position[i] + distance*direction[i]),
                                            -9999.f, 9999.f);
        try{translateTo(result,desired);}catch(const std::invalid_argument&){return initial_;}
    } else if (tool_ == Tool::Scale) {
        result.scale[axis_] = std::clamp(float(initial_.scale[axis_]*(1 + delta/length)), .01f, 100.f);
    } else {
        if (h.endOn) {
            angle_ = qRadiansToDegrees(delta / radius);
        } else {
            // Coordenadas en el plano del aro. Acumular arcos cortos permite
            // pasar por +/-180 grados sin saltos y dar más de una vuelta.
            auto onRing = [&](QPointF p) {
                return QPointF(cross(p-center_, h.v), cross(h.u, p-center_));
            };
            const auto a = onRing(previous_), b = onRing(point);
            angle_ += qRadiansToDegrees(std::atan2(cross(a,b), QPointF::dotProduct(a,b)));
        }
        previous_ = point;
        result.rotationDegrees[axis_] = std::clamp(float(initial_.rotationDegrees[axis_] + angle_),
                                                    -9999.f, 9999.f);
    }
    try{refreshPosition(result);}catch(const std::invalid_argument&){return initial_;}
    return result;
}

} // namespace en
