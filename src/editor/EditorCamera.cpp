#include "EditorCamera.h"

#include <QtMath>
#include <algorithm>
#include <cmath>

namespace en {


QMatrix4x4 EditorCamera::view() const
{
    QMatrix4x4 matrix;
    matrix.translate(0, 0, -distance_);
    if (mode_ == View::Perspective) {
        matrix.rotate(-roll,0,0,1);
        matrix.rotate(pitch_, 1, 0, 0);
        matrix.rotate(-yaw_, 0, 1, 0);
    } else if (mode_ == View::Top) {
        matrix.rotate(90, 1, 0, 0);
    } else if (mode_ == View::Side) {
        matrix.rotate(-90, 0, 1, 0);
    }
    matrix.translate(-target_);
    return matrix;
}

QMatrix4x4 EditorCamera::projection(float aspect) const
{
    QMatrix4x4 matrix;
    if (mode_ == View::Perspective) {
        if(vertical>0)
            matrix.ortho(-aspect*vertical/2,aspect*vertical/2,-vertical/2,vertical/2,nearClip,farClip);
        else matrix.perspective(fov,aspect,nearClip?nearClip:distance_*.005f,farClip?farClip:distance_+250);
    } else {
        const float half = distance_ * std::tan(qDegreesToRadians(fov / 2));
        matrix.ortho(-aspect * half, aspect * half, -half, half,
                     distance_ - 500, distance_ + 500);
    }
    return matrix;
}

void EditorCamera::orbit(QPointF delta)
{
    if (delta.isNull())
        return;
    if (mode_ != View::Perspective) {
        yaw_ = mode_ == View::Side ? 90 : 0;
        pitch_ = mode_ == View::Top ? 90 : 0;
        mode_ = View::Perspective;
    }
    yaw_ = std::fmod(yaw_ - delta.x() * 0.35, 360.0);
    pitch_ = std::clamp(pitch_ + float(delta.y()) * 0.35f, -89.0f, 89.0f);
}

void EditorCamera::pan(QPointF delta, int height)
{
    const float units = 2 * distance_ * std::tan(qDegreesToRadians(fov / 2)) / std::max(height, 1);
    const auto axes = view();
    target_ += units * (-delta.x() * axes.row(0).toVector3D() + delta.y() * axes.row(1).toVector3D());
}

void EditorCamera::zoom(float steps)
{
    distance_ = std::clamp(distance_ * std::pow(0.85f, steps), 0.05f, 500.0f);
}

void EditorCamera::frame(const QMatrix4x4& model)
{
    target_ = model.column(3).toVector3D();
    const float size = std::max({model.column(0).toVector3D().length(),
                                 model.column(1).toVector3D().length(),
                                 model.column(2).toVector3D().length()});
    distance_ = std::clamp(3 * size, 0.05f, 500.0f);
}

} // namespace en
