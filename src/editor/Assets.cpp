#include "MainWindow.h"
#include "Viewport.h"
#include "scene/SampleScene.h"
#include <QButtonGroup>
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
        {"Cubo", "Volúmenes", sample::cube}, {"Esfera", "Volúmenes", sample::sphere},
        {"Cilindro", "Volúmenes", sample::cylinder}, {"Plano", "Superficies", sample::plane}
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

class Library final : public QWidget {
public:
    explicit Library(MainWindow* owner, Viewport* view) : QWidget(owner, Qt::Tool), view_(view)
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
        QWidget::closeEvent(event);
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
        mime->setData(assetMime, assets().at(row(tile)).key());
        drag.setMimeData(mime);
        drag.setPixmap(tile->icon().pixmap(48, 34));
        drag.setHotSpot({-10,-10});
        drag.exec(Qt::CopyAction);
        view->cancelPlacement();
    }
};
}

void MainWindow::openLibrary()
{
    if (library_) {
        library_->showNormal();
        library_->raise();
        library_->activateWindow();
        return;
    }
    auto* panel = library_ = new Library(this, viewport_);
    panel->setWindowTitle(tr("Biblioteca de assets"));
    panel->setObjectName("library");
    panel->setStyleSheet(R"(
        QWidget#library { background: #171c27; }
        QLineEdit, QComboBox, QListView, QPushButton {
            background: #242e40; border: 1px solid #414d60; padding: 6px; border-radius: 4px;
            selection-background-color: #365f96; selection-color: white;
        }
        QListWidget { background: #171c27; border: none; padding: 0; }
        QListWidget::item { background: #242e40; border: 1px solid #394458; border-radius: 6px; }
        QListWidget::item:hover, QPushButton:hover { background: #303d53; }
        QListWidget::item:selected, QPushButton:checked { background: #314c72; border-color: #76adff; }
        QLineEdit:focus, QComboBox:focus, QPushButton:focus { border-color: #90c2ff; }
        QDoubleSpinBox:disabled { color: #93a2ba; background: #222937; }
    )");
    auto* layout = new QVBoxLayout(panel);
    layout->setSpacing(9);
    auto* search = new QLineEdit;
    search->setPlaceholderText(tr("Buscar recurso…"));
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
    for (const auto& asset : assets()) {
        if (category->findText(asset.category) < 0) category->addItem(asset.category);
        auto* item = new QListWidgetItem(thumbnail(asset.mesh), asset.name, tiles);
        item->setSizeHint({132, 96});
    }
    layout->addWidget(category);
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
    auto configure = [=] {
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
            const auto& asset = assets()[i];
            const bool match = asset.name.contains(search->text().trimmed(), Qt::CaseInsensitive)
                && (!category->currentIndex() || category->currentText()==asset.category);
            tiles->setRowHidden(i, !match);
            count += match;
        }
        status->setText(count ? tr("Elegí o arrastrá un recurso") : tr("Sin resultados"));
    };
    connect(search, &QLineEdit::textChanged, panel, filter);
    connect(category, &QComboBox::currentIndexChanged, panel, filter);
    auto choose = [=](QListWidgetItem* item) {
        if (!item || item->isHidden()) return;
        viewport_->arm(&assets().at(tiles->row(item)));
        status->setText(item->text() + tr("   ·   Clic para colocar   ·   Esc para salir"));
    };
    connect(tiles, &QListWidget::itemClicked, panel, choose);
    connect(tiles, &QListWidget::itemActivated, panel, choose);
    connect(viewport_, &Viewport::placementEnded, panel, [=] {
        tiles->clearSelection();
        status->setText(tr("Elegí o arrastrá un recurso"));
    });
    panel->resize(324, 470);
    panel->move(mapToGlobal(QPoint(12, 84)));
    panel->show();
}
}
