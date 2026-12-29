#include "PresentationUi.h"
#include "scene/PresentationFields.h"
namespace en {
namespace {
QString text(const Uuid& s){return QString::fromStdString(s);}
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
QStringList starts(){return {"Explícito","Diálogo","Habilidad","Interacción","Movimiento","Evento"};}
class Diagram final:public QWidget {
public:
    Path3D& path;
    int selected,axis=2;
    double scale=20;
    QPointF center;
    std::function<void(int)> change;
    Diagram(Path3D& p,int n):path(p),selected(n){
        setMinimumHeight(180);setMouseTracking(true);
        setToolTip("Arrastrá un punto en planta o alzado. La rueda cambia la escala.");
        if(!p.points.empty())center={p.points[n].x,p.points[n].z};
    }
    QPointF project(double x,double v)const{return rect().center()+scale*(QPointF(x,v)-center);}
    QPointF project(const Waypoint& p)const{return project(p.x,axis==2?p.z:-p.y);}
    void paintEvent(QPaintEvent*)override{
        QPainter g(this);g.setRenderHint(QPainter::Antialiasing);
        g.fillRect(rect(),QColor("#101a28"));g.setPen(QColor("#30435c"));
        auto o=project(0,0);
        for(double i=std::fmod(o.x(),scale);i<width();i+=scale)g.drawLine(i,0,i,height());
        for(double i=std::fmod(o.y(),scale);i<height();i+=scale)g.drawLine(0,i,width(),i);
        Rail r;
        if(r.load(path,{},{})){
            g.setPen(QPen(QColor("#67dfc9"),2));auto prev=project(r.sample(0));
            for(int i=1;i<=240;i++){
                auto next=project(r.sample(r.total*i/240));g.drawLine(prev,next);prev=next;
            }
        }
        for(int i=0;i<int(path.points.size());++i){
            auto p=project(path.points[i]);g.setPen(Qt::white);
            g.setBrush(i==selected?QColor("#ffb14d"):QColor("#367ab7"));
            g.drawEllipse(p,6,6);g.drawText(p+QPointF(8,-6),QString::number(i+1));
        }
    }
    int drag=-1;
    void mousePressEvent(QMouseEvent* e)override{
        for(int i=0;i<int(path.points.size());++i)
            if(QLineF(project(path.points[i]),e->position()).length()<11){drag=i;return;}
    }
    void mouseMoveEvent(QMouseEvent* e)override{
        if(drag<0)return;
        auto delta=(e->position()-rect().center())/scale+center;
        auto& p=path.points[drag];p.x=std::clamp(delta.x(),-9999.,9999.);
        (axis==2?p.z:p.y)=std::clamp(axis==2?delta.y():-delta.y(),-9999.,9999.);update();
    }
    void mouseReleaseEvent(QMouseEvent*)override{if(drag>=0){int n=drag;drag=-1;change(n);}}
    void wheelEvent(QWheelEvent* e)override{scale=std::clamp(scale*(e->angleDelta().y()>0?1.25:.8),2.,150.);update();}
};
struct Form {
    QFormLayout* layout;
    Scene& scene;
    std::function<void()> mark;
    Diagram* diagram=nullptr;
    template<class T> void operator()(const char*,T& value,const char* label,double min=-9999,double max=9999)const{
        auto spin=new QDoubleSpinBox;spin->setDecimals(std::is_integral_v<T>?0:3);
        spin->setRange(min,max);spin->setValue(value);spin->setSingleStep(std::is_integral_v<T>?1:.1);
        layout->addRow(label,spin);
        QObject::connect(spin,&QDoubleSpinBox::valueChanged,spin,[&value,fn=mark,d=diagram](double n){
            value=T(n);fn();if(d)d->update();
        });
    }
    void operator()(const char*,int& value,const char* label,const char* options)const{
        auto box=new QComboBox;box->addItems(QString::fromUtf8(options).split('|'));box->setCurrentIndex(value);
        layout->addRow(label,box);
        QObject::connect(box,&QComboBox::currentIndexChanged,box,[&value,fn=mark,d=diagram](int i){
            value=i;fn();if(d)d->update();
        });
    }
    void operator()(const char*,Uuid& value,const char* label,const char* kind=nullptr)const{
        if(!kind){
            auto edit=new QLineEdit(text(value));layout->addRow(label,edit);
            QObject::connect(edit,&QLineEdit::textEdited,edit,[&value,fn=mark](QString s){value=s.toStdString();fn();});
            return;
        }
        auto box=new QComboBox;box->addItem("Sin asignar","");
        auto add=[&](auto& e){box->addItem(text(e.name)+" · "+text(e.id).left(5),text(e.id));};
        if(QString(kind)=="path"){for(auto& p:scene.shows.paths)add(p);}
        else for(auto& e:scene.entities())if(QString(kind)=="entity"||e.camera)add(e);
        if(!value.empty()&&box->findData(text(value))<0)box->addItem("Referencia inválida",text(value));
        box->setCurrentIndex(box->findData(text(value)));box->setMaximumWidth(245);layout->addRow(label,box);
        QObject::connect(box,&QComboBox::currentIndexChanged,box,[&value,fn=mark,box]{value=box->currentData().toString().toStdString();fn();});
    }
};
using Preview=std::function<void(int,int,bool)>;
struct Library:QScrollArea {
    Scene& scene;Entity& camera;
    Preview preview;
    int kind,index=0,part=0,axis=0;
    std::function<void()> sync;
    Library(Scene& s,Entity& e,Preview p,int k):scene(s),camera(e),preview(p),kind(k){setWidgetResizable(true);}
    void mark(){window()->setProperty("localEdit",true);window()->setProperty("changed",true);}
    void rebuild(){
        if(auto old=takeWidget()){old->hide();old->deleteLater();}
        auto page=new QWidget;auto layout=new QVBoxLayout(page);setWidget(page);
        auto top=new QHBoxLayout;layout->addLayout(top);
        auto combo=new QComboBox;combo->setObjectName("library"+QString::number(kind));top->addWidget(combo,1);
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        auto button=[](auto row,QString name,auto fn){
            auto b=new QPushButton(name);b->setAutoDefault(false);row->addWidget(b);
            QObject::connect(b,&QPushButton::clicked,b,fn);return b;
        };
        auto line=[&]{auto row=new QHBoxLayout;layout->addLayout(row);return row;};
        auto note=[&](QString s){auto label=new QLabel(s);label->setWordWrap(true);layout->addWidget(label);};
        auto form=[&](Diagram* d=nullptr){
            auto f=new QFormLayout;layout->addLayout(f);
            return Form{f,scene,[this]{mark();},d};
        };
        auto& data=scene.shows;
        auto list=[&](auto& rows,QString name){
            using T=typename std::decay_t<decltype(rows)>::value_type;
            index=std::clamp(index,0,std::max(0,int(rows.size())-1));
            for(auto& r:rows)combo->addItem(text(r.name)+" · "+text(r.id).left(5));
            combo->setCurrentIndex(index);
            connect(combo,&QComboBox::currentIndexChanged,page,[this](int n){index=n;part=0;rebuild();});
            auto add=[this,&rows,name](T r){
                r.id=fresh();r.name=(name+" "+QString::number(rows.size()+1)).toStdString();
                index=int(rows.size());part=0;rows.push_back(r);mark();sync();
            };
            button(top,"Crear",[this,add]{
                T r;
                if constexpr(std::is_same_v<T,Path3D>)r.points.resize(2);
                if constexpr(std::is_same_v<T,Path3D>){r.points[0].x=-2;r.points[1].x=2;}
                if constexpr(std::is_same_v<T,ContextSequence>)r.shots.push_back({camera.id,"",""});
                add(r);
            });
            if(rows.empty()){note("Creá una definición reutilizable para esta escena.");return false;}
            button(top,"Duplicar",[this,&rows,add]{add(rows[index]);});
            button(top,"Eliminar",[this,&rows]{
                if(QMessageBox::question(this,"Eliminar definición","¿Eliminar esta definición compartida? Los vínculos quedarán sin resolver.")!=QMessageBox::Yes)return;
                rows.erase(rows.begin()+index);part=0;mark();sync();
            });
            auto& r=rows[index];
            auto edit=new QLineEdit(text(r.name));form().layout->addRow("Nombre",edit);
            connect(edit,&QLineEdit::textEdited,page,[this,&r,combo](QString s){
                if(s.trimmed().isEmpty())return;
                r.name=s.toStdString();combo->setItemText(index,s+" · "+text(r.id).left(5));mark();
            });
            connect(edit,&QLineEdit::editingFinished,page,[edit,&r]{edit->setText(text(r.name));});
            auto row=line();
            button(row,"Previsualizar",[this]{preview(kind,index,true);});
            button(row,"Detener vista previa",[this]{preview(kind,index,false);});
            return true;
        };
        auto parts=[&](auto& rows,QString name){
            auto row=line();auto box=new QComboBox;row->addWidget(box);
            for(int i=0;i<int(rows.size());i++)box->addItem(name+" "+QString::number(i+1));
            part=std::clamp(part,0,std::max(0,int(rows.size())-1));box->setCurrentIndex(part);
            connect(box,&QComboBox::currentIndexChanged,page,[this](int n){part=n;rebuild();});
            button(row,"Añadir",[this,&rows]{
                using E=typename std::decay_t<decltype(rows)>::value_type;
                E next=rows.empty()?E{}:rows[part];
                if constexpr(std::is_same_v<E,Waypoint>)next.x=std::min(9999.,next.x+1);
                if constexpr(std::is_same_v<E,Shot>)next.camera=camera.id;
                part=rows.empty()?0:part+1;rows.insert(rows.begin()+part,next);mark();rebuild();
            });
            button(row,"Quitar",[this,&rows]{rows.erase(rows.begin()+part);mark();rebuild();})->setEnabled(int(rows.size())>(kind==0?2:1));
            for(int n:{-1,1})button(row,n<0?"↑":"↓",[this,&rows,n]{
                std::swap(rows[part],rows[part+n]);part+=n;mark();rebuild();
            })->setEnabled(part+n>=0&&part+n<int(rows.size()));
            return !rows.empty();
        };
        if(kind==0){
            if(list(data.paths,"Trayecto")){
                auto& p=data.paths[index];
                note("Arrastrá los puntos en planta y alzado. Rueda para ampliar. El recorrido pertenece a la escena.");
                if(parts(p.points,"Punto")){
                    auto plane=new QComboBox;plane->addItems({"Planta XZ","Alzado XY"});plane->setCurrentIndex(axis);layout->addWidget(plane);
                    connect(plane,&QComboBox::currentIndexChanged,page,[this](int n){axis=n;rebuild();});
                    auto d=new Diagram(p,part);layout->addWidget(d);
                    if(axis){d->axis=1;d->center.setY(-p.points[part].y);}
                    d->change=[this](int n){part=n;mark();rebuild();};
                    show::fields(p.points[part],form(d));show::fields(p,form(d));
                }
            }
            note("Solo para la cámara seleccionada · asigná aquí el recorrido de F5. Pausar conserva la trayectoria previa si la nueva es inválida. En otro caso se recupera la base.");
            show::fields(camera.camera->travel,form());
        }else if(kind==1){
            if(list(data.contexts,"Secuencia")){
                auto& c=data.contexts[index];
                note("La simulación visual no ejecuta acciones de juego. A y B se eligen en F5.");
                if(parts(c.shots,"Plano"))show::fields(c.shots[part],form());
                show::fields(c,form());
            }
        }else{
            if(list(data.effects,"Efecto")){
                note("Los ejes de posición están en metros. Para combinar, previsualizá varios efectos seguidos.");
                show::fields(data.effects[index],form());
            }
            note("Combinación compartida por toda la escena.");show::fields(data,form());
        }
        layout->addStretch();
    }
};
}
void presentationPages(QTabWidget* tabs,Scene& s,Entity& e,Preview preview){
    QStringList names={"Recorridos","Cámaras contextuales","Efectos"};
    QList<Library*> pages;
    for(int k=0;k<3;k++){
        auto page=new Library(s,e,preview,k);
        if(!k)for(int i=0;i<int(s.shows.paths.size());++i)
            if(s.shows.paths[i].id==e.camera->travel.path)page->index=i;
        tabs->addTab(page,names[k]);pages<<page;
    }
    for(auto page:pages){page->sync=[pages]{for(auto p:pages)p->rebuild();};page->rebuild();}
}

void simulationPanel(QWidget* owner,GameCamera& rig,const Scene& scene){
    QDialog d(owner);d.setWindowTitle("Presentación · simulación temporal F5");
    auto stack=new QVBoxLayout(&d);auto& pb=rig.playback;auto& data=scene.shows;
    auto status=new QLabel;status->setWordWrap(true);stack->addWidget(status);
    auto refresh=[&]{
        status->setText(QString("Cámara %1 · %2 solicitudes · %3 efectos · %4")
            .arg(text(rig.active().identity).left(6)).arg(pb.requests.size()).arg(pb.pulses.size()).arg(pb.status));
    };refresh();
    auto tabs=new QTabWidget;stack->addWidget(tabs);
    auto page=[&](QString title){
        auto w=new QWidget;tabs->addTab(w,title);return new QFormLayout(w);
    };
    auto path=page("Recorridos"),ctx=page("Contextos"),fx=page("Efectos");
    auto action=[&](QFormLayout* f,QString label,auto fn){
        auto b=new QPushButton(label);f->addRow(b);
        QObject::connect(b,&QPushButton::clicked,&d,[&,fn]{fn();refresh();});
        return b;
    };
    auto& camera=rig.active();
    PathBinding binding;
    for(auto& e:scene.entities())if(e.id==camera.identity&&e.camera)binding=e.camera->travel;
    auto routes=new QComboBox;
    for(auto& p:data.paths)routes->addItem(text(p.name),text(p.id));
    if(!binding.path.empty())routes->setCurrentIndex(routes->findData(text(binding.path)));
    if(routes->currentIndex()<0)routes->setPlaceholderText("Vínculo inválido · elegí un recorrido");
    path->addRow("Trayectoria",routes);
    auto allowed=[&](input::Action a){return !camera.identity.empty()&&rig.inputAllowed()&&binding.manual&&
        (effective(camera)&~rig.restricted&(1<<a));};
    action(path,"Iniciar recorrido",[&]{if(routes->currentIndex()>=0&&allowed(input::PathPause))pb.start(data.paths.at(routes->currentIndex()),binding,rig.player);})->setEnabled(allowed(input::PathPause)&&routes->count());
    action(path,"Pausa / reanudar",[&]{if(pb.rail)pb.rail->paused=!pb.rail->paused;})->setEnabled(allowed(input::PathPause));
    action(path,"Invertir",[&]{if(pb.rail)pb.rail->sign*=-1;})->setEnabled(allowed(input::PathAdvance)&&allowed(input::PathBack));
    auto seek=new QSlider(Qt::Horizontal);seek->setRange(0,1000);
    if(pb.rail)seek->setValue(int(1000*pb.rail->time/pb.rail->total));
    seek->setEnabled(allowed(input::PathAdvance)&&allowed(input::PathBack));path->addRow("Avance manual",seek);
    QObject::connect(seek,&QSlider::valueChanged,&d,[&](int v){
        if(pb.rail){pb.rail->time=pb.rail->total*v/1000.;pb.rail->paused=true;}
    });
    action(path,"Volver a la vista base",[&]{pb.stop();})->setEnabled(allowed(input::PathPause));
    auto seq=new QComboBox;for(auto& c:data.contexts)seq->addItem(text(c.name));ctx->addRow("Secuencia",seq);
    auto signal=new QComboBox;signal->addItems(starts());ctx->addRow("Señal simulada",signal);
    auto select=[&](int i){if(i>=0)signal->setCurrentIndex(data.contexts.at(i).start);};
    select(seq->currentIndex());QObject::connect(seq,&QComboBox::currentIndexChanged,&d,select);
    for(int i:{0,1}){
        auto box=new QComboBox;box->addItem("Personaje","");
        for(auto& e:scene.entities())box->addItem(text(e.name),text(e.id));
        box->setCurrentIndex(box->findData(text(pb.participant[i])));
        ctx->addRow(i?"Participante B":"Participante A",box);
        QObject::connect(box,&QComboBox::currentIndexChanged,&d,[&,box,i]{pb.participant[i]=box->currentData().toString().toStdString();});
    }
    auto lost=new QCheckBox("Simular pérdida del objetivo");lost->setChecked(pb.missing);ctx->addRow(lost);
    QObject::connect(lost,&QCheckBox::toggled,&d,[&](bool b){pb.missing=b;});
    action(ctx,"Activar contexto",[&]{
        auto& c=data.contexts.at(seq->currentIndex());
        if(signal->currentIndex()==c.start){pb.launch(c,rig);pb.status="Solicitud enviada";}
        else pb.status="Señal incompatible";
    })->setEnabled(seq->count());
    for(int k:{0,1,2})action(ctx,QStringList{"Finalizar","Omitir si está permitido","Cancelar presentación"}[k],[&,k]{
        pb.finish(data.contexts.at(seq->currentIndex()).id,rig,k==1);
    })->setEnabled(seq->count());
    action(ctx,"Liberar cámara de retorno",[&]{pb.returnTo.clear();rig.priorViews.clear();pb.dirty=true;});
    auto effect=new QComboBox;for(auto& v:data.effects)effect->addItem(text(v.name));fx->addRow("Efecto",effect);
    auto gain=new QDoubleSpinBox;gain->setRange(0,100);gain->setValue(1);fx->addRow("Multiplicar intensidad",gain);
    action(fx,"Agregar efecto",[&]{
        auto v=data.effects.at(effect->currentIndex());v.strength*=gain->value();pb.play(v,camera.identity,data.mix);
    })->setEnabled(effect->count());
    action(fx,"Modificar activos de este tipo",[&]{
        auto& v=data.effects.at(effect->currentIndex());for(auto& p:pb.pulses)if(p.effect.id==v.id)p.effect.strength=v.strength*gain->value();
    })->setEnabled(effect->count());
    action(fx,"Detener con recuperación",[&]{for(auto& p:pb.pulses)p.stop=p.time;});
    action(fx,"Cancelar todos",[&]{pb.pulses.clear();pb.dirty=true;});
    auto level=new QSlider(Qt::Horizontal);level->setEnabled(rig.settings.inputs.persistence.reduction);level->setRange(0,100);level->setValue(int(pb.reduction*100));fx->addRow("Intensidad global · 0 a 100 %",level);
    QObject::connect(level,&QSlider::valueChanged,&d,[&](int x){pb.reduction=x/100.;pb.dirty=true;});
    for(auto opt:{&pb.rotation,&pb.optical}){
        auto b=new QCheckBox(opt==&pb.rotation?"Permitir rotación":"Permitir efectos ópticos");b->setEnabled(rig.settings.inputs.persistence.reduction);b->setChecked(*opt);fx->addRow(b);
        QObject::connect(b,&QCheckBox::toggled,&d,[opt](bool value){*opt=value;});
    }
    auto close=new QPushButton("Volver al juego");stack->addWidget(close);
    QObject::connect(close,&QPushButton::clicked,&d,&QDialog::accept);
    d.resize(510,490);d.exec();
}
void addPresentationDemo(Scene& s){
    auto items=s.entities();auto& def=s.shows;
    Path3D p;p.id=fresh();p.name="Pasillo · curva";p.curve=1;p.repeat=2;p.ease=1;
    p.points={{-2.3,1.9,1.6,0,15,55,.3,{}},{-.6,1.8,.35,-65,10,48,.4,{}},{1.3,1.6,.05,-86,0,53,0,{}},{3.6,3.2,0,-90,10,65,.5,{}}};
    def.paths.push_back(p);p.id=fresh();p.name="Sala · lineal";p.curve=0;p.points.resize(2);
    p.points[0].y=8;p.points[0].z=10;p.points[1].y=5;p.points[1].z=3;
    def.paths.push_back(p);
    std::vector<Uuid> ids;
    for(auto& e:items)if(e.camera){
        ids.push_back(e.id);auto& b=e.camera->travel;b.path=def.paths[e.camera->style==CameraStyle::Fixed?1:0].id;b.aim=1;b.optics=1;
    }
    if(ids.size()>=3)for(int k=1;k<=5;k++){
        ContextSequence c;c.id=fresh();c.name=starts()[k].toStdString();c.start=k;
        c.shots={{ids[0],"","",3,0,1,0,4},{ids[1],def.paths[0].id,"",5,0,1,0,5},{ids[2],"","",3,0,1,0,0}};
        c.priority=100+k;c.skip=k!=2;def.contexts.push_back(c);
    }
    for(int k=0;k<4;k++){
        ViewEffect v;v.id=fresh();v.type=k;v.name=QStringList{"Sacudida","Balanceo","Impulso","Pulso óptico"}[k].toStdString();
        v.seconds=3;
        if(k==1){v.roll=3;v.hz=.6;v.continuous=1;}
        if(k==2){v.x=.65;v.release=2.8;}
        if(k==3){v.x=v.y=0;v.lens=6;v.hz=1;}
        def.effects.push_back(v);
    }
    Scene result(s.id(),std::move(items));result.space=s.space;result.shows=def;s=std::move(result);
}
}
