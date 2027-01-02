#include "MainWindow.h"
#include "TexturePanel.h"
#include "scene/AppearanceGeometry.h"
#include "scene/Spatial.h"
#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QCheckBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QTreeWidget>
#include <QUuid>
#include <stdexcept>

namespace en {
namespace {
Uuid freshId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
}
}

// Instantáneas por valor para escenas pequeñas. Los buffers quedan en Viewport.
class MainWindow::StateCommand final : public QUndoCommand {
    MainWindow& window_;
    State before_, after_;
public:
    StateCommand(MainWindow& window, State next)
        : window_(window), before_(window.state()), after_(std::move(next)) {}
    void undo() override { window_.restore(before_); }
    void redo() override { window_.restore(after_); }
};

MainWindow::State MainWindow::state() const
{
    return {scene_, selection_, hidden_, locked_};
}

void MainWindow::push(State next)
{
    try{
        for(auto& e:next.scene.entities())if(e.building&&e.building->appearance){
            mapping::verify(*e.building->appearance,figures::evaluate(*mapping::domain(*e.building)));
        }
        refreshConstruction(next.scene);validate(next.scene);
    }catch(const std::exception& e){statusBar()->showMessage(e.what());return;}
    history_.push(new StateCommand(*this, std::move(next)));
}

void MainWindow::restore(const State& value)
{
    const QSignalBlocker block(search_);
    search_->clear();
    viewport_->resetSketch();
    if(viewport_->brush_==Viewport::Brush::EdgeRamp)viewport_->setBrush(Viewport::Brush::Select);
    if(scene_.id()!=value.scene.id()){
        viewport_->support_.clear();
        viewport_->start_={};viewport_->end_={2,{},{}};
        viewport_->setBrush(Viewport::Brush::Entity);
    }
    scene_ = value.scene;
    auto& levels=scene_.space.floors;
    if(std::none_of(levels.begin(),levels.end(),[&](auto& f){return f.id==viewport_->filterLevel;}))
        viewport_->filterLevel.clear();
    selection_ = value.selection;
    hidden_ = value.hidden;
    locked_ = value.locked;
    rebuild();
}

void MainWindow::replaceScene(bool demo)
{
    if (viewport_->dragging()) return;
    if(store_.project.readable){createScene(demo);return;}
    if (!history_.isClean() && QMessageBox::question(this, tr("Reemplazar escena"),
        tr("Hay cambios sin guardar. ¿Descartarlos y reemplazar la escena?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
    viewport_->cancelPlacement();
    history_.clear();
    auto next = demo ? sample::makeScene() : Scene(freshId(), {});
    Ids ids;
    if (demo) ids.insert(next.entities().front().id);
    restore({std::move(next), ids, {}, {}});
    setWindowTitle((demo ? tr("Escena de prueba") : tr("Nueva escena")) + " — Enlace Nocturno Editor");
    viewport_->resetCamera();
}

void MainWindow::filter()
{
    const bool rebuilding = tree_->signalsBlocked();
    const QSignalBlocker block(tree_);
    const auto query = search_->text().trimmed();
    Ids matches;
    const auto& items = scene_.entities();
    for (auto it = items.rbegin(); it != items.rend(); ++it) {
        auto* row = rows_.at(it->id);
        const bool show = matches.count(it->id) ||
            QString::fromStdString(it->name).contains(query, Qt::CaseInsensitive);
        row->setHidden(!show);
        if (!show) row->setSelected(false);
        else {
            matches.insert(it->parent);
            if (!query.isEmpty()) row->setExpanded(true);
        }
    }
    if (!rebuilding) sync();
}

bool MainWindow::editable() const
{
    for (const auto& id : selection_)
        if (locked_.count(id)) return false;
    return !selection_.empty();
}

void MainWindow::instantiate(const QString& name, const MeshRef& mesh, Vec3 position)
{
    if (viewport_->dragging()) return;
    auto next = state();
    auto items = scene_.entities();
    const auto id = freshId();
    items.push_back({id, name.toStdString(), {}, mesh, {position}});
    if(!mesh.resource.empty() && mesh.catalog!=sample::catalog)items.back().instance.id=freshId();
    if(viewport_->placing()&&mesh.catalog==sample::catalog&&!viewport_->imported(mesh)){
        using namespace figures;
        auto definition=std::make_shared<Definition>();
        if(mesh==sample::cube){definition->kind=Kind::Extruded;definition->base.shape=Shape::Square;}
        else if(mesh==sample::sphere){definition->kind=Kind::Ellipsoid;definition->base.shape=Shape::Circle;}
        else if(mesh==sample::cylinder){definition->kind=Kind::Extruded;definition->base.shape=Shape::Circle;}
        else if(!(mesh==sample::plane)){statusBar()->showMessage("No hay generador compatible");return;}
        auto& e=items.back();
        e.mesh=sample::cube;
        e.building.emplace().figure=definition;
        TexturePanel::get(this)->seed(e);
    }
    auto space=std::move(next.scene.space);
    next.scene = Scene(scene_.id(), std::move(items));
    next.scene.space=std::move(space);
    next.scene.shows=scene_.shows;
    next.selection = {id};
    push(std::move(next));
}

void MainWindow::entityActions(QMenu* file)
{
    file->addAction(tr("Nueva escena"), QKeySequence::New, this, [this] { replaceScene(false); });
    file->addAction(tr("Cargar escena de prueba"), this, [this] { replaceScene(true); });
    file->addSeparator();
    entities_ = menuBar()->addMenu(tr("&Entidad"));
    auto* create = entities_->addMenu(tr("Crear"));
    auto add = [this, create](QString name, MeshRef mesh) {
        create->addAction(name, this, [this, name, mesh] {
            instantiate(name, mesh, {});
        });
    };
    add(tr("Entidad vacía"), {});
    create->addAction("Cámara",this,[this]{addCamera(false);})->setObjectName("addCamera");
    create->addAction("Zona de cámara",this,[this]{zoneInspector(true);})->setObjectName("addZone");
    create->addAction("Ejemplo de tres cámaras",this,[this]{addCamera(true);})->setObjectName("cameraSet");
    for (const auto& asset : assets()) add(asset.name, asset.mesh);
    entities_->addAction(tr("Buscar por nombre"), QKeySequence::Find, this, [this] {
        search_->setFocus();
        search_->selectAll();
    });
    entities_->addSeparator();
    entities_->addAction(tr("Renombrar"), Qt::Key_F2, this, [this] { manage("rename"); });
    entities_->addAction(tr("Duplicar con descendientes"), QKeySequence("Ctrl+D"), this,
                         [this] { manage("duplicate"); });
    entities_->addAction(tr("Eliminar"), QKeySequence::Delete, this, [this] { manage("delete"); });
    entities_->addAction(tr("Mover a la raíz"), this, [this] { moveUnder({}); });
}

void MainWindow::manage(const QString& op)
{
    if (viewport_->dragging() || selection_.empty()) return;
    auto next = state();
    if (op == "visible" || op == "lock") {
        auto& flags = op == "visible" ? next.hidden : next.locked;
        const bool set = op == "visible" ? !visible_->isChecked() : lock_->isChecked();
        for (const auto& id : selection_) {
            if (set) flags.insert(id);
            else flags.erase(id);
        }
        push(std::move(next));
        return;
    }
    if (selected_.empty() || !editable()) {
        statusBar()->showMessage(tr("Elegí una sola entidad desbloqueada."), 4000);
        return;
    }
    auto items = scene_.entities();
    const auto branch = subtree(scene_, selected_);
    if (op == "rename") {
        const auto old = QString::fromStdString(scene_.entity(selected_).name);
        const auto name = QInputDialog::getText(this, tr("Renombrar"), tr("Nombre"),
                                                QLineEdit::Normal, old).trimmed();
        if (name.isEmpty() || name == old) return;
        for (auto& e : items)
            if (e.id == selected_) e.name = name.toStdString();
    } else if (op == "duplicate") {
        std::unordered_map<Uuid, Uuid> copies;
        for (auto e : scene_.entities()) {
            if (!branch.count(e.id)) continue;
            const auto id = freshId();
            copies.emplace(e.id, id);
            if (e.id == selected_) e.name += " (copia)";
            else e.parent = copies.at(e.parent);
            if (hidden_.count(e.id)) next.hidden.insert(id);
            if (locked_.count(e.id)) next.locked.insert(id);
            e.id = id;
            if(e.building)e.building->exclusion.clear();
            if(!e.instance.id.empty())e.instance.id=freshId();
            items.push_back(std::move(e));
        }
        for(size_t i=scene_.entities().size();i<items.size();++i)if(auto& camera=items[i].camera){
            camera->assigned={};
            if(auto& t=camera->tracking){
                if(copies.count(t->substitute))t->substitute=copies.at(t->substitute);
                for(auto& g:t->group)if(copies.count(g.id))g.id=copies.at(g.id);
            }
            if(copies.count(camera->target))camera->target=copies.at(camera->target);
        }
        for(auto v:scene_.space.supports)if(copies.count(v.anchor)){
            auto sourceId=v.id;v.id=freshId();copies[sourceId]=v.id;v.anchor=copies.at(v.anchor);
            // A copied wall starts decorative. Do not orphan its footprint on a copied floor.
            v.cuts.erase(std::remove_if(v.cuts.begin(),v.cuts.end(),[&](auto& c){
                if(c.hole)return false;
                for(auto& e:scene_.entities())if(e.building&&e.building->exclusion==c.id)return true;
                return false;
            }),v.cuts.end());
            for(auto& c:v.cuts)c.id=freshId();
            next.scene.space.supports.push_back(v);
        }
        for(auto& f:next.scene.space.floors){
            auto members=f.members;
            for(auto& id:members)if(copies.count(id))f.members.push_back(copies.at(id));
        }
        for(size_t i=scene_.entities().size();i<items.size();++i)remapFlow(items[i],copies);
        next.selection = {copies.at(selected_)};
    } else if (op == "delete") {
        for(auto& e:items)if(e.camera&&!branch.count(e.id)&&branch.count(e.camera->target)){
            statusBar()->showMessage("Reasigná primero el objetivo de "+QString::fromStdString(e.name),7000);return;
        }
        for (const auto& id : branch)
            if (locked_.count(id)) {
                statusBar()->showMessage(tr("Desbloqueá los descendientes antes de eliminar."), 5000);
                return;
            }
        if (branch.size() > 1 && QMessageBox::question(this, tr("Eliminar jerarquía"),
            tr("¿Eliminar la entidad y sus %1 descendientes?").arg(branch.size()-1),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        auto& space=next.scene.space;
        QStringList affected,choices{"Desvincular","Eliminar superficies y regiones"};
        for(auto& v:space.supports)if(branch.count(v.anchor))
            affected<<QString::fromStdString(v.name+" "+v.id)+" · regiones "+QString::number(v.cuts.size());
        for(auto& f:space.floors)for(auto& member:f.members)if(branch.count(member))
            affected<<"Se quita la pertenencia de "+QString::fromStdString(member+" a "+f.name)+" (se conserva el nivel)";
        if(!affected.empty()){
            for(auto& e:items)if(!branch.count(e.id))choices<<"Asociar a "+QString::fromStdString(e.id);
            auto choice=QInputDialog::getItem(this,"Resolver dependencias",affected.join("\n"),choices,0,false);
            if(choice.isEmpty())return;
            auto& list=space.supports;
            if(choice==choices[1])list.erase(std::remove_if(list.begin(),list.end(),
                [&](auto& v){return branch.count(v.anchor);}),list.end());
            else try{
                for(auto& v:list)if(branch.count(v.anchor))
                    v=attached(scene_,v,choice==choices[0]?Uuid{}:choice.right(36).toStdString());
            }catch(const std::exception& e){QMessageBox::warning(this,"Asociación",e.what());return;}
        }
        for(auto& f:space.floors)f.members.erase(std::remove_if(f.members.begin(),f.members.end(),
            [&](auto& id){return branch.count(id);}),f.members.end());
        for(auto& e:items)if(branch.count(e.id)&&e.building&&!e.building->exclusion.empty())
            for(auto& s:space.supports)
                s.cuts.erase(std::remove_if(s.cuts.begin(),s.cuts.end(),[&](auto& c){
                    return c.id==e.building->exclusion&&!c.hole;
                }),s.cuts.end());
        items.erase(std::remove_if(items.begin(), items.end(),
            [&](const Entity& item) { return branch.count(item.id); }), items.end());
        for (const auto& id : branch) next.hidden.erase(id);
        next.selection.clear();
    }
    auto space=std::move(next.scene.space);
    next.scene = Scene(scene_.id(), std::move(items));
    next.scene.space=std::move(space);
    next.scene.shows=scene_.shows;
    push(std::move(next));
}

void MainWindow::moveUnder(const Uuid& parent)
{
    if (viewport_->dragging() || selected_.empty()) return;
    if (!editable() || locked_.count(parent) || locked_.count(scene_.entity(selected_).parent)) {
        statusBar()->showMessage(tr("El bloqueo impide cambiar la jerarquía."), 5000);
        return;
    }
    if (parent == scene_.entity(selected_).parent) return;
    try {
        auto next = state();
        next.scene = reparent(scene_, selected_, parent);
        push(std::move(next));
    } catch (const std::invalid_argument& error) {
        QMessageBox::warning(this, tr("No se pudo cambiar el padre"), QString::fromUtf8(error.what()));
    }
}
}
