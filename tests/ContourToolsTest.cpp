#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "editor/Tactical.h"
#include "scene/Spatial.h"
#include "grid/Motion.h"
#include "grid/Access.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void test(QString root){
    QTemporaryDir dir;CHECK(dir.isValid());
    auto path=(root.isEmpty()?dir.path():root)+"/Taller";
    auto scene=tacticalDemo();
    if(root.isEmpty()){
        Store::create(path,"Prueba");
        Store s;s.open(path);s.saveScene({s.project.id,"Patio",scene,{},{},5});
    }
    MainWindow w(scene);CHECK(w.switchProject(path));
    w.resize(1500,890);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();auto bar=w.findChild<QToolBar*>("spatialTools");
    CHECK(bar&&bar->isMovable()&&bar->isFloatable());
    auto cmd=[&](QString id){auto a=w.findChild<QAction*>(id);CHECK(a);a->trigger();};
    auto action=[&](QString label){
        for(auto a:w.findChildren<QAction*>())if(a->text()==label){a->trigger();return;}
        throw std::runtime_error(label.toStdString());
    };
    auto click=[&](double x,double z){
        auto pt=v->screenRing({{x,0,z}}).front().toPoint();
        CHECK(v->rect().contains(pt));QTest::mouseClick(v,Qt::LeftButton,{},pt);
    };
    auto shot=[&](QString name){
        QTest::qWait(230);
        if(!root.isEmpty())CHECK(w.screen()->grabWindow(w.winId()).save(root+"/Capturas/"+name+".png"));
    };
    for(auto group:{"surfaceTools","rampTools","holeTools","exclusionTools","editTools"}){
        auto b=bar->findChild<QToolButton*>(group);CHECK(b&&b->menu()&&b->menu()->defaultAction()&&!b->icon().isNull());
    }
    auto viewMenu=w.findChild<QMenu*>("viewMenu");
    CHECK(viewMenu->actions().contains(bar->toggleViewAction()));
    bar->toggleViewAction()->trigger();CHECK(bar->isHidden());bar->toggleViewAction()->trigger();
    action("Dibujar rampa");QTest::qWait(100);
    int visible=0;
    for(auto b:bar->findChildren<QToolButton*>())if(b->text().startsWith("Cota")||b->text().startsWith("Fin ·"))visible+=b->isVisible();
    CHECK(visible==2);
    action("Entidades");v->setView(View::Top);QTest::qWait(200);
    auto count=scene.entities().size();
    auto& supports=scene.space.supports;
    auto n=supports.size();
    double x=root.isEmpty()?-2.:1.;
    auto select=[&]{
        action("Seleccionar superficies");click(x,1.25);
    };
    auto profile=[&](QString name,double start,double z,double width){
        std::cout<<name.toStdString()<<std::endl;
        action(name);click(start,z);
        bool accepted=false;
        QTimer::singleShot(0,&w,[&]{
            auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if(!d)return;
            for(auto pair:QList<QPair<QString,double>>{{"X",start},{"Z",z},{"Width",width},{"Length",width}})
                if(auto f=d->findChild<QLineEdit*>("figure"+pair.first))f->setText(QString::number(pair.second));
            auto ok=d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok);
            accepted=ok->isEnabled();if(accepted)ok->click();else d->reject();
        });
        click(start+width,z+width);QTest::qWait(40);CHECK(accepted&&scene.entities().size()==count);
    };
    if(root.isEmpty()){
        for(QString shape:{"Rectángulo","Cuadrado","Triángulo","Círculo","Elipse","Polígono regular","Trapecio","Semicírculo"}){
            profile(shape,x,1,.75);CHECK(supports.size()==n+1);
            auto repeat=bar->findChild<QToolButton*>("surfaceTools");
            CHECK(repeat->menu()->defaultAction()->text()==shape);
            repeat->click();CHECK(bar->findChild<QLabel*>("activeSpatial")->text()==shape);
            QTest::keyClick(v,Qt::Key_Escape);action("Deshacer");CHECK(supports.size()==n);
            for(bool hole:{true,false}){
                select();auto before=supports.front().cuts.size();
                profile((hole?"Hueco · ":"Exclusión · ")+shape,x,1,.75);
                CHECK(supports.front().cuts.size()==before+1&&supports.front().cuts.back().hole==hole);
                action("Deshacer");CHECK(supports.front().cuts.size()==before);
            }
        }
    }
    auto index=root.isEmpty()?0:1;
    select();profile("Hueco · Rectángulo",x,1,.75);
    auto id=supports.at(index).cuts.back().id;CHECK(supports.at(index).cuts.back().hole);
    action("Deshacer");action("Rehacer");CHECK(supports.at(index).cuts.back().id==id);
    auto a=v->screenRing({{x,0,1}}).front().toPoint(),b=a+QPoint(5,5);
    QTest::mousePress(v,Qt::LeftButton,{},a);QTest::mouseMove(v,b);QTest::mouseRelease(v,Qt::LeftButton,{},b);
    CHECK(evaluated(scene,supports.at(index)).cuts.back().points.front()[0]!=x);
    action("Deshacer");CHECK(evaluated(scene,supports.at(index)).cuts.back().points.front()[0]==x);
    profile("Exclusión · Círculo",x+1.25,1,.75);
    CHECK(!supports.at(index).cuts.back().hole);
    auto cut=supports.at(index).cuts.back().id;
    if(root.isEmpty()){
        using namespace en::grid;
        auto prepared=prepareCertified(scene,"demo",{1,1});
        Walker walker{.1,1.75,45,1,1.414,true,true,{}};
        Exploration motion(prepared,walker);
        auto patio=prepared.front().owner.surface;
        CHECK(motion.place(patio,.5,1.5));
        CHECK(!motion.place(patio,-1.5,1.5)&&!motion.place(patio,-.5,1.5));
        std::atomic_bool cancel{false};
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        auto grid=generate(frame,prepared,cancel);
        auto map=assess(prepared,grid,cancel);
        auto exclusion=map.cells.find({patio,{-1,1}});
        CHECK(exclusion!=map.cells.end()&&exclusion->second.center==CenterAccess::Blocked);
        auto gap=map.cells.find({patio,{-2,1}});
        CHECK(gap==map.cells.end()||gap->second.center!=CenterAccess::Clear);
        for(auto target:{id,cut}){
            auto total=supports[0].cuts.size();
            QTimer::singleShot(0,&w,[&]{
                auto dlg=QApplication::activeModalWidget();if(!dlg)return;
                auto controls=dlg->findChildren<QComboBox*>();
                controls.at(0)->setCurrentIndex(1);
                auto combo=controls.at(3);
                auto pos=combo->findText(QString::fromStdString(target),Qt::MatchContains);
                if(pos<1){dlg->close();return;}
                combo->setCurrentIndex(pos);
                QTimer::singleShot(0,[]{
                    if(auto confirm=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                        confirm->button(QMessageBox::Yes)->click();
                });
                for(auto b:dlg->findChildren<QPushButton*>())if(b->text()=="Eliminar"){b->click();break;}
                if(dlg->isVisible())dlg->close();
            });
            w.findChild<QToolButton*>("spatial")->click();
            CHECK(supports[0].cuts.size()+1==total&&scene.entities().size()==count);
            action("Deshacer");CHECK(supports[0].cuts.size()==total);
        }
    }
    action("Guardar escena");action("Entidades");
    cmd("views4");v->setView(View::Perspective);
    auto size=static_cast<QWidget*>(v)->size();
    auto pane=[&](int i){QTest::mouseClick(v,Qt::MiddleButton,{},QPoint(size.width()*(1+2*(i%2))/4,size.height()*(1+2*(i/2))/4));};
    pane(1);action("Alámbrico");pane(2);action("Sólido");pane(0);
    shot("Horizontal");cmd("barVertical");shot("Vertical");CHECK(bar->orientation()==Qt::Vertical);
    if(!root.isEmpty()){
        auto folder=root+"/Taller";
        CHECK(!w.property("readOnly").toBool());
        CHECK(QFileInfo::exists(folder+"/writer"));
    }
    CHECK(w.close());
    MainWindow restart(scene);restart.show();QTest::qWait(150);
    CHECK(restart.findChild<QToolBar*>("spatialTools")->orientation()==Qt::Vertical);
    auto states=restart.findChild<Viewport*>()->workspace()["views"].toList();
    CHECK(states[1].toMap()["style"].toInt()==2&&states[2].toMap()["style"].toInt()==1);
    restart.findChild<QAction*>("barDefault")->trigger();
    CHECK(restart.findChild<QToolBar*>("spatialTools")->orientation()==Qt::Horizontal);
    restart.close();
    Store saved;saved.open(path,true);
    auto& region=saved.project.scenes.front().scene.space.supports.at(index).cuts;
    CHECK(region.back().id==cut&&!region.back().hole&&region[region.size()-2].id==id);
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);QTemporaryDir dir;CHECK(dir.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,dir.path());
    test(qEnvironmentVariable("EN_CUTS11"));return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
