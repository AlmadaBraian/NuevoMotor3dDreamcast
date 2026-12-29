#include "Controls.h"
#include "Tactical.h"
#include "Viewport.h"
#include <QtWidgets>

namespace en {
using namespace input;
namespace {
int pointer(Qt::MouseButton b){
    switch(b){
    case Qt::RightButton:return right;
    case Qt::MiddleButton:return middle;
    case Qt::BackButton:return back;
    case Qt::ForwardButton:return forward;
    default:return 0;
    }
}
class Navigation final:public QObject {
    Viewport& view;
    GameCamera& rig;
    const Scene& scene;
    QTimer timer;
    QElapsedTimer elapsed;
    QSet<int> down;
    unsigned serial=0;
    int mode,dragKey=0;
    QPointF cursor;
    double remaining=0,idle=0;
    QVector3D previous;
    CameraPreset bases[2];
    bool displaced[2]{};
    bool pendingCenter[2]{};
    Context& cfg(){return rig.settings.inputs[mode];}
    CameraPreset& p(){return rig.active();}
    bool allowed(Action a){return rig.inputAllowed()&&(effective(p())&~rig.restricted&(1<<a))!=0;}
    void paint(){view.restoreCamera(rig.pose());}
    void clear(){
        down.clear();remaining=0;dragKey=0;elapsed.restart();
    }
    void sync(){
        if(serial!=rig.recoverySerial){
            serial=rig.recoverySerial;clear();previous=rig.player;idle=0;
            for(int i:{0,1}){
                auto& p=rig.settings.modes[i];bases[i]=rig.defaults[i];
                for(auto& e:scene.entities())if(e.id==p.identity&&e.camera)bases[i]=authoredCamera(scene,e,i);
                displaced[i]=p.focus!=bases[i].focus;pendingCenter[i]=false;
            }
        }
        if(mode!=rig.tactical){
            mode=rig.tactical;clear();previous=rig.player;idle=0;
            if(bases[mode].identity!=p().identity){
                bases[mode]=p();displaced[mode]=false;pendingCenter[mode]=false;
            }
        }
    }
    void resetPan(){
        auto& state=rig.tracks[mode];
        if(state.ready){
            state.focus=state.last;
            state.velocity={};
            state.history.clear();
        }
        p().focus=bases[mode].focus;displaced[mode]=false;pendingCenter[mode]=false;
        if(!cfg().keepZoom){
            p().distance=bases[mode].distance;
            if(p().vertical)p().vertical=p().orthoSize;
        }
    }
    void apply(Action a,double amount){
        if(!allowed(a)||amount==0)return;
        auto& c=cfg();
        double sx=c.invertX?-1:1,sy=c.invertY?-1:1;
        switch(a){
        case Left:case Right:
            p().yaw+=(a==Left?1:-1)*amount*c.speed*sx;break;
        case StepLeft:case StepRight:{
            double delta=(a==StepLeft?1:-1)*sx*c.step;
            if(c.smooth)remaining+=delta;else p().yaw+=delta;
            break;
        }
        case Up:case Down:
            p().pitch=std::clamp(p().pitch+(a==Up?1:-1)*sy*c.speed*amount,-89.,89.);break;
        case Closer:case Farther:
            rig.zoom((a==Closer?1:-1)*amount*c.zoom,true);break;
        case PanLeft:case PanRight:case PanUp:case PanDown:{
            // Project screen axes into the world, including lateral and overhead cameras.
            auto axis=rig.pose().view().row((a==PanLeft||a==PanRight)?0:1).toVector3D();
            if(a==PanLeft||a==PanDown)axis=-axis;
            p().focus+=axis*float(c.pan*amount);
            displaced[mode]=true;idle=0;break;
        }
        case PathAdvance:case PathBack:case PathPause:{
            auto& run=rig.playback;
            for(auto& e:scene.entities())if(e.id==p().identity&&e.camera){
                auto& binding=e.camera->travel;
                if(!binding.manual)break;
                if(!run.rail){
                    for(auto& path:scene.shows.paths)if(path.id==binding.path){
                        run.owner=e.id;run.start(path,binding,rig.player);break;
                    }
                    if(a==PathPause)break;
                }
                if(!run.rail)break;
                auto& rail=*run.rail;
                if(a==PathPause)rail.paused=!rail.paused;
                else{
                    rail.time=std::clamp(rail.time+(a==PathAdvance?.05:-.05)*rail.total,0.,rail.total);
                    rail.paused=true;
                }
                break;
            }
            break;
        }
        case Center:resetPan();break;
        case Projection:p().vertical=p().vertical?0:p().orthoSize;break;
        case NextCamera:{
            std::vector<const Entity*> cameras;
            for(auto& e:scene.entities())if(e.camera)cameras.push_back(&e);
            if(cameras.empty())break;
            size_t index=0;
            for(size_t i=0;i<cameras.size();++i)if(cameras[i]->id==p().identity)index=(i+1)%cameras.size();
            auto previousId=p().identity;
            rig.director.manual[mode]=cameras[index]->id;
            rig.director.resolve(rig,scene,0);
            if(previousId==p().identity)break;
            rig.tracks[mode]={};bases[mode]=p();displaced[mode]=false;pendingCenter[mode]=false;clear();break;
        }
        case NextTarget:{
            if(p().style==CameraStyle::Fixed)break;
            std::vector<Uuid> targets{""};
            for(auto& e:scene.entities())if(!e.camera&&!e.zone)targets.push_back(e.id);
            size_t next=0;
            for(size_t i=0;i<targets.size();++i)if(targets[i]==p().targetId)next=(i+1)%targets.size();
            p().targetId=targets[next];p().trackPlayer=!next;
            p().focus=p().pivot+(next?scenePoint(scene,p().targetId):QVector3D{});
            rig.tracks[mode]={};p().original=p().focus;bases[mode].focus=p().focus;displaced[mode]=false;pendingCenter[mode]=false;break;
        }
        default:break;
        }
        p().yaw=std::fmod(p().yaw,360.);
    }
    bool press(int key,bool wheel=false,double units=1){
        auto a=cfg().map.resolve(key);
        if(!a)return false;
        if(!allowed(*a))return true;
        if(*a==Orbit){dragKey=key;return true;}
        if(!wheel)down.insert(key);
        bool zoom=*a==Closer||*a==Farther;
        if(wheel||*a==StepLeft||*a==StepRight||*a>=Center||zoom){
            apply(*a,zoom?units:units*.1);paint();
        }
        return true;
    }
    void tick(){
        sync();
        double dt=std::min(.08,elapsed.restart()/1000.);
        if(!view.isEnabled()||!view.hasFocus()||!view.isActiveWindow()){clear();return;}
        auto old=p().identity;
        bool changed=rig.director.resolve(rig,scene,dt),pan=false;
        changed=rig.playback.tick(rig,scene,dt)||changed;
        if(old!=p().identity){
            bases[mode]=p();displaced[mode]=false;pendingCenter[mode]=false;clear();
        }
        auto drive=[&](Action a){
            if(!allowed(a))return;
            apply(a,dt*((a==Closer||a==Farther)?5:1));
            changed=true;pan|=a>=PanLeft&&a<=PanDown;
        };
        for(int i=0;i<Orbit;++i)if(i!=StepLeft&&i!=StepRight&&cfg().map.held(Action(i),down))drive(Action(i));
        if(cfg().edges&&!dragKey){
            QPoint pt=view.mapFromGlobal(QCursor::pos());
            if(view.rect().contains(pt)){
                if(pt.x()<14)drive(PanLeft);
                if(pt.x()>=view.width()-14)drive(PanRight);
                if(pt.y()<14)drive(PanUp);
                if(pt.y()>=view.height()-14)drive(PanDown);
            }
        }
        if(remaining){
            if(!allowed((remaining>0)!=cfg().invertX?StepLeft:StepRight))remaining=0;
            double step=std::clamp(remaining,-dt*cfg().speed,dt*cfg().speed);
            p().yaw=std::fmod(p().yaw+step,360.);remaining-=step;changed=true;
        }
        idle+=dt;
        const int r=cfg().recovery;
        const bool recover=displaced[mode]&&allowed(Center);
        if(!recover||r!=3)pendingCenter[mode]=false;
        if(recover&&!pan&&(r==1||(r==2&&idle>=cfg().delay)||pendingCenter[mode])){
            resetPan();changed=true;
        }
        if(rig.advance(scene,dt,double(view.width())/std::max(1,view.height()),view.frameScale)||changed||view.guard.clock.isValid())paint();
    }
    bool eventFilter(QObject*,QEvent* ev)override{
        sync();
        if(ev->type()==QEvent::FocusOut||!view.isEnabled()){clear();return false;}
        switch(ev->type()){
        case QEvent::KeyPress:case QEvent::KeyRelease:{
            auto k=static_cast<QKeyEvent*>(ev);
            if(!cfg().map.resolve(k->key()))return false;
            if(!k->isAutoRepeat()){
                if(ev->type()==QEvent::KeyRelease)down.remove(k->key());
                else press(k->key());
            }
            return true;
        }
        case QEvent::Wheel:{
            auto n=static_cast<QWheelEvent*>(ev)->angleDelta().y();
            if(n)press(n>0?wheelUp:wheelDown,true,std::abs(n)/120.);
            return true;
        }
        case QEvent::MouseButtonDblClick:
        case QEvent::MouseButtonPress:case QEvent::MouseButtonRelease:{
            auto m=static_cast<QMouseEvent*>(ev);
            auto k=pointer(m->button());
            if(!k)return m->button()!=Qt::LeftButton||m->modifiers()!=Qt::NoModifier||ev->type()!=QEvent::MouseButtonPress;
            if(ev->type()==QEvent::MouseButtonRelease){
                down.remove(k);if(k==dragKey)dragKey=0;
            }else{view.setFocus();cursor=m->position();press(k);}
            return true;
        }
        case QEvent::MouseMove:{
            auto m=static_cast<QMouseEvent*>(ev);
            if(dragKey&&allowed(Orbit)){
                auto delta=(m->position()-cursor)*cfg().sensitivity;
                p().yaw=std::fmod(p().yaw+(cfg().invertX?1:-1)*delta.x(),360.);
                p().pitch=std::clamp(p().pitch+(cfg().invertY?-1:1)*delta.y(),-89.,89.);
                cursor=m->position();paint();
            }
            return true;
        }
        default:return false;
        }
    }
public:
    Navigation(Viewport& v,const Scene& s):QObject(v.tactical),view(v),rig(*v.gameCamera),scene(s),mode(rig.tactical){
        rig.director.resolve(rig,scene,0);
        previous=rig.player;
        bases[0]=rig.settings.modes[0];bases[1]=rig.settings.modes[1];
        // trackCamera publishes the new player position synchronously through
        // restoreCamera. Sample permissions here, not on a later timer tick.
        connect(&v,&Viewport::viewChanged,this,[this]{
            sync();
            if(previous==rig.player)return;
            previous=rig.player;
            // Defer recovery while a manual pan is still active.
            pendingCenter[mode]=displaced[mode]&&cfg().recovery==3&&allowed(Center);
        });
        v.installEventFilter(this);
        connect(&timer,&QTimer::timeout,this,[this]{tick();});elapsed.start();timer.start(16);
    }
};
}
void installNavigation(Viewport& v,const Scene& s){new Navigation(v,s);}

namespace {
const QStringList policies={"Manual","Al soltar","Tras una espera","Al mover al personaje"};
QString recoveryInfo(const Context& c,bool permitted){
    if(!permitted)return "Recentrado bloqueado por los permisos de la cámara.";
    QString detail;
    switch(c.recovery){
    case 0:detail="Usá la acción Recentrar. Caminar no recentra.";break;
    case 1:detail="Al terminar de desplazar la cámara.";break;
    case 2:detail=QString("Después de %1 s sin desplazar la cámara.").arg(c.delay);break;
    case 3:detail="Requiere movimiento efectivo y soltar el desplazamiento de cámara.";break;
    }
    return policies.at(c.recovery)+" · "+detail;
}
const QStringList names={"Girar izquierda","Girar derecha","Inclinar arriba","Inclinar abajo",
    "Paso izquierdo","Paso derecho","Acercar","Alejar","Mover izquierda","Mover derecha",
    "Mover arriba","Mover abajo","Órbita con ratón","Recentrar","Cambiar proyección","Cámara siguiente","Objetivo siguiente",
    "Avanzar recorrido","Retroceder recorrido","Iniciar / pausar recorrido"};
QString title(int key){
    if(key<0)return QStringList{"Rueda ↑","Rueda ↓","Botón derecho","Botón central","Ratón atrás","Ratón adelante"}.at(-key-1);
    switch(key){
    case Qt::Key_Space:return "Espacio";
    case Qt::Key_Delete:return "Suprimir";
    case Qt::Key_Home:return "Inicio";
    case Qt::Key_End:return "Fin";
    case Qt::Key_PageUp:return "Re Pág";
    case Qt::Key_PageDown:return "Av Pág";
    }
    return QKeySequence(key).toString(QKeySequence::NativeText);
}
QString bindings(const Context& c,Action a){
    QStringList result;
    for(auto k:c.map.bindings.keys(a))result<<title(k);
    return result.isEmpty()?"Sin asignar":result.join("  ·  ");
}
class Capture final:public QDialog {
public:
    int code=0;
    Capture(QWidget* owner):QDialog(owner){
        setWindowTitle("Capturar entrada");
        auto layout=new QVBoxLayout(this);
        auto help=new QLabel("Pulsá una tecla, girá la rueda o presioná un botón del ratón.\nEsc para cancelar. Clic izquierdo reservado para seleccionar.");
        help->setAttribute(Qt::WA_TransparentForMouseEvents);layout->addWidget(help);
    }
    void keyPressEvent(QKeyEvent* e)override{
        if(e->key()==Qt::Key_Escape){reject();return;}
        if(!e->isAutoRepeat()){code=e->key();accept();}
    }
    void mousePressEvent(QMouseEvent* e)override{code=pointer(e->button());accept();}
    void wheelEvent(QWheelEvent* e)override{
        if(e->angleDelta().y()){code=e->angleDelta().y()>0?wheelUp:wheelDown;accept();}
    }
};
}
void showActiveControls(Viewport& view,const Scene& scene){
    auto& rig=*view.gameCamera;auto& p=rig.active();
    auto& c=rig.settings.inputs[rig.tactical];
    QDialog dialog(&view);
    dialog.setWindowTitle("Controles efectivos");
    auto layout=new QVBoxLayout(&dialog);
    auto label=p.identity.empty()?QString("Temporal"):QString::fromStdString(scene.entity(p.identity).name);
    layout->addWidget(new QLabel((rig.tactical?"Táctico · ":"Exploración · ")+label));
    auto table=new QTreeWidget;table->setObjectName("effectiveInputs");
    table->setHeaderLabels({"Acción","Entradas","Estado"});table->setRootIsDecorated(false);
    table->setColumnWidth(0,155);table->setColumnWidth(1,230);
    layout->addWidget(table);
    for(int i=0;i<Count;++i){
        bool permission=effective(p)&~rig.restricted&(1<<i);
        auto keys=bindings(c,Action(i));
        if(c.edges&&i>=PanLeft&&i<=PanDown)keys=(keys=="Sin asignar"?"":keys+" · ")+"Borde";
        bool available=!(i==NextTarget&&p.style==CameraStyle::Fixed);
        if(i>=PathAdvance){
            available=false;
            for(auto& e:scene.entities())if(e.id==p.identity&&e.camera){
                available=rig.playback.rail.has_value()||!e.camera->travel.path.empty();
                permission=permission&&e.camera->travel.manual;
            }
        }
        permission=permission&&rig.inputAllowed();
        auto state=!permission?"Bloqueada":!available?"No aplicable":keys=="Sin asignar"?"Sin entrada":"Activa";
        auto item=new QTreeWidgetItem(table,{names[i],keys,state});item->setToolTip(1,keys);
    }
    layout->addWidget(new QLabel(QString("Paso de %1° · %2 · %3 °/s").arg(c.step).arg(c.smooth?"Suave":"Instantáneo").arg(c.speed)));
    auto policy=new QLabel("Recentrado · "+recoveryInfo(c,(effective(p)&~rig.restricted)&(1<<Center)));
    policy->setObjectName("activeRecovery");policy->setWordWrap(true);
    layout->addWidget(policy);
    auto close=new QPushButton("Volver");layout->addWidget(close);
    QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept);
    dialog.resize(570,550);dialog.exec();
}
void controlPage(QTabWidget* tabs,GameSettings& settings,const Scene& scene,bool project){
    auto page=new QWidget;tabs->addTab(page,"Entradas");
    auto layout=new QVBoxLayout(page);
    auto mode=new QComboBox;mode->setObjectName("bindingMode");
    mode->addItems({"Exploración libre","Movimiento táctico"});layout->addWidget(mode);
    auto context=new QLabel;layout->addWidget(context);context->setWordWrap(true);
    auto columns=new QHBoxLayout;layout->addLayout(columns,1);
    auto table=new QTreeWidget;table->setObjectName("bindings");
    table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);table->setRootIsDecorated(false);
    table->setHeaderLabels({"Acción","Windows · Teclado y ratón","Permiso"});
    table->setMinimumWidth(480);table->setColumnWidth(0,145);table->setColumnWidth(1,190);
    for(auto& name:names)new QTreeWidgetItem(table,{name});
    table->setCurrentItem(table->topLevelItem(0));columns->addWidget(table,1);
    auto form=new QFormLayout;columns->addLayout(form);
    auto field=[&](QString label,QString id,double lo,double hi,QString suffix,double Context::*member){
        auto spin=new QDoubleSpinBox;spin->setObjectName(id);spin->setRange(lo,hi);spin->setSuffix(suffix);
        spin->setSingleStep(lo<1?.1:1);form->addRow(label,spin);
        QObject::connect(spin,&QDoubleSpinBox::valueChanged,page,[&,member,mode](double value){
            settings.inputs[mode->currentIndex()].*member=value;
        });
        return spin;
    };
    auto step=field("Paso","turnStep",1,360,"°",&Context::step);
    auto speed=field("Velocidad","turnSpeed",1,720," °/s",&Context::speed);
    auto sens=field("Ratón","sensitivity",.01,3," °/px",&Context::sensitivity);
    auto pan=field("Desplazar","panSpeed",.1,100," m/s",&Context::pan);
    auto zoom=field("Zoom","zoomSpeed",.1,5," ×",&Context::zoom);
    auto option=[&](QString name,QString id,bool Context::*member){
        auto b=new QCheckBox(name);b->setObjectName(id);form->addRow(b);
        QObject::connect(b,&QCheckBox::toggled,page,[&,member,mode](bool value){
            settings.inputs[mode->currentIndex()].*member=value;
        });return b;
    };
    auto smooth=option("Suavizar pasos","smoothTurn",&Context::smooth);
    auto ix=option("Invertir giro","invertX",&Context::invertX);
    auto iy=option("Invertir inclinación","invertY",&Context::invertY);
    auto edges=option("Desplazar en bordes","edgePan",&Context::edges);
    auto recovery=new QComboBox;recovery->setObjectName("recovery");
    recovery->addItems(policies);
    form->addRow("Recentrado",recovery);
    auto delay=field("Espera","resetDelay",.1,60," s",&Context::delay);
    auto keep=option("Conservar zoom","keepZoom",&Context::keepZoom);
    QObject::connect(recovery,&QComboBox::currentIndexChanged,page,[&,mode,delay](int i){
        settings.inputs[mode->currentIndex()].recovery=i;delay->setEnabled(i==2);
    });
    auto row=new QHBoxLayout;layout->addLayout(row);
    auto add=new QPushButton("Agregar entrada");add->setObjectName("addInput");
    auto remove=new QPushButton("Quitar entrada");remove->setObjectName("removeInput");
    auto defaults=new QPushButton("Restaurar este modo");defaults->setObjectName("defaultInputs");
    row->addWidget(add);row->addWidget(remove);row->addStretch();row->addWidget(defaults);
    auto hint=new QLabel;hint->setObjectName("recoveryHint");hint->setWordWrap(true);
    layout->addWidget(hint);
    auto diagnostic=new QLabel;diagnostic->setWordWrap(true);diagnostic->setObjectName("inputDiagnostic");
    diagnostic->setStyleSheet("color:#ffcf81");layout->addWidget(diagnostic);
    layout->addWidget(new QLabel(project?"Aceptar guarda las entradas en el proyecto. Los permisos se guardan con la escena.":"Sin proyecto · Cambios temporales para F5."));
    auto describe=[=,&settings,&scene]{
        int m=mode->currentIndex();
        auto p=settings.modes[m];
        for(auto& e:scene.entities())if(e.camera&&e.camera->assigned[m])p=authoredCamera(scene,e,m);
        hint->setText("Recentrado · "+recoveryInfo(settings.inputs[m],effective(p)&(1<<Center)));
    };
    QObject::connect(recovery,&QComboBox::currentIndexChanged,page,describe);
    QObject::connect(delay,&QDoubleSpinBox::valueChanged,page,describe);
    auto refresh=[=,&settings,&scene]{
        auto m=mode->currentIndex();auto& c=settings.inputs[m];
        auto p=settings.modes[m];QString name="Configuración temporal";
        for(auto& e:scene.entities())if(e.camera&&e.camera->assigned[m]){
            p=authoredCamera(scene,e,m);name=QString::fromStdString(e.name);
        }
        context->setText("Cámara inicial · "+name+"   |   Giro continuo y pasos se asignan por separado.");
        for(int i=0;i<Count;++i){
            auto item=table->topLevelItem(i);
            item->setText(1,bindings(c,Action(i)));item->setToolTip(1,item->text(1));
            bool enabled=effective(p)&(1<<i);
            item->setText(2,enabled?"Permitida":"Bloqueada");
            item->setForeground(2,QColor(enabled?"#89ead3":"#ffbf9f"));
        }
        step->setValue(c.step);speed->setValue(c.speed);sens->setValue(c.sensitivity);
        pan->setValue(c.pan);zoom->setValue(c.zoom);smooth->setChecked(c.smooth);
        ix->setChecked(c.invertX);iy->setChecked(c.invertY);edges->setChecked(c.edges);
        recovery->setCurrentIndex(c.recovery);delay->setValue(c.delay);delay->setEnabled(c.recovery==2);
        describe();keep->setChecked(c.keepZoom);diagnostic->setText("Sin conflictos en este modo.");
    };
    QObject::connect(mode,&QComboBox::currentIndexChanged,page,refresh);
    QObject::connect(tabs,&QTabWidget::currentChanged,page,refresh);
    QObject::connect(add,&QPushButton::clicked,page,[=,&settings]{
        int m=mode->currentIndex();auto& map=settings.inputs[m].map;
        Action a=Action(table->indexOfTopLevelItem(table->currentItem()));
        Capture capture(page);if(!capture.exec())return;
        int k=capture.code;
        if(!k||reserved(k,m)){diagnostic->setText("Entrada reservada por el movimiento o la interfaz. Elegí otra.");return;}
        if(auto old=map.resolve(k)){
            diagnostic->setText("Conflicto · "+title(k)+" ya está asignada a "+names[*old]+". Quitala antes de reasignarla.");return;
        }
        if(a==Orbit&&k>right){diagnostic->setText("La órbita requiere un botón del ratón.");return;}
        map.bindings[k]=a;refresh();
    });
    QObject::connect(remove,&QPushButton::clicked,page,[=,&settings]{
        auto& map=settings.inputs[mode->currentIndex()].map;
        auto keys=map.bindings.keys(Action(table->indexOfTopLevelItem(table->currentItem())));
        if(keys.isEmpty())return;
        int key=keys.first();
        if(keys.size()>1){
            QMenu menu(page);for(auto k:keys)menu.addAction(title(k))->setData(k);
            auto chosen=menu.exec(QCursor::pos());if(!chosen)return;key=chosen->data().toInt();
        }
        map.bindings.remove(key);refresh();
    });
    QObject::connect(defaults,&QPushButton::clicked,page,[=,&settings]{
        settings.inputs[mode->currentIndex()]=Context{};refresh();
    });
    refresh();
}
void permissionPage(QTabWidget* tabs,CameraComponent& camera,const GameSettings& settings){
    auto page=new QWidget;tabs->addTab(page,"Permisos");
    auto layout=new QVBoxLayout(page);
    auto table=new QTreeWidget;table->setObjectName("cameraPermissions");
    table->setStyleSheet("QTreeWidget::indicator:unchecked{border:1px solid #94afcc;background:#141f2d;border-radius:2px;width:12px;height:12px;} QTreeWidget::indicator:unchecked:hover{background:#345783;}");
    table->setRootIsDecorated(false);table->setMinimumWidth(375);
    table->setHeaderLabels({"Acción","Exploración","Táctico"});
    table->setColumnWidth(0,150);table->setColumnWidth(1,110);
    for(auto& name:names)new QTreeWidgetItem(table,{name});
    layout->addWidget(table);
    auto info=new QLabel("Marcá las acciones permitidas. Pasá el cursor por cada celda para consultar las entradas. Los bordes usan los permisos de desplazamiento.");
    info->setWordWrap(true);layout->addWidget(info);
    auto defaults=new QPushButton("Usar permisos del comportamiento");layout->addWidget(defaults);
    auto refresh=[=,&camera,&settings]{
        QSignalBlocker guard(table);
        for(int m=0;m<2;++m){
            int mask=camera.access[m]<0?styleMask(camera.style):camera.access[m];
            for(int i=0;i<Count;++i){
                auto item=table->topLevelItem(i);
                item->setCheckState(m+1,mask&(1<<i)?Qt::Checked:Qt::Unchecked);
                item->setToolTip(m+1,bindings(settings.inputs[m],Action(i)));
            }
        }
    };
    QObject::connect(table,&QTreeWidget::itemChanged,page,[=,&camera](QTreeWidgetItem*,int col){
        if(col<1)return;
        auto& mask=camera.access[col-1];mask=0;
        for(int i=0;i<Count;++i)if(table->topLevelItem(i)->checkState(col)==Qt::Checked)mask|=1<<i;
    });
    QObject::connect(defaults,&QPushButton::clicked,page,[=,&camera]{camera.access={-1,-1};refresh();});
    QObject::connect(tabs,&QTabWidget::currentChanged,page,refresh);
    refresh();
}
}
