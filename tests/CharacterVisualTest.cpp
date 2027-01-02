#include "editor/MainWindow.h"
#include "editor/Style.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "import/Gltf.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)

int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);app.setStyleSheet(applicationStyle);
    QTemporaryDir isolated;CHECK(isolated.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,isolated.path());
    auto scene=tacticalDemo();
    MainWindow w(scene);w.resize(1380,840);w.show();w.activateWindow();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    w.findChild<QToolButton*>("tacticalToggle")->click();
    frameTacticalDemo(*v);
    auto change=w.findChild<QPushButton*>("switchMode");
    change->click();
    auto actor=[&](){return v->tactical->character();};
    auto guide=w.findChild<QLabel*>("motionGuide");
    auto list=w.findChild<QComboBox*>("characterModel");
    CHECK(list&&list->count()==1&&!actor());
    auto model=std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog));
    CHECK(model->nodes.size()==2&&model->meshes.size()==1);
    v->registerModel("Vigía",model);
    w.findChild<QPushButton*>("appearanceToggle")->click();
    CHECK(list->count()==2&&list->isVisible());
    list->setCurrentIndex(1);
    CHECK(actor()&&actor()->mesh==model->ref);
    auto id=actor()->id,instance=actor()->instance.id;
    CHECK(!id.empty()&&!instance.empty()&&id!=instance&&instance!=model->ref.resource);
    auto position=actor()->local.position;
    auto visor=v->screenRing({{position[0],1.4,position[2]}}).front();
    CHECK(v->hitsCharacter(*actor(),visor));
    auto frame=v->grabFramebuffer();CHECK(!frame.isNull());
    if(qEnvironmentVariableIsSet("EN_CAPTURE_ACTOR"))frame.save("actor-preview.png");
    auto set=[&](QString field,double value){
        auto edit=w.findChild<QDoubleSpinBox*>("character"+field);CHECK(edit);edit->setValue(value);
    };
    set("Scale",1.3);set("OffsetX",.25);set("OffsetY",.5);set("OffsetZ",-.25);set("RotationY",25);
    CHECK(actor()->local.position==position&&actor()->instance.id==instance);
    CHECK(actor()->instance.offset.scale[0]==1.3f&&actor()->instance.offset.rotationDegrees[1]==25);
    CHECK(actor()->instance.offset.position==Vec3({.25f,.5f,-.25f}));
    CHECK(w.findChild<QDoubleSpinBox*>("motionRadius")->value()==.25);
    CHECK(w.findChild<QDoubleSpinBox*>("motionHeight")->value()==1.75);
    CHECK(frame!=v->grabFramebuffer());
    v->setFocus();CHECK(QTest::qWaitFor([&]{return v->hasFocus();},4000));
    QTest::keyPress(v,Qt::Key_D);
    CHECK(QTest::qWaitFor([&]{return actor()->local.position[0]>position[0];},3000));
    QTest::keyRelease(v,Qt::Key_D);
    CHECK(actor()->local.rotationDegrees[1]==90);
    v->setView(View::Top);
    change->click();
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("destinos");},15000));
    CHECK(actor()&&actor()->id==id&&actor()->instance.id==instance);
    auto play=w.findChild<QCheckBox*>("motionPlay");
    play->setChecked(false);play->setChecked(true);
    CHECK(!guide->text().contains("destinos"));
    // Click the transformed helmet, well outside the original footprint.
    set("OffsetX",1.4);
    auto head=QMatrix4x4(rootModelMatrix(*actor()).data()).map(QVector3D(0,1.4f,0));
    auto pixel=v->screenRing({{head.x(),head.y(),head.z()}}).front().toPoint();
    CHECK(v->rect().contains(pixel));
    QTest::mouseClick(v,Qt::LeftButton,{},pixel);
    CHECK(guide->text().contains("destinos")&&actor()->id==id);
    std::cout<<"PASS viewport click on offset helmet selects actor"<<std::endl;
    set("OffsetX",.25);
    auto point=v->screenRing({{3.5,2,.5}}).front().toPoint();
    QTest::mouseClick(v,Qt::LeftButton,{},point);
    auto confirm=w.findChild<QPushButton*>("motionConfirm");CHECK(confirm->isEnabled());
    confirm->click();
    CHECK(QTest::qWaitFor([&]{return guide->text().contains("Llegaste a Pasarela");},9000));
    CHECK(actor()->local.position==Vec3({3.5f,2,.5f}));
    CHECK(actor()->local.rotationDegrees[1]==90);
    change->click();
    CHECK(actor()&&actor()->id==id&&actor()->instance.id==instance);
    CHECK(actor()->local.position==Vec3({3.5f,2,.5f}));
    auto other=std::make_shared<StaticModel>(readGltf(QString(MODELS_DIR)+"/Faro.glb",sample::catalog));
    v->registerModel("Faro",other);CHECK(list->count()==3&&actor()->instance.id==instance);
    list->setCurrentIndex(2);
    CHECK(actor()->mesh==other->ref&&actor()->instance.id!=instance&&actor()->id==id);
    CHECK(actor()->local.position==Vec3({3.5f,2,.5f}));
    list->setCurrentIndex(0);CHECK(!actor());
    list->setCurrentIndex(1);CHECK(actor()->id==id);
    v->resetModels();CHECK(!actor()&&list->count()==1);
    CHECK(scene.entities().empty());
    std::cout<<"PASS rendering, model selection, offsets, facing, support and identity"<<std::endl;
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}