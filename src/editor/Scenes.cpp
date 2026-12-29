#include "MainWindow.h"
#include "Viewport.h"
#include <QtWidgets>
#include <cmath>

namespace en {
namespace {
QString text(const std::string& s){return QString::fromStdString(s);}
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
QSettings settings(){return QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Scenes6D");}
QString title(QWidget* parent,QString action,QString previous={}){
    return QInputDialog::getText(parent,action,"Nombre de la escena",QLineEdit::Normal,previous).trimmed();
}
}
QString MainWindow::problem(const Entity& e) const{
    if(!store_.project.readable)return {};
    auto diagnostic=store_.issue(e);
    if(!diagnostic.isEmpty() || e.mesh.resource.empty())return diagnostic;
    for(auto& a:viewport_->catalog())if(a.mesh==e.mesh)return {};
    return "Vista no disponible";
}

void MainWindow::rememberView(){
    if(!store_.project.readable)return;
    auto prefs=settings();
    prefs.setValue("window",saveGeometry());
    prefs.beginGroup(text(store_.project.id));
    prefs.setValue("last",sceneName_.isEmpty()?QString():text(scene_.id()));
    if(sceneName_.isEmpty())return;
    prefs.beginGroup(text(scene_.id()));
    QStringList selection;
    for(auto& key:selection_)selection<<text(key);
    prefs.setValue("selection",selection);
    auto camera=viewport_->camera();
    QVariantList values;
    for(auto n:camera.values())values<<double(n);
    prefs.setValue("camera",values);
    prefs.setValue("view",int(camera.mode()));
    for(auto key:{"grid","axes","snap"})prefs.setValue(key,findChild<QAction*>(key)->isChecked());
    prefs.setValue("interval",findChild<QDoubleSpinBox*>("interval")->value());
}
void MainWindow::restoreView(){
    viewport_->resetCamera();
    auto prefs=settings();
    prefs.beginGroup(text(store_.project.id)+"/"+text(scene_.id()));
    for(auto key:{"grid","axes","snap"})
        findChild<QAction*>(key)->setChecked(prefs.value(key,QString(key)!="snap").toBool());
    findChild<QDoubleSpinBox*>("interval")->setValue(prefs.value("interval",1).toDouble());
    EditorCamera camera;
    QList<float> values;
    for(auto n:prefs.value("camera").toList())if(std::isfinite(n.toFloat()))values<<n.toFloat();
    camera.restore(values);
    camera.setMode(View(qBound(0,prefs.value("view",0).toInt(),3)));
    viewport_->restoreCamera(camera);
}
void MainWindow::activateScene(Uuid key){
    viewport_->filterLevel.clear();
    viewport_->cancelPlacement();
    history_.clear();
    sceneName_.clear();
    if(key.empty()){
        restore({Scene(fresh(),{}),{},{},{}});
        statusBar()->showMessage(store_.project.readable?"Proyecto abierto · Sin escena guardada activa.":"Sin proyecto");
    }else{
        auto& d=store_.document(key);
        sceneName_=text(d.name);
        Ids selection;
        auto selected=settings().value(text(d.project)+"/"+text(key)+"/selection").toStringList();
        int missing=0;
        for(auto& e:d.scene.entities()){
            if(selected.contains(text(e.id)))selection.insert(e.id);
            if(!problem(e).isEmpty())++missing;
        }
        restore({d.scene,selection,d.hidden,d.locked});
        statusBar()->showMessage("Escena abierta · "+sceneName_+
            (missing?QString(" · %1 referencias sin resolver (marcadores rosa)").arg(missing):QString()));
    }
    restoreView();
    refreshSceneStatus();
}
void MainWindow::refreshSceneStatus(){
    const bool project=store_.project.readable;
    const bool dirty=!history_.isClean();
    const bool reader=project&&!store_.manifest.state.writable;
    auto state=dirty?"Sin guardar":sceneName_.isEmpty()?"Solo en memoria":"Guardada";
    count_->setText(QString("%1 entidades   ·   %2   ").arg(scene_.entities().size()).arg(state));
    if(project){
        setWindowTitle(text(store_.project.name)+"  /  "+(sceneName_.isEmpty()?"Borrador":sceneName_)+
            (dirty?" *":"")+(reader?"  ·  Solo lectura":"")+"  —  Enlace Nocturno");
    }else setWindowTitle(QString("Enlace Nocturno · Sin proyecto")+(dirty?" *":""));
    auto* context=findChild<QLabel*>("sceneContext");
    auto label=project?text(store_.project.name)+"   /   "+(sceneName_.isEmpty()?"Borrador":sceneName_)+
        (dirty?" *":"")+(reader?" · Solo lectura":""):QString();
    context->setToolTip(label);
    context->setText(context->fontMetrics().elidedText(label,Qt::ElideMiddle,345));
    if(!scenes_)return;
    auto* tree=scenes_->findChild<QTreeWidget*>();
    auto selected=tree->currentItem()?tree->currentItem()->text(3):QString();
    tree->clear();
    for(auto& d:store_.project.scenes){
        bool active=d.scene.id()==scene_.id();
        auto* row=new QTreeWidgetItem(tree,{text(d.name),active?"Activa":"",active?state:"Guardada",
                                           text(d.scene.id()),QString::number(d.scene.entities().size()),QString("v%1").arg(d.version)});
        if(active)row->setForeground(1,QColor("#80dfc8"));
        if(selected==row->text(3)||(selected.isEmpty()&&active))tree->setCurrentItem(row);
    }
    scenes_->findChild<QLabel*>("sceneHeading")->setText(text(store_.project.name)+
        (reader?"   ·   Solo lectura":"   ·   "+QString::number(store_.project.scenes.size())+" escenas"));
    for(auto* b:scenes_->findChildren<QPushButton*>())if(b->property("writes").toBool())b->setEnabled(!reader);
}
bool MainWindow::saveActive(){
    if(viewport_->dragging())return false;
    if(!store_.manifest.state.writable){
        statusBar()->showMessage(store_.project.readable?"Proyecto de solo lectura.":"Primero abrí un proyecto.");
        return false;
    }
    if(!sceneName_.isEmpty() && history_.isClean()){
        statusBar()->showMessage("No hay cambios pendientes.");
        return true;
    }
    auto name=sceneName_.isEmpty()?title(this,"Guardar escena"):sceneName_;
    if(name.isEmpty())return false;
    try{
        int version=sceneName_.isEmpty()?2:store_.document(scene_.id()).version;
        bool hasCamera=!scene_.shows.empty()||std::any_of(scene_.entities().begin(),scene_.entities().end(),[](auto& e){return bool(e.camera)||bool(e.zone);});
        int required=hasCamera?3:(!scene_.space.empty()?2:1);
        bool upgrade=version<required&&!sceneName_.isEmpty();
        if(upgrade&&QMessageBox::question(this,required==3?"Actualizar a v3":"Actualizar a v2",
            required==3?"Las cámaras requieren v3. ¿Respaldar y actualizar solo esta escena manteniendo la herencia táctica?":
            "El contenido espacial requiere v2. ¿Respaldar y actualizar solo esta escena?",
            QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return false;
        store_.saveScene({store_.project.id,name.toStdString(),scene_,hidden_,locked_,std::max(required,version)},upgrade);
        sceneName_=name;
        history_.setClean();
        refreshSceneStatus();
        statusBar()->showMessage("Escena guardada correctamente · "+name);
        return true;
    }catch(const std::exception& e){
        refreshSceneStatus();
        statusBar()->showMessage("No se pudo guardar la escena. "+QString::fromUtf8(e.what()));
        return false;
    }
}
bool MainWindow::leaveScene(){
    if(viewport_->dragging())return false;
    if(history_.isClean())return true;
    if(!store_.project.readable)return QMessageBox::question(this,"Cambiar proyecto",
        "La escena temporal no pertenece a un proyecto. ¿Descartar sus cambios?",
        QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes;
    QMessageBox box(QMessageBox::Question,"Cambios sin guardar","¿Guardar los cambios de la escena?",
        QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel,this);
    box.button(QMessageBox::Save)->setText("Guardar");
    box.button(QMessageBox::Discard)->setText("Descartar");
    box.button(QMessageBox::Cancel)->setText("Cancelar");
    box.setDefaultButton(QMessageBox::Cancel);
    int answer=box.exec();
    return answer==QMessageBox::Discard || (answer==QMessageBox::Save && saveActive());
}
void MainWindow::createScene(bool demo){
    if(!store_.manifest.state.writable){statusBar()->showMessage("Proyecto de solo lectura.");return;}
    auto name=title(this,"Nueva escena",demo?"Demostración":"");
    if(name.isEmpty()||!leaveScene())return;
    try{
        auto items=demo?sample::makeScene().entities():std::vector<Entity>{};
        std::map<Uuid,Uuid> mapping;
        for(auto& e:items){
            if(!e.parent.empty())e.parent=mapping.at(e.parent);
            auto id=fresh();
            mapping[e.id]=id;
            e.id=id;
        }
        auto key=fresh();
        store_.saveScene({store_.project.id,name.toStdString(),Scene(key,std::move(items))});
        rememberView();
        activateScene(key);
        if(scenes_)scenes_->hide();
    }catch(const std::exception& e){
        refreshSceneStatus();
        QMessageBox::warning(this,"No se pudo crear la escena",QString::fromUtf8(e.what()));
    }
}
void MainWindow::sceneActions(QMenu* file){
    file->addAction("Administrar escenas…",QKeySequence("Ctrl+O"),this,&MainWindow::showScenes);
    file->addAction("Guardar escena",QKeySequence::Save,this,[this]{saveActive();});
    file->addAction("Guardar todo",QKeySequence("Ctrl+Shift+S"),this,[this]{
        if(history_.isClean())statusBar()->showMessage("No hay cambios pendientes.");
        else saveActive();
    });
    file->addAction("Cerrar escena",QKeySequence("Ctrl+W"),this,[this]{
        if(!store_.project.readable){replaceScene(false);return;}
        if(!leaveScene())return;
        rememberView();activateScene();
        statusBar()->showMessage("Escena cerrada.");
    });
    connect(&history_,&QUndoStack::cleanChanged,this,[this]{refreshSceneStatus();});
    file->addSeparator();
}
void MainWindow::showScenes(){
    if(!store_.project.readable){statusBar()->showMessage("Primero abrí un proyecto.");return;}
    if(scenes_){refreshSceneStatus();scenes_->showNormal();scenes_->raise();scenes_->activateWindow();return;}
    auto* w=scenes_=new QWidget(this,Qt::Window);
    w->setObjectName("sceneManager");
    w->setWindowTitle("Administrar escenas");
    w->setStyleSheet(R"(
        QWidget#sceneManager {background:#171c27;}
        QLabel {font-size:16px; font-weight:bold; color:#dbe8ff;}
        QTreeWidget {background:#202633; alternate-background-color:#252e3f; border:1px solid #394962;}
        QTreeWidget::item {padding:9px 4px;}
        QTreeWidget::item:selected {background:#365f96;}
        QHeaderView::section {background:#2c3850; color:#bfd7ff; padding:8px; border:none;}
        QPushButton {background:#303d53; border:1px solid #53637c; border-radius:4px; padding:8px 15px;}
        QPushButton#openScene {background:#345783;}
        QPushButton:hover {background:#426595;}
        QPushButton:disabled {color:#8995ab; background:#242e40;}
    )");
    auto* layout=new QVBoxLayout(w);
    layout->setContentsMargins(20,20,20,20);layout->setSpacing(16);
    auto* heading=new QLabel;
    heading->setObjectName("sceneHeading");
    heading->setTextFormat(Qt::PlainText);
    layout->addWidget(heading);
    auto* tree=new QTreeWidget;
    tree->setHeaderLabels({"Escena","Vista","Estado","UUID","Entidades","Versión"});
    tree->setRootIsDecorated(false);
    tree->setAlternatingRowColors(true);
    tree->header()->setStretchLastSection(false);
    tree->header()->setSectionResizeMode(0,QHeaderView::Stretch);
    tree->header()->setMinimumSectionSize(90);
    tree->setColumnWidth(2,135);
    tree->setColumnWidth(3,310);
    tree->setColumnWidth(4,110);
    layout->addWidget(tree);
    auto* buttons=new QHBoxLayout;
    layout->addLayout(buttons);
    auto action=[=](QString op){
        try{
            if(op=="Nueva"){createScene();return;}
            auto* row=tree->currentItem();
            if(!row)throw std::runtime_error("Seleccioná una escena.");
            auto key=row->text(3).toStdString();
            auto d=store_.document(key);
            bool active=key==scene_.id();
            if(op=="Actualizar a v2"){
                if(d.version>=2){QMessageBox::information(w,"Versión","La escena ya usa v2 o posterior.");return;}
                if(QMessageBox::question(w,"Actualizar a v2","¿Respaldar y actualizar la revisión guardada? Los cambios en memoria seguirán pendientes.",
                    QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
                d.version=2;
                store_.saveScene(d,true);
                refreshSceneStatus();
                return;
            }
            if(op=="Abrir"){
                if(!active){
                    if(!leaveScene())return;
                    rememberView();activateScene(key);
                }
                w->hide();return;
            }
            if(op=="Eliminar"){
                if(QMessageBox::question(w,"Eliminar escena","¿Quitar «"+text(d.name)+
                    "» del proyecto? Los recursos se conservan.",QMessageBox::Yes|QMessageBox::No,
                    QMessageBox::No)!=QMessageBox::Yes)return;
                if(active&&!leaveScene())return;
                store_.removeScene(key);
                if(active)activateScene();
            }else{
                bool copy=op=="Duplicar";
                auto name=title(w,op,text(d.name)+(copy?" (copia)":""));
                if(name.isEmpty())return;
                if(copy){
                    if(active&&!history_.isClean()){
                        if(QMessageBox::question(w,"Duplicar","¿Guardar la escena antes de duplicarla?",
                            QMessageBox::Yes|QMessageBox::Cancel)!=QMessageBox::Yes||!saveActive())return;
                    }
                    store_.saveScene(store_.duplicate(key,name));
                }else{
                    d.name=name.toStdString();
                    store_.saveScene(d);
                    if(active)sceneName_=name;
                }
            }
            refreshSceneStatus();
            statusBar()->showMessage("Lista de escenas actualizada.");
        }catch(const std::exception& e){
            refreshSceneStatus();
            QMessageBox::warning(w,"Escenas",QString::fromUtf8(e.what()));
        }
    };
    for(QString label:{"Nueva","Abrir","Renombrar","Duplicar","Eliminar","Actualizar a v2"}){
        auto* b=new QPushButton(label);
        b->setProperty("writes",label!="Abrir");
        if(label=="Abrir")b->setObjectName("openScene");
        buttons->addWidget(b);
        connect(b,&QPushButton::clicked,w,[=]{action(label);});
    }
    connect(tree,&QTreeWidget::itemDoubleClicked,w,[=]{action("Abrir");});
    buttons->addStretch();
    auto* close=new QPushButton("Cerrar");
    buttons->addWidget(close);
    connect(close,&QPushButton::clicked,w,&QWidget::close);
    refreshSceneStatus();
    w->resize(960,365);
    w->show();
}
}
