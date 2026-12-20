#pragma once

#include "Assets.h"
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
#include <deque>
#include <QOpenGLTexture>
#include <optional>

namespace en {

class Viewport final : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
public:
    explicit Viewport(const Scene& scene, QWidget* parent = nullptr);
    ~Viewport() override;
    static QSurfaceFormat surfaceFormat();
    void select(const Uuid& id, const std::unordered_set<Uuid>& selection,
                const std::unordered_set<Uuid>& hidden);
    void frameSelection();
    void resetCamera();
    EditorCamera camera() const { return camera_; }
    void restoreCamera(EditorCamera value){ camera_=value; setView(camera_.mode()); }
    void showGrid(bool visible);
    void showAxes(bool visible);
    void setView(View mode);
    void setTool(Tool tool);
    void setSnap(float interval);
    bool dragging() const { return drag_.has_value(); }
    bool ready() const { return program_ && program_->isLinked() && vao_.isCreated(); }

    const std::deque<Asset>& catalog() const { return catalog_; }
    void resetModels();
    QMap<QByteArray,QPixmap> icons;
    QPixmap registerModel(QString name, std::shared_ptr<const StaticModel> model);
    void arm(const Asset* asset);
    void configure(Placement options);
    void cancelPlacement();
    bool placing() const { return asset_ != nullptr; }

signals:
    void placed(const Asset& asset, QVector3D position);
    void placementEnded();
    void selectionRequested(const Uuid& id);
    void viewChanged(View mode);
    void transformPreview(const Uuid& id, const Transform& value);
    void transformFinished(const Uuid& id, const Transform& before, const Transform& after);

protected:
    void dragEnterEvent(QDragEnterEvent*) override;
    void dragMoveEvent(QDragMoveEvent*) override;
    void dragLeaveEvent(QDragLeaveEvent*) override;
    void dropEvent(QDropEvent*) override;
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
    Uuid selected_; // Único objetivo habilitado para el manipulador.
    std::unordered_set<Uuid> selection_, hidden_;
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
    std::deque<Asset> catalog_{assets().begin(),assets().end()};
    std::unordered_map<const ImageData*,std::unique_ptr<QOpenGLTexture>> textures_;
    bool dirty_ = false;
    void drawSection(const ModelGeometry& model, const Section& section, const QMatrix4x4& world);
    Placement placement_;
    const Asset* asset_ = nullptr;
    std::optional<QPointF> cursorPoint_;
    std::optional<QVector3D> target() const;
    bool confirm(QPointF point, bool drop);
    std::unique_ptr<QOpenGLShaderProgram> program_;
    QOpenGLBuffer vertices_;
    QOpenGLVertexArrayObject vao_;
};

} // namespace en
