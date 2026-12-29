#include "MainWindow.h"
#include "DisplayUi.h"
#include "CameraManager.h"
#include "CameraTemplates.h"
#include "PresentationUi.h"
#include "Controls.h"
#include "Tracking.h"
#include "Activation.h"
#include "Viewport.h"
#include "Tactical.h"
#include "Playtest.h"
#include <QtWidgets>

namespace en {
namespace {
class RegionOverlay final : public QWidget {
public:
    Tracking settings;
    double span=0;
    explicit RegionOverlay(QWidget* parent):QWidget(parent){
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAutoFillBackground(false);
        parent->installEventFilter(this);
    }
    bool eventFilter(QObject* object,QEvent* event)override{
        if(object==parentWidget()&&event->type()==QEvent::Resize)setGeometry(parentWidget()->rect());
        return false;
    }
    void paintEvent(QPaintEvent*)override{
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        drawZone(painter,settings,size(),span);
        auto view=static_cast<Viewport*>(parentWidget());
        if(view->guard.invalid)painter.fillRect(rect(),QColor("#111924"));
        view->guard.draw(painter,view->displayMatrix(),size());
    }
};
QString text(const Uuid& id){return QString::fromStdString(id);}
Scene replaced(const Scene& source,std::vector<Entity> items){
    Scene result(source.id(),std::move(items));
    result.space=source.space;result.shows=source.shows;
    return result;
}
QVector3D playerPoint(const Viewport& v){
    if(v.tactical){
        auto a=v.tactical->cameraSubject();
        return {float(a[0]),float(a[1]),float(a[2])};
    }
    return {};
}
void alignView(Entity& e,const EditorCamera& view){
    auto v=view.values();
    auto& c=*e.camera;
    c.style=CameraStyle::Fixed;c.target.clear();
    c.height=0;c.distance=std::clamp(double(v[5]),.25,500.);c.fov=42;
    c.ortho=view.mode()!=View::Perspective;
    c.size=std::clamp(2*v[5]*std::tan(qDegreesToRadians(21.)),.1,2000.);
    e.local.position={v[0],v[1],v[2]};
    e.local.rotationDegrees=c.ortho?Vec3{view.mode()==View::Top?-90.f:0.f,view.mode()==View::Side?90.f:0.f,0}:Vec3{-v[4],v[3],0};
}
}

static Scene withCameras(const Scene& source,bool demo,const EditorCamera& view){
    auto items=source.entities();
    std::array<bool,2> used{};
    for(auto& e:items)if(e.camera)for(int i=0;i<2;++i)used[i]|=e.camera->assigned[i];
    for(int i=0;i<(demo?3:1);++i){
        Entity e;
        e.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
        e.name=demo?std::array<std::string,3>{"General · Fija","Exploración · Seguimiento","Táctica · Orbital"}[i]:"Cámara";
        auto& c=e.camera.emplace();
        alignView(e,view);
        if(demo){
            c.style=CameraStyle(i);c.ortho=i==2;c.distance=i==1?8:15;c.size=11;c.fov=48;
            e.local.position=i?Vec3{}:Vec3{1,1,0};
            e.local.rotationDegrees={i==2?-62.f:i?-28.f:-42.f,i==2?20.f:0.f,0};
            c.height=i==1?1:0;
            if(i)c.assigned[i-1]=!used[i-1];
        }

        items.push_back(e);
    }
    return replaced(source,std::move(items));
}
Scene advancedCameraDemo(){
    auto base=cameraDemo();
    auto items=base.entities();
    for(auto& e:items)if(e.camera&&e.camera->style!=CameraStyle::Fixed){
        auto& c=*e.camera;
        auto& t=c.tracking.emplace();
        if(c.style==CameraStyle::Follow){
            c.distance=3.6;c.height=.85;e.local.rotationDegrees[0]=-17;
            t.behind=1;t.turn=1;t.lead=.12;t.shape=1;t.width=.09;t.height=.13;
            t.reference=2;t.correction=2;
        }else{
            t.group.push_back({"",{3,1,3},.6,.5,3,false});
            t.loss=1;t.recover=1;
        }
    }
    return replaced(base,std::move(items));
}
Scene cameraDemo(){return withCameras(tacticalDemo(),true,EditorCamera{});}
void MainWindow::addCamera(bool demo){
    if(viewport_->dragging())return;
    auto next=state();
    next.scene=withCameras(scene_,demo,viewport_->camera());
    next.selection={next.scene.entities().at(scene_.entities().size()).id};
    push(std::move(next));
}

Uuid Viewport::cameraGuides(QPainter* painter,QPointF click)const{
    auto project=[&](QVector3D v)->std::optional<QPointF>{
        auto q=viewProjection()*QVector4D(v,1);
        if(q.w()<=0||std::abs(q.z())>q.w())return {};
        return QPointF((1+q.x()/q.w())*width()/2,(1-q.y()/q.w())*height()/2);
    };
    auto hit=drawZones(scene_,viewProjection(),size(),painter,click,hidden_,selection_,false);
    if(!hit.empty())return hit;
    int index=0;
    for(auto& e:scene_.entities()){
        if(!e.camera||hidden_.count(e.id))continue;
        GameCamera rig;
        auto& p=rig.active();p=authoredCamera(scene_,e);
        if(p.trackPlayer)rig.player=playerPoint(*this);
        rig.advance(scene_,0,double(width())/std::max(1,height()));
        auto pose=rig.pose();
        if(rig.tracks[0].ready){
            if(p.vertical)p.vertical=rig.tracks[0].zoom;
            else p.distance=rig.tracks[0].zoom;
        }
        auto inv=pose.view().inverted();
        auto eye=inv.map(QVector3D());
        auto pivot=scenePoint(scene_,e.id);
        auto label=project(pivot);
        auto lens=project(eye);
        if(!label&&!lens)continue;
        auto at=label?*label:*lens;
        QRectF badge(at+QPointF(14,12+index++*23),QSizeF(116,21));
        if(badge.bottom()>height())badge.moveBottom(height()-4);
        if(badge.right()>width())badge.moveRight(width()-4);
        if(!painter){
            if(badge.contains(click)||(lens&&QLineF(*lens,click).length()<10))return e.id;
            continue;
        }
        auto& g=*painter;g.save();g.setRenderHint(QPainter::Antialiasing);
        bool selected=selection_.count(e.id);
        QColor color(selected?"#ffcf61":"#72e2eb");
        g.setPen(QPen(color,selected?2:1));
        g.setBrush(QColor("#142434"));
        g.drawLine(at,badge.topLeft());g.drawRoundedRect(badge,4,4);
        g.drawText(badge,Qt::AlignCenter,g.fontMetrics().elidedText("◉ "+text(e.name),Qt::ElideRight,109));
        if(lens)g.drawEllipse(*lens,6,6);
        auto line=[&](QVector3D a,QVector3D b){
            auto x=project(a),y=project(b);
            if(x&&y)g.drawLine(*x,*y);
        };
        if(p.style!=CameraStyle::Fixed){
            auto target=p.trackPlayer?rig.player:scenePoint(scene_,e.camera->target);
            g.setPen(QPen(color,1.5,Qt::DashLine));
            line(eye,target);
            if(selected&&p.tracking)for(auto& interest:p.tracking->group){
                QVector3D point(interest.point[0],interest.point[1],interest.point[2]);
                if(!interest.id.empty()){
                    auto& entities=scene_.entities();
                    if(std::none_of(entities.begin(),entities.end(),[&](auto& x){return x.id==interest.id;}))continue;
                    point+=scenePoint(scene_,interest.id);
                }
                line(eye,point);
                if(auto pt=project(point))g.drawEllipse(*pt,5,5);
            }
            if(auto pt=project(target))g.drawEllipse(*pt,7,7);
        }
        if(selected&&e.camera->volume){
            g.setPen(QPen(color,1.3));
            auto plane=[&](double z){
                double h=p.vertical?p.vertical/2:z*std::tan(qDegreesToRadians(p.fov/2));
                double w=h*width()/std::max(1,height());
                std::array<QVector3D,4> corners;
                for(int k=0;k<4;++k)corners[k]=inv.map(QVector3D(k==0||k==3?-w:w,k<2?-h:h,-z));
                return corners;
            };
            auto a=plane(p.nearPlane),b=plane(std::clamp(p.distance,p.nearPlane,p.farPlane));
            for(int k=0;k<4;++k){
                line(a[k],b[k]);line(a[k],a[(k+1)%4]);line(b[k],b[(k+1)%4]);
            }
        }
        g.restore();
    }
    return {};
}

void MainWindow::openTemplates(){
    setProperty("openTemplates",true);cameraInspector();setProperty("openTemplates",false);
}
void MainWindow::cameraInspector(){
    if(viewport_->dragging())return;
    QString preferred;
    bool templates=property("openTemplates").toBool();
    bool global=templates||(sender()&&sender()->objectName()=="gameSettings");
    Uuid current=selected_;
    if(!global){
        if(!editable()||current.empty())return;
        if(scene_.entity(current).zone){zoneInspector(false);return;}
    }
    for(;;){
        auto items=scene_.entities();
        auto available=[&](auto& x){return x.camera&&!locked_.count(x.id);};
        auto found=std::find_if(items.begin(),items.end(),[&](auto& x){return x.id==current&&available(x);});
        if(found==items.end())found=std::find_if(items.begin(),items.end(),available);
        if(found==items.end()){
            if(templates){
                if(QMessageBox::question(this,"Plantillas","¿Crear una cámara editable para configurar o vincular una plantilla?")==QMessageBox::Yes){
                    addCamera(false);current=selected_;if(editable())continue;
                }
                return;
            }
            configureGameCamera(this,*viewport_,scene_,store_);return;
        }
        auto& e=*found;
        auto& c=*e.camera;
        Scene snapshot=scene_;
        Uuid previewActor;
        if(viewport_->tactical)try{
            auto setup=viewport_->tactical->capture();
            if(setup.initial&&!setup.actor.mesh.resource.empty()){
                auto visible=items;
                auto position=setup.initial->position();
                for(int i=0;i<3;++i)setup.actor.local.position[i]=float(position[i]);
                previewActor=setup.actor.id;
                visible.push_back(setup.actor);
                snapshot=replaced(scene_,std::move(visible));
            }
        }catch(const std::exception& error){
            statusBar()->showMessage(QString::fromUtf8(error.what()),5000);return;
        }
        QDialog dialog(this);
        dialog.setObjectName("cameraDialog");dialog.setWindowTitle("Cámara de escena · "+text(e.name));
        auto settings=viewport_->gameSettings;
        auto outer=new QVBoxLayout(&dialog);
        auto row=new QHBoxLayout;outer->addLayout(row,1);
        auto tabs=new QTabWidget(&dialog);row->addWidget(tabs);
        auto page=new QWidget;tabs->addTab(page,"Encuadre");
        auto form=new QFormLayout(page);
        auto style=new QComboBox;style->setObjectName("cameraStyle");
        style->addItems({"Fija","Seguimiento","Orbital"});style->setCurrentIndex(int(c.style));
        form->addRow("Comportamiento",style);
        auto target=new QComboBox;target->setObjectName("cameraTarget");
        target->setMaximumWidth(220);
        target->addItem("Personaje de la sesión",QString(""));
        for(auto& other:items)if(e.id!=other.id)
            target->addItem(text(other.name)+" · "+text(other.id).left(6),text(other.id));
        target->setCurrentIndex(target->findData(text(c.target)));
        form->addRow("Objetivo",target);
        auto projection=new QComboBox;projection->setObjectName("projection");
        projection->addItems({"Perspectiva","Ortográfica"});projection->setCurrentIndex(c.ortho);
        form->addRow("Proyección",projection);
        auto field=[&](QString label,double v,double lo,double hi,bool angle=false){
            auto spin=new QDoubleSpinBox;
            spin->setDecimals(3);spin->setRange(lo,hi);spin->setValue(v);
            spin->setSuffix(angle?"°":" m");spin->setSingleStep(angle?1:.1);
            form->addRow(label,spin);
            return spin;
        };
        auto distance=field("Distancia",c.distance,.25,500);
        distance->setObjectName("cameraDistance");
        auto height=field("Altura relativa",c.height,-500,500);
        auto yaw=field("Orientación Y",e.local.rotationDegrees[1],-9999,9999,true);
        auto pitch=field("Inclinación hacia abajo",-e.local.rotationDegrees[0],-9999,9999,true);
        auto fov=field("Campo vertical",c.fov,10,120,true);
        auto span=field("Alto ortográfico",c.size,.1,2000);
        auto nearClip=field("Recorte cercano",c.nearPlane,.001,9999);
        auto farClip=field("Recorte lejano",c.farPlane,.002,10000);
        nearClip->setObjectName("nearClip");farClip->setObjectName("farClip");
        auto volume=new QCheckBox("Mostrar volumen hasta el foco al seleccionar");
        volume->setChecked(c.volume);form->addRow(volume);
        auto align=new QPushButton("Alinear con la vista del editor");
        align->setObjectName("alignCamera");align->setEnabled(e.parent.empty());
        align->setToolTip("Usa una cámara fija raíz y copia el encuadre de edición.");
        form->addRow(align);
        auto modes=new QWidget;tabs->addTab(modes,"Asignación F5");
        auto assignments=new QVBoxLayout(modes);
        QCheckBox* use[2];
        for(int i=0;i<2;++i){
            use[i]=new QCheckBox(i?"Movimiento táctico":"Exploración libre");
            use[i]->setObjectName(i?"useTactical":"useFree");
            use[i]->setChecked(c.assigned[i]);assignments->addWidget(use[i]);
            QString current="Predeterminada del modo";
            for(auto& item:items)if(item.camera&&item.camera->assigned[i]){
                current=text(item.name);
                if(item.id!=e.id&&locked_.count(item.id)){use[i]->setDisabled(true);current+=" (bloqueada)";}
            }
            auto label=new QLabel("Actual · "+current);label->setWordWrap(true);assignments->addWidget(label);
        }
        auto help=new QLabel("Activá un modo para reemplazar su asignación por esta cámara. Al quitarla se usa la configuración temporal de General.");
        help->setWordWrap(true);assignments->addWidget(help);assignments->addStretch();
        permissionPage(tabs,c,settings);
        auto previewPanel=new QWidget;
        previewPanel->setObjectName("managerPreview");
        auto right=new QVBoxLayout(previewPanel);right->setContentsMargins(0,0,0,0);
        row->addWidget(previewPanel,3);
        right->addWidget(new QLabel("VISTA PREVIA   ·   Cámara de juego"));
        auto presets=new QComboBox;
        presets->setObjectName("framingPreset");
        presets->setPlaceholderText("Aplicar encuadre inicial…");
        presets->addItems({"Cenital","Isométrico","Lateral","Tercera persona"});
        presets->setCurrentIndex(-1);
        presets->setToolTip("Tercera persona acerca el foco y sigue el rumbo del personaje. Ajustá X y Z en Seguimiento.");
        right->addWidget(presets);
        auto preview=new Viewport(snapshot,&dialog);preview->previewCamera=true;
        preview->setObjectName("cameraPreview");preview->setAcceptDrops(false);
        preview->setFocusPolicy(Qt::NoFocus);preview->showAxes(false);preview->showGrid(false);
        viewport_->copyModelsTo(*preview);auto hostA=new ScreenHost(preview);right->addWidget(hostA,1);
        auto comparison=new Viewport(snapshot,&dialog);comparison->previewCamera=true;
        comparison->setObjectName("comparisonPreview");comparison->setAcceptDrops(false);comparison->setFocusPolicy(Qt::NoFocus);
        comparison->showAxes(false);comparison->showGrid(false);viewport_->copyModelsTo(*comparison);
        auto hostB=new ScreenHost(comparison);right->addWidget(hostB,1);hostB->hide();
        int comparisonIndex=-1;
        auto overlayB=new RegionOverlay(comparison);overlayB->hide();
        auto info=new QLabel;info->setWordWrap(true);right->addWidget(info);
        connect(preview,&Viewport::selectionRequested,&dialog,[&](const Uuid& id){
            if(!target->isEnabled())return;
            if(!previewActor.empty()&&id==previewActor){
                target->setCurrentIndex(0);return;
            }
            auto i=target->findData(text(id));
            if(i>0)target->setCurrentIndex(i);
            else info->setText("No hay una malla seleccionable aquí. Elegí una entidad en Objetivo.");
        });
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);

        auto overlay=new RegionOverlay(preview);
        CameraLimits limits=c.limits.value_or(CameraLimits{});
        bool useLimits=bool(c.limits);
        int limitMode=0;
        preview->previewSubject=previewActor;comparison->previewSubject=previewActor;
        Tracking config=c.tracking.value_or(Tracking{});
        auto enabled=new QCheckBox("Activar seguimiento avanzado · seguimiento u órbita");
        enabled->setChecked(c.tracking.has_value());
        GameCamera rig;
        auto simulate=new QCheckBox("Simular recorrido del personaje en la vista previa");
        right->insertWidget(3,simulate);
        QTimer timer;
        QElapsedTimer clock;
        auto origin=playerPoint(*viewport_);
        auto stepPreview=[&](double dt){
            rig.advance(snapshot,dt,double(preview->width())/std::max(1,preview->height()),preview->frameScale);
            auto& s=rig.tracks[0];
            overlay->settings=config;
            overlay->span=s.span;
            if(!s.ready)overlay->settings.shape=0;
            overlay->setVisible(useLimits||(s.ready&&config.shape));
            overlay->update();
            auto pose=rig.pose();
            if(useLimits){
                preview->guard.debug=true;
                auto settings=limits[limitMode];
                if(!previewActor.empty())settings.objects.push_back({previewActor,{},0,2,1,0});
                pose=preview->constrain(settings,pose,rig.player,rig.heading,dt?dt:30.);
            }else preview->guard=Guard{};
            preview->restoreCamera(pose);
            if(!hostB->isHidden()){
                GameCamera alt;alt.player=rig.player;
                alt.active()=comparisonIndex<0?rig.active():authoredCamera(snapshot,snapshot.entities().at(comparisonIndex));
                alt.advance(snapshot,0,double(comparison->width())/std::max(1,comparison->height()),comparison->frameScale);
                auto second=alt.pose();
                auto rules=comparisonIndex<0?std::optional<CameraLimits>(limits):snapshot.entities()[comparisonIndex].camera->limits;
                if(rules&&(comparisonIndex>=0||useLimits))second=comparison->constrain((*rules)[limitMode],second,alt.player,alt.heading,30.);
                else comparison->guard=Guard{};
                comparison->restoreCamera(second);
                auto tr=comparisonIndex<0?c.tracking:snapshot.entities()[comparisonIndex].camera->tracking;
                overlayB->settings=tr.value_or(Tracking{});overlayB->span=alt.tracks[0].span;overlayB->setVisible(tr.has_value());overlayB->update();
            }
        };
        auto refresh=[&]{
            if(enabled->isChecked())c.tracking=config;else c.tracking.reset();
            c.style=CameraStyle(style->currentIndex());c.ortho=projection->currentIndex()==1;
            target->setEnabled(c.style!=CameraStyle::Fixed);
            c.target=target->currentData().toString().toStdString();
            c.distance=distance->value();c.height=height->value();
            e.local.rotationDegrees[0]=-pitch->value();e.local.rotationDegrees[1]=yaw->value();
            c.size=span->value();c.fov=fov->value();c.volume=volume->isChecked();
            c.nearPlane=nearClip->value();c.farPlane=farClip->value();
            span->setEnabled(c.ortho);fov->setEnabled(!c.ortho);
            bool valid=c.nearPlane<c.farPlane&&target->currentIndex()>=0;
            buttons->button(QDialogButtonBox::Ok)->setEnabled(valid);
            if(!valid){info->setText("Revisá el objetivo y los recortes. El cercano debe ser menor que el lejano.");return;}
            snapshot.setTransform(e.id,e.local);
            rig=GameCamera{};rig.active()=authoredCamera(snapshot,e);
            rig.player=origin;
            simulate->setEnabled(rig.active().trackPlayer&&enabled->isChecked());
            if(!simulate->isEnabled())simulate->setChecked(false);
            stepPreview(0);
            auto& s=rig.tracks[0];
            preview->setCursor(target->isEnabled()?Qt::CrossCursor:Qt::ArrowCursor);
            info->setText(rig.active().trackPlayer?
                "Foco en el apoyo actual o en el origen sin personaje. Hacé clic en una malla para asignarla como objetivo.":
                "Posición del pivote más altura en Y. En seguimiento u órbita, elegí una malla haciendo clic en la vista previa.");
            if(s.ready)info->setText("Turquesa · suave. Naranja · rígida. "+s.status);
            else if(enabled->isChecked())info->setText("Elegí Seguimiento u Orbital para activar los ajustes.");
            if(useLimits)info->setText(preview->guard.status);
        };
        auto movePreview=[&](QVector3D point){
            rig.player=point;
            if(previewActor.empty())return;
            auto local=snapshot.entity(previewActor).local;
            local.position={point.x(),point.y(),point.z()};
            snapshot.setTransform(previewActor,local);
        };
        connect(simulate,&QCheckBox::toggled,&dialog,[&](bool on){
            if(on){clock.start();timer.start(25);}
            else{timer.stop();movePreview(origin);refresh();}
        });
        double phase=0;
        connect(&timer,&QTimer::timeout,&dialog,[&]{
            double dt=clock.restart()/1000.;
            phase+=dt;
            movePreview(origin+QVector3D(2*std::sin(phase),.5*(1-std::cos(phase)),0));
            stepPreview(dt);
            info->setText("Recorrido sintético · solo vista previa. "+rig.tracks[0].status);
        });
        trackingPage(tabs,config,enabled,items,e.id,refresh);
        limitPage(tabs,limits,useLimits,scene_,e.id,[&](int mode){
            limitMode=mode;preview->guard=Guard{};refresh();
        });
        policyPage(tabs,c,items,e.id,viewport_->gameSettings.inputs.director);
        for(auto spin:page->findChildren<QDoubleSpinBox*>())connect(spin,&QDoubleSpinBox::valueChanged,&dialog,refresh);
        for(auto combo:{target,style,projection})connect(combo,&QComboBox::currentIndexChanged,&dialog,refresh);
        connect(volume,&QCheckBox::toggled,&dialog,refresh);
        connect(presets,&QComboBox::currentIndexChanged,&dialog,[&](int index){
            if(index<0)return;
            if(index==3){
                if(target->currentIndex()==0&&e.parent.empty())e.local.position={};
                distance->setValue(3.6);height->setValue(.85);
                if(style->currentIndex()==0)style->setCurrentIndex(1);
                enabled->setChecked(true);
                tabs->findChild<QComboBox*>("tracking_behind")->setCurrentIndex(1);
            }
            constexpr double angles[][2]={{0,90},{45,35.26438968},{90,0},{0,28}};
            e.local.rotationDegrees[2]=0;
            projection->setCurrentIndex(index==3?0:1);
            yaw->setValue(angles[index][0]);
            pitch->setValue(angles[index][1]);
            presets->setCurrentIndex(-1);
            refresh();
        });
        connect(align,&QPushButton::clicked,&dialog,[&]{
            auto aligned=e;alignView(aligned,viewport_->camera());e.local=aligned.local;
            auto p=*aligned.camera;
            style->setCurrentIndex(0);target->setCurrentIndex(0);projection->setCurrentIndex(p.ortho);
            yaw->setValue(aligned.local.rotationDegrees[1]);pitch->setValue(-aligned.local.rotationDegrees[0]);
            distance->setValue(p.distance);height->setValue(0);span->setValue(p.size);fov->setValue(p.fov);
            nearClip->setValue(std::max(.001,p.distance*.005));farClip->setValue(p.distance+250);
            refresh();
        });
        QTimer playbackTimer;
        GameCamera demo;
        QElapsedTimer playbackClock;
        auto endPreview=[&]{
            playbackTimer.stop();demo=GameCamera{};preview->guard=Guard{};refresh();
        };
        connect(&playbackTimer,&QTimer::timeout,&dialog,[&]{
            double dt=std::min(.1,playbackClock.restart()/1000.);
            demo.director.resolve(demo,snapshot,dt);
            demo.playback.tick(demo,snapshot,dt,true);
            demo.advance(snapshot,dt,double(preview->width())/std::max(1,preview->height()),preview->frameScale);
            auto pose=demo.pose();
            const auto& id=demo.active().identity;
            const CameraLimits* rules=id==e.id?(useLimits?&limits:nullptr):nullptr;
            if(!id.empty()&&id!=e.id){
                auto& other=snapshot.entity(id);
                if(other.camera&&other.camera->limits)rules=&*other.camera->limits;
            }
            if(rules){
                auto constraints=(*rules)[limitMode];
                if(!previewActor.empty())constraints.objects.push_back({previewActor,{},0,2,1,0});
                pose=preview->constrain(constraints,pose,demo.player,demo.heading,dt);
                demo.playback.blocked(preview->guard.invalid||preview->guard.blocked);
            }else preview->guard=Guard{};
            overlay->setVisible(preview->guard.invalid);
            preview->restoreCamera(pose);
            info->setText("Simulación · "+demo.playback.status+" · "+demo.director.reason+" "+preview->guard.status);
        });
        presentationPages(tabs,snapshot,e,[&](int kind,int index,bool on){
            if(!on){endPreview();return;}
            simulate->setChecked(false);
            if(kind!=2||!playbackTimer.isActive()){
                endPreview();demo.player=origin;demo.settings=settings;
                demo.active()=authoredCamera(snapshot,e);
                demo.director.resolve(demo,snapshot,0);
                demo.playback.owner=e.id;
            }
            if(kind==0)demo.playback.start(snapshot.shows.paths.at(index),c.travel,origin);
            if(kind==1)demo.playback.launch(snapshot.shows.contexts.at(index),demo);
            if(kind==2)demo.playback.play(snapshot.shows.effects.at(index),e.id,snapshot.shows.mix);
            playbackClock.start();playbackTimer.start(25);
        });
        connect(tabs,&QTabWidget::currentChanged,&dialog,[&](int i){
            if(playbackTimer.isActive()&&tabs->tabText(i)!="Efectos")endPreview();
        });
        TemplatePlan plan;
        templatePage(tabs,store_,scene_,e.id,locked_,plan);
        if(!preferred.isEmpty()){
            auto versions=tabs->findChild<QComboBox*>("templateVersions");
            if(versions&&versions->findData(preferred)>=0)versions->setCurrentIndex(versions->findData(preferred));
        }
        const int localCount=tabs->count();
        gamePages(tabs,settings,scene_,store_);
        displayPage(tabs,settings.inputs.displays,snapshot,hostA,hostB,[&](int index){
            comparisonIndex=index;refresh();
        });
        if(global){
            for(int i=localCount;i<tabs->count();++i)tabs->tabBar()->moveTab(i,i-localCount);
            tabs->setCurrentIndex(2);
        }
        if(templates)for(int i=0;i<tabs->count();i++)if(tabs->tabText(i)=="Plantillas")tabs->setCurrentIndex(i);
        bindGameSettings(dialog,buttons,settings,*viewport_,store_);
        auto selector=new QComboBox;
        for(auto& item:items)if(available(item))
            selector->addItem(text(item.name)+" · "+text(item.id).left(6),text(item.id));
        selector->setCurrentIndex(selector->findData(text(e.id)));
        cameraManager(dialog,tabs,outer,buttons,selector,global?-localCount:localCount,store_.project.readable);
        auto zones=new QToolButton;
        zones->setText("Zonas");zones->setPopupMode(QToolButton::InstantPopup);
        auto menu=new QMenu(zones);zones->setMenu(menu);
        Uuid zoneId;
        auto discard=[&]{
            return !dialog.property("changed").toBool()||QMessageBox::question(&dialog,"Cambiar selección",
                "¿Descartar los cambios pendientes y cambiar de selección? Para conservarlos, elegí No y luego Aceptar.")==QMessageBox::Yes;
        };
        for(auto& item:items)if(item.zone&&!locked_.count(item.id)){
            menu->addAction(text(item.name)+" · "+text(item.id).left(6),&dialog,[&,id=item.id]{
                if(discard()){zoneId=id;dialog.done(43);}
            });
        }
        if(!menu->isEmpty())menu->addSeparator();
        menu->addAction("Crear zona de cámara",&dialog,[&]{if(discard())dialog.done(43);});
        static_cast<QHBoxLayout*>(outer->itemAt(0)->layout())->addWidget(zones);
        connect(selector,&QComboBox::currentIndexChanged,&dialog,[&]{
            if(!discard()){
                QSignalBlocker block(selector);selector->setCurrentIndex(selector->findData(text(e.id)));return;
            }
            dialog.done(42);
        });
        refresh();
        dialog.setProperty("changed",false);
        int result=dialog.exec();
        if(result==47){
            preferred=dialog.property("published").toString();
            try{
                if(!plan.others.empty())store_.updateCameras(plan.others);
                if(plan.scene){
                    auto next=state();next.scene=std::move(*plan.scene);
                    next.selection={plan.select};push(std::move(next));current=selected_;
                }else current=e.id;
                templates=true;global=false;continue;
            }catch(const std::exception& ex){QMessageBox::warning(this,"Plantillas",QString::fromUtf8(ex.what()));return;}
        }
        if(result==43){
            if(!zoneId.empty())select(zoneId);
            zoneInspector(zoneId.empty());return;
        }
        if(result==42){current=selector->currentData().toString().toStdString();select(current);global=false;continue;}
        if(result!=QDialog::Accepted)return;
        viewport_->gameSettings=settings;
        if(!dialog.property("localEdit").toBool())return;
        if(selected_!=e.id)select(e.id);
        if(useLimits)c.limits=limits;else c.limits.reset();
        for(int i=0;i<2;++i){
            if(use[i]->isChecked())for(auto& other:items)if(other.camera)other.camera->assigned[i]=false;
            c.assigned[i]=use[i]->isChecked();
        }
        auto next=state();next.scene=replaced(scene_,std::move(items));next.scene.shows=snapshot.shows;push(std::move(next));
        return;
    }
}
} // namespace en
