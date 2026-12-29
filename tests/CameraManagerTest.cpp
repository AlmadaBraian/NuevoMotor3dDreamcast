#include "editor/Guard.h"
#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "editor/Style.h"
#include "import/Gltf.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::to_string(__LINE__)+" "+#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto scene=interiorDemo();
    MainWindow w(scene);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    QString error;
    auto inspect=[&](auto action){
        QTimer::singleShot(350,&w,[&,action]{
            auto d=qobject_cast<QDialog*>(app.activeModalWidget());
            if(!d){error="Sin administrador";return;}
            try{action(d);}catch(const std::exception& e){error=e.what();d->reject();}
        });
    };
    auto shot=[](QDialog* d,QString name){
        QTest::qWait(200);
        if(qEnvironmentVariableIsSet("EN_MANAGER_CAPTURE"))CHECK(d->grab().save("manager-"+name+".png"));
    };
    auto target=scene.entities()[1].id;
    auto old=scene.entity(target).camera->distance;
    inspect([&](QDialog* d){
        auto selector=d->findChild<QComboBox*>("managedCamera");
        CHECK(selector&&selector->count()>=2);
        auto nav=d->findChild<QListWidget*>("cameraNavigation");
        auto search=d->findChild<QLineEdit*>("cameraSearch");
        CHECK(nav&&search);
        auto advanced=d->findChild<QCheckBox*>("advancedCamera");
        int n=nav->count();advanced->click();CHECK(nav->count()>n);
        auto find=[&](QString key,QString label){
            search->setText(key);
            for(int i=0;i<nav->count();++i){
                auto item=nav->item(i);
                if(item->text().startsWith(label+"\n")){
                    nav->setCurrentItem(item);nav->itemActivated(item);QTest::qWait(40);return true;
                }
            }
            return false;
        };
        CHECK(find("recentrado","Recentrado"));
        CHECK(d->findChild<QComboBox*>("recovery")->isVisible());
        CHECK(d->findChild<QLabel*>("cameraScope")->text().contains("Sesión"));
        shot(d,"entradas");
        CHECK(find("transparencia","Oclusión"));
        shot(d,"visibilidad");
        CHECK(find("inclinacion","Inclinación hacia abajo"));
        CHECK(find("prioridad","Prioridad de modo"));
        CHECK(find("colision","Colisiones"));
        CHECK(find("zoom","Zoom"));
        CHECK(find("distancia","Distancia"));
        CHECK(d->findChild<Viewport*>("cameraPreview")->isVisible());
        CHECK(d->findChild<QDoubleSpinBox*>("cameraDistance")->isVisible());
        search->clear();shot(d,"encuadre");
        int next=selector->findData(QString::fromStdString(target));
        CHECK(next>=0);
        if(next==selector->currentIndex())next=(next+1)%selector->count();
        target=selector->itemData(next).toString().toStdString();
        old=scene.entity(target).camera->distance;
        inspect([&](QDialog* second){
            CHECK(second->findChild<QComboBox*>("managedCamera")->currentData().toString().toStdString()==target);
            auto distance=second->findChild<QDoubleSpinBox*>("cameraDistance");
            CHECK(distance);distance->setValue(old+1);
            second->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        });
        selector->setCurrentIndex(next);
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    if(!error.isEmpty())throw std::runtime_error(error.toStdString());
    CHECK(scene.entity(target).camera->distance==old+1);
    auto run=[&](QString name){for(auto a:w.findChildren<QAction*>())if(a->text()==name){a->trigger();return;}};
    run("Deshacer");CHECK(scene.entity(target).camera->distance==old);
    run("Rehacer");CHECK(scene.entity(target).camera->distance==old+1);
    inspect([&](QDialog* d){
        CHECK(d->findChild<QComboBox*>("managedCamera")->currentData().toString().toStdString()==target);
        d->reject();
    });
    w.findChild<QPushButton*>("cameraInspector")->click();CHECK(error.isEmpty());
    auto path=temp.path()+"/Proyecto";Store::create(path,"Administrador");
    {Store store;store.open(path);store.saveScene({store.project.id,"Prueba",scene,{},{},3});}
    Store loaded;loaded.open(path);CHECK(loaded.document(scene.id()).scene.entity(target).camera->distance==old+1);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
