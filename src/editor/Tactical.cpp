#include "Tactical.h"
#include "Viewport.h"
#include "grid/Access.h"
#include <QtWidgets>
#include <cmath>
#include <future>

namespace en {
Scene tacticalDemo(){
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
        if(!snapshot)return;
        if(stop)*stop=true;
        snapshot.reset();data.reset();
        surface->clear();surface->addItem("Todas las superficies");
        status->setText("Cambios pendientes · Regenerá la cuadrícula.");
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
        current();
        if(!worker.valid() || worker.wait_for(std::chrono::seconds(0))!=std::future_status::ready)return;
        generateButton->setText("Regenerar");
        generateButton->setEnabled(true);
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
            visible->setChecked(true);
            clearSelection();
        }catch(const std::exception& e){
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
            details=reason+"\n"+details+"\nÁrea restringida (m²)  "+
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
        QTimer::singleShot(0,this,[this]{ensureWidgetVisible(info,0,10);});
        view.update();
    }
    void render(QPainter*,QPointF,std::vector<Hit>*);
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
        connect(visible,&QCheckBox::toggled,this,[this]{view.update();});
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
        label("Compatibilidad de personaje sin evaluar","color:#ffc979;font-weight:bold");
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
        auto demo=new QPushButton("Abrir ejemplo en otra ventana");
        connect(demo,&QPushButton::clicked,this,[this]{
            if(!QProcess::startDetached(QCoreApplication::applicationFilePath(),{"--demo-tactica"}))
                status->setText("No se pudo abrir el ejemplo.");
        });
        box->insertWidget(2,demo);box->addStretch();
        connect(&timer,&QTimer::timeout,this,[this]{refresh();});timer.start(80);
    }
    void run() override {
        if(worker.valid()){
            invalidate();generateButton->setEnabled(false);
            status->setText("Cancelada · Sin resultados vigentes.");return;
        }
        invalidate();
        if(scene.space.supports.empty()){
            status->setText("No hay apoyos. Dibujá una superficie o abrí el ejemplo.");return;
        }
        auto effective=resolvePrecise({Settings{side->value(),ox->value(),oz->value(),angle->value(),
                                     Policy(policy->currentIndex()),minimum->value()/100}},Declaration::inherited());
        if(!effective.context){status->setText("Configuración no evaluable.");return;}
        snapshot=std::make_shared<Scene>(scene);projectId=project;
        stop=std::make_shared<std::atomic_bool>(false);
        auto revision=++serial;
        generateButton->setText("Cancelar");status->setText("Generando…");
        try{
            worker=std::async(std::launch::async,[copy=snapshot,flag=stop,frame=*effective.context,
                                               id=projectId,revision]{
                auto input=prepareCertified(*copy,id.empty()?"temporary":id,{revision,revision});
                Limits limits;limits.candidates=12000;
                auto result=generate(frame,input,*flag,limits);
                auto access=assess(input,result,*flag);
                return Preview{frame,std::move(input),std::move(result),std::move(access)};
            });
        }catch(const std::exception&){invalidate();generateButton->setText("Generar");status->setText("No se pudo iniciar el cálculo.");}
    }
    void draw(QPainter& p) override {
        if(isVisible() && visible->isChecked() && current() && data)render(&p,{},nullptr);
    }
    bool pick(QPointF point) override {
        if(!isVisible()||!selection->isChecked()||!visible->isChecked()||!current()||!data)return false;
        std::vector<Hit> hits;
        render(nullptr,point,&hits);
        if(hits.empty()){clearSelection();return true;}
        size_t next=0;
        for(size_t i=0;i<hits.size();++i)
            if(selected && *selected==hits[i].cell->key)next=(i+1)%hits.size();
        showCell(*hits[next].cell,hits[next].name);
        if(hits.size()>1)info->setText(info->text()+QString("\nPiso %1 de %2 · Clic para alternar").arg(next+1).arg(hits.size()));
        return true;
    }
};

// Projection is display-only. Never use screen polygons to decide coverage.
void Panel::render(QPainter* painter,QPointF click,std::vector<Hit>* hits){
    const auto& frame=data->frame;
    const double radians=frame.signedDegrees()*std::acos(-1.)/180.;
    const double a=frame.side()*std::cos(radians)/2,b=frame.side()*std::sin(radians)/2;
    if(painter){painter->save();painter->setRenderHint(QPainter::Antialiasing);}
    for(auto& layer:data->result.layers){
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
            if(!matches(c))continue;
            auto& access=accessFor(c);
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
                if(!matches(c))continue;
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
    return new Panel(view,scene,project);
}
} // namespace en
