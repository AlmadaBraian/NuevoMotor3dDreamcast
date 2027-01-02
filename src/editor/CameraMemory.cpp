#include "CameraMemory.h"
#include "scene/PresentationFields.h"
#include <algorithm>

namespace en {
using Policy=input::CameraSave;
namespace {
template<class T> const T* byId(const std::vector<T>& values,const Uuid& id){
    for(auto& item:values)if(item.id==id)return &item;
    return nullptr;
}
void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
void makeBase(GameCamera& out,const GameCamera& live,const GameSettings& defaults,bool contextual,const Scene& scene){
    out.settings=defaults;out.tactical=live.tactical;out.player=live.player;
    out.heading=live.heading;out.support=live.support;out.recoverySerial=live.recoverySerial+1;
    // The player's authorized input preferences live outside the snapshot.
    out.settings.inputs.modes=live.settings.inputs.modes;
    out.playback.reduction=live.playback.reduction;out.playback.rotation=live.playback.rotation;
    out.playback.optical=live.playback.optical;
    for(int i:{0,1}){
        auto& p=out.settings.modes[i];
        if(!p.identity.empty())p=CameraPreset{};
        for(auto& e:scene.entities())if(e.camera&&e.camera->assigned[i])p=authoredCamera(scene,e,i);
    }
    if(contextual)out.director.resolve(out,scene,0);
}
}
void CameraMemory::capture(const Scene& scene,const GameCamera& live){
    saved=Snapshot{2,scene.id(),live};
}
QString CameraMemory::recover(const Scene& scene,GameCamera& live,bool crossing)const{
    if(!saved)return "Sin captura · primero guardá el estado de la cámara.";
    auto p=defaults.inputs.persistence;
    auto old=saved->state;
    bool other=saved->scene!=scene.id();
    int strategy=p.strategy;
    int mask=strategy==2?511:strategy==3?p.parts:0;
    if(crossing||other){
        switch(p.between){
        case 0:strategy=0;mask=0;break;
        case 1:strategy=3;mask=7;break;
        case 2:strategy=2;mask=511;break;
        case 3:strategy=1;mask=0;break;
        }
    }
    try{
        require(saved->version==1||saved->version==2,"Versión de captura incompatible");
        if(saved->version==1)mask&=7;
        require(!other||!(mask&~7),"La captura pertenece a otra escena");
        require(!mask||old.tactical==live.tactical,"Cambió el modo de juego");
        GameCamera next;makeBase(next,live,defaults,strategy!=0,scene);
        auto valid=[&](const Uuid& id,bool camera=false){
            auto e=byId(scene.entities(),id);
            return id.empty()||(e&&(!camera||e->camera));
        };
        auto& mem=old.playback;auto& pb=next.playback;
        if(mask&Policy::Requests){
            auto& d=next.director;auto& prev=old.director;
            for(int i:{0,1}){
                require(valid(prev.manual[i],true),"Cámara manual ausente");
                d.manual[i]=prev.manual[i];
            }
            for(auto& [k,r]:mem.requests){
                auto def=byId(scene.shows.contexts,k);
                require(def&&r.index<def->shots.size(),"Secuencia incompatible");
                for(auto& shot:def->shots)require(!shot.camera.empty()&&valid(shot.camera,true)&&valid(shot.entity)&&
                    (shot.path.empty()||byId(scene.shows.paths,shot.path)),"Plano o participante inválido");
                auto run=r;run.sequence=*def;
                require(valid(run.previous,true),"Cámara de retorno ausente");
                pb.requests[k]=run;
            }
            for(int i:{0,1}){require(valid(mem.participant[i]),"Participante ausente");pb.participant[i]=mem.participant[i];}
            require(valid(mem.returnTo,true),"Retorno inválido");
            pb.returnTo=mem.returnTo;pb.returnPriority=mem.returnPriority;
            if(mask&Policy::Restrictions){
                require(valid(prev.locked,true)&&valid(prev.forced,true),"Bloqueo inválido");
                d.locked=prev.locked;d.lockOwner=prev.lockOwner;
                if(next.settings.inputs.director.allowForce)d.forced=prev.forced;
                for(auto& e:scene.entities())if(e.zone){
                    if(prev.enabled.count(e.id))d.enabled[e.id]=prev.enabled.at(e.id);
                    if(prev.priorities.count(e.id))d.priorities[e.id]=prev.priorities.at(e.id);
                }
            }
            d.lastChange=-10000;d.resolve(next,scene,0);
        }
        auto& to=next.active();auto& from=old.active();
        if(mask&&!other){
            require(valid(from.identity,true),"No existe la cámara guardada");
            require(from.identity==to.identity,"Cambió la cámara efectiva al reevaluar las solicitudes");
        }
        if(mask&Policy::Restrictions)next.restricted=old.restricted;
        if(mask&Policy::Subjects){
            require(valid(from.targetId),"Objetivo guardado inválido");
            to.targetId=from.targetId;to.trackPlayer=from.trackPlayer;
            if(!to.trackPlayer&&!to.targetId.empty())to.original=to.focus=to.pivot+scenePoint(scene,to.targetId);
        }
        int enabled=effective(to)&~next.restricted;
        if(mask&Policy::Orientation){
            if(!other||(enabled&((1<<input::Left)|(1<<input::Right))))to.yaw=from.yaw;
            if(!other||(enabled&((1<<input::Up)|(1<<input::Down))))to.pitch=from.pitch;
        }
        if(mask&Policy::Zoom){
            if(!other||(enabled&((1<<input::Closer)|(1<<input::Farther)))){
                if(!other||(bool(to.vertical)==bool(from.vertical))){
                    to.vertical=from.vertical;to.distance=from.distance;
                }
            }
        }
        if((mask&Policy::Pan)&&(!other||(enabled&(15<<input::PanLeft))))to.focus+=from.focus-from.original;
        if(mask&Policy::Transition){
            if(old.director.running){
                require(old.director.current==to.identity,"Transición incompatible");
                auto& d=next.director;d.running=true;d.blend=old.director.blend;
                d.elapsed=old.director.elapsed;d.source=old.director.source;d.last=old.director.last;
            }
        }
        pb.owner=to.identity;
        if(mask&Policy::Path){
            if(mem.rail){
                auto& rail=*mem.rail;auto path=byId(scene.shows.paths,rail.path.id);
                require(path&&valid(rail.binding.entity)&&pb.start(*path,rail.binding,next.player),"Recorrido inválido");
                pb.rail->time=rail.time/rail.total*pb.rail->total;
                pb.rail->paused=rail.paused;pb.rail->sign=rail.sign;pb.rail->origin=rail.origin;
                if(mask&Policy::Requests)pb.runningShot=mem.runningShot;
            }
        }
        if(mask&Policy::Effects)for(auto pulse:mem.pulses){
            require(byId(scene.shows.effects,pulse.effect.id)&&valid(pulse.owner,true),"Efecto o cámara de origen ausente");
            pb.pulses.push_back(pulse);
        }
        if(strategy!=0)pb.tick(next,scene,0);
        live=std::move(next);
        return saved->version==1?"Captura v1 adaptada en memoria · solo ajustes manuales.":
            QStringList{"Vista predeterminada · las zonas se reevaluarán al continuar.","Contexto reevaluado.","Estado compatible recuperado.","Selección recuperada."}[strategy];
    }catch(const std::exception& ex){
        QString problem=QString::fromUtf8(ex.what());
        if(!p.invalid)return problem+" · se mantiene la vista actual.";
        GameCamera alternative;makeBase(alternative,live,defaults,p.invalid==2,scene);live=std::move(alternative);
        return problem+(p.invalid==1?" · aplicada vista predeterminada.":" · contexto reevaluado.");
    }
}
void memoryPage(QTabWidget* tabs,GameSettings& settings,bool project){
    auto area=new QScrollArea;tabs->addTab(area,"Persistencia");area->setWidgetResizable(true);
    auto w=new QWidget;area->setWidget(w);auto f=new QFormLayout(w);
    auto& policy=settings.inputs.persistence;
    auto choice=[&](QString name,int& value,QStringList options){
        auto box=new QComboBox;box->addItems(options);box->setCurrentIndex(value);f->addRow(name,box);
        QObject::connect(box,&QComboBox::currentIndexChanged,w,[&value](int n){value=n;});return box;
    };
    f->addRow(new QLabel(project?"Proyecto · política del diseñador":"Sin proyecto · ajustes temporales"));
    auto strategy=choice("Recuperación",policy.strategy,{"Predeterminada","Reevaluar contexto","Completa compatible","Selectiva"});
    strategy->setObjectName("memoryStrategy");
    choice("Entre escenas",policy.between,{"Reiniciar","Ajustes compatibles","Estado de la misma escena","Reevaluar contexto"});
    choice("Ante incompatibilidad",policy.invalid,{"Mantener vista actual","Volver a predeterminada","Reevaluar contexto"});
    f->addRow(new QLabel("Recuperación selectiva"));
    QStringList names={"Orientación","Zoom y proyección","Desplazamiento manual","Avance de recorrido","Transición","Efectos","Restricciones temporales","Solicitudes de activación","Objetivo"};
    for(int i=0;i<names.size();++i){
        int bit=1<<i;auto check=new QCheckBox(names[i]);check->setChecked(policy.parts&bit);
        check->setEnabled(policy.strategy==3);f->addRow(check);
        QObject::connect(strategy,&QComboBox::currentIndexChanged,w,[check](int n){check->setEnabled(n==3);});
        QObject::connect(check,&QCheckBox::toggled,w,[&policy,bit](bool on){if(on)policy.parts|=bit;else policy.parts&=~bit;});
    }
    f->addRow(new QLabel("Preferencias permitidas al jugador · solo simulación F5"));
    auto flag=[&](QString title,bool& x){
        auto b=new QCheckBox(title);b->setChecked(x);f->addRow(b);
        QObject::connect(b,&QCheckBox::toggled,w,[&x](bool v){x=v;});
    };
    flag("Sensibilidad",policy.sensitivity);flag("Inversión",policy.inversion);
    flag("Reducir efectos",policy.reduction);flag("Reasignar teclas de giro",policy.bindings);
    auto note=new QLabel("F5 → Estado permite guardar y recuperar una captura temporal. Reiniciar o salir la descarta. Las preferencias del editor no cambian.");
    note->setWordWrap(true);f->addRow(note);
}
void CameraMemory::panel(QWidget* owner,const Scene& scene,GameCamera& rig){
    QDialog d(owner);d.setWindowTitle("Estado de cámara · simulación F5");d.setObjectName("memoryDialog");
    auto form=new QFormLayout(&d);
    auto info=new QLabel(saved?"Captura disponible en esta sesión":"Todavía no hay una captura.");
    info->setWordWrap(true);form->addRow(info);
    auto button=[&](QString title,QString key,auto fn){
        auto b=new QPushButton(title);b->setObjectName(key);form->addRow(b);
        QObject::connect(b,&QPushButton::clicked,&d,fn);
    };
    button("Guardar estado de cámara","captureCamera",[&]{capture(scene,rig);info->setText("Captura temporal v2 guardada.");});
    button("Recuperar según la política","recoverCamera",[&]{info->setText(recover(scene,rig));});
    button("Simular regreso a esta escena","crossCamera",[&]{info->setText(recover(scene,rig,true));});
    button("Probar referencia ausente","invalidCamera",[&]{
        auto probe=*this;probe.capture(scene,rig);
        probe.defaults.inputs.persistence.strategy=2;
        probe.saved->state.active().identity="ausente";info->setText(probe.recover(scene,rig));
    });
    auto& policy=defaults.inputs.persistence;
    auto& c=rig.settings.inputs[rig.tactical];
    form->addRow(new QLabel("Preferencias de jugador · modo actual · temporales"));
    auto sens=new QDoubleSpinBox;sens->setRange(.01,3);sens->setValue(c.sensitivity);sens->setSingleStep(.05);
    sens->setEnabled(policy.sensitivity);form->addRow("Sensibilidad °/px",sens);
    QObject::connect(sens,&QDoubleSpinBox::valueChanged,&d,[&](double v){c.sensitivity=v;});
    for(bool axis:{false,true}){
        auto b=new QCheckBox(axis?"Invertir inclinación":"Invertir giro");
        b->setEnabled(policy.inversion);b->setChecked(axis?c.invertY:c.invertX);form->addRow(b);
        QObject::connect(b,&QCheckBox::toggled,&d,[&,axis](bool v){(axis?c.invertY:c.invertX)=v;});
    }
    auto gain=new QSlider(Qt::Horizontal);gain->setRange(0,100);gain->setValue(int(100*rig.playback.reduction));gain->setEnabled(policy.reduction);
    form->addRow("Efectos · 0 a 100 %",gain);QObject::connect(gain,&QSlider::valueChanged,&d,[&](int v){rig.playback.reduction=v/100.;});
    for(auto action:{input::Left,input::Right}){
        auto key=new QKeySequenceEdit;key->setMaximumSequenceLength(1);
        key->setEnabled(policy.bindings&&(effective(rig.active())&(1<<action)));
        form->addRow(action==input::Left?"Agregar giro izquierdo":"Agregar giro derecho",key);
        QObject::connect(key,&QKeySequenceEdit::editingFinished,&d,[&,key,action]{
            if(key->keySequence().isEmpty())return;
            auto combo=key->keySequence()[0];int k=combo.key();
            if(combo.keyboardModifiers()!=Qt::NoModifier||input::reserved(k,rig.tactical)||c.map.resolve(k)){
                info->setText("Tecla reservada o en conflicto.");return;
            }
            c.map.bindings[k]=action;info->setText("Tecla agregada en esta sesión.");
        });
    }
    button("Volver al juego","closeMemory",[&]{d.accept();});
    d.exec();
}
}
