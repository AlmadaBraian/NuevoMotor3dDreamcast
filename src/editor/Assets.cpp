#include "Preferences.h"
#include "MainWindow.h"
#include "import/Gltf.h"
#include <QFileDialog>
#include <QSettings>
#include <QMessageBox>
#include <cmath>
#include <algorithm>
#include "Viewport.h"
#include "scene/SampleScene.h"
#include <QButtonGroup>
#include <QToolButton>
#include <QGridLayout>
#include <QDockWidget>
#include <QScreen>
#include <QAction>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QDrag>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMimeData>
#include <QPainter>
#include <QPushButton>
#include <QApplication>
#include <QKeyEvent>
#include <QVBoxLayout>

namespace en {
const std::array<Asset, 4>& assets()
{
    static const std::array<Asset, 4> registry{{
        {"Cubo", "Figuras nativas · 3D", basic[0].ref}, {"Esfera", "Figuras nativas · 3D", basic[1].ref},
        {"Cilindro", "Figuras nativas · 3D", basic[2].ref}, {"Plano", "Figuras nativas · 2D", basic[3].ref}
    }};
    return registry;
}

namespace {
QPixmap thumbnail(const MeshRef& mesh)
{
    QPixmap image(160, 112);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    if (mesh == sample::sphere) {
        QRadialGradient light(63, 34, 77);
        light.setColorAt(0, QColor("#efe3ff"));
        light.setColorAt(1, QColor("#7351bd"));
        p.setBrush(light);
        p.drawEllipse(36, 12, 88, 88);
    } else if (mesh == sample::cylinder) {
        QLinearGradient light(40, 0, 120, 0);
        light.setColorAt(0, QColor("#5ed4c4"));
        light.setColorAt(1, QColor("#22776f"));
        p.setBrush(light);
        p.drawEllipse(40, 65, 80, 34);
        p.drawRect(40, 30, 80, 52);
        p.setBrush(QColor("#9af4de"));
        p.drawEllipse(40, 13, 80, 34);
    } else if (mesh == sample::plane) {
        p.setBrush(QColor("#61d5c7"));
        p.drawPolygon(QPolygon{{12,57},{80,24},{148,57},{80,90}});
    } else {
        p.setBrush(QColor("#acd2ff"));
        p.drawPolygon(QPolygon{{35,32},{80,10},{125,32},{80,54}});
        p.setBrush(QColor("#72a9f4"));
        p.drawPolygon(QPolygon{{35,32},{80,54},{80,103},{35,81}});
        p.setBrush(QColor("#416da9"));
        p.drawPolygon(QPolygon{{80,54},{125,32},{125,81},{80,103}});
    }
    return image;
}

// The library presents existing editor actions. Only the illustration and search aliases belong here.
struct ConstructionEntry {
    const char* action;
    const char* aliases;
    enum Icon { Floor, Wall, Ramp, Edge } icon;
};
constexpr ConstructionEntry tools[]={
    {"buildFloor","piso suelo pisos suelos rectangular",ConstructionEntry::Floor},
    {"buildWall","pared paredes muro muros recta",ConstructionEntry::Wall},
    {"buildRamp","rampa rampas inclinada pendiente libre",ConstructionEntry::Ramp},
    {"buildEdgeRamp","rampa rampas borde anclaje",ConstructionEntry::Edge}
};
QIcon illustration(ConstructionEntry::Icon kind){
    QPixmap image(124,82);image.fill(Qt::transparent);
    QPainter p(&image);p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor("#13223b"),1.6));
    auto face=[&](QColor color,QPolygon shape){p.setBrush(color);p.drawPolygon(shape);};
    if(kind==ConstructionEntry::Wall){
        face("#da985f",{{18,11},{95,29},{95,76},{18,58}});
        face("#ffe0a2",{{18,11},{32,5},{108,23},{95,29}});
        face("#ae6746",{{95,29},{108,23},{108,70},{95,76}});
        for(int i:{27,42})p.drawLine(18,i,95,i+18);
        for(int i:{42,73})p.drawLine(i,17+(i-42)/4,i,32+(i-42)/4);
        p.drawLine(57,36,57,51);
    }else{
        bool flat=kind==ConstructionEntry::Floor;
        QPolygon top{{9,flat?38:51},{49,flat?13:73},{114,flat?38:29},{74,flat?63:7}};
        if(flat){
            face("#297d86",{{9,38},{74,63},{114,38},{114,48},{74,73},{9,48}});
            face("#83dbcf",top);
            p.drawLine(29,26,94,50);p.drawLine(41,51,81,26);
        }else{
            face("#456ea8",{{49,73},{114,29},{114,58}});
            face("#91c6ff",top);
            if(kind==ConstructionEntry::Edge){
                p.setPen(QPen(QColor("#ffbc51"),5));p.drawLine(top[0],top[1]);
                p.setBrush(Qt::white);for(int i:{0,1})p.drawEllipse(top[i],5,5);
            }else{
                p.setPen(QPen(Qt::white,3));p.drawLine(45,51,78,28);
                p.drawLine(78,28,64,29);p.drawLine(78,28,74,41);
            }
        }
    }
    return QIcon(image);
}

class Library final : public QDockWidget {
public:
    explicit Library(MainWindow* owner, Viewport* view) : QDockWidget(owner), view_(view)
    {
        qApp->installEventFilter(this);
    }
private:
    Viewport* view_;
    bool eventFilter(QObject* target, QEvent* event) override
    {
        if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent*>(event)->key() == Qt::Key_Escape) {
            auto* widget = qobject_cast<QWidget*>(target);
            if (widget && (widget->window()==this || widget->window()==parentWidget()) && view_->placing()) {
                view_->cancelPlacement();
                return true;
            }
        }
        return false;
    }
    void closeEvent(QCloseEvent* event) override
    {
        view_->cancelPlacement();
        QDockWidget::closeEvent(event);
    }
};

class Tiles final : public QListWidget {
public:
    Viewport* view;
    void startDrag(Qt::DropActions) override
    {
        if (currentRow() < 0) return;
        auto* tile = currentItem();
        view->cancelPlacement();
        QDrag drag(this);
        auto* mime = new QMimeData;
        mime->setData(assetMime, view->catalog().at(row(tile)).key());
        drag.setMimeData(mime);
        drag.setPixmap(tile->icon().pixmap(48, 34));
        drag.setHotSpot({-10,-10});
        drag.exec(Qt::CopyAction);
        view->cancelPlacement();
    }
};
}

void Viewport::copyModelsTo(Viewport& target)const{
    for(const auto& item:catalog_)
        if(auto model=geometry_.find(item.mesh))
            target.registerModel(item.name,model->source);
}

void Viewport::resetModels(){
    cancelPlacement();
    if(context()){makeCurrent();textures_.clear();finishes_.clear();doneCurrent();}
    geometry_=Geometry();
    catalog_={assets().begin(),assets().end()};
    icons.clear();dirty_=true;emit modelsChanged();update();
}

QPixmap Viewport::registerModel(QString name, std::shared_ptr<const StaticModel> model)
{
    if (geometry_.find(model->ref)) throw std::runtime_error("Identidad de modelo duplicada");
    geometry_.append(model);
    const auto& shape = geometry_.models.back();
    QPixmap icon(160,112);
    icon.fill(Qt::transparent);
    QPainter painter(&icon);
    painter.setRenderHint(QPainter::Antialiasing);
    QMatrix4x4 view;
    view.rotate(20,1,0,0);
    view.rotate(-30,0,1,0);
    struct Face { float z; QPolygonF points; QColor color; };
    std::vector<Face> faces;
    const int stride = 3*std::max(1,shape.range.count/18000);
    for (auto& part : shape.sections) {
        const auto& mat = model->materials[part.material];
        const auto& c = mat.color;
        for (int i=0;i<part.range.count;i+=stride) {
            Face f{};
            for (int j=0;j<3;++j) {
                auto& vertex = geometry_.data[part.range.first+i+j];
                const auto p = view.map(vertex.position-shape.center)*(52.f/shape.radius);
                f.points << QPointF(80+p.x(),56-p.y());
                f.z += p.z();
                const float light = .55f+.4f*std::abs(view.mapVector(vertex.normal).z());
                f.color = QColor::fromRgbF(light*std::sqrt(c[0]),light*std::sqrt(c[1]),light*std::sqrt(c[2]));
            }
            faces.push_back(std::move(f));
        }
    }
    std::sort(faces.begin(),faces.end(),[](auto& a,auto& b){return a.z<b.z;});
    for (auto& face : faces) {
        painter.setPen(face.color);
        painter.setBrush(face.color);
        painter.drawPolygon(face.points);
    }
    painter.end();
    catalog_.push_back({name,tr("Modelos importados"),model->ref});
    dirty_ = true;
    update();
    icons[catalog_.back().key()]=icon;
    emit modelsChanged();
    return icon;
}

void MainWindow::openLibrary()
{
    if (library_) {
        library_->show();
        library_->raise();
        library_->activateWindow();
        return;
    }
    auto* panel = new Library(this, viewport_);
    library_=panel;
    addDockWidget(Qt::LeftDockWidgetArea,panel);
    panel->setFloating(true);
    connect(panel,&QDockWidget::visibilityChanged,viewport_,[this](bool shown){
        if(!shown)viewport_->cancelPlacement();
    });
    panel->setWindowTitle(tr("Biblioteca de recursos"));
    panel->setObjectName("library");
    panel->setStyleSheet(R"(
        QDockWidget#library { background: #171c27; color: #edf1fc; }
        QToolButton { background: #242e40; border: 1px solid #435776; border-radius: 5px; padding: 4px; color: #edf1fc; }
        QToolButton:hover, QToolButton:checked { background: #324e73; border-color: #8dbfff; }
        QLabel, QPushButton, QComboBox, QLineEdit, QListView { color: #edf1fc; }
        QDoubleSpinBox { color: #edf1fc; background: #242e40; }
        QLineEdit, QComboBox, QListView, QPushButton {
            background: #242e40; border: 1px solid #414d60; padding: 6px; border-radius: 4px;
            selection-background-color: #365f96; selection-color: white;
        }
        QScrollBar:vertical { background: #171c27; width: 10px; }
        QScrollBar::handle:vertical { background: #536581; border-radius: 4px; min-height: 24px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QListWidget { background: #171c27; border: none; padding: 0; }
        QListWidget::item { background: #242e40; border: 1px solid #394458; border-radius: 6px; }
        QListWidget::item:hover, QPushButton:hover { background: #303d53; }
        QListWidget::item:selected, QPushButton:checked { background: #314c72; border-color: #76adff; }
        QLineEdit:focus, QComboBox:focus, QPushButton:focus { border-color: #90c2ff; }
        QDoubleSpinBox:disabled { color: #93a2ba; background: #222937; }
    )");
    auto content=new QWidget;
    panel->setWidget(content);
    auto* layout = new QVBoxLayout(content);
    layout->setSpacing(9);
    auto* search = new QLineEdit;
    search->setPlaceholderText(tr("Buscar recurso o herramienta…"));
    search->setClearButtonEnabled(true);
    layout->addWidget(search);
    auto* category = new QComboBox;
    category->addItem(tr("Todas las categorías"));
    auto* tiles = new Tiles;
    tiles->view = viewport_;
    tiles->setViewMode(QListView::IconMode);
    tiles->setResizeMode(QListView::Adjust);
    tiles->setMovement(QListView::Static);
    tiles->setDragDropMode(QAbstractItemView::DragOnly);
    tiles->setDragEnabled(true);
    tiles->setIconSize({80,56});
    tiles->setSpacing(4);
    tiles->setMinimumSize(288, 215);
    auto* importButton = new QPushButton(tr("Importar modelo…"));
    importButton->setObjectName("importModel");
    layout->addWidget(importButton);
    auto templates=new QPushButton("Plantillas de cámara…");
    templates->setObjectName("assetTemplates");layout->addWidget(templates);
    connect(templates,&QPushButton::clicked,this,&MainWindow::openTemplates);
    for (const auto& asset : viewport_->catalog()) {
        if (category->findText(asset.category) < 0) category->addItem(asset.category);
        auto* item = new QListWidgetItem(viewport_->icons.contains(asset.key()) ? viewport_->icons[asset.key()] : thumbnail(asset.mesh), asset.name, tiles);
        item->setToolTip(asset.name+" · "+QString::fromStdString(asset.mesh.catalog));
        item->setSizeHint({132, 96});
    }
    category->addItem(tr("Construcción"),"construction");
    layout->addWidget(category);
    auto construction=new QWidget;
    auto cards=new QGridLayout(construction);cards->setContentsMargins(0,0,0,0);
    auto heading=new QLabel("Construcción · Dibujar en el visor");
    cards->addWidget(heading,0,0,1,2);
    QList<QToolButton*> shortcuts;
    for(auto& entry:tools){
        auto action=findChild<QAction*>(entry.action);
        if(!action)continue;
        auto button=new QToolButton;
        button->setObjectName(QString("shortcut_")+entry.action);
        button->setDefaultAction(action);
        auto icon=illustration(entry.icon);
        button->setIcon(icon);
        connect(action,&QAction::changed,button,[button,icon]{button->setIcon(icon);});
        button->setProperty("aliases",QString::fromUtf8(entry.aliases));
        button->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);
        shortcuts<<button;
    }
    layout->addWidget(construction);
    layout->setStretchFactor(construction,0);
    layout->addWidget(tiles, 1);
    auto* status = new QLabel(tr("Elegí o arrastrá un recurso"));
    status->setObjectName("muted");
    layout->addWidget(status);
    auto* row = new QHBoxLayout;
    auto* modes = new QButtonGroup(panel);
    for (auto label : {tr("Individual"), tr("Continua")}) {
        auto* button = new QPushButton(label);
        button->setCheckable(true);
        modes->addButton(button, int(modes->buttons().size()));
        row->addWidget(button);
    }
    modes->button(0)->setChecked(true);
    layout->addLayout(row);
    auto* position = new QComboBox;
    position->addItems({tr("Libre"), tr("Cuadrícula"), tr("Superficie")});
    layout->addWidget(position);
    auto* values = new QHBoxLayout;
    auto* height = new QDoubleSpinBox;
    height->setPrefix(tr("Altura Y  "));
    height->setRange(-9999,9999);
    auto* step = new QDoubleSpinBox;
    step->setPrefix(tr("Paso  "));
    step->setRange(.01,100);
    step->setValue(1);
    values->addWidget(height);
    values->addWidget(step);
    layout->addLayout(values);
    auto* prefs=new QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Scenes6D",panel);
    if(store_.project.readable){
        prefs->beginGroup(QString::fromStdString(store_.project.id)+"/placement");
        position->setCurrentIndex(qBound(0,prefs->value("mode",0).toInt(),2));
        height->setValue(prefs->value("height",0).toDouble());
        step->setValue(prefs->value("step",1).toDouble());
        modes->button(prefs->value("continuous",false).toBool()?1:0)->setChecked(true);
    }
    auto configure = [=] {
        if(store_.project.readable){
            prefs->setValue("mode",position->currentIndex());
            prefs->setValue("height",height->value());
            prefs->setValue("step",step->value());
            prefs->setValue("continuous",modes->checkedId()==1);
        }
        const auto mode = PlacementMode(position->currentIndex());
        height->setEnabled(mode != PlacementMode::Surface);
        step->setEnabled(mode == PlacementMode::Grid);
        viewport_->configure({mode, float(height->value()), float(step->value()), modes->checkedId()==1});
    };
    connect(position, &QComboBox::currentIndexChanged, panel, configure);
    connect(height, &QDoubleSpinBox::valueChanged, panel, configure);
    connect(step, &QDoubleSpinBox::valueChanged, panel, configure);
    connect(modes, &QButtonGroup::idClicked, panel, configure);
    configure();
    auto filter = [=] {
        viewport_->cancelPlacement();
        int count = 0;
        for (int i=0; i<tiles->count(); ++i) {
            const auto& asset = viewport_->catalog()[i];
            const bool match = asset.name.contains(search->text().trimmed(), Qt::CaseInsensitive)
                && (!category->currentIndex() || category->currentText()==asset.category);
            tiles->setRowHidden(i, !match);
            count += match;
        }
        bool dedicated=category->currentData()=="construction";
        auto needle=search->text().trimmed();
        int shown=0;
        for(auto button:shortcuts){
            bool match=(dedicated||!category->currentIndex())&&
                (button->text().contains(needle,Qt::CaseInsensitive)||
                 button->property("aliases").toString().contains(needle,Qt::CaseInsensitive)||
                 tr("Construcción").contains(needle,Qt::CaseInsensitive));
            cards->removeWidget(button);
            button->setVisible(match);
            if(!match)continue;
            auto large=dedicated||!count;
            button->setToolButtonStyle(large?Qt::ToolButtonTextUnderIcon:Qt::ToolButtonTextBesideIcon);
            button->setIconSize(large?QSize(116,78):QSize(33,24));
            cards->addWidget(button,1+shown/2,shown%2);
            ++shown;
        }
        construction->setVisible(shown>0);
        bool resources=!dedicated&&(count||!shown);
        tiles->setVisible(resources);
        for(auto button:modes->buttons())button->setVisible(resources);
        for(QWidget* field:std::initializer_list<QWidget*>{position,height,step})field->setVisible(resources);
        status->setText(count?tr("Elegí o arrastrá un recurso"):shown?tr("Elegí la herramienta y dibujá en el visor"):tr("Sin resultados"));
    };
    filter();
    connect(search, &QLineEdit::textChanged, panel, filter);
    connect(category, &QComboBox::currentIndexChanged, panel, filter);
    auto choose = [=](QListWidgetItem* item) {
        if (!item || item->isHidden()) return;
        viewport_->arm(&viewport_->catalog().at(tiles->row(item)));
        status->setText(item->text() + tr("   ·   Clic para colocar   ·   Esc para salir"));
    };
    connect(tiles, &QListWidget::itemClicked, panel, choose);
    connect(tiles, &QListWidget::itemActivated, panel, choose);
    connect(viewport_, &Viewport::placementEnded, panel, [=] {
        tiles->clearSelection();
        status->setText(tr("Elegí o arrastrá un recurso"));
    });
    connect(importButton,&QPushButton::clicked,panel,[=] {
        const auto path = QFileDialog::getOpenFileName(panel,tr("Importar un modelo estático"),en::prefs::folder("model"),
                                                        tr("Modelo glTF 2.0 (*.gltf *.glb)"));
        if (path.isEmpty()) return;
        en::prefs::remember("model",path);
        try {
            auto target=chooseCatalog();
            if(target.empty()) return;
            QMap<QString,QByteArray> originals;
            auto model = std::make_shared<StaticModel>(readGltf(path,target,&originals));
            QStringList notes;
            for (auto& warning : model->warnings) notes << QString::fromStdString(warning);
            notes.removeDuplicates();
            if (!notes.isEmpty()) {
                const auto answer = QMessageBox::warning(panel,tr("Importación con limitaciones"),
                    notes.join("\n")+tr("\n¿Incorporar como modelo estático nuevo?"),
                    QMessageBox::Ok|QMessageBox::Cancel,QMessageBox::Cancel);
                if (answer!=QMessageBox::Ok) return;
            }
            const auto name = QFileInfo(path).completeBaseName();
            if(store_.project.readable) {
                store_.publish(*model,path,originals);
                if(manager_ && manager_->isVisible()) catalogs();
            }
            const auto icon = viewport_->registerModel(name,model);
            const auto& entry = viewport_->catalog().back();
            if (category->findText(entry.category)<0) category->addItem(entry.category);
            auto* item = new QListWidgetItem(icon,name,tiles);
            item->setSizeHint({132,96});
            item->setToolTip(name+"\n"+QString::fromStdString(entry.mesh.catalog+"/"+entry.mesh.resource));
            search->clear();
            category->setCurrentIndex(0);
            filter();
            tiles->setCurrentItem(item);
            tiles->scrollToItem(item);
            choose(item);
        } catch (const std::exception& error) {
            QMessageBox::critical(panel,tr("No se pudo importar el modelo"),QString::fromUtf8(error.what()));
        }
    });
    panel->resize(360, 680);
    panel->move(mapToGlobal(QPoint(12, 84)));
    panel->show();
}
}
