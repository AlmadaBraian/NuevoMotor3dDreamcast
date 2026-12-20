#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMimeData>
#include <QPushButton>
#include <QTest>
#include <QTreeWidget>
#include <QUuid>
#include <iostream>

using namespace en;
namespace {
void check(bool ok, const char* what)
{
    if (!ok) throw std::runtime_error(what);
}

void capture(QWidget* widget, QString name)
{
    if (!qEnvironmentVariableIsSet("EN_CAPTURE")) return;
    QTest::qWait(200);
    auto* view = qobject_cast<Viewport*>(widget);
    check((view ? view->grabFramebuffer() : widget->grab().toImage()).save(qEnvironmentVariable("EN_CAPTURE") + "/" + name + ".png"), "PNG");
}

void run()
{
    auto scene = sample::makeScene();
    MainWindow window(scene);
    window.resize(1280,760);
    window.show();
    check(QTest::qWaitForWindowExposed(&window), "Editor");
    auto* view = window.findChild<Viewport*>();
    auto* tree = window.findChild<QTreeWidget*>();
    auto action = [&](QString name) {
        for (auto* a : window.findChildren<QAction*>())
            if (a->text()==name) return a;
        throw std::runtime_error(name.toStdString());
    };
    action("Biblioteca")->trigger();
    auto* panel = window.findChild<QWidget*>("library");
    check(panel && QTest::qWaitForWindowExposed(panel) && panel->isWindow()
          && !panel->isModal() && window.isVisible(), "Biblioteca no modal");
    auto* tiles = panel->findChild<QListWidget*>();
    auto combos = panel->findChildren<QComboBox*>();
    auto values = panel->findChildren<QDoubleSpinBox*>();
    auto* search = panel->findChild<QLineEdit*>();
    auto choose = [&](int i) {
        QTest::mouseClick(tiles->viewport(), Qt::LeftButton, {},
                          tiles->visualItemRect(tiles->item(i)).center());
        check(view->placing(), "Activar colocación");
    };
    auto hover = [&](QPoint point) {
        QMouseEvent move(QEvent::MouseMove,point,view->mapToGlobal(point),Qt::NoButton,Qt::NoButton,{});
        QApplication::sendEvent(view,&move);
    };
    auto click = [&](QPoint p) { QTest::mouseClick(view,Qt::LeftButton,{},p); };
    const auto center = view->rect().center();
    check(tiles->count()==4, "Primitivas");
    combos[0]->setCurrentIndex(2);
    check(tiles->isRowHidden(0) && !tiles->isRowHidden(3), "Categorías");
    combos[0]->setCurrentIndex(0);
    search->setText("FER");
    check(tiles->isRowHidden(0) && !tiles->isRowHidden(1), "Búsqueda");
    search->clear();
    QTest::qWait(80);
    choose(1);
    capture(panel, "biblioteca");
    const auto cursor = center + QPoint(125,90);
    const auto beforePreview = view->grabFramebuffer();
    hover(cursor);
    check(view->grabFramebuffer()!=beforePreview,"Previsualización visible");
    capture(view, "libre");
    check(!action("Deshacer")->isEnabled() && scene.entities().size()==4,"Vista previa");
    panel->activateWindow();
    QTest::qWait(100);
    QTest::keyClick(tiles,Qt::Key_Escape);
    check(!view->placing() && scene.entities().size()==4 && !action("Deshacer")->isEnabled(),"Esc");
    values[0]->setValue(.35);
    choose(1);
    click(cursor);
    const auto first = scene.entities().back();
    check(!view->placing() && first.mesh==sample::sphere && first.parent.empty()
          && !QUuid(QString::fromStdString(first.id)).isNull() && first.local.position[1]==.35f
          && std::abs(first.local.position[0]-std::round(first.local.position[0]))>.001f,"Libre");
    check(tree->topLevelItemCount()==4 && tree->selectedItems().size()==1
          && window.findChild<QLabel*>("name")->text()=="Esfera","Jerarquía e inspector");
    action("Deshacer")->trigger();
    check(scene.entities().size()==4 && tree->topLevelItemCount()==3,"Deshacer");
    action("Rehacer")->trigger();
    check(scene.entities().back().id==first.id,"Rehacer");
    combos[1]->setCurrentIndex(1);
    values[1]->setValue(.5);
    for (auto* button : panel->findChildren<QPushButton*>())
        if (button->text()=="Continua") button->click();
    choose(1);
    for (int x : {-100, 55}) {
        const QPoint pos = center + QPoint(x,125);
        hover(pos);
        if (x==55) capture(view,"cuadricula");
        click(pos);
        const auto& e = scene.entities().back();
        check(e.mesh==first.mesh && e.id!=first.id && view->placing()
              && std::fmod(e.local.position[0],.5f)==0 && std::fmod(e.local.position[2],.5f)==0
              && e.local.position[1]==.35f,"Continua y ajuste");
    }
    check(scene.entities().size()==7 && scene.entity(first.id).local.position==first.local.position
          && scene.entities()[5].local.position!=scene.entities()[6].local.position,"Instancias");
    view->cancelPlacement();
    auto fields = window.findChildren<QDoubleSpinBox*>();
    fields.removeOne(window.findChild<QDoubleSpinBox*>("interval"));
    const auto secondPosition = scene.entities()[5].local.position;
    fields.first()->setValue(4.25);
    check(scene.entities().back().local.position[0]==4.25f &&
          scene.entities()[5].local.position==secondPosition,"Edición independiente");
    action("Deshacer")->trigger();
    combos[1]->setCurrentIndex(2);
    view->setView(View::Top);
    choose(2);
    hover(QPoint(15,15));
    capture(view,"invalida");
    click({15,15});
    check(scene.entities().size()==7,"Sin superficie");
    hover(center);
    capture(view,"superficie");
    click(center);
    check(std::abs(scene.entities().back().local.position[1]-1.5f)<.001f,"Cara superior");
    view->cancelPlacement();
    QMimeData data;
    data.setData(assetMime,assets()[3].key());
#if QT_VERSION >= QT_VERSION_CHECK(6, 12, 0)
    const QPointF start(center), end(cursor);
#else
    const QPoint start(center), end(cursor);
#endif
    auto drop = [&](bool valid) {
        QDragEnterEvent enter(start,Qt::CopyAction,&data,Qt::LeftButton,{});
        QApplication::sendEvent(view,&enter);
        check(enter.isAccepted()==valid,"Catálogo de origen");
        if (!valid) return;
        QDragMoveEvent move(end,Qt::CopyAction,&data,Qt::LeftButton,{});
        QApplication::sendEvent(view,&move);
        QDropEvent event(cursor,Qt::CopyAction,&data,Qt::LeftButton,{});
        QApplication::sendEvent(view,&event);
        check(event.isAccepted() && !view->placing(),"Soltar");
    };
    QDragEnterEvent invalid(start,Qt::CopyAction,&data,Qt::LeftButton,{});
    QApplication::sendEvent(view,&invalid);
    QDropEvent miss(QPointF(15,15),Qt::CopyAction,&data,Qt::LeftButton,{});
    QApplication::sendEvent(view,&miss);
    check(!miss.isAccepted() && scene.entities().size()==8 && !view->placing(),"Soltar sin superficie");
    combos[1]->setCurrentIndex(0);
    drop(true);
    check(scene.entities().size()==9 && scene.entities().back().mesh==sample::plane,"Plano");
    data.setData(assetMime,"otro/"+QByteArray::fromStdString(sample::plane.resource));
    drop(false);
    Scene platforms("s", {{"low","A",{},sample::plane,{{0,1,0}}},
                          {"high","B",{},sample::plane,{{0,3,0}}}});
    EditorCamera camera;
    camera.setMode(View::Top);
    const auto vp = camera.projection(1)*camera.view();
    QVector3D p;
    Geometry g;
    check(g.pick(platforms,vp,{}, {},&p)=="high" && std::abs(p.y()-3)<.001f,"Plataforma alta");
    check(g.pick(platforms,vp,{}, {"high"},&p)=="low" && std::abs(p.y()-1)<.001f,"Plataforma baja");
}
}

int main(int argc,char** argv)
{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    app.setStyleSheet(applicationStyle);
    try { run(); }
    catch (const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
