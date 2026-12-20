#pragma once

#include "scene/Scene.h"
#include <QColor>
#include <QMatrix4x4>
#include <QPolygonF>

class QPainter;

namespace en {

enum class Tool { Move, Rotate, Scale };

inline const QColor axisColors[] = {QColor("#ff727d"), QColor("#64da9c"), QColor("#629aff")};

// Proyección en píxeles lógicos. El dibujo y la prueba del cursor comparten
// los mismos trazos. Al pulsar se congela esta referencia para todo el gesto.
class Manipulator {
public:
    Manipulator(const Scene& scene, const Uuid& id, Tool tool, const QMatrix4x4& vp, QSize size);
    int hit(QPointF point) const;
    void draw(QPainter& painter, int highlight) const;
    void begin(int axis, QPointF point);
    Transform drag(QPointF point, float snap);
    const Transform& initial() const { return initial_; }
    int axis() const { return axis_; }

private:
    struct Handle {
        QPolygonF path;
        QPointF u, v;
        double pixels = 0;
        double depth = 0;
        bool endOn = false;
    };
    std::array<Handle, 3> handles_;
    Tool tool_;
    Transform initial_;
    QVector3D pivot_;
    QMatrix4x4 parentInverse_;
    QPointF center_;
    int axis_ = -1;
    QPointF start_, previous_;
    double angle_ = 0;
};

} // namespace en
