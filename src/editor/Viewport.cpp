#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>
#include <cstddef>
#include <utility>

namespace en {
namespace {
constexpr auto vertexSource = R"(
#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
uniform mat4 mvp;
uniform mat3 normals;
out vec3 n;
out vec2 ground;
void main() {
    gl_Position = mvp * vec4(position, 1.0);
    n = normals * normal;
    ground = position.xz;
}
)";

constexpr auto fragmentSource = R"(
#version 330 core
in vec3 n;
in vec2 ground;
uniform vec3 color;
uniform vec3 background;
uniform bool lit;
uniform bool grid;
out vec4 pixel;
void main() {
    vec3 rgb = color;
    if (lit) {
        vec3 light = normalize(vec3(-0.45, 0.9, 0.65));
        float diffuse = dot(normalize(n), light);
        rgb *= 0.69 + 0.39 * diffuse;
    }
    if (grid)
        rgb = mix(rgb, background, smoothstep(4.0, 28.0, length(ground)));
    pixel = vec4(rgb, 1.0);
}
)";

QVector3D rgb(QColor c)
{
    return {c.redF(), c.greenF(), c.blueF()};
}
} // namespace

Viewport::Viewport(const Scene& scene, QWidget* parent) : QOpenGLWidget(parent), scene_(scene)
{
    setMinimumSize(320, 300);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

QSurfaceFormat Viewport::surfaceFormat()
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setSamples(4);
    return format;
}

Viewport::~Viewport()
{
    if (context())
        releaseResources();
}

void Viewport::releaseResources()
{
    disconnect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &Viewport::releaseResources);
    makeCurrent();
    vao_.destroy();
    vertices_.destroy();
    program_.reset();
    doneCurrent();
}

void Viewport::initializeGL()
{
    initializeOpenGLFunctions();
    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &Viewport::releaseResources);
    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (!program_->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexSource)
        || !program_->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentSource)
        || !program_->link() || !vertices_.create() || !vao_.create()) {
        qWarning() << "Error de inicialización OpenGL" << program_->log();
        return;
    }
    const auto& data = geometry_.data;
    QOpenGLVertexArrayObject::Binder binder(&vao_);
    vertices_.bind();
    vertices_.allocate(data.data(), int(data.size() * sizeof(Vertex)));
    program_->enableAttributeArray(0);
    program_->enableAttributeArray(1);
    program_->setAttributeBuffer(0, GL_FLOAT, offsetof(Vertex, position), 3, sizeof(Vertex));
    program_->setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, normal), 3, sizeof(Vertex));
    vertices_.release();
}

QMatrix4x4 Viewport::viewProjection() const
{
    return camera_.projection(float(width()) / height()) * camera_.view();
}

void Viewport::paintGL()
{
    const QVector3D background = rgb(QColor("#191f2b"));
    glClearColor(background.x(), background.y(), background.z(), 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!ready()) {
        QPainter painter(this);
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, tr("No se pudo inicializar OpenGL 3.3."));
        return;
    }

    const auto vp = viewProjection();
    // Solo los ejes y las mallas escriben profundidad para que la cuadrícula
    // no compita con ellos en ninguno de los planos de edición.
    glDisable(GL_DEPTH_TEST);
    vao_.bind();
    program_->bind();
    auto draw = [&](Range range, GLenum mode, QColor color) {
        program_->setUniformValue("color", rgb(color));
        glDrawArrays(mode, range.first, range.count);
    };
    program_->setUniformValue("background", background);
    program_->setUniformValue("lit", false);
    if (grid_) {
        auto grid = vp;
        if (camera_.mode() == View::Front)
            grid.rotate(90, 1, 0, 0);
        else if (camera_.mode() == View::Side)
            grid.rotate(90, 0, 0, 1);
        if (snap_ > 0)
            grid.scale(snap_);
        program_->setUniformValue("mvp", grid);
        program_->setUniformValue("grid", true);
        draw(geometry_.grid, GL_LINES, QColor("#384356"));
        draw(geometry_.majorGrid, GL_LINES, QColor("#526078"));
        program_->setUniformValue("grid", false);
    }
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    program_->setUniformValue("mvp", vp);
    if (axes_)
        for (int i = 0; i < 3; ++i)
            draw(geometry_.axes[i], GL_LINES, axisColors[i]);

    glEnable(GL_CULL_FACE);
    for (const auto& item : scene_.entities()) {
        const auto mesh = geometry_.mesh(item.mesh);
        if (!mesh.count)
            continue;
        const QColor color(item.mesh == sample::cube ? "#74aaff" :
                           item.mesh == sample::sphere ? "#b69bf7" : "#61d5c7");
        QMatrix4x4 model(scene_.worldMatrix(item.id).data());
        program_->setUniformValue("mvp", vp * model);
        program_->setUniformValue("normals", model.normalMatrix());
        program_->setUniformValue("lit", true);
        draw(mesh, GL_TRIANGLES, color);
        if (item.id == selected_) {
            // Las caras traseras ampliadas dibujan el contorno sin tocar el modelo.
            glCullFace(GL_FRONT);
            model.scale(1.035f);
            program_->setUniformValue("mvp", vp * model);
            program_->setUniformValue("lit", false);
            draw(mesh, GL_TRIANGLES, QColor("#ffcb73"));
            glCullFace(GL_BACK);
        }
    }
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    program_->release();
    vao_.release();
    QPainter painter(this);
    if (axes_) {
        painter.save();
        drawCompass(painter, camera_.view());
        painter.restore();
    }
    if (!selected_.empty()) {
        Manipulator(scene_, selected_, tool_, vp, size()).draw(painter, drag_ ? drag_->axis() : hover_);
    }
}

void Viewport::drawCompass(QPainter& painter, const QMatrix4x4& view)
{
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(width() - 60, 60);
    auto font = painter.font();
    font.setBold(true);
    painter.setFont(font);
    for (int i = 0; i < 3; ++i) {
        const QPointF dir(view(0, i), -view(1, i));
        painter.setPen(QPen(axisColors[i], 2));
        painter.drawLine(QPointF{}, dir * 29);
        painter.drawText(QRectF(-9, -9, 18, 18).translated(dir * 41),
                         Qt::AlignCenter, QString("XYZ").at(i));
    }
}

void Viewport::select(const Uuid& id)
{
    if (id != selected_ && drag_)
        finishGesture();
    highlight(-1);
    selected_ = id;
    update();
}

void Viewport::frameSelection()
{
    if (!selected_.empty() && gesture_ == Gesture::Idle) {
        highlight(-1);
        camera_.frame(QMatrix4x4(scene_.worldMatrix(selected_).data()));
        update();
    }
}

void Viewport::resetCamera()
{
    if (gesture_ != Gesture::Idle)
        return;
    highlight(-1);
    camera_ = EditorCamera{};
    emit viewChanged(camera_.mode());
    update();
}

void Viewport::setView(View mode)
{
    finishGesture();
    highlight(-1);
    camera_.setMode(mode);
    emit viewChanged(mode);
    update();
}

void Viewport::setTool(Tool tool)
{
    finishGesture();
    highlight(-1);
    tool_ = tool;
    update();
}

void Viewport::setSnap(float interval)
{
    snap_ = interval;
    if (drag_ && tool_ == Tool::Move)
        emit transformPreview(selected_, drag_->drag(lastMouse_, snap_));
    update();
}

void Viewport::showGrid(bool visible)
{
    grid_ = visible;
    update();
}

void Viewport::showAxes(bool visible)
{
    axes_ = visible;
    update();
}

void Viewport::mousePressEvent(QMouseEvent* event)
{
    if (gesture_ != Gesture::Idle)
        return;
    lastMouse_ = event->position();
    button_ = event->button();
    highlight(-1);
    if (button_ == Qt::MiddleButton || button_ == Qt::RightButton) {
        gesture_ = Gesture::Pan;
    } else if (button_ == Qt::LeftButton && event->modifiers().testFlag(Qt::AltModifier)) {
        gesture_ = Gesture::Orbit;
    } else if (button_ == Qt::LeftButton) {
        const auto vp = viewProjection();
        Manipulator gizmo(scene_, selected_, tool_, vp, size());
        const int axis = gizmo.hit(lastMouse_);
        if (axis >= 0) {
            gesture_ = Gesture::Transform;
            drag_ = std::move(gizmo);
            drag_->begin(axis, lastMouse_);
            update();
        } else {
            gesture_ = Gesture::Select;
            const QPointF ndc(2*lastMouse_.x()/width() - 1, 1 - 2*lastMouse_.y()/height());
            emit selectionRequested(geometry_.pick(scene_, vp, ndc));
        }
    }
}

void Viewport::highlight(int axis)
{
    if (hover_ != axis) {
        hover_ = axis;
        update();
    }
}

void Viewport::movePointer(QPointF point)
{
    const auto delta = point - lastMouse_;
    if (delta.isNull())
        return;
    lastMouse_ = point;
    if (gesture_ == Gesture::Orbit) {
        const auto mode = camera_.mode();
        camera_.orbit(delta);
        if (mode != camera_.mode())
            emit viewChanged(camera_.mode());
    } else if (gesture_ == Gesture::Pan) {
        camera_.pan(delta, height());
    } else if (gesture_ == Gesture::Transform) {
        emit transformPreview(selected_, drag_->drag(point, snap_));
    } else {
        return;
    }
    update();
}

void Viewport::mouseMoveEvent(QMouseEvent* event)
{
    if (gesture_ == Gesture::Idle) {
        if (!selected_.empty())
            highlight(Manipulator(scene_, selected_, tool_, viewProjection(), size()).hit(event->position()));
    } else if (event->buttons().testFlag(button_)) {
        movePointer(event->position());
    } else {
        finishGesture();
    }
}

void Viewport::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == button_) {
        movePointer(event->position());
        finishGesture();
    }
}

void Viewport::finishGesture()
{
    gesture_ = Gesture::Idle;
    button_ = Qt::NoButton;
    if (drag_) {
        const auto before = drag_->initial();
        drag_.reset();
        emit transformFinished(selected_, before, scene_.entity(selected_).local);
        update();
    }
}

bool Viewport::event(QEvent* event)
{
    if (event->type() == QEvent::WindowDeactivate || event->type() == QEvent::UngrabMouse)
        finishGesture();
    return QOpenGLWidget::event(event);
}

void Viewport::leaveEvent(QEvent* event)
{
    highlight(-1);
    QOpenGLWidget::leaveEvent(event);
}

void Viewport::wheelEvent(QWheelEvent* event)
{
    if (gesture_ != Gesture::Idle) {
        event->accept();
        return;
    }
    highlight(-1);
    camera_.zoom(event->angleDelta().y() / 120.f);
    update();
}

} // namespace en
