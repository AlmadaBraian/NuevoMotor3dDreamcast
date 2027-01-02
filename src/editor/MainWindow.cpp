#include "Preferences.h"
#include "MainWindow.h"
#include "LibraryLayout.h"
#include "scene/Mapping.h"
#include "Tactical.h"
#include "Playtest.h"
#include <QPushButton>
#include <QMessageBox>
#include <QSpinBox>
#include <QStatusBar>
#include <QProcess>
#include "RampInspector.h"
#include "scene/Spatial.h"
#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QApplication>
#include <QCheckBox>
#include <QLineEdit>
#include <QDropEvent>
#include <QDrag>
#include <QMimeData>
#include <functional>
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
QWidget#panel, QWidget#hierarchyPanel, QWidget#propertyPanel, QTreeWidget { background: #202633; border: none; }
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
QLineEdit#search { background: #161c27; border: 1px solid #394458;
                 border-radius: 4px; padding: 5px 2px; selection-background-color: #365f96; }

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
    widget->setAccessibleName(title);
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
    spatialTools();
    constructionTools();
    auto* panels = new QWidget;
    panels->setObjectName("panels");
    auto* layout = new QHBoxLayout(panels);
    layout->setContentsMargins(0,1,0,1);
    layout->setSpacing(1);
    auto hierarchy=createHierarchy();hierarchy->setObjectName("hierarchyPanel");setDockOptions(AnimatedDocks|AllowNestedDocks|AllowTabbedDocks|GroupedDragging);
    auto makeDock=[this](QString id,QString title,QWidget* widget,Qt::DockWidgetArea side){
        auto dock=new QDockWidget(title,this);dock->setObjectName(id);
        if(widget){
            widget->setMaximumWidth(QWIDGETSIZE_MAX);widget->setMinimumWidth(id=="inspectorDock"?278:170);
            dock->setWidget(widget);
            connect(dock->toggleViewAction(),&QAction::toggled,widget,[widget](bool on){if(on)widget->show();});
        }
        addDockWidget(side,dock);return dock;
    };
    auto treeDock=makeDock("hierarchyDock","Jerarquía",hierarchy,Qt::LeftDockWidgetArea);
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
    auto* context=new QLabel;
    context->setObjectName("sceneContext");
    context->setTextFormat(Qt::PlainText);
    context->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
    context->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    context->setStyleSheet("color:#bcd2ef;padding-right:14px;");
    headerLayout->addWidget(context,3);
    centerLayout->addWidget(header);
    centerLayout->addWidget(viewport_, 1);
    layout->addWidget(center, 1);
    auto* inspector=createInspector();
    inspector->setObjectName("propertyPanel");auto inspectorDock=makeDock("inspectorDock","Inspector",inspector,Qt::RightDockWidgetArea);
    auto tacticalDock=makeDock("tacticalDock","Cuadrícula táctica",nullptr,Qt::RightDockWidgetArea);
    tacticalDock->hide();
    auto* toggle=new QToolButton;
    toggle->setObjectName("tacticalToggle");
    toggle->setText(tr("Panel táctico"));
    toggle->setCheckable(true);
    toggle->setToolTip(tr("Configuración e inspección temporal de casillas"));
    auto runGame=new QPushButton("▶  Ejecutar juego");
    runGame->setObjectName("runGame");runGame->setShortcut(QKeySequence(Qt::Key_F5));
    runGame->setToolTip("F5 · Ejecutar la escena actual en una sesión temporal");
    runGame->setStyleSheet("QPushButton{background:#17665e;color:white;border-radius:4px;padding:6px 11px;font-weight:bold;} QPushButton:hover{background:#218876;}");
    auto editMode=new QLabel("EDICIÓN");
    editMode->setStyleSheet("color:#92afcb;font-size:11px;font-weight:bold;padding-right:5px;");
    headerLayout->addWidget(editMode);
    auto cameras=new QPushButton("Cámaras y controles");
    cameras->setObjectName("gameSettings");
    headerLayout->addWidget(cameras);
    connect(cameras,&QPushButton::clicked,this,&MainWindow::cameraInspector);
    headerLayout->addWidget(runGame);
    headerLayout->addWidget(toggle);
    connect(runGame,&QPushButton::clicked,this,[this]{
        if(viewport_->dragging()){statusBar()->showMessage("Terminá el arrastre antes de ejecutar.");return;}
        openPlaytest(this,*viewport_,scene_,store_.project.id);
    });
    auto ensureTactical=[=]{
        if(!viewport_->tactical){
            viewport_->tactical=makeTactical(*viewport_,scene_,store_.project.id);
            viewport_->tactical->setMaximumWidth(QWIDGETSIZE_MAX);
            viewport_->tactical->setMinimumWidth(210);
            tacticalDock->setWidget(viewport_->tactical);
            // Opening the dock is passive. Explicit pawn selection owns the next click.
            auto choose=viewport_->tactical->findChild<QPushButton*>("motionSelect");
            connect(choose,&QPushButton::clicked,viewport_,[v=viewport_]{
                if(v->brush_!=Viewport::Brush::Entity&&!v->dragging())v->setBrush(Viewport::Brush::Entity);
            });
            viewport_->tactical->show();
        }
    };
    connect(toggle,&QToolButton::toggled,this,[=](bool on){
        if(on)ensureTactical();
        tacticalDock->setVisible(on);if(on)tacticalDock->raise();
        viewport_->update();
    });
    connect(tacticalDock->toggleViewAction(),&QAction::toggled,this,[=](bool on){
        if(on)ensureTactical();
        QSignalBlocker block(toggle);toggle->setChecked(on);viewport_->update();
    });
    connect(viewport_,&Viewport::brushChanged,this,[=]{

        bool edge=viewport_->brush_==Viewport::Brush::EdgeRamp;
        if(edge&&!viewport_->rampInspector_){
            viewport_->rampInspector_=new RampInspector(*viewport_);
            layout->addWidget(viewport_->rampInspector_);
        }
        if(auto panel=viewport_->rampInspector_){
            panel->setVisible(edge);
            if(edge)panel->begin();
        }

    });
    setCentralWidget(panels);
    statusBar()->showMessage(tr("Clic para seleccionar    ·    Alt + izquierdo para girar    ·    Derecho o central para desplazar    ·    Rueda para zoom"));
    count_ = new QLabel;
    statusBar()->addPermanentWidget(count_);
    rebuild();
    connect(viewport_, &Viewport::selectionRequested, this, &MainWindow::select);
    connect(viewport_, &Viewport::transformPreview, this, [this](const Uuid& id,const Transform& local){
        if(viewport_->attachEdges_)statusBar()->showMessage(viewport_->attachedTo_);
        apply(id,local);
    });
    connect(viewport_, &Viewport::transformFinished, this, [this](Uuid id,Transform before,Transform after){
        auto correction=viewport_->precisionMove_;
        auto message=viewport_->attachedTo_;
        bool aligned=viewport_->aligned_;
        if(aligned&&!viewport_->contactWarning_.isEmpty()){
            apply(id,before);
            auto prompt=QString("Se perderá el contacto certificado entre estos bordes y puede interrumpirse el recorrido.\n%1\n%2\n¿Continuar con el ajuste?")
                .arg(viewport_->contactWarning_,message);
            if(QMessageBox::question(this,"Revisar contactos",prompt,QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
            if(!correction)apply(id,after);
        }
        if(correction){
            statusBar()->clearMessage();
            apply(id,before);
            const auto& [target,adjusted]=*correction;
            auto& other=scene_.entity(target);
            if(locked_.count(target)){
                statusBar()->showMessage("No se puede compensar la precisión · La otra figura está bloqueada",6000);
                return;
            }
            auto delta=adjusted.position;
            for(int i=0;i<3;++i)delta[i]-=other.local.position[i];
            auto prompt=QString("Para alinear en la escena hay que mover también %1 (X %2, Y %3, Z %4 m). Esto puede separar otros bordes. Ambas figuras se deshacen juntas.\n%5\n¿Aplicar?")
                .arg(QString::fromStdString(other.name)).arg(delta[0],0,'g',9).arg(delta[1],0,'g',9).arg(delta[2],0,'g',9).arg(message);
            if(QMessageBox::question(this,"Compensar precisión",prompt,QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
            auto next=state();
            next.scene.setTransform(id,after);next.scene.setTransform(target,adjusted);
            push(std::move(next));
            if(scene_.entity(target).local.position!=adjusted.position)return;
        }else commit(id,before,after);
        if(!message.isEmpty()&&scene_.entity(id).local.position==after.position)
            statusBar()->showMessage(aligned?message.remove(" · Confirmar compensación")+" · Revisá Diagnóstico de conexiones":message,6000);
    });
    select(scene.entities().empty() ? Uuid{} : scene.entities().front().id);
    viewport_->setFocus();
    resize(QSize(1320, 800).boundedTo(screen()->availableGeometry().size() * 0.9));
    prefs::install(*this,*viewport_,store_);
    #include "Workspace.inl"
    auto saved=panels::preferences().value("libraries33").toByteArray();
    if(!saved.isEmpty()){
        if(panels::preferences().value("hasResources33").toBool()&&!library_){openLibrary();library_->hide();}
        panels::restore(*this,saved);
        if(views01.isEmpty()){
            // Older layouts contain libraries only. Avoid stacking two tall docks.
            for(auto d:{textureDock,findChild<QDockWidget*>("library")}){
                if(!d||d->isHidden()||d->isFloating())continue;
                auto peer=dockWidgetArea(d)==Qt::LeftDockWidgetArea?treeDock:inspectorDock;
                if(!peer->isHidden()&&tabifiedDockWidgets(d).isEmpty())tabifyDockWidget(peer,d);
            }
        }
    }
    connect(qApp,&QGuiApplication::screenRemoved,this,[this]{panels::recover(*this);});
    for(auto screen:QGuiApplication::screens())
        connect(screen,&QScreen::availableGeometryChanged,this,[this]{panels::recover(*this);});
}

void MainWindow::createActions()
{
    auto* file = menuBar()->addMenu(tr("&Archivo"));
    projectActions(file);
    sceneActions(file);
    entityActions(file);
    auto* library=new QAction(tr("Biblioteca"),this);
    library->setObjectName("resourcesAction");library->setShortcut(QKeySequence("Ctrl+B"));
    library->setCheckable(true);
    connect(library,&QAction::triggered,this,[this](bool on){if(on)openLibrary();else if(library_)library_->hide();});
    addAction("Restablecer disposición de bibliotecas",this,[this]{panels::reset(*this);})
        ->setObjectName("resetLibraries");
    connect(viewport_, &Viewport::placed, this, [this](const Asset& asset, QVector3D p) {
        instantiate(asset.name, asset.mesh, {p.x(), p.y(), p.z()});
    });
    file->addAction(tr("Abrir ejemplo 3D en otra ventana"),this,[this]{
        if(!QProcess::startDetached(QCoreApplication::applicationFilePath(),{"--demo-3d"}))
            statusBar()->showMessage("No se pudo abrir el ejemplo 3D.");
    });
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
    auto* view = menuBar()->addMenu(tr("&Vista"));view->setObjectName("viewMenu");
    auto* bar = addToolBar(tr("Vista"));bar->setObjectName("editorTools");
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
    frame->setObjectName("framePane");reset->setObjectName("resetPane");
    for(auto a:bar->actions())bar->removeAction(a);
    bar->setIconSize(QSize(16,16));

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
    snap->setObjectName("snap");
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
    auto contextField=[bar](QWidget* field,QAction* action){
        auto host=new QWidget;auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);
        row->addWidget(field);bar->addWidget(host);field->hide();
        QObject::connect(action,&QAction::toggled,field,&QWidget::setVisible);
    };
    contextField(interval,snap);
    bar->addSeparator();
    auto attach=bar->addAction(icon(Icon::Snap),"Anclar");
    attach->setCheckable(true);attach->setObjectName("attachEdges");
    attach->setToolTip("Anclaje magnético · Mover en X/Z acerca bordes y vértices. Y iguala cotas. En rampas, acercá el extremo con X/Z o Y y revisá XYZ antes de soltar. Al dibujar toma vértices, medios y bordes. Tiene prioridad sobre Ajuste.");
    auto radius=new QSpinBox;
    radius->setObjectName("magnetRadius");
    radius->setRange(1,80);radius->setValue(viewport_->attractionPixels_);
    radius->setSuffix(" px");radius->setPrefix("Radio ");
    radius->setAccessibleName("Radio de atracción magnética en píxeles");
    radius->setToolTip("Distancia de atracción en pantalla. No modifica las reglas de movimiento.");
    contextField(radius,attach);
    connect(radius,&QSpinBox::valueChanged,this,[this](int value){viewport_->attractionPixels_=value;});
    connect(attach,&QAction::toggled,this,[this](bool on){
        auto v=viewport_;
        v->attachEdges_=on;v->attachedTo_.clear();v->cursor3_.reset();v->update();
        statusBar()->showMessage(on?"Anclaje magnético activo · Arrastrá una flecha de Mover":"Anclaje magnético desactivado",3500);
    });
    bar->addSeparator();
    bar->addAction(library);
    auto updateSnap = [this, snap, interval] {
        viewport_->panes_[viewport_->active_].pitch=interval->value();
        viewport_->setSnap(snap->isChecked() ? interval->value() : 0.);
    };
    connect(snap, &QAction::toggled, this, updateSnap);
    connect(interval, &QDoubleSpinBox::valueChanged, this, updateSnap);
}

// Qt no debe borrar las filas de origen al terminar el arrastre.
class EntityTree final : public QTreeWidget {
public:
    std::function<void(Uuid)> move;
private:
    QItemSelectionModel::SelectionFlags selectionCommand(const QModelIndex& index,
                                                        const QEvent* event) const override
    {
        // setCurrentItem sin gesto debe sustituir la selección anterior.
        if (!event && index.isValid() && !QApplication::mouseButtons())
            return QItemSelectionModel::ClearAndSelect;
        return QTreeWidget::selectionCommand(index, event);
    }
    void startDrag(Qt::DropActions) override
    {
        if (selectedItems().size() != 1) return;
        QDrag drag(this);
        drag.setMimeData(mimeData(selectedItems()));
        drag.exec(Qt::MoveAction);
    }
    void dropEvent(QDropEvent* event) override
    {
        if (event->source() != this) return;
        auto* row = itemAt(event->position().toPoint());
        if (row && dropIndicatorPosition() != OnItem) row = row->parent();
        event->acceptProposedAction();
        move(row ? row->data(0, Qt::UserRole).toString().toStdString() : Uuid{});
    }
};

QWidget* MainWindow::createHierarchy()
{
    auto* pane = new QWidget;
    pane->setFixedWidth(210);
    auto* tree = new EntityTree;
    tree_ = tree;
    tree->move = [this](const Uuid& parent) { moveUnder(parent); };
    tree_->setDragDropMode(QAbstractItemView::InternalMove);
    tree_->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(tree_, &QWidget::customContextMenuRequested, this, [this](QPoint p) {
        if (auto* row = tree_->itemAt(p); row && !row->isSelected())
            tree_->setCurrentItem(row, 0, QItemSelectionModel::ClearAndSelect);
        entities_->exec(tree_->viewport()->mapToGlobal(p));
    });
    tree_->setHeaderHidden(true);
    tree_->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tree_->setIndentation(18);
    tree_->setIconSize(QSize(18,18));
    tree_->setAccessibleName(tr("Jerarquía de entidades"));
    connect(tree_, &QTreeWidget::itemSelectionChanged, this, &MainWindow::sync);
    connect(tree_, &QTreeWidget::itemDoubleClicked, viewport_, &Viewport::frameSelection);
    auto* layout = panel(tr("Jerarquía"), pane);
    search_ = new QLineEdit;
    search_->setObjectName("search");
    search_->setPlaceholderText(tr("Buscar por nombre"));
    search_->setClearButtonEnabled(true);
    connect(search_, &QLineEdit::textChanged, this, &MainWindow::filter);
    layout->addWidget(search_);
    layout->addWidget(tree_, 1);
    return pane;
}

void MainWindow::rebuild()
{
    const QSignalBlocker block(tree_);
    tree_->clear();
    rows_.clear();
    refreshSceneStatus();
    for (const auto& entity : scene_.entities()) {
        auto* parent = entity.parent.empty() ? tree_->invisibleRootItem() : rows_.at(entity.parent);
        auto* row = new QTreeWidgetItem(parent, {QString::fromStdString(entity.name)});
        const auto id = QString::fromStdString(entity.id);
        row->setData(0, Qt::UserRole, id);
        row->setToolTip(0, id);
        if (hidden_.count(entity.id)) row->setForeground(0, QColor("#8994a7"));
        if (locked_.count(entity.id)) row->setText(0, row->text(0) + "  🔒");
        row->setIcon(0, icon(entity.camera ? Icon::Frame : entity.mesh.resource.empty() ? Icon::Axes :
                             entity.mesh == sample::plane ? Icon::Grid : entity.mesh == sample::cube ? Icon::Cube :
                             entity.mesh == sample::sphere ? Icon::Sphere : entity.mesh == sample::cylinder ? Icon::Cylinder : Icon::Frame));
        const auto issue=problem(entity);
        if(!issue.isEmpty()){
            row->setText(0,"⚠ "+row->text(0));
            row->setForeground(0,QColor("#ff92cc"));
            row->setToolTip(0,issue+"\n"+id);
        }
        rows_.emplace(entity.id, row);
    }
    tree_->expandAll();
    filter();
    for (const auto& id : selection_) rows_.at(id)->setSelected(true);
    if (!selection_.empty())
        tree_->setCurrentItem(rows_.at(*selection_.begin()), 0, QItemSelectionModel::NoUpdate);
    sync();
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
    name_->setTextFormat(Qt::PlainText);
    name_->setWordWrap(true);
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
    visible_ = new QCheckBox(tr("Visible"));
    lock_ = new QCheckBox(tr("Bloqueada"));
    form->addWidget(visible_, 14, 0);
    form->addWidget(lock_, 14, 1, 1, 2);
    connect(visible_, &QCheckBox::clicked, this, [this] { manage("visible"); });
    connect(lock_, &QCheckBox::clicked, this, [this] { manage("lock"); });
    layout->addLayout(form);
    auto spatial=new QToolButton;
    spatial->setObjectName("spatial");
    spatial->setText("Superficies y niveles…");
    auto optics=new QPushButton("Administrar cámara");
    cameraTools_=optics;optics->setObjectName("cameraInspector");optics->hide();
    layout->addWidget(optics);
    connect(optics,&QPushButton::clicked,this,&MainWindow::cameraInspector);
    layout->addWidget(spatial);
    auto paint=new QPushButton("Materiales y UV…");paint->setObjectName("materialInspector");
    layout->addWidget(paint);connect(paint,&QPushButton::clicked,this,&MainWindow::materialStudio);
    auto summary=new QLabel;summary->setWordWrap(true);summary->setObjectName("effectiveMaterial");
    layout->addWidget(summary);
    connect(spatial,&QToolButton::clicked,this,[this]{spatialEditor(viewport_->brush_==Viewport::Brush::Select?viewport_->support_:Uuid{});});
    connect(viewport_,&Viewport::surfaceRequested,this,[this](Uuid id){spatialEditor(id);});
    connect(viewport_,&Viewport::supportAt,this,[this](Point p){spatialEditor({},p);});
    layout->addStretch();
    return pane;
}

void MainWindow::select(const Uuid& id)
{
    if (!id.empty() && rows_.at(id)->isHidden()) search_->clear();
    const QSignalBlocker block(tree_);
    auto* row = id.empty() ? nullptr : rows_.at(id);
    tree_->setCurrentItem(row, 0, QItemSelectionModel::ClearAndSelect);
    if (row)
        tree_->scrollToItem(row);
    sync();
}

void MainWindow::sync()
{
    selection_.clear();
    for (auto* row : tree_->selectedItems())
        selection_.insert(row->data(0, Qt::UserRole).toString().toStdString());
    selected_ = selection_.size() == 1 ? *selection_.begin() : Uuid{};
    const auto id = selected_;
    bool zone=!id.empty()&&scene_.entity(id).zone.has_value();
    static_cast<QPushButton*>(cameraTools_)->setText(zone?"Zona · Condiciones y cámara":"Administrar cámara");
    cameraTools_->setVisible(zone||(!id.empty()&&scene_.entity(id).camera.has_value()));
    cameraTools_->setEnabled(editable());
    auto paint=findChild<QPushButton*>("materialInspector");
    auto summary=findChild<QLabel*>("effectiveMaterial");
    bool compatible=!id.empty()&&(scene_.entity(id).building||scene_.entity(id).mesh==sample::cube||!scene_.entity(id).instance.id.empty());
    paint->setVisible(compatible);paint->setEnabled(editable());summary->setVisible(compatible);
    if(compatible){
        auto& e=scene_.entity(id);
        QString label=e.instance.id.empty()?"Acabado de construcción":"Materiales glTF";
        if(e.building&&e.building->appearance){
            auto& bindings=e.building->appearance->slotsByTarget;
            if(bindings.size()==1&&bindings.count(mapping::Whole)){
                auto& a=bindings.at(mapping::Whole);
                label=QString("%1 · U/V %2 × %3 · %4°").arg(QString::fromStdString(a.material->name)).arg(a.projection.repeat[0]).arg(a.projection.repeat[1]).arg(a.projection.degrees);
            }else label=QString("%1 asignaciones · Ver caras y regiones").arg(bindings.size());
        }
        summary->setText(label);
    }
    viewport_->select(editable() && !hidden_.count(id) ? id : Uuid{}, selection_, hidden_);
    auto check = [&](QCheckBox* box, const Ids& flags, bool inverse) {
        size_t n = 0;
        for (const auto& key : selection_) n += bool(flags.count(key)) != inverse;
        box->setEnabled(!selection_.empty());
        box->setTristate(false);
        box->setCheckState(!n ? Qt::Unchecked : n == selection_.size() ? Qt::Checked : Qt::PartiallyChecked);
    };
    check(visible_, hidden_, true);
    check(lock_, locked_, false);
    refreshFields();
    if (selection_.size() > 1) {
        name_->setText(tr("%1 entidades").arg(selection_.size()));
        mesh_->setText(editable() ? tr("— indica valores diferentes") : tr("Selección con bloqueo"));
        name_->setToolTip({});
        mesh_->setToolTip({});
        return;
    }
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
    QString type = entity.mesh.resource.empty() ? tr("Sin malla") : tr("Recurso no disponible");
    for (const auto& asset : viewport_->catalog())
        if (asset.mesh==entity.mesh) { type = asset.name; break; }
    const auto issue=problem(entity);
    mesh_->setText(issue.isEmpty()?tr("Malla   ·   %1").arg(type):"⚠ "+issue);
    if(entity.zone)mesh_->setText("Zona de cámara · Centro local");
    if(entity.camera)mesh_->setText("Cámara · Posición del pivote");
    mesh_->setToolTip(QString::fromStdString(entity.mesh.catalog+"/"+entity.mesh.resource+"\n"+entity.instance.id));
}

void MainWindow::refreshFields()
{
    const bool enabled = editable();
    for (int group = 0; group < 3; ++group) {
        for (int axis = 0; axis < 3; ++axis) {
            auto* field = fields_[group][axis];
            const QSignalBlocker block(field);
            field->setEnabled(enabled);
            if (selection_.empty()) {
                field->clear();
                continue;
            }
            auto read = [&](const Uuid& id) {
                return (scene_.entity(id).local.*properties[group])[axis];
            };
            const float value = read(*selection_.begin());
            const bool mixed = std::any_of(selection_.begin(), selection_.end(),
                [&](const Uuid& id) { return read(id) != value; });
            const double minimum = group == 2 ? .01 : -9999;
            field->setMinimum(mixed ? minimum - .01 : minimum);
            field->setSpecialValueText(mixed ? "—" : "");
            field->setValue(mixed ? field->minimum() : value);
        }
    }
}

void MainWindow::edit(int group, int axis, double value)
{
    if (!editable() || viewport_->dragging() || value < (group == 2 ? .01 : -9999))
        return;
    auto adjust=[&](Transform& local){
        if(group==0){
            auto desired=local.position;desired[axis]=float(value);translateTo(local,desired);
        }else{
            (local.*properties[group])[axis]=float(value);
            refreshPosition(local);
        }
    };
    try{
    if (selection_.size() > 1) {
        auto next = state();
        for (const auto& id : selection_) {
            auto local = scene_.entity(id).local;
            adjust(local);
            next.scene.setTransform(id, local);
        }
        push(std::move(next));
        return;
    }
    const auto& before = scene_.entity(selected_).local;
    auto local = before;
    adjust(local);
    commit(selected_, before, local);
    }catch(const std::exception& ex){statusBar()->showMessage(ex.what());refreshFields();}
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
        before.scale == after.scale && before.constructed==after.constructed)
        return;
    for(auto& e:scene_.entities())if(e.building&&!e.building->exclusion.empty()){
        auto next=state();
        next.scene.setTransform(id,after);
        apply(id,before);
        push(std::move(next));
        return;
    }
    if(!scene_.space.empty())try{
        Scene candidate=scene_;candidate.setTransform(id,after);validate(candidate);
    }catch(const std::exception& e){apply(id,before);statusBar()->showMessage(e.what());return;}
    history_.push(new TransformCommand(*this, id, before, after));
}

} // namespace en
