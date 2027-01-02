#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "scene/SampleScene.h"
#include <QCheckBox>
#include <QSettings>
#include <QTemporaryDir>
#include <QDoubleSpinBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTest>
#include <QTimer>
#include <QTreeWidget>
#include <QUuid>
#include <iostream>
#include <stdexcept>

using namespace en;
namespace {
void check(bool ok, const char* message)
{
    if (!ok) throw std::runtime_error(message);
}

void hierarchy()
{
    Scene s("test", {{"a","A",{}, {}, {{1,2,3},{12,20,30},{2,2,2}}},
                     {"b","B",{}, sample::cube, {{3,1,2},{0,90,0}}},
                     {"c","C","b", {}, {{1,0,0}}}});
    auto moved = reparent(s,"b","a");
    check(moved.entity("b").parent == "a", "Agrupar bajo una vacía");
    auto restored = reparent(moved,"b",{});
    for (auto id : {"b","c"})
        for (int i=0; i<16; ++i)
            check(std::abs(s.worldMatrix(id)[i]-restored.worldMatrix(id)[i]) < .0001f, "Global");
    auto reject = [&](Uuid root, Uuid parent) {
        try { reparent(moved,root,parent); }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("Cambio inválido aceptado");
    };
    reject("b","b");
    reject("a","c");
    moved.setTransform("a", {{},{},{2,1,1}});
    moved.setTransform("b", {{},{0,0,45}});
    reject("b",{});
    check(moved.entity("b").parent == "a", "Rechazo atómico");
    Geometry g;
    check(g.mesh(sample::plane).count == 12 && !g.mesh({}).count, "Plano y vacía");
    Scene one("test", {{"p","P",{},sample::plane,{}}});
    QMatrix4x4 vp;
    vp.rotate(90,1,0,0);
    check(g.pick(one,vp,{}) == "p" && g.pick(one,vp,{},{"p"}).empty(), "Picking del plano");
}

void answer(QMessageBox::StandardButton button)
{
    QTimer::singleShot(0, [button] {
        auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if (dialog) dialog->button(button)->click();
    });
}

void editor()
{
    auto scene = sample::makeScene();
    MainWindow window(scene);
    window.show();
    check(QTest::qWaitForWindowExposed(&window), "Ventana");
    auto* tree = window.findChild<QTreeWidget*>();
    auto* view = window.findChild<Viewport*>();
    auto* search = window.findChild<QLineEdit*>("search");
    auto fields = window.findChildren<QDoubleSpinBox*>();
    fields.removeOne(window.findChild<QDoubleSpinBox*>("interval"));
    auto run = [&](QString label) {
        for (auto* action : window.findChildren<QAction*>())
            if (action->text() == label) { action->trigger(); return; }
        throw std::runtime_error(label.toStdString());
    };
    auto click = [&](int index, Qt::KeyboardModifiers mods = {}) {
        QTest::mouseClick(tree->viewport(), Qt::LeftButton, mods,
                          tree->visualItemRect(tree->topLevelItem(index)).center());
    };
    const auto first = scene.entities()[0].id, second = scene.entities()[1].id;
    const auto image = view->grabFramebuffer();
    click(1,Qt::ControlModifier);
    check(tree->selectedItems().size()==2 && fields[0]->text()=="—" &&
          image != view->grabFramebuffer(), "Ctrl, campos mixtos y contorno");
    fields[0]->setValue(4);
    check(scene.entity(first).local.position[0]==4 && scene.entity(second).local.position[0]==4 &&
          scene.entity(second).local.position[1]==.85f, "Edición múltiple");
    run("Deshacer");
    check(scene.entity(second).local.position[0]==-2.65f, "Deshacer múltiple");
    click(0);
    click(2,Qt::ShiftModifier);
    check(tree->selectedItems().size()==3, "Rango Shift");
    click(0);
    check(tree->selectedItems().size()==1 && tree->selectedItems().first()==tree->topLevelItem(0), "Clic simple tras rango");
    const auto visibleImage = view->grabFramebuffer();
    auto boxes = window.findChildren<QCheckBox*>();
    boxes[0]->click();
    check(view->grabFramebuffer()!=visibleImage && !boxes[0]->isChecked(), "Visibilidad");
    run("Deshacer");
    check(view->grabFramebuffer()==visibleImage, "Recuperar geometría");
    boxes[1]->click();
    run("Eliminar");
    check(!fields[0]->isEnabled() && scene.entities().size()==4, "Bloqueo");
    run("Deshacer");
    search->setText("SUPERIOR");
    check(tree->topLevelItem(0)->isHidden() && !tree->topLevelItem(2)->isHidden(), "Filtro");
    search->clear();
    click(2);
    const auto original = scene.entities()[2].id;
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if (dialog) { dialog->setTextValue("Padre"); dialog->accept(); }
    });
    run("Renombrar");
    check(scene.entity(original).name=="Padre", "Renombrar conserva UUID");
    run("Deshacer");
    check(scene.entity(original).name=="Pedestal", "Deshacer nombre");
    run("Rehacer");
    run("Duplicar con descendientes");
    const auto parent = scene.entities().at(4).id, child = scene.entities().at(5).id;
    check(parent!=original && scene.entity(child).parent==parent &&
          scene.entity(child).mesh==sample::cube, "Duplicar rama");
    run("Deshacer");
    check(scene.entities().size()==4, "Deshacer copia");
    run("Rehacer");
    check(scene.entity(child).parent==parent, "Rehacer conserva UUID");
    answer(QMessageBox::No);
    run("Eliminar");
    check(scene.entities().size()==6, "Cancelar eliminación");
    answer(QMessageBox::Yes);
    run("Eliminar");
    check(scene.entities().size()==4 && scene.entity(first).mesh==sample::cube, "Eliminar rama");
    run("Deshacer");
    check(scene.entity(child).parent==parent, "Restaurar rama");
    tree->setCurrentItem(tree->topLevelItem(3)->child(0));
    run("Mover a la raíz");
    check(scene.entity(child).parent.empty(), "Separar");
    run("Deshacer");
    check(scene.entity(child).parent==parent, "Deshacer cambio de padre");
    run("Rehacer");
    check(scene.entity(child).parent.empty(), "Rehacer cambio de padre");
    answer(QMessageBox::No);
    run("Nueva escena");
    check(scene.entities().size()==6, "Cancelar reemplazo");
    answer(QMessageBox::Yes);
    run("Nueva escena");
    check(scene.entities().empty() && !tree->topLevelItemCount(), "Escena vacía");
    run("Deshacer");
    check(scene.entities().empty(), "Historial nuevo");
    Ids ids;
    for (auto label : {"Entidad vacía","Cubo","Esfera","Cilindro","Plano","Cubo"}) {
        run(label);
        const auto id = scene.entities().back().id;
        check(ids.insert(id).second && !QUuid(QString::fromStdString(id)).isNull(), "UUID nuevo");
        run("Deshacer");
        run("Rehacer");
        check(scene.entities().back().id==id, "Rehacer creación");
    }
    answer(QMessageBox::Yes);
    run("Cargar escena de prueba");
    check(scene.entities().size()==4 && scene.entities()[0].id==first, "Restablecer muestra");
}
}

int main(int argc, char** argv)
{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc, argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    try { hierarchy(); editor(); }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
