#include "Activation.h"
#include "MainWindow.h"
#include "Tracking.h"
#include "scene/SampleScene.h"
#include "Viewport.h"
#include <QtWidgets>
namespace en {
namespace {
QString text(const Uuid& s){return QString::fromStdString(s);}
QFormLayout* page(QTabWidget* tabs,QString name){
    auto area=new QScrollArea;
    area->setWidgetResizable(true);
    auto w=new QWidget;
    area->setWidget(w);
    tabs->addTab(area,name);
    return new QFormLayout(w);
}
void choice(QFormLayout* f,QString title,int& dest,QStringList list){
    auto box=new QComboBox;box->addItems(list);box->setCurrentIndex(dest);
    QObject::connect(box,&QComboBox::currentIndexChanged,box,[&dest](int i){dest=i;});
    f->addRow(title,box);
}
void number(QFormLayout* f,QString title,double& dest,double lo=0,double hi=120){
    auto sp=new QDoubleSpinBox;sp->setDecimals(3);sp->setRange(lo,hi);sp->setSingleStep(.1);
    sp->setValue(dest);f->addRow(title,sp);
    QObject::connect(sp,&QDoubleSpinBox::valueChanged,sp,[&dest](double x){dest=x;});
}
void priority(QFormLayout* f,QString title,int& dest){
    auto sp=new QSpinBox;sp->setRange(-999,999);sp->setValue(dest);f->addRow(title,sp);
    QObject::connect(sp,&QSpinBox::valueChanged,sp,[&dest](int n){dest=n;});
}
QCheckBox* flag(QFormLayout* f,QString title,bool& dest){
    auto box=new QCheckBox(title);box->setChecked(dest);f->addRow(box);
    QObject::connect(box,&QCheckBox::toggled,box,[&dest](bool n){dest=n;});
    return box;
}
QComboBox* cameras(QFormLayout* f,QString title,Uuid& dest,const std::vector<Entity>& list,Uuid skip={}){
    auto box=new QComboBox;box->setMaximumWidth(225);
    box->addItem("Sin asignación","");
    for(auto& e:list)if(e.camera&&e.id!=skip)box->addItem(text(e.name)+" · "+text(e.id).left(6),text(e.id));
    if(box->findData(text(dest))<0)box->addItem("Referencia inválida",text(dest));
    box->setCurrentIndex(box->findData(text(dest)));f->addRow(title,box);
    QObject::connect(box,&QComboBox::currentIndexChanged,box,[&dest,box]{dest=box->currentData().toString().toStdString();});
    return box;
}
void blendForm(QFormLayout* f,Blend& b){
    choice(f,"Cambio",b.kind,{"Corte","Espacial","Fundido a negro","Óptica","Espacial y óptica","Combinado con fundido"});
    number(f,"Duración s",b.seconds);
    choice(f,"Curva",b.curve,{"Lineal","Suave","Acelerar","Desacelerar","Cúbica personalizada"});
    number(f,"Control 1",b.a,0,1);number(f,"Control 2",b.b,0,1);
    choice(f,"Si llega otra",b.interrupt,{"Desde la vista actual","Terminar primero","Cancelar y cortar","Descartar si no supera"});
    choice(f,"Proyección distinta",b.fallback,{"Corte","Fundido"});
    flag(f,"Permitir controles de cámara",b.camera);
    flag(f,"Permitir entradas del personaje",b.character);
    flag(f,"Conservar rumbo durante el cambio",b.hold);
}
void preview(QFormLayout* f,Blend& b){
    auto demo=new QPushButton("Previsualizar cambio de ejemplo");
    f->addRow(demo);
    QObject::connect(demo,&QPushButton::clicked,demo,[demo,&b]{
        auto scene=advancedCameraDemo();
        auto reference=sample::makeScene();
        QDialog d(demo);d.setWindowTitle("Transición · escena de referencia");
        GameCamera r;
        r.active()=authoredCamera(scene,scene.entities()[0]);auto start=r.pose();
        r.active()=authoredCamera(scene,scene.entities()[1]);auto end=r.pose();
        QVBoxLayout layout(&d);
        auto view=new Viewport(reference,&d);view->previewCamera=true;view->showAxes(false);
        view->setMinimumSize(540,330);layout.addWidget(view);
        auto ortho=new QCheckBox("Destino ortográfico · probar alternativa");
        layout.addWidget(ortho);
        auto curtain=new QWidget(view);curtain->setAttribute(Qt::WA_TransparentForMouseEvents);
        auto slider=new QSlider(Qt::Horizontal);slider->setRange(0,1000);layout.addWidget(slider);
        auto play=new QPushButton("Repetir");layout.addWidget(play);
        QElapsedTimer clock;QTimer timer;
        auto show=[&](int n){
            float alpha;
            auto dest=end;
            if(ortho->isChecked())dest.optics(.05,300,8,0);
            view->restoreCamera(mixPose(start,dest,b,n/1000.,alpha));
            curtain->setGeometry(view->rect());curtain->setStyleSheet(QString("background:rgba(0,0,0,%1)").arg(int(alpha*255)));
        };
        QObject::connect(slider,&QSlider::valueChanged,&d,show);
        QObject::connect(ortho,&QCheckBox::toggled,&d,[&]{show(slider->value());});
        QObject::connect(slider,&QSlider::sliderPressed,&timer,&QTimer::stop);
        QObject::connect(play,&QPushButton::clicked,&d,[&]{clock.start();timer.start(16);});
        QObject::connect(&timer,&QTimer::timeout,&d,[&]{
            slider->setValue(std::min(1000.,clock.elapsed()/std::max(.001,b.seconds)));
            if(slider->value()==1000)timer.stop();
        });
        show(0);play->click();d.exec();
    });
}
}
void projectPage(QTabWidget* tabs,DirectorSettings& s){
    auto f=page(tabs,"Activación");
    priority(f,"Prioridad de modo",s.mode);priority(f,"Manual",s.manual);priority(f,"Recuperación",s.recovery);
    choice(f,"Desempate",s.tie,{"Mantener actual","Más reciente","Más antigua","Orden menor","Proximidad"});
    number(f,"Intervalo mínimo s",s.minimum);
    flag(f,"Autorizar solicitudes forzadas",s.allowForce);
    auto g=page(tabs,"Transición");
    blendForm(g,s.blend);preview(g,s.blend);
}
void policyPage(QTabWidget* tabs,CameraComponent& camera,const std::vector<Entity>& items,const Uuid& id,const DirectorSettings& settings){
    auto f=page(tabs,"Activación");
    auto policy=std::make_shared<CameraPolicy>(camera.policy.value_or(CameraPolicy{}));
    auto& p=*policy;
    priority(f,"Prioridad adicional",p.priority);
    cameras(f,"Ante pérdida",p.backup,items,id);
    auto custom=new QCheckBox("Personalizar entrada por cámara");f->addRow(custom);
    custom->setChecked(bool(p.entry));
    auto blend=std::make_shared<Blend>(p.entry.value_or(settings.blend));
    blendForm(f,*blend);preview(f,*blend);
    auto pair=new QPushButton("Cambios desde otras cámaras…");f->insertRow(2,pair);
    QObject::connect(pair,&QPushButton::clicked,pair,[=,&items]{
        QDialog dialog(pair);dialog.setWindowTitle("Por origen · prevalece sobre cámara y proyecto");
        QVBoxLayout layout(&dialog);auto tabs=new QTabWidget;layout.addWidget(tabs);
        std::map<Uuid,std::pair<bool,Blend>> data;
        for(auto& e:items)if(e.camera&&e.id!=id){
            auto g=page(tabs,text(e.name));
            auto& value=data[e.id];value.second=*blend;
            for(auto& a:policy->pairs)if(a.from==e.id)value={true,a.blend};
            flag(g,"Usar esta transición de entrada",value.first);
            blendForm(g,value.second);preview(g,value.second);
        }
        auto ok=new QPushButton("Aplicar");layout.addWidget(ok);
        QObject::connect(ok,&QPushButton::clicked,&dialog,&QDialog::accept);
        dialog.resize(500,580);
        if(dialog.exec()!=QDialog::Accepted)return;
        policy->pairs.clear();
        for(auto& [from,v]:data)if(v.first)policy->pairs.push_back({from,v.second});
    });
    auto dialog=qobject_cast<QDialog*>(tabs->window());
    QObject::connect(dialog,&QDialog::accepted,tabs,[=,&camera]{
        if(custom->isChecked())policy->entry=*blend;else policy->entry.reset();
        if(policy->priority||policy->entry||!policy->pairs.empty()||!policy->backup.empty())camera.policy=*policy;
        else camera.policy.reset();
    });
}
namespace {
QPolygonF outline(const CameraZone& z){
    QPolygonF result;
    if(z.shape==2)for(auto v:z.vertices)result<<QPointF(v[0],v[1]);
    else if(z.shape==1)for(int i=0;i<64;i++){
        double a=i*2*std::acos(-1.)/64;
        result<<QPointF(std::cos(a),std::sin(a))*(z.width*.5);
    }else{
        double w=z.width*.5,h=z.length*.5;
        result<<QPointF(-w,-h)<<QPointF(w,-h)<<QPointF(w,h)<<QPointF(-w,h);
    }
    return result;
}
class ZoneCanvas final:public QWidget{
    CameraZone& z;
    int vertex=-1;
    double scale=1;
    QPointF local(QPointF p){return (p-rect().center())/scale;}
public:
    explicit ZoneCanvas(CameraZone& v):z(v){setMinimumSize(325,300);setMouseTracking(true);}
    void paintEvent(QPaintEvent*)override{
        auto poly=outline(z);
        QPainter p(this);
        p.fillRect(rect(),QColor("#111924"));
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(rect().center());
        double radius=1;
        for(auto v:poly)radius=std::max({radius,std::abs(v.x()),std::abs(v.y())});
        if(vertex==-1)scale=.4*std::min(width(),height())/radius;
        p.setPen(QColor("#485974"));p.drawLine(-width(),0,width(),0);p.drawLine(0,-height(),0,height());
        for(auto& v:poly)v*=scale;
        p.setPen(QPen(QColor("#79e9da"),2));p.setBrush(QColor(60,200,190,55));p.drawPolygon(poly);
        if(z.shape==2)for(auto v:poly)p.drawEllipse(v,5,5);
    }
    void mousePressEvent(QMouseEvent* ev)override{
        if(z.shape!=2)return;
        auto point=local(ev->position());
        auto poly=outline(z);
        for(int i=0;i<poly.size();i++)if(QLineF(poly[i],point).length()*scale<10){
            if(ev->button()==Qt::RightButton){
                if(poly.size()>3)z.vertices.erase(z.vertices.begin()+i);
            }else vertex=i;
            update();return;
        }
        if(ev->button()!=Qt::LeftButton)return;
        int edge=0;double best=1e20;
        for(int i=0;i<poly.size();i++){
            double cost=QLineF(poly[i],point).length()+QLineF(poly[(i+1)%poly.size()],point).length()-QLineF(poly[i],poly[(i+1)%poly.size()]).length();
            if(cost<best){edge=i;best=cost;}
        }
        vertex=edge+1;z.vertices.insert(z.vertices.begin()+vertex,{point.x(),point.y()});update();
    }
    void mouseMoveEvent(QMouseEvent* ev)override{
        if(vertex<0)return;
        auto pt=local(ev->position());
        z.vertices[vertex]={std::clamp(pt.x(),-9999.,9999.),std::clamp(pt.y(),-9999.,9999.)};update();
    }
    void mouseReleaseEvent(QMouseEvent*)override{vertex=-1;update();}
};
}
void MainWindow::zoneInspector(bool create){
    if(viewport_->dragging()||(!create&&!editable()))return;
    auto next=state();
    auto items=scene_.entities();
    if(create){
        Entity e;e.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
        e.name="Zona de cámara";e.zone.emplace();
        auto v=viewport_->camera().values();e.local.position={v[0],0,v[2]};
        for(auto& a:items)if(a.camera){e.zone->camera=a.id;break;}
        items.push_back(e);next.selection={e.id};
    }
    Uuid id=create?items.back().id:selected_;
    auto it=std::find_if(items.begin(),items.end(),[&](auto& a){return a.id==id;});
    if(it==items.end()||!it->zone)return;
    auto& z=*it->zone;
    QDialog dialog(this);dialog.setObjectName("zoneInspector");dialog.setWindowTitle("Zona de cámara · "+text(it->name));
    QHBoxLayout row(&dialog);
    auto tabs=new QTabWidget;row.addWidget(tabs);
    auto f=page(tabs,"Geometría");
    flag(f,"Habilitada",z.enabled);flag(f,"Mostrar guía en edición",z.guide);
    auto title=new QLineEdit(text(it->name));f->addRow("Nombre",title);
    cameras(f,"Cámara",z.camera,items);
    choice(f,"Forma",z.shape,{"Rectángulo","Círculo","Polígono","Caja 3D"});
    number(f,"Ancho o diámetro",z.width,.001,9999);
    number(f,"Longitud",z.length,.001,9999);number(f,"Altura total Y",z.height,.001,9999);
    for(int axis=0;axis<3;axis++){
        auto spin=new QDoubleSpinBox;spin->setRange(-9999,9999);spin->setDecimals(3);
        spin->setValue(it->local.position[axis]);f->addRow(QString("Centro ")+QString("XYZ")[axis],spin);
        connect(spin,&QDoubleSpinBox::valueChanged,&dialog,[&,axis](double value){it->local.position[axis]=value;});
    }
    auto g=page(tabs,"Condiciones");
    auto support=new QComboBox;support->addItem("Cualquier apoyo","");
    for(auto& s:scene_.space.supports)support->addItem(text(s.name)+" · "+text(s.id).left(6),text(s.id));
    if(support->findData(text(z.surface))<0)support->addItem("Apoyo inválido",text(z.surface));
    support->setCurrentIndex(support->findData(text(z.surface)));g->addRow("Superficie",support);
    choice(g,"Modo",z.mode,{"Ambos","Exploración","Táctico"});
    choice(g,"Ingreso local",z.direction,{"Cualquiera","+X","−X","+Z","−Z"});
    choice(g,"Activación",z.trigger,{"Mientras esté dentro","Pulso al entrar","Tras permanencia","Pulso al salir"});
    number(g,"Permanencia s",z.dwell);number(g,"Duración del pulso s",z.duration);
    number(g,"Margen de salida",z.margin,0,500);
    choice(g,"Al salir",z.leave,{"Reevaluar","Conservar","Prolongar pulso","Alternativa"});
    cameras(g,"Alternativa",z.alternative,items);
    priority(g,"Prioridad",z.priority);priority(g,"Orden",z.order);
    flag(g,"Bloquear hasta liberar en F5",z.lock);flag(g,"Forzar si el proyecto autoriza",z.force);
    auto right=new QVBoxLayout;row.addLayout(right);
    auto canvas=new ZoneCanvas(z);right->addWidget(canvas);
    right->addWidget(new QLabel("Plano local X/Z · altura centrada en Y.\nPolígono · clic agrega, arrastrá para mover.\nClic derecho elimina un vértice."));
    for(auto spin:tabs->findChildren<QDoubleSpinBox*>())connect(spin,&QDoubleSpinBox::valueChanged,canvas,[canvas]{canvas->update();});
    for(auto box:tabs->findChildren<QComboBox*>())connect(box,&QComboBox::currentIndexChanged,canvas,[canvas]{canvas->update();});
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);right->addWidget(buttons);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    connect(buttons,&QDialogButtonBox::accepted,&dialog,[&]{
        if(title->text().trimmed().isEmpty()||z.camera.empty()||(z.leave==3&&z.alternative.empty())){
            QMessageBox::warning(&dialog,"Zona","Revisá nombre, cámara y alternativa.");return;
        }
        if(z.shape==2){
            auto poly=outline(z);
            for(int i=0;i<poly.size();++i){
                QLineF a(poly[i],poly[(i+1)%poly.size()]);
                bool invalid=a.isNull();
                for(int j=i+2;j<poly.size();++j)if(i||j+1!=poly.size())
                    invalid|=a.intersects(QLineF(poly[j],poly[(j+1)%poly.size()]),nullptr)==QLineF::BoundedIntersection;
                if(invalid){QMessageBox::warning(&dialog,"Polígono","Evitá cruces y vértices repetidos.");return;}
            }
        }
        dialog.accept();
    });
    dialog.resize(790,560);
    if(dialog.exec()!=QDialog::Accepted)return;
    it->name=title->text().trimmed().toStdString();z.surface=support->currentData().toString().toStdString();
    Scene changed(scene_.id(),std::move(items));changed.space=scene_.space;changed.shows=scene_.shows;
    next.scene=std::move(changed);push(std::move(next));
}

void inspectDirector(QWidget* owner,GameCamera& rig,const Scene& scene){
    auto& d=rig.director;
    auto& settings=rig.settings.inputs.director;
    QDialog dialog(owner);dialog.setWindowTitle("Solicitudes de cámara · sesión F5");
    QVBoxLayout layout(&dialog);
    auto tabs=new QTabWidget;layout.addWidget(tabs);
    auto f=page(tabs,"Resolución");
    QString name="Temporal";
    for(auto& e:scene.entities())if(e.id==d.current)name=text(e.name);
    auto reason=new QLabel(name+" · "+d.reason);reason->setWordWrap(true);f->addRow(reason);
    auto log=new QListWidget;log->addItems(d.log);f->addRow(log);
    if(d.running&&rig.active().vertical!=0)log->addItem("Destino ortográfico");
    f->addRow(new QLabel(d.running?QString("Transición %1 % · %2 s").arg(int(100*d.elapsed/d.blend.seconds)).arg(d.blend.seconds):"Sin transición activa"));
    flag(f,"Ver zonas y diagnóstico durante F5",d.debug);
    if(!d.locked.empty())f->addRow(new QLabel("Bloqueo · "+text(d.locked)));
    auto button=[&](QString label,auto callback){
        auto b=new QPushButton(label);f->addRow(b);
        QObject::connect(b,&QPushButton::clicked,b,callback);
    };
    button("Liberar bloqueo y activación forzada",[&]{d.release();dialog.accept();});
    button("Retirar solicitud manual",[&]{d.manual[rig.tactical].clear();dialog.accept();});
    if(d.running)button("Cancelar transición y mostrar destino",[&]{d.running=false;d.opacity=0;dialog.accept();});
    if(settings.allowForce)cameras(f,"Forzar",d.forced,scene.entities());
    if(!d.recovering[rig.tactical].empty())button("Simular regreso del objetivo original",[&]{d.restore[rig.tactical]=true;dialog.accept();});
    auto zones=page(tabs,"Zonas temporales");
    for(auto& e:scene.entities())if(e.zone){
        auto& z=*e.zone;
        auto& on=d.enabled.try_emplace(e.id,z.enabled).first->second;
        auto& rank=d.priorities.try_emplace(e.id,z.priority).first->second;
        flag(zones,text(e.name),on);priority(zones,"Prioridad",rank);
    }
    auto close=new QPushButton("Volver y reevaluar");layout.addWidget(close);
    QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept);
    dialog.resize(570,540);dialog.exec();
}
Scene zoneDemo(){
    auto base=advancedCameraDemo();
    auto items=base.entities();
    auto fixed=items[0].id,follow=items[1].id,orbit=items[2].id;
    auto& a=items[0].camera->policy.emplace();
    Blend spatial;spatial.kind=4;spatial.seconds=.85;
    a.entry=spatial;
    auto& b=items[1].camera->policy.emplace();
    b.entry=spatial;b.backup=fixed;
    Blend fade;fade.kind=2;fade.seconds=.8;
    b.pairs.push_back({fixed,fade});
    items[2].camera->policy.emplace().entry=fade;
    auto zone=[&](std::string label,Uuid target,int shape,Vec3 center,double width,int priority,int mode){
        Entity e;e.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
        e.name=label;e.local.position=center;
        auto& z=e.zone.emplace();
        z.shape=shape;z.camera=target;z.mode=mode;z.width=width;z.height=2.4;z.length=2;
        z.priority=priority;z.order=int(items.size());
        items.push_back(e);
    };
    zone("Patio · vista general",fixed,0,{.4f,0,0},1.8,4,1);
    zone("Cruce · empate",follow,1,{1.3f,.3f,0},1.6,4,1);
    zone("Rampa · orbital",orbit,3,{2.35f,1.35f,0},1.4,8,1);
    items.back().zone->surface=base.space.supports[1].id;
    zone("Pasarela · nivel alto",follow,2,{4,2,0},2,5,1);
    items.back().zone->vertices={{-1,-1},{1,-1},{1,1},{-1,1}};
    items.back().zone->height=1;items.back().zone->surface=base.space.supports[2].id;
    zone("Nivel bajo · mismo X/Z",fixed,3,{4,0,0},2,10,1);
    items.back().zone->height=1;
    zone("Pasarela · táctica",fixed,0,{4,2,0},2,6,2);
    items.back().zone->surface=base.space.supports[2].id;
    Scene demo(base.id(),std::move(items));demo.space=base.space;demo.shows=base.shows;return demo;
}
Uuid drawZones(const Scene& scene,QMatrix4x4 vp,QSize size,QPainter* painter,QPointF click,
               const std::unordered_set<Uuid>& hidden,const std::unordered_set<Uuid>& selected,bool debug){
    for(auto& e:scene.entities())if(e.zone&&(debug||(e.zone->guide&&!hidden.count(e.id)))){
        auto& z=*e.zone;
        auto matrix=vp*QMatrix4x4(scene.worldMatrix(e.id).data());
        auto point=[&](QPointF v,double h)->std::optional<QPointF>{
            auto q=matrix*QVector4D(v.x(),h,v.y(),1);
            if(q.w()<=0||std::abs(q.z())>q.w())return {};
            return QPointF((1+q.x()/q.w())*.5*size.width(),(1-q.y()/q.w())*.5*size.height());
        };
        auto center=point({},0);
        auto poly=outline(z);
        bool pick=selected.count(e.id);
        QColor color=pick?"#ffcd66":z.enabled?"#be93ff":"#8895a7";
        if(painter){painter->save();painter->setPen(QPen(color,pick?2:1,Qt::DashLine));}
        auto line=[&](auto a,auto b){
            if(!a||!b)return false;
            if(painter){painter->drawLine(*a,*b);return false;}
            auto v=*b-*a;double norm=QPointF::dotProduct(v,v);
            return norm>0&&QLineF(click,*a+v*std::clamp(QPointF::dotProduct(click-*a,v)/norm,0.,1.)).length()<4;
        };
        for(int i=0;i<poly.size();i++){
            auto a=poly[i],b=poly[(i+1)%poly.size()];
            if(line(point(a,0),point(b,0)))return e.id;
            if(pick||z.shape==3){
                double h=z.height*.5;
                if(line(point(a,h),point(b,h))||line(point(a,-h),point(b,-h))||
                   ((z.shape!=1||i%8==0)&&line(point(a,h),point(a,-h))))return e.id;
            }
        }
        if(center){
            QRectF rect(*center+QPointF(-88,-26),QSizeF(176,21));
            if(!painter&&rect.contains(click))return e.id;
            if(painter){
                painter->fillRect(rect,QColor("#19152b"));
                painter->drawText(rect,Qt::AlignCenter,painter->fontMetrics().elidedText(text(e.name)+" · "+QString::number(z.priority),Qt::ElideRight,172));
            }
        }
        if(painter)painter->restore();
    }
    return {};
}
}
