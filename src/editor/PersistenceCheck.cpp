#include "MainWindow.h"
#include "Viewport.h"
#include "scene/SampleScene.h"
#include <QtWidgets>

namespace en {
// Opt-in portable smoke test. All data and user settings are disposable.
int persistenceCheck(MainWindow& window,Scene& scene,QStringList& log){
    auto require=[](bool ok){if(!ok)throw std::runtime_error("Verificación incompleta");};
    auto uuid=[](){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();};
    auto action=[&](QString label){
        for(auto a:window.findChildren<QAction*>())if(a->text()==label){a->trigger();return;}
        throw std::runtime_error(label.toStdString());
    };
    auto bytes=[&](QString root){
        QFile f(root+"/project.json");require(f.open(QIODevice::ReadOnly));return f.readAll();
    };
    QTemporaryDir temp;require(temp.isValid());
    QStringList dialogs;
    QTimer responder;
    QObject::connect(&responder,&QTimer::timeout,[&]{
        auto modal=QApplication::activeModalWidget();
        if(!modal)return;
        dialogs<<modal->windowTitle();
        if(auto d=qobject_cast<QInputDialog*>(modal)){d->setTextValue("Prueba");d->accept();}
        else if(auto box=qobject_cast<QMessageBox*>(modal)){
            if(box->windowTitle()=="Guardar copia v4")box->button(QMessageBox::Yes)->click();
            else box->reject();
        }
    });
    responder.start(25);
    auto root=temp.filePath("Nuevo");
    Store::create(root,"Nuevo");require(window.switchProject(root));
    action("Nueva escena");
    auto key=scene.id();
    {Store read;read.open(root,true);require(read.document(key).version==4&&scene.entities().empty());}
    log<<"Escena vacía v4";
    dialogs.clear();action("Cubo");action("Guardar escena");
    require(dialogs.empty()&&window.switchProject({})&&window.switchProject(root));
    require(scene.id()==key&&scene.entities().size()==1);
    log<<"Guardado convencional y reapertura";
    require(window.switchProject({}));
    auto legacy=temp.filePath("Anterior");
    Entity floor{uuid(),"Piso",{},sample::cube,{{-2,-.0625f,0},{},{4,.125f,4}}};
    Entity plane{uuid(),"Plano",{},sample::plane,{{2.232051f,1,0},{0,0,30},{4,1,4}}};
    Scene fixture(uuid(),{floor,plane});
    fixture.space.supports={
        {uuid(),floor.id,{},"Piso","face",{{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{}},
        {uuid(),plane.id,{},"Plano","face",{{-.5,0,-.5},{-.5,0,.5},{.5,0,.5},{.5,0,-.5}},{}}
    };
    Store::create(legacy,"Anterior");
    {Store old;old.open(legacy);old.saveScene({old.project.id,"Anterior",fixture,{},{},3});}
    auto original=bytes(legacy);
    require(window.switchProject(legacy));
    auto view=window.findChild<Viewport*>();
    action("Superior");emit view->selectionRequested(plane.id);
    action("Anclar");window.findChild<QSpinBox*>("magnetRadius")->setValue(45);
    QApplication::processEvents();
    auto line=view->screenRing({{2.232051,1,0},{1.732051,1,0}});
    auto mouse=[&](QEvent::Type type,QPoint pos){
        QMouseEvent event(type,QPointF(pos),QPointF(view->mapToGlobal(pos)),
            type==QEvent::MouseMove?Qt::NoButton:Qt::LeftButton,
            type==QEvent::MouseButtonRelease?Qt::NoButton:Qt::LeftButton,{});
        QApplication::sendEvent(view,&event);
    };
    mouse(QEvent::MouseButtonPress,line.at(0).toPoint()+QPoint(48,0));
    auto end=line.at(1).toPoint()+QPoint(45,0);
    mouse(QEvent::MouseMove,end);mouse(QEvent::MouseButtonRelease,end);
    require(constructedScene(scene));log<<"Anclaje 3D en v3";
    dialogs.clear();action("Guardar escena");
    log<<dialogs<<window.statusBar()->currentMessage();
    require(dialogs.contains("Copia v4 guardada"));
    auto dirs=QDir(temp.path()).entryList({"Anterior-v4-*"},QDir::Dirs);
    require(dirs.size()==1);
    auto copy=temp.filePath(dirs.first());
    auto saved=bytes(copy);
    dialogs.clear();action("Cubo");action("Guardar escena");
    require(dialogs.empty()&&bytes(copy)!=saved&&bytes(legacy)==original);
    require(window.switchProject({})&&window.switchProject(copy));
    require(scene.entities().size()==3&&constructedScene(scene));
    {Store read;read.open(copy,true);require(read.document(scene.id()).version==4);}
    require(window.switchProject({}));
    log<<"Segundo guardado y reapertura v4. Original intacto.";
    return 0;
}
}


namespace en {
int crossingCheck(MainWindow& w,QStringList& log){
    auto require=[](bool ok){if(!ok)throw std::runtime_error("No se completó el ensayo de cruces");};
    auto wait=[&](auto ready){
        QElapsedTimer clock;clock.start();
        while(!ready()&&clock.elapsed()<30000){
            QApplication::processEvents(QEventLoop::ExcludeUserInputEvents,20);
            QThread::msleep(10);
        }
        require(ready());
    };
    QTemporaryDir temp;require(temp.isValid());
    auto source=QCoreApplication::applicationDirPath()+"/Cruces";
    auto root=temp.path();
    // Copy only the bundled example's active revision. Never write into it.
    require(QFile::copy(source+"/project.json",root+"/project.json"));
    QFile manifest(root+"/project.json");require(manifest.open(QIODevice::ReadOnly));
    auto rows=QJsonDocument::fromJson(manifest.readAll()).object()["scenes"].toArray();
    require(rows.size()==1);
    auto revision=rows.first().toObject()["revision"].toString();
    require(QUuid(revision).toString(QUuid::WithoutBraces)==revision);
    auto file="/"+revision+"/scene.json";
    require(QDir(root).mkdir(revision)&&QFile::copy(source+file,root+file));
    QFile writer(root+"/writer");require(writer.open(QIODevice::NewOnly|QIODevice::WriteOnly));writer.close();
    require(w.switchProject(root));
    w.findChild<QToolButton*>("tacticalToggle")->click();
    auto run=w.findChild<QPushButton*>("tacticalRun");
    auto generated=[&]{return run->text()=="Regenerar";};
    run->click();wait(generated);
    auto report=w.findChild<QLabel*>("motionReport");
    w.findChild<QPushButton*>("motionDiagnostics")->setChecked(true);
    log<<report->text();require(report->text().contains("· 0 pasos directos"));
    auto align=w.findChild<QPushButton*>("alignJunction");require(align->isEnabled());
    align->click();wait(generated);
    log<<report->text();require(report->text().contains("· 16 pasos directos"));
    auto origin=w.findChild<QDoubleSpinBox*>("tacticalX");
    auto value=origin->value();
    require(value!=0&&w.switchProject({})&&w.switchProject(root)&&origin->value()==value);
    log<<"Origen recuperado tras reapertura: "+QString::number(value);
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");require(game);
    auto mode=game->findChild<QPushButton*>("switchMode");
    auto guide=game->findChild<QLabel*>("motionGuide");
    require(mode&&guide&&mode->isEnabled());mode->click();
    wait([&]{return guide->text().contains("destinos");});
    log<<guide->text();require(guide->text().startsWith("125 "));
    mode->click();game->close();
    return 0;
}
}
