#include "RampInspector.h"
#include "Viewport.h"
#include "grid/Preparation.h"
#include <QtWidgets>
#include <cmath>

namespace en {
namespace {
Point middle(Point a,Point b){return {(a[0]+b[0])/2,a[1],(a[2]+b[2])/2};}
double span(Point a,Point b){return std::hypot(b[0]-a[0],b[2]-a[2]);}
double angle(Point a,Point b){return std::atan2(b[2]-a[2],b[0]-a[0])*180/std::acos(-1.);}
Point offset(Point a,double distance,double degrees){
    auto d=std::remainder(degrees,360.);
    auto t=d*std::acos(-1.)/180;
    double x=std::abs(d)==90?0:std::cos(t),z=d==0||std::abs(d)==180?0:std::sin(t);
    return {a[0]+distance*x,a[1],a[2]+distance*z};
}
}
void RampInspector::editExisting(Viewport& v){
    if(v.dragging())return;
    const auto& scene=v.scene_;
    struct Item {Support source;Point start,end;double width;bool across;};
    std::vector<Item> items;
    int preferred=0;
    for(auto& s:scene.space.supports){
        if(s.points.size()!=4||v.hidden_.count(s.anchor)||(!v.filterLevel.empty()&&s.level!=v.filterLevel))continue;
        auto ring=evaluated(scene,s).points;
        bool across=ring[0][1]==ring[3][1];
        auto& b=ring[across?3:1];auto& c=ring[across?1:3];
        if(ring[0][1]!=b[1]||ring[2][1]!=c[1]||ring[0][1]==c[1])continue;
        auto a=middle(ring[0],b),d=middle(c,ring[2]);
        if(!(span(a,d)>0&&span(ring[0],b)>0))continue;
        if(s.id==v.support_||(!s.anchor.empty()&&s.anchor==v.selected_))preferred=int(items.size());
        items.push_back({s,a,d,span(ring[0],b),across});
    }
    if(items.empty()){
        QMessageBox::information(&v,"Editar rampa","Se necesita una superficie inclinada de cuatro vértices con dos extremos horizontales.");
        return;
    }
    v.setBrush(Viewport::Brush::Select);
    QDialog dialog(&v);
    dialog.setWindowTitle("Editar rampa");dialog.setObjectName("editRampDialog");
    auto layout=new QVBoxLayout(&dialog);
    auto title=new QLabel("RAMPA   ·   Vista previa en metros");
    title->setStyleSheet("color:#7ee5d4;font-weight:bold;padding:6px");
    layout->addWidget(title);
    auto pick=new QComboBox;pick->setObjectName("editRampSurface");
    for(auto& item:items)pick->addItem(QString::fromStdString(item.source.name+" · "+item.source.id.substr(0,8)));
    pick->setCurrentIndex(preferred);layout->addWidget(pick);
    auto form=new QFormLayout;layout->addLayout(form);
    auto fixed=new QComboBox;fixed->setObjectName("editRampFixed");
    fixed->addItems({"Inicio","Fin"});form->addRow("Centro fijo",fixed);
    enum Input {Start,End,Run,WidthM,Slope,Yaw,Total};
    std::array<QLineEdit*,Total> inputs{};
    const QStringList labels={"Altura inicial Y","Altura final Y","Longitud horizontal","Ancho","Inclinación (°)","Orientación (°)"};
    const QStringList names={"Start","End","Length","Width","Slope","Direction"};
    for(int i=0;i<Total;i++){
        auto field=inputs[i]=new QLineEdit;
        field->setObjectName("editRamp"+names[i]);
        form->addRow(labels[i],field);
    }
    auto note=new QLabel;note->setWordWrap(true);note->setMinimumWidth(320);
    note->setStyleSheet("color:#ffcf86;padding:5px");layout->addWidget(note);
    auto report=new QLabel;report->setObjectName("editRampReport");report->setWordWrap(true);
    report->setMinimumWidth(320);layout->addWidget(report);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Apply|QDialogButtonBox::Cancel);
    auto apply=buttons->button(QDialogButtonBox::Apply);apply->setText("Aplicar");apply->setObjectName("applyRamp");
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    layout->addWidget(buttons);
    connect(apply,&QPushButton::clicked,&dialog,&QDialog::accept);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    auto put=[&](Input which,double value){
        QSignalBlocker block(inputs[which]);
        inputs[which]->setText(QString::number(value,'g',17));inputs[which]->setCursorPosition(0);
    };
    auto preview=[&](int changed){
        auto& item=items.at(pick->currentIndex());
        bool pinEnd=fixed->currentIndex()==1;
        auto pin=pinEnd?item.end:item.start;
        inputs[Start]->setReadOnly(!pinEnd);inputs[End]->setReadOnly(pinEnd);
        inputs[Start]->setEnabled(pinEnd);inputs[End]->setEnabled(!pinEnd);
        put(pinEnd?End:Start,pin[1]);
        v.draft.reset();apply->setEnabled(false);
        auto read=[&](Input which){
            bool ok=false;auto value=inputs[which]->text().trimmed().replace(',','.').toDouble(&ok);
            if(!ok||!std::isfinite(value))throw std::invalid_argument("Completá los valores numéricos.");
            return value;
        };
        try{
            double run=read(Run),width=read(WidthM),yaw=read(Yaw);
            if(run<=0||width<=0)throw std::invalid_argument("Longitud y ancho deben ser positivos.");
            if(changed==Slope){
                auto degrees=read(Slope);
                if(std::abs(degrees)>=90)throw std::invalid_argument("La inclinación debe estar entre −90° y 90°.");
                auto rise=run*std::tan(degrees*std::acos(-1.)/180);
                put(pinEnd?Start:End,pin[1]+(pinEnd?-rise:rise));
            }
            double y0=read(Start),y1=read(End);
            if(changed!=Slope)put(Slope,std::atan2(y1-y0,run)*180/std::acos(-1.));
            if(y0==y1)throw std::invalid_argument("Una rampa requiere alturas distintas.");
            auto world=evaluated(scene,item.source);
            bool resize=run!=span(item.start,item.end)||width!=item.width||yaw!=angle(item.start,item.end);
            if(resize){
                auto other=offset(pin,pinEnd?-run:run,yaw);
                other[1]=pinEnd?y0:y1;
                auto shape=ramp(pinEnd?other:pin,pinEnd?pin:other,width,nullptr);
                // Retain the original winding and start/end indexing.
                auto old=world.points;
                auto area=[](const Ring& r){
                    return (r[1][0]-r[0][0])*(r[3][2]-r[0][2])-(r[1][2]-r[0][2])*(r[3][0]-r[0][0]);
                };
                if(!item.across)std::swap(shape[1],shape[3]);
                if((area(shape)>0)!=(area(old)>0)){
                    std::swap(shape[0],shape[item.across?3:1]);
                    std::swap(shape[2],shape[item.across?1:3]);
                }
                world.points=shape;
            }else for(auto& p:world.points)p[1]=p[1]==item.start[1]?y0:y1;
            world.anchor.clear();
            auto edited=attached(scene,world,item.source.anchor);
            edited.edited=true;
            // Never adjust a region silently or change a neighbour.
            edited.cuts=item.source.cuts;
            auto actual=evaluated(scene,edited).points;
            auto pivot=pinEnd?middle(actual[2],actual[item.across?1:3]):middle(actual[0],actual[item.across?3:1]);
            if(pivot!=pin)throw std::invalid_argument("El centro fijo no es representable. Revisá la orientación o las medidas.");
            auto trial=scene;
            for(auto& s:trial.space.supports)if(s.id==edited.id)s=edited;
            validate(trial);
            bool certified=false;
            for(auto& proof:grid::prepareCertified(trial,"preview",{1,1}))
                if(proof.owner.surface==edited.id)certified=proof.ready();
            report->setText(certified?"Vista previa válida · Comprobá las conexiones al aplicar.":
                                      "Plano sin certificación completa. El paso puede quedar bloqueado.");
            report->setStyleSheet("color:#9ce9db");
            if((resize||y0!=item.start[1]||y1!=item.end[1])&&edited.points!=item.source.points)apply->setEnabled(true);
            v.draft=edited;
        }catch(const std::exception& e){
            report->setStyleSheet("color:#ffa48a");report->setText(QString::fromUtf8(e.what()));
        }
        v.update();
    };
    auto load=[&]{
        auto& item=items.at(pick->currentIndex());
        put(Start,item.start[1]);put(End,item.end[1]);put(Run,span(item.start,item.end));
        put(WidthM,item.width);put(Yaw,angle(item.start,item.end));
        note->setText(item.source.anchor.empty()?"La guía amarilla muestra el apoyo. Orientación 0° hacia +X.":
            "Editás solo el apoyo asociado. La figura visual no cambia y puede dejar de coincidir con la rampa.");
        preview(-1);
    };
    for(int i=0;i<Total;i++)connect(inputs[i],&QLineEdit::textChanged,&dialog,[&,i]{preview(i);});
    connect(pick,&QComboBox::currentIndexChanged,&dialog,load);
    connect(fixed,&QComboBox::currentIndexChanged,&dialog,[&]{preview(-1);});
    load();dialog.adjustSize();
    auto screen=v.screen()->availableGeometry();
    dialog.move(std::max(screen.left(),screen.right()-dialog.width()-22),screen.center().y()-dialog.height()/2);
    bool ok=dialog.exec()==QDialog::Accepted&&apply->isEnabled();
    auto edited=v.draft;v.draft.reset();v.update();
    if(ok&&edited)v.publishSupport(*edited);
}

RampInspector::RampInspector(Viewport& view):v(view){
    setObjectName("rampInspector");setFixedWidth(314);setWidgetResizable(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto body=new QWidget;setWidget(body);
    body->setObjectName("rampBody");
    body->setStyleSheet(R"(
        #rampBody {background:#202633;}
        QLineEdit,QComboBox,QPushButton {padding:4px;background:#151d2b;color:#e2e7f2;border:1px solid #465570;border-radius:4px;}
        QComboBox QAbstractItemView {background:#192335;selection-background-color:#305888;}
        QLineEdit:focus {border-color:#78cbff;}
        QPushButton:hover {background:#345075;}
        QPushButton:disabled {color:#788499;}
        QPushButton#rampAccept:enabled {background:#215fa1;}
    )");
    auto box=new QVBoxLayout(body);box->setSpacing(5);
    auto label=[&](QString s,QString color){
        auto l=new QLabel(s);l->setWordWrap(true);l->setStyleSheet("font-weight:bold;color:"+color);
        l->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Minimum);box->addWidget(l);return l;
    };
    label("Rampa por borde","#ffffff")->setStyleSheet("font-size:16px;font-weight:bold;");
    hint=label("","#afcfff");
    auto menu=[&](QString id,int type){
        auto w=new QComboBox;w->setObjectName(id);
        w->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);box->addWidget(w);
        connect(w,&QComboBox::highlighted,this,[this](int i){highlighted=i-1;v.update();});
        connect(w->view()->selectionModel(),&QItemSelectionModel::currentChanged,this,[this]{v.update();});
        connect(w,&QComboBox::activated,this,[this,type](int i){if(i>0)choose(type,i-1);});
        return w;
    };
    auto field=[&](Field f,QString id){
        auto w=new QLineEdit;fields[f]=w;w->setObjectName("ramp"+id);
        w->setMinimumWidth(20);w->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
        connect(w,&QLineEdit::editingFinished,this,[this,w,f]{if(w->isModified()){w->setModified(false);edit(f);}});
        return w;
    };
    auto pair=[&](QString title,Field x,Field z,QString id){
        auto row=new QHBoxLayout;box->addLayout(row);
        row->addWidget(new QLabel(title+" X"));row->addWidget(field(x,id+"X"),1);
        row->addWidget(new QLabel("Z"));row->addWidget(field(z,id+"Z"),1);
    };
    label("1   Borde inicial · metros","#ffdc66");
    startEdge=menu("rampSource",0);pair("A",AX,AZ,"A");pair("B",BX,BZ,"B");
    auto first=new QFormLayout;box->addLayout(first);
    first->addRow("Altura inicial Y",field(StartY,"StartY"));
    first->addRow("Ancho",field(Width,"Width"));
    first->addRow("Ángulo A → B (°)",field(Bearing,"Bearing"));
    label("2   Recorrido horizontal","#66e1ff");
    endEdge=menu("rampTarget",1);
    pair("Centro",CX,CZ,"C");
    auto last=new QFormLayout;box->addLayout(last);
    last->addRow("Longitud",field(Length,"Length"));
    last->addRow("Dirección (°)",field(Direction,"Direction"));
    label("3   Altura del extremo","#66e1ff");
    height=menu("rampHeight",2);
    auto y=new QFormLayout;box->addLayout(y);y->addRow("Altura final Y",field(EndY,"EndY"));
    report=label("","#bcead7");report->setObjectName("rampReport");
    auto buttons=new QHBoxLayout;box->addLayout(buttons);
    auto cancel=new QPushButton("Cancelar");buttons->addWidget(cancel);
    accept=new QPushButton("Crear rampa");accept->setObjectName("rampAccept");buttons->addWidget(accept);
    connect(cancel,&QPushButton::clicked,this,[this]{v.setBrush(Viewport::Brush::Select);});
    connect(accept,&QPushButton::clicked,this,[this]{commit();});
    box->addStretch();
}
void RampInspector::clear(){
    exactEnd.reset();highlighted=-1;v.draft.reset();accept->setEnabled(false);
    for(auto f:fields){f->clear();f->setModified(false);}
    for(auto w:{startEdge,endEdge,height})w->setCurrentIndex(0);
    report->clear();hint->setText("Marcá A y B o elegí un borde existente.");
}
void RampInspector::highlight(QPainter& p)const{
    if(highlighted<0||size_t(highlighted)>=edges.size())return;
    if(!startEdge->view()->isVisible()&&!endEdge->view()->isVisible()&&!height->view()->isVisible())return;
    auto& e=edges[highlighted];
    auto q=v.screenRing({e.a,e.b});
    if(q.size()!=2)return;
    p.save();
    p.setPen(QPen(QColor("#111928"),8));p.drawPolyline(q);
    p.setPen(QPen(QColor("#ff9b47"),5));p.drawPolyline(q);
    p.setBrush(QColor("#ffe4b5"));
    for(auto a:q)p.drawEllipse(a,6,6);
    p.restore();
}
void RampInspector::begin(){
    clear();edges.clear();
    for(auto w:{startEdge,endEdge,height})w->clear();
    startEdge->addItem("Tomar borde inicial…");endEdge->addItem("Encajar en borde final…");height->addItem("Copiar solo la altura de…");
    int count=0;
    for(auto& s:v.scene_.space.supports){
        ++count;
        if(!v.filterLevel.empty()&&s.level!=v.filterLevel)continue;
        auto ring=evaluated(v.scene_,s).points;
        for(size_t i=0;i<ring.size();++i){
            auto a=ring[i],b=ring[(i+1)%ring.size()];
            if(a[1]!=b[1])continue;
            edges.push_back({a,b});
            auto name=QString("%1 · %2 · B%3 · Y %4").arg(count).arg(QString::fromStdString(s.name).left(15)).arg(i+1).arg(a[1]);
            auto desc=QString("X/Z (%1, %2) → (%3, %4)").arg(a[0]).arg(a[2]).arg(b[0]).arg(b[2]);
            for(auto w:{startEdge,endEdge,height}){
                w->addItem(name);w->setItemData(w->count()-1,desc,Qt::ToolTipRole);
            }
        }
    }
    planeChanged(true);sync();
}
void RampInspector::planeChanged(bool last){
    if(last){
        ownHeight=false;
        finalHeight=v.end_.height;
        for(auto& f:v.scene_.space.floors)if(v.end_.level==f.id)finalHeight=f.height;
        if(auto s=v.findSupport(v.end_.surface))finalHeight=evaluated(v.scene_,*s).points.front()[1];
        if(v.path_.size()==3)v.path_[2][1]=finalHeight;
        exactEnd.reset();endEdge->setCurrentIndex(0);height->setCurrentIndex(0);
    }
    sync();
}
void RampInspector::showValues(const Ring& r){
    auto set=[&](Field f,double x){
        auto w=fields[f];
        if(w->isModified())return;
        w->setText(QString::number(x,'g',17));w->setCursorPosition(0);
    };
    for(int i=0;i<Count;++i){
        auto w=fields[i];w->setEnabled(i==EndY||(!r.empty()&&(i==AX||i==AZ||i==StartY||r.size()>=2)));
        if(!w->isModified())w->setText({});
    }
    set(EndY,finalHeight);
    if(r.empty())return;
    set(AX,r[0][0]);set(AZ,r[0][2]);set(StartY,r[0][1]);
    if(r.size()<2)return;
    set(BX,r[1][0]);set(BZ,r[1][2]);set(Width,span(r[0],r[1]));set(Bearing,angle(r[0],r[1]));
    if(r.size()<3)return;
    auto m=middle(r[0],r[1]);
    set(CX,r[2][0]);set(CZ,r[2][2]);set(EndY,r[2][1]);
    set(Length,span(m,r[2]));set(Direction,angle(m,r[2]));
}
void RampInspector::fail(QString why){
    v.draft.reset();accept->setEnabled(false);v.update();
    report->setStyleSheet("color:#ff998c;");report->setText(why);
}
void RampInspector::build(Point c){
    auto a=v.path_[0],b=v.path_[1],m=middle(a,b);
    Point d=a,e=b;
    for(int i:{0,2}){d[i]+=c[i]-m[i];e[i]+=c[i]-m[i];}
    d[1]=e[1]=c[1];
    if(exactEnd){d=exactEnd->a;e=exactEnd->b;}
    try{
        if(a[1]!=b[1])throw std::invalid_argument("El borde inicial debe ser horizontal.");
        if(a[1]==c[1])throw std::invalid_argument("Indicá una altura final diferente.");
        Support ramp{"preview",{},{},"Rampa","manual",{a,d,e,b},{}};
        validateShape(ramp,true);
        v.draft=ramp;
        double slope=std::atan2(std::abs(c[1]-a[1]),std::abs((b[0]-a[0])*(c[2]-m[2])-(b[2]-a[2])*(c[0]-m[0]))/span(a,b))*180/std::acos(-1.);
        report->setStyleSheet("color:#bcead7;");
        report->setText(QString("Pendiente %1° · %2").arg(slope,0,'g',8).arg(slope>45?"Supera el perfil inicial":"0° de dirección = +X"));
        accept->setEnabled(v.path_.size()==3);
        v.update();
    }catch(const std::exception& e){fail(QString::fromUtf8(e.what()));}
}
void RampInspector::sync(){
    auto& r=v.path_;
    showValues(r);
    hint->setText(r.empty()?"Marcá A y B o elegí un borde existente.":r.size()==1?"Marcá B para fijar el ancho.":
        r.size()==2?"Marcá el centro final o elegí un borde de llegada.":"Revisá la vista previa y confirmá.");
    if(r.size()==3)build(r[2]);
    else fail({});
}
void RampInspector::preview(Point p){
    if(ownHeight||v.end_.surface.empty())p[1]=finalHeight;
    build(p);showValues({v.path_[0],v.path_[1],p});
}
void RampInspector::click(Point p){
    auto& r=v.path_;
    if(r.size()<2){
        if(!r.empty()&&(r.front()[1]!=p[1]||!span(r.front(),p))){fail("Elegí otro punto a la misma cota.");return;}
        r.push_back(p);
    }else{
        if(ownHeight||v.end_.surface.empty())p[1]=finalHeight;
        finalHeight=p[1];exactEnd.reset();endEdge->setCurrentIndex(0);
        r.resize(3);r[2]=p;
    }
    v.cursor3_.reset();sync();
}
void RampInspector::choose(int type,int i){
    if(i<0||size_t(i)>=edges.size())return;
    Edge edge=edges[i];auto& r=v.path_;
    if(type==0){
        r={edge.a,edge.b};exactEnd.reset();endEdge->setCurrentIndex(0);
    }else if(type==2){
        finalHeight=edge.a[1];ownHeight=true;
        if(r.size()==3)r[2][1]=finalHeight;
        exactEnd.reset();endEdge->setCurrentIndex(0);
    }else{
        if(r.size()<2){endEdge->setCurrentIndex(0);fail("Fijá primero el borde inicial.");return;}
        auto same=[&]{
            auto delta=[](double u,double v){
                double d=u-v,t=d-u;
                return std::make_pair(d,(u-(d-t))-(v+t));
            };
            for(int k:{0,2})if(delta(r[1][k],r[0][k])!=delta(edge.b[k],edge.a[k]))return false;
            return true;
        };
        if(!same())std::swap(edge.a,edge.b);
        if(!same()){
            endEdge->setCurrentIndex(0);fail("Se necesita un borde paralelo del mismo ancho. Podés copiar solo la altura.");return;
        }
        r.resize(3);r[2]=middle(edge.a,edge.b);
        finalHeight=edge.a[1];ownHeight=true;exactEnd=edge;height->setCurrentIndex(0);
    }
    v.cursor3_.reset();sync();v.setFocus();
}
void RampInspector::edit(Field field){
    auto& r=v.path_;
    bool ok=false;
    double value=fields[field]->text().trimmed().replace(',','.').toDouble(&ok);
    if(!ok||!std::isfinite(value)||((field==Width||field==Length)&&value<=0)){
        fail("Revisá el valor ingresado.");return;
    }
    exactEnd.reset();endEdge->setCurrentIndex(0);
    if(field==EndY){
        finalHeight=value;ownHeight=true;height->setCurrentIndex(0);
        if(r.size()==3)r[2][1]=value;
    }else if(!r.empty()&&field<=Bearing){
        startEdge->setCurrentIndex(0);
        if(field==StartY){r[0][1]=value;if(r.size()>1)r[1][1]=value;}
        else if(field==AX||field==AZ)r[0][field==AX?0:2]=value;
        else if(r.size()>1){
            if(field==BX||field==BZ)r[1][field==BX?0:2]=value;
            else r[1]=offset(r[0],field==Width?value:span(r[0],r[1]),field==Bearing?value:angle(r[0],r[1]));
        }
    }else if(r.size()>=2){
        auto m=middle(r[0],r[1]);
        if(r.size()==2){
            auto c=offset(m,1,angle(r[0],r[1])-90);c[1]=finalHeight;r.push_back(c);
        }
        if(field==CX||field==CZ)r[2][field==CX?0:2]=value;
        else{
            r[2]=offset(m,field==Length?value:span(m,r[2]),field==Direction?value:angle(m,r[2]));
            r[2][1]=finalHeight;
        }
    }
    sync();
}
void RampInspector::back(){
    if(!v.path_.empty())v.path_.pop_back();
    exactEnd.reset();endEdge->setCurrentIndex(0);startEdge->setCurrentIndex(0);v.cursor3_.reset();sync();
}
void RampInspector::commit(){
    if(!v.draft||!accept->isEnabled()||v.path_.size()!=3)return;
    auto s=*v.draft;s.id=QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();
    try{
        Scene sample(v.scene_.id(),{});sample.space.supports.push_back(s);
        auto proof=grid::prepareCertified(sample,"preview",{1,1});
        if(proof.empty()||!proof.front().ready()){
            fail("Plano sin certificar. Revisá los extremos o elegí un borde compatible.");return;
        }
        v.publishSupport(s);
    }catch(const std::exception& e){fail(QString::fromUtf8(e.what()));}
}
}
