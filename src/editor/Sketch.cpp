#include "MainWindow.h"
#include "TexturePanel.h"
#include "scene/SampleScene.h"
#include "Viewport.h"
#include "RampInspector.h"
#include "scene/Spatial.h"
#include "scene/Figures.h"
#include "grid/Motion.h"
#include "grid/Interior.h"
#include <QtWidgets>
#include <cmath>

namespace en {
namespace {
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
Point diff(Point a,Point b){for(int i=0;i<3;++i)a[i]-=b[i];return a;}
double dot(Point a,Point b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
Point normal(const Ring& ring){
    Point n{};
    for(size_t i=2;i<ring.size();++i){
        auto a=diff(ring[i-1],ring.front()),b=diff(ring[i],ring.front());
        for(int j=0;j<3;++j)n[j]+=a[(j+1)%3]*b[(j+2)%3]-a[(j+2)%3]*b[(j+1)%3];
    }
    return n;
}
Ring& contour(Support& s,int index){return index?s.cuts.at(index-1).points:s.points;}
double widthAt(Point a,Point b,Point p){
    auto d=diff(b,a),r=diff(p,a);
    if(d[0]==0&&d[2]!=0)return 2*std::abs(r[0]);
    if(d[2]==0&&d[0]!=0)return 2*std::abs(r[2]);
    return 2*std::abs(d[0]*r[2]-d[2]*r[0])/std::hypot(d[0],d[2]);
}
}
Ring RampInspector::ramp(Point a,Point b,double width,bool* constructed){
    auto d=diff(b,a);
    double len=std::hypot(d[0],d[2]);
    if(!(len>0&&width>0&&a[1]!=b[1]))throw std::invalid_argument("Revisá distancia, desnivel y ancho");
    double x=d[0]==0?std::copysign(width/2,d[2]):d[2]*width/(2*len);
    double z=d[2]==0?-std::copysign(width/2,d[0]):-d[0]*width/(2*len);
    // Use a common binary unit for both ends when the four independent
    // sums would round differently. This makes opposite edges identical
    // in the stored coordinates, before the user accepts the preview.
    auto prepare=[&](int axis,double& half){
        auto exact=[](double u,double v){
            double s=u+v,t=s-u;
            return (u-(s-t))+(v-t)==0;
        };
        double& u=a[axis];double& v=b[axis];
        if(!half||u==v||(exact(u,half)&&exact(u,-half)&&exact(v,half)&&exact(v,-half)))return;
        int e=0;
        std::frexp(std::max({std::abs(u),std::abs(v),std::abs(half)}),&e);
        double step=std::ldexp(1.,e-std::numeric_limits<double>::digits+1);
        if(!step)throw std::invalid_argument("Ancho fuera de rango");
        for(auto value:{&u,&v,&half})*value=std::round(*value/step)*step;
        if(constructed)*constructed=true;
    };
    prepare(0,x);prepare(2,z);
    return {{a[0]+x,a[1],a[2]+z},{b[0]+x,b[1],b[2]+z},
            {b[0]-x,b[1],b[2]-z},{a[0]-x,a[1],a[2]-z}};
}
const Support* Viewport::findSupport(const Uuid& id)const{
    for(auto& s:scene_.space.supports)if(s.id==id)return &s;
    return nullptr;
}
void Viewport::resetSketch(){
    moving_.reset();path_.clear();cursor3_.reset();conflict_.clear();attachedTo_.clear();update();
    if(brush_==Brush::EdgeRamp&&rampInspector_)rampInspector_->clear();
}
void Viewport::setBrush(Brush mode,figures::Shape shape){
    if(drag_)return;
    cancelPlacement();resetSketch();highlight(-1);
    brush_=mode;profile_=shape;
    if(mode==Brush::Entity||mode==Brush::Select)unsetCursor();
    else setCursor(Qt::CrossCursor);
    emit brushChanged();
}

// Copy a value, not the identity of the destination. Re-anchoring
// replaces the placement instead of wrapping it in another entity.
static bool placeEdge(Scene& scene,const Support& source,int i,const Support& dest,int j,int axis){
    if(source.anchor.empty()||source.anchor==dest.anchor||i<0||j<0)return false;
    const auto& e=scene.entity(source.anchor);
    if(!e.parent.empty()||!e.instance.id.empty()||e.camera||e.zone)return false;
    for(auto& child:scene.entities())if(child.parent==e.id)return false;
    auto t=e.local;
    int along=2-axis;
    if(t.rotationDegrees[axis]!=0||t.rotationDegrees[1]!=0)return false;
    auto a=source.points[i],b=source.points[(i+1)%4];
    if(a[axis]!=b[axis]||a[1]!=b[1])return false;
    Transform target;
    if(!dest.anchor.empty()){
        const auto& other=scene.entity(dest.anchor);
        if(!other.parent.empty())return false;
        target=other.local;
    }
    auto goal=positionOf(target,dest.points[j]);
    for(auto& term:goal.terms)if(term.turns.size()!=1||term.turns[0].axis!=along)return false;
    goal.base[along]=t.position[along];
    a[along]=0;goal.pivot=a;
    t.constructed=goal;refreshPosition(t);
    scene.setTransform(source.anchor,t);
    validate(scene);
    return true;
}

// Compare by support UUID and original edge index. A new contact elsewhere
// cannot replace a lost one in the review shown to the author.
static QString lostContacts(const std::vector<grid::Prepared>& before,
                            const std::vector<grid::Prepared>& after){
    QStringList lost;
    for(size_t a=0;a<before.size();a++)for(size_t b=a+1;b<before.size();b++){
        auto& x=before[a];auto& y=before[b];
        if(x.vertices==after[a].vertices&&y.vertices==after[b].vertices&&x.expressions==after[a].expressions&&y.expressions==after[b].expressions)continue;
        for(auto u:{a,b}){
            auto v=u==a?b:a;
            auto old=grid::interiorContacts(before[u],before[v]);
            if(old.empty())continue;
            auto current=grid::interiorContacts(after[u],after[v]);
            for(auto i:old)if(!current.count(i))
                lost<<QString::fromStdString(before[u].definition.name)+QString(" · borde %1 ↔ interior de ").arg(i+1)
                    +QString::fromStdString(before[v].definition.name);
        }
        for(size_t i=0;i<x.vertices.size();i++)for(size_t j=0;j<y.vertices.size();j++){
            if(grid::edgeContact(x,i,y,j)!=grid::Contact::Certified||
               grid::edgeContact(after[a],i,after[b],j)==grid::Contact::Certified)continue;
            auto name=[](const Support& s,size_t i){
                return QString::fromStdString(s.name+" ["+s.id.substr(0,8)+"]")+" · borde "+QString::number(i+1);
            };
            lost<<name(x.definition,i)+" ↔ "+name(y.definition,j);
        }
    }
    return lost.join("\n");
}

static std::vector<grid::Prepared> reviewGeometry(const Scene& s){
    auto all=grid::prepareCertified(s,"preview",{1,1});
    for(auto& p:all)if(p.ready()&&p.vertices.empty()){
        for(auto point:p.outline)p.vertices.push_back(point);
        p.bounds.resize(p.vertices.size());
    }
    return all;
}

Transform Viewport::dragTransform(QPointF point){
    auto fallback=drag_->drag(point,snap_);
    attachedTo_.clear();magneticGuide_.clear();precisionMove_.reset();contactWarning_.clear();aligned_=false;
    if(!attachEdges_||tool_!=Tool::Move)return fallback;
    auto proposed=drag_->drag(point,0);
    if(proposed.position==drag_->initial().position)return fallback;
    if(!scene_.entity(selected_).parent.empty()){
        attachedTo_="Anclar requiere una figura raíz";
        return fallback;
    }
    const int handle=drag_->axis();
    auto result=fallback;
    auto original=scene_;
    original.setTransform(selected_,drag_->initial());
    std::optional<std::vector<grid::Prepared>> previous;
    auto candidate=scene_;
    candidate.setTransform(selected_,proposed);
    // Use the actual scene frame for editing. Keep grid certificates separate:
    // agreement in the rendered matrix does not certify a trigonometric transform.
    struct Patch {
        Ring ring;
        Point low{},high{};
        bool valid=false;
        bool ramp()const{return low[1]!=high[1];}
        double edge(int k,bool upper)const{return upper?high[k]:low[k];}
        std::optional<double> height(int k,bool upper)const{
            std::optional<double> y;
            for(auto p:ring)if(p[k]==edge(k,upper)){
                if(y&&*y!=p[1])return {};
                y=p[1];
            }
            return y;
        }
    };
    auto patch=[](const Scene& scene,const Support& support){
        Patch p;
        p.ring=evaluated(scene,support).points;
        if(p.ring.size()!=4)return p;
        p.low=p.high=p.ring.front();
        for(int i=0;i<4;i++){
            auto a=p.ring[i],b=p.ring[(i+1)%4];
            if((a[0]==b[0])==(a[2]==b[2]))return p;
            for(int k=0;k<3;k++){
                p.low[k]=std::min(p.low[k],a[k]);p.high[k]=std::max(p.high[k],a[k]);
            }
        }
        p.valid=p.low[0]<p.high[0]&&p.low[2]<p.high[2];
        return p;
    };
    auto pixels=[&](Point p,Point q,bool spatial){
        auto line=screenRing({p,q});
        if(line.size()!=2)return std::numeric_limits<double>::infinity();
        double size=QLineF(line[0],line[1]).length();
        // A top view hides vertical gaps. Bound the full 3D displacement
        // using the local screen scale so distant levels cannot attract.
        if(spatial){
            double length=std::hypot(q[0]-p[0],q[1]-p[1],q[2]-p[2]);
            for(int k=0;k<3;k++){
                auto unit=p;unit[k]+=1;
                auto basis=screenRing({p,unit});
                if(basis.size()==2)size=std::max(size,length*QLineF(basis[0],basis[1]).length());
            }
        }
        return size;
    };
    double best=attractionPixels_;
    bool near=false;
    attachedTo_="Sin apoyo compatible · Se requieren extremos horizontales paralelos a X o Z";
    const auto& items=candidate.space.supports;
    for(const auto& source:items)if(source.anchor==selected_||
        (!source.anchor.empty()&&candidate.entity(source.anchor).parent==selected_&&
         candidate.entity(selected_).mesh.resource.empty())){
        auto a=patch(candidate,source);
        if(!a.valid||(!filterLevel.empty()&&source.level!=filterLevel))continue;
        if(!near)attachedTo_="Sin candidato · Acercá los extremos en 3D o aumentá Radio";
        for(const auto& dest:items){
            const auto& target=dest.anchor;
            if(hidden_.count(target)||(!filterLevel.empty()&&filterLevel!=dest.level))continue;
            bool related=false;
            for(auto id=target;!id.empty();id=candidate.entity(id).parent)
                if(id==selected_){related=true;break;}
            if(related)continue;
            auto b=patch(candidate,dest);
            if(!b.valid)continue;
            bool spatial=a.ramp()||b.ramp();
            // The handle controls free displacement. Only a compatible edge
            // can supply the remaining components during the magnetic preview.
            for(int axis:{0,1,2}){
                if(spatial?(axis==1||(handle!=1&&axis!=handle)):axis!=handle)continue;
                int along=axis==1?0:2-axis;
                double u=a.low[along],v=a.high[along],s=b.low[along],t=b.high[along];
                double lo=std::max(u,s),hi=std::min(v,t);
                if(axis==1&&(lo>hi||a.high[2]<b.low[2]||b.high[2]<a.low[2]))continue;
                for(bool positive:{false,true}){
                    if(axis==1&&positive)continue;
                    auto ay=a.height(axis,positive),by=b.height(axis,!positive);
                    if(!ay||!by)continue;
                    Point p{};p[along]=(lo+hi)/2;p[1]=*ay;p[axis]=a.edge(axis,positive);
                    if(axis==1)p[2]=std::max(a.low[2],b.low[2]);
                    auto q=p;q[axis]=b.edge(axis,!positive);q[1]=*by;
                    double distance=pixels(p,q,spatial);
                    if(distance>attractionPixels_||(distance>best&&contactWarning_.isEmpty()))continue;
                    if(!spatial&&axis!=1&&*ay!=*by){
                        if(!near)attachedTo_="Distinta altura · Igualá las cotas con el eje Y";
                        continue;
                    }
                    bool upper=std::abs(v-t)<std::abs(u-s),targetUpper=upper;
                    if(hi<=lo){upper=v<=s;targetUpper=!upper;}
                    for(bool corner:{true,false}){
                        if(corner&&axis==1)continue;
                        if(!corner&&axis!=1&&lo>=hi)continue;
                        auto start=p,end=q;
                        if(corner){
                            start[along]=upper?v:u;end[along]=targetUpper?t:s;
                            if(pixels(start,end,spatial)>attractionPixels_)continue;
                        }
                        near=true;
                        if(!aligned_)attachedTo_="Contacto 3D no representable · Probá mover la otra figura";
                        auto snapped=proposed;
                        auto desired=proposed.position;
                        for(int k=0;k<3;k++)desired[k]=float(proposed.position[k]+(end[k]-start[k]));
                        try{translateTo(snapped,desired);}catch(const std::invalid_argument& ex){
                            if(!aligned_)attachedTo_=ex.what();
                            continue;
                        }
                        auto inRange=[](const Transform& t){
                            return std::all_of(t.position.begin(),t.position.end(),[](float x){return std::abs(x)<=9999;});
                        };
                        if(!inRange(snapped))continue;
                        auto trial=candidate;
                        trial.setTransform(selected_,snapped);
                        auto moved=patch(trial,source),fixed=b;
                        auto edgeIndex=[&](const Patch& patch,bool upper){
                            for(int i=0;i<4;i++)if(patch.ring[i][axis]==patch.edge(axis,upper)&&
                                patch.ring[(i+1)%4][axis]==patch.edge(axis,upper))return i;
                            return -1;
                        };
                        int ia=edgeIndex(a,positive),ib=edgeIndex(b,!positive);
                        auto exact=[&](const Scene& s){
                            auto proof=grid::prepareCertified(s,"preview",{1,1});
                            return grid::edgeContact(proof.at(&source-items.data()),ia,
                                proof.at(&dest-items.data()),ib)==grid::Contact::Certified;
                        };
                        bool pivoted=false;
                        bool useExpression=spatial||snapped.constructed||
                            (!target.empty()&&candidate.entity(target).local.constructed);
                        if(axis!=1&&ia>=0&&ib>=0&&hi>lo&&!exact(trial)&&source.anchor==selected_){
                            auto next=trial;
                            try{
                                if(placeEdge(next,source,ia,dest,ib,axis)&&exact(next)){
                                    auto m=patch(next,source);
                                    if(m.valid&&(!corner||m.edge(along,upper)==fixed.edge(along,targetUpper))){
                                        useExpression=true;
                                        moved=m;trial=std::move(next);pivoted=true;
                                        snapped=trial.entity(selected_).local;
                                    }
                                }
                            }catch(const std::invalid_argument& ex){
                                if(!aligned_)attachedTo_=ex.what();
                                continue;
                            }
                        }
                        auto residual=[&]()->std::optional<Point>{
                            if(!moved.valid||!fixed.valid)return {};
                            auto y=moved.height(axis,positive),other=fixed.height(axis,!positive);
                            if(!y||!other)return {};
                            Point delta{};
                            delta[axis]=moved.edge(axis,positive)-fixed.edge(axis,!positive);
                            delta[1]=*y-*other;
                            if(corner)delta[along]=moved.edge(along,upper)-fixed.edge(along,targetUpper);
                            return delta;
                        };
                        auto gap=residual();
                        if(!gap||(!pivoted&&corner&&(*gap)[along]!=0))continue;
                        std::optional<std::pair<Uuid,Transform>> correction;
                        if(!pivoted&&*gap!=Point{}){
                            if(target.empty()||!candidate.entity(target).parent.empty()||candidate.entity(target).local.constructed)continue;
                            auto other=candidate.entity(target).local;
                            for(int k=0;k<3;k++)other.position[k]=float(other.position[k]+(*gap)[k]);
                            if(!inRange(other))continue;
                            trial.setTransform(target,other);
                            fixed=patch(trial,dest);
                            if(residual()!=Point{})continue;
                            correction=std::make_pair(target,other);
                        }
                        double left=std::max(moved.low[along],fixed.low[along]);
                        double right=std::min(moved.high[along],fixed.high[along]);
                        if(left>right)continue;
                        auto check=reviewGeometry(trial);
                        auto& first=check.at(&source-items.data());
                        auto& second=check.at(&dest-items.data());
                        bool certified=useExpression?exact(trial):first.ready()&&second.ready();
                        if(!certified&&!spatial)continue;
                        if(!previous)previous=reviewGeometry(original);
                        auto warning=lostContacts(*previous,check);
                        if(!warning.isEmpty()&&aligned_&&(contactWarning_.isEmpty()||distance>best))continue;
                        contactWarning_=warning;

                        best=distance;result=snapped;aligned_=true;precisionMove_=correction;
                        q[axis]=moved.edge(axis,positive);q[1]=*moved.height(axis,positive);
                        q[along]=left;auto r=q;r[along]=right;
                        magneticGuide_={q,r};
                        QString kind=axis==1?"Cota":left==right?"Vértice sin paso":corner?"Vértice y borde":"Borde";
                        if(spatial){
                            const auto& ramp=moved.ramp()?moved:fixed;
                            kind=q[1]==ramp.high[1]?"Extremo superior":"Extremo inferior";
                            kind+=QString(" · XYZ (%1, %2, %3)").arg(result.position[0],0,'g',7)
                                .arg(result.position[1],0,'g',7).arg(result.position[2],0,'g',7);
                        }
                        attachedTo_=(warning.isEmpty()?QString():QString("Se perderá un contacto · "))+kind+" · "+QString::fromStdString(dest.name)+
                            (pivoted?" · Posición construida":correction?" · Confirmar compensación":"")+
                            (certified?" · Contacto geométrico":" · Coincide en escena · Exactitud 3D sin certificar");
                        // If corner alignment would break another contact, try
                        // the same edge without the optional lateral correction.
                        if(warning.isEmpty())break;
                    }
                }
            }
        }
    }
    // For non-axis-aligned profiles, only a certified edge pair can commit.
    // The pick radius ranks candidates and has no role in the contact proof.
    if(!aligned_&&candidate.entity(selected_).building&&candidate.entity(selected_).building->figure){
        for(auto& source:items)if(source.anchor==selected_&&(filterLevel.empty()||source.level==filterLevel)){
            auto a=evaluated(candidate,source).points;
            for(auto& dest:items){
                if(dest.anchor==selected_||hidden_.count(dest.anchor)||
                   (!filterLevel.empty()&&dest.level!=filterLevel))continue;
                Transform target;
                if(!dest.anchor.empty()){
                    auto& e=candidate.entity(dest.anchor);
                    if(!e.parent.empty())continue;
                    target=e.local;
                }
                auto b=evaluated(candidate,dest).points;
                for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j){
                    auto distance=pixels(a[i],b[j],true);
                    if(distance>attractionPixels_||(distance>=best&&aligned_&&contactWarning_.isEmpty()))continue;
                    try{
                        auto snap=proposed;
                        auto goal=positionOf(target,dest.points[j]);
                        goal.pivot=source.points[i];
                        snap.constructed=goal;
                        refreshPosition(snap);
                        auto trial=candidate;
                        trial.setTransform(selected_,snap);
                        validate(trial);
                        auto proof=reviewGeometry(trial);
                        auto& first=proof.at(&source-items.data());
                        auto& second=proof.at(&dest-items.data());
                        bool certified=false;
                        for(auto ia:{i,(i+a.size()-1)%a.size()})
                            for(auto ib:{j,(j+b.size()-1)%b.size()})
                                if(grid::edgeContact(first,int(ia),second,int(ib))==grid::Contact::Certified)
                                    certified=true;
                        if(!certified)continue;
                        if(!previous)previous=reviewGeometry(original);
                        auto warning=lostContacts(*previous,proof);
                        if(aligned_&&!warning.isEmpty()&&(contactWarning_.isEmpty()||distance>=best))continue;
                        result=snap;best=distance;aligned_=true;contactWarning_=warning;
                        attachedTo_="Borde certificado · "+QString::fromStdString(dest.name);
                        magneticGuide_={a[i],b[j]};
                    }catch(const std::invalid_argument&){continue;}
                }
            }
        }
    }
    return result;
}

static QString profileName(figures::Shape s){
    return QStringList{"Rectángulo","Cuadrado","Triángulo","Círculo","Elipse","Polígono regular","Libre","Trapecio","Semicírculo"}.at(int(s));
}
void MainWindow::spatialTools(){
    using B=Viewport::Brush;
    auto v=viewport_;
    addToolBarBreak();
    auto bar=addToolBar("Edición espacial");
    bar->setMovable(true);bar->setFloatable(true);
    bar->setAllowedAreas(Qt::AllToolBarAreas);
    bar->setObjectName("spatialTools");
    bar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    auto badge=[](QString glyph,QColor color){
        QPixmap pix(24,24);pix.fill(Qt::transparent);QPainter p(&pix);
        p.setRenderHint(QPainter::Antialiasing);p.setPen(color);
        auto font=p.font();font.setPixelSize(19);font.setBold(true);p.setFont(font);
        p.drawText(pix.rect(),Qt::AlignCenter,glyph);return QIcon(pix);
    };
    auto active=new QLabel("Entidades");active->setObjectName("activeSpatial");
    active->setStyleSheet("color:#83eadb;padding:4px 8px;background:#172532;border-radius:4px");
    auto group=[=](QString title,QString symbol,QString color,QString id){
        auto button=new QToolButton;button->setObjectName(id);button->setText(title);
        button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        button->setIcon(badge(symbol,QColor(color)));
        button->setPopupMode(QToolButton::MenuButtonPopup);
        auto menu=new QMenu(button);button->setMenu(menu);bar->addWidget(button);
        connect(button,&QToolButton::clicked,menu,[menu]{
            auto a=menu->defaultAction();if(a&&a->isEnabled())a->trigger();
        });
        auto remember=[=](QAction* a){
            menu->setDefaultAction(a);
            button->setToolTip(title+" · "+a->text()+"\nClic para repetir. Flecha para elegir otra herramienta.");
        };
        connect(menu,&QMenu::triggered,button,remember);
        button->setToolTip(title+" · Elegí una herramienta");
        return menu;
    };
    using Shape=figures::Shape;
    auto tool=[&](QString text,B mode,QMenu* menu=nullptr,Shape profile=Shape::Free){
        auto a=menu?menu->addAction(text):bar->addAction(badge("↖",QColor("#b9e1ff")),text);
        if(menu&&!menu->defaultAction())menu->setDefaultAction(a);
        a->setToolTip(text+" · Dibujá o seleccioná en la vista activa");
        if(mode==B::Ramp)a->setObjectName("buildRamp");
        if(mode==B::EdgeRamp)a->setObjectName("buildEdgeRamp");
        a->setCheckable(true);a->setChecked(v->brush_==mode&&v->profile_==profile);
        connect(a,&QAction::triggered,this,[=]{
            if(menu){
                menu->setDefaultAction(a);
                menu->parentWidget()->setToolTip(text+" · Clic para repetir o flecha para cambiar");
            }
            auto selected=v->findSupport(v->support_);
            if((mode==B::Hole||mode==B::Exclusion)&&(!selected||(!v->filterLevel.empty()&&selected->level!=v->filterLevel))){
                v->setBrush(B::Select);
                statusBar()->showMessage("Seleccioná primero el apoyo y después elegí la región");
            }else v->setBrush(mode,profile);
            v->setFocus();
        });
        connect(v,&Viewport::brushChanged,this,[=]{
            bool on=v->brush_==mode&&v->profile_==profile;
            a->setChecked(on);
            if(on){
                active->setText(text);
                // Returning to selection after publishing a shape is not a tool choice.
            }
        });
    };
    tool("Entidades",B::Entity);
    auto shapes=group("Superficies","▱","#71dfca","surfaceTools");
    tool("Seleccionar superficies",B::Select,shapes);
    tool("Dibujar superficie",B::Surface,shapes);
    auto profiles=[&](QMenu* m,B mode,QString prefix){
        m->addSeparator();
        for(int i=0;i<=int(Shape::Semicircle);i++){
            auto shape=Shape(i);
            if(shape==Shape::Free)continue;
            auto b=mode;
            if(mode==B::Surface)b=shape==Shape::Square?B::Square:B::Rectangle;
            tool(prefix+profileName(shape),b,m,shape);
        }
    };
    profiles(shapes,B::Surface,"");
    auto ramps=group("Rampas","◢","#91c1ff","rampTools");
    tool("Rampa por borde",B::EdgeRamp,ramps);
    tool("Dibujar rampa",B::Ramp,ramps);
    auto editRamp=ramps->addAction("Editar rampa…");
    editRamp->setObjectName("editExistingRamp");
    connect(editRamp,&QAction::triggered,this,[v]{RampInspector::editExisting(*v);});
    auto holes=group("Huecos","◯","#ff96b4","holeTools");
    tool("Dibujar hueco",B::Hole,holes);profiles(holes,B::Hole,"Hueco · ");
    auto excluded=group("Exclusiones","⊘","#ffbb79","exclusionTools");
    tool("Dibujar exclusión",B::Exclusion,excluded);profiles(excluded,B::Exclusion,"Exclusión · ");
    auto edit=group("Edición","✎","#cfbcff","editTools");
    edit->setObjectName("spatialEdit");
    bar->addSeparator();bar->addWidget(active);
    connect(v,&Viewport::brushChanged,active,[=]{
        if(v->brush_==B::Figure)active->setText("Figura visual");
        if(v->brush_==B::Slab)active->setText("Piso");
        if(v->brush_==B::Wall)active->setText("Pared");
    });
    for(bool last:{false,true}){
        auto button=new QToolButton;
        auto menu=new QMenu(button);
        button->setMenu(menu);button->setPopupMode(QToolButton::InstantPopup);
        auto host=new QWidget;auto box=new QHBoxLayout(host);box->setContentsMargins(0,0,0,0);
        box->addWidget(button);bar->addWidget(host);
        auto plane=last?&v->end_:&v->start_;
        auto sync=[=]{
            bool ramp=v->brush_==B::Ramp||v->brush_==B::EdgeRamp;
            button->setVisible(ramp||(!last&&!v->cutting()&&(v->drawingFigure()||v->brush_==B::Surface)));
            QString title=QString::number(plane->height,'g',8)+" m";
            if(!plane->level.empty())title="Sin nivel";
            if(!plane->surface.empty()){
                auto s=v->findSupport(plane->surface);
                title=s?QString::fromStdString(s->name):"Sin apoyo";
            }
            for(auto& f:scene_.space.floors)if(f.id==plane->level)title=QString::fromStdString(f.name);
            button->setText((last?"Fin · ":"Cota · ")+button->fontMetrics().elidedText(title,Qt::ElideRight,100));
            button->setToolTip((last?"Fin de rampa · ":"Superficie o inicio de rampa · ")+title);
        };
        sync();
        connect(v,&Viewport::brushChanged,button,sync);
        connect(&history_,&QUndoStack::indexChanged,button,sync);
        connect(menu,&QMenu::aboutToShow,this,[=]{
            menu->clear();
            auto choose=[=](Viewport::WorkPlane p){
                *plane=p;
                if(v->brush_==B::EdgeRamp){
                    if(!last)v->resetSketch();
                    v->rampInspector_->planeChanged(last);
                }else if(v->brush_==B::Ramp&&last){
                    if(v->path_.size()>1)v->path_.resize(1);
                    v->cursor3_.reset();v->update();
                }else if(!last&&(v->drawingFigure()||v->brush_==B::Surface||v->brush_==B::Ramp))v->resetSketch();
                sync();v->setFocus();
            };
            menu->addAction("Cota en metros…",this,[=]{
                bool ok;
                double h=QInputDialog::getDouble(this,"Plano de trabajo","Altura Y (m)",plane->height,-9999,9999,6,&ok);
                if(ok)choose({h,{},{}});
            });
            for(auto& f:scene_.space.floors)
                menu->addAction(QString::fromStdString(f.name)+" · "+QString::number(f.height)+" m",this,[=]{choose({f.height,f.id,{}});});
            if(!scene_.space.supports.empty())menu->addSeparator();
            for(auto& s:scene_.space.supports)
                menu->addAction(QString::fromStdString(s.name+" · "+s.id),this,[choose,id=s.id]{choose({0,{},id});});
        });
    }
    connect(v,&Viewport::supportEdited,this,[this](Support edited){
        auto next=state();auto& data=next.scene.space.supports;
        auto it=std::find_if(data.begin(),data.end(),[&](auto& a){return a.id==edited.id;});
        if(it==data.end()){
            data.push_back(edited);
            auto panel=TexturePanel::get(this);
            if(panel&&panel->active.material&&edited.anchor.empty()&&edited.cuts.empty()&&
               QMessageBox::question(this,"Textura activa","¿Crear además una cara visual editable independiente en formato 2 con la textura activa? El apoyo seguirá siendo manual.",QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes){
                try{
                    figures::Definition d;d.direct.emplace();auto& g=*d.direct;
                    g.vertices=edited.points;
                    figures::Face f{figures::Region::End,{}};
                    for(size_t i=0;i<g.vertices.size();++i){auto p=g.vertices[i];f.loop.push_back(i);f.uv.push_back({p[0],p[2]});}
                    if(normal(g.vertices)[1]<0){std::reverse(f.loop.begin(),f.loop.end());std::reverse(f.uv.begin(),f.uv.end());}
                    g.faces.push_back(f);figures::validateMesh(g);
                    Entity e{fresh(),edited.name+" · visual",{},sample::cube,{}};
                    e.building.emplace().figure=std::make_shared<const figures::Definition>(d);
                    panel->seed(e);
                    auto items=scene_.entities();items.push_back(e);
                    Scene result(scene_.id(),std::move(items));result.space=next.scene.space;result.shows=scene_.shows;
                    next.scene=std::move(result);
                }catch(const std::exception& ex){QMessageBox::warning(this,"Cara visual",QString::fromUtf8(ex.what()));return;}
            }
        }else *it=edited;
        push(std::move(next));
    });
}

Point Viewport::projectPoint(QPointF px){
    attachedTo_.clear();
    bool ok=false;
    auto inv=viewProjection().inverted(&ok);
    if(!ok)throw std::invalid_argument("Vista no invertible");
    auto unproject=[&](float z){
        auto q=inv.map(QVector3D(2*px.x()/width()-1,1-2*px.y()/height(),z));
        return Point{q.x(),q.y(),q.z()};
    };
    auto a=unproject(-1),d=diff(unproject(1),a);
    auto work=brush_==Brush::Ramp&&path_.size()==1?end_:start_;
    if(brush_==Brush::EdgeRamp){
        work=path_.size()>=2?end_:start_;
        if(path_.size()==1)work={path_[0][1],{},{}};
        if(path_.size()>=2)if(auto h=rampInspector_->overrideHeight())work={*h,{},{}};
    }
    if(brush_==Brush::Ramp&&path_.size()==2)work={path_[0][1],{},{}};
    if(brush_==Brush::Select||brush_==Brush::Hole||brush_==Brush::Exclusion)
        work={0,{},support_};
    Point o{0,work.height,0},n{0,1,0};
    if(!work.level.empty()){
        auto& levels=scene_.space.floors;
        auto i=std::find_if(levels.begin(),levels.end(),[&](auto& f){return f.id==work.level;});
        if(i==levels.end())throw std::invalid_argument("Elegí un nivel vigente");
        o[1]=i->height;
    }
    if(!work.surface.empty()){
        auto s=findSupport(work.surface);
        if(!s)throw std::invalid_argument("Seleccioná un apoyo vigente");
        auto r=evaluated(scene_,*s).points;
        o=r.front();n=normal(r);
    }
    if(drawingFigure()&&!cutting()&&(n[0]!=0||n[2]!=0))throw std::invalid_argument("Elegí una cota horizontal para la figura");
    double den=dot(n,d);
    if(std::abs(den)<=1e-10*std::sqrt(dot(n,n)*dot(d,d)))throw std::invalid_argument("Plano de canto · girá la cámara");
    double t=dot(n,diff(o,a))/den;
    if(!(t>=0&&t<=1))throw std::invalid_argument("Plano fuera de vista");
    Point p{};
    for(int i=0;i<3;i++)p[i]=a[i]+t*d[i];
    if(drawingStep_>0)for(int i:{0,2})p[i]=std::round(p[i]/drawingStep_)*drawingStep_;
    p[1]=o[1]-((p[0]-o[0])*n[0]+(p[2]-o[2])*n[2])/n[1];
    if(attachEdges_&&(drawingFigure()||brush_==Brush::Ramp||brush_==Brush::Surface||brush_==Brush::EdgeRamp)&&n[0]==0&&n[2]==0){
        // This radius is only for pointer picking. Never bridge a gap at
        // generation time or change the elevation selected by the author.
        const double pixels=attractionPixels_;
        Point best=p;
        int priority=0;
        double distance=pixels;
        auto offer=[&](Point candidate,int rank,QString name){
            if(candidate[1]!=p[1]||rank<priority)return;
            auto screen=screenRing({candidate});if(screen.isEmpty())return;
            auto delta=QLineF(px,screen.first()).length();
            if(delta>pixels||(rank==priority&&delta>=distance))return;
            best=candidate;distance=delta;priority=rank;attachedTo_=name;
        };
        if((brush_==Brush::Wall||brush_==Brush::Ramp||brush_==Brush::EdgeRamp)&&path_.size()==1){
            offer({path_[0][0],p[1],p[2]},1,"Eje Z");
            offer({p[0],p[1],path_[0][2]},1,"Eje X");
        }
        auto offerContour=[&](const Ring& ring){
            for(size_t i=0;i<ring.size();++i){
                auto a=ring[i],b=ring[(i+1)%ring.size()];
                offer(a,4,"Ajuste visual · vértice");
                if(a[1]!=p[1]||b[1]!=p[1])continue;
                auto dx=b[0]-a[0],dz=b[2]-a[2];
                offer({a[0]+dx/2,p[1],a[2]+dz/2},3,"Ajuste visual · punto medio");
                if(dx==0&&dz==0)continue;
                auto t=std::clamp(((p[0]-a[0])*dx+(p[2]-a[2])*dz)/(dx*dx+dz*dz),0.,1.);
                offer({a[0]+t*dx,p[1],a[2]+t*dz},2,"Ajuste visual · borde");
            }
        };
        if(filterLevel.empty())for(auto& e:scene_.entities()){
            if(!e.building||!e.building->figure||hidden_.count(e.id))continue;
            auto& def=*e.building->figure;
            if(def.kind!=figures::Kind::Flat&&def.kind!=figures::Kind::Extruded)continue;
            auto world=scene_.modelMatrix(e.id);
            auto g=figures::evaluate(def);
            for(auto& f:g.faces)if(f.region!=figures::Region::Side){
                Ring loop;
                for(auto i:f.loop)loop.push_back(mapped(world,g.vertices[i]));
                offerContour(loop);
            }
        }
        for(auto& support:scene_.space.supports){
            if(!filterLevel.empty()&&filterLevel!=support.level)continue;
            auto ring=evaluated(scene_,support).points;
            if(brush_==Brush::Figure){offerContour(ring);continue;}
            for(size_t i=0;i<ring.size();++i){
                auto u=ring[i],v=ring[(i+1)%ring.size()];
                offer(u,4,"Vértice");
                if(u[1]!=p[1]||v[1]!=p[1])continue;
                if(u[0]==v[0]||u[2]==v[2]){
                    offer({(u[0]+v[0])/2,u[1],(u[2]+v[2])/2},3,"Punto medio");
                    int axis=u[0]==v[0]?2:0;
                    Point q=u;
                    q[axis]=std::clamp(p[axis],std::min(u[axis],v[axis]),std::max(u[axis],v[axis]));
                    offer(q,2,"Borde");
                }
            }
        }
        return best;
    }
    return p;
}
}

namespace en {
void Viewport::sketchPress(QPointF px){
    conflict_.clear();
    if(brush_==Brush::Select){
        if(auto s=findSupport(support_);s&&(filterLevel.empty()||s->level==filterLevel)){
            auto world=evaluated(scene_,*s);
            for(int c=0;c<=int(world.cuts.size());++c){
                auto r=screenRing(contour(world,c));
                for(int i=0;i<r.size();i++)if(QLineF(px,r[i]).length()<=8){
                    lastMouse_=px;moving_=*s;contour_=c;vertex_=i;update();return;
                }
            }
        }
        QMenu menu(this);
        for(auto& s:scene_.space.supports)if((filterLevel.empty()||s.level==filterLevel)&&
            screenRing(evaluated(scene_,s).points).containsPoint(px,Qt::OddEvenFill)){
            auto action=menu.addAction(QString::fromStdString(s.name+" · "+s.id));
            action->setData(QString::fromStdString(s.id));
        }
        auto choices=menu.actions();
        if(choices.empty())support_.clear();
        else if(auto a=choices.size()==1?choices.first():menu.exec(mapToGlobal(px.toPoint())))
            support_=a->data().toString().toStdString();
        update();return;
    }
    sketchMove(px);
    if(!cursor3_)return;
    if((brush_==Brush::Figure||brush_==Brush::Slab||brush_==Brush::Wall)&&!path_.empty()){
        auto a=path_.front(),b=*cursor3_;
        bool wall=brush_==Brush::Wall;
        double x=b[0]-a[0],z=b[2]-a[2];
        if(a[1]!=b[1]||(wall?std::hypot(x,z):std::min(std::abs(x),std::abs(z)))<.01){
            conflict_="Usá dos puntos horizontales con dimensiones de al menos 0,01 m";update();return;
        }
        bool figure=brush_==Brush::Figure;
        setBrush(Brush::Entity);
        if(figure)emit figureRequested(a,b);
        else emit buildRequested(wall,a,b);
        return;
    }
    if(drawingFigure()&&!path_.empty()){confirmFigure(*cursor3_);return;}
    if(brush_==Brush::EdgeRamp){rampInspector_->click(*cursor3_);return;}
    if(brush_==Brush::Ramp&&path_.size()==2){
        confirmRamp(widthAt(path_[0],path_[1],*cursor3_));return;
    }
    if(!path_.empty()&&equivalent(path_.back(),*cursor3_)){
        conflict_="El vértice coincide con el anterior";return;
    }
    path_.push_back(*cursor3_);
    cursor3_.reset();update();
}
void Viewport::sketchMove(QPointF px){
    if(brush_==Brush::Select&&!moving_)return;
    conflict_.clear();cursor3_.reset();
    try{
        auto p=projectPoint(px);
        cursor3_=p;
        if(brush_==Brush::EdgeRamp&&path_.size()==2)rampInspector_->preview(p);
        if(moving_){
            auto original=findSupport(support_);
            if(!original)throw std::invalid_argument("Apoyo inexistente");
            auto world=evaluated(scene_,*original);
            world.anchor.clear();
            contour(world,contour_).at(vertex_)=p;
            validateShape(world,true);
            auto local=attached(scene_,world,original->anchor);
            contour(*moving_,contour_).at(vertex_)=contour(local,contour_).at(vertex_);
            moving_->edited=true;
            validateShape(*moving_,false);
            validateShape(evaluated(scene_,*moving_),true);
        }
    }catch(const std::exception& e){conflict_=QString::fromUtf8(e.what());}
    update();
}
void Viewport::publishSupport(Support s){
    validateShape(s,false);
    validateShape(evaluated(scene_,s),true);
    support_=s.id;
    if(filterLevel!=s.level)filterLevel.clear();
    setBrush(Brush::Select);
    emit supportEdited(s);
}
void Viewport::sketchRelease(QPointF px){
    if(QLineF(lastMouse_,px).length()<2){resetSketch();return;}
    sketchMove(px);
    auto copy=*moving_;
    moving_.reset();cursor3_.reset();update();
    if(!conflict_.isEmpty())return;
    auto old=evaluated(scene_,*findSupport(copy.id)),next=evaluated(scene_,copy);
    if(equivalent(contour(old,contour_)[vertex_],contour(next,contour_)[vertex_]))return;
    publishSupport(copy);
}
void Viewport::sketchFinish(){
    if(drawingFigure())return;
    if(brush_==Brush::EdgeRamp){rampInspector_->commit();return;}
    if(brush_==Brush::Entity||brush_==Brush::Select||brush_==Brush::Ramp)return;
    try{
        if(brush_==Brush::Surface){
            publishSupport({fresh(),{},start_.level,"Superficie","manual",path_,{}});
        }else{
            publishSupport(withCut(path_,fresh()));
        }
    }catch(const std::exception& e){conflict_=QString::fromUtf8(e.what());update();}
}
void Viewport::keyPressEvent(QKeyEvent* e){
    if(brush_!=Brush::Entity){
        switch(e->key()){
        case Qt::Key_Escape:
            if(moving_)resetSketch();
            else setBrush(brush_==Brush::Select?Brush::Entity:Brush::Select);
            return;
        case Qt::Key_Backspace:
            if(brush_==Brush::EdgeRamp){rampInspector_->back();return;}
            if(!path_.empty())path_.pop_back();
            cursor3_.reset();conflict_.clear();update();return;
        case Qt::Key_Enter:case Qt::Key_Return:sketchFinish();return;
        }
    }
    QOpenGLWidget::keyPressEvent(e);
}
void Viewport::mouseDoubleClickEvent(QMouseEvent* e){
    if(brush_!=Brush::Entity&&e->button()==Qt::LeftButton&&!(e->modifiers()&Qt::AltModifier)){
        // Qt entregó el primer clic de la pareja como MouseButtonPress.
        sketchFinish();return;
    }
    QOpenGLWidget::mouseDoubleClickEvent(e);
}
namespace {
// Exact additions keep the two translated edges identical in stored doubles.
double exactSum(double a,double b){
    double s=a+b,t=s-a;
    if(!std::isfinite(s)||(a-(s-t))+(b-t)!=0)
        throw std::invalid_argument("Precisión insuficiente en esta posición. Revisá la esquina o las dimensiones.");
    return s;
}
Ring figure(Point a,Point corner,bool square,double w,double l,double degrees,bool alignOrigin=false){
    if(!(w>0&&l>0)||std::abs(degrees)>360)
        throw std::invalid_argument("Usá medidas positivas y una orientación entre −360° y 360°.");
    double sx=std::copysign(1.,corner[0]-a[0]),sz=std::copysign(1.,corner[2]-a[2]);
    if(degrees==0&&!square)return {a,{corner[0],a[1],a[2]},corner,{a[0],a[1],corner[2]}};
    // Use one integer direction and its quarter-turn. Both multipliers
    // keep the products within the double significand, including diagonals.
    double scale=std::max({std::abs(a[0]),std::abs(a[2]),w,l});
    if(!std::isfinite(scale))throw std::invalid_argument("Medidas fuera de rango");
    double unit=std::ldexp(1.,std::ilogb(scale)-50);
    if(!unit)throw std::invalid_argument("Medidas demasiado pequeñas");
    if(alignOrigin)for(int axis:{0,2})a[axis]=std::round(a[axis]/unit)*unit;
    double angle=degrees*std::acos(-1.)/180;
    double k=std::fmod(degrees,90.)==0?1.:0x1p24;
    double x=std::round(k*std::cos(angle)),z=std::round(k*std::sin(angle));
    double step=unit*std::hypot(x,z);
    double u=sx*std::round(w/step)*unit,v=sz*std::round(l/step)*unit;
    auto shift=[](Point p,double dx,double dz){
        return Point{exactSum(p[0],dx),p[1],exactSum(p[2],dz)};
    };
    auto b=shift(a,u*x,u*z),d=shift(a,-v*z,v*x);
    return {a,b,shift(b,-v*z,v*x),d};
}
}
Support Viewport::withCut(const Ring& points,Uuid id)const{
    auto s=findSupport(support_);
    if(!s)throw std::invalid_argument("Seleccioná el apoyo");
    auto world=evaluated(scene_,*s);world.anchor.clear();
    world.cuts.push_back({id,brush_==Brush::Hole,points});
    auto local=attached(scene_,world,s->anchor);
    auto result=*s;
    result.cuts.push_back(local.cuts.back());
    result.edited=true;
    return result;
}
Ring Viewport::profileRing(Point p,Point q,double w,double l,double degrees,int segments,double upper,bool align)const{
    using S=figures::Shape;
    Ring result;
    if(profile_==S::Rectangle||profile_==S::Square||profile_==S::Free)
        result=figure(p,q,profile_==S::Square,w,l,degrees,align);
    else{
        if(!(w>0&&l>0)||std::abs(degrees)>360)throw std::invalid_argument("Revisá dimensiones y giro");
        figures::Definition def;
        def.base={profile_,w,l,upper,segments,{}};
        auto ring=figures::topFace(def);
        double angle=degrees*std::acos(-1.)/180;
        double c=std::cos(angle),s=std::sin(angle);
        double sx=std::copysign(1.,q[0]-p[0]),sz=std::copysign(1.,q[2]-p[2]);
        double half=(profile_==S::Circle||profile_==S::Regular)?w/2:l/2;
        for(auto v:ring){
            double x=sx*(v[0]+w/2),z=sz*(profile_==S::Semicircle?-v[2]:v[2]+half);
            result.push_back({p[0]+x*c-z*s,p[1],p[2]+x*s+z*c});
        }
    }
    if(cutting()){
        auto support=findSupport(support_);
        if(!support)throw std::invalid_argument("Seleccioná el apoyo");
        auto loop=evaluated(scene_,*support).points;
        auto n=normal(loop),o=loop.front();
        if(n[1]==0)throw std::invalid_argument("El apoyo no admite proyección XZ");
        for(auto& r:result)r[1]=o[1]-((r[0]-o[0])*n[0]+(r[2]-o[2])*n[2])/n[1];
    }
    return result;
}
void Viewport::confirmFigure(Point end){
    const auto a=path_.front();
    using S=figures::Shape;
    bool square=profile_==S::Square;
    bool single=square||profile_==S::Circle||profile_==S::Regular||profile_==S::Semicircle;
    double w=std::abs(end[0]-a[0]),l=std::abs(end[2]-a[2]);
    if(single)w=l=std::max(w,l);
    double sx=std::copysign(1.,end[0]-a[0]),sz=std::copysign(1.,end[2]-a[2]);
    QString name=(cutting()?QString(brush_==Brush::Hole?"Hueco · ":"Exclusión · "):QString())+profileName(profile_);
    QDialog dialog(this);
    dialog.setWindowTitle(name);
    auto form=new QFormLayout(&dialog);
    form->addRow(new QLabel("Primera esquina · giro desde los ejes dibujados"));
    auto field=[&](QString title,QString key,double value){
        auto e=new QLineEdit(QString::number(value,'g',17));
        e->setObjectName("figure"+key);form->addRow(title,e);return e;
    };
    auto x=field("X (m)","X",a[0]),z=field("Z (m)","Z",a[2]),y=field("Altura Y (m)","Y",a[1]);
    y->setEnabled(!cutting());
    if(cutting())form->addRow(new QLabel("Contorno proyectado en XZ sobre el apoyo elegido"));
    auto width=field(square?"Lado (m)":single?"Diámetro (m)":"Ancho (m)","Width",w);
    auto length=single?width:field("Longitud (m)","Length",l);
    auto upper=profile_==S::Trapezoid?field("Base menor (m)","Upper",w/2):nullptr;
    QSpinBox* segments=nullptr;
    if(profile_==S::Circle||profile_==S::Ellipse||profile_==S::Regular||profile_==S::Semicircle){
        segments=new QSpinBox;segments->setRange(3,128);segments->setValue(profile_==S::Regular?6:24);
        form->addRow("Segmentos",segments);
    }
    auto angle=field("Giro (°)","Angle",0);
    auto align=new QCheckBox("Permitir ajuste binario de la primera esquina");
    align->setToolTip("Si la posición impide conservar ángulos rectos, permite redondear X y Z. Puede perderse el anclaje.");
    form->addRow(align);align->setVisible(square||profile_==S::Rectangle);
    auto note=new QLabel;note->setWordWrap(true);note->setMinimumWidth(290);form->addRow(note);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Crear "+name.toLower());
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    form->addRow(buttons);
    connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    auto value=[](QLineEdit* e){
        bool ok;auto n=e->text().replace(',','.').toDouble(&ok);
        if(!ok||!std::isfinite(n))throw std::invalid_argument("Ingresá un número finito.");
        return n;
    };
    auto id=fresh();
    auto refresh=[&]{
        draft.reset();
        try{
            Point p{value(x),value(y),value(z)};
            double dx=value(width),dz=value(length),turn=value(angle);
            Point q{p[0]==a[0]&&dx==w?end[0]:p[0]+sx*dx,p[1],p[2]==a[2]&&dz==l?end[2]:p[2]+sz*dz};
            if(square||turn!=0)q={p[0]+sx*dx,p[1],p[2]+sz*dz};
            auto r=profileRing(p,q,dx,dz,turn,segments?segments->value():24,upper?value(upper):dx/2,align->isChecked());
            Support s{id,{},start_.level,name.toStdString(),"manual",r,{}};
            if(cutting())s=withCut(r,id);
            validateShape(s,false);validateShape(evaluated(scene_,s),true);draft=s;
            if(!square&&profile_!=S::Rectangle){
                note->setText(QString("Perfil válido · %1 vértices").arg(r.size()));
                buttons->button(QDialogButtonBox::Ok)->setEnabled(true);update();return;
            }
            auto size=[&](Point b){return std::hypot(b[0]-r[0][0],b[2]-r[0][2]);};
            QString info=QString("Medidas resultantes · %1 × %2 m").arg(size(r[1]),0,'g',12).arg(size(r[3]),0,'g',12);
            if(std::fmod(turn,90.)!=0){
                auto actual=std::atan2(sx*(r[1][2]-r[0][2]),sx*(r[1][0]-r[0][0]))*180/std::acos(-1.);
                info+=QString("\nGiro aproximado · %1° · ángulos rectos conservados").arg(actual,0,'g',12);
            }
            if(r[0]!=p)info+=QString("\nPrimera esquina ajustada a X %1, Z %2. Revisá el anclaje.").arg(r[0][0],0,'g',17).arg(r[0][2],0,'g',17);
            if(!attachedTo_.isEmpty()&&r[2]!=end)info+="\nLa esquina opuesta ya no coincide con el anclaje.";
            note->setText(info);
        }catch(const std::exception& e){note->setText(QString::fromUtf8(e.what()));}
        buttons->button(QDialogButtonBox::Ok)->setEnabled(bool(draft));update();
    };
    for(auto e:dialog.findChildren<QLineEdit*>())connect(e,&QLineEdit::textChanged,&dialog,refresh);
    if(segments)connect(segments,&QSpinBox::valueChanged,&dialog,refresh);
    connect(align,&QCheckBox::toggled,&dialog,refresh);
    cursor3_.reset();refresh();dialog.adjustSize();
    auto area=screen()->availableGeometry();
    dialog.move(std::min(mapToGlobal(QPoint(this->width()-20,0)).x(),area.right()-dialog.width()-12),
                std::max(area.top()+35,area.center().y()-dialog.height()/2));
    bool accepted=dialog.exec()==QDialog::Accepted;
    auto result=draft;draft.reset();resetSketch();
    if(accepted&&result)publishSupport(*result);
}
void Viewport::confirmRamp(double width){
    QDialog dialog(this);
    dialog.setWindowTitle("Confirmar rampa");
    auto form=new QFormLayout(&dialog);
    QLineEdit *from=new QLineEdit,*to=new QLineEdit,*span=new QLineEdit;
    auto format=[](Point p){
        return QString("%1 %2 %3").arg(p[0],0,'g',17).arg(p[1],0,'g',17).arg(p[2],0,'g',17);
    };
    from->setText(format(path_[0]));to->setText(format(path_[1]));
    span->setText(QString::number(width,'g',17));
    form->addRow("Inicio X Y Z",from);form->addRow("Fin X Y Z",to);form->addRow("Ancho (m)",span);
    auto error=new QLabel;error->setWordWrap(true);error->setMinimumWidth(290);form->addRow(error);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    auto parse=[](QLineEdit* edit){
        Point p{};auto parts=edit->text().simplified().split(' ');
        if(parts.size()!=3)throw std::invalid_argument("Ingresá X Y Z en metros");
        for(int i=0;i<3;i++){
            bool ok=false;p[i]=parts[i].toDouble(&ok);
            if(!ok)throw std::invalid_argument("Revisá las coordenadas");
        }
        return p;
    };
    auto refresh=[&]{
        draft.reset();error->clear();
        try{
            bool constructed=false;
            auto start=parse(from),end=parse(to);
            Support s{fresh(),{},{},"Rampa","manual",RampInspector::ramp(start,end,span->text().toDouble(),&constructed),{}};
            validateShape(s,true);draft=s;
            auto length=std::hypot(end[0]-start[0],end[2]-start[2]);
            auto rise=std::abs(end[1]-start[1]);
            auto slope=std::atan2(rise,length)*180/std::acos(-1.);
            QString note=QString("Pendiente: %1°").arg(slope,0,'g',10);
            if(rise>length)note+=" · Supera los 45° del perfil inicial.";
            if(constructed)note+="\nExtremos calculados con precisión binaria común para conservar el plano.";
            QStringList points;
            for(auto& point:s.points)points<<format(point);
            if(constructed)note+=" Pasá el cursor para ver los vértices finales.";
            error->setText(note);
            error->setToolTip(points.join("\n"));
        }catch(const std::exception& e){error->setText(QString::fromUtf8(e.what()));}
        buttons->button(QDialogButtonBox::Ok)->setEnabled(bool(draft));update();
    };
    for(auto field:{from,to,span})connect(field,&QLineEdit::textChanged,&dialog,refresh);
    cursor3_.reset();refresh();
    dialog.adjustSize();
    auto area=screen()->availableGeometry();
    dialog.move(std::min(mapToGlobal(QPoint(this->width()-30,0)).x(),area.right()-dialog.width()-20),area.top()+120);
    bool ok=dialog.exec()==QDialog::Accepted;
    auto value=draft;draft.reset();resetSketch();
    if(ok&&value)publishSupport(*value);
}
void Viewport::drawSketch(QPainter& painter){
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    QColor accent=conflict_.isEmpty()?QColor("#ffdc66"):QColor("#ff526e");
    auto line=[&](const Ring& r,bool closed){
        auto q=screenRing(r);
        if(q.empty())return;
        painter.setPen(QPen(accent,2));
        painter.setBrush(QColor(accent.red(),accent.green(),accent.blue(),40));
        if(closed&&q.size()>=3)painter.drawPolygon(q);
        else painter.drawPolyline(q);
        painter.setBrush(accent);painter.setPen(QPen(QColor("#101926"),1.5));
        for(auto point:q)painter.drawEllipse(point,5,5);
    };
    auto s=findSupport(support_);
    QString hint;
    if(s&&!drawingFigure()&&brush_!=Brush::Surface&&brush_!=Brush::Ramp&&brush_!=Brush::EdgeRamp&&(filterLevel.empty()||s->level==filterLevel)){
        auto world=evaluated(scene_,*s);
        if(moving_&&cursor3_)contour(world,contour_).at(vertex_)=*cursor3_;
        if(brush_==Brush::Select){
            if(panes_[current_].layers&2)line(world.points,true);
            if(panes_[current_].layers&4)for(auto& c:world.cuts)line(c.points,true);
        }else{
            painter.setPen(QPen(QColor("#8dbdff"),3));painter.setBrush(Qt::NoBrush);
            painter.drawPolygon(screenRing(world.points));
        }
        hint=QString::fromStdString(s->name+" · "+s->id.substr(0,8))+"  ·  ";
    }
    if(brush_==Brush::Select)hint+=s?"Arrastrá un vértice · Esc para cancelar":"Elegí una superficie";
    else{
        auto r=path_;
        if(cursor3_)r.push_back(*cursor3_);
        if(brush_==Brush::Wall){
            hint="Pared · "+QString(path_.empty()?"Inicio":"Extremo · Esc para cancelar");
            if(r.size()==2){
                hint+=QString(" · %1 m").arg(std::hypot(r[1][0]-r[0][0],r[1][2]-r[0][2]),0,'f',2);
                r.push_back(r[1]);r.push_back(r[0]);r[2][1]+=2.5;r[3][1]+=2.5;
                line(r,true);
            }
        }else if(drawingFigure()){
            hint=profile_!=figures::Shape::Free?profileName(profile_)+" · ":brush_==Brush::Slab?"Piso · ":"Rectángulo · ";
            hint+=path_.empty()?"Primera esquina":"Esquina opuesta · Esc para cancelar";
            if(r.size()==2){
                try{
                    double dx=std::abs(r[1][0]-r[0][0]),dz=std::abs(r[1][2]-r[0][2]);
                    using S=figures::Shape;
                    if(profile_==S::Square||profile_==S::Regular||profile_==S::Circle||profile_==S::Semicircle)dx=dz=std::max(dx,dz);
                    auto shape=profileRing(r[0],r[1],dx,dz,0,profile_==S::Regular?6:24,dx/2,false);
                    line(shape,true);
                    hint+=QString(" · %1 × %2 m").arg(dx).arg(dz);
                    if(profile_==figures::Shape::Square&&shape[2]!=r[1])hint+=" · lado ajustado";
                }catch(const std::exception& e){hint=QString::fromUtf8(e.what());}
            }else if(!draft)line(r,false);
        }else if(brush_==Brush::EdgeRamp){
            hint=path_.empty()?"1 / 3   Inicio A":path_.size()==1?"2 / 3   Borde inicial B":
                path_.size()==2?"3 / 3   Centro del borde final":"Revisá el inspector · Enter para crear · Retroceso para ajustar";
            if(r.size()>2)r.resize(2);
            line(r,false);
            if(draft&&path_.size()>=2){
                auto end=screenRing({draft->points[1],draft->points[2]});
                painter.setPen(QPen(QColor("#55e5ff"),4));painter.drawPolyline(end);
            }
        }else if(brush_==Brush::Ramp){
            hint=path_.empty()?"1 / 3    Inicio":path_.size()==1?"2 / 3    Fin a otra altura":"3 / 3    Ancho";
            if(r.size()==3){
                auto w=widthAt(r[0],r[1],r[2]);
                hint+=QString(" · %1 m").arg(w,0,'f',3);
                try{line(RampInspector::ramp(r[0],r[1],w),true);}
                catch(const std::exception& e){hint=QString::fromUtf8(e.what());}
                r.pop_back();
            }
            line(r,false);
        }else{
            hint+="Clic · Enter o doble clic para cerrar · Retroceso · Esc";
            line(r,false);
            auto q=screenRing(r);
            if(q.size()>=3){
                painter.setPen(QPen(accent,2,Qt::DashLine));painter.drawLine(q.last(),q.first());
            }
        }
    }
    if(cursor3_&&(drawingFigure()||brush_==Brush::Surface||brush_==Brush::Ramp||brush_==Brush::EdgeRamp)){
        auto& p=*cursor3_;
        hint=QString("X %1   Y %2   Z %3 m   ·   ").arg(p[0],0,'g',8).arg(p[1],0,'g',8).arg(p[2],0,'g',8)+hint;
    }
    if(cursor3_&&!attachedTo_.isEmpty()){
        auto marker=screenRing({*cursor3_});
        if(!marker.isEmpty()){
            painter.setPen(QPen(QColor("#59f9d0"),2));painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(marker.first(),9,9);
        }
        hint=attachedTo_+" · "+hint;
    }
    if(!conflict_.isEmpty())hint=conflict_;
    if(brush_==Brush::EdgeRamp&&rampInspector_)rampInspector_->highlight(painter);
    painter.fillRect(QRect(8,height()-40,width()-16,32),QColor("#101926"));
    painter.setPen(accent);
    painter.drawText(QRect(18,height()-40,width()-36,32),Qt::AlignVCenter,
        painter.fontMetrics().elidedText(hint,Qt::ElideRight,width()-36));
    painter.restore();
}
}
