#include "editor/MainWindow.h"
#include "store/AppearanceCodec.h"
#include "editor/Style.h"
#include "editor/Viewport.h"
#include "editor/TexturePanel.h"
#include "editor/UVCanvas.h"
#include "grid/Motion.h"
#include "import/Gltf.h"
#include <QTest>
#include <iostream>
using namespace en;
using namespace en::mapping;
using namespace en::figures;
#define CHECK(ok) do{if(!(ok)){std::cerr<<__LINE__<<" "<<#ok<<std::endl;std::exit(1);}}while(false)
static Uuid uid(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
static Paint paint(QString folder,QString name,int kind){
    QImage im(256,256,QImage::Format_RGBA8888);im.fill(Qt::transparent);
    QPainter p(&im);p.setRenderHint(QPainter::Antialiasing);
    if(kind==0){
        im.fill(QColor("#223447"));
        p.setPen(Qt::NoPen);p.setBrush(QColor("#50858d"));p.drawRoundedRect(QRect(4,4,248,248),10,10);
        p.setPen(QPen(QColor("#86bbc0"),3));p.drawLine(13,13,240,13);
        p.setPen(Qt::NoPen);p.setBrush(QColor("#315e67"));
        for(int x:{19,237})for(int y:{19,237})p.drawEllipse(QPoint(x,y),5,5);
    }else if(kind==1){
        im.fill(QColor("#53342e"));
        for(int j=0;j<4;++j)for(int i=-1;i<2;++i){
            int x=128*i+64*(j%2),y=j*64;
            p.fillRect(x+3,y+3,122,58,QColor((i+j)%2?"#c27551":"#d68958"));
            p.fillRect(x+3,y+3,122,3,QColor("#f2aa73"));
        }
    }else if(kind==2){
        im.fill(QColor("#223346"));
        p.setPen(QPen(QColor("#ffbc4b"),38));
        for(int i=-3;i<4;++i)p.drawLine(0,i*128,256,i*128+256);
    }else{
        p.setPen(QPen(QColor("#62dad5"),12));
        for(int i=-2;i<3;++i){p.drawLine(0,i*128,256,i*128+256);p.drawLine(0,i*128,256,i*128-256);}
    }
    p.end();
    QDir().mkpath(folder);CHECK(im.save(folder+"/"+name+".png"));
    QByteArray bytes;QBuffer b(&bytes);b.open(QIODevice::WriteOnly);CHECK(im.save(&b,"PNG"));
    auto src=std::make_shared<Source>();src->id=uid();src->label=name.toStdString();src->png=bytes.toBase64().toStdString();
    auto tex=std::make_shared<Texture>();tex->id=uid();tex->image=src;
    auto m=std::make_shared<Surface>();m->id=uid();m->name=src->label;m->texture=tex;m->twoSided=true;
    if(kind==3)m->alpha=1;
    Paint value;value.material=m;value.projection.mode=Mode::Box;value.projection.world=true;return value;
}
static Scene demo(QString dir,const StaticModel& source){
    auto model=source.ref;
    auto floor=paint(dir+"/Suelos","Baldosa",0),wall=paint(dir+"/Muros","Arcilla",1);
    auto stripe=paint(dir+"/Suelos","Señal",2),grid=paint(dir+"/Muros","Celosía",3);
    auto glass=std::make_shared<Surface>();glass->id=uid();glass->name="Cristal";glass->color="#7ccaf7";
    glass->opacity=.45;glass->alpha=2;glass->twoSided=true;
    std::vector<Entity> entities;std::vector<Support> supports;
    auto add=[&](std::string name,Vec3 pos,Definition d,Paint style){
        Entity e{uid(),name,{},sample::cube,{}};e.local.position=pos;
        auto& b=e.building.emplace();b.figure=std::make_shared<Definition>(d);
        auto a=std::make_shared<Appearance>();a->slotsByTarget[Whole]=style;
        mapping::bind(*a,evaluate(d));b.appearance=a;
        entities.push_back(e);return a;
    };
    Definition d;d.base.width=4;d.base.depth=6;
    floor.projection.mode=Mode::Planar;
    for(int i=0;i<2;++i){
        add(i?"Piso este":"Piso oeste",{i?2.f:-2.f,0,0},d,floor);
        auto& e=entities.back();supports.push_back({uid(),e.id,{},e.name,"face",topFace(d),{}});
    }
    d.kind=Kind::Extruded;d.base.depth=.18;d.extrusion.length=2;
    for(float x:{-2.f,2.f})add("Muro continuo",{x,0,-3},d,wall);
    d={};d.base.width=3;d.base.depth=2;d.direct=editableGeometry(d);
    for(auto& p:d.direct->vertices)p[1]=p[0]/2+.75;
    stripe.projection.mode=Mode::Planar;
    add("Rampa",{5.5f,0,0},d,stripe);
    Ring ramp;for(auto i:d.direct->faces[0].loop)ramp.push_back(d.direct->vertices[i]);
    supports.push_back({uid(),entities.back().id,{},"Rampa","manual",ramp,{}});
    d={};d.kind=Kind::Extruded;d.base.width=1.5;d.base.depth=1.5;d.extrusion.length=1.5;
    d.direct=editableGeometry(d);d.direct->faces[2].uv[0]={.1,.35};
    auto box=add("Caja · caras y UV",{-2,0,-1.6f},d,wall);
    stripe.projection.world=false;stripe.projection.mode=Mode::Original;
    stripe.manual=project(*d.direct,stripe.projection,{});stripe.manual[1][0]={.3,.15};
    box->slotsByTarget[1]=stripe;box->slotsByTarget[4]=grid;mapping::bind(*box,*d.direct);
    stripe.manual.clear();stripe.projection.mode=Mode::Cylinder;stripe.projection.repeat={3,1};
    d.direct.reset();d.base.shape=Shape::Circle;
    add("Columna",{.2f,0,-1.6f},d,stripe);
    d.kind=Kind::Ellipsoid;floor.projection.mode=Mode::Sphere;floor.projection.world=false;floor.projection.repeat={5,3};
    add("Esfera",{2.3f,.8f,-1.6f},d,floor);
    d={};d.kind=Kind::Extruded;d.base.depth=.08;d.extrusion.length=1.5;
    add("Máscara",{-2,0,2.5f},d,grid);
    Paint pane;pane.material=glass;add("Mezcla",{2,0,2.5f},d,pane);
    Entity gltf{uid(),"Vigía · glTF",{},model,{}};gltf.local.position={-3,0,1.5};gltf.instance.id=uid();
    auto groups=regions(source);
    auto first=std::find_if(groups.begin(),groups.end(),[](auto& entry){return entry.second.sections.front()==0;});
    CHECK(first!=groups.end()&&first->second.unique());
    auto key=first->first;
    auto& primitive=*first->second.first;
    auto custom=originalUV(primitive);
    for(auto& tri:custom)for(auto& point:tri){point[0]*=2;point[1]+=.15;}
    auto prior=primitive;prior.vertices.at(prior.indices[0]).uv[0]+=.125f;
    int number=0;
    auto instance=[&](std::string label,Override b){
        auto item=gltf;item.id=uid();item.instance.id=uid();item.name="Vigía · "+label;
        item.local.position={float(-3+1.5*number++),0,4};
        auto style=std::make_shared<InstanceStyle>();style->bindings[key]=b;
        item.instance.appearance=style;entities.push_back(item);
    };
    Override b;b.material=stripe.material;instance("Material",b);
    b={};b.transform.emplace().repeat={3,2};instance("Repetición",b);
    b={};b.uv=std::make_shared<CornerMap>(authored(primitive,custom));instance("UV editadas",b);
    b={};b.material=wall.material;instance("Arcilla compartida",b);
    b.transform.emplace().offset={.25,0};
    b.uv=std::make_shared<CornerMap>(authored(prior,custom));instance("UV en pausa",b);
    entities.push_back(gltf);
    Scene out(uid(),entities);out.space.supports=supports;return out;
}
static void action(MainWindow& w,QString title){
    for(auto a:w.findChildren<QAction*>())if(a->text()==title){a->trigger();return;}
    CHECK(false);
}
static void pixels(){
    Entity e{uid(),"Alfa",{},sample::cube,{}};
    auto d=std::make_shared<Definition>();d->base.width=d->base.depth=6;
    e.building.emplace().figure=d;
    Scene scene(uid(),{});
    Viewport v(scene);v.resize(500,420);v.setView(View::Top);v.showGrid(false);v.showAxes(false);v.show();
    CHECK(QTest::qWaitForWindowExposed(&v));
    auto samplePixel=[&]{
        auto image=v.grabFramebuffer();CHECK(!image.isNull());
        return image.pixelColor(image.width()/2,image.height()/2).red();
    };
    int background=samplePixel();
    auto draw=[&](int alpha,double cutoff){
        auto s=std::make_shared<Surface>();s->id=uid();s->name="Prueba";s->color="#ff0000";
        s->unlit=true;s->twoSided=true;s->alpha=alpha;s->opacity=.5;s->threshold=cutoff;
        auto a=std::make_shared<Appearance>();a->slotsByTarget[Whole].material=s;
        e.building->appearance=a;
        scene=Scene(scene.id(),{e});
        return samplePixel();
    };
    int solid=draw(0,0),hidden=draw(1,.75),visible=draw(1,.25),blend=draw(2,0);
    CHECK(solid>background&&visible==solid&&hidden==background&&blend>background&&blend<solid);
}
static void integration(Paint active,QString dir){
    QSettings settings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Textures3");
    settings.setValue("roots",QStringList{dir});settings.sync();
    Scene scene(uid(),{});
    MainWindow w(scene);w.resize(1300,820);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();auto panel=TexturePanel::get(&w);panel->collect(active);
    auto dialog=[&](double value){
        QTimer::singleShot(120,&w,[&,value]{
            auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(d);
            auto repeat=d->findChild<QDoubleSpinBox*>("pieceRepeat");CHECK(repeat);
            std::cout<<"repeat "<<repeat->value()<<std::endl;
            if(value==5){
                QTimer::singleShot(100,&w,[&]{
                    auto picker=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(picker);
                    auto grid=picker->findChild<QListView*>("libraryGrid");CHECK(grid);
                    auto model=grid->model();CHECK(QTest::qWaitFor([&]{return model->rowCount()==4;},5000));
                    auto found=model->match(model->index(0,0),Qt::DisplayRole,"Arcilla.png",1,Qt::MatchExactly);
                    CHECK(found.size()==1);grid->setCurrentIndex(found.front());
                    picker->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
                });
                d->findChild<QPushButton*>("chooseTexture")->click();
                CHECK(panel->active.material==active.material);
            }
            repeat->setValue(value);d->accept();
        });
    };
    for(bool wall:{false,true}){
        dialog(3);emit v->buildRequested(wall,{0,0,0},{4,0,wall?0.:3.});
        auto id=scene.entities().back().id;
        auto checkRepeat=[&](int factor){
            auto& b=*scene.entity(id).building;
            auto a=b.appearance->resolve(wall?5:3,true);
            CHECK(a&&a->material->texture);
            std::cout<<"legacy "<<b.faces[0].repeat<<" effective "<<a->projection.repeat[0]<<std::endl;
            CHECK(a->projection.repeat[0]==factor);
            if(factor==5)CHECK(a->material->texture->image->label=="Arcilla.png");
        };
        checkRepeat(3);
        emit v->selectionRequested(id);
        dialog(5);action(w,"Editar pieza y materiales…");checkRepeat(5);
        action(w,"Deshacer");checkRepeat(3);action(w,"Rehacer");checkRepeat(5);
    }
}
static void protect(QString base,Paint paint){
    auto path=base+"/Anterior";Store::create(path,"Anterior");
    Entity e{uid(),"Pared",{},sample::cube,{}};e.building.emplace().wall=true;
    e.building->faces[0].tint="#225566";
    Scene scene(uid(),{e});
    {Store s;s.open(path);s.saveScene({s.project.id,"Anterior",scene,{},{},5});}
    MainWindow w(scene);w.show();CHECK(QTest::qWaitForWindowExposed(&w));
    CHECK(w.switchProject(path));
    auto view=w.findChild<Viewport*>();emit view->selectionRequested(e.id);
    auto panel=TexturePanel::get(&w);panel->collect(paint);panel->apply();
    CHECK(scene.entity(e.id).building->appearance);
    for(bool accept:{false,true}){
        bool asked=false;QTimer timer;
        QObject::connect(&timer,&QTimer::timeout,[&]{
            if(auto msg=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())){
                if(asked&&accept&&msg->windowTitle()=="Copia v5 guardada"){msg->accept();return;}
                CHECK(msg->windowTitle()=="Guardar copia v5");
                asked=true;msg->button(accept?QMessageBox::Yes:QMessageBox::Cancel)->click();
            }
        });
        timer.start(40);action(w,"Guardar escena");timer.stop();CHECK(asked);
        Store original;original.open(path,true);
        CHECK(!original.document(scene.id()).scene.entity(e.id).building->appearance);
        auto copies=QDir(base).entryList({"Anterior-v5-*"},QDir::Dirs);
        CHECK(copies.size()==int(accept));
        if(accept){
            Store copy;copy.open(base+"/"+copies.front(),true);
            auto& b=*copy.document(scene.id()).scene.entity(e.id).building;
            CHECK(b.appearance&&b.wall&&!b.figure&&b.faces[0].tint=="#225566");
        }
    }
}
int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;CHECK(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    bool capture=argc==2;
    if(capture)app.setProperty("conPreferences",true);
    QString root=capture?QString::fromLocal8Bit(argv[1]):temp.path();
    auto path=root+"/Taller",dir=root+"/textures";
    Store::create(path,"Taller de materiales");
    {
        Store s;s.open(path);Store::create(path+"/Modelos","Modelos",true);s.link(path+"/Modelos");
        QMap<QString,QByteArray> files;
        auto file=QCoreApplication::applicationDirPath()+"/Vigia.glb";
        auto model=readGltf(file,s.project.catalogs.at(1).id,&files);s.publish(model,file,files);
        auto scene=demo(dir,model);
        if(!capture){
            auto legacy=scene.entities();for(auto& item:legacy)item.instance.appearance.reset();
            auto other=temp.path()+"/AnteriorGLTF";Store::create(other,"Anterior GLTF");
            Store old;old.open(other);old.link(path+"/Modelos");
            old.saveScene({old.project.id,"Anterior",Scene(scene.id(),legacy),{},{},5});
            SceneDocument doc{old.project.id,"Anterior",scene,{},{},5};
            bool refused=false;
            try{old.saveScene(doc);}catch(const std::exception&){refused=true;}
            CHECK(refused);
            auto copy=old.copyV4(doc);
            CHECK(copy.document(scene.id()).scene.entities().at(10).instance.appearance);
            Store check;check.open(other,true);
            CHECK(!check.document(scene.id()).scene.entities().at(10).instance.appearance);
        }
        s.saveScene({s.project.id,"Galería de materiales",scene,{},{},5});
    }
    Store s;s.open(path,true);CHECK(s.project.scenes.size()==1);
    auto scene=s.project.scenes.front().scene;
    auto& items=scene.entities();auto box=items[5].building->appearance;
    CHECK(items[0].building->appearance->resolve(0,true)->material==items[1].building->appearance->resolve(0,true)->material);
    CHECK(box->resolve(4,false)->material->alpha==1&&box->resolve(2,false)->material->alpha==0);
    CHECK(box->resolve(1,true)->manual[1][0]==(UV{.3,.15}));
    CHECK(items[5].building->figure->direct->faces[2].uv[0]==(UV{.1,.35}));
    CHECK(s.issue(items.back()).isEmpty()&&items.back().instance.id.size()==36);
    {
        auto n=items.size()-6;
        const auto& model=*s.project.catalogs.at(1).resources.at(0).preview;
        CHECK(!items.back().instance.appearance);
        auto a=items[n+2].instance.appearance;
        auto key=a->bindings.begin()->first;
        auto groups=regions(model);auto& region=groups.at(key);
        auto& p=*region.first;
        auto valid=a->resolve(key).uv;
        CHECK(valid&&incompatibility(region,*valid).isEmpty());
        auto invalid=items[n+4].instance.appearance->resolve(key);
        CHECK(invalid.material==items[n+3].instance.appearance->resolve(key).material);
        CHECK(invalid.uv&&invalid.transform&&!incompatibility(region,*invalid.uv).isEmpty());
        CHECK(!s.issue(items[n+4]).isEmpty());
        CHECK(invalid.uv->chart==valid->chart&&invalid.uv->sourceUV!=valid->sourceUV);
        auto reordered=p;std::swap(reordered.indices[0],reordered.indices[1]);
        CHECK(!incompatibility(mapping::Region{&reordered,{0}},*valid).isEmpty());
        auto checkGeometry=[&](const StaticModel& src,bool ambiguous){
            en::Geometry g;g.append(std::make_shared<StaticModel>(src));
            auto original=g.models.front().sections.front();
            auto untouched=g.data.at(original.range.first).uv;
            CHECK(g.syncFigures(scene));
            CHECK(!g.styledSections.count(items.back().id));
            auto& material=g.styledSections.at(items[n].id);
            CHECK(material.front().overrideMaterial&&material.front().uvFirst==-1);
            CHECK(material.front().range.first==original.range.first);
            auto& edited=g.styledSections.at(items[n+2].id).front();
            CHECK((edited.uvFirst<0)==ambiguous);
            if(ambiguous)CHECK(material.back().overrideMaterial==material.front().overrideMaterial);
            else CHECK(g.instanceUV.at(edited.uvFirst).y()==float(valid->chart[0][0][1]));
            auto& paused=g.styledSections.at(items[n+4].id).front();
            CHECK(paused.uvFirst>=0&&paused.overrideMaterial==invalid.material);
            CHECK(g.instanceUV.at(paused.uvFirst).x()==float(untouched.x()+.25));
            CHECK(g.data.at(original.range.first).uv==untouched);
            CHECK(!g.syncFigures(scene));
        };
        checkGeometry(model,false);
        if(!capture){
            auto original=items.back();Scene one(uid(),{original});
            Viewport preview(one);preview.resize(460,440);preview.showGrid(false);preview.showAxes(false);
            preview.registerModel("Vigía",std::make_shared<StaticModel>(model));
            preview.select(original.id,{original.id},{});preview.show();CHECK(QTest::qWaitForWindowExposed(&preview));
            preview.frameSelection();auto image=preview.grabFramebuffer();CHECK(!image.isNull());
            original.instance.appearance=items[n].instance.appearance;one=Scene(one.id(),{original});
            CHECK(preview.grabFramebuffer()!=image);
            original.instance.appearance.reset();one=Scene(one.id(),{original});
            CHECK(preview.grabFramebuffer()==image);
        }
        auto ambiguous=model;
        auto& prims=ambiguous.meshes.front().primitives;
        auto duplicate=prims.front();prims.push_back(duplicate);
        checkGeometry(ambiguous,true);
        appearance::Writer writer;auto data=appearance::encodeInstance(writer,*a);
        auto bindings=data["bindings"].toArray();auto first=bindings.first().toObject();
        auto compat=first["compatibility"].toObject();compat["version"]=2;first["compatibility"]=compat;
        bindings[0]=first;data["bindings"]=bindings;
        bool refused=false;
        try{appearance::decodeInstance(appearance::Reader(QJsonObject{}),data);}catch(const std::exception&){refused=true;}
        CHECK(refused);
    }
    {
        auto invalid=*box;invalid.topology.front().pop_back();
        bool rejected=false;
        try{mapping::verify(invalid,*items[5].building->figure->direct);}catch(const std::invalid_argument&){rejected=true;}
        CHECK(rejected);
        auto bad=items;
        auto broken=std::make_shared<Appearance>(*box);
        auto duplicate=std::make_shared<Surface>(*box->resolve(2,false)->material);duplicate->color="#010203";
        broken->slotsByTarget[Whole].material=duplicate;bad[5].building->appearance=broken;
        auto tempProject=temp.path()+"/Restricciones";
        Store::create(tempProject,"Rechazo");Store test;test.open(tempProject);
        rejected=false;
        try{test.saveScene({test.project.id,"Error",Scene(uid(),bad),{},{},5});}catch(const std::exception&){rejected=true;}
        CHECK(rejected&&test.project.scenes.empty());
    }
    auto checkMotion=[&]{
        using namespace en::grid;
        auto input=prepareCertified(scene,"test",{1,1});
        Walker w{.2,1.7,45,1,std::sqrt(2.),true,true,{}};
        Exploration actor(input,w);
        CHECK(actor.place(input[0].owner.surface,-.5,.5)&&actor.move(1,0));
        auto frame=*resolvePrecise(ProjectSettings::fresh(),Declaration::inherited()).context;
        std::atomic_bool stop{false};auto g=generate(frame,input,stop);
        auto net=buildNetwork(input,g,assess(input,g,stop),w,stop);
        CHECK(!net.route({input[0].owner.surface,{-1,0}},{input[2].owner.surface,{4,0}}).empty());
    };
    checkMotion();
    auto id=items[5].id;
    if(!capture)integration(*items[0].building->appearance->resolve(0,true),dir);
    if(!capture)pixels();
    if(!capture)protect(temp.path(),*items[0].building->appearance->resolve(0,true));
    if(!capture){
        QDir().mkpath(dir+"/Prueba/Serie");
        for(int i=0;i<205;++i)CHECK(QFile::copy(dir+"/Suelos/Baldosa.png",dir+"/Prueba/Serie/"+QString::number(i)+".png"));
        QFile broken(dir+"/Error.png");CHECK(broken.open(QIODevice::WriteOnly));broken.write("invalid");broken.close();
    }
    QSettings settings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Textures3");
    if(!capture)settings.setValue("roots",QStringList{dir,dir+"/Suelos",QDir(QCoreApplication::applicationDirPath()).relativeFilePath(dir),dir+"/Ausente"});
    settings.setValue("size",76);settings.sync();
    MainWindow w(scene);w.resize(1380,820);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    CHECK(w.switchProject(path));
    auto v=w.findChild<Viewport*>();CHECK(v);
    CHECK(v->imported(scene.entities().back().mesh));
    auto panel=TexturePanel::get(&w);
    if(capture){
        auto index=panel->findChild<QListWidget*>("textureIndex");
        CHECK(QTest::qWaitFor([&]{return index->count()==4;},12000));
        QTimer::singleShot(250,&w,[&]{
            auto config=w.findChild<QDialog*>("preferencesDialog");CHECK(config);
            config->findChild<QTabWidget*>()->setCurrentIndex(2);QTest::qWait(100);
            CHECK(config->grab().save("Preferencias.png"));config->reject();
        });
        w.findChild<QAction*>("preferences")->trigger();
    }
    panel->show();
    auto list=panel->findChild<QListWidget*>("textureIndex");CHECK(list);
    CHECK(QTest::qWaitFor([&]{return list->count()>=(capture?4:210);},25000));
    CHECK(list->iconSize().width()==76);
    CHECK(list->findItems("Baldosa.png",Qt::MatchExactly).size()==1);
    if(!capture){
        CHECK(list->findItems("Error.png",Qt::MatchExactly).first()->data(Qt::UserRole+1).toBool());
        settings.setValue("recursive",false);settings.sync();panel->reloadPreferences();
        CHECK(QTest::qWaitFor([&]{return list->count()==3;},15000));
        settings.setValue("recursive",true);settings.sync();panel->reloadPreferences();
        CHECK(QTest::qWaitFor([&]{return list->count()==210;},15000));
    }
    auto search=panel->findChild<QLineEdit*>("textureSearch");search->setText("Baldosa");
    auto choice=list->findItems("Baldosa.png",Qt::MatchExactly).first();
    CHECK(!choice->isHidden());list->scrollToItem(choice);QTest::qWait(150);
    QTest::mouseClick(list->viewport(),Qt::LeftButton,{},list->visualItemRect(choice).center());
    CHECK(panel->active.material);search->clear();
    Entity sample{uid(),"Test",{},sample::cube,{}};sample.building.emplace().figure=std::make_shared<Definition>();
    panel->seed(sample);CHECK(sample.building->appearance);
    if(!capture){
        auto old=scene.entities()[0].building->appearance;
        v->setView(View::Top);QTest::qWait(150);
        auto point=v->screenRing({{-1,0,.6}}).first().toPoint();CHECK(v->rect().contains(point));
        QMimeData drop;drop.setUrls({QUrl::fromLocalFile(dir+"/Muros/Arcilla.png")});
        QDragEnterEvent enter(QPointF(point),Qt::CopyAction,&drop,Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(v,&enter);CHECK(enter.isAccepted());
        QDropEvent event(point,Qt::CopyAction,&drop,Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(v,&event);CHECK(event.isAccepted());
        CHECK(scene.entities()[0].building->appearance->resolve(0,true)->material->name=="Arcilla.png");
        action(w,"Deshacer");CHECK(scene.entities()[0].building->appearance==old);
        v->resetCamera();
        auto file=dir+"/Suelos/Nueva.png";CHECK(QFile::copy(dir+"/Suelos/Baldosa.png",file));
        CHECK(QTest::qWaitFor([&]{return !list->findItems("Nueva.png",Qt::MatchExactly).empty();},15000));
        CHECK(QFile::remove(file));CHECK(QFile::remove(dir+"/Suelos/Baldosa.png"));
        CHECK(QTest::qWaitFor([&]{return list->findItems("Nueva.png",Qt::MatchExactly).empty();},15000));
        CHECK(!panel->active.material->texture->image->png.empty());
    }
    emit v->selectionRequested(id);QTest::qWait(400);
    if(capture)CHECK(w.grab().save("Biblioteca.png"));
    panel->hide();
    auto bytes=[]{
        QFile f(QCoreApplication::applicationDirPath()+"/Vigia.glb");CHECK(f.open(QIODevice::ReadOnly));return f.readAll();
    };
    auto sourceBytes=bytes();
    emit v->selectionRequested(items.back().id);
    QTimer::singleShot(500,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
        auto regions=dlg->findChild<QComboBox*>("importRegions");CHECK(regions&&regions->count());
        auto map=static_cast<UVCanvas*>(dlg->findChild<QWidget*>("uvCanvas"));CHECK(map&&!map->chart.empty());
        auto initial=map->chart;map->selectAll();map->change([](UV t){t[0]+=.25;return t;});
        CHECK(map->chart!=initial);QTest::qWait(300);map->history(false);CHECK(map->chart==initial);
        QTest::qWait(250);
        auto controls=dlg->findChild<QDialogButtonBox*>();
        auto transform=dlg->findChild<QCheckBox*>("instanceTransform");CHECK(transform);
        transform->setChecked(true);
        dlg->findChild<QDoubleSpinBox*>("instanceRepeat")->setValue(2);
        map->change([](UV t){t[0]+=.125;return t;});
        controls->button(QDialogButtonBox::Apply)->click();
        CHECK(dlg->isVisible()&&scene.entities().back().instance.appearance);
        auto applied=scene.entities().back().instance.appearance;
        CHECK(applied->bindings.begin()->second.uv&&applied->bindings.begin()->second.transform->repeat[0]==2);
        QTest::qWait(250);if(capture)CHECK(dlg->grab().save("Modelo.png"));
        dlg->findChild<QDoubleSpinBox*>("instanceRepeat")->setValue(3);
        controls->button(QDialogButtonBox::Cancel)->click();
    });
    action(w,"Materiales y UV…");CHECK(bytes()==sourceBytes);
    CHECK(scene.entities().back().instance.appearance->bindings.begin()->second.transform->repeat[0]==2);
    action(w,"Deshacer");CHECK(!scene.entities().back().instance.appearance);
    action(w,"Rehacer");CHECK(scene.entities().back().instance.appearance);
    QTimer::singleShot(400,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
        for(auto button:dlg->findChildren<QPushButton*>())if(button->text()=="Original completo")button->click();
        dlg->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    action(w,"Materiales y UV…");CHECK(!scene.entities().back().instance.appearance);
    CHECK(bytes()==sourceBytes);
    emit v->selectionRequested(id);
    auto before=scene.entity(id).building->appearance;
    // One transaction across two native faces and two imported regions.
    auto robot=scene.entities().back().id;
    auto chooseGrid=[&](QDialog* dlg,QString name){
        auto grid=dlg->findChild<QListView*>("studioTextures");CHECK(grid&&grid->isVisible());
        auto model=grid->model();
        auto hits=model->match(model->index(0,0),Qt::DisplayRole,name,1,Qt::MatchExactly);
        CHECK(hits.size()==1);grid->scrollTo(hits.front());QTest::qWait(70);
        QTest::mouseClick(grid->viewport(),Qt::LeftButton,{},grid->visualRect(hits.front()).center());
    };
    QTimer::singleShot(350,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
        auto target=dlg->findChild<QComboBox*>("surfaceTarget");
        target->setCurrentIndex(3);
        chooseGrid(dlg,"Arcilla.png");
        auto canvas=static_cast<UVCanvas*>(dlg->findChild<QWidget*>("uvCanvas"));
        canvas->change([](UV t){t[1]+=.17;return t;});
        target->setCurrentIndex(5);
        dlg->findChild<QComboBox*>("projectionMode")->setCurrentIndex(4);
        target->setCurrentIndex(3);
        CHECK(dlg->findChild<QComboBox*>("materialList")->currentText().contains("Arcilla"));
        CHECK(scene.entity(id).building->appearance==before);
        auto objects=dlg->findChild<QComboBox*>("studioObject");
        QTimer::singleShot(500,&w,[&]{
            auto imported=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(imported);
            auto regions=imported->findChild<QComboBox*>("importRegions");CHECK(regions&&regions->count()>2);
            chooseGrid(imported,"Arcilla.png");
            regions->setCurrentIndex(1);
            imported->findChild<QCheckBox*>("instanceTransform")->setChecked(true);
            imported->findChild<QDoubleSpinBox*>("instanceRepeat")->setValue(3);
            regions->setCurrentIndex(0);
            CHECK(imported->findChild<QComboBox*>("importMaterials")->currentText().contains("Arcilla"));
            CHECK(!scene.entity(robot).instance.appearance&&scene.entity(id).building->appearance==before);
            auto buttons=imported->findChild<QDialogButtonBox*>();
            buttons->button(QDialogButtonBox::Apply)->click();
            CHECK(imported->isVisible()&&scene.entity(robot).instance.appearance);
            CHECK(scene.entity(robot).instance.appearance->bindings.size()==2);
            auto a=scene.entity(id).building->appearance;
            CHECK(!a->slotsByTarget.at(0).manual.empty()&&a->slotsByTarget.at(2).projection.mode==Mode::Sphere);
            buttons->button(QDialogButtonBox::Apply)->click();
            imported->findChild<QComboBox*>("importMaterials")->setCurrentIndex(0);
            buttons->button(QDialogButtonBox::Cancel)->click();
        });
        objects->setCurrentIndex(objects->findData(QString::fromStdString(robot)));
    });
    action(w,"Materiales y UV…");
    CHECK(scene.entity(robot).instance.appearance->bindings.size()==2);
    action(w,"Deshacer");CHECK(!scene.entity(robot).instance.appearance&&scene.entity(id).building->appearance==before);
    action(w,"Rehacer");CHECK(scene.entity(robot).instance.appearance&&scene.entity(id).building->appearance!=before);
    action(w,"Deshacer");
    if(!capture){
        auto drawing=panel->active.material;
        QTimer::singleShot(400,&w,[&]{
            auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
            QTimer::singleShot(100,&w,[&]{
                auto chooser=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(chooser);
                auto grid=chooser->findChild<QListView*>("libraryGrid");CHECK(grid);
                CHECK(QTest::qWaitFor([&]{return grid->model()->rowCount()==list->count();},5000));
                auto file=temp.path()+"/Importada.png";
                CHECK(QFile::copy(dir+"/Muros/Arcilla.png",file));
                panel->includeFiles({file});
                CHECK(QTest::qWaitFor([&]{return list->findItems("Importada.png",Qt::MatchExactly).size()==1;},5000));
                auto model=grid->model();
                auto entries=model->match(model->index(0,0),Qt::DisplayRole,"Importada.png",1,Qt::MatchExactly);
                CHECK(entries.size()==1);grid->setCurrentIndex(entries.front());
                chooser->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
            });
            dlg->findChild<QPushButton*>("chooseTexture")->click();
            CHECK(dlg->findChild<QComboBox*>("materialList")->currentText().contains("Importada"));
            dlg->reject();
        });
        action(w,"Materiales y UV…");
        CHECK(scene.entity(id).building->appearance==before&&panel->active.material==drawing);
    }
    for(bool remove:{false,true}){
        QTimer::singleShot(500,&w,[&]{
            auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
            auto faceTabs=dlg->findChild<QTabWidget*>("materialTabs");CHECK(faceTabs);
            if(remove)CHECK(faceTabs->currentIndex()==3);
            faceTabs->setCurrentIndex(3);
            auto list=dlg->findChild<QListWidget*>("materialFaces");CHECK(list&&list->count()>=5);
            auto map=static_cast<UVCanvas*>(dlg->findChild<QWidget*>("uvCanvas"));CHECK(map);
            auto initial=map->chart;map->change([](UV t){t[0]+=1;return t;});CHECK(initial==map->chart);
            list->item(0)->setSelected(true);list->item(2)->setSelected(true);
            CHECK(list->selectedItems().size()==2&&!map->selected().empty());
            auto untouched=scene.entity(id).building->appearance;
            dlg->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Apply)->click();
            CHECK(scene.entity(id).building->appearance==untouched);
            if(remove)dlg->findChild<QComboBox*>("sharing")->setCurrentIndex(3);
            else{
                auto choices=dlg->findChild<QComboBox*>("materialList");
                int selected=choices->currentIndex();
                choices->setCurrentIndex(0);choices->setCurrentIndex(selected);
            }
            QTest::qWait(200);
            if(!remove&&capture)CHECK(dlg->grab().save("Caras.png"));
            auto buttons=dlg->findChild<QDialogButtonBox*>();
            buttons->button(QDialogButtonBox::Apply)->click();
            CHECK(dlg->isVisible()&&list->selectedItems().size()==2);
            auto committed=scene.entity(id).building->appearance;
            buttons->button(QDialogButtonBox::Apply)->click();
            CHECK(scene.entity(id).building->appearance==committed);
            buttons->button(QDialogButtonBox::Ok)->click();
        });
        action(w,"Materiales y UV…");
        for(int face:{0,2}){
            auto a=scene.entity(id).building->appearance;
            CHECK(a->slotsByTarget.count(face)==size_t(!remove));
            CHECK(a->resolve(face,face==0)->material==before->resolve(face,face==0)->material);
        }
    }
    action(w,"Deshacer");action(w,"Deshacer");CHECK(scene.entity(id).building->appearance==before);
    QTimer::singleShot(800,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
        auto target=dlg->findChild<QComboBox*>("surfaceTarget");CHECK(target);target->setCurrentIndex(4);
        auto tabs=dlg->findChild<QTabWidget*>("materialTabs");tabs->setCurrentIndex(2);
        auto canvas=static_cast<UVCanvas*>(dlg->findChild<QWidget*>("uvCanvas"));CHECK(canvas);
        canvas->change([](UV q){q[0]+=.25;return q;});canvas->history(false);canvas->history(true);
        QTest::qWait(400);
        if(capture)CHECK(dlg->grab().save("Editor-UV.png"));
        auto buttons=dlg->findChild<QDialogButtonBox*>();
        auto selection=canvas->selected();canvas->frameMap(true);
        buttons->button(QDialogButtonBox::Apply)->click();
        CHECK(dlg->isVisible()&&tabs->currentIndex()==2&&canvas->selected()==selection);
        auto first=scene.entity(id).building->appearance;
        CHECK(first->resolve(1,true)->manual[1][0][0]==.55);
        target->setCurrentIndex(5);
        auto mode=dlg->findChild<QComboBox*>("projectionMode");
        mode->setCurrentIndex(4);
        buttons->button(QDialogButtonBox::Apply)->click();
        CHECK(dlg->isVisible()&&scene.entity(id).building->appearance->slotsByTarget.at(2).projection.mode==Mode::Sphere);
        mode->setCurrentIndex(1);
        buttons->button(QDialogButtonBox::Cancel)->click();
    });
    action(w,"Materiales y UV…");
    CHECK(scene.entity(id).building->appearance->slotsByTarget.at(2).projection.mode==Mode::Sphere);
    action(w,"Deshacer");CHECK(!scene.entity(id).building->appearance->slotsByTarget.count(2));
    action(w,"Rehacer");CHECK(scene.entity(id).building->appearance->slotsByTarget.count(2));
    action(w,"Deshacer");
    CHECK(scene.entity(id).building->appearance!=before);
    CHECK(scene.entity(id).building->appearance->resolve(1,true)->manual[1][0][0]==.55);
    action(w,"Deshacer");CHECK(scene.entity(id).building->appearance==before);
    action(w,"Rehacer");checkMotion();
    if(!capture){
        action(w,"Guardar escena");
        Store reopened;reopened.open(path,true);
        auto appearance=reopened.document(scene.id()).scene.entity(id).building->appearance;
        CHECK(appearance->resolve(1,true)->manual[1][0][0]==.55);
    }
    QTimer::singleShot(500,&w,[&]{
        auto dlg=qobject_cast<QDialog*>(QApplication::activeModalWidget());CHECK(dlg);
        auto strategy=dlg->findChild<QComboBox*>("sharing");strategy->setCurrentIndex(2);
        dlg->findChild<QComboBox*>("alphaMode")->setCurrentIndex(1);
        QTimer::singleShot(100,&w,[]{
            auto msg=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());CHECK(msg);
            msg->button(QMessageBox::Yes)->click();
        });
        dlg->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    action(w,"Materiales y UV…");
    CHECK(scene.entities()[2].building->appearance->resolve(0,true)->material->alpha==1);
    action(w,"Deshacer");
    CHECK(scene.entities()[2].building->appearance->resolve(0,true)->material->alpha==0);
    w.findChild<QPushButton*>("runGame")->click();
    auto game=w.findChild<QDialog*>("playtest");CHECK(game&&QTest::qWaitForWindowExposed(game));
    auto play=game->findChild<Viewport*>("gameViewport");CHECK(play);
    QTest::qWait(600);CHECK(play->ready()&&!play->grabFramebuffer().isNull());
    if(capture)CHECK(game->grab().save("Juego.png"));
    game->findChild<QPushButton*>("stopGame")->click();
    CHECK(QTest::qWaitFor([&]{return !w.findChild<QDialog*>("playtest");},4000));
    std::cout<<"Materiales, selector y UV OK"<<std::endl;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
