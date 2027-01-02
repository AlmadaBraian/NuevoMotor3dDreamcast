#include "editor/MainWindow.h"
#include "editor/Tactical.h"
#include "import/Gltf.h"
#include "scene/SampleScene.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)

static void exercise(double shift,bool split,bool figures=false){
    Scene scene(QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),{});
    MainWindow w(scene);w.resize(1390,840);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    auto action=[&](QString text){
        for(auto a:w.findChildren<QAction*>())if(a->text()==text){a->trigger();return;}
        throw std::runtime_error(text.toStdString());
    };
    auto click=[&](double x,double z,int offset=0){
        auto pt=v->screenRing({{x,0,z}}).front().toPoint()+QPoint(offset,offset);
        CHECK(v->rect().contains(pt));
        QTest::mouseClick(v,Qt::LeftButton,{},pt);
    };
    auto spin=[&](QString name,double value){
        auto field=w.findChild<QDoubleSpinBox*>(name);CHECK(field);field->setValue(value);
    };
    action("Nueva escena");action("Superior");action("Ajuste");spin("interval",.25);
    CHECK(scene.entities().empty()&&scene.space.supports.empty());
    auto finish=[&](double x,double z,bool cancel=false,bool rotate=false){
        bool valid=false;
        QTimer::singleShot(0,[&]{
            auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if(!dlg)return;
            if(rotate){
                dlg->findChild<QLineEdit*>("figureAngle")->setText("37");
                dlg->findChild<QLineEdit*>("figureWidth")->setText("2.5");
                dlg->findChild<QLineEdit*>("figureY")->setText("3");
            }
            auto ok=dlg->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok);
            valid=ok->isEnabled();
            if(cancel||!valid)dlg->reject();else ok->click();
        });
        click(x,z);CHECK(valid);
    };
    if(figures){
        action("Cuadrado");click(-3,-1);finish(-1,0,true);
        CHECK(scene.space.supports.empty());
        click(-3,-1);finish(-1,0,false,true);
        CHECK(scene.space.supports.size()==1);
        auto r=scene.space.supports[0].points;
        CHECK(r[0][1]==3&&r[1][0]-r[0][0]==r[3][2]-r[0][2]);
        CHECK(r[1][2]-r[0][2]==r[0][0]-r[3][0]);
        CHECK(std::abs(std::hypot(r[1][0]-r[0][0],r[1][2]-r[0][2])-2.5)<1e-6);
        action("Deshacer");CHECK(scene.space.supports.empty());
        action("Rehacer");CHECK(scene.space.supports.at(0).points==r);
        action("Deshacer");
        action("Rectángulo");click(-3,-1);finish(0,1);
        CHECK(scene.space.supports.at(0).points==Ring({{-3,0,-1},{0,0,-1},{0,0,1},{-3,0,1}}));
        action("Anclar");action("Cuadrado");click(0,-1,3);finish(2,0);
        CHECK(scene.space.supports.at(1).points.front()==scene.space.supports[0].points[1]);
        action("Deshacer");action("Anclar");
    }else{
        action("Dibujar superficie");
        click(-3,-1);click(shift,-1);
        if(split){click(shift,-.5);click(shift,.5);}
        click(shift,1);click(-3,1);QTest::keyClick(v,Qt::Key_Return);
    }
    for(auto button:w.findChildren<QToolButton*>())if(button->text().startsWith("Cota ·")){
        auto menu=button->menu();menu->popup(button->mapToGlobal(QPoint{}));QTest::qWait(30);
        auto edit=menu->actions().first();menu->close();
        QTimer::singleShot(0,[]{
            auto dlg=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if(dlg){dlg->setDoubleValue(2);dlg->accept();}
        });
        edit->trigger();break;
    }
    if(figures){
        action("Rectángulo");click(2,-1);finish(4.5,1);
    }else{
        action("Dibujar superficie");
        click(shift+2,-1);click(4.5,-1);click(4.5,1);click(shift+2,1);
        QTest::keyClick(v,Qt::Key_Return);
    }
    auto& floors=scene.space.supports;
    CHECK(floors.size()==2);
    action("Ajuste");action("Anclar");action("Rampa por borde");QTest::qWait(80);
    // Choose the initial edge in the inspector for ordinary ramps.
    auto source=w.findChild<QComboBox*>("rampSource");
    QTest::keyClick(source,Qt::Key_Down);QTest::keyClick(source,Qt::Key_Down);
    if(split){
        auto z=w.findChild<QLineEdit*>("rampBZ");
        z->setFocus();z->selectAll();QTest::keyClicks(z,"1");QTest::keyClick(z,Qt::Key_Return);
    }
    QTest::keyClick(w.findChild<QComboBox*>("rampTarget"),Qt::Key_End);
    w.findChild<QPushButton*>("rampAccept")->click();
    CHECK(floors.size()==3);
    const auto& r=floors[2].points;
    CHECK(r[0]==floors[0].points[1]&&r[3]==floors[0].points[floors[0].points.size()-2]);
    CHECK(r[1]==floors[1].points[0]&&r[2]==floors[1].points[3]);
    auto prep=prepareCertified(scene,"test",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto result=generate(frame,prep,stop);
    auto net=buildNetwork(prep,result,assess(prep,result,stop),{.25,1.75,45,1,std::sqrt(2.),true,true,{}},stop);
    Address a{floors[0].id,{-2,0}},b{floors[1].id,{3,0}};
    std::cout<<"shift="<<shift<<" split="<<split<<" ready="<<result.status.ready()<<" nodes="<<net.places.size()
             <<" reachable="<<net.reachable(a).size()<<" route="<<net.route(a,b).size()<<" back="<<net.route(b,a).size()<<std::endl;
    for(auto& [id,reason]:net.refused)std::cout<<id.second.i<<","<<id.second.j<<" "<<reason<<std::endl;
    CHECK(result.status.ready());
    CHECK(net.junctions.at({a.first,floors[2].id}).level);
    CHECK(net.junctions.at({b.first,floors[2].id}).level);
    if(shift==.25){
        auto checked=assess(prep,result,stop);
        Walker profile{.251,1.75,45,1,std::sqrt(2.),true,true,{}};
        CHECK(buildNetwork(prep,result,checked,profile,stop).route(a,b).empty());
        profile.radius=.25;profile.join=false;
        auto disabled=buildNetwork(prep,result,checked,profile,stop);
        CHECK(disabled.route(a,b).empty()&&!disabled.junctions.at({a.first,floors[2].id}).canAlign);
        profile.join=true;profile.slope=44;
        CHECK(buildNetwork(prep,result,checked,profile,stop).route(a,b).empty());
    }
    if(shift==.5){
        CHECK(net.route(a,b).empty()&&net.route(b,a).empty());
    }else{
        CHECK(net.reachable(a).count(b)&&net.reachable(b).count(a));
        CHECK(net.route(a,b).size()==6&&net.route(b,a).size()==6);
        CHECK(net.junctions.at({a.first,floors[2].id}).passages>0);
        CHECK(net.junctions.at({b.first,floors[2].id}).passages>0);
    }
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    spin("motionSpeed",4);
    auto status=w.findChild<QLabel*>("tacticalStatus"),guide=w.findChild<QLabel*>("motionGuide");
    w.findChild<QPushButton*>("tacticalRun")->click();
    CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},12000));
    Uuid actorId;
    if(figures){
        auto model=std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog));
        v->registerModel("Vigía",model);
        w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);
        CHECK(v->tactical->character());
        actorId=v->tactical->character()->id;
    }
    w.findChild<QPushButton*>("motionSelect")->click();
    click(3.5,.5);
    std::cout<<status->text().toStdString()<<" "<<guide->text().toStdString()<<std::endl;
    auto confirm=w.findChild<QPushButton*>("motionConfirm");
    if(shift==.5){
        CHECK(!confirm->isEnabled());
        auto reason=w.findChild<QLabel*>("motionReport")->text();
        std::cout<<reason.toStdString()<<std::endl;
        CHECK(reason.contains("centros vecinos")&&reason.contains("75 %"));
        CHECK(reason.contains("cobertura 1/2"));
        auto align=w.findChild<QPushButton*>("alignJunction");
        CHECK(align->isEnabled());align->click();
        CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},12000));
        CHECK(w.findChild<QDoubleSpinBox*>("tacticalMinimum")->value()==75);
        CHECK(w.findChild<QDoubleSpinBox*>("motionRadius")->value()==.25);
        w.findChild<QPushButton*>("motionSelect")->click();
        click(4,.5);
    }
    auto travel=[&](QString y){
        CHECK(confirm->isEnabled());confirm->click();
        CHECK(QTest::qWaitFor([&]{return guide->text().contains("Y = 1.");},5000));
        CHECK(QTest::qWaitFor([&]{return guide->text().contains("Llegaste")&&guide->text().contains(y);},5000));
        std::cout<<guide->text().toStdString()<<std::endl;
    };
    travel("Y = 2 m");
    click(shift==.5?-1:-1.5,.5);travel("Y = 0 m");
    if(figures){
        w.activateWindow();
        auto change=w.findChild<QPushButton*>("switchMode");
        CHECK(change&&change->isVisible());
        change->click();
        CHECK(guide->text().contains("X -1.500"));
        CHECK(QTest::qWaitFor([&]{return v->hasFocus();},4000));
        for(auto key:{Qt::Key_D,Qt::Key_A}){
            QTest::keyPress(v,key);
            CHECK(QTest::qWaitFor([&]{return guide->text().contains("Rampa");},6000));
            CHECK(QTest::qWaitFor([&]{return guide->text().contains(key==Qt::Key_D?"Y 2.000":"Y 0.000")&&
                guide->text().contains("Rectángulo");},6000));
            QTest::keyRelease(v,key);
            auto actor=v->tactical->character();
            CHECK(actor&&actor->id==actorId);
            CHECK(actor->local.rotationDegrees[1]==(key==Qt::Key_D?90:-90));
            CHECK(actor->local.position[1]==(key==Qt::Key_D?2:0));
            std::cout<<"Free: "<<guide->text().toStdString()<<std::endl;
            change->click();
            CHECK(QTest::qWaitFor([&]{return guide->text().contains("destinos");},10000));
            change->click();
            CHECK(guide->text().contains(key==Qt::Key_D?"X 2.500":"X -0.500"));
        }
    }
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);
    exercise(0,false,true);exercise(0,true);exercise(.25,false);exercise(.5,false);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
