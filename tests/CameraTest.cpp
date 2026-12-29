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
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto scene=tacticalDemo();
    MainWindow w(scene);w.resize(1400,820);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto view=w.findChild<Viewport*>();
    auto original=view->camera().values();
    auto action=[&](QString title){
        for(auto a:w.findChildren<QAction*>())if(a->text()==title){a->trigger();return;}
        throw std::runtime_error(title.toStdString());
    };
    w.findChild<QAction*>("cameraSet")->trigger();
    CHECK(scene.entities().size()==3);
    auto saved=scene;
    auto first=scene.entities()[0].id;
    CHECK(scene.entity(first).camera->style==CameraStyle::Fixed);
    auto root=temp.path()+"/Test";
    auto save=[&](QString path){
        Store::create(path,"Cámaras CAM-1");
        Store s;s.open(path);
        s.saveScene({s.project.id,"Patio y pasarela",saved,{},{},3});
    };
    if(qEnvironmentVariableIsSet("EN_CAMERA_SAMPLE"))save(qEnvironmentVariable("EN_CAMERA_SAMPLE"));
    save(root);
    {
        auto path=temp.path()+"/Legacy";
        Store::create(path,"Anterior");
        Store old;old.open(path);
        old.saveScene({old.project.id,"Patio",tacticalDemo()});
        auto d=old.document(scene.id());CHECK(d.version==2);
        d.version=3;d.scene=saved;
        bool blocked=false;
        try{old.saveScene(d);}catch(const std::exception&){blocked=true;}
        CHECK(blocked&&old.document(scene.id()).version==2);
        old.saveScene(d,true);
        CHECK(old.document(scene.id()).version==3);
        CHECK(QDir(path).entryList({"backup-*.json"},QDir::Files).size()==1);
    }
    {
        Store s;s.open(root);CHECK(s.manifest.state.writable);
        auto d=s.document(scene.id());CHECK(d.version==3&&d.scene.entities().size()==3);
        CHECK(d.scene.entity(first).name==scene.entity(first).name);
        auto items=d.scene.entities();
        CHECK(items[1].camera->assigned[0]&&items[2].camera->ortho&&items[2].camera->assigned[1]);
        auto update=[&]{d.scene=Scene(scene.id(),items);d.scene.space=scene.space;s.saveScene(d);};
        auto reject=[&]{
            bool failed=false;try{update();}catch(const std::exception&){failed=true;}CHECK(failed);
        };
        items[1].camera->target=scene.id();reject();
        items[1].camera->target=first;
        items[0].camera->assigned[0]=true;reject();
        items[0].camera->assigned[0]=false;update();
        auto copy=s.duplicate(scene.id(),"Segunda");
        CHECK(copy.version==3&&copy.scene.entities()[1].camera->target==copy.scene.entities()[0].id);
        CHECK(copy.scene.entities()[0].id!=first);
        s.saveScene(copy);
    }
    {Store s;s.open(root);CHECK(s.document(scene.id()).scene.entities()[1].camera->target==first);}
    auto spot=view->screenRing({{0,0,0}}).front().toPoint()+QPoint(105,45);
    CHECK(view->cameraGuides(nullptr,spot)==scene.entities()[1].id);
    QTest::mouseClick(view,Qt::LeftButton,{},spot);
    CHECK(w.findChild<QLabel*>("name")->text().contains("Seguimiento"));
    action("Duplicar con descendientes");
    CHECK(scene.entities().size()==4&&scene.entities().back().id!=first);
    CHECK(!scene.entities().back().camera->assigned[0]);
    action("Deshacer");CHECK(scene.entities().size()==3);
    action("Rehacer");CHECK(scene.entities().size()==4);
    action("Eliminar");CHECK(scene.entities().size()==3);
    w.findChild<QAction*>("addCamera")->trigger();
    CHECK(scene.entities().size()==4);
    auto id=scene.entities().back().id;
    bool inspected=false;
    QTimer::singleShot(200,&w,[&]{
        auto d=w.findChild<QDialog*>("cameraDialog");if(!d)return;
        auto box=d->findChild<QDialogButtonBox*>();
        auto ok=box->button(QDialogButtonBox::Ok);
        d->findChild<QPushButton*>("alignCamera")->click();
        d->findChild<QComboBox*>("projection")->setCurrentIndex(1);
        d->findChild<QComboBox*>("cameraStyle")->setCurrentIndex(1);
        d->findChild<QComboBox*>("cameraTarget")->setCurrentIndex(1);
        auto presets=d->findChild<QComboBox*>("framingPreset");
        auto camera=d->findChild<Viewport*>("cameraPreview");
        bool frames=presets&&presets->count()==4;
        const double expected[][2]={{0,90},{45,35.264},{90,0},{0,28}};
        for(int i=0;frames&&i<4;++i){
            presets->setCurrentIndex(i);
            auto pose=camera->camera();
            frames=std::abs(pose.values()[3]-expected[i][0])<.01&&
                std::abs(pose.values()[4]-expected[i][1])<.01&&
                pose.projection(1)(3,3)==(i==3?0:1)&&
                d->findChild<QComboBox*>("cameraStyle")->currentIndex()==1&&
                d->findChild<QComboBox*>("cameraTarget")->currentIndex()==1;
        }
        if(!frames){d->reject();return;}
        presets->setCurrentIndex(1);
        d->findChild<QCheckBox*>("useFree")->setChecked(true);
        auto nearField=d->findChild<QDoubleSpinBox*>("nearClip");
        nearField->setValue(900);
        bool blocked=!ok->isEnabled();
        nearField->setValue(.2);
        auto preview=d->findChild<Viewport*>("cameraPreview");
        if(qEnvironmentVariableIsSet("EN_CAMERA_CAPTURE")){
            d->grab().save("cam1-inspector.png");
            preview->grabFramebuffer().save("cam1-preview.png");
        }
        inspected=blocked&&ok->isEnabled()&&preview->camera().projection(1)(3,3)==1;
        if(inspected)ok->click();else d->reject();
    });
    w.findChild<QPushButton*>("cameraInspector")->click();
    CHECK(inspected&&scene.entity(id).camera->ortho&&scene.entity(id).camera->target==first);
    CHECK(scene.entity(id).camera->assigned[0]&&!scene.entities()[1].camera->assigned[0]);
    CHECK(!scene.entity(first).camera->ortho&&view->camera().values()==original);
    action("Deshacer");CHECK(!scene.entity(id).camera->ortho);
    action("Deshacer");CHECK(scene.entities().size()==3);
    auto model=std::make_shared<StaticModel>(readGltf(QCoreApplication::applicationDirPath()+"/Vigia.glb",sample::catalog));
    view->registerModel("Vigía",model);
    w.findChild<QToolButton*>("tacticalToggle")->click();
    w.findChild<QComboBox*>("characterModel")->setCurrentIndex(1);
    w.findChild<QCheckBox*>("freeMode")->setChecked(true);
    auto actor=view->tactical->character();CHECK(actor);
    auto start=*actor;
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto gv=game->findChild<Viewport*>("gameViewport");
    CHECK(gv->gameCamera->active().style==CameraStyle::Follow);
    CHECK(gv->tactical->character()&&gv->tactical->character()->id==start.id);
    CHECK(gv->tactical->character()->local.position==start.local.position);
    if(qEnvironmentVariableIsSet("EN_CAMERA_CAPTURE"))gv->grabFramebuffer().save("cam1-free.png");
    game->findChild<QPushButton*>("switchMode")->click();
    CHECK(QTest::qWaitFor([&]{return gv->gameCamera->tactical;},20000));
    CHECK(gv->gameCamera->active().style==CameraStyle::Orbit&&gv->camera().projection(1)(3,3)==1);
    CHECK(gv->tactical->character()&&gv->tactical->character()->id==start.id);
    auto destination=gv->screenRing({{3.5,2,.5}}).front().toPoint();
    QTest::mouseClick(gv,Qt::LeftButton,{},destination);
    auto confirm=game->findChild<QPushButton*>("motionConfirm");
    CHECK(confirm->isEnabled());confirm->click();
    CHECK(QTest::qWaitFor([&]{return game->findChild<QLabel*>("motionGuide")->text().contains("Llegaste");},12000));
    auto landed=gv->tactical->character()->local.position;
    CHECK(landed[0]==3.5f&&landed[1]==2);
    if(qEnvironmentVariableIsSet("EN_CAMERA_CAPTURE"))gv->grabFramebuffer().save("cam1-grid.png");
    gv->gameCamera->zoom(1);CHECK(gv->gameCamera->active().vertical<11);
    game->findChild<QPushButton*>("switchMode")->click();
    CHECK(!gv->gameCamera->tactical);
    CHECK(gv->tactical->character()->local.position==landed&&gv->tactical->character()->id==start.id);
    game->close();
    CHECK(view->camera().values()==original&&scene.entities()[2].camera->size==11);
    // Exercise actual UI authoring, target picking, saving and reopening.
    Scene opened("empty",{});
    MainWindow author(opened);author.resize(1400,820);author.show();
    CHECK(QTest::qWaitForWindowExposed(&author)&&author.switchProject(root));
    auto trigger=[&](QString title){
        for(auto a:author.findChildren<QAction*>())if(a->text()==title){a->trigger();return;}
        throw std::runtime_error(title.toStdString());
    };
    CHECK(opened.entities().size()==3);
    trigger("Cubo");
    auto cube=opened.entities().back().id;
    author.findChild<QAction*>("addCamera")->trigger();
    auto fresh=opened.entities().back().id;
    bool picked=false;
    QTimer::singleShot(350,&author,[&]{
        auto dialog=author.findChild<QDialog*>("cameraDialog");if(!dialog)return;
        auto preview=dialog->findChild<Viewport*>("cameraPreview");
        dialog->findChild<QComboBox*>("cameraStyle")->setCurrentIndex(2);
        auto pixel=preview->screenRing({{0,0,0}}).front().toPoint();
        QTest::mouseClick(preview,Qt::LeftButton,{},pixel);
        picked=dialog->findChild<QComboBox*>("cameraTarget")->currentData().toString().toStdString()==cube;
        dialog->findChild<QCheckBox*>("useTactical")->setChecked(true);
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    author.findChild<QPushButton*>("cameraInspector")->click();
    CHECK(picked&&opened.entity(fresh).camera->target==cube);
    trigger("Guardar escena");
    CHECK(!author.windowTitle().contains(" *"));
    trigger("Cerrar proyecto");
    CHECK(author.switchProject(root));
    CHECK(opened.entity(fresh).camera->target==cube&&opened.entity(fresh).camera->assigned[1]);
    CHECK(!opened.entities()[2].camera->assigned[1]);
    std::cout<<"PASS CAM-1"<<std::endl;
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
