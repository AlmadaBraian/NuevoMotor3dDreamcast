#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include "scene/Figures.h"
#include "store/Store.h"
#include <QDockWidget>
#include <QToolButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QSettings>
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
    check(!view->placing() && first.mesh==sample::cube && first.building&&first.building->figure&&
          first.building->figure->kind==figures::Kind::Ellipsoid&&first.building->figure->base.shape==figures::Shape::Circle&&first.parent.empty()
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
        check(e.mesh==first.mesh && e.building&&e.building->figure&&e.building->figure->kind==figures::Kind::Ellipsoid&&e.id!=first.id && view->placing()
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
    auto cylinder=scene.entities().back().building->figure;
    check(cylinder&&cylinder->kind==figures::Kind::Extruded&&cylinder->base.shape==figures::Shape::Circle,"Cilindro nativo");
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
    check(scene.entities().size()==9 && scene.entities().back().mesh==sample::cube&&
          scene.entities().back().building->figure->kind==figures::Kind::Flat&&
          scene.entities().back().building->figure->base.shape==figures::Shape::Rectangle,"Plano nativo");
    check(figures::evaluate(*scene.entities().back().building->figure).faces.size()==1,"Perfil editable");
    data.setData(assetMime,"otro/"+QByteArray::fromStdString(sample::plane.resource));
    drop(false);
    choose(0);click(cursor);view->cancelPlacement();
    auto cube=scene.entities().back().building->figure;
    check(cube&&cube->kind==figures::Kind::Extruded&&cube->base.shape==figures::Shape::Square&&
        figures::evaluate(*cube).faces.size()==6,"Cubo nativo");
    // Keep the exact four definitions emitted by the library, arranged for inspection.
    QTemporaryDir example;check(example.isValid(),"Carpeta de prueba");
    auto folder=qEnvironmentVariable("EN_NATIVE_EXAMPLE",example.path()+"/Figuras");
    Store::create(folder,"Figuras nativas");
    std::vector<Entity> examples;
    for(int i:{9,4,7,8}){
        auto item=scene.entities().at(i);
        item.local.position={float(examples.size())*1.8f-2.7f,i==4?.5f:0.f,0};
        examples.push_back(item);
    }
    auto sceneId=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
    {
        Store storage;storage.open(folder);
        storage.saveScene({storage.project.id,"Desde la biblioteca",Scene(sceneId,examples),{},{},5});
    }
    Store reopened;reopened.open(folder,true);
    for(auto& item:examples){
        auto& saved=reopened.document(sceneId).scene.entity(item.id);
        check(saved.mesh==sample::cube&&saved.building&&saved.building->figure&&
            saved.building->figure->kind==item.building->figure->kind&&
            saved.building->figure->base.shape==item.building->figure->base.shape&&
            figures::evaluate(*saved.building->figure).vertices==figures::evaluate(*item.building->figure).vertices,
            "Guardado y reapertura de figuras nativas");
    }
    auto construction=combos[0]->findData("construction");
    check(construction>0,"Categoría de construcción");
    combos[0]->setCurrentIndex(construction);QTest::qWait(80);
    check(!tiles->isVisible(),"Herramientas separadas de recursos");
    capture(panel,"Construccion");
    for(QString key:{"buildFloor","buildWall","buildRamp","buildEdgeRamp"}){
        auto tile=panel->findChild<QToolButton*>("shortcut_"+key);
        auto original=window.findChild<QAction*>(key);
        check(tile&&tile->isVisible()&&original&&tile->defaultAction()==original&&!tile->icon().isNull(),"Acceso visual a la acción existente");
        QSignalSpy invoked(original,&QAction::triggered);
        tile->click();
        check(invoked.count()==1&&!view->placing()&&!tile->icon().isNull(),"Activación única de la herramienta");
    }
    action("Entidades")->trigger();
    search->setText("suelo");
    check(panel->findChild<QToolButton*>("shortcut_buildFloor")->isVisible()&&
          !panel->findChild<QToolButton*>("shortcut_buildWall")->isVisible(),"Buscar suelo");
    search->setText("RAMPA");
    check(panel->findChild<QToolButton*>("shortcut_buildRamp")->isVisible()&&
          panel->findChild<QToolButton*>("shortcut_buildEdgeRamp")->isVisible(),"Buscar rampas");
    search->clear();
    combos[0]->setCurrentIndex(0);
    auto dock=window.findChild<QDockWidget*>("library");
    auto textures=window.findChild<QDockWidget*>("texturePanel");
    check(dock&&textures,"Paneles");
    dock->setFloating(false);
    window.addDockWidget(Qt::RightDockWidgetArea,dock);
    textures->show();window.tabifyDockWidget(textures,dock);dock->raise();
    QTest::qWait(250);check(window.tabifiedDockWidgets(dock).contains(textures),"Pestañas");
    capture(&window,"Bibliotecas");
    window.close();
    MainWindow again(scene);again.show();check(QTest::qWaitForWindowExposed(&again),"Reinicio");
    auto restored=again.findChild<QDockWidget*>("library");
    check(restored&&!restored->isFloating()&&again.tabifiedDockWidgets(restored).contains(
        again.findChild<QDockWidget*>("texturePanel")),"Disposición persistente");
    restored->setFloating(true);restored->move(50000,50000);again.close();
    MainWindow moved(scene);moved.show();QTest::qWait(150);
    auto recovered=moved.findChild<QDockWidget*>("library");
    check(recovered&&QGuiApplication::screenAt(recovered->frameGeometry().center()),"Recuperar panel flotante");
    moved.findChild<QAction*>("resetLibraries")->trigger();
    check(recovered->isHidden()&&recovered->isFloating()&&moved.findChild<QDockWidget*>("texturePanel")->isHidden(),"Restablecer bibliotecas");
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
    QTemporaryDir temp;check(temp.isValid(),"Preferencias aisladas");
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    app.setStyleSheet(applicationStyle);
    try { run(); }
    catch (const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
