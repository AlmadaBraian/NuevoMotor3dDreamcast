#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include "scene/Spatial.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define TEST71(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void press(QString text){
    auto dlg=QApplication::activeModalWidget();
    if(!dlg)return;
    for(auto b:dlg->findChildren<QPushButton*>())if(b->text()==text){b->click();return;}
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);app.setStyleSheet(applicationStyle);
    QTemporaryDir dir;
    TEST71(dir.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,dir.path());
    auto cube=sample::makeScene().entities().front();
    cube.local={{0,.5f,-2.25f},{},{1,1,1}};
    Scene scene(QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),{cube});
    MainWindow w(scene);w.resize(1350,820);w.show();
    TEST71(QTest::qWaitForWindowExposed(&w));
    auto view=w.findChild<Viewport*>();
    TEST71(view&&view->ready());
    auto run=[&](QString name){
        for(auto a:w.findChildren<QAction*>())if(a->text()==name){a->trigger();return;}
        throw std::runtime_error(name.toStdString());
    };
    auto shot=[&](QWidget* widget,QString file){
        if(argc<3)return;
        QTest::qWait(140);
        auto path=QString::fromLocal8Bit(argv[2])+"/"+file;
        if(widget==&w){
            TEST71(view->grabFramebuffer().save(path+"-visor.png"));
            TEST71(widget->screen()->grabWindow(widget->winId()).save(path+".png"));
        }else TEST71(widget->grab().save(path+".png"));
    };
    auto at=[&](double x,double z){return view->screenRing({{x,0,z}}).first().toPoint();};
    auto click=[&](double x,double z){QTest::mouseClick(view,Qt::LeftButton,{},at(x,z));};
    auto move=[&](QPoint p,Qt::MouseButtons buttons={}){
        QMouseEvent e(QEvent::MouseMove,p,view->mapToGlobal(p),Qt::NoButton,buttons,Qt::NoModifier);
        QApplication::sendEvent(view,&e);
    };
    auto key=[&](Qt::Key k){QTest::keyClick(view,k);};
    auto& data=scene.space.supports;
    view->setView(View::Top);
    run("Dibujar superficie");
    click(-2,-1);click(2,1);click(-2,1);click(2,-1);
    key(Qt::Key_Return);shot(&w,"05-conflicto");TEST71(data.empty());key(Qt::Key_Escape);
    run("Dibujar superficie");
    click(-2,-1);click(2,-1);click(2,1);click(0,0);click(-2,1);
    key(Qt::Key_Backspace);click(-2,1);
    QTest::mouseDClick(view,Qt::LeftButton,{},at(-2,1));
    TEST71(data.size()==1&&data[0].points.size()==5);
    auto concave=data[0].id;
    run("Deshacer");TEST71(data.empty());run("Rehacer");TEST71(data.at(0).id==concave);
    run("Deshacer");
    std::cout<<"PASS invalid, cancel, concave, double click, backspace, history"<<std::endl;
    run("Ajuste");run("Dibujar superficie");
    click(-3.05,-2.1);click(-1,-2);click(-1,2);click(-3,2);key(Qt::Key_Return);
    TEST71(data.at(0).points[0][0]==-3);
    auto first=data.at(0).id;
    auto drag=[&](QPoint a,QPoint b,bool cancel){
        QTest::mousePress(view,Qt::LeftButton,{},a);
        move(b,Qt::LeftButton);
        if(cancel)key(Qt::Key_Escape);
        QTest::mouseRelease(view,Qt::LeftButton,{},b);
    };
    drag(at(-3,-2),at(-2,-2),true);TEST71(data.at(0).points[0][0]==-3);
    drag(at(-3,-2),at(-1,-2),false);TEST71(data.at(0).points[0][0]==-3);
    drag(at(-3,-2),at(-2.2,-2),false);TEST71(data.at(0).points[0][0]==-2);
    run("Deshacer");TEST71(data.at(0).points[0][0]==-3&&data[0].id==first);
    run("Rehacer");TEST71(data[0].points[0][0]==-2);run("Deshacer");
    run("Ajuste");
    run("Dibujar hueco");
    click(-2.5,-1.5);click(-1.5,-1.5);click(-1.5,-.55);click(-2.5,-.55);key(Qt::Key_Return);
    auto hole=data.at(0).cuts.at(0).id;
    drag(at(-2.5,-1.5),at(-2.6,-1.4),false);
    TEST71(data[0].cuts[0].id==hole&&data[0].cuts[0].points[0][0]<-2.55);
    std::cout<<"PASS snapped vertex, invalid drag, cancel, drag hole, UUID"<<std::endl;
    run("Ajuste");run("Dibujar rampa");
    click(-1,0);click(1,0);move(at(0,1));
    shot(&w,"01-rampa");
    QTimer::singleShot(0,[]{
        auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if(!d)return;
        auto fields=d->findChildren<QLineEdit*>();
        fields.last()->setText("1.5");
        d->accept();
    });
    click(0,1);
    TEST71(data.size()==2&&data[1].points[1][1]==2&&std::abs(data[1].points[0][2])==.75);
    run("Ajuste");run("Dibujar exclusión");
    click(-.5,-.4);click(.4,-.4);click(.4,.4);key(Qt::Key_Return);
    auto& region=data.at(1).cuts.at(0);
    TEST71(!region.hole);
    auto exclusion=region.id;
    for(auto p:region.points)TEST71(std::abs(p[1]-p[0]-1)<1e-7);
    drag(at(-.5,-.4),at(-.6,-.25),false);
    TEST71(data.at(1).cuts[0].points[0][0]<-.55&&data[1].cuts[0].id==exclusion);
    std::cout<<"PASS ramp, numeric width, inclined exclusion, drag"<<std::endl;
    auto bar=w.findChild<QToolBar*>("spatialTools");
    QList<QToolButton*> planes;
    for(auto b:bar->findChildren<QToolButton*>())if(b->text().startsWith("Cota"))planes<<b;
    TEST71(!planes.empty());
    auto menu=planes.first()->menu();menu->aboutToShow();
    QTimer::singleShot(0,[]{
        if(auto d=qobject_cast<QInputDialog*>(QApplication::activeModalWidget())){d->setDoubleValue(2);d->accept();}
    });
    menu->actions().first()->trigger();
    run("Ajuste");run("Dibujar superficie");
    click(1,-2);click(3,-2);click(3,2);click(1,2);key(Qt::Key_Return);
    TEST71(data.at(2).points[0][1]==2);
    run("Dibujar superficie");
    click(-3,-2);click(-1,-2);click(-1,2);click(-3,2);key(Qt::Key_Return);
    TEST71(data.size()==4);
    QTimer::singleShot(50,[]{
        if(auto m=qobject_cast<QMenu*>(QApplication::activePopupWidget())){
            m->setActiveAction(m->actions().first());QTest::keyClick(m,Qt::Key_Return);
        }
    });
    click(-2,1);
    drag(at(-3,2),at(-2,2),false);
    TEST71(data[0].points[3][0]==-2&&data[3].points[3][0]==-3);
    run("Deshacer");run("Deshacer");TEST71(data.size()==3);
    run("Entidades");run("Ajuste");
    QTimer::singleShot(0,[]{press("Generar cara");press("Confirmar");});
    w.findChild<QToolButton*>("spatial")->click();
    TEST71(data.size()==4&&data[3].anchor==cube.id&&data[3].source=="face");
    auto face=data[3].id;
    run("Seleccionar superficies");click(0,-2.25);
    run("Dibujar hueco");click(-.25,-2.5);click(.25,-2.5);click(0,-2.05);key(Qt::Key_Return);
    TEST71(data[3].cuts.size()==1&&data[3].id==face);
    for(auto p:data[3].cuts[0].points)TEST71(std::abs(p[1]-.5)<1e-6);
    run("Deshacer");
    std::cout<<"PASS overlap, selected height, cube generation and local coordinates"<<std::endl;
    view->setView(View::Perspective);
    run("Dibujar superficie");
    auto before=view->camera().values();
    QTest::mousePress(view,Qt::LeftButton,Qt::AltModifier,{120,120});
    QTest::mouseRelease(view,Qt::LeftButton,Qt::AltModifier,{150,146});
    TEST71(view->camera().values()!=before&&data.size()==4);
    run("Mover");TEST71(scene.entity(cube.id).local.position==cube.local.position);
    view->resetCamera();auto cam=view->camera();cam.restore({0,.75f,0,-22,33,10});view->restoreCamera(cam);
    run("Seleccionar superficies");
    shot(&w,"02-escenario");
    QTimer::singleShot(0,[&]{
        auto d=QApplication::activeModalWidget();
        d->findChild<QPlainTextEdit*>()->setFocus();
        d->findChild<QPlainTextEdit*>()->selectAll();
        shot(d,"03-inspector");
        auto box=d->findChild<QComboBox*>();
        box->showPopup();shot(box->view()->window(),"04-lista");box->hidePopup();
        press("Cancelar");
    });
    w.findChild<QToolButton*>("spatial")->click();
    QString root=argc>1?QString::fromLocal8Bit(argv[1]):dir.path()+"/example";
    Store::create(root,"Terrazas");
    {Store s;s.open(root);s.saveScene({s.project.id,"Dos plataformas",scene});}
    Store s;s.open(root);
    auto& d=s.document(scene.id());
    TEST71(d.version==2&&d.scene.space.supports.size()==4);
    TEST71(d.scene.space.supports[3].id==face&&d.scene.space.supports[0].cuts[0].id==hole);
    validate(d.scene);
    std::cout<<"PASS camera, tools, persistence and reopen"<<std::endl;
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}
