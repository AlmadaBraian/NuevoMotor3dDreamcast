#include "MainWindow.h"
#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QApplication>
#include <QActionGroup>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMenuBar>
#include <QPainter>
#include <QScreen>
#include <QSignalBlocker>
#include <QStatusBar>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>

namespace en {
namespace {

constexpr Vec3 Transform::* properties[] = {
    &Transform::position, &Transform::rotationDegrees, &Transform::scale
};

// El historial de transformaciones sigue disponible con el foco en un campo
// confirmado, incluso si el control de texto ofrece su propio Ctrl+Z.
class TransformField final : public QDoubleSpinBox {
    bool event(QEvent* event) override
    {
        if (event->type() == QEvent::ShortcutOverride) {
            const auto* key = static_cast<QKeyEvent*>(event);
            if (key->modifiers() == Qt::ControlModifier &&
                (key->key() == Qt::Key_Z || key->key() == Qt::Key_Y)) {
                event->ignore();
                return false;
            }
        }
        return QDoubleSpinBox::event(event);
    }
};

constexpr auto editorStyle = R"(
QMainWindow, QWidget#panels { background: #0d1119; }
QWidget { color: #e2e7f2; font-size: 13px; }
QWidget#panel, QTreeWidget { background: #202633; border: none; }
QMenuBar, QMenu, QStatusBar { background: #171c27; }
QMenuBar::item { padding: 5px 10px; }
QMenu::item { padding: 6px 32px 6px 12px; }
QMenuBar::item:selected, QMenu::item:selected, QToolButton:hover { background: #36445b; }
QToolBar { background: #242c3b; padding: 6px 10px; spacing: 5px; border: none; }
QToolBar::separator { width: 1px; margin: 4px 7px; background: #414d60; }
QToolButton { padding: 6px 9px; border-radius: 4px; }
QToolButton:checked { background: #314c72; color: #cde4ff; }
QToolButton:pressed { background: #3e5f91; }
QLabel#heading { background: #252e3f; font-weight: 600; padding: 9px 13px; }
QWidget#viewHeader { background: #252e3f; }
QToolButton#view { background: #252e3f; border: none; border-radius: 0;
                   font-weight: 600; padding: 7px 26px 8px 13px; }
QToolButton#view:hover { background: #303d53; }
QToolButton#view::menu-indicator { subcontrol-position: center right; right: 12px; }
QLabel#name { font-size: 17px; font-weight: 600; }
QLabel#muted, QStatusBar QLabel { color: #aab9cd; font-size: 12px; }
QStatusBar::item { border: none; }
QTreeWidget { padding: 6px 0; outline: none; }
QTreeWidget::item { height: 32px; padding-left: 3px; }
QTreeWidget::item:hover { background: #2b3548; }
QTreeWidget::item:selected { background: #345783; color: white; }
QDoubleSpinBox { background: #161c27; border: 1px solid #394458;
                 border-radius: 4px; padding: 5px 2px; selection-background-color: #365f96; }
QDoubleSpinBox:focus { border-color: #76adff; }
QToolTip { color: white; background: #303d53; border: 1px solid #53617b; padding: 4px; }
)";

enum class Icon { Cube, Sphere, Cylinder, Frame, Home, Grid, Axes, Move, Rotate, Scale, Snap };

QIcon icon(Icon type)
{
    QPixmap pixmap(40, 40);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(2, 2);
    p.setPen(QPen(QColor("#b6d4ff"), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    switch (type) {
    case Icon::Cube:
        p.drawPolygon(QPolygon{{10,2},{17,6},{17,14},{10,18},{3,14},{3,6}});
        p.drawPolyline(QPolygon{{3,6},{10,10},{17,6}});
        p.drawLine(10,10,10,18);
        break;
    case Icon::Sphere:
        p.setPen(QPen(QColor("#c4acf9"), 1.5));
        p.drawEllipse(3,3,14,14);
        p.drawEllipse(7,3,6,14);
        p.drawLine(3,10,17,10);
        break;
    case Icon::Cylinder:
        p.setPen(QPen(QColor("#70d6cb"), 1.5));
        p.drawEllipse(4,3,12,5);
        p.drawArc(4,12,12,5,180*16,180*16);
        p.drawLine(4,5,4,15);
        p.drawLine(16,5,16,15);
        break;
    case Icon::Frame:
        for (int i = 0; i < 4; ++i) {
            p.drawPolyline(QPolygon{{3,7},{3,3},{7,3}});
            p.translate(20,0);
            p.rotate(90);
        }
        p.drawEllipse(8,8,4,4);
        break;
    case Icon::Home:
        p.drawPolyline(QPolygon{{2,10},{10,3},{18,10}});
        p.drawPolyline(QPolygon{{5,9},{5,17},{15,17},{15,9}});
        break;
    case Icon::Grid:
        for (int i : {4,10,16}) {
            p.drawLine(i,3,i,17);
            p.drawLine(3,i,17,i);
        }
        break;
    case Icon::Axes:
        p.drawLine(10,11,10,3);
        p.drawPolyline(QPolygon{{3,15},{10,11},{17,15}});
        break;
    case Icon::Move:
        for (int i = 0; i < 4; ++i) {
            p.drawLine(10,10,10,2);
            p.drawPolyline(QPolygon{{7,5},{10,2},{13,5}});
            p.translate(20,0);
            p.rotate(90);
        }
        break;
    case Icon::Rotate:
        p.drawArc(3,3,14,14,25*16,290*16);
        p.drawPolyline(QPolygon{{12,7},{17,7},{17,2}});
        break;
    case Icon::Scale:
        p.drawRect(3,10,7,7);
        p.drawPolyline(QPolygon{{11,3},{17,3},{17,9}});
        p.drawLine(10,10,17,3);
        break;
    case Icon::Snap:
        p.drawPolyline(QPolygon{{3,10},{3,3},{7,3},{7,10}});
        p.drawPolyline(QPolygon{{13,10},{13,3},{17,3},{17,10}});
        p.drawArc(3,3,14,14,180*16,180*16);
        p.drawArc(7,7,6,6,180*16,180*16);
        p.drawLine(3,7,7,7);
        p.drawLine(13,7,17,7);
        break;
    }
    p.end();
    return QIcon(pixmap);
}

QVBoxLayout* panel(const QString& title, QWidget* widget)
{
    widget->setObjectName("panel");
    auto* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    auto* heading = new QLabel(title);
    heading->setObjectName("heading");
    layout->addWidget(heading);
    return layout;
}

} // namespace

class MainWindow::TransformCommand final : public QUndoCommand {
public:
    TransformCommand(MainWindow& window, const Uuid& id, const Transform& before, const Transform& after)
        : window_(window), id_(id), before_(before), after_(after) {}

    void undo() override { window_.apply(id_, before_); }
    void redo() override { window_.apply(id_, after_); }

private:
    MainWindow& window_;
    Uuid id_;
    Transform before_, after_;
};

MainWindow::MainWindow(Scene& scene) : scene_(scene), viewport_(new Viewport(scene, this))
{
    setWindowTitle(tr("Escena de prueba — Enlace Nocturno Editor"));
    setWindowIcon(icon(Icon::Cube));
    setContextMenuPolicy(Qt::NoContextMenu);
    setStyleSheet(editorStyle);
    createActions();
    auto* panels = new QWidget;
    panels->setObjectName("panels");
    auto* layout = new QHBoxLayout(panels);
    layout->setContentsMargins(0,1,0,1);
    layout->setSpacing(1);
    layout->addWidget(createHierarchy());
    auto* center = new QWidget;
    auto* centerLayout = new QVBoxLayout(center);
    centerLayout->setContentsMargins(0,0,0,0);
    centerLayout->setSpacing(0);
    auto* header = new QWidget;
    header->setObjectName("viewHeader");
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(0,0,0,0);
    headerLayout->addWidget(viewButton_);
    headerLayout->addStretch();
    centerLayout->addWidget(header);
    centerLayout->addWidget(viewport_, 1);
    layout->addWidget(center, 1);
    layout->addWidget(createInspector());
    setCentralWidget(panels);
    statusBar()->addWidget(new QLabel(tr("   Clic para seleccionar    ·    Alt + izquierdo para girar    ·    Derecho o central para desplazar    ·    Rueda para zoom")));
    statusBar()->addPermanentWidget(new QLabel(tr("%1 entidades    ·    Solo en memoria   ").arg(scene.entities().size())));
    connect(viewport_, &Viewport::selectionRequested, this, &MainWindow::select);
    connect(viewport_, &Viewport::transformPreview, this, &MainWindow::apply);
    connect(viewport_, &Viewport::transformFinished, this, &MainWindow::commit);
    select(scene.entities().empty() ? Uuid{} : scene.entities().front().id);
    viewport_->setFocus();
    resize(QSize(1320, 800).boundedTo(screen()->availableGeometry().size() * 0.9));
}

void MainWindow::createActions()
{
    auto* file = menuBar()->addMenu(tr("&Archivo"));
    file->addAction(tr("&Salir"), QKeySequence::Quit, this, &QWidget::close);
    auto* edit = menuBar()->addMenu(tr("&Edición"));
    auto* undo = edit->addAction(tr("Deshacer"), QKeySequence("Ctrl+Z"), this, [this] {
        if (!viewport_->dragging()) history_.undo();
    });
    auto* redo = edit->addAction(tr("Rehacer"), QKeySequence("Ctrl+Y"), this, [this] {
        if (!viewport_->dragging()) history_.redo();
    });
    undo->setEnabled(false);
    redo->setEnabled(false);
    connect(&history_, &QUndoStack::canUndoChanged, undo, &QAction::setEnabled);
    connect(&history_, &QUndoStack::canRedoChanged, redo, &QAction::setEnabled);
    edit->addSeparator();
    auto* view = menuBar()->addMenu(tr("&Vista"));
    auto* bar = addToolBar(tr("Vista"));
    bar->setMovable(false);
    bar->setFloatable(false);
    bar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    bar->setIconSize(QSize(18,18));
    auto* frame = bar->addAction(icon(Icon::Frame), tr("Encuadrar"), viewport_, &Viewport::frameSelection);
    frame->setShortcut(Qt::Key_F);
    frame->setToolTip(tr("Encuadrar la selección (F)"));
    auto* reset = bar->addAction(icon(Icon::Home), tr("Vista inicial"), viewport_, &Viewport::resetCamera);
    reset->setShortcut(QKeySequence("Ctrl+0"));
    reset->setToolTip(tr("Restablecer la cámara (Ctrl+0)"));
    bar->addSeparator();
    auto* grid = bar->addAction(icon(Icon::Grid), tr("Cuadrícula"));
    grid->setObjectName("grid");
    grid->setToolTip(tr("Mostrar u ocultar la cuadrícula de edición"));
    auto* axes = bar->addAction(icon(Icon::Axes), tr("Ejes"));
    axes->setObjectName("axes");
    for (auto* action : {grid, axes}) {
        action->setCheckable(true);
        action->setChecked(true);
    }
    connect(grid, &QAction::toggled, viewport_, &Viewport::showGrid);
    connect(axes, &QAction::toggled, viewport_, &Viewport::showAxes);
    view->addActions(bar->actions());

    view->addSeparator();
    viewButton_ = new QToolButton;
    viewButton_->setObjectName("view");
    viewButton_->setPopupMode(QToolButton::InstantPopup);
    auto* modes = new QMenu(viewButton_);
    viewButton_->setMenu(modes);
    auto* views = new QActionGroup(this);
    auto addView = [&](View mode, const QString& title) {
        auto* action = modes->addAction(title);
        action->setCheckable(true);
        views->addAction(action);
        view->addAction(action);
        connect(action, &QAction::triggered, this, [this, mode] { viewport_->setView(mode); });
        connect(viewport_, &Viewport::viewChanged, this, [this, mode, action](View current) {
            if (current == mode) {
                action->setChecked(true);
                viewButton_->setText(tr("Vista 3D   ·   %1").arg(action->text()));
            }
        });
    };
    addView(View::Perspective, tr("Perspectiva"));
    addView(View::Top, tr("Superior"));
    addView(View::Front, tr("Frontal"));
    addView(View::Side, tr("Lateral"));
    viewport_->setView(View::Perspective);

    bar->addSeparator();
    auto* tools = new QActionGroup(this);
    auto addTool = [&](Tool tool, Icon symbol, const QString& title, const QString& tip) {
        auto* action = bar->addAction(icon(symbol), title);
        tools->addAction(action);
        edit->addAction(action);
        action->setToolTip(tip);
        action->setCheckable(true);
        action->setChecked(tool == Tool::Move);
        connect(action, &QAction::triggered, this, [this, tool] { viewport_->setTool(tool); });
    };
    addTool(Tool::Move, Icon::Move, tr("Mover"), tr("Trasladar en los ejes globales"));
    addTool(Tool::Rotate, Icon::Rotate, tr("Rotar"), tr("Modificar la rotación local"));
    addTool(Tool::Scale, Icon::Scale, tr("Escalar"), tr("Modificar la escala local"));
    bar->addSeparator();
    auto* snap = bar->addAction(icon(Icon::Snap), tr("Ajuste"));
    snap->setCheckable(true);
    snap->setShortcut(QKeySequence("Ctrl+G"));
    snap->setAutoRepeat(false);
    snap->setToolTip(tr("Ajustar el desplazamiento a la cuadrícula de edición (Ctrl+G)"));
    auto* interval = new TransformField;
    interval->setObjectName("interval");
    interval->setAccessibleName(tr("Intervalo de ajuste en metros"));
    interval->setToolTip(interval->accessibleName());
    interval->setRange(.01, 100);
    interval->setSingleStep(.1);
    interval->setValue(1);
    interval->setSuffix(tr(" m"));
    interval->setKeyboardTracking(false);
    bar->addWidget(interval);
    auto updateSnap = [this, snap, interval] {
        viewport_->setSnap(snap->isChecked() ? float(interval->value()) : 0.f);
    };
    connect(snap, &QAction::toggled, this, updateSnap);
    connect(interval, &QDoubleSpinBox::valueChanged, this, updateSnap);
}

QWidget* MainWindow::createHierarchy()
{
    auto* pane = new QWidget;
    pane->setFixedWidth(210);
    tree_ = new QTreeWidget;
    tree_->setHeaderHidden(true);
    tree_->setSelectionMode(QAbstractItemView::SingleSelection);
    tree_->setIndentation(18);
    tree_->setIconSize(QSize(18,18));
    tree_->setAccessibleName(tr("Jerarquía de entidades"));
    for (const auto& entity : scene_.entities()) {
        auto* parent = entity.parent.empty() ? tree_->invisibleRootItem() : rows_.at(entity.parent);
        auto* row = new QTreeWidgetItem(parent, {QString::fromStdString(entity.name)});
        const auto id = QString::fromStdString(entity.id);
        row->setData(0, Qt::UserRole, id);
        row->setToolTip(0, id);
        row->setIcon(0, icon(entity.mesh == sample::cube ? Icon::Cube :
                             entity.mesh == sample::sphere ? Icon::Sphere : Icon::Cylinder));
        rows_.emplace(entity.id, row);
    }
    tree_->expandAll();
    connect(tree_, &QTreeWidget::itemSelectionChanged, this, [this] {
        auto* row = tree_->selectedItems().value(0);
        select(row ? row->data(0, Qt::UserRole).toString().toStdString() : Uuid{});
    });
    connect(tree_, &QTreeWidget::itemDoubleClicked, viewport_, &Viewport::frameSelection);
    panel(tr("Jerarquía"), pane)->addWidget(tree_, 1);
    return pane;
}

QWidget* MainWindow::createInspector()
{
    auto* pane = new QWidget;
    pane->setFixedWidth(302);
    auto* layout = panel(tr("Inspector"), pane);
    auto* form = new QGridLayout;
    form->setContentsMargins(14, 16, 14, 12);
    form->setHorizontalSpacing(6);
    form->setVerticalSpacing(7);
    name_ = new QLabel;
    name_->setObjectName("name");
    mesh_ = new QLabel;
    mesh_->setObjectName("muted");
    form->addWidget(name_, 0, 0, 1, 3);
    form->addWidget(mesh_, 1, 0, 1, 3);
    form->setRowMinimumHeight(2, 12);
    form->addWidget(new QLabel(tr("Transformación local")), 3, 0, 1, 3);

    const QString labels[] = {tr("Posición (m)"), tr("Rotación (°)"), tr("Escala")};
    const QString colors[] = {"#ff8992", "#79e4aa", "#83b2ff"};
    for (int group = 0; group < 3; ++group) {
        auto* label = new QLabel(labels[group]);
        label->setObjectName("muted");
        form->addWidget(label, 5 + 3*group, 0, 1, 3);
        form->setRowMinimumHeight(7 + 3*group, 3);
        for (int axis = 0; axis < 3; ++axis) {
            const QString letter = QString("XYZ").at(axis);
            if (group == 0) {
                auto* heading = new QLabel(letter);
                heading->setStyleSheet("font-weight: 600; color: " + colors[axis]);
                form->addWidget(heading, 4, axis, Qt::AlignCenter);
                form->setColumnStretch(axis, 1);
            }
            auto* field = new TransformField;
            fields_[group][axis] = field;
            field->setAccessibleName(labels[group] + " " + letter);
            field->setDecimals(2);
            field->setRange(group == 2 ? 0.01 : -9999, group == 2 ? 100 : 9999);
            field->setSingleStep(group == 1 ? 5 : 0.1);
            field->setKeyboardTracking(false);
            field->setAlignment(Qt::AlignCenter);
            field->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
            connect(field, &QDoubleSpinBox::valueChanged, this, [this, group, axis](double value) {
                edit(group, axis, value);
            });
            form->addWidget(field, 6 + 3*group, axis);
        }
    }
    layout->addLayout(form);
    layout->addStretch();
    return pane;
}

void MainWindow::select(const Uuid& id)
{
    viewport_->select(id);
    selected_ = id;
    const QSignalBlocker block(tree_);
    auto* row = id.empty() ? nullptr : rows_.at(id);
    tree_->setCurrentItem(row, 0, QItemSelectionModel::ClearAndSelect);
    if (row)
        tree_->scrollToItem(row);
    refreshFields();
    if (id.empty()) {
        name_->setText(tr("Sin selección"));
        name_->setToolTip({});
        mesh_->clear();
        mesh_->setToolTip({});
        return;
    }
    const auto& entity = scene_.entity(id);
    name_->setText(QString::fromStdString(entity.name));
    name_->setToolTip(QString::fromStdString(id));
    const QString type = entity.mesh == sample::cube ? tr("Cubo") :
                         entity.mesh == sample::sphere ? tr("Esfera") : tr("Cilindro");
    mesh_->setText(tr("Malla   ·   %1").arg(type));
    mesh_->setToolTip(QString::fromStdString(entity.mesh.resource));
}

void MainWindow::refreshFields()
{
    const auto* entity = selected_.empty() ? nullptr : &scene_.entity(selected_);
    for (int group = 0; group < 3; ++group) {
        for (int axis = 0; axis < 3; ++axis) {
            auto* field = fields_[group][axis];
            const QSignalBlocker block(field);
            field->setEnabled(entity != nullptr);
            if (entity)
                field->setValue((entity->local.*properties[group])[axis]);
            else
                field->clear();
        }
    }
}

void MainWindow::edit(int group, int axis, double value)
{
    if (selected_.empty() || viewport_->dragging())
        return;
    const auto& before = scene_.entity(selected_).local;
    auto local = before;
    (local.*properties[group])[axis] = float(value);
    commit(selected_, before, local);
}

void MainWindow::apply(const Uuid& id, const Transform& local)
{
    scene_.setTransform(id, local);
    if (selected_ == id)
        refreshFields();
    viewport_->update();
}

void MainWindow::commit(const Uuid& id, const Transform& before, const Transform& after)
{
    if (before.position == after.position && before.rotationDegrees == after.rotationDegrees &&
        before.scale == after.scale)
        return;
    history_.push(new TransformCommand(*this, id, before, after));
}

} // namespace en
