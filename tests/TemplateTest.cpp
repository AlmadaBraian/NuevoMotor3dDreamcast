#include "editor/CameraTemplates.h"
#include "editor/CameraMemory.h"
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
    auto sample=interiorDemo();
    auto root=temp.path()+"/Proyecto";
    input::Profiles policy;policy.persistence.strategy=3;
    CHECK(input::decode(input::encode(policy)).persistence.strategy==3);
    auto create=[&](QString folder){
        Store::create(folder,"CAM-7");
        Store::create(folder+"/Camaras","Camaras",true);
        Store st;st.open(folder);st.link(folder+"/Camaras");
        st.saveInputs(input::encode(policy));
        auto cat=st.project.catalogs.back().id;
        CameraComponent base;base.style=CameraStyle::Follow;base.distance=6;base.fov=55;
        auto first=st.publishCamera(cat,"Seguimiento",base,sample.shows);
        auto updated=base;updated.distance=4;updated.fov=63;
        auto second=st.publishCamera(cat,"Seguimiento",updated,sample.shows,first.series);
        CHECK(second.version==2&&first.revision!=second.revision);
        auto items=sample.entities();
        for(int i:{0,1}){
            Entity e;e.name=i?"Personalizada":"Heredada";
            e.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
            e.camera=base;e.camera->link=first;
            if(i)e.camera->distance=9;
            items.push_back(e);
        }
        Scene s(sample.id(),items);s.space=sample.space;s.shows=sample.shows;
        st.saveScene({st.project.id,"Salas",s,{},{},3});
        auto copy=st.duplicate(s.id(),"Otro escenario");st.saveScene(copy);
    };
    create(root);
    {
        Store st;st.open(root);
        auto doc=st.project.scenes.at(1);auto items=doc.scene.entities();
        auto& e=items.back();auto old=e.camera->link;
        CHECK(old.version==1&&st.issue(e).isEmpty());
        auto a=findVersion(st,old)->blueprint;
        auto b=st.project.catalogs.back().resources.back().blueprint;
        CHECK(b&&b->link.version==2&&a->link.series==b->link.series);
        auto changed=templateChanges(*e.camera,a->defaults);CHECK(changed.size()==1);
        auto merge=[&](const TemplateVersion& v,QString reset={}){
            return inheritCamera(*e.camera,a.get(),v,doc.scene,doc.scene.shows,e.id,reset);
        };
        auto bad=*b;bad.defaults.target=doc.scene.id();
        bool rejected=false;try{merge(bad);}catch(const std::exception&){rejected=true;}CHECK(rejected);
        CHECK(merge(*b,changed.front()).distance==4);
        e.camera=merge(*b);CHECK(e.camera->distance==9&&e.camera->fov==63);
        CHECK(items[items.size()-2].camera->link.version==1);
        Scene next(doc.scene.id(),items);next.space=doc.scene.space;next.shows=doc.scene.shows;
        doc.scene=next;st.updateCameras({doc});
        CHECK(st.document(next.id()).scene.entities().back().camera->link.version==2);
        CHECK(st.document(sample.id()).scene.entities().back().camera->link.version==1);
        e.camera->link.revision=e.id;CHECK(!st.issue(e).isEmpty());
        e.camera->link={};CHECK(st.issue(e).isEmpty()&&e.camera->distance==9);
    }
    Store another;Store::create(temp.path()+"/Otro","Destino");another.open(temp.path()+"/Otro");
    another.link(root+"/Camaras");CHECK(another.project.catalogs.back().resources.size()==2);
    CameraMemory memory;GameCamera rig;
    memory.defaults.inputs=policy;rig.settings=memory.defaults;
    for(auto& e:sample.entities())if(e.camera&&e.camera->assigned[0])rig.active()=authoredCamera(sample,e);
    rig.player={100,0,100};rig.director.resolve(rig,sample,0);
    rig.active().yaw=42;memory.capture(sample,rig);
    rig.active().yaw=13;rig.player.setX(101);rig.playback.reduction=.5;
    auto result=memory.recover(sample,rig);std::cout<<result.toStdString()<<std::endl;
    CHECK(rig.active().yaw==42&&rig.player.x()==101&&rig.playback.reduction==.5);
    memory.saved->version=1;CHECK(memory.recover(sample,rig).contains("v1"));
    memory.saved->version=88;CHECK(memory.recover(sample,rig).contains("incompatible"));
    CHECK(!CameraMemory{}.saved);
    auto ui=temp.path()+"/Visual";create(ui);
    MainWindow w(sample);w.resize(1350,820);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w)&&w.switchProject(ui));
    auto action=[&](QString name){
        for(auto x:w.findChildren<QAction*>())if(x->text()==name){x->trigger();return;}
        throw std::runtime_error(name.toStdString());
    };
    auto linked=[&](bool unlink){
        auto tree=w.findChild<QTreeWidget*>();
        auto rows=tree->findItems("Personalizada",Qt::MatchContains|Qt::MatchRecursive);
        CHECK(!rows.empty());tree->setCurrentItem(rows.first());
        bool found=false;
        QTimer::singleShot(200,&w,[&]{
            auto d=qobject_cast<QDialog*>(app.activeModalWidget());if(!d)return;
            auto b=d->findChild<QPushButton*>("unlinkTemplate");
            found=b&&b->isEnabled();
            if(unlink&&found){
                QTimer::singleShot(180,&w,[&]{if(auto next=qobject_cast<QDialog*>(app.activeModalWidget()))next->reject();});
                b->click();
            }else d->reject();
        });
        w.findChild<QPushButton*>("cameraInspector")->click();return found;
    };
    CHECK(linked(true));CHECK(!linked(false));
    action("Deshacer");CHECK(linked(false));action("Rehacer");CHECK(!linked(false));
    action("Deshacer");
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    bool captured=false;
    QTimer::singleShot(200,game,[&]{
        auto d=qobject_cast<QDialog*>(app.activeModalWidget());if(!d)return;
        if(auto b=d->findChild<QPushButton*>("captureCamera")){
            b->click();d->findChild<QPushButton*>("recoverCamera")->click();captured=true;
        }
        d->accept();
    });
    game->findChild<QPushButton*>("memoryPanel")->click();CHECK(captured);game->reject();
    if(qEnvironmentVariableIsSet("EN_CAM7_SAMPLE"))create(qEnvironmentVariable("EN_CAM7_SAMPLE"));
    std::cout<<"CAM-7 OK\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
