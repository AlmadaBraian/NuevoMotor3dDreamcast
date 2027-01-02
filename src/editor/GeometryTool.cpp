#include "GeometryTool.h"
#include "Viewport.h"
#include "scene/SampleScene.h"
#include "scene/Spatial.h"
#include <QtWidgets>
#include <cmath>
#include <set>

namespace en {
namespace {
using namespace figures;
using figures::Change;
using Mesh=figures::Geometry;
using Vec=QVector3D;
Vec vector(Point p){return Vec(p[0],p[1],p[2]);}
Point point(Vec v){return {v.x(),v.y(),v.z()};}
double dot(Vec a,Vec b){return Vec::dotProduct(a,b);}
struct Frame {
    Vec origin,x,y,z;
    explicit Frame(const Ring& ring){
        Support s;s.points=ring;
        validateShape(s,false);
        origin=vector(ring[0]);
        x=(vector(ring[1])-origin).normalized();
        for(size_t i=2;i<ring.size();++i)
            y+=Vec::crossProduct(vector(ring[i-1])-origin,vector(ring[i])-origin);
        y.normalize();
        if(y.isNull()||x.isNull())throw std::invalid_argument("Cara degenerada");
        z=Vec::crossProduct(x,y).normalized();
        x=Vec::crossProduct(y,z).normalized();
    }
    Vec3 angles()const{
        double h=std::hypot(x.x(),x.y());
        return {float(qRadiansToDegrees(h?std::atan2(double(y.z()),double(z.z())):0.)),
                float(qRadiansToDegrees(std::atan2(-double(x.z()),h))),
                float(qRadiansToDegrees(h?std::atan2(double(x.y()),double(x.x())):
                                          std::atan2(-double(y.x()),double(y.y()))))};
    }
};

// A point is offered as a midpoint only if the stored binary value is
// exactly halfway between its endpoints. Screen distance is only for picking.
std::optional<Point> midpoint(Point a,Point b){
    Point result{};
    for(int k=0;k<3;++k){
        double sum=a[k]+b[k],z=sum-a[k];
        if(!std::isfinite(sum)||(a[k]-(sum-z))+(b[k]-z)!=0||sum/2*2!=sum)return {};
        result[k]=sum/2;
    }
    return result;
}
struct Feature { Point local;QPointF pixel;QString label;Uuid id; };
class PointOverlay final:public QWidget {
    Viewport* view;
    const Scene& scene;
    Uuid source;
    std::optional<Feature> first;
    std::vector<Feature> features;
    std::function<void(Transform)> apply;
    QString message;
    void collect(){
        features.clear();
        for(auto& e:scene.entities()){
            if(!e.parent.empty()||!e.building||!e.building->figure||
               (e.id==source)==bool(first))continue;
            auto& def=*e.building->figure;
            auto g=evaluate(def);
            auto matrix=scene.worldMatrix(e.id);
            auto add=[&](Point p,QString label){
                auto q=view->screenRing({mapped(matrix,p)});
                if(!q.empty())features.push_back({p,q.front(),label,e.id});
            };
            for(auto p:g.vertices)add(p,"vértice");
            std::set<std::pair<size_t,size_t>> edges;
            for(auto& f:g.faces){
                auto& r=f.loop;
                for(size_t i=0;i<r.size();++i){
                    auto a=r[i],b=r[(i+1)%r.size()];
                    if(!edges.insert(std::minmax(a,b)).second)continue;
                    if(auto m=midpoint(g.vertices[a],g.vertices[b])){
                        add(*m,"punto medio");
                        if(auto q=midpoint(g.vertices[a],*m))add(*q,"borde ¼");
                        if(auto q=midpoint(g.vertices[b],*m))add(*q,"borde ¾");
                    }
                }
                // The intersection of both bisected diagonals is inside a
                // non-degenerate parallelogram, including an oblique one.
                if(r.size()==4){
                    auto a=midpoint(g.vertices[r[0]],g.vertices[r[2]]);
                    auto b=midpoint(g.vertices[r[1]],g.vertices[r[3]]);
                    if(a&&a==b)add(*a,"centro de cara");
                }
            }
        }
        message=first?"Elegí el destino · Esc para cancelar":"Elegí el punto de la figura seleccionada · Esc para cancelar";
        update();
    }
public:
    PointOverlay(Viewport* v,const Scene& scene,const Entity& e,std::function<void(Transform)> fn)
        :QWidget(v),view(v),scene(scene),source(e.id),apply(std::move(fn)){
        setObjectName("anchorOverlay");setGeometry(v->property("editorArea").isValid()?v->property("editorArea").toRect():v->rect());setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_DeleteOnClose);collect();show();setFocus();
    }
    void paintEvent(QPaintEvent*)override{
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        for(auto& f:features){
            p.setPen(QPen(QColor("#121c31"),1));
            p.setBrush(f.label=="vértice"?QColor("#ffe279"):QColor("#73f4d2"));
            p.drawEllipse(f.pixel,4,4);
        }
        if(first){p.setPen(QPen(Qt::white,3));p.drawEllipse(first->pixel,7,7);}
        p.fillRect(0,0,width(),30,QColor("#162339"));p.setPen(Qt::white);p.drawText(8,20,message);
    }
    void keyPressEvent(QKeyEvent* e)override{if(e->key()==Qt::Key_Escape)close();}
    void mousePressEvent(QMouseEvent* e)override{
        if(e->button()!=Qt::LeftButton){close();return;}
        try{
            const Feature* picked=nullptr;
            double best=10;
            if(auto r=window()->findChild<QSpinBox*>("magnetRadius"))best=r->value();
            for(auto& f:features){
                double d=QLineF(f.pixel,e->position()).length();
                if(d<best){best=d;picked=&f;}
            }
            if(!picked)return;
            if(!first){first=*picked;collect();return;}
            auto& dest=scene.entity(picked->id);
            auto t=scene.entity(source).local;
            auto goal=positionOf(dest.local,picked->local);
            t.constructed=goal;t.constructed->pivot=first->local;
            refreshPosition(t);
            if(!(positionOf(t,first->local)==goal))throw std::invalid_argument("Coincidencia indeterminada");
            auto text=QString("Coincidencia puntual certificada · %1 con %2 de %3.\n"
                "Solo se trasladará la figura seleccionada. Puede perder contactos anteriores. "
                "No se crea un vínculo ni se certifica el paso. ¿Aplicar?")
                .arg(first->label,picked->label,QString::fromStdString(dest.name));
            if(QMessageBox::question(view,"Anclar por puntos",text,QMessageBox::Yes|QMessageBox::Cancel,
                QMessageBox::Cancel)==QMessageBox::Yes){apply(t);close();}
        }catch(const std::exception& ex){message=QString::fromUtf8(ex.what());update();}
    }
};
class GeometryOverlay final:public QWidget {
    Viewport* view;
    Entity entity;
    QMatrix4x4 world;
    Mesh mesh;
    int mode;
    std::function<void(Entity,bool)> commit;
    std::optional<Frame> plane;
    std::optional<Vec> origin,cursor;
    QPointF press;
    int selectedFace=-1;
    std::vector<std::vector<size_t>> elements;
    std::set<size_t> selected;
    std::optional<Mesh> preview;
    QString hint;
    bool anchor=false;
    int radius=10;
    Vec pos(size_t i)const{return world.map(vector(mesh.vertices[i]));}
    QPolygonF polygon(const std::vector<size_t>& ids,const Mesh& g)const{
        Ring ring;
        for(auto i:ids)ring.push_back(mapped(worldMatrix,g.vertices.at(i)));
        return view->screenRing(ring);
    }
    Matrix worldMatrix;
    std::pair<Vec,Vec> ray(QPointF px)const{
        bool ok;
        auto inv=view->displayMatrix().inverted(&ok);
        if(!ok)throw std::invalid_argument("Vista no invertible");
        Vec p(2*px.x()/width()-1,1-2*px.y()/height(),-1);
        Vec q=inv.map(Vec(p.x(),p.y(),1));
        auto a=inv.map(p);return {a,(q-a).normalized()};
    }
    Vec intersect(QPointF px,const Frame& f)const{
        auto [a,d]=ray(px);
        double den=dot(d,f.y);
        if(!den)throw std::invalid_argument("La vista es paralela a la cara");
        double t=dot(f.origin-a,f.y)/den;
        if(t<0)throw std::invalid_argument("Cara detrás de la cámara");
        return a+float(t)*d;
    }
    Ring face(size_t i)const{
        Ring r;
        for(auto j:mesh.faces[i].loop)r.push_back(mesh.vertices[j]);
        return r;
    }
    Frame frame(size_t i)const{
        Frame f(face(i));
        f.origin=world.map(f.origin);
        auto z=world.mapVector(f.z);
        f.x=world.mapVector(f.x).normalized();
        f.y=Vec::crossProduct(z,f.x).normalized();
        f.z=Vec::crossProduct(f.x,f.y).normalized();
        if(f.y.isNull())throw std::invalid_argument("Transformación incompatible");
        return f;
    }
    int pick(QPointF px)const{
        int best=-1;
        double score=mode==0||mode==3?std::numeric_limits<double>::infinity():12.;
        double closest=std::numeric_limits<double>::infinity();
        auto [eye,dir]=ray(px);
        for(size_t i=0;i<elements.size();++i){
            auto poly=polygon(elements[i],mesh);
            if(poly.isEmpty())continue;
            double value;
            if(mode==0||mode==3){
                if(!poly.containsPoint(px,Qt::OddEvenFill))continue;
                auto f=frame(i);
                double den=dot(dir,f.y);
                if(den==0)continue;
                value=dot(f.origin-eye,f.y)/den;
                if(value<0)continue;
            }else{
                auto p=poly.first();
                if(mode==2){
                    auto d=poly.last()-p;
                    if(d.manhattanLength()>0)p+=d*std::clamp(QPointF::dotProduct(px-p,d)/QPointF::dotProduct(d,d),0.,1.);
                }
                value=QLineF(p,px).length();
            }
            double depth=dot(pos(elements[i][0])-eye,dir);
            if(value<score||(best>=0&&value==score&&depth<closest)){
                score=value;best=int(i);closest=depth;
            }
        }
        return best;
    }
    Vec onPlane(QPointF px){
        auto p=intersect(px,*plane);
        if(!anchor)return p;
        auto& loop=mesh.faces[selectedFace].loop;
        double best=radius;
        Vec result=p;
        int priority=0;
        auto candidate=[&](Vec v,int rank){
            auto q=view->screenRing({point(v)});
            if(q.isEmpty())return;
            auto length=QLineF(px,q[0]).length();
            if(length>radius||rank<priority||(rank==priority&&length>=best))return;
            result=v;best=length;priority=rank;
        };
        for(size_t i=0;i<loop.size();++i){
            auto a=pos(loop[i]),b=pos(loop[(i+1)%loop.size()]);
            candidate(a,3);candidate((a+b)/2,2);
            auto d=b-a;
            if(dot(d,d)>0)candidate(a+d*float(std::clamp(dot(p-a,d)/dot(d,d),0.,1.)),1);
        }
        hint=priority?"Ajuste visual temporal · sin vínculo":"Plano temporal · elegí dos esquinas";
        return result;
    }
    void drawFigure(){
        auto delta=*cursor-*origin;
        auto d=std::make_shared<Definition>();
        d->base.width=std::abs(dot(delta,plane->x));d->base.depth=std::abs(dot(delta,plane->z));
        profile(d->base);
        Entity e{QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),"Figura",{},sample::cube,{}};
        auto center=(*cursor+*origin)/2;
        e.local.position={center.x(),center.y(),center.z()};
        e.local.rotationDegrees=plane->angles();
        e.building.emplace().figure=d;
        hide();commit(e,true);close();
    }
    void change(){
        if(selected.empty())return;
        Change c;
        c.face=*selected.begin();
        std::set<size_t> ids;
        for(auto i:selected)for(auto v:elements.at(i))ids.insert(v);
        c.points.assign(ids.begin(),ids.end());
        QDialog dialog(view);dialog.setWindowTitle("Geometría editable · vista previa");
        QFormLayout form(&dialog);
        QComboBox action,axis;
        auto add=[&](QString text,Operation op){action.addItem(text,int(op));};
        add("Trasladar",Operation::Move);
        if(ids.size()>1){
            add("Rotar",Operation::Rotate);add("Escalar",Operation::Scale);add("Alinear",Operation::Align);
        }
        if(ids.size()==2){add("Insertar punto medio",Operation::Split);add("Fusionar",Operation::Merge);}
        if(ids.size()==1)add("Eliminar vértice",Operation::Remove);
        if(mode==3&&selected.size()==1){
            add("Extruir cara",Operation::Extrude);add("Eliminar cara",Operation::RemoveFace);
        }
        form.addRow("Operación",&action);
        axis.addItems({"X","Y","Z"});axis.setCurrentIndex(1);form.addRow("Eje local",&axis);
        QDoubleSpinBox offset[3],value;
        for(int k=0;k<3;++k){
            offset[k].setDecimals(6);offset[k].setRange(-9999,9999);
            offset[k].setValue(drag[k]);
            form.addRow(QString("Δ %1 local (m)").arg(QChar("XYZ"[k])),&offset[k]);
        }
        value.setDecimals(6);value.setRange(-9999,9999);value.setValue(1);
        form.addRow("Distancia, factor o grados",&value);
        QLabel status;status.setWordWrap(true);status.setMinimumWidth(260);form.addRow(&status);
        QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
        form.addRow(&buttons);
        connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
        connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        auto refresh=[&]{
            c.op=Operation(action.currentData().toInt());c.axis=axis.currentIndex();
            c.value=value.value();
            for(int k=0;k<3;++k){c.delta[k]=offset[k].value();offset[k].setEnabled(c.op==Operation::Move);}
            axis.setEnabled(c.op==Operation::Rotate||c.op==Operation::Align);
            value.setEnabled(c.op==Operation::Rotate||c.op==Operation::Scale||c.op==Operation::Extrude);
            preview.reset();
            try{preview=modified(mesh,c);status.setText("Contorno propuesto en amarillo");}
            catch(const std::exception& ex){status.setText(QString::fromUtf8(ex.what()));}
            buttons.button(QDialogButtonBox::Ok)->setEnabled(preview.has_value());update();
        };
        for(auto s:dialog.findChildren<QDoubleSpinBox*>())connect(s,&QDoubleSpinBox::valueChanged,&dialog,refresh);
        for(auto s:{&axis,&action})connect(s,&QComboBox::currentIndexChanged,&dialog,refresh);
        refresh();dialog.move(view->mapToGlobal(QPoint(8,45)));
        if(dialog.exec()==QDialog::Accepted&&preview){
            auto d=std::make_shared<Definition>(*entity.building->figure);
            d->direct=std::move(*preview);entity.building->figure=d;
            hide();commit(entity,false);close();
        }else{preview.reset();update();}
    }
    Point drag{};
public:
    GeometryOverlay(Viewport* v,const Scene& s,Entity e,int m,std::function<void(Entity,bool)> fn)
        :QWidget(v),view(v),entity(std::move(e)),world(s.modelMatrix(entity.id).data()),
         mesh(evaluate(*entity.building->figure)),mode(m),commit(std::move(fn)),worldMatrix(s.modelMatrix(entity.id)){
        setObjectName("geometryOverlay");setGeometry(v->property("editorArea").isValid()?v->property("editorArea").toRect():v->rect());setMouseTracking(true);
        setAttribute(Qt::WA_DeleteOnClose);setFocusPolicy(Qt::StrongFocus);
        if(mode==1)for(size_t i=0;i<mesh.vertices.size();++i)elements.push_back({i});
        else if(mode==2){
            std::set<std::pair<size_t,size_t>> seen;
            for(auto& f:mesh.faces)for(size_t i=0;i<f.loop.size();++i){
                auto key=std::minmax(f.loop[i],f.loop[(i+1)%f.loop.size()]);
                if(seen.insert(key).second)elements.push_back({key.first,key.second});
            }
        }else for(auto& f:mesh.faces)elements.push_back(f.loop);
        for(auto a:v->window()->findChildren<QAction*>())if(a->text()=="Anclar")anchor=a->isChecked();
        if(auto r=v->window()->findChild<QSpinBox*>("magnetRadius"))radius=r->value();
        hint=mode?"Clic o arrastre · Ctrl para sumar · Enter para editar · Esc para salir":
                  "Elegí una cara plana · referencia temporal sin vínculo · Esc para salir";
        show();setFocus();
    }
    void paintEvent(QPaintEvent*)override{
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        for(size_t i=0;i<elements.size();++i){
            auto poly=polygon(elements[i],mesh);if(poly.isEmpty())continue;
            bool active=selected.count(i)||selectedFace==int(i);
            p.setPen(QPen(active?QColor("#ffe062"):QColor("#6eeadf"),active?3:1));
            p.setBrush(active?QColor(255,207,0,65):QColor(0,0,0,0));
            if(mode==1)p.drawEllipse(poly[0],5,5);
            else if(mode==2)p.drawLine(poly[0],poly[1]);
            else p.drawPolygon(poly);
        }
        p.setPen(QPen(QColor("#ffdc5b"),2));p.setBrush(Qt::NoBrush);
        if(preview)for(auto& f:preview->faces)p.drawPolygon(polygon(f.loop,*preview));
        if(cursor){
            auto pix=view->screenRing({point(*cursor)});
            if(!pix.isEmpty())p.drawEllipse(pix.front(),5,5);
            if(origin){
                Vec shift=plane->x*float(dot(*cursor-*origin,plane->x));
                p.drawPolygon(view->screenRing({point(*origin),point(*origin+shift),point(*cursor),point(*cursor-shift)}));
            }
        }
        p.fillRect(0,0,width(),32,QColor("#15243a"));p.setPen(Qt::white);p.drawText(8,21,hint);
    }
    void keyPressEvent(QKeyEvent* e)override{
        if(e->key()==Qt::Key_Escape)close();
        else if(mode&&e->key()==Qt::Key_Return)change();
    }
    void mousePressEvent(QMouseEvent* e)override{
        if(e->button()!=Qt::LeftButton){close();return;}
        try{
            press=e->position();drag={};
            if(!mode&&plane){
                cursor=onPlane(press);
                if(!origin)origin=cursor;else drawFigure();
            }else{
                int i=pick(press);
                if(i<0){selected.clear();update();return;}
                if(!mode){
                    auto& d=*entity.building->figure;
                    if(!d.direct&&int(d.kind)>=2&&mesh.faces[i].region==Region::Side)
                        throw std::invalid_argument("Superficie curva. Seleccioná una tapa plana");
                    plane=frame(i);selectedFace=i;hint="Marcá dos esquinas sobre el plano temporal";
                }else if(e->modifiers()&Qt::ControlModifier){
                    if(!selected.erase(i))selected.insert(i);
                }else selected={size_t(i)};
            }
        }catch(const std::exception& ex){hint=QString::fromUtf8(ex.what());}
        update();
    }
    void mouseMoveEvent(QMouseEvent* e)override{
        if(!mode&&plane)try{cursor=onPlane(e->position());update();}
        catch(const std::exception& ex){hint=QString::fromUtf8(ex.what());}
    }
    void mouseReleaseEvent(QMouseEvent* e)override{
        if(!mode||selected.empty()||e->button()!=Qt::LeftButton||e->modifiers()&Qt::ControlModifier)return;
        try{
            auto first=pos(elements[*selected.begin()][0]);
            auto vp=view->displayMatrix();
            auto projected=vp.map(first);
            auto unproject=[&](QPointF v){
                return vp.inverted().map(Vec(2*v.x()/width()-1,1-2*v.y()/height(),projected.z()));
            };
            drag=point(world.inverted().mapVector(unproject(e->position())-unproject(press)));
            change();
        }catch(const std::exception& ex){hint=QString::fromUtf8(ex.what());update();}
    }
};
}
void endGeometryTool(Viewport* view){
    for(auto child:view->children())if(dynamic_cast<GeometryOverlay*>(child)||dynamic_cast<PointOverlay*>(child))
        static_cast<QWidget*>(child)->close();
}
void anchorTool(Viewport* view,const Scene& scene,const Entity& e,std::function<void(Transform)> fn){
    endGeometryTool(view);
    new PointOverlay(view,scene,e,std::move(fn));
}
void geometryTool(Viewport* view,const Scene& s,const Entity& e,int mode,std::function<void(Entity,bool)> commit){
    endGeometryTool(view);
    new GeometryOverlay(view,s,e,mode,std::move(commit));
}
}
