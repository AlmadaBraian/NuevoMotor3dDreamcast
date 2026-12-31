#include "Preferences.h"
#include "Tactical.h"
#include "Playtest.h"
#include "Viewport.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <cmath>
#include <future>

namespace en {
void frameTacticalDemo(Viewport& view){
    auto camera=view.camera();
    camera.setMode(View::Perspective);
    float aspect=float(view.width())/std::max(1,view.height());
    camera.restore({1.f,1.f,.35f,19.f,42.f,std::max(11.8f,14.5f/aspect)});
    view.restoreCamera(camera);
}
Scene tacticalDemo(bool connected){
    Scene scene("97f5150a-0b68-48bd-9cc7-f23e9433c913",{});
    scene.space.supports={
        {"c8a24e7d-31a3-4a37-8666-22f011fe0e13","","","Patio","manual",
         {{-3,0,-2},{1,0,-2},{1,0,3},{-3,0,3}},
         {{"d7562ef4-779a-4fcb-81a7-67d438a40547",true,{{-2,0,-1},{-1,0,-1},{-1,0,0},{-2,0,0}}}}},
        {"aac2ff41-50f9-4aa7-a952-9a3c5d8256ef","","","Rampa","manual",
         {{1,0,-1},{3,2,-1},{3,2,1},{1,0,1}},{}},
        {"a9e2538d-088e-4872-b8fe-328ed6bc119e","","","Pasarela","manual",
         {{-1,2,1},{3,2,1},{3,2,2},{-1,2,2}},{}}
    };
    if(connected)scene.space.supports[2].points={{3,2,-1},{5,2,-1},{5,2,1},{3,2,1}};
    auto& cuts=scene.space.supports.front().cuts;
    cuts.push_back({"19f14099-b835-401c-a4a6-90c248698729",false,
        {{-2.75,0,.25},{-2.25,0,.25},{-2.25,0,.75},{-2.75,0,.75}}});
    cuts.push_back({"468ad681-2836-43ca-bf53-845fb27dba7e",false,
        {{-.125,0,-1.75},{.125,0,-1.75},{.125,0,-1.25},{-.125,0,-1.25}}});
    return scene;
}
}
namespace en {
namespace {
using namespace grid;

QString text(const std::string& s){return QString::fromStdString(s);}
QString num(double x){return QString::number(x,'g',9);}
QString compact(const Fraction& f){
    if(f.value.size()<24)return text(f.value);
    auto parts=text(f.value).split('/');
    if(parts.size()!=2)return "Ver detalle";
    bool negative=parts[0].startsWith('-');
    if(negative)parts[0].remove(0,1);
    auto a=parts[0].left(15),b=parts[1].left(15);
    double value=a.toDouble()/b.toDouble()*std::pow(10.,double(parts[0].size()-a.size()-parts[1].size()+b.size()));
    if(!std::isfinite(value)||!value)return "Ver detalle";
    return "≈ "+num(negative?-value:value);
}
QString describe(const Property<Fraction>& v,const std::optional<IntervalValue>& bound){
    if(auto p=known(v))return compact(*p);
    if(!bound)return "Indeterminada";
    if(bound->lower.value==bound->upper.value)return compact(bound->lower);
    return "Acotada · "+compact(bound->lower)+" … "+compact(bound->upper);
}

// Only the snapshot used by the generator can be inspected. Camera and
// visibility changes never participate in this comparison.
bool same(const Scene& a,const Scene& b){
    auto& x=a.space.supports;
    auto& y=b.space.supports;
    if(a.id()!=b.id()||x.size()!=y.size()||a.space.floors.size()!=b.space.floors.size())return false;
    for(size_t i=0;i<a.space.floors.size();++i)
        if(a.space.floors[i].id!=b.space.floors[i].id)return false;
    for(size_t i=0;i<x.size();++i){
        auto& p=x[i];auto& q=y[i];
        if(p.id!=q.id||p.anchor!=q.anchor||p.level!=q.level||p.name!=q.name||
           p.source!=q.source||p.points!=q.points||p.cuts.size()!=q.cuts.size())return false;
        for(size_t j=0;j<p.cuts.size();++j){
            auto& u=p.cuts[j];auto& v=q.cuts[j];
            if(u.id!=v.id||u.hole!=v.hole||u.points!=v.points)return false;
        }
        for(auto id=p.anchor;!id.empty();){
            auto& u=a.entity(id);auto& v=b.entity(id);
            if(u.parent!=v.parent||u.local.position!=v.local.position||
               u.local.scale!=v.local.scale||u.local.rotationDegrees!=v.local.rotationDegrees)return false;
            id=u.parent;
        }
    }
    return true;
}

struct Preview {
    Context frame;
    std::vector<Prepared> input;
    Generation result;
    AccessMap access;
    Network network;
};
struct Hit { const CellEvidence* cell; QString name; };
bool pending(const CellEvidence& c){
    return c.existence!=Existence::Exists || !c.diagnostics.empty();
}
int pieces(const CellEvidence& c){
    if(auto p=known(c.components))return int(p->areas.size());
    return c.bounds && c.bounds->components?int(c.bounds->components->size()):-1;
}
class Panel final: public TacticalPanel {
    Viewport& view;
    const Scene& scene;
    const Uuid& project;
    Uuid projectId;
    std::shared_ptr<Scene> snapshot;
    std::shared_ptr<std::atomic_bool> stop;
    std::future<Preview> worker;
    std::optional<Preview> data;
    std::optional<CellKey> selected;
    quint64 serial=0;
    QDoubleSpinBox *side,*ox,*oz,*angle,*minimum;
    QComboBox *policy,*surface,*state,*traces;
    bool include(Index a,Index b)const{
        return traces->currentIndex()==2||(traces->currentIndex()==1&&(a.i==b.i||a.j==b.j));
    }
    QCheckBox *visible,*selection;
    QPushButton *generateButton;
    QLabel *status,*info;
    QTimer timer;
    QCheckBox *play,*join,*eight,*rootTwo;
    QListWidget* links;
    QDoubleSpinBox *radius,*heightField,*incline,*cost,*diagonal,*speed;
    QLabel* guide;
    QPushButton* confirm;
    QPushButton *diagnose,*alignGrid,*applyProfile;
    QComboBox *fromFloor,*toFloor;
    QLabel* report;
    std::optional<Point> suggestedOrigin;
    QString slopeText(const Uuid& id)const{
        auto& net=data->network;
        auto it=net.slopes.find(id);
        if(it==net.slopes.end())return "Pendiente no evaluada";
        auto& grade=it->second;
        auto angle=grade.displayDegrees?"≈ "+QString::number(*grade.displayDegrees,'g',12)+"°":"sin calcular";
        auto verdict=grade.state==SlopeState::Within?"dentro del límite":
            grade.state==SlopeState::Exceeds?"supera el límite":"sin certificar";
        return QString("Pendiente %1 · Máximo aplicado %2° · %3").arg(angle,num(grade.maximum),verdict);
    }
    // Suggest a grid translation only. The normal generator and the walker
    // must still certify every cell and passage after the user accepts.
    Point alignedOrigin(const Uuid& source,const Junction& seam)const{
        auto& frame=data->frame;
        if(frame.signedDegrees()!=0||frame.policy()!=Policy::Minimum)return seam.origin;
        auto base=frame.origin();
        Point result{base.x,0,base.z};
        int axis=seam.origin[0]==seam.middle[0]?0:2;
        if(seam.origin[axis]!=seam.middle[axis])return seam.origin;
        std::set<Uuid> visited{source};
        std::vector<Uuid> queue{source};
        std::vector<double> phases;
        auto& joins=data->network.junctions;
        for(size_t i=0;i<queue.size();++i){
            auto id=queue[i];
            for(auto it=joins.lower_bound({id,{}});it!=joins.end()&&it->first.first==id;++it){
                auto& j=it->second;
                if(!j.level||(!j.canAlign&&!j.passages))continue;
                auto& next=it->first.second;
                if(visited.insert(next).second)queue.push_back(next);
                if(id>next||j.origin[axis]!=j.middle[axis])continue;
                auto x=(j.origin[axis]-result[axis])/frame.side();
                phases.push_back(x-std::floor(x));
            }
        }
        if(phases.size()<2)return seam.origin;
        // Center the smallest circular arc containing the parallel borders.
        std::sort(phases.begin(),phases.end());
        double gap=-1,phase=0;
        for(size_t i=0;i<phases.size();++i){
            auto next=i+1==phases.size()?phases.front()+1:phases[i+1];
            if(next-phases[i]>gap){
                gap=next-phases[i];phase=(next+phases[i]+1)/2;
            }
        }
        result[axis]+=std::remainder(phase,1.)*frame.side();
        return result;
    }
    QString explain(){
        suggestedOrigin.reset();
        if(!data)return "Generá la cuadrícula para evaluar las conexiones.";
        auto& net=data->network;
        if(!net.unavailable.empty())return text(net.unavailable)+"\nCompatibilidad sin certificar.";
        auto a=fromFloor->currentData().toString().toStdString();
        auto b=toFloor->currentData().toString().toStdString();
        if(a.empty()||b.empty())return "Elegí dos superficies.";
        QStringList lines;
        if(a!=b){
            auto link=net.junctions.find({a,b});
            if(link==net.junctions.end())lines<<"Sin borde común de longitud positiva en X/Z. La superposición o el contacto puntual no bastan. Revisá los vértices con Anclar.";
            else{
                auto& j=link->second;
                if(j.level){
                    lines<<QString("Borde a igual altura · %1 pasos directos en este sentido.").arg(j.passages);
                    if(j.canAlign)suggestedOrigin=alignedOrigin(a,j);
                }
                if(!j.passages)for(auto& why:j.obstacles)lines<<text(why);
            }
        }
        for(auto id:{a,b}){
            int places=0,reachable=0;
            for(auto& [key,place]:net.places)if(key.first==id){
                ++places;if(reach.count(key))++reachable;
            }
            for(auto& layer:data->result.layers)if(layer.owner.surface==id){
                auto name=id==a?fromFloor->currentText():toFloor->currentText();
                lines<<QString("%1 · %2 de %3 centros compatibles%4").arg(name).arg(places).arg(layer.cells.size())
                    .arg(active?QString(" · %1 al alcance").arg(reachable):QString());
                lines<<slopeText(id);
                if(layer.discarded)lines<<QString("%1 descartes por área o cobertura (%2).").arg(layer.discarded)
                    .arg(policy->currentIndex()==2?num(minimum->value())+" %":policy->currentText());
            }
            auto notes=net.issues.find(id);
            if(notes!=net.issues.end())for(auto& s:notes->second)lines<<"• "+text(s);
            if(a==b)break;
        }
        if(suggestedOrigin)lines<<QString("Origen propuesto X/Z ≈ %1 / %2 m. Solo cambia la cuadrícula. Regenerá para verificar los pasos.")
            .arg(num((*suggestedOrigin)[0]),num((*suggestedOrigin)[2]));
        return lines.join("\n");
    }
    void refreshReport(){
        if(!diagnose->isChecked())return;
        report->setText(explain());alignGrid->setEnabled(suggestedOrigin.has_value()&&!moving);
    }
    void inspectFailure(const Address& goal){
        auto a=pawn->first,b=goal.first;
        auto& net=data->network;
        if(a!=b&&!net.junctions.count({a,b})){
            std::set<Uuid> reached;
            for(auto& id:reach)reached.insert(id.first);
            for(auto& [pair,entry]:net.junctions)
                if(reached.count(pair.first)&&!reached.count(pair.second)&&!entry.passages){
                    a=pair.first;b=pair.second;if(b==goal.first)break;
                }
        }
        fromFloor->setCurrentIndex(fromFloor->findData(text(a)));
        toFloor->setCurrentIndex(toFloor->findData(text(b)));
        diagnose->setChecked(true);refreshReport();
        verticalScrollBar()->setValue(0);
    }
    std::optional<Address> pawn;
    bool active=false,moving=false;
    std::set<Address> reach;
    std::vector<Address> path;
    std::vector<Point> walk;
    std::vector<Uuid> walkSupports;
    Point position{};
    QElapsedTimer elapsed;
    QTimer advance;
    QCheckBox* explore=nullptr;
    QComboBox* origin;
    QPushButton* restart;
    QTimer pulse;
    QElapsedTimer clock;
    QSet<int> pressed;
    std::unique_ptr<Exploration> roaming;
    // One viewport character. The modes exchange its support and exact center;
    // the animation only interpolates its displayed position on the same plane.
    QPushButton* switchMode=nullptr;
    bool entering=false;
    std::optional<Address> landing;
    void controls(bool enabled){
        switchMode->setEnabled(enabled);
        explore->setEnabled(enabled);
        restart->setEnabled(enabled);
        origin->setEnabled(enabled);
    }
    void keepFree(QString why){
        entering=false;landing.reset();controls(true);
        guide->setText("Seguís en exploración · "+why);
        status->setText("Exploración libre");
        view.setFocus();clock.restart();pulse.start(16);view.update();
    }
    void requestTactical(){
        if(!roaming||!current()||entering||worker.valid())return;
        pressed.clear();pulse.stop();controls(false);
        entering=true;
        guide->setText("Buscando un centro accesible en este apoyo…");
        if(data)alignCharacter();
        else run();
    }
    void alignCharacter(){
        auto& net=data->network;
        if(!net.unavailable.empty()){keepFree(text(net.unavailable));return;}
        landing=roaming->entry(net);
        if(!landing){
            auto reason=text(roaming->message());
            keepFree(reason.isEmpty()?"No hay centros compatibles en este apoyo.":
                     "Sin trayecto directo a un centro compatible. "+reason);
            return;
        }
        walk={position,net.places.at(*landing).position};
        moving=true;beforePause=0;elapsed.start();advance.start(16);
        guide->setText("Centrando la ficha en el mismo apoyo…");
        view.update();
    }
    void finishEntry(){
        pawn=landing;landing.reset();entering=false;
        roaming.reset();controls(true);
        explore->setChecked(false);
        play->setChecked(true);selectPawn();
    }
    bool resumeCharacter(){
        if(moving||!current()||!data||!pawn)return false;
        auto candidate=std::make_unique<Exploration>(data->input,profile());
        if(!candidate->resume(*pawn,data->network)){
            guide->setText("Seguís en modo táctico · "+text(candidate->message()));
            return false;
        }
        origins();
        origin->setCurrentIndex(origin->findData(text(pawn->first)));
        roaming=std::move(candidate);
        resetWalk();pressed.clear();clock.start();pulse.start(16);
        view.setFocus();
        return true;
    }
    Entity actor{QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),"Explorador",{}, {}, {}};
    QComboBox* models=nullptr;
    void selectionHint(){
        guide->setText(actor.mesh.resource.empty()
            ?"Seleccioná la ficha dorada o pulsá Seleccionar."
            :"Seleccioná el personaje o pulsá Seleccionar.");
    }
    void updateModels(){
        QSignalBlocker guard(models);
        models->clear();models->addItem("Marcador provisional");
        for(auto& asset:view.catalog())if(view.imported(asset.mesh)){
            models->addItem(QIcon(view.icons.value(asset.key())),asset.name,asset.key());
            models->setItemData(models->count()-1,QString::fromUtf8(asset.key()),Qt::ToolTipRole);
            if(actor.mesh==asset.mesh)models->setCurrentIndex(models->count()-1);
        }
        if(!models->currentIndex()){actor.mesh={};actor.instance.id.clear();}
        if(pawn&&!active&&play->isChecked())selectionHint();
        view.update();
    }
    void characterControls(QVBoxLayout* box){
        auto button=new QPushButton("Personaje 3D");
        button->setObjectName("appearanceToggle");button->setCheckable(true);box->addWidget(button);
        auto panel=new QWidget;box->addWidget(panel);panel->hide();
        connect(button,&QPushButton::toggled,panel,&QWidget::setVisible);
        auto form=new QFormLayout(panel);form->setContentsMargins(0,0,0,0);
        models=new QComboBox;models->setObjectName("characterModel");
        models->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
        models->setIconSize({42,30});form->addRow(models);
        auto note=new QLabel("Importá un glTF o GLB estático en la biblioteca (Ctrl+B). Ajustes visuales temporales · sin efecto sobre la huella.");
        note->setWordWrap(true);form->addRow(note);
        connect(&view,&Viewport::modelsChanged,this,[this]{updateModels();});
        updateModels();
        connect(models,&QComboBox::currentIndexChanged,this,[this](int index){
            view.cancelPlacement();
            actor.mesh={};actor.instance.id.clear();
            if(index>0)for(auto& asset:view.catalog())if(asset.key()==models->currentData().toByteArray()){
                actor.mesh=asset.mesh;
                actor.instance.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
                break;
            }
            if(pawn&&!active&&play->isChecked())selectionHint();
            view.update();
        });
        auto field=[&](QString label,QString key,double limit,double step,auto apply){
            auto edit=new QDoubleSpinBox;
            edit->setObjectName("character"+key);edit->setDecimals(4);
            edit->setRange(key=="Scale" ? .0001 : -limit,limit);edit->setSingleStep(step);
            edit->setValue(key=="Scale"?1:0);edit->setKeyboardTracking(false);
            form->addRow(label,edit);
            connect(edit,&QDoubleSpinBox::valueChanged,this,[this,apply](double value){
                apply(float(value));view.update();
            });
        };
        field("Escala","Scale",10000,.1,[this](float x){actor.instance.offset.scale={x,x,x};});
        for(int i:{1,0,2}){
            QString axis=QString("XYZ").mid(i,1);
            field("Giro "+axis+" (°)","Rotation"+axis,360,5,[this,i](float x){actor.instance.offset.rotationDegrees[i]=x;});
        }
        for(int i=0;i<3;++i){
            QString axis=QString("XYZ").mid(i,1);
            field("Local "+axis+" (m)","Offset"+axis,10000,.05,[this,i](float x){actor.instance.offset.position[i]=x;});
        }
    }
    void face(Point a,Point b){
        auto dx=b[0]-a[0],dz=b[2]-a[2];
        if(dx||dz)actor.local.rotationDegrees[1]=float(std::atan2(dx,dz)*180/std::acos(-1.));
    }
    Point cameraSubject()const override{
        return snapshot&&(roaming||pawn)?position:Point{};
    }
    const Entity* character()override{
        if(!presenting()||actor.mesh.resource.empty()||
           !(roaming||(pawn&&play->isChecked()&&visible->isChecked()))||!current())return nullptr;
        for(int i=0;i<3;++i)actor.local.position[i]=float(position[i]);
        return &actor;
    }
    bool inGame=false,paused=false;
    qint64 beforePause=0;
    std::optional<Walker> sessionProfile;
    std::optional<Settings> sessionGrid;
    Settings settings() const {
        if(sessionGrid)return *sessionGrid;
        return {side->value(),ox->value(),oz->value(),angle->value(),
                Policy(policy->currentIndex()),minimum->value()/100};
    }
    bool presenting() const {return inGame||isVisible();}
    void suspend(bool on) override {
        if(paused==on)return;
        pressed.clear();paused=on;
        if(view.gameCamera){view.gameCamera->basis.reset();view.gameCamera->drag.reset();}
        if(on){
            if(moving)beforePause+=elapsed.elapsed();
            pulse.stop();advance.stop();timer.stop();
        }else{
            timer.start(80);
            if(moving){elapsed.start();advance.start(16);}
            else if(roaming&&!entering){clock.start();pulse.start(16);}
        }
    }
    PlaySetup capture() override {
        if(moving||worker.valid())throw std::runtime_error("Esperá a que termine el movimiento o el cálculo.");
        PlaySetup setup{actor,profile(),settings(),speed->value(),
            origin->currentData().toString().toStdString(),{}};
        if(current()){
            if(roaming)setup.initial=std::make_shared<Exploration>(*roaming);
            else if(pawn&&data&&play->isChecked()){
                auto start=std::make_shared<Exploration>(data->input,setup.profile);
                if(!start->resume(*pawn,data->network))throw std::runtime_error(start->message());
                setup.initial=std::move(start);
            }
        }
        return setup;
    }
    void beginGame(const PlaySetup* setup,QHBoxLayout* hud) override {
        inGame=true;
        hud->addWidget(guide,1);hud->addWidget(switchMode);hud->addWidget(confirm);
        guide->setVisible(true);switchMode->setVisible(true);
        if(setup){
            actor=setup->actor;
            auto& w=setup->profile;
            radius->setValue(w.radius);heightField->setValue(w.height);incline->setValue(w.slope);
            speed->setValue(setup->speed);
            sessionProfile=w;sessionGrid=setup->grid;
            origins();
            auto index=origin->findData(text(setup->start));
            if(index>=0){origin->setCurrentIndex(index);explicitOrigin=true;}
            if(setup->initial)roaming=std::make_unique<Exploration>(*setup->initial);
        }
        explore->setChecked(true);
        if(!roaming)switchMode->setDisabled(true);
    }
    void origins(){
        auto previous=origin->currentData();
        QSignalBlocker block(origin);
        origin->clear();
        int i=0;
        for(auto& s:scene.space.supports)origin->addItem(QString::number(++i)+" · "+text(s.name),text(s.id));
        if(origin->findData(previous)>=0)origin->setCurrentIndex(origin->findData(previous));
    }
    void freeStatus(){
        position=roaming->position();trackCamera();
        auto id=roaming->surface();
        QString name;
        for(auto& s:scene.space.supports)if(s.id==id)name=text(s.name);
        auto why=text(roaming->message());
        guide->setText(name+QString(" · X %1   Y %2   Z %3 m").arg(position[0],0,'f',3).arg(position[1],0,'f',3).arg(position[2],0,'f',3)+
                       "\n"+(why.isEmpty()?(inGame?"WASD o flechas · Esc para pausar":"WASD o flechas · Esc para salir"):why));
        view.update();
    }
    bool explicitOrigin=false;
    void startFree(){
        invalidate();
        if(worker.valid()){guide->setText("Esperá la cancelación y pulsá Reiniciar.");return;}
        origins();
        if(!origin->count()){guide->setText("Dibujá una superficie y reiniciá.");return;}
        snapshot=std::make_shared<Scene>(scene);projectId=project;
        refreshLinks();
        try{
            auto input=prepareCertified(*snapshot,projectId.empty()?"temporary":projectId,{++serial,serial});
            roaming=std::make_unique<Exploration>(input,profile());
            auto id=origin->currentData().toString().toStdString();
            for(size_t i=0;i<input.size();i++){
                auto& p=input[(size_t(origin->currentIndex())+i)%input.size()];
                if(explicitOrigin&&p.owner.surface!=id)continue;
                id=p.owner.surface;
                if(p.outline.empty())continue;
                long double x=0,z=0;
                for(auto& q:p.outline){x+=q[0];z+=q[2];}
                x/=p.outline.size();z/=p.outline.size();
                // Try the center, then interior candidates toward vertices and edge midpoints.
                bool placed=roaming->place(id,x,z);
                for(size_t i=0;!placed&&i<p.outline.size();++i){
                    auto& a=p.outline[i];auto& b=p.outline[(i+1)%p.outline.size()];
                    for(double t:{.5,.25,.75}){
                        if(roaming->place(id,x+(a[0]-x)*t,z+(a[2]-z)*t)||
                           roaming->place(id,x+((a[0]+b[0])/2-x)*t,z+((a[2]+b[2])/2-z)*t)){
                            placed=true;break;
                        }
                    }
                }
                if(!roaming->surface().empty()){
                    origin->setCurrentIndex(origin->findData(text(id)));break;
                }
            }
            if(roaming->surface().empty()){
                guide->setText("Sin inicio automático. "+text(roaming->message())+" Probá otro apoyo.");
                roaming.reset();return;
            }
            status->setText("Exploración libre · sin casillas");
            view.setFocus();clock.start();pulse.start(16);freeStatus();
        }catch(const std::exception& e){roaming.reset();guide->setText(QString::fromUtf8(e.what()));}
    }
    void trackCamera(Uuid support={}){
        if(!view.gameCamera)return;
        auto& rig=*view.gameCamera;
        rig.support=!support.empty()?support:roaming?roaming->surface():pawn?pawn->first:Uuid{};
        rig.heading=actor.local.rotationDegrees[1];
        rig.player={float(position[0]),float(position[1]),float(position[2])};
        // Resolve before publishing a mode switch, even before the next navigation tick.
        if(rig.director.initialized&&rig.director.mode!=rig.tactical){
            rig.director.resolve(rig,scene,0);
            rig.advance(scene,0,double(view.width())/std::max(1,view.height()),view.frameScale);
        }
        view.restoreCamera(rig.pose());
    }
    bool eventFilter(QObject* target,QEvent* event)override{
        if(target==&view&&inGame&&event->type()==QEvent::MouseButtonPress){
            auto mouse=static_cast<QMouseEvent*>(event);
            if(mouse->button()==Qt::LeftButton&&!(mouse->modifiers()&Qt::AltModifier)){
                if(!paused&&(!view.gameCamera||view.gameCamera->characterAllowed())){view.setFocus();pick(mouse->position());}
                return true;
            }
        }
        if(target==&view&&roaming&&!paused){
            if(event->type()==QEvent::FocusOut)pressed.clear();
            if(event->type()==QEvent::KeyPress||event->type()==QEvent::KeyRelease){
                auto k=static_cast<QKeyEvent*>(event);
                if(entering)return true;
                if(!inGame&&k->key()==Qt::Key_Escape){explore->setChecked(false);return true;}
                if(input::movement().resolve(k->key())){
                    if(!k->isAutoRepeat()){
                        if(event->type()==QEvent::KeyPress)pressed.insert(k->key());
                        else pressed.remove(k->key());
                        if(pressed.empty()&&view.gameCamera)view.gameCamera->basis.reset();
                    }
                    return true;
                }
            }
        }
        return TacticalPanel::eventFilter(target,event);
    }
    void freeTick(){
        if(paused)return;
        double dt=std::min(.05,clock.restart()/1000.);
        if(!presenting()||!view.hasFocus()||!view.isActiveWindow()){pressed.clear();return;}
        if(view.gameCamera&&!view.gameCamera->characterAllowed())return;
        if(pressed.empty()||!current()||!roaming)return;
        auto down=[&](input::Action a){return int(input::movement().held(a,pressed));};
        double x=down(input::WalkRight)-down(input::WalkLeft);
        double z=down(input::WalkDown)-down(input::WalkUp);
        if(view.gameCamera){
            auto d=view.gameCamera->direction(x,z,actor.local.rotationDegrees[1]);
            x=d.x();z=d.y();
        }
        if(!x&&!z)return;
        double length=speed->value()*dt/std::hypot(x,z);
        if(roaming->move(x*length,z*length))face(position,roaming->position());
        freeStatus();
    }
    void refreshLinks(){
        QSignalBlocker block(links);
        auto previous=profile().isolated;
        links->clear();
        for(auto& s:scene.space.supports){
            auto row=new QListWidgetItem(text(s.name),links);
            row->setData(Qt::UserRole,text(s.id));
            row->setCheckState(previous.count(s.id)?Qt::Unchecked:Qt::Checked);
        }
    }
    Walker profile()const{
        if(sessionProfile)return *sessionProfile;
        Walker w{radius->value(),heightField->value(),incline->value(),cost->value(),
                rootTwo->isChecked()?cost->value()*std::sqrt(2.):diagonal->value(),
                eight->isChecked(),join->isChecked(),{}};
        for(int i=0;i<links->count();++i)if(links->item(i)->checkState()==Qt::Unchecked)
            w.isolated.insert(links->item(i)->data(Qt::UserRole).toString().toStdString());
        return w;
    }
    void resetWalk(){
        advance.stop();moving=active=false;pawn.reset();reach.clear();path.clear();walk.clear();
        confirm->setEnabled(false);
        guide->setText("Generá la cuadrícula para empezar.");
    }
    void spawn(){
        resetWalk();
        if(!data)return;
        auto& net=data->network;
        auto previousA=fromFloor->currentData(),previousB=toFloor->currentData();
        for(auto box:{fromFloor,toFloor}){
            QSignalBlocker block(box);box->clear();
            int n=0;
            for(auto& s:snapshot->space.supports)box->addItem(QString::number(++n)+" · "+text(s.name),text(s.id));
        }
        if(fromFloor->findData(previousA)>=0&&toFloor->findData(previousB)>=0){
            fromFloor->setCurrentIndex(fromFloor->findData(previousA));
            toFloor->setCurrentIndex(toFloor->findData(previousB));
        }else for(auto& [pair,j]:net.junctions)if(!j.passages){
            fromFloor->setCurrentIndex(fromFloor->findData(text(pair.first)));
            toFloor->setCurrentIndex(toFloor->findData(text(pair.second)));break;
        }
        if(fromFloor->currentIndex()==toFloor->currentIndex()&&toFloor->count()>1)toFloor->setCurrentIndex(1);
        refreshReport();
        if(!inGame&&!entering)for(auto& [pair,j]:net.junctions)if(j.canAlign){
            status->setText(status->text()+"\nSin centros vecinos en una unión. Revisá el origen en Diagnóstico de conexiones.");
            break;
        }
        if(entering){alignCharacter();return;}
        if(net.places.empty()){
            guide->setText(net.unavailable.empty()?"Sin posiciones compatibles. Revisá el diagnóstico.":text(net.unavailable));
            diagnose->setChecked(true);return;
        }
        for(auto& s:snapshot->space.supports){
            auto first=net.places.lower_bound({s.id,{INT64_MIN,INT64_MIN}});
            if(first==net.places.end()||first->first.first!=s.id)continue;
            pawn=first->first;
            Address start{s.id,{-2,0}};
            if(net.places.count(start))pawn=start;
            break;
        }
        if(!pawn)return;
        position=net.places.at(*pawn).position;
        selectionHint();
    }
    void selectPawn(){
        if(!current()||!pawn||moving)return;
        play->setChecked(true);visible->setChecked(true);selection->setChecked(true);
        state->setCurrentIndex(0);surface->setCurrentIndex(0);
        active=true;reach=data->network.reachable(*pawn);
        refreshReport();
        path.clear();walk.clear();confirm->setEnabled(false);
        guide->setText(QString("%1 destinos · Elegí una casilla azul.").arg(reach.size()-1));
        view.update();
    }
    void begin(){
        if(view.gameCamera&&!view.gameCamera->characterAllowed())return;
        if(!current()||moving||path.size()<2||!play->isChecked()||!visible->isChecked())return;
        moving=true;beforePause=0;elapsed.start();advance.start(16);confirm->setEnabled(false);
        refreshReport();
        guide->setText("En movimiento…");
    }
    void tick(){
        if(paused||!current()||!moving)return;
        double left=(beforePause+elapsed.elapsed())*.001*speed->value();
        for(size_t k=1;k<walk.size();++k){
            auto a=walk[k-1],b=walk[k];
            double d=std::hypot(a[0]-b[0],a[1]-b[1],a[2]-b[2]);
            if(left<d){
                face(a,b);
                for(int axis=0;axis<3;++axis)position[axis]=a[axis]+(b[axis]-a[axis])*left/d;
                trackCamera(!entering&&k<=walkSupports.size()?walkSupports[k-1]:Uuid{});
                guide->setText("En movimiento · Y = "+QString::number(position[1],'f',2)+" m");
                view.update();return;
            }
            left-=d;
        }
        if(walk.size()>1)face(walk[walk.size()-2],walk.back());
        position=walk.back();trackCamera(!entering&&!path.empty()?path.back().first:Uuid{});moving=false;advance.stop();
        if(entering){finishEntry();return;}
        pawn=path.back();
        selectPawn();
        for(auto& s:snapshot->space.supports)if(s.id==pawn->first)
            guide->setText(QString("Llegaste a %1 · Y = %2 m\nElegí otro destino.").arg(text(s.name),num(position[1])));
    }
    void target(Address id){
        if(!pawn||moving)return;
        if(id==*pawn){selectPawn();return;}
        if(!active)return;
        if(!path.empty()&&id==path.back()){begin();return;}
        auto& net=data->network;
        path=net.route(*pawn,id);walk.clear();confirm->setEnabled(!path.empty());
        if(path.empty()){
            auto reason=net.refused.find(id);
            guide->setText(reason==net.refused.end()?"Sin ruta. Revisá el diagnóstico de conexiones.":text(reason->second));
            inspectFailure(id);return;
        }
        double sum=0;walk.push_back(position);walkSupports.clear();
        for(size_t i=1;i<path.size();++i){
            auto e=net.edge(path[i-1],path[i]);
            sum+=e->cost;
            if(e->seam){walk.push_back(*e->seam);walkSupports.push_back(path[i-1].first);}
            walkSupports.push_back(path[i].first);
            walk.push_back(net.places.at(path[i]).position);
        }
        guide->setText(QString("%1 pasos · Costo %2\nRepetí el clic o pulsá Confirmar.").arg(path.size()-1).arg(num(sum)));
    }
    void drawWalk(QPainter& p);
    const Access& accessFor(const CellEvidence& c)const{
        static const Access unknown{};
        auto it=data->access.cells.find({c.key.owner.surface,c.key.index});
        return it==data->access.cells.end()?unknown:it->second;
    }
    bool matches(const CellEvidence& c)const{
        auto stateAt=accessFor(c).center;
        switch(state->currentIndex()){
        case 1:return stateAt==CenterAccess::Clear;
        case 2:return pieces(c)>1;
        case 3:return stateAt==CenterAccess::Unknown||pending(c);
        case 4:return stateAt==CenterAccess::Blocked;
        default:return true;
        }
    }
    void clearSelection(){
        selected.reset();
        info->setText("Hacé clic en una casilla. Repetí el clic para alternar pisos.");
        info->setToolTip({});
        view.update();
    }
    void invalidate(){
        if(entering){entering=false;landing.reset();controls(true);}
        pulse.stop();pressed.clear();roaming.reset();
        if(!snapshot)return;
        resetWalk();
        if(stop)*stop=true;
        snapshot.reset();data.reset();
        suggestedOrigin.reset();refreshReport();
        surface->clear();surface->addItem("Todas las superficies");
        status->setText("Cambios pendientes · Regenerá la cuadrícula.");
        if(explore&&explore->isChecked()){
            guide->setText("Cambios pendientes · Reiniciá la exploración.");
            status->setText("Exploración detenida");
        }
        clearSelection();
    }
    bool current(){
        if(!snapshot)return false;
        try{
            if(projectId==project && same(scene,*snapshot))return true;
        }catch(const std::out_of_range&){}
        invalidate();
        return false;
    }
    void refresh(){
        if(paused)return;
        current();
        if(!worker.valid() || worker.wait_for(std::chrono::seconds(0))!=std::future_status::ready)return;
        generateButton->setText("Regenerar");
        generateButton->setEnabled(true);
        applyProfile->setEnabled(true);
        try{
            auto result=worker.get();
            if(!snapshot||*stop)return;
            data.emplace(std::move(result));
            int count=0,unknown=0,blocked=0;
            size_t discarded=0;
            QStringList errors;
            for(auto& layer:data->result.layers){
                discarded+=layer.discarded;
                for(auto& c:layer.cells){
                    if(accessFor(c).center==CenterAccess::Blocked)++blocked;
                    if(pending(c)||accessFor(c).center==CenterAccess::Unknown)++unknown;
                    else ++count;
                }
                for(auto& d:layer.status.diagnostics)errors<<text(d.consequence);
            }
            for(auto& d:data->result.status.diagnostics)errors<<text(d.consequence);
            errors.removeDuplicates();
            errors.replaceInStrings("surface budget exceeded","Límite de recursos alcanzado. Probá aumentar el lado.");
            errors.replaceInStrings("incomplete surface","Superficie incompleta");
            errors.replaceInStrings("partial cell evidence","Hay propiedades sin certificar");
            errors.replaceInStrings("uncertified orientation","Orientación sin certificar");
            errors.replaceInStrings("uncertified surface transform","Transformación sin certificar");
            status->setText(QString("%1 casillas · %2 descartadas\n%3 sin resolver · %5 bloqueadas%4")
                .arg(count).arg(discarded).arg(unknown)
                .arg(data->result.status.ready()?QString():" · PARCIAL\n"+errors.join(" · ")).arg(blocked));
            surface->clear();surface->addItem("Todas las superficies");
            for(auto& v:snapshot->space.supports)surface->addItem(text(v.name),text(v.id));
            for(auto& [id,reasons]:data->network.issues)for(auto& reason:reasons)
                if(reason.find("Plano sin certificar")==0||reason.find("Interior por intervalos")==0)status->setText(status->text()+"\n"+text(id)+" · "+text(reason));
            visible->setChecked(true);
            clearSelection();
            spawn();
        }catch(const std::exception& e){
            if(entering){keepFree(QString::fromUtf8(e.what()));return;}
            invalidate();status->setText("Generación interrumpida · "+QString::fromUtf8(e.what()));
        }
    }
    void showCell(const CellEvidence& c,const QString& name){
        selected=c.key;
        auto k=c.key.index;
        auto pos=display(c.nominalCenter());
        CertifiedBounds empty;
        auto& b=c.bounds?*c.bounds:empty;
        QString coverage=describe(c.coverage,b.coverage);
        if(auto f=known(c.coverage)){
            auto values=text(f->value).split('/');
            double d=values[0].toDouble()/(values.size()==2?values[1].toDouble():1.);
            if(std::isfinite(d)&&(!d?f->value=="0":true))coverage="≈ "+num(d*100)+" %  ("+coverage+")";
        }
        QStringList classes={"Exterior","Interior","Borde exterior","Hueco","Borde de hueco"};
        auto cl=known(c.center);
        QString owners="Sin determinar";
        auto ownersCount=known(c.components)?int(known(c.components)->owners.size()):
                         b.owners?int(b.owners->size()):-1;
        if(ownersCount>=0)owners=QString::number(ownersCount);
        QString verdict=c.existence==Existence::Discarded?"Descartada":
            pending(c)?"Evidencia incompleta":"Apoyo geométrico";
        QString details=QString("%1  ·  (%2, %3)\n%4\nCentro X/Z ≈ %5\nAltura Y (m)  %6\nCobertura  %7\nÁrea (m²)  %8\nCentro  %9")
            .arg(name).arg(k.i).arg(k.j).arg(verdict)
            .arg(pos?num(pos->x)+" / "+num(pos->z):"Indeterminado")
            .arg(describe(c.height,b.height),coverage,describe(c.area,b.area),
                 cl?classes[int(*cl)]:"Indeterminado");
        details+="\nComponentes  "+(pieces(c)<0?QString("?"):QString::number(pieces(c)))+
                 "  ·  Centro en "+owners;
        if(c.existence==Existence::Discarded)details+="\nSin área positiva o no cumple la política elegida.";
        for(auto& d:c.diagnostics)details+="\n"+text(d.consequence);
        info->setText(details);
        QString tip=text(c.key.owner.surface);
        if(c.existence==Existence::Exists){
            auto& a=accessFor(c);
            QString reason=a.unsupported?"Bloqueada · Centro sin apoyo":
                a.center==CenterAccess::Blocked?(a.boundary?"Bloqueada · Borde de exclusión":"Bloqueada · Exclusión central"):
                a.center==CenterAccess::Clear?"Centro libre":"Indeterminada · Centro o exclusión sin certificar";
            details=reason+"\n"+slopeText(c.key.owner.surface)+"\n"+details+"\nÁrea restringida (m²)  "+
                (a.restrictedArea?compact(*a.restrictedArea):"Indeterminada");
            if(a.restrictedShare)details+="\nFracción restringida  "+compact(*a.restrictedShare);
            for(auto& ref:a.affected){
                details+="\nExclusión "+text(ref.exclusion).left(8);
                tip+="\n"+text(ref.exclusion);
            }
            QStringList causes={"continuo","exclusión","hueco","fuera del apoyo","sin certificar","centro bloqueado"};
            for(auto& s:a.segments)if(include(k,s.other))
                details+=QString("\n→ (%1, %2)  %3").arg(s.other.i).arg(s.other.j).arg(causes[int(s.result)]);
            info->setText(details);
        }
        auto exact=[&](QString label,const Property<Fraction>& field,const std::optional<IntervalValue>& bounds){
            if(auto f=known(field))tip+="\n"+label+"  "+text(f->value);
            else if(bounds)tip+="\n"+label+"  ["+text(bounds->lower.value)+", "+text(bounds->upper.value)+"]";
        };
        exact("Cobertura",c.coverage,b.coverage);exact("Área",c.area,b.area);exact("Altura",c.height,b.height);
        info->setToolTip(tip);
        if(!play->isChecked())QTimer::singleShot(0,this,[this]{ensureWidgetVisible(info,0,10);});
        view.update();
    }
    void render(QPainter*,QPointF,std::vector<Hit>*,const Preview* overlay=nullptr);
public:
    ~Panel() override {if(stop)*stop=true;}
    Panel(Viewport& v,const Scene& s,const Uuid& id):view(v),scene(s),project(id){
        setObjectName("tacticalPanel");
        setFixedWidth(302);setWidgetResizable(true);
        setFrameShape(QFrame::NoFrame);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        auto body=new QWidget;
        body->setObjectName("tacticalBody");
        setWidget(body);
        body->setStyleSheet(R"(
            #tacticalBody {background:#202633;}
            QPushButton,QComboBox,QLineEdit {background:#151d2b;border:1px solid #465570;border-radius:4px;padding:5px;}
            QPushButton:hover {background:#345075;}
            QPushButton#tacticalRun {background:#225b9e;border:1px solid #508bd0;font-weight:bold;padding:8px;}
            QPushButton#tacticalRun:hover {background:#3073be;}
            QComboBox QAbstractItemView {background:#192335;selection-background-color:#305888;}
            QLabel#tacticalInfo {background:#151d2b;border-radius:5px;padding:9px;}
        )");
        auto box=new QVBoxLayout(body);
        box->setContentsMargins(13,12,13,12);box->setSpacing(7);
        auto label=[&](QString t,QString style={}){
            auto w=new QLabel(t);
            w->setTextFormat(Qt::PlainText);w->setWordWrap(true);
            w->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Minimum);
            w->setStyleSheet(style);box->addWidget(w);return w;
        };
        label("Cuadrícula táctica","font-size:16px;font-weight:bold");
        label("Vista temporal · Sin guardar","color:#9bb8df");
        play=new QCheckBox("Movimiento de prueba");play->setObjectName("motionPlay");box->addWidget(play);
        guide=label("Generá la cuadrícula para empezar.","color:#ffe19a;font-weight:bold;");
        guide->setObjectName("motionGuide");
        switchMode=new QPushButton("Pasar a exploración libre");
        switchMode->setObjectName("switchMode");box->addWidget(switchMode);
        connect(switchMode,&QPushButton::clicked,this,[this]{
            if(moving||worker.valid()){guide->setText("Esperá a que termine el movimiento o el cálculo.");return;}
            if(explore->isChecked()){
                if(roaming)requestTactical();
                else explore->setChecked(false);
            }else explore->setChecked(true);
        });
        auto buttons=new QHBoxLayout;box->addLayout(buttons);
        auto choose=new QPushButton("Seleccionar");choose->setObjectName("motionSelect");
        confirm=new QPushButton("Confirmar");confirm->setEnabled(false);confirm->setObjectName("motionConfirm");
        buttons->addWidget(choose);buttons->addWidget(confirm);
        connect(choose,&QPushButton::clicked,this,[this]{selectPawn();});
        connect(confirm,&QPushButton::clicked,this,[this]{begin();});
        connect(&advance,&QTimer::timeout,this,[this]{tick();});
        connect(play,&QCheckBox::toggled,this,[this](bool on){
            if(!on){active=false;path.clear();walk.clear();moving=false;advance.stop();confirm->setEnabled(false);
                if(pawn&&data)position=data->network.places.at(*pawn).position;
                guide->setText("Inspección geométrica");}
            else if(pawn)selectionHint();
            view.update();
        });
        explore=new QCheckBox("Exploración libre",body);explore->setObjectName("freeMode");explore->hide();
        origin=new QComboBox;origin->setObjectName("freeOrigin");origin->setToolTip("Superficie de inicio");
        origin->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
        box->addWidget(origin);origin->hide();
        restart=new QPushButton("Reiniciar exploración");restart->setObjectName("freeReset");box->addWidget(restart);restart->hide();
        view.installEventFilter(this);
        connect(&pulse,&QTimer::timeout,this,[this]{freeTick();});
        connect(restart,&QPushButton::clicked,this,[this]{startFree();});
        connect(origin,&QComboBox::activated,this,[this]{explicitOrigin=true;startFree();});
        connect(explore,&QCheckBox::toggled,this,[this,choose](bool on){
            bool resume=on&&pawn.has_value();
            if(resume&&!resumeCharacter()){
                QSignalBlocker guard(explore);explore->setChecked(false);return;
            }
            if(view.gameCamera){
                view.gameCamera->tactical=!on;
                view.gameCamera->basis.reset();
                view.gameCamera->drag.reset();
                trackCamera();
            }
            switchMode->setText(on?"Pasar a modo táctico":"Pasar a exploración libre");
            if(on)play->setChecked(false);
            play->setVisible(!on);choose->setVisible(!on);confirm->setVisible(!on);
            origin->setVisible(on);restart->setVisible(on);
            applyProfile->setText(on?"Aplicar perfil y reiniciar":"Aplicar perfil y regenerar");
            generateButton->setVisible(!on);diagnose->setChecked(false);diagnose->setVisible(!on);
            if(on){
                if(inGame&&roaming&&!resume){
                    snapshot=std::make_shared<Scene>(scene);projectId=project;
                    clock.start();pulse.start(16);freeStatus();
                }else if(!resume)startFree();
                else freeStatus();
            }else if(!pawn){invalidate();guide->setText("Generá la cuadrícula para empezar.");}
            view.update();
        });
        characterControls(box);
        auto options=new QPushButton("Perfil y reglas de paso");options->setCheckable(true);box->addWidget(options);
        diagnose=new QPushButton("Diagnóstico de conexiones");diagnose->setObjectName("motionDiagnostics");
        diagnose->setCheckable(true);box->addWidget(diagnose);
        auto panel=new QWidget;auto rows=new QVBoxLayout(panel);rows->setContentsMargins(0,0,0,0);
        box->addWidget(panel);panel->hide();
        fromFloor=new QComboBox;toFloor=new QComboBox;
        for(auto cb:{fromFloor,toFloor}){
            cb->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
            rows->addWidget(new QLabel(cb==fromFloor?"Desde":"Hasta"));rows->addWidget(cb);
            connect(cb,&QComboBox::currentIndexChanged,this,[this]{refreshReport();});
        }
        report=new QLabel;report->setWordWrap(true);report->setTextFormat(Qt::PlainText);
        report->setObjectName("motionReport");report->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Minimum);
        report->setStyleSheet("background:#151d2b;border-radius:5px;padding:7px;color:#cde2ff;");
        rows->addWidget(report);
        alignGrid=new QPushButton("Usar este origen y regenerar");alignGrid->setObjectName("alignJunction");rows->addWidget(alignGrid);
        connect(diagnose,&QPushButton::toggled,this,[this,panel](bool on){panel->setVisible(on);refreshReport();});
        connect(alignGrid,&QPushButton::clicked,this,[this]{
            if(!current()||!suggestedOrigin||moving||worker.valid())return;
            auto p=*suggestedOrigin;ox->setValue(p[0]);oz->setValue(p[2]);run();
        });
        auto config=new QWidget;auto fields=new QFormLayout(config);
        fields->setContentsMargins(0,0,0,0);box->addWidget(config);config->hide();
        connect(options,&QPushButton::toggled,config,&QWidget::setVisible);
        auto param=[&](QString title,QString key,double initial,double maximum,QString units){
            auto spin=new QDoubleSpinBox;spin->setObjectName(key);spin->setDecimals(3);
            spin->setRange(0.001,maximum);spin->setSingleStep(.05);spin->setValue(initial);
            spin->setSuffix(units);spin->setKeyboardTracking(false);fields->addRow(title,spin);
            connect(spin,&QDoubleSpinBox::valueChanged,this,[this]{invalidate();});return spin;
        };
        radius=param("Radio","motionRadius",.25,100," m");
        heightField=param("Altura","motionHeight",1.75,100," m");
        incline=param("Pendiente máx.","motionSlope",45,90,"°");incline->setMinimum(0);incline->setSingleStep(1);
        applyProfile=new QPushButton("Aplicar perfil y regenerar");
        applyProfile->setObjectName("applyProfile");fields->addRow(applyProfile);
        connect(applyProfile,&QPushButton::clicked,this,[this]{run();});
        connect(incline,&QDoubleSpinBox::valueChanged,this,[this](double value){
            guide->setText("Máximo pendiente de aplicar: "+num(value)+"°. Aplicá el perfil.");
        });
        speed=param("Velocidad","motionSpeed",2,100," m/s");
        cost=param("Costo recto","motionCost",1,1000,"");
        auto option=[&](QString title,QString name){
            auto w=new QCheckBox(title);w->setObjectName(name);w->setChecked(true);fields->addRow(w);
            connect(w,&QCheckBox::toggled,this,[this]{invalidate();});return w;
        };
        join=option("Conectar superficies","motionJoin");
        links=new QListWidget;links->setMaximumHeight(76);
        fields->addRow(links);
        connect(join,&QCheckBox::toggled,links,&QListWidget::setEnabled);
        connect(links,&QListWidget::itemChanged,this,[this]{invalidate();});
        eight=option("Diagonales · ambos lados libres","motionEight");
        rootTwo=option("Costo diagonal = recto × √2","motionRoot");
        diagonal=param("Costo diagonal","motionDiagonal",1.414,1000,"");diagonal->setDisabled(true);
        connect(rootTwo,&QCheckBox::toggled,diagonal,&QWidget::setDisabled);
        auto tacticalStart=box->count();
        auto form=new QFormLayout;box->addLayout(form);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        auto field=[&](QString title,const char* key,double low,double high,double value,QString units){
            auto w=new QDoubleSpinBox;
            w->setObjectName(key);w->setDecimals(4);w->setRange(low,high);
            w->setValue(value);w->setSuffix(units);w->setKeyboardTracking(false);
            w->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
            form->addRow(title,w);
            connect(w,&QDoubleSpinBox::valueChanged,this,[this]{invalidate();});
            return w;
        };
        side=field("Lado","tacticalSide",.0001,1e6,1," m");side->setSingleStep(.25);
        ox=field("Origen X","tacticalX",-1e10,1e10,0," m");
        oz=field("Origen Z","tacticalZ",-1e10,1e10,0," m");
        angle=field("Giro","tacticalAngle",-360,360,0,"°");
        policy=new QComboBox;policy->setObjectName("tacticalPolicy");
        policy->addItems({"Completa","Centro incluido","Mínimo de área"});
        policy->setCurrentIndex(2);form->addRow("Cobertura",policy);
        minimum=field("Mínimo","tacticalMinimum",0,100,75," %");
        connect(policy,&QComboBox::currentIndexChanged,this,[this](int i){
            minimum->setEnabled(i==2);invalidate();
        });
        generateButton=new QPushButton("Generar cuadrícula");generateButton->setObjectName("tacticalRun");
        box->addWidget(generateButton);connect(generateButton,&QPushButton::clicked,this,[this]{run();});
        status=label("Usá superficies confirmadas de la escena.","color:#b6d7ff");
        status->setObjectName("tacticalStatus");
        auto flags=new QHBoxLayout;box->addLayout(flags);
        visible=new QCheckBox("Mostrar");visible->setChecked(true);visible->setObjectName("tacticalVisible");
        selection=new QCheckBox("Inspeccionar");selection->setChecked(true);
        flags->addWidget(visible);flags->addWidget(selection);
        connect(visible,&QCheckBox::toggled,this,[this](bool on){
            if(!on&&active)play->setChecked(false);
            view.update();
        });
        surface=new QComboBox;surface->setObjectName("tacticalSurface");surface->addItem("Todas las superficies");
        surface->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
        state=new QComboBox;state->addItems({"Todos los estados","Centro libre","Fragmentadas","Sin resolver","Bloqueadas"});
        for(auto w:{surface,state}){
            box->addWidget(w);
            connect(w,&QComboBox::currentIndexChanged,this,[this]{clearSelection();});
        }
        traces=new QComboBox;traces->setObjectName("tacticalTraces");
        traces->addItems({"Ocultar segmentos","Segmentos ortogonales","Ortogonales y diagonales"});
        traces->setCurrentIndex(1);box->addWidget(traces);
        connect(traces,&QComboBox::currentIndexChanged,this,[this]{clearSelection();});
        label("● Centro libre   × Bloqueada   ? Incierta\n◇ Fragmentada · Naranja = exclusión\nLíneas de continuidad en cada superficie","color:#98dce8;font-size:12px");
        label("La ficha usa solo el perfil de prueba.","color:#ffc979;font-weight:bold");
        info=label("");info->setObjectName("tacticalInfo");
        info->setTextInteractionFlags(Qt::TextSelectableByMouse);
        clearSelection();
        auto row=new QHBoxLayout;
        auto index=[&](QString axis){
            auto w=new QLineEdit;
            w->setObjectName("tactical"+axis);
            w->setPlaceholderText(axis);
            w->setValidator(new QRegularExpressionValidator(QRegularExpression("-?[0-9]{1,19}"),w));
            row->addWidget(w);
            return w;
        };
        auto i=index("I"),j=index("J");
        auto inspectButton=new QPushButton("Consultar");
        inspectButton->setObjectName("tacticalQuery");
        row->addWidget(inspectButton);box->addLayout(row);
        connect(inspectButton,&QPushButton::clicked,this,[=]{
            if(!current()||!data)return;
            bool okI,okJ;
            Index key{i->text().toLongLong(&okI),j->text().toLongLong(&okJ)};
            if(!okI||!okJ||surface->currentIndex()<=0){
                info->setText("Elegí una superficie e ingresá los dos índices.");return;
            }
            for(auto& p:data->input)if(text(p.owner.surface)==surface->currentData().toString()){
                try{
                    auto cell=inspect(data->frame,p,key,*stop);
                    showCell(cell,surface->currentText());
                }catch(const std::exception&){info->setText("Sin evidencia suficiente para esa casilla.");}
                return;
            }
        });
        // Grid settings and A* costs have no effect on continuous movement.
        QList<QWidget*> gridWidgets;
        std::function<void(QLayoutItem*)> collect=[&](QLayoutItem* item){
            if(auto w=item->widget())gridWidgets.append(w);
            if(auto l=item->layout())for(int k=0;k<l->count();++k)collect(l->itemAt(k));
        };
        for(int k=tacticalStart;k<box->count();++k)collect(box->itemAt(k));
        auto freeHelp=label("W / ↑  −Z     S / ↓  +Z\nA / ←  −X     D / →  +X\nElegí el apoyo inicial arriba. Hacé clic en la vista para retomar el control. Esc para salir.","color:#98dce8");
        freeHelp->hide();
        connect(explore,&QCheckBox::toggled,this,[this,gridWidgets,fields,freeHelp](bool){
            bool on=explore->isChecked();
            for(auto w:gridWidgets)w->setVisible(!on);
            fields->setRowVisible(cost,!on);
            fields->setRowVisible(eight,!on);
            fields->setRowVisible(rootTwo,!on);
            fields->setRowVisible(diagonal,!on);
            freeHelp->setVisible(on);
        });
        auto demo=new QPushButton("Abrir ejemplo en otra ventana");
        connect(demo,&QPushButton::clicked,this,[this]{
            if(!QProcess::startDetached(QCoreApplication::applicationFilePath(),{explore->isChecked()?"--demo-libre":"--demo-tactica"}))
                status->setText("No se pudo abrir el ejemplo.");
        });
        box->insertWidget(2,demo);box->addStretch();
        connect(&timer,&QTimer::timeout,this,[this]{refresh();});timer.start(80);
    }
    void run() override {
        if(explore->isChecked()&&!entering){startFree();return;}
        if(worker.valid()){
            invalidate();generateButton->setEnabled(false);
            status->setText("Cancelada · Sin resultados vigentes.");return;
        }
        if(!entering)invalidate();
        if(scene.space.supports.empty()){
            status->setText("No hay apoyos. Dibujá una superficie o abrí el ejemplo.");return;
        }
        auto effective=resolvePrecise({settings()},Declaration::inherited());
        if(!effective.context){if(entering)keepFree("Configuración no evaluable.");else status->setText("Configuración no evaluable.");return;}
        snapshot=std::make_shared<Scene>(scene);projectId=project;
        refreshLinks();
        stop=std::make_shared<std::atomic_bool>(false);
        auto revision=++serial;
        generateButton->setText("Cancelar");status->setText("Generando…");
        applyProfile->setEnabled(false);
        try{
            worker=std::async(std::launch::async,[copy=snapshot,flag=stop,frame=*effective.context,
                                               id=projectId,revision,walker=profile()]{
                auto input=prepareCertified(*copy,id.empty()?"temporary":id,{revision,revision});
                Limits limits;limits.candidates=12000;
                auto result=generate(frame,input,*flag,limits);
                auto access=assess(input,result,*flag);
                auto network=buildNetwork(input,result,access,walker,*flag);
                // The midpoint only chooses a nearby index for inspection.
                // Report the generator's evidence, never infer coverage from the sample.
                for(auto& [pair,j]:network.junctions){
                    if(*flag)break;
                    if(!j.canAlign||frame.policy()!=Policy::Minimum)continue;
                    auto uv=grid::project(frame,{j.middle[0],j.middle[2]});
                    if(!uv)continue;
                    auto key=locate(*uv);if(!key)continue;
                    for(auto& p:input)if(p.owner.surface==pair.first){
                        auto cell=inspect(frame,p,*key,*flag);
                        auto fraction=known(cell.coverage);
                        if(cell.existence==Existence::Discarded&&fraction&&fraction->value!="0"){
                            j.obstacles.insert("En origen, casilla ("+std::to_string(key->i)+", "+
                                std::to_string(key->j)+"): cobertura "+compact(*fraction).toStdString()+" inferior al mínimo.");
                        }
                        break;
                    }
                }
                return Preview{frame,std::move(input),std::move(result),std::move(access),std::move(network)};
            });
        }catch(const std::exception&){
            if(entering)keepFree("No se pudo iniciar el cálculo.");else invalidate();
            applyProfile->setEnabled(true);generateButton->setText("Generar");status->setText("No se pudo iniciar el cálculo.");
        }
    }
    std::future<Preview> diagnosticWorker;
    std::optional<Preview> diagnostic;
    bool diagnosticFailed=false;
    void freeGrid(QPainter& p){
        if(diagnostic){render(&p,{},nullptr,&*diagnostic);return;}
        if(diagnosticFailed)return;
        try{
            if(!diagnosticWorker.valid()){
                auto frame=resolvePrecise({settings()},Declaration::inherited()).context;
                if(!frame)return;
                diagnosticWorker=std::async(std::launch::async,[frame=*frame,copy=snapshot,id=projectId]{
                    auto input=prepareCertified(*copy,id.empty()?"temporary":id,{1,1});
                    std::atomic_bool cancel{false};
                    Limits limits;limits.candidates=12000;
                    auto cells=generate(frame,input,cancel,limits);
                    auto access=assess(input,cells,cancel);
                    return Preview{frame,std::move(input),std::move(cells),std::move(access),{}};
                });
            }
            if(diagnosticWorker.wait_for(std::chrono::seconds(0))==std::future_status::ready)
                diagnostic=diagnosticWorker.get();
            QTimer::singleShot(60,&view,[v=&view]{v->update();});
        }catch(...){diagnosticFailed=true;guide->setText("Sin cuadrícula de diagnóstico disponible.");}
    }
    void draw(QPainter& p) override {
        if(presenting()&&roaming&&current()){
            if(inGame&&prefs::layer(&view,"diagnostics"))freeGrid(p);
            drawWalk(p);return;
        }
        if(presenting() && visible->isChecked() && current() && data){
            if(!inGame||prefs::layer(&view,"diagnostics"))render(&p,{},nullptr);
            if(play->isChecked()&&pawn)drawWalk(p);
        }
    }
    bool pick(QPointF point) override {
        if(presenting()&&explore->isChecked()){view.setFocus();return true;}
        if(!presenting()||!selection->isChecked()||!visible->isChecked()||!current()||!data)return false;
        if(moving)return true;
        if(play->isChecked()&&pawn&&!active&&!actor.mesh.resource.empty()){
            if(auto model=character();model&&view.hitsCharacter(*model,point)){selectPawn();return true;}
        }else if(play->isChecked()&&pawn&&!active){
            auto tip=position;tip[1]+=heightField->value();
            auto segment=view.screenRing({position,tip});
            if(segment.size()==2){
                QPainterPath marker;marker.moveTo(segment[0]);marker.lineTo(segment[1]);
                QPainterPathStroker pen;pen.setWidth(26);
                if(pen.createStroke(marker).contains(point)||QLineF(segment[0],point).length()<12){
                    selectPawn();return true;
                }
            }
        }
        std::vector<Hit> hits;
        render(nullptr,point,&hits);
        if(hits.empty()){clearSelection();if(active)selectPawn();return true;}
        size_t next=0;
        for(size_t i=0;i<hits.size();++i)
            if(selected && *selected==hits[i].cell->key)next=(i+1)%hits.size();
        showCell(*hits[next].cell,hits[next].name);
        if(play->isChecked()){
            if(hits.size()>1&&active){
                path.clear();walk.clear();confirm->setEnabled(false);
                guide->setText("Varios apoyos. Filtrá por superficie para elegir el destino.");
            }else target({selected->owner.surface,selected->index});
        }
        if(hits.size()>1)info->setText(info->text()+QString("\nPiso %1 de %2 · Clic para alternar").arg(next+1).arg(hits.size()));
        return true;
    }
};

void Panel::drawWalk(QPainter& p){
    p.save();p.setRenderHint(QPainter::Antialiasing);
    auto projectPoint=[&](Point pos){return view.screenRing({pos});};
    if(roaming){
        Ring disk;
        for(int i=0;i<48;++i){
            double t=2*std::acos(-1.)*i/48;
            disk.push_back({position[0]+radius->value()*std::cos(t),position[1],position[2]+radius->value()*std::sin(t)});
        }
        QColor edge=roaming->message().empty()?QColor("#ffe186"):QColor("#ff766e");
        p.setPen(QPen(edge,2));edge.setAlpha(65);p.setBrush(edge);p.drawPolygon(view.screenRing(disk));
    }else for(auto& [key,place]:data->network.places){
        if(surface->currentIndex()&&surface->currentData().toString()!=text(key.first))continue;
        auto q=projectPoint(place.position);if(q.isEmpty())continue;
        if(active&&reach.count(key)){
            p.setPen(QPen(QColor("#b5edff"),1));p.setBrush(QColor("#1686dc"));
            p.drawEllipse(q[0],5,5);
        }
        if(inGame&&selected&&selected->owner.surface==key.first&&selected->index==key.second){
            p.setBrush(Qt::NoBrush);p.setPen(QPen(QColor("#fff292"),3));p.drawEllipse(q[0],9,9);
        }
        if(!inGame||prefs::layer(&view,"diagnostics"))for(auto& e:place.edges)if(e.seam&&key<e.to){
            auto line=view.screenRing({place.position,*e.seam,data->network.places.at(e.to).position});
            p.setPen(QPen(QColor("#7ebcff"),2));p.drawPolyline(line);
        }
    }
    auto line=view.screenRing(walk);
    if(line.size()>1){
        p.setPen(QPen(QColor("#16213b"),7,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.drawPolyline(line);
        p.setPen(QPen(QColor("#ffe378"),4,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.drawPolyline(line);
        p.setBrush(Qt::NoBrush);p.drawEllipse(line.last(),10,10);
    }
    if(!actor.mesh.resource.empty()){p.restore();return;}
    auto top=position;top[1]+=heightField->value();
    auto figure=view.screenRing({position,top});
    if(figure.size()==2){
        auto foot=figure[0];auto head=figure[1]*.86+foot*.14;
        p.setPen(QPen(QColor("#161e32"),3));p.setBrush(QColor("#ffcf52"));p.drawEllipse(foot,11,7);
        if(QLineF(foot,head).length()>24){
            auto axis=head-foot;
            auto limb=[&](QPointF a,QPointF b,int width,QColor color){
                p.setPen(QPen(QColor("#20273b"),width+3,Qt::SolidLine,Qt::RoundCap));p.drawLine(a,b);
                p.setPen(QPen(color,width,Qt::SolidLine,Qt::RoundCap));p.drawLine(a,b);
            };
            for(int sign:{-1,1}){
                limb(foot+axis*.43+QPointF(4*sign,0),foot+QPointF(6*sign,0),7,QColor("#668bb4"));
                limb(foot+axis*.74+QPointF(8*sign,0),foot+axis*.43+QPointF(14*sign,0),6,QColor("#ffcc79"));
            }
            limb(foot+axis*.48,foot+axis*.74,18,QColor("#f6a73b"));
        }
        p.setPen(QPen(QColor("#20273b"),2));p.setBrush(QColor("#ffe69a"));p.drawEllipse(head,10,10);
    }
    p.restore();
}

// Projection is display-only. Never use screen polygons to decide coverage.
void Panel::render(QPainter* painter,QPointF click,std::vector<Hit>* hits,const Preview* overlay){
    const auto& preview=overlay?*overlay:*data;
    const auto& frame=preview.frame;
    const double radians=frame.signedDegrees()*std::acos(-1.)/180.;
    const double a=frame.side()*std::cos(radians)/2,b=frame.side()*std::sin(radians)/2;
    if(painter){painter->save();painter->setRenderHint(QPainter::Antialiasing);}
    for(auto& layer:preview.result.layers){
        auto it=std::find_if(snapshot->space.supports.begin(),snapshot->space.supports.end(),
            [&](auto& s){return s.id==layer.owner.surface;});
        if(it==snapshot->space.supports.end() || layer.cells.empty() ||
           (!view.filterLevel.empty() && it->level!=view.filterLevel) ||
           (surface->currentIndex()>0 && surface->currentData().toString()!=text(it->id)))continue;
        auto world=evaluated(*snapshot,*it);
        const auto& ring=world.points;
        if(ring.size()<3)continue;
        const auto& o=ring.front();
        Point normal{};
        for(size_t i=2;i<ring.size();++i){
            for(int j=0;j<3;++j){
                int u=(j+1)%3,v=(j+2)%3;
                normal[j]+=(ring[i-1][u]-o[u])*(ring[i][v]-o[v])-
                           (ring[i-1][v]-o[v])*(ring[i][u]-o[u]);
            }
        }
        if(!normal[1])continue;
        auto point=[&](double x,double z)->Point{
            return {x,o[1]-(normal[0]*(x-o[0])+normal[2]*(z-o[2]))/normal[1],z};
        };
        QPainterPath mask;
        mask.addPolygon(view.screenRing(ring));mask.closeSubpath();
        for(auto& hole:world.cuts)if(hole.hole){
            mask.addPolygon(view.screenRing(hole.points));mask.closeSubpath();
        }
        if(hits&&!mask.contains(click))continue;
        if(painter){painter->save();painter->setClipPath(mask,Qt::IntersectClip);}
        for(auto& c:layer.cells){
            if(!overlay&&!matches(c))continue;
            auto found=preview.access.cells.find({c.key.owner.surface,c.key.index});
            static const Access unknown{};
            auto& access=found==preview.access.cells.end()?unknown:found->second;
            bool uncertain=access.center==CenterAccess::Unknown,multi=pieces(c)>1;
            auto pos=display(c.nominalCenter());if(!pos)continue;
            double x=pos->x,z=pos->z;
            auto poly=view.screenRing({point(x-a+b,z-a-b),point(x+a+b,z+b-a),
                                       point(x+a-b,z+a+b),point(x-a-b,z+a-b)});
            if(poly.size()!=4 || !poly.boundingRect().intersects(view.rect()))continue;
            if(hits){
                if(poly.containsPoint(click,Qt::OddEvenFill))hits->push_back({&c,text(it->name)});
                continue;
            }
            bool chosen=selected && *selected==c.key;
            QColor color=chosen?QColor("#fff292"):uncertain?QColor("#ffaf54"):
                         access.center==CenterAccess::Blocked?QColor("#ff617b"):
                         multi?QColor("#e3a2ff"):QColor("#57e2bf");
            QColor fill=color;fill.setAlpha(chosen?118:42);
            painter->setPen(QPen(color,chosen?3:1.5,uncertain?Qt::DashLine:Qt::SolidLine));
            painter->setBrush(QBrush(fill,uncertain?Qt::BDiagPattern:Qt::SolidPattern));
            painter->drawPolygon(poly);
        }
        if(painter){
            painter->restore();
            if(overlay)continue;
            if(traces->currentIndex()&&state->currentIndex()==0)for(auto& c:layer.cells){
                auto k=c.key.index;
                auto pos=display(c.nominalCenter());if(!pos)continue;
                for(auto& s:accessFor(c).segments){
                    if(!(k<s.other)||!include(k,s.other))continue;
                    auto end=display(Nominal{frame,s.other});if(!end)continue;
                    auto line=view.screenRing({point(pos->x,pos->z),point(end->x,end->z)});
                    if(line.size()!=2)continue;
                    bool focus=selected&&selected->owner.surface==it->id&&
                        (selected->index==k||selected->index==s.other);
                    bool clear=s.result==Trace::Clear;
                    if(!clear&&!focus)continue;
                    QColor color=clear?(focus?QColor("#fff292"):QColor("#81dfff")):
                        s.result==Trace::Unknown?QColor("#ffbc62"):QColor("#ff547c");
                    painter->setPen(QPen(color,focus?2.8:1.5,clear?Qt::SolidLine:Qt::DashLine));
                    painter->drawLine(line[0],line[1]);
                }
            }
            for(auto& c:layer.cells){
                if(!overlay&&!matches(c))continue;
                auto pos=display(c.nominalCenter());if(!pos)continue;
                auto pixel=view.screenRing({point(pos->x,pos->z)});
                if(pixel.isEmpty()||!view.rect().contains(pixel[0].toPoint()))continue;
                const auto p=pixel[0];
                auto center=accessFor(c).center;
                bool inside=center==CenterAccess::Clear,unknown=center==CenterAccess::Unknown;
                bool active=selected&&*selected==c.key;
                painter->setPen(QPen(QColor("#101923"),1));
                painter->setBrush(active?QColor("#fff292"):unknown?QColor("#ffaf54"):
                                  inside?QColor("#9affdf"):QColor("#ff809b"));
                if(unknown||pieces(c)>1||!inside){
                    painter->drawEllipse(p,7,7);
                    painter->drawText(QRectF(p-QPointF(7,7),QSizeF(14,14)),Qt::AlignCenter,
                                      unknown?"?":!inside?"×":"◇");
                }else painter->drawEllipse(p,active?5:3,active?5:3);
            }
        }
    }
    if(painter)painter->restore();
}
} // namespace
TacticalPanel* makeTactical(Viewport& view,const Scene& scene,const Uuid& project){
    auto panel=new Panel(view,scene,project);
    prefs::apply(panel,prefs::project(&view));
    for(QWidget* p=&view;p;p=p->parentWidget())if(p->property("gridSession").isValid()){
        prefs::apply(panel,p->property("gridSession").toJsonObject());break;
    }
    return panel;
}
} // namespace en
