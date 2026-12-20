#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QApplication>
#include <QAction>
#include <QFileDialog>
#include <QInputDialog>
#include <QLabel>
#include <QPushButton>
#include <QStatusBar>
#include <QTimer>
#include <QListWidget>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>
using namespace en;
int main(int argc,char** argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);
    app.setStyleSheet(applicationStyle);
    QTemporaryDir tmp;
    if(!tmp.isValid())return 1;
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    QString root=tmp.path()+"/Proyecto";
    if(argc>1)root=argv[1];
    else{
        Store::create(root,"Escenario");
        Store::create(root+"/Assets","Modelos",true);
        Store s;s.open(root);s.link(root+"/Assets");
    }
    Scene scene("test",{});
    MainWindow w(scene);
    w.resize(1280,760);w.show();
    if(!QTest::qWaitForWindowExposed(&w))return 2;
    auto trigger=[&](QString prefix){
        for(auto* a:w.findChildren<QAction*>())if(a->text().startsWith(prefix)){
            a->trigger();
            return true;
        }
        return false;
    };
    auto selectPath=[&](QString action,QString path){
        QTimer::singleShot(0,&w,[path]{
            auto* dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
            if(!dialog)return;
            dialog->setDirectory(QFileInfo(path).absolutePath());
            dialog->selectFile(QFileInfo(path).fileName());
            static_cast<QDialog*>(dialog)->accept();
        });
        return trigger(action) && !w.findChild<QWidget*>("catalogManager");
    };
    auto save=[&](QString name,QString result){
        if(!name.isNull())QTimer::singleShot(0,&w,[name]{
            auto* dialog=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if(dialog){dialog->setTextValue(name);dialog->accept();}
        });
        w.statusBar()->clearMessage();
        return trigger("Guardar proyecto") && w.statusBar()->currentMessage().startsWith(result)
            && !w.findChild<QWidget*>("catalogManager");
    };
    if(argc==1){
        const auto fresh=tmp.path()+"/Nuevo";
        if(!selectPath("Nuevo proyecto",fresh)||!QFile::exists(fresh+"/project.json"))return 10;
        if(!save("Nuevo","No hay cambios pendientes."))return 11;
        if(!save("Renombrado","Proyecto guardado correctamente."))return 12;
        trigger("Cerrar proyecto");
        Store owner;owner.open(fresh);
        if(owner.project.name!="Renombrado" || !owner.project.writable)return 13;
        if(!selectPath("Abrir proyecto",fresh+"/project.json") ||
           !save({},"Proyecto de solo lectura."))return 14;
        trigger("Cerrar proyecto");
    }
    if(!selectPath("Abrir proyecto",root+"/project.json"))return 15;
    if(argc==1){
        if(!save("Puerto nuevo","Proyecto guardado correctamente."))return 16;
        Store reader;reader.open(root,true);
        if(reader.project.name!="Puerto nuevo" || reader.project.catalogs.size()!=2)return 17;
        if(!save("   ","No se pudo guardar el proyecto."))return 18;
    }
    if(!trigger("Administrar catálogos"))return 19;
    auto* manager=w.findChild<QWidget*>("catalogManager");
    if(!manager||!QTest::qWaitForWindowExposed(manager)||manager->findChild<QTreeWidget*>()->topLevelItemCount()!=2)return 3;
    auto* tree=manager->findChild<QTreeWidget*>();
    for(int i=0;i<tree->columnCount();++i)
        if(tree->columnWidth(i)<tree->fontMetrics().horizontalAdvance(tree->headerItem()->text(i))+14)return 20;
    auto click=[&](QString name){
        for(auto* button:manager->findChildren<QPushButton*>())
            if(button->text()==name){button->click();return true;}
        return false;
    };
    auto* row=tree->topLevelItem(1);
    tree->setCurrentItem(row);
    if(!click("Usar para importar") || !manager->findChild<QLabel*>("importDestination")->text()
        .contains(row->text(0)+" · "+row->text(4)))return 21;
    auto dir=qEnvironmentVariable("EN_CAPTURE");
    if(!dir.isEmpty()&&!manager->grab().save(dir+"/catalogos.png"))return 4;
    if(!click("Cerrar")||manager->isVisible())return 22;
    QTest::keyClick(&w,Qt::Key_B,Qt::ControlModifier);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Biblioteca")a->trigger();
    auto* panel=w.findChild<QWidget*>("library");
    if(!panel||!QTest::qWaitForWindowExposed(panel))return 5;
    auto* list=panel->findChild<QListWidget*>();
    if(list->count()!=(argc>1?6:4))return 6;
    if(argc>1){
        auto* view=w.findChild<Viewport*>();
        auto* item=list->item(4);
        QTest::mouseClick(list->viewport(),Qt::LeftButton,{},list->visualItemRect(item).center());
        QTest::mouseClick(view,Qt::LeftButton,{},view->rect().center());
        if(scene.entities().size()!=1)return 9;
        view->frameSelection();
        QTest::qWait(200);
    }
    if(!dir.isEmpty()&&(!panel->grab().save(dir+"/biblioteca.png")||!w.grab().save(dir+"/editor.png")))return 7;
    return w.findChild<Viewport*>()->ready()?0:8;
}