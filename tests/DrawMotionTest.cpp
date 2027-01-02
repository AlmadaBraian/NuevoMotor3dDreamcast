#include "editor/MainWindow.h"
#include "editor/Style.h"
#include "editor/Viewport.h"
#include "editor/Tactical.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
#include <iomanip>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)

static void draw(bool snap,int drift,bool anchor=false,bool gap=false,bool byEdge=false,QString shot={}){
    Scene scene(QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),{});
    MainWindow w(scene);w.resize(1380,820);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    auto action=[&](QString text){
        for(auto a:w.findChildren<QAction*>())if(a->text()==text){a->trigger();return;}
        throw std::runtime_error(text.toStdString());
    };
    action("Nueva escena");
    CHECK(scene.entities().empty()&&scene.space.supports.empty());
    action("Superior");if(snap)action("Ajuste");
    QTest::qWait(100);
    auto click=[&](double x,double z,int dx=0,int dy=0){
        auto pt=v->screenRing({{x,0,z}}).front().toPoint()+QPoint(dx,dy);
        CHECK(v->rect().contains(pt));
        QTest::mouseClick(v,Qt::LeftButton,{},pt);
    };
    auto rectangle=[&](double x,double end,int dx){
        action("Dibujar superficie");
        click(x,-1,dx);click(end,-1);click(end,1);click(x,1,dx);
        QTest::keyClick(v,Qt::Key_Return);
    };
    auto& floors=scene.space.supports;
    rectangle(-3,0,0);CHECK(floors.size()==1);
    if(anchor)action("Anclar");
    if(!byEdge){
    action("Dibujar rampa");
    click(0,0,drift);click(2,0,anchor&&!snap?5:0,drift);
    QTimer::singleShot(0,[]{
        auto d=QApplication::activeModalWidget();
        if(d)if(auto b=d->findChild<QDialogButtonBox*>()){
            auto ok=b->button(QDialogButtonBox::Ok);
            if(ok->isEnabled())ok->click();else b->button(QDialogButtonBox::Cancel)->click();
        }
    });
    click(1,1);
    CHECK(floors.size()==2);
    }
    auto setHeight=[&](double y){
    bool chosen=false;
    for(auto button:w.findChildren<QToolButton*>())if(button->text().startsWith("Cota ·")){
        auto menu=button->menu();
        menu->popup(button->mapToGlobal(QPoint{}));
        QTest::qWait(30);
        auto edit=menu->actions().first();menu->close();
        QTimer::singleShot(0,[y]{
            auto dlg=qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            if(dlg){dlg->setDoubleValue(y);dlg->accept();}
        });
        edit->trigger();chosen=true;break;
    }
    CHECK(chosen);
    };
    setHeight(2);
    if(gap&&!snap)action("Anclar");
    rectangle(gap&&snap?3:2,4,gap&&!snap?7:drift);
    if(byEdge){
        CHECK(floors.size()==2);
        setHeight(0);
        action("Ajuste");
        action("Rampa por borde");QTest::qWait(90);
        auto accept=w.findChild<QPushButton*>("rampAccept");
        CHECK(accept&&!accept->isEnabled());
        click(0,-1,3,2);click(0,1,-3,-2);
        auto pt=v->screenRing({{2,0,0}}).front().toPoint();
        QMouseEvent move(QEvent::MouseMove,pt,v->mapToGlobal(pt),Qt::NoButton,Qt::NoButton,Qt::NoModifier);
        QApplication::sendEvent(v,&move);
        CHECK(v->draft&&!accept->isEnabled());
        click(2,0,2,1);CHECK(accept->isEnabled());
        auto edit=[&](QString name,QString value){
            auto f=w.findChild<QLineEdit*>("ramp"+name);CHECK(f&&f->isEnabled());
            f->setFocus();f->selectAll();QTest::keyClicks(f,value);QTest::keyClick(f,Qt::Key_Return);
        };
        auto anchored=[&]{
            return v->draft&&v->draft->points[0]==floors[0].points[1]&&v->draft->points[3]==floors[0].points[2];
        };
        CHECK(anchored());
        edit("Length","3");edit("Direction","0");edit("EndY","1.25");
        CHECK(anchored()&&v->draft->points[1][0]==3&&v->draft->points[1][1]==1.25);
        auto copyHeight=w.findChild<QComboBox*>("rampHeight");
        QTest::keyClick(copyHeight,Qt::Key_End);
        CHECK(anchored()&&v->draft->points[1][0]==3&&v->draft->points[1][1]==2);
        auto target=w.findChild<QComboBox*>("rampTarget");
        QTest::keyClick(target,Qt::Key_End);
        CHECK(anchored()&&v->draft->points[1]==floors[1].points[0]&&v->draft->points[2]==floors[1].points[3]);
        CHECK(w.findChild<QLineEdit*>("rampWidth")->text()=="2");
        CHECK(w.findChild<QLineEdit*>("rampLength")->text()=="2");
        CHECK(w.findChild<QLineEdit*>("rampStartY")->text()=="0");
        CHECK(w.findChild<QLineEdit*>("rampEndY")->text()=="2");
        CHECK(floors.size()==2);
        if(!shot.isEmpty()){
            frameTacticalDemo(*v);QTest::qWait(180);
            auto fb=v->grabFramebuffer();auto image=w.grab();QPainter painter(&image);
            painter.drawImage(v->mapTo(&w,QPoint{}),fb);painter.end();CHECK(image.save(shot));
            action("Superior");
        }
        QTest::keyClick(v,Qt::Key_Escape);CHECK(!v->draft&&floors.size()==2);
        action("Rampa por borde");
        auto source=w.findChild<QComboBox*>("rampSource");
        QTest::keyClick(source,Qt::Key_Down);QTest::keyClick(source,Qt::Key_Down);
        QTest::keyClick(target,Qt::Key_End);CHECK(anchored());
        edit("Width","1.5");CHECK(v->draft&&v->draft->points[3][2]==.5);
        QTest::keyClick(target,Qt::Key_Home);QTest::keyClick(target,Qt::Key_End);
        CHECK(!accept->isEnabled()&&!v->draft);
        edit("Width","2");QTest::keyClick(target,Qt::Key_End);CHECK(anchored());
        accept->click();CHECK(floors.size()==3);
        action("Deshacer");CHECK(floors.size()==2);
        action("Rehacer");CHECK(floors.size()==3);
        std::cout<<"PASS fixed edge, live preview, numerical length, angle, height, destination, undo"<<std::endl;
    }
    CHECK(floors.size()==3);
    auto ramp=byEdge?2:1,deck=byEdge?1:2;
    if(gap&&!snap){
        double separation=floors[2].points[0][0]-floors[1].points[1][0];
        CHECK(separation>0&&separation<.1);
        std::cout<<"gap metres="<<separation<<std::endl;
    }
    std::cout<<"snap="<<snap<<" drift="<<drift<<" anchor="<<anchor<<" gap="<<gap<<std::endl;
    for(auto& s:floors){
        for(auto& p:s.points)std::cout<<std::setprecision(17)<<p[0]<<","<<p[1]<<","<<p[2]<<" ";
        std::cout<<std::endl;
    }
    auto prep=prepareCertified(scene,"test",{1,1});
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto result=generate(frame,prep,stop);
    auto graph=buildNetwork(prep,result,assess(prep,result,stop),{.25,1.75,45,1,std::sqrt(2.),true,true,{}},stop);
    for(auto& layer:result.layers){
        std::cout<<(layer.owner.surface==floors[ramp].id?"ramp ":"floor ")<<layer.cells.size()<<" ";
        for(auto& d:layer.status.diagnostics)std::cout<<d.consequence<<" ";
    }
    auto route=graph.route({floors[0].id,{-2,0}},{floors[deck].id,{3,0}});
    std::cout<<"route="<<route.size()<<std::endl;
    CHECK(result.status.ready());
    CHECK(prep.at(ramp).ready());
    for(auto& layer:result.layers)if(layer.owner.surface==floors[ramp].id){
        CHECK(layer.cells.size()>=4);
        for(auto& cell:layer.cells)CHECK(known(cell.height));
    }
    if((snap||anchor)&&!gap){
        CHECK(route.size()==6);
        CHECK(floors[0].points[1]==floors[ramp].points[0]);
        CHECK(floors[0].points[2]==floors[ramp].points[3]);
        CHECK(floors[ramp].points[1]==floors[deck].points[0]);
        CHECK(floors[ramp].points[2]==floors[deck].points[3]);
    }else if(gap||drift)CHECK(route.empty());
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    w.findChild<QPushButton*>("tacticalRun")->click();
    auto status=w.findChild<QLabel*>("tacticalStatus");
    CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},15000));
    std::cout<<status->text().toStdString()<<std::endl;
    CHECK(!status->text().contains("PARCIAL"));
    if(snap||anchor){
        auto guide=w.findChild<QLabel*>("motionGuide");
        auto confirm=w.findChild<QPushButton*>("motionConfirm");
        w.findChild<QPushButton*>("motionSelect")->click();
        click(3.5,.5);
        if(gap){CHECK(!confirm->isEnabled());return;}
        CHECK(confirm->isEnabled()&&guide->text().contains("5 pasos"));
        click(3.5,.5);
        CHECK(QTest::qWaitFor([&]{return guide->text().contains("Y = 1.");},7000));
        CHECK(QTest::qWaitFor([&]{return guide->text().contains("Llegaste")&&guide->text().contains("Y = 2");},7000));
        std::cout<<"PASS manual crossing"<<std::endl;
    }
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);
    draw(true,0,true,false,true,argc>1?QString::fromLocal8Bit(argv[1]):QString());
    draw(false,2);draw(false,2,true);draw(true,2,true);draw(true,0,true,true);draw(false,2,true,true);
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
