#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>

using namespace en;
#define REQUIRE(x) do{if(!(x))throw std::runtime_error("Fallo en linea "+std::to_string(__LINE__));}while(false)
static void answer(QMessageBox::StandardButton button){
    QTimer::singleShot(0,[button]{
        auto* dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if(dialog)dialog->button(button)->click();
    });
}
static void name(QString value){
    QTimer::singleShot(0,[value]{
        auto* dialog=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if(dialog){dialog->setTextValue(value);dialog->accept();}
    });
}
static QByteArray bytes(QString path){
    QFile f(path);REQUIRE(f.open(QIODevice::ReadOnly));return f.readAll();
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);app.setStyleSheet(applicationStyle);
    QTemporaryDir temp; REQUIRE(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto root=argc>1?QString::fromLocal8Bit(argv[1]):temp.path()+"/Proyecto";
    if(argc==1)Store::create(root,"Prueba");
    Scene scene("test",{});
    MainWindow w(scene);
    w.resize(1320,790);w.show();
    REQUIRE(QTest::qWaitForWindowExposed(&w)&&w.switchProject(root));
    auto trigger=[&](QString text){
        for(auto* a:w.findChildren<QAction*>())if(a->text()==text){a->trigger();return;}
        throw std::runtime_error(text.toStdString());
    };
    auto manager=[&]{
        trigger("Administrar escenas…");
        auto* m=w.findChild<QWidget*>("sceneManager");
        REQUIRE(m&&QTest::qWaitForWindowExposed(m));return m;
    };
    auto click=[](QWidget* m,QString text){
        for(auto* b:m->findChildren<QPushButton*>())if(b->text()==text){b->click();return;}
        throw std::runtime_error(text.toStdString());
    };
    auto* viewport=w.findChild<Viewport*>();
    auto manifest=root+"/project.json";
    if(argc>1){
        auto dir=qEnvironmentVariable("EN_CAPTURE");
        auto before=bytes(manifest);
        auto* m=manager();
        auto* tree=m->findChild<QTreeWidget*>();
        REQUIRE(tree->topLevelItemCount()==3);
        if(!dir.isEmpty())REQUIRE(m->grab().save(dir+"/escenas.png"));
        for(int i=0;i<3;i++){
            m=manager();
            tree->setCurrentItem(tree->topLevelItem(i));
            click(m,"Abrir");
            QTest::qWait(350);
            REQUIRE(scene.entities().size()==size_t(i==0?6:i==1?2:3));
            REQUIRE(viewport->ready() && !w.statusBar()->currentMessage().contains("sin resolver"));
            if(!dir.isEmpty())REQUIRE(w.grab().save(dir+"/escena"+QString::number(i+1)+".png"));
        }
        REQUIRE(w.close() && bytes(manifest)==before);
        return 0;
    }
    auto dirty=[&]{return w.windowTitle().contains(" *");};
    name("Taller");trigger("Nueva escena");
    auto key=scene.id();
    {Store disk;disk.open(root,true);REQUIRE(disk.document(key).version==4);}
    REQUIRE(!dirty()&&w.windowTitle().contains("Taller"));
    trigger("Cubo");REQUIRE(dirty());
    trigger("Guardar escena");REQUIRE(!dirty());
    REQUIRE(!w.findChild<QWidget*>("sceneManager")&&!w.findChild<QWidget*>("catalogManager"));
    auto snapshot=bytes(manifest);
    auto first=scene.entities().front().id;
    trigger("Esfera");trigger("Deshacer");REQUIRE(!dirty());
    trigger("Rehacer");REQUIRE(dirty());
    answer(QMessageBox::Cancel);trigger("Cerrar escena");
    REQUIRE(scene.id()==key&&dirty()&&scene.entities().size()==2);
    answer(QMessageBox::Discard);trigger("Cerrar escena");
    REQUIRE(scene.id()!=key&&!dirty()&&bytes(manifest)==snapshot);
    auto* m=manager();auto* tree=m->findChild<QTreeWidget*>();
    tree->setCurrentItem(tree->topLevelItem(0));click(m,"Abrir");
    REQUIRE(scene.id()==key&&scene.entities().size()==1&&scene.entities()[0].id==first);
    trigger("Plano");answer(QMessageBox::Save);trigger("Cerrar escena");
    REQUIRE(scene.id()!=key&&!dirty()&&bytes(manifest)!=snapshot);
    m=manager();tree->setCurrentItem(tree->topLevelItem(0));click(m,"Abrir");
    REQUIRE(scene.entities().size()==2);
    trigger("Cilindro");
    auto last=scene.entities().back().id;
    for(auto* check:w.findChildren<QCheckBox*>())
        if(check->text()=="Visible"||check->text()=="Bloqueada")check->click();
    name("Prueba 2");trigger("Guardar proyecto… (sin escena)");
    REQUIRE(dirty()&&w.statusBar()->currentMessage().contains("sin guardar"));
    trigger("Guardar todo");
    {Store reader;reader.open(root,true);auto& document=reader.document(key);
     REQUIRE(document.hidden.count(last)&&document.locked.count(last));}
    REQUIRE(!dirty()&&!m->isVisible()&&!w.findChild<QWidget*>("catalogManager"));
    auto second=bytes(manifest);
    trigger("Superior");trigger("Cuadrícula");trigger("Ajuste");
    REQUIRE(!dirty());
    trigger("Cerrar proyecto");
    REQUIRE(w.switchProject(root));
    REQUIRE(scene.id()==key&&scene.entities().size()==3&&viewport->camera().mode()==View::Top);
    REQUIRE(w.findChild<QAction*>("snap")->isChecked()&&!w.findChild<QAction*>("grid")->isChecked());
    REQUIRE(!dirty()&&second==bytes(manifest));
    for(auto* check:w.findChildren<QCheckBox*>()){
        if(check->text()=="Visible")REQUIRE(check->isEnabled()&&!check->isChecked());
        if(check->text()=="Bloqueada")REQUIRE(check->isEnabled()&&check->isChecked());
    }
    trigger("Deshacer");REQUIRE(scene.entities().size()==3);
    m=manager();tree=m->findChild<QTreeWidget*>();
    name("Sala");click(m,"Renombrar");REQUIRE(scene.id()==key&&w.windowTitle().contains("Sala"));
    name("Copia");click(m,"Duplicar");REQUIRE(tree->topLevelItemCount()==2);
    tree->setCurrentItem(tree->topLevelItem(1));
    answer(QMessageBox::Yes);click(m,"Eliminar");REQUIRE(tree->topLevelItemCount()==1);
    m->close();
    trigger("Esfera");
    QFile external(manifest);REQUIRE(external.open(QIODevice::Append));external.write(" ");external.close();
    auto conflict=bytes(manifest);
    answer(QMessageBox::Save);REQUIRE(!w.close());
    REQUIRE(scene.id()==key&&dirty()&&scene.entities().size()==4&&bytes(manifest)==conflict);
    REQUIRE(w.statusBar()->currentMessage().startsWith("No se pudo guardar"));
    answer(QMessageBox::Discard);REQUIRE(w.close());
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
