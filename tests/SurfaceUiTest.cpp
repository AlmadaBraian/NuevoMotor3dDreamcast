#include "editor/MainWindow.h"
#include "scene/SampleScene.h"
#include "editor/Viewport.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define VERIFY(x) if(!(x)){std::cerr<<#x<<std::endl;return 1;}
int main(int argc,char** argv){
    QApplication app(argc,argv);
    auto scene=sample::makeScene();
    MainWindow w(scene);
    w.show();
    VERIFY(QTest::qWaitForWindowExposed(&w))
    auto run=[&](QString label){
        for(auto a:w.findChildren<QAction*>())if(a->text()==label){a->trigger();return;}
    };
    auto panel=[&](QString op,bool regen=false){
        QTimer::singleShot(0,[=]{
            auto dlg=QApplication::activeModalWidget();
            auto click=[&](QString text){
                for(auto b:dlg->findChildren<QPushButton*>())if(b->text()==text){b->click();return;}
            };
            if(regen){
                dlg->findChild<QComboBox*>()->setCurrentIndex(1);
                QTimer::singleShot(0,[]{
                    if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                        box->button(QMessageBox::Yes)->click();
                });
            }
            click("Generar cara");
            click(op);
            if(dlg->isVisible())dlg->close();
        });
        w.findChild<QToolButton*>("spatial")->click();
    };
    auto view=w.findChild<Viewport*>();
    auto plane=scene.entities()[0];plane.mesh=sample::plane;
    plane.instance.offset.position={0,2,0};
    VERIFY(view->candidate(plane,false).at(0)[1]==2)
    plane.instance.offset.rotationDegrees={30,45,0};
    auto slope=view->candidate(plane,false);
    VERIFY(slope.size()==4&&slope[0][1]!=slope[1][1])
    VERIFY(view->candidate(scene.entities()[1],true).size()==4)
    try{view->candidate(scene.entities()[1],false);return 2;}catch(const std::exception&){}
    auto& data=scene.space.supports;
    panel("Cancelar");
    VERIFY(data.empty())
    panel("Confirmar");
    VERIFY(data.size()==1&&data[0].source=="face"&&data[0].anchor==scene.entities()[0].id)
    auto id=data[0].id;
    run("Deshacer");VERIFY(data.empty())
    run("Rehacer");VERIFY(data.size()==1&&data[0].id==id)
    panel("Confirmar",true);
    VERIFY(data.size()==1&&data[0].id==id)
    run("Duplicar con descendientes");
    VERIFY(data.size()==2&&data[1].id!=id&&data[0].anchor!=data[1].anchor)
    run("Deshacer");
    QTimer::singleShot(0,[]{
        if(auto d=qobject_cast<QInputDialog*>(QApplication::activeModalWidget()))d->accept();
    });
    run("Eliminar");
    VERIFY(data.size()==1&&data[0].anchor.empty()&&scene.entities().size()==3)
    run("Deshacer");VERIFY(data[0].id==id&&!data[0].anchor.empty())
    std::cout<<"PASS generation, cancel, regeneration, duplicate, detach, undo, redo\n";
}
