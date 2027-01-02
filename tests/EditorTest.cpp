#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "scene/SampleScene.h"

#include <QApplication>
#include <QSettings>
#include <QTemporaryDir>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPainter>
#include <QMenu>
#include <QSignalSpy>
#include <QTest>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool passed, const char* description)
{
    if (!passed)
        throw std::runtime_error(description);
}

void drag(QWidget* view, Qt::MouseButton button, Qt::KeyboardModifiers modifiers = {})
{
    const QPoint start(90, 100);
    const QPoint end(140, 125);
    QTest::mousePress(view, button, modifiers, start);
    QMouseEvent move(QEvent::MouseMove, end, view->mapToGlobal(end), Qt::NoButton, button, modifiers);
    QApplication::sendEvent(view, &move);
    QTest::mouseRelease(view, button, modifiers, end);
}

void testEditor(const QString& screenshot)
{
    auto scene = en::sample::makeScene();
    en::MainWindow window(scene);
    window.show();
    check(QTest::qWaitForWindowExposed(&window), "Ventana no visible");
    auto* view = dynamic_cast<en::Viewport*>(window.findChild<QOpenGLWidget*>());
    check(view && view->isValid() && view->ready(), "Contexto OpenGL o shaders");
    view->makeCurrent();
    auto* gl = view->context()->functions();
    std::cout << "OpenGL " << gl->glGetString(GL_VERSION) << " / " << gl->glGetString(GL_RENDERER) << '\n';
    view->doneCurrent();

    auto* tree = window.findChild<QTreeWidget*>();
    auto* bar = window.findChild<QToolBar*>();
    auto fields = window.findChildren<QDoubleSpinBox*>();
    fields.removeOne(window.findChild<QDoubleSpinBox*>("interval"));
    check(tree && tree->topLevelItemCount() == 3 && tree->topLevelItem(2)->childCount() == 1,
          "Jerarquía de la escena");
    check(bar && !bar->isMovable() && !bar->isFloatable() && fields.size() == 9, "Interfaz");
    QTest::qWait(150);
    const auto initial = view->grabFramebuffer();
    check(!initial.isNull(), "Sin imagen del viewport");
    if (!screenshot.isEmpty()) {
        auto shot = window.grab();
        QPainter painter(&shot);
        painter.drawImage(view->mapTo(&window, QPoint{}), initial);
        painter.end();
        check(shot.save(screenshot), "Captura de ventana");
    }

    const auto& cube = scene.entities().at(0);
    const auto& child = scene.entities().at(3);
    auto* childRow = tree->topLevelItem(2)->child(0);
    auto click = [&](QTreeWidgetItem* row) {
        QTest::mouseClick(tree->viewport(), Qt::LeftButton, {}, tree->visualItemRect(row).center());
        check(tree->currentItem() == row, "Selección en la jerarquía");
    };
    click(childRow);
    check(fields[4]->value() == 20 && fields[0]->value() == 0, "Lectura del inspector");
    check(initial != view->grabFramebuffer(), "Contorno de selección");
    click(tree->topLevelItem(0));
    check(fields[4]->value() == 0 && fields[6]->value() == 1.5, "Recarga del inspector");

    auto edit = [&](int index, const QString& text) {
        const auto before = view->grabFramebuffer();
        QSignalSpy frames(view, &QOpenGLWidget::frameSwapped);
        auto* field = fields[index];
        field->setFocus();
        field->selectAll();
        QTest::keyClicks(field, text);
        QTest::keyClick(field, Qt::Key_Return);
        check(!frames.empty() || frames.wait(3000), "Sin repintado automático");
        check(before != view->grabFramebuffer(), "La edición no cambió el viewport");
    };
    edit(0, "1");
    edit(4, "35");
    edit(8, "2");
    check(cube.local.position[0] == 1 && cube.local.rotationDegrees[1] == 35 &&
          cube.local.scale[2] == 2, "Transformación del modelo");
    QTest::keyClick(fields[8], Qt::Key_Z, Qt::ControlModifier);
    check(cube.local.scale[2] == 1.5 && fields[8]->value() == 1.5, "Deshacer desde el inspector");
    QTest::keyClick(fields[8], Qt::Key_Y, Qt::ControlModifier);
    check(cube.local.scale[2] == 2 && fields[8]->value() == 2, "Rehacer desde el inspector");
    click(childRow);
    check(fields[4]->value() == 20 && child.local.position[0] == 0, "Malla compartida");
    click(tree->topLevelItem(0));
    check(fields[0]->value() == 1 && fields[4]->value() == 35 && fields[8]->value() == 2,
          "Pérdida de valores al cambiar de entidad");

    const auto world = scene.worldMatrix(cube.id);
    const auto base = view->grabFramebuffer();
    drag(view, Qt::LeftButton, Qt::AltModifier);
    const auto orbit = view->grabFramebuffer();
    check(orbit != base, "Órbita");
    drag(view, Qt::RightButton);
    const auto pan = view->grabFramebuffer();
    check(pan != orbit, "Desplazamiento");
    QWheelEvent wheel({}, {}, {}, {0,120}, {}, {}, Qt::NoScrollPhase, false);
    QApplication::sendEvent(view, &wheel);
    check(pan != view->grabFramebuffer(), "Zoom");
    auto controls=window.findChild<QMenu*>("paneControls");check(controls,"Menú por vista");
    window.findChild<QAction*>("resetPane")->trigger();
    check(base == view->grabFramebuffer(), "Vista inicial");
    for (auto* action : controls->actions()) {
        if (action->objectName() == "grid" || action->objectName() == "axes") {
            action->trigger();
            check(base != view->grabFramebuffer(), "Visibilidad de las guías");
            action->trigger();
        }
    }
    window.findChild<QAction*>("framePane")->trigger();
    check(base != view->grabFramebuffer() && world == scene.worldMatrix(cube.id),
          "Encuadre independiente de la escena");
    window.close();
}
void testInteraction()
{
    auto scene = en::sample::makeScene();
    const auto& cube = scene.entities()[0];
    const auto& ball = scene.entities()[1];
    const auto& base = scene.entities()[2];
    const auto& child = scene.entities()[3];
    en::MainWindow window(scene);
    window.show();
    check(QTest::qWaitForWindowExposed(&window), "Ventana para interacción");
    auto* view = window.findChild<en::Viewport*>();
    auto* tree = window.findChild<QTreeWidget*>();
    auto* name = window.findChild<QLabel*>("name");
    auto* header = window.findChild<QToolButton*>("view");
    auto* interval = window.findChild<QDoubleSpinBox*>("interval");
    auto fields = window.findChildren<QDoubleSpinBox*>();
    fields.removeOne(interval);
    auto action = [&](const QString& title) {
        for (auto* a : window.findChildren<QAction*>())
            if (a->text() == title)
                return a;
        throw std::runtime_error("Falta una acción");
    };
    auto click = [&](QPoint p) { QTest::mouseClick(view, Qt::LeftButton, {}, p); };
    auto undo = [&] { QTest::keyClick(view, Qt::Key_Z, Qt::ControlModifier); };
    auto redo = [&] { QTest::keyClick(view, Qt::Key_Y, Qt::ControlModifier); };
    auto motion = [&](QPoint p, Qt::MouseButtons buttons = Qt::LeftButton) {
        QMouseEvent event(QEvent::MouseMove, p, view->mapToGlobal(p), Qt::NoButton, buttons, {});
        QApplication::sendEvent(view, &event);
    };
    auto wheel = [&] {
        QWheelEvent event({}, {}, {}, {0,120}, {}, {}, Qt::NoScrollPhase, false);
        QApplication::sendEvent(view, &event);
    };
    auto selected = [&](const en::Entity& entity) {
        check(tree->selectedItems().size() == 1 && tree->currentItem() == tree->selectedItems().first()
              && tree->currentItem()->data(0,Qt::UserRole).toString().toStdString() == entity.id
              && name->text().toStdString() == entity.name, "Selección compartida por UUID");
        for (int i = 0; i < 9; ++i) {
            const auto& t = entity.local;
            const auto& values = i < 3 ? t.position : i < 6 ? t.rotationDegrees : t.scale;
            check(fields[i]->isEnabled() && !fields[i]->text().isEmpty()
                  && std::abs(fields[i]->value() - values[i%3]) <= .0051, "Inspector sincronizado");
        }
    };
    QTest::qWait(100);
    const QPoint center(view->width()/2, view->height()/2);
    const auto perspective = view->grabFramebuffer();
    const auto initial = scene.worldMatrix(cube.id);
    selected(cube);
    // Selección sobre la geometría proyectada con la cámara inicial.
    en::EditorCamera camera;
    auto screen = [&](const en::Entity& entity) {
        const auto model = QMatrix4x4(scene.worldMatrix(entity.id).data());
        const auto vp = camera.projection(float(view->width())/view->height()) * camera.view();
        const auto p = vp.map(model.column(3).toVector3D());
        return QPoint(qRound((1+p.x())*view->width()/2), qRound((1-p.y())*view->height()/2));
    };
    click(screen(ball));
    selected(ball);
    tree->topLevelItem(2)->setExpanded(false);
    click(screen(child));
    selected(child);
    check(tree->topLevelItem(2)->isExpanded(), "Revelar hijo seleccionado");
    click(QPoint(25,25));
    check(tree->selectedItems().isEmpty() && !tree->currentItem() && !fields[0]->isEnabled()
          && name->text() == "Sin selección", "Clic en el fondo");
    click(screen(cube));
    selected(cube);
    check(view->grabFramebuffer() == perspective, "Restaurar contorno y manipulador");
    for (const auto& mode : {"Superior", "Lateral", "Frontal"}) {
        action(mode)->trigger();
        check(header->text().contains(mode) && view->grabFramebuffer() != perspective,
              "Cambio de vista y encabezado");
    }
    const auto front = view->grabFramebuffer();
    const auto savedBall = ball.local;
    scene.setTransform(ball.id, {{0,.75f,2}});
    click(center);
    selected(ball);
    scene.setTransform(ball.id, {{0,.75f,-2}});
    click(center);
    selected(cube);
    scene.setTransform(ball.id, savedBall);

    // Arrastrar la superficie no orbita. Alt se captura al pulsar, incluso sobre un eje.
    const auto face = center + QPoint(-15,17);
    QTest::mousePress(view, Qt::LeftButton, {}, face);
    motion(face + QPoint(24,7));
    QTest::mouseRelease(view, Qt::LeftButton, {}, face + QPoint(24,7));
    check(view->grabFramebuffer() == front, "Selección sin navegación");
    const QPoint arrow = center + QPoint(65,0);
    QTest::mousePress(view, Qt::LeftButton, Qt::AltModifier, arrow);
    motion(arrow + QPoint(20,20));
    QTest::mouseRelease(view, Qt::LeftButton, {}, arrow + QPoint(20,20));
    selected(cube);
    check(header->text().contains("Perspectiva") && scene.worldMatrix(cube.id) == initial
          && view->grabFramebuffer() != front, "Órbita desde un eje sin manipular");
    const auto orbit = view->grabFramebuffer();
    drag(view, Qt::MiddleButton);
    check(view->grabFramebuffer() != orbit, "Botón central");
    selected(cube);
    QTest::keyClick(view, Qt::Key_0, Qt::ControlModifier);
    check(view->grabFramebuffer() == perspective, "Ctrl+0");
    QTest::keyClick(view, Qt::Key_F);
    check(view->grabFramebuffer() != perspective, "Atajo F");
    QTest::keyClick(view, Qt::Key_0, Qt::ControlModifier);
    action("Frontal")->trigger();

    interval->setValue(.5);
    action("Ajuste")->trigger();
    const auto snapped = view->grabFramebuffer();
    const auto span = camera.projection(1)(1,1) * view->height() / 19.f;
    const auto end = arrow + QPoint(qRound(.62f*span),0);
    QTest::mousePress(view, Qt::LeftButton, {}, arrow);
    check(view->dragging(), "Iniciar arrastre");
    for (int step = 1; step <= 6; ++step) {
        motion(arrow + QPoint(qRound(.1f*span*step),0));
        selected(cube);
    }
    check(cube.local.position[0] == .5f, "Vista previa con ajuste");
    QTest::keyClick(view, Qt::Key_G, Qt::ControlModifier);
    check(std::abs(cube.local.position[0]-.6f) < .02f, "Quitar ajuste durante el arrastre");
    QTest::keyClick(view, Qt::Key_G, Qt::ControlModifier);
    check(cube.local.position[0] == .5f, "Activar ajuste sin soltar el eje");
    wheel();
    QTest::mousePress(view, Qt::RightButton, {}, end);
    motion(end, Qt::LeftButton | Qt::RightButton);
    QTest::mouseRelease(view, Qt::RightButton, {}, end);
    check(view->dragging(), "Un botón secundario no interrumpe el gesto");
    QTest::mouseRelease(view, Qt::LeftButton, {}, end);
    check(!view->dragging() && cube.local.position[0] == .5f, "Final con ajuste");
    undo();
    check(scene.worldMatrix(cube.id) == initial && !action("Deshacer")->isEnabled()
          && view->grabFramebuffer() == snapped, "Un solo deshacer y cámara inmóvil");
    redo();
    check(cube.local.position[0] == .5f, "Rehacer arrastre");
    undo();
    click(arrow);
    check(action("Rehacer")->isEnabled(), "Clic sin movimiento conserva el historial");
    action("Ajuste")->trigger();

    const QPoint handle[] = {{65,0}, {0,-65}, {-36,-36}};
    const QPoint arc[] = {{0,-48}, {48,0}, {55,-55}};
    const QPoint delta[] = {{30,0}, {0,-30}, {0,-30}};
    const QString tools[] = {"Mover", "Rotar", "Escalar"};
    for (int group = 0; group < 3; ++group) {
        action(tools[group])->trigger();
        action("Perspectiva")->trigger();
        const auto beforePerspective = view->grabFramebuffer();
        action("Frontal")->trigger();
        const auto before = view->grabFramebuffer();
        if (group != 0)
            check(before != front, "Cambio visual de manipulador");
        for (int axis = 0; axis < 3; ++axis) {
            const auto start = center + (group == 1 ? arc[axis] : handle[axis]);
            const auto displacement = group == 1 ? QPoint(20,20) : delta[axis];
            const int index = group*3+axis;
            const auto value = fields[index]->value();
            QTest::mousePress(view, Qt::LeftButton, {}, start);
            motion(start + displacement/2);
            motion(start + displacement);
            selected(cube);
            QTest::mouseRelease(view, Qt::LeftButton, {}, start+displacement);
            check(value != fields[index]->value() && !action("Rehacer")->isEnabled(),
                  "Manipular cada eje y descartar la rama futura");
            const auto after = scene.worldMatrix(cube.id);
            check(after != initial, "Aplicar al modelo");
            if (axis == 2 && group != 1) {
                // Profundidad y grosor son invisibles desde la vista frontal ortográfica.
                action("Perspectiva")->trigger();
                check(view->grabFramebuffer() != beforePerspective, "Profundidad en perspectiva");
                action("Frontal")->trigger();
            } else {
                check(view->grabFramebuffer() != before, "Reflejar el cambio en el viewport");
            }
            undo();
            check(scene.worldMatrix(cube.id) == initial && fields[index]->value() == value,
                  "Revertir el eje en una operación");
            redo();
            check(scene.worldMatrix(cube.id) == after, "Recuperar el eje");
            undo();
        }
    }

    action("Mover")->trigger();
    const auto originalChild = child.local;
    tree->setCurrentItem(tree->topLevelItem(2));
    fields[5]->setValue(90);
    fields[7]->setValue(2);
    const auto parentWorld = scene.worldMatrix(base.id);
    const auto childWorld = scene.worldMatrix(child.id);
    check(child.local.position == originalChild.position, "Editar el padre conserva los datos locales");
    tree->setCurrentItem(tree->topLevelItem(2)->child(0));
    QTest::keyClick(view, Qt::Key_F);
    QTest::mousePress(view, Qt::LeftButton, {}, arrow);
    motion(arrow + QPoint(30,0));
    QTest::mouseRelease(view, Qt::LeftButton, {}, arrow + QPoint(30,0));
    selected(child);
    check(child.local.position[1] < originalChild.position[1] && scene.worldMatrix(base.id) == parentWorld
          && scene.worldMatrix(child.id)[3] > childWorld[3], "Desplazamiento bajo un padre girado");
    const auto moved = scene.worldMatrix(child.id);
    tree->setCurrentItem(tree->topLevelItem(2));
    undo();
    selected(base);
    check(scene.worldMatrix(child.id) == childWorld, "Deshacer por UUID tras cambiar de selección");
    redo();
    check(scene.worldMatrix(child.id) == moved && scene.worldMatrix(base.id) == parentWorld,
          "Rehacer por UUID sin editar el padre");
    window.close();
}

} // namespace

int main(int argc, char** argv)
{
    QSurfaceFormat::setDefaultFormat(en::Viewport::surfaceFormat());
    QApplication app(argc, argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    try {
        testEditor(app.arguments().value(1));
        QTemporaryDir separate;
        if(!separate.isValid())return 2;
        QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,separate.path());
        testInteraction();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
