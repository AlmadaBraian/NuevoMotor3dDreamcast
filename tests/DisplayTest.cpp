#include "editor/Tracking.h"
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
    auto scene=advancedCameraDemo();
    input::Profiles profiles;auto& screens=profiles.displays;screens.active=1;
    CHECK(input::decode(input::encode(profiles)).displays.encode()==screens.encode());
    auto p=screens.list[0];CHECK(p.frame({1600,900})==QRect(200,0,1200,900));
    CHECK(p.safe(QRect(0,0,100,100),0)==QRect(5,5,90,90));
    CHECK(p.pixel()==1&&p.scale(4./3)>1.3);
    p.width=720;CHECK(p.pixel()<1&&p.frame({1600,900}).width()==1200);
    p.policy=3;CHECK(p.frame({1600,900}).height()==675);
    p.policy=4;CHECK(p.scale(21./9)<1);
    auto bad=screens;bad.list[0].y=0;bool rejected=false;
    try{Displays::read(bad.encode());}catch(const std::exception&){rejected=true;}CHECK(rejected);
    for(bool ortho:{false,true}){
        GameCamera r;r.active()=authoredCamera(scene,scene.entities()[2]);r.active().vertical=ortho?8:0;
        auto b=r;r.advance(scene,0,1,1);b.advance(scene,0,1,2);
        CHECK(r.tracks[0].ready&&b.tracks[0].ready&&b.tracks[0].zoom<=r.tracks[0].zoom);
        CHECK(b.tracks[0].span>0);
        Viewport v(scene);v.resize(640,480);v.restoreCamera(r.pose());
        auto base=v.displayMatrix();v.frameScale=2;auto changed=v.displayMatrix();
        CHECK((base.row(0)-changed.row(0)*2).length()<.0001);
        CHECK((base.row(1)-changed.row(1)*2).length()<.0001);
    }
    auto save=[&](QString folder){
        Store::create(folder,"CAM-8");Store store;store.open(folder);store.saveInputs(input::encode(profiles));
        store.saveScene({store.project.id,"Encuadres sobre el patio",scene,{},{},3});
    };
    auto path=temp.path()+"/Proyecto";save(path);
    MainWindow w(scene);w.resize(1400,850);w.show();CHECK(QTest::qWaitForWindowExposed(&w)&&w.switchProject(path));
    auto editor=w.findChild<Viewport*>();CHECK(editor->gameSettings.inputs.displays.active==1);
    auto pose=editor->camera().values();
    auto manifest=[&]{QFile f(path+"/project.json");CHECK(f.open(QIODevice::ReadOnly));return f.readAll();};
    auto before=manifest();QString error;
    QTimer::singleShot(350,&w,[&]{
        auto d=qobject_cast<QDialog*>(app.activeModalWidget());if(!d){error="Sin administrador";return;}
        try{
            auto nav=d->findChild<QListWidget*>("cameraNavigation");
            auto rows=nav->findItems("Visualización",Qt::MatchStartsWith);CHECK(!rows.empty());
            nav->setCurrentItem(rows.first());nav->itemActivated(rows.first());
            d->findChild<QComboBox*>("profileA")->setCurrentIndex(0);
            d->findChild<QComboBox*>("profileB")->setCurrentIndex(5);
            QTest::qWait(400);
            auto a=d->findChild<Viewport*>("cameraPreview");auto b=d->findChild<Viewport*>("comparisonPreview");
            CHECK(a->isVisible()&&b->isVisible()&&a->frameScale>1&&b->frameScale<1);
            for(auto v:{a,b}){
                auto img=v->grabFramebuffer();CHECK(!img.isNull());
                int surface=0;
                for(int y=0;y<img.height();++y)for(int x=0;x<img.width();++x){
                    auto rgb=img.pixel(x,y);surface+=qGreen(rgb)>qRed(rgb)+30;
                }
                if(qEnvironmentVariableIsSet("EN_CAM8_CAPTURE")){
                    img.save(v==a?"viewA.png":"viewB.png");
                    std::cerr<<"pixels "<<surface<<" supports "<<scene.space.supports.size()<<std::endl;
                }
                CHECK(surface>30);
            }
            if(qEnvironmentVariableIsSet("EN_CAM8_CAPTURE"))CHECK(d->grab().save("cam8.png"));
        }catch(const std::exception& ex){error=ex.what();}
        d->reject();
    });
    w.findChild<QPushButton*>("gameSettings")->click();
    if(!error.isEmpty())throw std::runtime_error(error.toStdString());
    CHECK(manifest()==before&&editor->camera().values()==pose);
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto v=game->findChild<Viewport*>("gameViewport");auto box=game->findChild<QComboBox*>("gameProfile");
    CHECK(v&&box&&box->currentIndex()==2);
    auto player=v->gameCamera->player;
    for(int i:{1,2,3,4,5}){
        box->setCurrentIndex(i);game->resize(1250+30*i,730+10*i);QTest::qWait(90);
        auto host=v->parentWidget();auto area=screens.list[i-1].frame(host->size());
        CHECK(area==v->geometry()&&v->mapFrom(host,area.topLeft())==QPoint(0,0));
        CHECK(v->mapFrom(host,area.bottomRight())==v->rect().bottomRight());
        CHECK(v->gameCamera->player==player);
    }
    game->reject();CHECK(manifest()==before&&editor->camera().values()==pose);
    if(qEnvironmentVariableIsSet("EN_CAM8_SAMPLE"))save(qEnvironmentVariable("EN_CAM8_SAMPLE"));
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
