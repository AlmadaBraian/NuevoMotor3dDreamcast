#pragma once

#include "EditorCamera.h"
#include "Geometry.h"
#include "Manipulator.h"
#include "scene/Scene.h"

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <memory>
#include <optional>

namespace en {

class Viewport final : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
public:
    explicit Viewport(const Scene& scene, QWidget* parent = nullptr);
    ~Viewport() override;
    static QSurfaceFormat surfaceFormat();
    void select(const Uuid& id);
    void frameSelection();
    void resetCamera();
    void showGrid(bool visible);
    void showAxes(bool visible);
    void setView(View mode);
    void setTool(Tool tool);
    void setSnap(float interval);
    bool dragging() const { return drag_.has_value(); }
    bool ready() const { return program_ && program_->isLinked() && vao_.isCreated(); }

signals:
    void selectionRequested(const Uuid& id);
    void viewChanged(View mode);
    void transformPreview(const Uuid& id, const Transform& value);
    void transformFinished(const Uuid& id, const Transform& before, const Transform& after);

protected:
    void initializeGL() override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    bool event(QEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    void releaseResources();
    void drawCompass(QPainter& painter, const QMatrix4x4& view);
    QMatrix4x4 viewProjection() const;
    void finishGesture();
    void movePointer(QPointF point);
    void highlight(int axis);

    const Scene& scene_;
    Uuid selected_;
    EditorCamera camera_;
    enum class Gesture { Idle, Select, Orbit, Pan, Transform };
    Gesture gesture_ = Gesture::Idle;
    Qt::MouseButton button_ = Qt::NoButton;
    Tool tool_ = Tool::Move;
    std::optional<Manipulator> drag_;
    int hover_ = -1;
    float snap_ = 0;
    QPointF lastMouse_;
    bool grid_ = true;
    bool axes_ = true;
    Geometry geometry_;
    std::unique_ptr<QOpenGLShaderProgram> program_;
    QOpenGLBuffer vertices_;
    QOpenGLVertexArrayObject vao_;
};

} // namespace en
