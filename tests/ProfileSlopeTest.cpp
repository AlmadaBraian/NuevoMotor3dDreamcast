#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::grid;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void flatCases(const Scene& original){
    auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
    std::atomic_bool stop{false};
    auto test=[&](double start,double height,bool reverse){
        auto copy=original;
        auto& flat=copy.space.supports[1].points;
        flat={{start,height,-1},{2,height,-1},{2,height,2},{start,height,2}};
        if(reverse)std::reverse(flat.begin(),flat.end());
        auto input=prepareCertified(copy,"test",{1,1});
        auto g=generate(frame,input,stop);
        auto net=buildNetwork(input,g,assess(input,g,stop),{.25,1.75,45,1,std::sqrt(2.),true,true,{}},stop);
        auto a=input[0].owner.surface,b=input[1].owner.surface;
        auto pair=net.junctions.find({a,b});
        if(start==0&&height==0){
            CHECK(pair!=net.junctions.end()&&pair->second.passages==7);
            CHECK(net.route({a,{-2,0}},{b,{1,0}}).size()==4);
            CHECK(net.route({b,{1,0}},{a,{-2,0}}).size()==4);
        }else{
            CHECK(net.route({a,{-2,0}},{b,{1,0}}).empty());
            if(start<=0){
                CHECK(pair!=net.junctions.end());
                auto& reasons=pair->second.obstacles;
                CHECK(std::any_of(reasons.begin(),reasons.end(),[&](auto& why){
                    return why.find(start<0?"superposición":"alturas distintas")!=std::string::npos;
                }));
            }
        }
    };
    test(0,0,false);test(0,0,true);test(.01,0,false);test(0,.01,false);
    test(-.25,0,false);test(-.25,0,true);
    std::cout<<"PASS horizontal joints, reverse winding, gap, step and overlap"<<std::endl;
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    QTemporaryDir isolated;
    if(!isolated.isValid())return 2;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    app.setStyleSheet(applicationStyle);
    Scene scene(QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),{});
    MainWindow w(scene);w.resize(1380,850);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    auto action=[&](QString name){
        for(auto a:w.findChildren<QAction*>())if(a->text()==name){a->trigger();return;}
        throw std::runtime_error(name.toStdString());
    };
    auto click=[&](double x,double z){
        auto px=v->screenRing({{x,0,z}}).front().toPoint();
        CHECK(v->rect().contains(px));QTest::mouseClick(v,Qt::LeftButton,{},px);
    };
    action("Nueva escena");action("Superior");action("Ajuste");
    action("Dibujar superficie");click(-3,-1);click(0,-1);click(0,2);click(-3,2);
    QTest::keyClick(v,Qt::Key_Return);action("Anclar");action("Rampa por borde");
    auto source=w.findChild<QComboBox*>("rampSource");
    QTest::keyClick(source,Qt::Key_Down);QTest::keyClick(source,Qt::Key_Down);
    auto edit=[&](QString name,QString value){
        auto field=w.findChild<QLineEdit*>("ramp"+name);CHECK(field&&field->isEnabled());
        field->setFocus();field->selectAll();QTest::keyClicks(field,value);QTest::keyClick(field,Qt::Key_Return);
    };
    edit("Length","2");edit("Direction","0");edit("EndY","3");
    w.findChild<QPushButton*>("rampAccept")->click();
    CHECK(scene.space.supports.size()==2);
    flatCases(scene);
    for(auto p:scene.space.supports[1].points)std::cout<<p[0]<<" "<<p[1]<<" "<<p[2]<<std::endl;
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QCheckBox*>("motionPlay")->setChecked(true);
    auto status=w.findChild<QLabel*>("tacticalStatus"),report=w.findChild<QLabel*>("motionReport");
    auto slope=w.findChild<QDoubleSpinBox*>("motionSlope");
    auto diagnose=w.findChild<QPushButton*>("motionDiagnostics");
    diagnose->setChecked(true);
    for(auto button:w.findChildren<QPushButton*>())if(button->text()=="Perfil y reglas de paso")button->click();
    auto apply=w.findChild<QPushButton*>("applyProfile");
    auto select=w.findChild<QPushButton*>("motionSelect");
    auto confirm=w.findChild<QPushButton*>("motionConfirm");
    for(QString value:QStringList{"45","56","56.309","56.310","57","60","89","90","44"}){
        double limit=value.toDouble();
        slope->setFocus();slope->selectAll();QTest::keyClicks(slope,QString::number(limit).replace(".",slope->locale().decimalPoint()));QTest::keyClick(slope,Qt::Key_Return);
        CHECK(slope->value()==limit);
        CHECK(!confirm->isEnabled());
        CHECK(!status->text().contains("casillas"));
        if(limit==45)w.findChild<QPushButton*>("tacticalRun")->click();
        else apply->click();
        CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},12000));
        std::cout<<"max "<<slope->value()<<" "<<report->text().toStdString()<<std::endl;
        bool valid=limit>=56.310;
        CHECK(report->text().contains("56.309932"));
        CHECK(report->text().contains("Máximo aplicado "+QString::number(limit)+"°"));
        CHECK(report->text().contains(valid?"6 de 6":"0 de 6"));
        CHECK(report->text().contains(valid?"7 pasos directos":"0 pasos directos"));
        CHECK(report->text().contains("supera el límite")!=valid);
        select->click();click(1.5,.5);
        CHECK(confirm->isEnabled()==valid);
        if(limit==57){
            confirm->click();
            auto guide=w.findChild<QLabel*>("motionGuide");
            CHECK(QTest::qWaitFor([&]{return guide->text().contains("Llegaste a Rampa");},7000));
            click(-1.5,.5);CHECK(confirm->isEnabled());confirm->click();
            CHECK(QTest::qWaitFor([&]{return guide->text().contains("Llegaste a Superficie");},7000));
        }
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
