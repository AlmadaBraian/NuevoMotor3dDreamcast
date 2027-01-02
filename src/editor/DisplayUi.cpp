#include "DisplayUi.h"
#include "Viewport.h"
namespace en {
namespace {
class Guides final:public QWidget {
public:
    ScreenProfile p;
    bool action=false,ui=false;
    explicit Guides(QWidget* parent):QWidget(parent){setAttribute(Qt::WA_TransparentForMouseEvents);}
    void paintEvent(QPaintEvent*)override{
        QPainter painter(this);
        for(int i:{0,4})if(i?ui:action){
            auto r=p.safe(rect(),i).adjusted(0,0,-1,-1);
            painter.setPen(QPen(i?QColor("#ffd34f"):QColor("#36ffe6"),2,i?Qt::DashLine:Qt::SolidLine));
            painter.drawRect(r);
        }
    }
};
}
ScreenHost::ScreenHost(Viewport* v):view(v){
    setAutoFillBackground(true);auto pal=palette();pal.setColor(QPalette::Window,Qt::black);setPalette(pal);
    v->setParent(this);v->setMinimumSize(1,1);guides=new Guides(v);
    setMinimumSize(100,80);setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
}
void ScreenHost::apply(const ScreenProfile* p,bool action,bool ui){
    if(p)profile=*p;else profile.reset();
    auto g=static_cast<Guides*>(guides);g->action=action;g->ui=ui;
    if(p)g->p=*p;else g->p.margins.fill(0);
    arrange();
}
void ScreenHost::arrange(){
    auto area=profile?profile->frame(size()):rect();
    if(profile&&referenceSize){
        // Correct non-square pixels before limiting the presentation to the reference raster.
        auto h=std::max(1,qRound(profile->height/devicePixelRatioF()));
        QSize limit(std::min(width(),std::max(1,qRound(h*profile->aspect()))),std::min(height(),h));
        area=profile->frame(limit).translated((width()-limit.width())/2,(height()-limit.height())/2);
    }
    if(area.isEmpty())return;
    view->frameScale=profile?profile->scale(double(area.width())/area.height()):1;
    view->setGeometry(area);
    auto r=view->rect();auto h=profile?profile->safe(r,4):r;
    view->hudMargins=QMargins(h.left(),h.top(),r.right()-h.right(),r.bottom()-h.bottom());
    guides->setGeometry(r);guides->raise();guides->update();view->update();
}
void playDisplay(QVBoxLayout* layout,Viewport* view,const Displays& profiles){
    auto row=new QHBoxLayout;layout->addLayout(row);row->setContentsMargins(12,0,12,3);
    auto box=new QComboBox;box->setObjectName("gameProfile");box->addItem("Ajustar a ventana");
    for(auto& p:profiles.list)box->addItem(p.name);
    box->setCurrentIndex(profiles.active+1);box->setFocusPolicy(Qt::NoFocus);
    auto info=new QLabel;auto safe=new QCheckBox("Guías seguras");safe->setFocusPolicy(Qt::NoFocus);
    auto raster=new QCheckBox("Limitar a resolución de referencia");raster->setFocusPolicy(Qt::NoFocus);
    raster->setToolTip("Limita la altura física y corrige la proporción del píxel. Reduce el encuadre si la ventana es menor.");
    row->addWidget(new QLabel("Pantalla"));row->addWidget(box);row->addWidget(info);row->addStretch();row->addWidget(raster);row->addWidget(safe);
    auto host=new ScreenHost(view);layout->addWidget(host,1);
    auto update=[=]{
        auto i=box->currentIndex()-1;auto p=i<0?nullptr:&profiles.list.at(i);
        raster->setEnabled(p);host->referenceSize=raster->isChecked();
        host->apply(p,safe->isChecked(),safe->isChecked());
        info->setText(p?QString("%1 × %2 · %3:%4 · %5").arg(p->width).arg(p->height).arg(p->x).arg(p->y).arg(p->platform):"");
        view->setFocus();
    };
    QObject::connect(box,&QComboBox::currentIndexChanged,host,update);
    QObject::connect(raster,&QCheckBox::toggled,host,update);
    QObject::connect(safe,&QCheckBox::toggled,host,update);update();
}
void displayPage(QTabWidget* tabs,Displays& data,const Scene& scene,ScreenHost* a,ScreenHost* b,std::function<void(int)> refresh){
    auto area=new QScrollArea;area->setWidgetResizable(true);tabs->addTab(area,"Visualización");
    auto w=new QWidget;area->setWidget(w);auto f=new QFormLayout(w);f->setRowWrapPolicy(QFormLayout::WrapLongRows);
    auto note=[&](QString s){auto l=new QLabel(s);l->setWordWrap(true);l->setTextFormat(Qt::PlainText);f->addRow(l);return l;};
    note("Perfiles del proyecto · resolución de referencia. La ventana usa sus píxeles disponibles. Dreamcast y CRT son simulaciones de encuadre.");
    auto pick=new QComboBox;pick->setObjectName("profileA");f->addRow("Editar perfil A",pick);
    auto start=new QComboBox;start->setObjectName("startProfile");f->addRow("Al ejecutar F5",start);
    auto copy=new QPushButton("Duplicar como perfil personalizado");f->addRow(copy);
    auto name=new QLineEdit;auto platform=new QLineEdit;f->addRow("Nombre único",name);f->addRow("Plataforma",platform);
    auto pair=[&](QString label){
        auto h=new QHBoxLayout;f->addRow(label,h);std::array<QSpinBox*,2> v;
        for(auto& n:v){n=new QSpinBox;n->setRange(1,16384);h->addWidget(n);}return v;
    };
    auto size=pair("Resolución · píxeles");auto ratio=pair("Pantalla · ancho / alto");
    auto policy=new QComboBox;policy->setObjectName("framePolicy");
    policy->addItems({"Conservar vertical","Conservar horizontal","Incluir referencia completa","Bandas negras","Recortar para llenar"});
    f->addRow("Encuadre",policy);
    auto ref=pair("Referencia · ancho / alto");
    auto info=note("");
    auto action=new QCheckBox("Acción · turquesa");auto ui=new QCheckBox("Interfaz · amarillo");
    f->addRow(action,ui);
    auto more=new QCheckBox("Avanzado · márgenes por borde (%)");f->addRow(more);
    auto panel=new QWidget;auto grid=new QGridLayout(panel);panel->hide();f->addRow(panel);
    QObject::connect(more,&QCheckBox::toggled,panel,&QWidget::setVisible);
    std::array<QSpinBox*,8> m;
    grid->addWidget(new QLabel("Acción"),0,1);grid->addWidget(new QLabel("Interfaz"),0,2);
    for(int i=0;i<8;++i){
        if(i<4)grid->addWidget(new QLabel(QStringList{"Izquierda","Superior","Derecha","Inferior"}[i]),i+1,0);
        m[i]=new QSpinBox;m[i]->setRange(0,49);grid->addWidget(m[i],1+i%4,1+i/4);
    }
    auto other=new QComboBox;other->setObjectName("profileB");auto camera=new QComboBox;
    camera->addItem("Misma cámara",-1);
    for(int i=0;i<int(scene.entities().size());++i)if(scene.entities()[i].camera)camera->addItem(QString::fromStdString(scene.entities()[i].name),i);
    if(a){f->addRow("Comparar debajo · B",other);f->addRow("Cámara B",camera);}
    else{camera->setParent(w);other->setParent(w);camera->hide();other->hide();}
    if(a){
        auto timer=new QTimer(area);timer->setSingleShot(true);
        QObject::connect(timer,&QTimer::timeout,area,[=]{refresh(camera->currentData().toInt());});
        a->resized=b->resized=[timer]{timer->start(70);};
    }
    auto show=[=,&data]{
        if(pick->currentIndex()<0)return;
        auto p=data.list.at(pick->currentIndex());
        try{Displays::read(data.encode());}
        catch(const std::exception& ex){info->setText(QString::fromUtf8(ex.what()));return;}
        info->setText(QString("Píxel %1:1 · pantalla %2:1. El encuadre horizontal, la región, las bandas y el recorte usan la referencia centrada.").arg(p.pixel(),0,'f',3).arg(p.aspect(),0,'f',3));
        if(!a)return;
        a->apply(data.active<0&&!area->isVisible()&&!area->property("chosen").toBool()?nullptr:&p,action->isChecked(),ui->isChecked());
        int j=other->currentIndex()-1;b->setVisible(j>=0);
        if(j>=0)b->apply(&data.list.at(j),action->isChecked(),ui->isChecked());
        refresh(camera->currentData().toInt());
    };
    QObject::connect(tabs,&QTabWidget::currentChanged,area,[=](int index){
        if(tabs->widget(index)==area){area->setProperty("chosen",true);show();}
    });
    auto load=[=,&data]{
        w->setProperty("loading",true);
        const auto& p=data.list.at(pick->currentIndex());
        name->setText(p.name);platform->setText(p.platform);size[0]->setValue(p.width);size[1]->setValue(p.height);
        ratio[0]->setValue(p.x);ratio[1]->setValue(p.y);ref[0]->setValue(p.refX);ref[1]->setValue(p.refY);
        policy->setCurrentIndex(p.policy);for(int i=0;i<8;++i)m[i]->setValue(p.margins[i]);
        w->setProperty("loading",false);show();
    };
    start->addItem("Ajustar a ventana");other->addItem("Sin comparación");
    for(auto& p:data.list)for(auto box:{pick,start,other})box->addItem(p.name);
    start->setCurrentIndex(data.active+1);pick->setCurrentIndex(std::max(0,data.active));load();
    auto edit=[=,&data]{
        if(w->property("loading").toBool())return;
        int i=pick->currentIndex();auto& p=data.list[i];
        p.name=name->text();p.platform=platform->text();p.width=size[0]->value();p.height=size[1]->value();
        p.x=ratio[0]->value();p.y=ratio[1]->value();p.refX=ref[0]->value();p.refY=ref[1]->value();p.policy=policy->currentIndex();
        for(int k=0;k<8;++k)p.margins[k]=m[k]->value();
        pick->setItemText(i,p.name);start->setItemText(i+1,p.name);other->setItemText(i+1,p.name);show();
    };
    for(auto x:w->findChildren<QSpinBox*>())QObject::connect(x,&QSpinBox::valueChanged,w,edit);
    for(auto x:{name,platform})QObject::connect(x,&QLineEdit::textEdited,w,edit);
    QObject::connect(policy,&QComboBox::currentIndexChanged,w,edit);
    QObject::connect(pick,&QComboBox::currentIndexChanged,w,load);
    QObject::connect(start,&QComboBox::currentIndexChanged,w,[&data](int i){data.active=i-1;});
    for(auto x:{action,ui})QObject::connect(x,&QCheckBox::toggled,w,show);
    for(auto x:{other,camera})QObject::connect(x,&QComboBox::currentIndexChanged,w,show);
    QObject::connect(copy,&QPushButton::clicked,w,[=,&data]{
        if(data.list.size()>=64){info->setText("Máximo de 64 perfiles.");return;}
        auto p=data.list.at(pick->currentIndex());p.name=QString("Personalizado %1").arg(data.list.size()+1);
        data.list.append(p);for(auto box:{pick,start,other})box->addItem(p.name);pick->setCurrentIndex(data.list.size()-1);
    });
}
}
