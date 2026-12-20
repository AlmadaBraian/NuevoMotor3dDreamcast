#pragma once

#include <QMatrix4x4>
#include <QPointF>

namespace en {

enum class View { Perspective, Top, Front, Side };

class EditorCamera {
public:
    View mode() const { return mode_; }
    void setMode(View mode) { mode_ = mode; }
    QMatrix4x4 view() const;
    QMatrix4x4 projection(float aspect) const;
    void orbit(QPointF delta);
    void pan(QPointF delta, int height);
    void zoom(float steps);
    void frame(const QMatrix4x4& model);

private:
    View mode_ = View::Perspective;
    QVector3D target_{0, 0.75f, 0};
    float yaw_ = 28;
    float pitch_ = 26;
    float distance_ = 9.5f;
};

} // namespace en
