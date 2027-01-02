#include "Preferences.h"
#include "TexturePanel.h"
#include "MainWindow.h"
#include "Viewport.h"
#include "Tactical.h"
#include "Controls.h"
#include <QtWidgets>
#include <cmath>
#include "import/Gltf.h"

namespace en::prefs {
namespace {
using Obj=QJsonObject;
struct Field{const char *key,*label;double value,low=0,high=0;};
const Field personal[]={
 {"grid","Cuadrícula de edición",1},{"axes","Ejes",1},{"snap","Ajuste de construcción",0},
 {"interval","Intervalo (m)",1,.01,100},{"attachEdges","Anclar",0},{"magnetRadius","Radio magnético (px)",10,1,80},
 {"leftPanel","Jerarquía",1},{"rightPanel","Inspector",1},{"reversePanels","Intercambiar paneles laterales",0},
 {"visual","Geometría y materiales",1},{"supports","Superficies · relleno y bordes",0},
 {"cuts","Restricciones",0},{"diagnostics","Cuadrícula de diagnóstico",0}};
const Field defaults[]={
 {"tacticalSide","Lado de celda (m)",1,.0001,1e6},{"tacticalX","Origen X",0,-1e10,1e10},
 {"tacticalZ","Origen Z",0,-1e10,1e10},{"tacticalAngle","Giro (°)",0,-360,360},
 {"tacticalPolicy","Cobertura",2,0,2},{"tacticalMinimum","Área mínima (%)",75,0,100},
 {"motionSpeed","Exploración · velocidad (m/s)",2,.001,100},{"motionRadius","Radio (m)",.25,.001,100},
 {"motionHeight","Altura (m)",1.75,.001,100},{"motionSlope","Pendiente máxima (°)",45,0,90},
 {"motionCost","Costo recto",1,.001,1000},{"motionJoin","Conectar superficies",1},
 {"motionEight","Diagonales",1},{"motionRoot","Costo diagonal automático",1},{"motionDiagonal","Costo diagonal",1.414,.001,1000},
 {"pitch","Cámara · inclinación X (°)",-35,-89,0},{"distance","Cámara · distancia (m)",8,.1,200},
 {"fov","Cámara · campo visual (°)",48,15,100},{"hold","Mantener dirección",0},{"frame","Referencia del movimiento",0,0,2},
 {"snap","Ajustar al construir",0},{"interval","Cuadrícula de construcción (m)",1,.01,100},
 {"floorHeight","Espesor de piso (m)",.1,.01,100},{"wallHeight","Altura de pared (m)",2.5,.01,100},
 {"wallDepth","Espesor de pared (m)",.18,.01,100}};
template<size_t N>Obj factory(const Field (&fields)[N]){
    Obj o;for(auto f:fields)o[f.key]=f.high?QJsonValue(f.value):QJsonValue(bool(f.value));return o;
}
void check(bool ok){if(!ok)throw std::runtime_error("Configuración dañada, incompatible o fuera de rango");}
template<size_t N>void validate(Obj o,const Field (&fields)[N]){
    check(o.size()==N);
    for(auto f:fields){
        auto v=o[f.key];double x=v.toDouble();
        if(!f.high)check(v.isBool());
        else check(v.isDouble()&&x>=f.low&&x<=f.high);
        if(f.high==2||f.high==80)check(std::floor(x)==x);
    }
}
Obj initial(){return {{"version",1},{"editor",factory(personal)},{"defaults",factory(defaults)},{"inputs",input::encode(input::Profiles{})}};}
Obj read(QString path){
    QFile f(path);check(f.open(QIODevice::ReadOnly)&&f.size()<1024*1024);
    auto o=QJsonDocument::fromJson(f.readAll()).object();check(o["version"]==1);return o;
}
void write(QString path,Obj o){
    auto b=QJsonDocument(o).toJson();QSaveFile f(path);
    check(QDir().mkpath(QFileInfo(path).absolutePath())&&f.open(QIODevice::WriteOnly)&&f.write(b)==b.size()&&f.commit());
}
Obj imported(QString path){
    auto o=read(path);check(o.size()==4);
    validate(o["editor"].toObject(),personal);validate(o["defaults"].toObject(),defaults);
    check(o["inputs"].isObject()&&input::encode(input::decode(o["inputs"]))==o["inputs"].toObject());
    return o;
}
QString location(){return QFileInfo(QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C").fileName()).dir().filePath("Preferencias.json");}
Obj current=initial();
bool blocked=false;
void persist(MainWindow& w){
    if(blocked)return;
    try{write(location(),current);}
    catch(...){w.statusBar()->showMessage("No se pudieron guardar las preferencias.");}
}
Obj snapshot(QWidget* root,Obj o){
    for(auto k:o.keys()){
        if(auto a=root->findChild<QAction*>(k))o[k]=a->isChecked();
        else if(auto s=root->findChild<QDoubleSpinBox*>(k))o[k]=s->value();
        else if(auto s=root->findChild<QSpinBox*>(k))o[k]=s->value();
        else if(auto c=root->findChild<QComboBox*>(k))o[k]=c->currentIndex();
        else if(auto c=root->findChild<QCheckBox*>(k))o[k]=c->isChecked();
    }
    return o;
}
QString projectPath(QString root){return root+"/configuracion-con1.json";}
QString str(const std::string& v){return QString::fromStdString(v);}
void layout(MainWindow& w,Obj o){
    auto box=qobject_cast<QHBoxLayout*>(w.centralWidget()->layout());
    auto left=w.findChild<QWidget*>("hierarchyPanel"),right=w.findChild<QWidget*>("propertyPanel");
    if(!left||!right||!box)return;
    box->removeWidget(left);box->removeWidget(right);
    bool swap=o["reversePanels"].toBool();
    box->insertWidget(0,swap?right:left);box->addWidget(swap?left:right);
    left->setVisible(o["leftPanel"].toBool());
    right->setProperty("prefHidden",!o["rightPanel"].toBool());
    right->setVisible(o["rightPanel"].toBool()&&!w.findChild<QToolButton*>("tacticalToggle")->isChecked());
}
}
QString folder(QString key){return QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C").value("folders/"+key).toString();}
void remember(QString key,QString file){
    if(!file.isEmpty())QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C").setValue("folders/"+key,QFileInfo(file).absolutePath());
}
void apply(QWidget* root,const Obj& o){
    for(auto k:o.keys()){
        if(auto a=root->findChild<QAction*>(k))a->setChecked(o[k].toBool());
        else if(auto s=root->findChild<QDoubleSpinBox*>(k))s->setValue(o[k].toDouble());
        else if(auto s=root->findChild<QSpinBox*>(k))s->setValue(o[k].toInt());
        else if(auto c=root->findChild<QComboBox*>(k))c->setCurrentIndex(o[k].toInt());
        else if(auto c=root->findChild<QCheckBox*>(k))c->setChecked(o[k].toBool());
    }
}
Obj project(QWidget* w){
    for(;w;w=w->parentWidget())if(w->property("conDefaults").isValid())return w->property("conDefaults").toJsonObject();
    return factory(defaults);
}
void create(QString path){
    auto o=current["defaults"].toObject();validate(o,defaults);
    auto config=input::decode(current["inputs"]);
    config.frame=o["frame"].toInt();config.hold=o["hold"].toBool();
    auto info=QFileInfo(path);
    check(!info.exists()&&!info.fileName().trimmed().isEmpty());
    QTemporaryDir staging(info.absolutePath()+"/.en-proyecto-XXXXXX");check(staging.isValid());
    auto root=staging.filePath("Proyecto");
    Store::create(root,info.fileName());
    {
        Store s;s.open(root);
        Store::create(root+"/Recursos","Recursos",true);s.link(root+"/Recursos");
        s.saveInputs(input::encode(config));
        auto id=[](){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();};
        Entity camera{id(),"Cámara principal",{}, {},{}};
        auto& c=camera.camera.emplace();c.style=CameraStyle::Follow;c.assigned={true,true};
        c.distance=o["distance"].toDouble();c.fov=o["fov"].toDouble();
        camera.local.rotationDegrees[0]=float(o["pitch"].toDouble());
        s.saveScene({s.project.id,"Escena inicial",Scene(id(),{camera}),{},{},4});
        write(projectPath(root),{{"version",1},{"project",str(s.project.id)},{"values",o}});
    }
    check(QDir().rename(root,info.absoluteFilePath()));
}
void load(MainWindow& w,Store& s){
    w.setProperty("conDefaults",QVariant());
    auto path=projectPath(str(s.project.root));
    if(s.project.readable&&QFileInfo::exists(path)){
        try{
            auto doc=read(path);check(doc.size()==3&&doc["project"]==str(s.project.id));
            auto o=doc["values"].toObject();validate(o,defaults);
            w.setProperty("conDefaults",o);
        }catch(...){QMessageBox::warning(&w,"Configuración","No se pudo leer configuracion-con1.json. Se conserva el archivo y se usan valores de fábrica.");}
    }
    // Restore per-scene tactical controls only after the new scene is active.
}
bool layer(QWidget* view,const char* key){return view->property(key).toBool();}
void layers(QPushButton* b,Viewport* view){
    auto menu=new QMenu(b);b->setMenu(menu);
    for(size_t i=9;i<std::size(personal);i++){
        auto f=personal[i];auto a=menu->addAction(f.label);a->setCheckable(true);a->setObjectName(f.key);
        bool on=current["editor"].toObject()[f.key].toBool();
        view->setProperty(f.key,on);a->setChecked(on);
        QObject::connect(a,&QAction::toggled,view,[view,f](bool enabled){
            view->setProperty(f.key,enabled);view->update();
            if(!qApp->property("conPreferences").toBool())return;
            auto o=current["editor"].toObject();o[f.key]=enabled;current["editor"]=o;
            for(auto w=view->parentWidget();w;w=w->parentWidget())if(auto m=qobject_cast<QMainWindow*>(w)){persist(*static_cast<MainWindow*>(m));break;}
        });
    }
}


namespace {
template<size_t N>QWidget* form(const Field (&fields)[N]){
    auto page=new QScrollArea;page->setWidgetResizable(true);
    auto body=new QWidget;page->setWidget(body);auto rows=new QFormLayout(body);
    for(auto f:fields){
        QWidget* widget;
        if(f.high==2){
            auto c=new QComboBox;
            if(QString(f.key)=="frame")c->addItems({"Escenario","Cámara","Personaje al iniciar el gesto"});
            else c->addItems({"Completa","Centro incluido","Mínimo de área"});
            widget=c;
        }else if(f.high==80){
            auto s=new QSpinBox;s->setRange(1,80);widget=s;
        }else if(f.high){
            auto s=new QDoubleSpinBox;s->setDecimals(QString(f.key).startsWith("tactical")?4:QString(f.key)=="interval"?2:3);
            s->setRange(f.low,f.high);widget=s;
        }else widget=new QCheckBox;
        widget->setObjectName(f.key);rows->addRow(f.label,widget);
    }
    return page;
}
void configure(MainWindow& w,Viewport& view,Store& store){
    QDialog d(&w);d.setObjectName("preferencesDialog");d.setWindowTitle("Configuración");d.resize(680,650);
    auto box=new QVBoxLayout(&d);auto tabs=new QTabWidget;box->addWidget(tabs);
    auto editor=form(personal),values=form(defaults);
    tabs->addTab(editor,"Editor y RUN GAME");tabs->addTab(values,"Proyectos nuevos");
    auto library=new QWidget;
    tabs->addTab(library,"Biblioteca de texturas");
    QSettings global(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Textures3");
    auto column=new QVBoxLayout(library);
    auto help=new QLabel("Ubicaciones globales para todos los proyectos. Las rutas relativas parten de la carpeta del ejecutable. Doble clic para escribir una ruta. Quitar no elimina archivos.");
    help->setWordWrap(true);column->addWidget(help);
    auto paths=new QListWidget;paths->setObjectName("textureFolders");column->addWidget(paths);
    auto insert=[&](QString path){
        auto item=new QListWidgetItem(path,paths);item->setFlags(item->flags()|Qt::ItemIsEditable);
        paths->setCurrentItem(item);
    };
    auto locationButtons=new QHBoxLayout;column->addLayout(locationButtons);
    auto command=[&](QString label,auto fn){
        auto button=new QPushButton(label);locationButtons->addWidget(button);
        QObject::connect(button,&QPushButton::clicked,&d,fn);
    };
    auto choose=[&](bool replace){
        auto path=QFileDialog::getExistingDirectory(&d,"Buscar texturas",QCoreApplication::applicationDirPath());
        if(path.isEmpty())return;
        if(replace&&paths->currentItem())paths->currentItem()->setText(path);
        else insert(path);
    };
    command("Agregar…",[&]{choose(false);});
    command("Reemplazar…",[&]{choose(true);});
    command("Escribir ruta…",[&]{insert("./textures");paths->editItem(paths->currentItem());});
    command("Quitar",[&]{delete paths->takeItem(paths->currentRow());});
    auto option=[&](QString key,QString label){
        auto box=new QCheckBox(label);box->setObjectName(key);column->addWidget(box);return box;
    };
    auto recursive=option("textureRecursive","Incluir subcarpetas");
    auto automatic=option("textureStartup","Cargar la biblioteca al iniciar");
    auto monitor=option("textureMonitor","Detectar cambios mientras el selector está visible");
    auto size=new QSpinBox;size->setObjectName("textureSize");size->setRange(40,144);size->setSuffix(" px");
    auto sizeRow=new QFormLayout;sizeRow->addRow("Tamaño de miniatura",size);column->addLayout(sizeRow);
    auto fillTextures=[&](bool factory){
        paths->clear();
        for(auto p:factory?QStringList{"./textures"}:global.value("roots",QStringList{"./textures"}).toStringList())insert(p);
        recursive->setChecked(factory||global.value("recursive",true).toBool());
        automatic->setChecked(factory||global.value("automatic",true).toBool());
        monitor->setChecked(factory||global.value("monitor",true).toBool());
        size->setValue(factory?64:global.value("size",64).toInt());
    };
    fillTextures(false);
    auto refresh=new QPushButton("Actualizar ahora con la configuración guardada");
    column->addWidget(refresh);
    QObject::connect(refresh,&QPushButton::clicked,&d,[&]{TexturePanel::get(&w)->updateIndex();});
    auto tip=new QLabel("Los valores de creación solo se aplican a proyectos nuevos. Para copiar atajos y controles, usá los del proyecto activo.");
    tip->setWordWrap(true);box->addWidget(tip);
    auto buttons=new QHBoxLayout;box->addLayout(buttons);
    auto add=[&](QString title){auto b=new QPushButton(title);buttons->addWidget(b);return b;};
    auto use=add("Usar proyecto actual");use->setEnabled(store.project.readable);
    auto bindings=add("Atajos…");
    auto reset=add("Restablecer");auto open=add("Importar…");auto save=add("Exportar…");
    auto ok=new QDialogButtonBox;
    ok->addButton("Aplicar",QDialogButtonBox::AcceptRole);ok->addButton("Cancelar",QDialogButtonBox::RejectRole);box->addWidget(ok);
    auto fill=[&](Obj o){apply(editor,o["editor"].toObject());apply(values,o["defaults"].toObject());};
    Obj draft=current;fill(draft);
    auto collect=[&]{
        auto a=snapshot(editor,factory(personal)),b=snapshot(values,factory(defaults));
        validate(a,personal);validate(b,defaults);
        draft["editor"]=a;draft["defaults"]=b;
    };
    QObject::connect(use,&QPushButton::clicked,&d,[&]{
        auto o=project(&w);
        auto sceneId=w.property("activeConfigScene").toString();
        for(auto& doc:store.project.scenes)if(str(doc.scene.id())==sceneId)
            for(auto& e:doc.scene.entities())if(e.camera&&e.camera->assigned[0]){
                o["pitch"]=qBound(-89.,double(e.local.rotationDegrees[0]),0.);
                o["distance"]=qBound(.1,e.camera->distance,200.);
                o["fov"]=qBound(15.,e.camera->fov,100.);
            }
        if(view.tactical)o=snapshot(view.tactical,o);
        o["snap"]=w.findChild<QAction*>("snap")->isChecked();
        o["interval"]=w.findChild<QDoubleSpinBox*>("interval")->value();
        auto& controls=view.gameSettings.inputs;
        o["hold"]=controls.hold;o["frame"]=controls.frame;
        draft["inputs"]=input::encode(controls);
        apply(values,o);tabs->setCurrentWidget(values);
    });
    QObject::connect(bindings,&QPushButton::clicked,&d,[&]{
        GameSettings settings;settings.inputs=input::decode(draft["inputs"]);
        Scene example("controls",{});
        QDialog dialog(&d);dialog.setWindowTitle("Atajos para nuevos proyectos");dialog.resize(950,680);
        auto stack=new QVBoxLayout(&dialog);auto pages=new QTabWidget;stack->addWidget(pages);
        controlPage(pages,settings,example,false);
        for(auto label:pages->findChildren<QLabel*>())if(label->text().startsWith("Sin proyecto"))
            label->setText("Estos controles se usarán para proyectos nuevos al aplicar la configuración.");
        auto buttons=new QDialogButtonBox;stack->addWidget(buttons);
        buttons->addButton("Aceptar",QDialogButtonBox::AcceptRole);
        buttons->addButton("Cancelar",QDialogButtonBox::RejectRole);
        QObject::connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
        QObject::connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        if(dialog.exec()==QDialog::Accepted)draft["inputs"]=input::encode(settings.inputs);
    });
    QObject::connect(tabs,&QTabWidget::currentChanged,&d,[&]{
        bool texture=tabs->currentWidget()==library;
        for(auto b:{bindings,open,save})b->setVisible(!texture);
        tip->setVisible(!texture);use->setVisible(!texture);
    });
    QObject::connect(reset,&QPushButton::clicked,&d,[&]{
        if(tabs->currentWidget()==library){fillTextures(true);return;}
        draft=initial();fill(draft);
    });
    QObject::connect(open,&QPushButton::clicked,&d,[&]{
        auto path=QFileDialog::getOpenFileName(&d,"Importar configuración",folder("config"),"Configuración (*.json)");
        if(path.isEmpty())return;
        try{draft=imported(path);fill(draft);remember("config",path);}
        catch(...){QMessageBox::warning(&d,"Importación","Archivo inválido o incompatible. Se mantienen los valores anteriores.");}
    });
    QObject::connect(save,&QPushButton::clicked,&d,[&]{
        auto path=QFileDialog::getSaveFileName(&d,"Exportar configuración",QDir(folder("config")).filePath("Preferencias.json"),"Configuración (*.json)");
        if(path.isEmpty())return;
        try{collect();check(QFileInfo(path).absoluteFilePath()!=QFileInfo(location()).absoluteFilePath());write(path,draft);remember("config",path);}
        catch(...){QMessageBox::warning(&d,"Exportación","Elegí otro archivo de destino escribible.");}
    });
    QObject::connect(ok,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    QObject::connect(ok,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if(d.exec()!=QDialog::Accepted)return;
    try{
        collect();
        if(blocked){
            auto backup=location()+"."+QUuid::createUuid().toString(QUuid::WithoutBraces)+".bak";
            check(QFile::copy(location(),backup));
        }
        write(location(),draft);blocked=false;current=draft;
        QStringList locations;
        for(int i=0;i<paths->count();++i){
            auto path=QDir::fromNativeSeparators(paths->item(i)->text().trimmed());
            if(!path.isEmpty()&&!locations.contains(path,Qt::CaseInsensitive))locations<<path;
        }
        global.setValue("roots",locations);global.setValue("size",size->value());
        global.setValue("recursive",recursive->isChecked());global.setValue("automatic",automatic->isChecked());
        global.setValue("monitor",monitor->isChecked());global.sync();
        if(global.status()!=QSettings::NoError)throw std::runtime_error("Preferencias de texturas");
        TexturePanel::get(&w)->reloadPreferences();
        auto o=current["editor"].toObject();apply(&w,o);layout(w,o);
    }catch(...){QMessageBox::warning(&w,"Configuración","No se pudo guardar. Se conserva el archivo anterior.");}
}
class Windows final:public QObject{
    QSettings state{QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Ventanas"};
public:
    explicit Windows(QWidget* w):QObject(w){qApp->installEventFilter(this);}
    bool eventFilter(QObject* obj,QEvent* event)override{
        if(event->type()!=QEvent::Show&&event->type()!=QEvent::Hide&&event->type()!=QEvent::Close)return false;
        auto w=qobject_cast<QWidget*>(obj);
        if(!w||!w->isWindow()||w->objectName().isEmpty()||w->windowType()==Qt::Popup)return false;
        auto key=w->objectName();
        if(event->type()==QEvent::Show){
            if(state.contains(key))w->restoreGeometry(state.value(key).toByteArray());
        }else{state.setValue(key,w->saveGeometry());state.sync();}
        return false;
    }
};
}
void install(MainWindow& w,Viewport& view,Store& store){
    if(!qApp->property("conPreferences").toBool())return;
    w.setObjectName("editorPrincipal");new Windows(&w);
    current=initial();blocked=false;
    if(QFileInfo::exists(location()))try{current=imported(location());}
    catch(...){
        blocked=true;
        QTimer::singleShot(0,&w,[&w]{QMessageBox::warning(&w,"Preferencias","No se pudo leer "+location()+". Se usan valores de fábrica. Al aplicar Configuración se conservará una copia .bak.");});
    }
    auto o=current["editor"].toObject();apply(&w,o);layout(w,o);
    auto save=[&w]{
        auto o=current["editor"].toObject();
        for(auto k:{"grid","axes","snap","attachEdges"})o[k]=w.findChild<QAction*>(k)->isChecked();
        o["magnetRadius"]=w.findChild<QSpinBox*>("magnetRadius")->value();
        o["interval"]=w.findChild<QDoubleSpinBox*>("interval")->value();
        current["editor"]=o;persist(w);
    };
    for(auto k:{"grid","axes","snap","attachEdges"})QObject::connect(w.findChild<QAction*>(k),&QAction::toggled,&w,save);
    QObject::connect(w.findChild<QSpinBox*>("magnetRadius"),&QSpinBox::valueChanged,&w,save);
    QObject::connect(w.findChild<QDoubleSpinBox*>("interval"),&QDoubleSpinBox::valueChanged,&w,save);
    auto action=w.menuBar()->addAction("Configuración…");action->setObjectName("preferences");
    QObject::connect(action,&QAction::triggered,&w,[&]{configure(w,view,store);});
}
}

namespace en {
int preferencesCheck(MainWindow& w,Scene& scene,QStringList& log){
    using namespace prefs;
    QTemporaryDir temp;check(temp.isValid());
    auto action=w.findChild<QAction*>("preferences");check(action);
    auto change=[&](double side,bool capture){
        bool done=false;
        QTimer::singleShot(150,&w,[&]{
            auto d=w.findChild<QDialog*>("preferencesDialog");
            if(!d)return;
            auto tabs=d->findChild<QTabWidget*>();
            if(capture)d->grab().save("Configuracion.png");
            tabs->setCurrentIndex(1);
            d->findChild<QDoubleSpinBox*>("tacticalSide")->setValue(side);
            if(capture)d->grab().save("Valores.png");
            done=true;d->accept();
        });
        action->trigger();check(done);
    };
    w.findChild<QAction*>("attachEdges")->setChecked(true);
    w.findChild<QSpinBox*>("magnetRadius")->setValue(37);
    change(.75,true);
    auto a=temp.filePath("Proyecto A"),b=temp.filePath("Proyecto B");
    create(a);check(w.switchProject(a));
    check(scene.entities().size()==1&&scene.entities()[0].camera.has_value());
    auto& camera=*scene.entities()[0].camera;
    check(camera.assigned[0]&&camera.assigned[1]);
    w.findChild<QToolButton*>("tacticalToggle")->click();
    check(w.findChild<QDoubleSpinBox*>("tacticalSide")->value()==.75);
    w.findChild<QToolButton*>("tacticalToggle")->click();
    QApplication::processEvents();
    w.grab().save("Proyecto.png");
    auto test=w.findChild<Viewport*>();
    QPushButton layersButton;layers(&layersButton,test);
    layersButton.menu()->findChild<QAction*>("supports")->trigger();
    change(2,false);
    check(w.switchProject({}));
    {
        Store store;store.open(a);
        check(store.project.scenes.size()==1&&store.project.scenes.front().version==4);
        auto& c=store.project.catalogs.at(1);check(c.writable);
        auto path=QCoreApplication::applicationDirPath()+"/Vigia.glb";
        QMap<QString,QByteArray> raw;
        auto model=readGltf(path,c.id,&raw);store.publish(model,path,raw);
    }
    log<<"Escena v4, cámara en ambos modos, catálogo e importación";
    create(b);check(w.switchProject(b)&&project(&w)["tacticalSide"]==2);
    check(w.switchProject(a)&&project(&w)["tacticalSide"]==.75);
    check(w.switchProject({}));
    {Store store;store.open(a,true);check(store.project.catalogs.at(1).resources.size()==1);}
    log<<"Proyectos independientes y reapertura";
    auto exported=temp.filePath("export.json");write(exported,current);
    auto copy=imported(exported);check(copy==current);
    auto bad=copy;bad["version"]=99;write(exported,bad);
    bool rejected=false;
    try{imported(exported);}catch(...){rejected=true;}
    check(rejected&&current==copy);
    log<<"Exportación, importación y rechazo de versión desconocida";
    {
        Scene other("test",{});MainWindow restarted(other);
        check(restarted.findChild<QAction*>("attachEdges")->isChecked());
        check(restarted.findChild<QSpinBox*>("magnetRadius")->value()==37);
        QPushButton button;layers(&button,restarted.findChild<Viewport*>());
        check(button.menu()->findChild<QAction*>("supports")->isChecked());
    }
    log<<"Recarga de Anclar, radio y superficies F5";
    auto path=location();
    {QFile f(path);check(f.open(QIODevice::WriteOnly));f.write("{");}
    {
        Scene other("test",{});MainWindow fallback(other);
        check(blocked&&current==initial());
        fallback.findChild<QSpinBox*>("magnetRadius")->setValue(70);
        QFile original(path);check(original.open(QIODevice::ReadOnly)&&original.readAll()=="{");
    }
    log<<"Recuperación de configuración dañada sin sobrescritura";
    return 0;
}
}
