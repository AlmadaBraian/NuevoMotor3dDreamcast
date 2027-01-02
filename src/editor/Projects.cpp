#include "Preferences.h"
#include "LibraryLayout.h"
#include "MainWindow.h"
#include "TexturePanel.h"
#include "Viewport.h"
#include <QtWidgets>
namespace en {
static QString str(const std::string& s){return QString::fromStdString(s);}
static void attempt(QWidget* w,std::function<void()> fn){
    try{fn();}catch(const std::exception& e){QMessageBox::warning(w,"Proyecto",QString::fromUtf8(e.what()));}
}
static QStringList recent(){
    return QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C").value("recent").toStringList();
}
void MainWindow::closeEvent(QCloseEvent* e){
    if(store_.project.readable && !leaveScene()){e->ignore();return;}
    rememberView();
    auto prefs=panels::preferences();
    prefs.setValue("views01",viewport_->workspace());
    prefs.setValue("libraries33",saveState(33));prefs.setValue("hasResources33",library_!=nullptr);
    e->accept();
}
void MainWindow::reloadLibrary(){
    viewport_->cancelPlacement();
    auto layout=library_?saveState(33):QByteArray{};
    delete library_;library_=nullptr;
    viewport_->resetModels();
    for(auto& c:store_.project.catalogs) for(auto& r:c.resources)if(r.preview)
        attempt(this,[&]{viewport_->registerModel(QFileInfo(str(r.source)).completeBaseName(),r.preview);});
    if(!layout.isEmpty()){openLibrary();panels::restore(*this,layout);}
}
bool MainWindow::switchProject(QString root){
    if(viewport_->dragging()) return false;
    if(!root.isEmpty() && QFileInfo(root).canonicalFilePath()==str(store_.project.root))return false;
    if(!leaveScene())return false;
    Store next;
    if(!root.isEmpty()){
        next.open(root);
        auto list=recent();list.removeAll(root);list.prepend(root);
        QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C").setValue("recent",list.mid(0,8));
    }
    delete manager_; manager_=nullptr;
    rememberView();
    delete scenes_; scenes_=nullptr;
    if(auto panel=TexturePanel::get(this))panel->collect({});
    freshAppearanceProject_=false;
    store_=std::move(next);destination_.clear();
    auto& game=viewport_->gameSettings;
    game.inputs=input::decode(store_.manifest.json.value("designerInputs"));
    game.frame=DirectionFrame(game.inputs.frame);game.hold=game.inputs.hold;
    reloadLibrary();
    auto& p=store_.project;
    Uuid last;
    if(p.readable){
        QSettings settings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Scenes6D");
        auto saved=settings.value(str(p.id)+"/last").toString().toStdString();
        for(auto& d:p.scenes)if(d.scene.id()==saved)last=saved;
        if(last.empty()&&!p.scenes.empty()&&!settings.contains(str(p.id)+"/last"))
            last=p.scenes.front().scene.id();
    }
    if(p.readable){
        QSettings prefs(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Scenes6D");
        if(prefs.contains("window"))restoreGeometry(prefs.value("window").toByteArray());
    }
    prefs::load(*this,store_);
    if(property("conDefaults").isValid())for(auto& c:p.catalogs)
        if(c.writable&&c.root==p.root+"/Recursos")destination_=c.id;
    activateScene(last);
    if(p.readable && !store_.manifest.state.writable)
        statusBar()->showMessage("Proyecto de solo lectura. "+str(p.diagnostic));
    return true;
}
void MainWindow::projectActions(QMenu* file){
    auto action=[&](QString label,std::function<void()> fn){
        file->addAction(label,this,[this,fn]{attempt(this,fn);});
    };
    action("Nuevo proyecto…",[this]{
        auto path=QFileDialog::getSaveFileName(this,"Nombre de carpeta nueva para el proyecto",prefs::folder("projects"));
        if(path.isEmpty())return;
        prefs::create(path);prefs::remember("projects",path);if(switchProject(path))freshAppearanceProject_=true;
    });
    action("Abrir proyecto…",[this]{
        auto path=QFileDialog::getOpenFileName(this,"Abrir manifiesto",prefs::folder("projects"),"Proyecto (project.json)");
        prefs::remember("projects",path);
        if(!path.isEmpty()) switchProject(QFileInfo(path).absolutePath());
    });
    auto menu=file->addMenu("Recientes");
    connect(menu,&QMenu::aboutToShow,this,[this,menu]{
        menu->clear();
        for(auto path:recent()) menu->addAction(path,this,[this,path]{attempt(this,[&]{switchProject(path);});});
    });
    action("Guardar proyecto… (sin escena)",[this]{
        auto report=[this](QString message){
            if(!history_.isClean()) message+=" La escena tiene cambios sin guardar.";
            statusBar()->showMessage(message);
        };
        if(!store_.project.readable) return report("No se pudo guardar el proyecto. Primero creá o abrí uno.");
        if(!store_.manifest.state.writable) return report("Proyecto de solo lectura.");
        bool accepted=false;
        auto name=QInputDialog::getText(this,"Guardar proyecto","Nombre del proyecto · Solo manifiesto",
                                        QLineEdit::Normal,str(store_.project.name),&accepted);
        if(!accepted)return;
        const bool changed=name!=str(store_.project.name);
        try{
            store_.save(name);
        }catch(const std::exception& e){
            report("No se pudo guardar el proyecto. "+QString::fromUtf8(e.what()));
            return;
        }
        if(!changed)return report(history_.isClean()?"No hay cambios pendientes.":"Manifiesto sin cambios.");
        refreshSceneStatus();
        if(manager_){
            manager_->setWindowTitle("Catálogos · "+name);
            manager_->findChild<QLabel*>("projectInfo")->setText(name+manager_->property("details").toString());
        }
        report("Proyecto guardado correctamente.");
    });
    for(auto* a:file->actions())if(a->text().startsWith("Guardar proyecto"))a->setShortcut(QKeySequence("Ctrl+Alt+S"));
    action("Administrar catálogos…",[this]{catalogs();});
    action("Cerrar proyecto",[this]{switchProject({});});
    file->addSeparator();
}
Uuid MainWindow::chooseCatalog(){
    if(!store_.project.readable)return sample::catalog;
    QStringList choices;
    for(auto& c:store_.project.catalogs) if(c.writable && store_.files.at(c.id).state.writable){
        if(destination_==c.id)return c.id;
        choices<<str(c.name)+" · "+str(c.id);
    }
    if(choices.empty())throw std::runtime_error("Creá o vinculá un catálogo editable desde Archivo.");
    auto selected=QInputDialog::getItem(this,"Importación","Catálogo editable",choices,0,false);
    return selected.section(" · ",-1).toStdString();
}
void MainWindow::catalogs(){
    auto& p=store_.project;
    if(!p.readable){statusBar()->showMessage("Primero creá o abrí un proyecto.");return;}
    if(manager_) {manager_->hide();manager_->deleteLater();}
    auto* w=manager_=new QWidget(this,Qt::Window);
    w->setStyleSheet(R"(
        QWidget#catalogManager { background:#171c27; }
        QTreeWidget { background:#202633; alternate-background-color:#252e3f; border:1px solid #394962; }
        QTreeWidget::item { padding:6px 2px; }
        QTreeWidget::item:selected { background:#365f96; }
        QHeaderView::section { background:#2c3850; color:#bfd7ff; padding:7px; border:none; }
        QPushButton { background:#303d53; border:1px solid #53637c; border-radius:4px; padding:8px; }
        QPushButton:hover { background:#426595; }
        QPushButton:disabled { color:#8995ab; background:#242e40; }
    )"); w->setObjectName("catalogManager"); w->setWindowTitle("Catálogos · "+str(p.name));
    auto* layout=new QVBoxLayout(w);layout->setContentsMargins(20,20,20,20);
    const auto details=QString("   ·   ")+(store_.manifest.state.writable?"Editable":"Solo lectura")+
        "   ·   "+str(p.id)+"\n"+str(p.root)+"\n"+str(p.diagnostic);
    w->setProperty("details",details);
    auto* info=new QLabel(str(p.name)+details);
    info->setTextFormat(Qt::PlainText);
    info->setObjectName("projectInfo");
    layout->addWidget(info);
    auto* tree=new QTreeWidget;
    tree->setHeaderLabels({"Catálogo","Acceso","Recursos","Ubicación","UUID","Diagnóstico"});
    tree->setRootIsDecorated(false);tree->setAlternatingRowColors(true);
    for(auto& c:p.catalogs){
        QString path=str(c.root);
        if(path.startsWith(str(p.root)+"/")) path=QDir(str(p.root)).relativeFilePath(path);
        if(path.isEmpty()&&!c.locations.empty())path=str(c.locations.front());
        auto row=new QTreeWidgetItem(tree,{str(c.name),!c.readable?"No disponible":c.writable&&store_.files.at(c.id).state.writable?"Editable":"Solo lectura",
            QString::number(c.id==sample::catalog?4:c.resources.size()),path,str(c.id),str(c.diagnostic)});
        for(int i=0;i<6;++i)row->setToolTip(i,i==3 && !c.root.empty()?str(c.root):row->text(i));
    }
    tree->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    auto* header=tree->header();
    for(int i=0;i<tree->columnCount();++i){
        tree->resizeColumnToContents(i);
        const int title=header->fontMetrics().horizontalAdvance(tree->headerItem()->text(i))+36;
        tree->setColumnWidth(i,qMax(title,qMin(tree->columnWidth(i)+12,i==3?220:360)));
    }
    layout->addWidget(tree);
    auto* buttons=new QHBoxLayout;layout->addLayout(buttons);
    auto* destination=new QLabel;
    destination->setObjectName("importDestination");
    destination->setTextFormat(Qt::PlainText);
    destination->setWordWrap(true);
    auto updateDestination=[this,destination]{
        QString value="Preguntar al importar";
        for(const auto& c:store_.project.catalogs)
            if(c.id==destination_ && c.writable && store_.files.at(c.id).state.writable)
                value=str(c.name)+" · "+str(c.id);
        destination->setText("Destino de importación   ·   "+value);
    };
    updateDestination();
    QStringList names={"Nuevo interno","Nuevo externo","Vincular","Localizar…","Usar para importar"};
    for(int i=0;i<5;++i){
        auto* b=new QPushButton(names[i]);buttons->addWidget(b);
        b->setEnabled(i==4||store_.manifest.state.writable);
        connect(b,&QPushButton::clicked,w,[=]{attempt(w,[&]{
            auto* row=tree->currentItem();
            if(i>=3&&!row)throw std::runtime_error("Seleccioná una fila.");
            if(i==4){
                if(row->text(1)!="Editable")throw std::runtime_error("Elegí un catálogo editable.");
                destination_=row->text(4).toStdString();updateDestination();return;
            }
            QString path;
            if(i<2){
                auto name=QInputDialog::getText(w,"Crear catálogo","Nombre de la nueva carpeta");
                if(name.isEmpty())return;
                if(!QRegularExpression("^[\\p{L}0-9 _-]+$").match(name).hasMatch())throw std::runtime_error("Nombre inválido");
                auto parent=i==0?str(store_.project.root):QFileDialog::getExistingDirectory(w,"Carpeta externa");
                if(parent.isEmpty())return;
                path=parent+"/"+name; Store::create(path,name,true);
            }else{
                auto file=QFileDialog::getOpenFileName(w,"Elegir catálogo",{},"Catálogo (catalog.json)");
                if(file.isEmpty()) return;
                path=QFileInfo(file).absolutePath();
                if(i==3 && QMessageBox::question(w,"Confirmar ubicación","Un UUID igual no garantiza datos sincronizados. ¿Usar esta ubicación?")!=QMessageBox::Yes)return;
            }
            store_.link(path,i==3?row->text(4).toStdString():Uuid{});
            reloadLibrary();rebuild();catalogs();
        });});
    }
    auto* footer=new QHBoxLayout;
    layout->addLayout(footer);
    footer->addWidget(destination,1);
    auto* closeButton=new QPushButton("Cerrar");
    footer->addWidget(closeButton);
    connect(closeButton,&QPushButton::clicked,w,&QWidget::close);
    w->resize(1040,385);w->show();
}
}
