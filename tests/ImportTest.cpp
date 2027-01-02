#include "editor/MainWindow.h"
#include "editor/Style.h"
#include "editor/Viewport.h"
#include "import/Gltf.h"
#include "scene/SampleScene.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QMimeData>
#include <QPushButton>
#include <QTest>
#include <QTemporaryDir>
#include <QSettings>
#include <QTimer>
#include <QTreeWidget>
#include <iostream>
#include <set>

using namespace en;
namespace {
QString path(QString name) { return QString(MODELS_DIR)+"/"+name; }

void check(bool ok, const char* what)
{
    if (!ok) throw std::runtime_error(what);
}

void reader()
{
    std::set<Uuid> ids;
    for (auto name : {"Faro.gltf","Faro.glb","FaroDatos.gltf"}) {
        const auto m = readGltf(path(name),sample::catalog);
        check(ids.insert(m.ref.resource).second && m.ref.catalog==sample::catalog,"Recurso");
        check(m.meshes.size()==6 && m.meshes.back().primitives.size()==2,"Mallas");
        check(m.images.size()==1 && m.images[0].rgba.size()==64*64*4 && m.images[0].rgba[0]==19,"PNG");
        check(m.nodes.size()==13 && m.nodes.back().parent==4 && m.nodes[9].mesh==m.nodes[10].mesh,"Jerarquía");
        check(m.materials.at(4).alpha==Alpha::Blend && m.materials[1].image==0,"Materiales");
        auto verify = [&](const PartId& id) {
            check(id.parent==m.ref.resource && ids.insert(id.local).second,"Identidad compuesta");
        };
        for (auto& mesh : m.meshes) verify(mesh.id);
        for (auto& im : m.images) verify(im.id);
        for (auto& mat : m.materials) verify(mat.id);
        Geometry g;
        g.append(std::make_shared<StaticModel>(m));
        check(std::abs(g.models[0].center.y()-1.85f)<.001f,"Transformación anidada");
        Scene test("test",{{"id","Faro",{},m.ref,{}}});
        EditorCamera camera;
        camera.setMode(View::Top);
        QVector3D point;
        check(g.pick(test,camera.projection(1)*camera.view(),{.01,.01},{},&point)=="id" &&
              point.y()>3.5,"Picking de tejado");
    }
    check(readGltf(path("Cubo.gltf"),sample::catalog).meshes[0].primitives[0].indices.size()==36,"Cubo");
    auto extras = readGltf(path("Extras.gltf"),sample::catalog);
    check(!extras.warnings.empty() && extras.ref.resource!="11111111-1111-4111-8111-111111111111",
          "Extras sin autoridad");
    auto mask = std::make_shared<StaticModel>(readGltf(path("Mascara.gltf"),sample::catalog));
    Geometry g;
    g.append(mask);
    Scene masked("test",{{"box","Mask",{},mask->ref,{}}});
    check(g.pick(masked,QMatrix4x4(),{}).empty(),"Recorte alfa en la selección");
    for (auto name : {"Animacion","Esqueleto","Morph","Extension","Referencia","SinBuffer","SinTextura","Invalido"}) {
        try { readGltf(path(QString(name)+".gltf"),sample::catalog); }
        catch (const std::exception& e) {
            std::cout << name << " -> " << e.what() << std::endl;
            continue;
        }
        throw std::runtime_error(name);
    }
}

void editor()
{
    Scene scene("test",{});
    MainWindow window(scene);
    window.resize(1350,820);
    window.show();
    check(QTest::qWaitForWindowExposed(&window),"Editor");
    auto* view = window.findChild<Viewport*>();
    auto action = [&](QString label) {
        for (auto* a : window.findChildren<QAction*>()) {
            if (a->text()==label) { a->trigger(); return; }
        }
        throw std::runtime_error(label.toStdString());
    };
    action("Biblioteca");
    auto* panel = window.findChild<QWidget*>("library");
    check(panel && QTest::qWaitForWindowExposed(panel),"Biblioteca");
    auto* tiles = panel->findChild<QListWidget*>();
    auto* button = panel->findChild<QPushButton*>("importModel");
    auto load = [&](QString name) {
        // Observe readiness in the nested event loop. Submit each file exactly once.
        QTimer ready;
        QObject::connect(&ready,&QTimer::timeout,[&] {
            auto* dialog = qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
            if (!dialog || !dialog->isVisible()) return;
            auto* field=dialog->findChild<QLineEdit*>("fileNameEdit");
            if (!field || !field->isVisible()) return;
            ready.stop();
            dialog->setDirectory(MODELS_DIR);
            field->setText(name);
            std::cout << dialog->selectedFiles().join(",").toStdString() << std::endl;
            static_cast<QDialog*>(dialog)->accept();
        });
        QTimer closeError;
        QObject::connect(&closeError,&QTimer::timeout,[] {
            if (auto* box = qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) {
                std::cout << box->text().toStdString() << std::endl;
                box->reject();
            }
        });
        closeError.start(100);
        ready.start(20);
        button->click();
        check(!ready.isActive(),"Diálogo de importación sin confirmar");
    };
    load("SinTextura.gltf");
    check(tiles->count()==4 && view->catalog().size()==4 && scene.entities().empty(),"Publicación parcial");
    load("Faro.glb");
    check(tiles->count()==5 && view->placing() && scene.entities().empty(),"Importar GLB");
    const auto ref = view->catalog().back().mesh;
    auto* search = panel->findChild<QLineEdit*>();
    search->setText("FAR");
    check(!tiles->isRowHidden(4) && tiles->isRowHidden(0),"Filtro");
    search->clear();
    auto choose = [&] {
        tiles->scrollToItem(tiles->item(4));
        QTest::qWait(80);
        QTest::mouseClick(tiles->viewport(),Qt::LeftButton,{},tiles->visualItemRect(tiles->item(4)).center());
        check(view->placing(),"Elegir modelo");
    };
    auto capture = [&](QString name) {
        if (!qEnvironmentVariableIsSet("EN_CAPTURE")) return;
        QTest::qWait(60);
        const auto dir = qEnvironmentVariable("EN_CAPTURE")+"/";
        check(view->grabFramebuffer().save(dir+name+".png"),"Captura");
        check(panel->grab().save(dir+"biblioteca.png"),"Biblioteca PNG");
    };
    auto click = [&](QPoint p) { QTest::mouseClick(view,Qt::LeftButton,{},p); };
    choose();
    const auto center = view->rect().center();
    const auto left = center+QPoint(-165,68);
    QMouseEvent move(QEvent::MouseMove,left,view->mapToGlobal(left),Qt::NoButton,Qt::NoButton,{});
    QApplication::sendEvent(view,&move);
    capture("previa");
    click(left);
    check(scene.entities().size()==1 && !view->placing(),"Individual");
    const auto first = scene.entities()[0];
    check(first.mesh==ref && first.parent.empty(),"Referencia");
    auto* position = panel->findChildren<QComboBox*>()[1];
    position->setCurrentIndex(1);
    for (auto* b : panel->findChildren<QPushButton*>()) if (b->text()=="Continua") b->click();
    choose();
    click(center+QPoint(160,70));
    click(center+QPoint(0,-52));
    check(view->placing() && scene.entities().size()==3,"Continua");
    view->cancelPlacement();
    check(scene.entities()[1].mesh==ref && scene.entities()[1].id!=first.id &&
          scene.entities()[1].local.position!=first.local.position,"Instancias");
    auto fields = window.findChildren<QDoubleSpinBox*>();
    fields.removeOne(window.findChild<QDoubleSpinBox*>("interval"));
    fields[6]->setValue(.7);
    check(scene.entities()[2].local.scale[0]==.7f && scene.entity(first.id).local.scale[0]==1,"Inspector");
    check(window.findChild<QTreeWidget*>()->topLevelItemCount()==3,"Jerarquía");
    action("Deshacer");
    action("Deshacer");
    check(scene.entities().size()==2,"Deshacer");
    action("Rehacer");
    check(scene.entities().size()==3,"Rehacer");
    capture("instancias");
    view->frameSelection();
    capture("encuadre");
    int requests=0;
    bool emptyHit=false;
    auto connection=QObject::connect(view,&Viewport::selectionRequested,[&](const Uuid& id){
        ++requests;emptyHit=id.empty();
    });
    click({12,12});
    QObject::disconnect(connection);
    check(requests==1,"Clic de deselección no recibido exactamente una vez");
    check(emptyHit,"El punto de deselección coincide con una entidad");
    check(window.findChild<QTreeWidget*>()->selectedItems().empty(),"Deselección");
    click(center);
    check(window.findChild<QTreeWidget*>()->selectedItems().size()==1,"Selección de instancia");
    view->setView(View::Top);
    position->setCurrentIndex(2);
    QMimeData data;
    data.setData(assetMime,view->catalog().back().key());
#if QT_VERSION >= QT_VERSION_CHECK(6,12,0)
    QDragEnterEvent enter(QPointF(center),Qt::CopyAction,&data,Qt::LeftButton,{});
#else
    QDragEnterEvent enter(center,Qt::CopyAction,&data,Qt::LeftButton,{});
#endif
    QApplication::sendEvent(view,&enter);
    QDropEvent drop(center,Qt::CopyAction,&data,Qt::LeftButton,{});
    QApplication::sendEvent(view,&drop);
    check(drop.isAccepted() && scene.entities().size()==4 && scene.entities().back().local.position[1]>3.5f,
          "Soltar sobre modelo");
    load("Faro.gltf");
    check(tiles->count()==6 && !(view->catalog().back().mesh==ref),"Repetición independiente");
}
}

int main(int argc,char** argv)
{
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;check(isolated.isValid(),"Preferencias temporales");
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);
    try { reader(); editor(); }
    catch (const std::exception& e) { std::cerr << e.what() << std::endl; return 1; }
}
