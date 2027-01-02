#include "store/Store.h"
#include "grid/Motion.h"
#include <cmath>
#include "scene/Figures.h"
#include "scene/SampleScene.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QUuid>
#include <iostream>

using namespace en;
using namespace en::figures;
static Uuid uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static void require(bool ok){if(!ok)throw std::runtime_error("Figura v5 incorrecta");}

static Scene courtyard(){
    std::vector<Entity> entities;
    auto add=[&](const char* name,Vec3 pos,Definition d,const char* color){
        Entity e{uid(),name,{},sample::cube,{}};
        e.local.position=pos;
        auto& b=e.building.emplace();
        b.figure=std::make_shared<const Definition>(d);
        b.faces[0].tint=color;b.faces[1].tint="#397e91";
        entities.push_back(e);
    };
    Definition d;
    d.kind=Kind::Extruded;
    d.base.width=8;d.base.depth=7;d.extrusion.length=.25;
    add("Patio",{0,-.25f,0},d,"#607784");
    d.base.width=2;d.base.depth=2;
    d.base.shape=Shape::Regular;d.base.segments=6;
    d.extrusion.length=.6;
    add("Plataforma hexagonal",{-2,0,-1},d,"#eeb255");
    d.base.shape=Shape::Circle;d.base.segments=24;
    d.extrusion.endScale=.35;d.extrusion.length=1.5;
    add("Cono truncado",{2,0,-1},d,"#fa946c");
    d.kind=Kind::Hemisphere;
    add("Cúpula",{0,0,-2},d,"#7ee3e3");
    d.kind=Kind::Flat;d.base.shape=Shape::Free;
    d.base.outline={{-1,0,-.5},{1,0,-.5},{1,0,.5},{0,0,.2},{-1,0,.5}};
    add("Perfil libre",{0,.01f,1.5f},d,"#ffc882");
    Scene scene(uid(),entities);
    scene.space.supports.push_back({uid(),entities[0].id,{},"Suelo","face",
        {{-4,.25,-3.5},{4,.25,-3.5},{4,.25,3.5},{-4,.25,3.5}},
        {{uid(),false,{{1,.25,-2},{3,.25,-2},{3,.25,0},{1,.25,0}}}}});
    return scene;
}

static Scene mixed(const Scene& source){
    auto items=source.entities();
    auto& hex=items[1];
    Definition d=*hex.building->figure;
    Change c;c.op=Operation::Extrude;c.face=1;c.value=.35;
    d.direct=modified(editableGeometry(d),c);
    hex.building->figure=std::make_shared<const Definition>(d);
    hex.local.constructed=positionOf(hex.local,{0,0,0});
    refreshPosition(hex.local);
    auto copy=Scene(source.id(),items);
    copy.space=source.space;
    return copy;
}
static Scene workshop(int variant){
    std::vector<Entity> items;
    std::vector<Support> supports;
    auto strip=[&](const char* title,double x,double end,double y,double top,double width,const char* tint){
        Entity e{uid(),title,{},sample::cube,{}};
        Definition d;d.kind=Kind::Extruded;
        d.base.width=end-x;d.base.depth=2*width;d.extrusion.length=.1;
        d.direct=editableGeometry(d);
        for(auto& p:d.direct->vertices){
            p[0]+=(x+end)/2;
            p[1]=(p[1]-.1)+(p[0]==x?y:top);
        }
        validateMesh(*d.direct);
        auto& b=e.building.emplace();
        b.figure=std::make_shared<const Definition>(d);
        b.faces[0].tint=tint;b.faces[1].tint="#334d62";
        items.push_back(e);
        Ring r;
        for(auto i:d.direct->faces[1].loop)r.push_back(d.direct->vertices[i]);
        supports.push_back({uid(),e.id,{},title,"manual",r,{}});
    };
    if(variant==9){
        for(bool fixed:{true,false}){
            Entity e{uid(),fixed?"Piso":"Libre",{},sample::cube,{}};
            e.local.position={0,-.05f,fixed?3.5f:9.f};
            e.local.scale=fixed?Vec3{6,.1f,5.999999046325684f}:Vec3{4,.1f,4};
            e.building.emplace().faces[0].tint=fixed?"#567790":"#f8bb61";
            items.push_back(e);
            supports.push_back({uid(),e.id,{},e.name,"face",{{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{}});
        }
    }else if(variant>=7){
        strip("Piso",-4,variant==8?2:0,0,0,3,"#567790");
        auto ramp=[&](int angle,double width,const char* tint){
            strip(angle==30?"Rampa alta":"Rampa baja",0,5,0,0,width,tint);
            auto& t=items.back().local;
            t.rotationDegrees[2]=float(angle);
            t.constructed=ConstructionPosition{};
            refreshPosition(t);
        };
        ramp(30,2,"#f8bb61");
        if(variant==7)ramp(15,1.75,"#ba83db");
    }else if(variant<3){
        strip("Suelo",-4,2,0,0,3,"#567790");
        strip("Rampa",0,4,0,2,2,"#f8bb61");
        if(variant==0)strip("Descanso",4,7,2,2,3,"#44b9a4");
        if(variant==1)strip("Salida inclinada",3,6,1,4,3,"#44b9a4");
        if(variant==2)strip("Techo bajo",3,7,2,2,3,"#cc7766");
    }else{
        strip("Oeste",-4,0,0,0,3,"#567790");
        strip("Este",0,4,0,0,2,"#44b9a4");
        if(variant>=4)strip("Rampa inferior",0,4,0,-1,2,"#f8bb61");
        if(variant>=5)strip("Segunda rampa",0,4,0,-2,2,"#ba83db");
        if(variant==6)supports.front().cuts.push_back({uid(),false,
            {{-.5,0,-1},{-.125,0,-1},{-.125,0,1},{-.5,0,1}}});
    }
    Scene scene(uid(),items);scene.space.supports=std::move(supports);
    return scene;
}

int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    QTemporaryDir dir;
    require(dir.isValid());
    auto path=dir.path()+"/Base";
    Store::create(path,"Base");
    auto scene=courtyard();
    QString copy;
    {
        Store store;store.open(path);
        store.saveScene({store.project.id,"Base",Scene(scene.id(),{}),{},{},4});
        bool rejected=false;
        try{store.saveScene({store.project.id,"Base",scene,{},{},4});}
        catch(const std::exception&){rejected=true;}
        require(rejected);
        auto next=store.copyV4({store.project.id,"Patio",scene,{},{},5});
        copy=QString::fromStdString(next.project.root);
    }
    Store original;original.open(path,true);
    require(original.document(scene.id()).version==4);
    require(original.document(scene.id()).scene.entities().empty());
    Store reader;reader.open(copy,true);
    auto doc=reader.document(scene.id());
    require(doc.version==5&&doc.scene.entities().size()==5);
    for(auto& e:scene.entities()){
        auto& b=*doc.scene.entity(e.id).building;
        require(b.figure&&b.faces[0].tint==e.building->faces[0].tint);
        require(evaluate(*b.figure).vertices==evaluate(*e.building->figure).vertices);
    }
    {
        using namespace en::grid;
        auto input=prepareCertified(doc.scene,"demo",{1,1});
        require(input.size()==1&&input[0].ready());
        auto id=input[0].owner.surface;
        Walker profile{.25,1.75,45,1,std::sqrt(2.),true,true,{}};
        Exploration actor(input,profile);
        require(actor.place(id,0,.5)&&actor.move(-1,0));
        require(!actor.place(id,2,-1));
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        std::atomic_bool stop{false};
        auto cells=generate(frame,input,stop);
        require(cells.status.ready());
        auto network=buildNetwork(input,cells,assess(input,cells,stop),profile,stop);
        require(network.unavailable.empty()&&!network.route({id,{-1,0}},{id,{0,0}}).empty());
        require(!network.places.count({id,{1,-1}}));
    }
    auto edited=mixed(scene);
    QString v2;
    {
        Store base;base.open(copy);
        auto updated=base.copyV4({base.project.id,"Mixta",edited,{},{},5});
        v2=QString::fromStdString(updated.project.root);
    }
    {
        Store reopened;reopened.open(v2,true);
        auto& saved=reopened.document(edited.id()).scene;
        require(!saved.entities()[0].building->figure->direct);
        auto& first=edited.entities()[1];
        auto& item=saved.entity(first.id);
        auto& definition=*item.building->figure;
        require(item.local.constructed&&item.parent==first.parent);
        require(definition.direct&&definition.base.segments==6);
        require(definition.direct->vertices==first.building->figure->direct->vertices);
        require(definition.direct->faces[1].uv==first.building->figure->direct->faces[1].uv);
        require(item.building->faces[0].tint==first.building->faces[0].tint);
        require(!doc.scene.entity(first.id).building->figure->direct);
    }
    {
        // Fold a second band down over the first. Each face is simple and
        // the signed volume is positive, but the side strips overlap.
        Definition d;d.kind=Kind::Extruded;
        Change c;c.op=Operation::Extrude;c.face=1;c.value=1;
        d.direct=modified(editableGeometry(d),c);
        checkDerived(d);
        for(auto i:d.direct->faces[1].loop)d.direct->vertices[i][1]=.5;
        validateMesh(*d.direct);
        Entity folded{uid(),"Solape",{},sample::cube,{}};
        folded.building.emplace().figure=std::make_shared<const Definition>(d);
        Scene unsafe(uid(),{folded});
        unsafe.space.supports.push_back({uid(),folded.id,{},"Solape","face",
            {{-.5,.5,-.5},{.5,.5,-.5},{.5,.5,.5},{-.5,.5,.5}},{}});
        auto& support=unsafe.space.supports.front();
        support.source="face";
        require(!grid::prepareCertified(unsafe,"test",{1,1})[0].ready());
        support.source="bounds";
        require(!grid::prepareCertified(unsafe,"test",{1,1})[0].ready());
    }
    if(argc==2){
        auto root=QString::fromLocal8Bit(argv[1]);
        Store::create(root,"Taller CON-2");
        Store demo;demo.open(root);
        demo.saveScene({demo.project.id,"Taller de figuras",edited,{},{},5});
        int variant=0;
        for(auto label:{"01 · Entrada interior","02 · Salida interior compatible","03 · Altura insuficiente",
                        "04 · Contacto parcial","05 · Tres apoyos","06 · Cuatro apoyos","07 · Exclusión",
                        "08 · Plataforma y dos giros","09 · Interior con giro","10 · Precisión Z"}){
            auto scenario=workshop(variant++);
            demo.saveScene({demo.project.id,label,scenario,{},{},5});
        }
    }
    return 0;
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}
