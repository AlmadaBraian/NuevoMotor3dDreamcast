#include "Preferences.h"
#include "GeometryTool.h"
#include "TexturePanel.h"
#include "scene/AppearanceGeometry.h"
#include "scene/Figures.h"
#include "MainWindow.h"
#include "Viewport.h"
#include "scene/SampleScene.h"
#include "scene/Spatial.h"
#include <QtWidgets>
#include <cmath>
#include <map>

namespace en {
namespace {
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
// Compact editors change only the chosen application. A color/image edit
// forks the material while a mapping edit retains the shared resource.
const Paint* binding(const Construction& b,int target){
    if(!b.appearance)return nullptr;
    auto& slotsByTarget=b.appearance->slotsByTarget;
    if(auto it=slotsByTarget.find(target);it!=slotsByTarget.end())return &it->second;
    if(target>=0){
        auto g=figures::evaluate(*mapping::domain(b));
        return b.appearance->resolve(target,g.faces.at(target).region!=figures::Region::Side);
    }
    auto it=slotsByTarget.find(mapping::Whole);
    return it==slotsByTarget.end()?nullptr:&it->second;
}
Finish effective(const Construction& b,int target){
    auto p=binding(b,target);
    if(!p)return b.faces[target==mapping::Sides];
    auto& m=*p->material;
    Finish f;f.tint=m.color;
    if(m.texture){f.png=m.texture->image->png;f.label=m.texture->image->label;}
    f.scale=p->projection.size[0];f.repeat=p->projection.repeat[0];f.degrees=p->projection.degrees;
    return f;
}
void revise(Construction& b,int target,const Finish& f,std::shared_ptr<const mapping::Texture> picked){
    auto p=binding(b,target);
    if(!p){
        if(target!=mapping::Sides)b.faces[0]=f;
        if(target!=mapping::Caps)b.faces[1]=f;
        return;
    }
    auto old=effective(b,target);
    if(old.png==f.png&&old.tint==f.tint&&old.repeat==f.repeat&&old.scale==f.scale&&old.degrees==f.degrees)return;
    auto copy=std::make_shared<mapping::Appearance>(*b.appearance);
    auto& a=copy->slotsByTarget[target];a=*p;
    if(f.repeat!=old.repeat)a.projection.repeat={f.repeat,f.repeat};
    if(f.scale!=old.scale)a.projection.size={f.scale,f.scale};
    if(f.degrees!=old.degrees)a.projection.degrees=f.degrees;
    if(f.png!=old.png||f.tint!=old.tint){
        auto m=std::make_shared<mapping::Surface>(*a.material);
        m->id=fresh();m->color=f.tint;
        if(f.png!=old.png){
            m->texture.reset();
            if(picked&&picked->image->png==f.png)m->texture=picked;
            else if(!f.png.empty()){
                auto s=std::make_shared<mapping::Source>();s->png=f.png;s->label=f.label.empty()?"Textura":f.label;s->id=fresh();
                auto t=std::make_shared<mapping::Texture>();t->id=fresh();t->image=s;m->texture=t;
            }
        }
        m->name=(m->texture?m->texture->image->label:"Color")+std::string(" · particular");
        a.material=m;
    }
    b.appearance=copy;
}
QString describe(const Construction& b,int target){
    auto p=binding(b,target);
    auto label=p?QString::fromStdString(p->material->name):QString("Acabado anterior");
    if(p)label+=QString(" · U/V %1 × %2 · escala %3 × %4 · %5°").arg(p->projection.repeat[0]).arg(p->projection.repeat[1]).arg(p->projection.size[0]).arg(p->projection.size[1]).arg(p->projection.degrees);
    return label;
}
Ring face(double y){return {{-.5,y,-.5},{.5,y,-.5},{.5,y,.5},{-.5,y,.5}};}
std::string encode(const QImage& image){
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    if(!image.save(&buffer,"PNG"))return {};
    return bytes.toBase64().toStdString();
}
}

// Exclusions live in the support frame. Only replace the owned contour.
void refreshConstruction(Scene& scene){
    std::map<Uuid,const Entity*> owned;
    for(auto& e:scene.entities())if(e.building&&!e.building->exclusion.empty()){
        if(!owned.emplace(e.building->exclusion,&e).second)
            throw std::invalid_argument("Exclusión compartida");
    }
    for(auto& s:scene.space.supports){
        if(owned.empty())break;
        auto world=evaluated(scene,s);
        world.anchor.clear();
        std::vector<size_t> changed;
        for(size_t i=0;i<world.cuts.size();++i){
            auto& cut=world.cuts[i];
            auto it=owned.find(cut.id);
            if(cut.hole||it==owned.end())continue;
            auto y=world.points.at(0)[1];
            for(auto p:world.points)if(p[1]!=y)
                throw std::invalid_argument("La pared requiere un apoyo horizontal");
            cut.points=face(-.5);
            auto matrix=scene.worldMatrix(it->second->id);
            for(auto& p:cut.points){p=mapped(matrix,p);p[1]=y;}
            owned.erase(it);
            changed.push_back(i);
        }
        // Validate all regenerated footprints together, including new walls.
        if(!changed.empty()){
            auto local=attached(scene,world,s.anchor);
            for(auto i:changed)s.cuts[i].points=std::move(local.cuts[i].points);
        }
    }
    if(!owned.empty())throw std::invalid_argument("Desvinculá la pared antes de quitar su apoyo o exclusión");
}

void MainWindow::figureDialog(Entity e,bool create){
    using namespace figures;
    if(create)TexturePanel::get(this)->seed(e);
    Definition initial=*e.building->figure;
    QDialog dialog(this);
    dialog.setWindowTitle("Construcción · Figura paramétrica");
    auto layout=new QGridLayout(&dialog);
    auto tabs=new QTabWidget;
    layout->addWidget(tabs,0,0);
    auto page=[&](QString title){
        auto w=new QWidget;
        tabs->addTab(w,title);
        return new QFormLayout(w);
    };
    auto form=page("Figura");
    auto combo=[&](QString title,QStringList labels,int value){
        auto c=new QComboBox;
        c->addItems(labels);c->setCurrentIndex(value);
        form->addRow(title,c);
        return c;
    };
    auto number=[&](QString label,double v,double lo=.001,double hi=10000,int decimals=6){
        auto spin=new QDoubleSpinBox;
        spin->setDecimals(decimals);spin->setRange(lo,hi);spin->setValue(v);
        spin->setSingleStep(decimals?.1:1);
        form->addRow(label,spin);
        return spin;
    };
    auto presets=new QComboBox;
    presets->addItems({"Personalizada","Cubo","Prisma rectangular","Cilindro","Cono","Pirámide",
        "Esfera","Prisma triangular","Prisma poligonal","Semiesfera"});
    form->addRow("Figura 3D",presets);
    auto kind=combo("Tipo",{"Figura 2D","Extrusión / prisma","Esfera / elipsoide","Semiesfera"},int(initial.kind));
    kind->setObjectName("figureKind");
    auto shape=combo("Perfil",{"Rectángulo","Cuadrado","Triángulo","Círculo","Elipse","Polígono regular",
        "Polígono libre","Trapecio","Semicírculo"},int(initial.base.shape));
    shape->setObjectName("figureShape");
    auto w=number("Ancho o diámetro (m)",initial.base.width);
    auto depth=number("Fondo (m)",initial.base.depth);
    auto upper=number("Base menor (m)",initial.base.upperWidth);
    auto segments=number("Segmentos",initial.base.segments,3,512,0);
    auto bands=number("Franjas",initial.bands,2,256,0);
    auto length=number("Altura o espesor (m)",initial.extrusion.length);
    auto freeText=new QPlainTextEdit;
    freeText->setPlaceholderText("Un vértice X Z por línea");
    for(auto p:initial.base.outline)freeText->appendPlainText(QString("%1 %2").arg(p[0],0,'g',17).arg(p[2],0,'g',17));
    freeText->setMaximumHeight(105);
    form->addRow("Perfil libre",freeText);
    form=page("Extrusión");
    auto& ext=initial.extrusion;
    auto growth=combo("Crecimiento",{"Directo","Opuesto","Centrado"},int(ext.growth));
    auto scale=number("Escala final",ext.endScale,0,100);
    form->addRow(new QLabel("1 · Prisma o cilindro\n0 · Pirámide o cono\nEntre 0 y 1 · Tronco"));
    QDoubleSpinBox* dir[3];
    for(int i=0;i<3;++i)dir[i]=number(QString("Dirección %1").arg("XYZ"[i]),ext.direction[i],-10000);
    auto start=new QCheckBox("Cerrar inicio"),end=new QCheckBox("Cerrar extremo");
    start->setChecked(ext.startCap);end->setChecked(ext.endCap);
    form->addRow(start);form->addRow(end);
    form=page("Transformación");
    QDoubleSpinBox *position[3],*rotation[3];
    for(int i=0;i<3;++i){
        position[i]=number(QString("Posición %1 (m)").arg(QChar("XYZ"[i])),e.local.position[i],-9999,9999,9);
        rotation[i]=number(QString("Giro %1 (°)").arg(QChar("XYZ"[i])),e.local.rotationDegrees[i],-360,360,9);
        position[i]->setEnabled(!e.local.constructed);
        rotation[i]->setEnabled(!e.local.constructed);
    }
    if(e.local.constructed)form->addRow(new QLabel("Usá el manipulador para conservar el pivote construido."));
    form=page("Materiales");
    QComboBox* images[2];
    std::shared_ptr<const mapping::Texture> picked[2];
    QDoubleSpinBox *repeat[2],*tile[2],*turn[2];
    auto addImage=[](QComboBox* list,const Finish& m){
        if(m.png.empty())return;
        auto bytes=QByteArray::fromStdString(m.png);
        if(list->findData(bytes)>=0)return;
        QPixmap pix;
        pix.loadFromData(QByteArray::fromBase64(bytes),"PNG");
        list->addItem(QIcon(pix),QString::fromStdString(m.label),bytes);
    };
    QLineEdit* color[2];
    for(int i=0;i<2;++i){
        int key=i?mapping::Sides:mapping::Caps;
        auto finish=effective(*e.building,key);
        color[i]=new QLineEdit(QString::fromStdString(finish.tint));
        form->addRow(i?"Laterales / curva":"Tapas / plano",color[i]);
        auto list=images[i]=new QComboBox;
        list->addItem("Sin textura",QByteArray());
        for(auto& item:scene_.entities())if(item.building)
            for(auto& m:item.building->faces)addImage(list,m);
        addImage(list,finish);
        if(!finish.png.empty())list->setCurrentIndex(list->findData(QByteArray::fromStdString(finish.png)));
        auto browse=new QPushButton("Biblioteca…");browse->setObjectName("chooseTexture");
        auto row=new QHBoxLayout;
        row->addWidget(list);row->addWidget(browse);
        form->addRow("Textura",row);
        connect(browse,&QPushButton::clicked,&dialog,[&,list,i]{
            auto paint=TexturePanel::get(this)->choose(&dialog);
            if(!paint.material)return;
            picked[i]=paint.material->texture;
            auto src=picked[i]->image;
            Finish m;m.png=src->png;m.label=src->label;
            addImage(list,m);
            list->setCurrentIndex(list->findData(QByteArray::fromStdString(m.png)));
        });
        repeat[i]=number("Repetición",finish.repeat,.01,100);
        tile[i]=number("Escala UV",finish.scale,.01,100);
        turn[i]=number("Giro UV (°)",finish.degrees,-3600,3600);
        if(auto p=binding(*e.building,key)){
            for(auto c:{repeat[i],tile[i]})c->setRange(.0001,10000);
            repeat[i]->setValue(finish.repeat);tile[i]->setValue(finish.scale);
            auto& t=p->projection;
            if(t.repeat[0]!=t.repeat[1]||t.size[0]!=t.size[1]){
                repeat[i]->setEnabled(false);tile[i]->setEnabled(false);
            }
            auto note=new QLabel(describe(*e.building,key)+" · Ajuste particular. Las caras específicas tienen prioridad. Para U/V independientes usá Materiales y UV.");
            note->setWordWrap(true);form->addRow(note);
        }
    }
    form->addRow(new QLabel("Color hexadecimal · #RRGGBB"));
    connect(presets,&QComboBox::activated,&dialog,[&](int i){
        if(!i)return;
        const Shape types[]={Shape::Rectangle,Shape::Square,Shape::Rectangle,Shape::Circle,Shape::Circle,
            Shape::Square,Shape::Circle,Shape::Triangle,Shape::Regular,Shape::Circle};
        kind->setCurrentIndex(i==6?2:i==9?3:1);
        shape->setCurrentIndex(int(types[i]));
        scale->setValue(i==4||i==5?0:1);
        if(i==1||i==6||i==9){depth->setValue(w->value());length->setValue(w->value());}
        if(i==8)segments->setValue(6);
        for(int k=0;k<3;++k)dir[k]->setValue(k==1);
        start->setChecked(true);end->setChecked(true);
    });
    auto support=new QCheckBox("Crear apoyo en la cara superior");
    support->setObjectName("figureSupport");
    support->setVisible(create);
    layout->addWidget(support,3,0,1,2);
    auto preview=new QLabel;
    layout->addWidget(preview,0,1);
    auto message=new QLabel;
    message->setWordWrap(true);
    layout->addWidget(message,1,0,1,2);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    buttons->button(QDialogButtonBox::Ok)->setText(create?"Crear figura":"Aplicar");
    layout->addWidget(buttons,2,0,1,2);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    auto refresh=[&]{
        auto ok=buttons->button(QDialogButtonBox::Ok);
        ok->setEnabled(false);
        preview->clear();
        try{
            auto d=std::make_shared<Definition>(initial);
            d->kind=Kind(kind->currentIndex());
            bool round=kind->currentIndex()>=2;
            tabs->setTabEnabled(1,!initial.direct&&d->kind==Kind::Extruded);
            shape->setEnabled(!round);
            auto& p=d->base;
            p.shape=Shape(shape->currentIndex());
            freeText->setEnabled(!round&&p.shape==Shape::Free);
            upper->setEnabled(!round&&p.shape==Shape::Trapezoid);
            bands->setEnabled(round);
            length->setEnabled(d->kind!=Kind::Flat);
            p.width=w->value();p.depth=depth->value();p.upperWidth=upper->value();
            p.segments=int(segments->value());d->bands=int(bands->value());
            if(freeText->isEnabled()){
                p.outline.clear();
                for(auto line:freeText->toPlainText().split('\n')){
                    if(line.trimmed().isEmpty())continue;
                    auto parts=line.simplified().replace(',','.').split(' ');
                    bool xok,zok;
                    double x=parts.value(0).toDouble(&xok),z=parts.value(1).toDouble(&zok);
                    if(parts.size()!=2||!xok||!zok||p.outline.size()>=512)
                        throw std::invalid_argument("Usá dos coordenadas por línea y hasta 512 vértices");
                    p.outline.push_back({x,0,z});
                }
            }
            auto& ex=d->extrusion;
            ex.length=length->value();ex.endScale=scale->value();
            ex.growth=Growth(growth->currentIndex());
            for(int i=0;i<3;++i)ex.direction[i]=dir[i]->value();
            ex.startCap=start->isChecked();ex.endCap=end->isChecked();
            for(int i=0;i<2;++i){
                QColor c(color[i]->text());
                if(!c.isValid())throw std::invalid_argument("Color inválido");
                Finish m;
                m.tint=c.name().toStdString();
                m.png=images[i]->currentData().toByteArray().toStdString();
                m.label=m.png.empty()?std::string{}:images[i]->currentText().toStdString();
                m.repeat=repeat[i]->value();m.scale=tile[i]->value();m.degrees=turn[i]->value();
                revise(*e.building,i?mapping::Sides:mapping::Caps,m,picked[i]);
            }
            if(!e.local.constructed)for(int i=0;i<3;++i){
                e.local.position[i]=float(position[i]->value());
                e.local.rotationDegrees[i]=float(rotation[i]->value());
            }
            if(initial.direct)*d=initial;
            auto g=evaluate(*d);
            QPixmap pix(320,320);pix.fill(QColor("#182330"));
            QPainter painter(&pix);painter.setRenderHint(QPainter::Antialiasing);
            double radius=.001;
            for(auto v:g.vertices)radius=std::max(radius,std::hypot(v[0],v[1],v[2]));
            painter.translate(160,160);
            painter.setPen(QColor("#8cd6e8"));
            QMatrix4x4 orientation;
            for(int i=2;i>=0;--i)orientation.rotate(e.local.rotationDegrees[i],i==0,i==1,i==2);
            for(auto& face:g.faces){
                QPolygonF poly;
                for(auto index:face.loop){
                    auto point=g.vertices[index];
                    auto v=orientation.map(QVector3D(point[0],point[1],point[2]));
                    poly<<QPointF(.8*v[0]-.6*v[2],.3*v[0]+.4*v[2]-.86*v[1])*(145/radius);
                }
                auto tint=QColor(color[face.region==Region::Side?1:0]->text());
                tint.setAlpha(70);painter.setBrush(tint);
                painter.drawPolygon(poly);
            }
            painter.end();preview->setPixmap(pix);
            message->setText(QString("%1 vértices · %2 caras").arg(g.vertices.size()).arg(g.faces.size()));
            e.building->figure=d;
            if(create)e.name=(round?kind->currentText():shape->currentText()).toStdString();
            ok->setEnabled(true);
        }catch(const std::exception& ex){message->setText(QString::fromUtf8(ex.what()));}
    };
    for(auto c:tabs->findChildren<QComboBox*>())connect(c,&QComboBox::currentIndexChanged,&dialog,refresh);
    for(auto c:tabs->findChildren<QDoubleSpinBox*>())connect(c,&QDoubleSpinBox::valueChanged,&dialog,refresh);
    for(auto c:{start,end})connect(c,&QCheckBox::toggled,&dialog,refresh);
    for(auto c:color)connect(c,&QLineEdit::textChanged,&dialog,refresh);
    connect(freeText,&QPlainTextEdit::textChanged,&dialog,refresh);
    if(initial.direct){
        tabs->setTabEnabled(0,false);tabs->setCurrentIndex(3);
        tabs->setTabEnabled(1,false);
    }
    refresh();
    while(dialog.exec()==QDialog::Accepted){
        try{
            auto next=state();
            auto items=scene_.entities();
            if(e.building->appearance)mapping::verify(*e.building->appearance,figures::evaluate(*mapping::domain(*e.building)));
            if(create)items.push_back(e);
            else for(auto& item:items)if(item.id==e.id)item=e;
            next.scene=Scene(scene_.id(),std::move(items));
            next.scene.space=scene_.space;next.scene.shows=scene_.shows;
            if(create&&support->isChecked()){
                auto points=topFace(*e.building->figure);
                next.scene.space.supports.push_back({fresh(),e.id,{},e.name,"face",points,{}});
            }
            if(!create){
                const auto& original=*scene_.entity(e.id).building->figure;
                auto old=evaluate(original),updated=evaluate(*e.building->figure);
                bool changed=old.vertices!=updated.vertices||old.faces.size()!=updated.faces.size()
                    ||original.extrusion.endCap!=e.building->figure->extrusion.endCap;
                if(changed)for(auto& s:next.scene.space.supports)if(s.anchor==e.id&&s.source!="manual"){
                    if(s.source!="face"||s.edited||s.points!=topFace(original))
                        throw std::invalid_argument("Revisá el apoyo editado o aproximado antes de cambiar la geometría");
                    auto points=topFace(*e.building->figure);
                    if(points!=s.points&&QMessageBox::question(&dialog,"Actualizar apoyo",
                        "El contorno cambia y puede perder contactos. ¿Actualizarlo?",
                        QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
                    s.points=std::move(points);
                }
            }
            validate(next.scene);
            next.selection={e.id};
            push(std::move(next));return;
        }catch(const std::exception& ex){
            QMessageBox::warning(&dialog,"Figura inválida",QString::fromUtf8(ex.what()));
        }
    }
}

namespace {
// A one-shot overlay projects the authored loops, never the render triangles.
class ProfileOverlay final : public QWidget {
    Viewport* view;
    figures::Definition def;
    QMatrix4x4 world;
    int mode;
    QPointF start;
    int index=-1;
    std::vector<QPolygonF> paths;
    std::function<void(figures::Definition)> apply;
    QPointF project(Point p)const{
        auto v=(view->displayMatrix()*world)*QVector4D(p[0],p[1],p[2],1);
        if(v.w()<=0)throw std::invalid_argument("Encuadrá la figura completa");
        return {(1+v.x()/v.w())*width()/2,(1-v.y()/v.w())*height()/2};
    }
    Point local(QPointF px)const{
        bool ok;
        auto inv=(view->displayMatrix()*world).inverted(&ok);
        QVector3D a(2*px.x()/width()-1,1-2*px.y()/height(),-1);
        auto b=inv.map(QVector3D(a.x(),a.y(),1));
        a=inv.map(a);
        auto d=b-a;
        if(!ok||!d.y())throw std::invalid_argument("Cambiá el ángulo de la vista");
        auto p=a-d*(a.y()/d.y());
        return {p.x(),0,p.z()};
    }
public:
    ProfileOverlay(Viewport* v,const Entity& entity,const Scene& scene,int m,
                   std::function<void(figures::Definition)> fn)
        :QWidget(v),view(v),def(*entity.building->figure),world(scene.modelMatrix(entity.id).data()),
         mode(m),apply(std::move(fn)){
        setGeometry(v->rect());setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_DeleteOnClose);
        if(mode==3){
            auto g=figures::evaluate(def);
            for(auto& f:g.faces){
                QPolygonF poly;
                for(auto i:f.loop)poly<<project(g.vertices[i]);
                paths.push_back(poly);
            }
        }else{
            auto& r=def.base.outline;
            for(size_t i=0;i<r.size();++i)
                paths.push_back({project(r[i]),project(r[(i+1)%r.size()])});
        }
        show();setFocus();
    }
    void keyPressEvent(QKeyEvent* e)override{
        if(e->key()==Qt::Key_Escape)close();
    }
    void paintEvent(QPaintEvent*)override{
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor("#61eeda"),2));
        for(auto& poly:paths){
            if(mode==1)p.drawEllipse(poly[0],5,5);
            else if(mode==2)p.drawLine(poly[0],poly[1]);
            else p.drawPolygon(poly);
        }
        p.fillRect(0,0,width(),32,QColor("#172336"));
        p.setPen(Qt::white);
        p.drawText(10,22,mode==3?"Elegí una cara · Esc para salir":"Elegí o arrastrá un elemento · Esc para salir");
    }
    void mousePressEvent(QMouseEvent* ev)override{
        if(ev->button()!=Qt::LeftButton){close();return;}
        start=ev->position();
        double best=12;
        for(size_t i=0;i<paths.size();++i){
            auto& poly=paths[i];
            if(mode==3){
                if(poly.containsPoint(start,Qt::OddEvenFill))index=int(i);
                continue;
            }
            auto a=poly[0],d=poly[1]-a;
            if(mode==2&&d.manhattanLength()>0)
                a+=d*std::clamp(QPointF::dotProduct(start-a,d)/QPointF::dotProduct(d,d),0.,1.);
            auto distance=QLineF(a,start).length();
            if(distance<best){best=distance;index=int(i);}
        }
    }
    void mouseReleaseEvent(QMouseEvent* ev)override{
        if(index<0)return;
        hide();
        try{
            if(mode==3){
                auto g=figures::evaluate(def);
                auto& f=g.faces.at(index);
                if(def.kind!=figures::Kind::Extruded||f.region==figures::Region::Side)
                    throw std::invalid_argument("La edición de altura requiere una tapa de extrusión");
                bool ok;
                auto value=QInputDialog::getDouble(view,"Cara de extrusión","Espesor (m)",
                    def.extrusion.length,.001,10000,6,&ok);
                if(ok){def.extrusion.length=value;apply(def);}
            }else{
                auto a=local(start),b=local(ev->position());
                QDialog dlg(view);dlg.setWindowTitle(mode==1?"Vértice":"Borde");
                QFormLayout form(&dlg);
                QComboBox op;
                op.addItems(mode==1?QStringList{"Mover","Eliminar","Fusionar con siguiente"}:
                     QStringList{"Mover","Insertar punto medio","Alinear X","Alinear Z"});
                form.addRow("Operación",&op);
                QDoubleSpinBox x,z;
                for(auto spin:{&x,&z}){spin->setDecimals(6);spin->setRange(-10000,10000);}
                x.setValue(b[0]-a[0]);z.setValue(b[2]-a[2]);
                form.addRow("Desplazamiento X local",&x);form.addRow("Desplazamiento Z local",&z);
                QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
                form.addRow(&buttons);
                connect(&buttons,&QDialogButtonBox::accepted,&dlg,&QDialog::accept);
                connect(&buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
                if(dlg.exec()==QDialog::Accepted){
                    using figures::Edit;
                    const Edit vertex[]={Edit::MoveVertex,Edit::Remove,Edit::MergeNext};
                    const Edit edge[]={Edit::MoveEdge,Edit::InsertAfter,Edit::AlignX,Edit::AlignZ};
                    auto action=mode==1?vertex[op.currentIndex()]:edge[op.currentIndex()];
                    def.base=figures::edit(def.base,action,index,{x.value(),0,z.value()});
                    apply(def);
                }
            }
        }catch(const std::exception& ex){QMessageBox::warning(view,"Edición geométrica",QString::fromUtf8(ex.what()));}
        close();
    }
};
}

void MainWindow::constructionTools(){
    auto menu=menuBar()->addMenu("Construcción");
    using B=Viewport::Brush;
    auto tool=[&](QString label,B mode){
        auto action=menu->addAction(label,this,[this,mode]{
            viewport_->setBrush(mode);
            viewport_->setFocus();
            statusBar()->showMessage("Marcá dos puntos · Esc para cancelar");
        });
        if(mode==B::Slab)action->setObjectName("buildFloor");
        if(mode==B::Wall)action->setObjectName("buildWall");
    };
    tool("Figuras 2D, 3D y extrusión…",B::Figure);
    auto library=new TexturePanel(this,viewport_);
    auto toggle=library->toggleViewAction();
    toggle->setShortcut(QKeySequence("Ctrl+Shift+T"));
    menu->addAction(toggle);
    menu->addAction("Asignar materiales por cara…",this,[this]{
        setProperty("faceStudio",true);materialStudio();setProperty("faceStudio",false);
    });
    menu->addAction("Materiales y UV…",QKeySequence("Ctrl+U"),this,&MainWindow::materialStudio);
    auto applyTexture=[this,library](Uuid id,bool pick,int face){
        if(id.empty()||viewport_->dragging()||locked_.count(id))return;
        auto& target=scene_.entity(id);
        if(!target.building&&!(target.mesh==sample::cube)){
            statusBar()->showMessage("Material importado protegido o entidad incompatible",4500);return;
        }
        if(pick){
            if(!target.building)return;
            auto& b=*target.building;
            bool cap=true;
            if(face>=0)cap=figures::evaluate(*mapping::domain(b)).faces.at(face).region!=figures::Region::Side;
            if(b.appearance)if(auto p=b.appearance->resolve(face,cap)){
                library->collect(*p);return;
            }
            auto& finish=b.faces[cap?0:1];
            auto m=std::make_shared<mapping::Surface>();m->id=fresh();m->color=finish.tint;m->name=target.name;
            if(!finish.png.empty()){
                auto src=std::make_shared<mapping::Source>();src->id=fresh();src->label=finish.label.empty()?target.name:finish.label;src->png=finish.png;
                auto t=std::make_shared<mapping::Texture>();t->id=fresh();t->image=src;m->texture=t;
            }
            Paint paint;paint.material=m;paint.projection.mode=mapping::Mode::Box;
            paint.projection.repeat={finish.repeat,finish.repeat};paint.projection.size={finish.scale,finish.scale};
            paint.projection.degrees=finish.degrees;library->collect(paint);return;
        }
        if(!library->active.material){statusBar()->showMessage("Elegí una textura",3000);return;}
        auto next=state();auto items=scene_.entities();
        for(auto& e:items)if(e.id==id){
            if(!e.building)e.building.emplace();
            auto& b=*e.building;

            auto a=std::make_shared<mapping::Appearance>();
            if(b.appearance)*a=*b.appearance;
            auto paint=library->active;
            if(!paint.manual.empty()){
                statusBar()->showMessage("La selección contiene UV particulares. Usá Materiales y UV para elegir una proyección.",5000);return;
            }
            a->slotsByTarget[face>=0?face:mapping::Whole]=paint;
            mapping::bind(*a,figures::evaluate(*mapping::domain(b)));b.appearance=a;
        }
        next.scene=Scene(scene_.id(),std::move(items));next.scene.space=scene_.space;next.scene.shows=scene_.shows;
        push(std::move(next));
    };
    library->apply=[this,applyTexture]{if(editable())applyTexture(selected_,false,-1);};
    library->paint=[this,applyTexture](QPointF p,bool pick){
        auto v=viewport_;
        auto id=v->geometry_.pick(scene_,v->displayMatrix(),{2*p.x()/v->width()-1,1-2*p.y()/v->height()},hidden_);
        if(id.empty())return;
        int face=-1;
        auto& e=scene_.entity(id);
        if(e.building||e.mesh==sample::cube){
            auto g=figures::evaluate(*mapping::domain(e.building.value_or(Construction{})));
            auto m=v->displayMatrix()*QMatrix4x4(scene_.modelMatrix(id).data());
            double best=2;
            for(size_t i=0;i<g.faces.size();++i){
                QPolygonF poly;QVector3D a,b,n;
                for(auto j:g.faces[i].loop){
                    auto x=g.vertices[j];auto q=m.map(QVector3D(x[0],x[1],x[2]));
                    if(poly.isEmpty())a=q;
                    else if(poly.size()>1)n+=QVector3D::crossProduct(b-a,q-a);
                    b=q;poly<<QPointF((1+q.x())*v->width()/2,(1-q.y())*v->height()/2);
                }
                if(!n.z()||!poly.containsPoint(p,Qt::OddEvenFill))continue;
                double z=a.z()-(n.x()*(2*p.x()/v->width()-1-a.x())+n.y()*(1-2*p.y()/v->height()-a.y()))/n.z();
                if(z>=-1&&z<best){best=z;face=int(i);}
            }
            if(face<0)return;
        }
        applyTexture(id,pick,face);
    };
    auto edit=menu->addMenu("Edición geométrica");
    auto stop=[this]{
        endGeometryTool(viewport_);
        for(auto child:viewport_->children())if(auto overlay=dynamic_cast<ProfileOverlay*>(child))overlay->close();
    };
    edit->addAction("Objeto",this,[this,stop]{stop();viewport_->setBrush(B::Entity);});
    auto saveDirect=[this](Entity entity,bool create){
        if(create){figureDialog(entity,true);return;}
        if(selected_!=entity.id||!editable())return;
        try{
            auto items=scene_.entities();
            auto next=state();
            const auto& current=scene_.entity(entity.id);
            if(!current.building||!current.building->figure)return;
            const auto& before=*current.building->figure;
            const auto& after=*entity.building->figure;
            if(!after.direct)return;
            validateMesh(*after.direct);
            for(auto& item:items)if(item.id==entity.id)item.building->figure=entity.building->figure;
            next.scene=Scene(scene_.id(),std::move(items));
            next.scene.space=scene_.space;next.scene.shows=scene_.shows;
            auto& supports=next.scene.space.supports;
            if(!before.direct)for(auto& s:supports)
                if(s.anchor==entity.id&&s.source!="manual")checkDerived(after);
            if(before.direct)for(auto it=supports.begin();it!=supports.end();){
                auto& s=*it;
                if(s.anchor!=entity.id||s.source=="manual"){++it;continue;}
                if(s.edited||s.source!="face"||s.points!=topFace(before))
                    throw std::invalid_argument("Desvinculá primero el apoyo editado o aproximado");
                Ring r;
                try{r=topFace(after);}catch(const std::invalid_argument&){}
                if(r==s.points){++it;continue;}
                if(r.empty()){
                    if(!s.cuts.empty())throw std::invalid_argument("El apoyo tiene restricciones. Conservá la cara o desvinculá el apoyo");
                    if(QMessageBox::question(this,"Invalidar apoyo","La cara dejó de ser compatible. ¿Quitar el apoyo y sus contactos?",
                        QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
                    it=supports.erase(it);continue;
                }
                if(QMessageBox::question(this,"Actualizar apoyo","El contorno cambia y puede perder contactos. ¿Actualizar apoyo y restricciones?",
                    QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
                for(auto& cut:s.cuts)for(auto& v:cut.points)v[1]=r.front()[1];
                s.points=std::move(r);++it;
            }
            refreshConstruction(next.scene);validate(next.scene);
            next.selection={entity.id};push(std::move(next));
        }catch(const std::exception& ex){QMessageBox::warning(this,"Geometría no aplicada",QString::fromUtf8(ex.what()));}
    };
    auto launch=[this,stop,saveDirect](int mode){
        stop();
        if(selection_.size()!=1||!editable()||viewport_->dragging()){
            statusBar()->showMessage("Seleccioná una figura editable");return;
        }
        auto& e=scene_.entity(selected_);
        if(!e.building||!e.building->figure){
            statusBar()->showMessage("Seleccioná una figura de construcción");return;
        }
        viewport_->setBrush(B::Entity);
        try{geometryTool(viewport_,scene_,e,mode,saveDirect);}
        catch(const std::exception& ex){statusBar()->showMessage(QString::fromUtf8(ex.what()));}
    };
    menu->addAction("Dibujar sobre cara…",this,[launch]{launch(0);});
    menu->addAction("Anclar por puntos…",this,[this,stop]{
        stop();
        if(selection_.size()!=1||!editable()||viewport_->dragging())return;
        auto& e=scene_.entity(selected_);
        if(!e.building||!e.building->figure||!e.parent.empty()){
            statusBar()->showMessage("Seleccioná una figura raíz");return;
        }
        for(auto& child:scene_.entities())if(child.parent==e.id){
            statusBar()->showMessage("Anclar por puntos requiere una figura sin descendientes");return;
        }
        viewport_->setBrush(B::Entity);
        anchorTool(viewport_,scene_,e,[this,id=e.id](Transform t){
            if(selected_!=id||!editable())return;
            auto next=state();
            next.scene.setTransform(id,t);
            refreshConstruction(next.scene);validate(next.scene);
            push(std::move(next));
        });
    });
    edit->addAction("Convertir a geometría editable…",this,[this,saveDirect,stop]{
        stop();
        if(selection_.size()!=1||!editable()||viewport_->dragging())return;
        auto e=scene_.entity(selected_);
        if(!e.building||!e.building->figure||e.building->figure->direct){
            statusBar()->showMessage("Seleccioná una figura paramétrica");return;
        }
        if(QMessageBox::question(this,"Convertir a geometría editable",
            "Los parámetros se conservarán como origen. La edición pasará a vértices, bordes y caras independientes. "
            "La primera conversión se guardará en una copia de formato 2. ¿Continuar?",
            QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return;
        try{
            auto d=std::make_shared<figures::Definition>(*e.building->figure);
            d->direct=figures::editableGeometry(*d);e.building->figure=d;
            saveDirect(e,false);
        }catch(const std::exception& ex){QMessageBox::warning(this,"No se pudo convertir",QString::fromUtf8(ex.what()));}
    });
    QStringList modes{"Vértices","Bordes","Caras"};
    for(int mode=1;mode<=3;++mode)edit->addAction(modes[mode-1],this,[this,mode,stop,launch]{
        stop();
        if(selection_.size()!=1||!editable()||viewport_->dragging())return;
        auto entity=scene_.entity(selected_);
        if(!entity.building||!entity.building->figure){
            statusBar()->showMessage("Seleccioná una figura paramétrica");return;
        }
        auto& def=*entity.building->figure;
        if(def.direct){launch(mode);return;}
        if(mode!=3&&(def.base.shape!=figures::Shape::Free||int(def.kind)>1)){
            statusBar()->showMessage("Usá Convertir a geometría editable para trabajar sobre el volumen");return;
        }
        viewport_->setBrush(B::Entity);
        try{
            new ProfileOverlay(viewport_,entity,scene_,mode,[this,entity](figures::Definition d){
                if(selected_!=entity.id||!editable())return;
                auto item=scene_.entity(selected_);
                if(!item.building||item.building->figure!=entity.building->figure)return;
                item.building->figure=std::make_shared<const figures::Definition>(d);
                figureDialog(item,false);
            });
        }catch(const std::exception& ex){statusBar()->showMessage(QString::fromUtf8(ex.what()));}
    });
    connect(viewport_,&Viewport::figureRequested,this,[this](Point a,Point b){
        Entity e{fresh(),"Figura",{},sample::cube,{}};
        auto def=std::make_shared<figures::Definition>();
        def->base.width=std::abs(a[0]-b[0]);
        def->base.depth=std::abs(a[2]-b[2]);
        e.building.emplace().figure=def;
        e.local.position={float((a[0]+b[0])/2),float(a[1]),float((a[2]+b[2])/2)};
        figureDialog(e,true);
    });
    tool("Piso rectangular",B::Slab);
    tool("Pared recta",B::Wall);
    menu->addAction(findChild<QAction*>("editExistingRamp"));
    menu->addSeparator();
    menu->addAction("Editar pieza y materiales…",this,[this]{
        if(selection_.size()!=1||!editable()||!scene_.entity(selected_).building){
            statusBar()->showMessage("Seleccioná un piso o una pared sin bloqueo");return;
        }
        if(scene_.entity(selected_).building->figure)figureDialog(scene_.entity(selected_),false);
        else constructionDialog(scene_.entity(selected_),false);
    });
    connect(viewport_,&Viewport::buildRequested,this,[this](bool wall,Point a,Point b){
        Entity e{fresh(),wall?"Pared":"Piso",{},sample::cube,{}};
        e.building.emplace().wall=wall;
        auto x=b[0]-a[0],z=b[2]-a[2];
        auto config=prefs::project(this);
        auto h=float(config[wall?"wallHeight":"floorHeight"].toDouble());
        e.local.position={float((a[0]+b[0])/2),float(a[1]+(wall?.5:-.5)*h),float((a[2]+b[2])/2)};
        e.local.scale=wall?Vec3{float(std::hypot(x,z)),h,float(config["wallDepth"].toDouble())}:Vec3{float(std::abs(x)),h,float(std::abs(z))};
        for(auto dimension:e.local.scale)if(dimension>100){
            statusBar()->showMessage("La dimensión máxima por pieza es 100 m");return;
        }
        if(wall)e.local.rotationDegrees[1]=float(-qRadiansToDegrees(std::atan2(z,x)));
        constructionDialog(e,true);
    });
}

void MainWindow::constructionDialog(Entity e,bool create){
    if(create)TexturePanel::get(this)->seed(e);
    auto& piece=*e.building;
    bool wall=piece.wall;
    Scene preview(scene_.id(),{});
    QDialog d(this);
    d.setWindowTitle(QString("Construcción · ")+(wall?"Pared":"Piso"));
    auto layout=new QGridLayout(&d);
    auto form=new QFormLayout;
    layout->addLayout(form,0,0);
    auto view=new Viewport(preview,&d);
    view->setMinimumSize(350,310);
    layout->addWidget(view,0,1);
    auto number=[&](QString title,double value,double low=.01,double high=100){
        auto spin=new QDoubleSpinBox;
        spin->setDecimals(5);spin->setRange(low,high);spin->setSingleStep(.1);
        spin->setValue(value);form->addRow(title,spin);return spin;
    };
    auto& t=e.local;
    auto x=number("Centro X (m)",t.position[0],-9999,9999);
    auto z=number("Centro Z (m)",t.position[2],-9999,9999);
    auto y=number(wall?"Base Y (m)":"Cota superior (m)",t.position[1]+(wall?-.5:.5)*t.scale[1],-9999,9999);
    auto length=number(wall?"Largo (m)":"Ancho (m)",t.scale[0]);
    auto height=number(wall?"Altura (m)":"Espesor (m)",t.scale[1]);
    auto depth=number(wall?"Espesor (m)":"Fondo (m)",t.scale[2]);
    auto angle=number("Giro Y (°)",t.rotationDegrees[1],-9999,9999);
    auto link=new QComboBox;
    link->addItem("Solo visual");
    if(!wall)link->addItem("Generar apoyo");
    Uuid support;
    for(auto& s:scene_.space.supports){
        if(wall){
            link->addItem(QString::fromStdString(s.name+" · "+s.id.substr(0,6)),QString::fromStdString(s.id));
            for(auto& c:s.cuts)if(!c.hole&&c.id==piece.exclusion)link->setCurrentIndex(link->count()-1);
        }else if(s.anchor==e.id&&s.source=="face"&&s.points==face(.5)){
            support=s.id;link->setCurrentIndex(1);
        }
    }
    form->addRow(wall?"Bloquear en":"Tránsito",link);
    link->setObjectName("pieceLink");
    length->setObjectName("pieceLength");
    auto side=new QComboBox;
    side->addItems({"Todas las caras",wall?"Frente (+Z)":"Superior","Resto"});
    if(!create)side->setCurrentIndex(1);
    form->addRow("Aplicar a",side);
    auto image=new QComboBox;
    image->setObjectName("pieceTexture");
    image->setIconSize({42,32});
    image->setMinimumContentsLength(12);
    image->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    image->addItem("Sin textura");
    std::vector<std::string> images(1);
    auto add=[&](QString label,const std::string& png){
        auto it=std::find(images.begin(),images.end(),png);
        if(it!=images.end())return int(it-images.begin());
        images.push_back(png);
        auto pix=QPixmap::fromImage(QImage::fromData(QByteArray::fromBase64(QByteArray::fromStdString(png))));
        image->addItem(QIcon(pix.scaled(42,32)),label);
        return int(images.size()-1);
    };
    for(auto& item:scene_.entities())if(item.building)
        for(auto& m:item.building->faces)add(QString::fromStdString(m.label),m.png);
    // Copy a catalog image into the local application. Never edit the glTF.
    for(auto& asset:viewport_->catalog())if(auto model=viewport_->geometry_.find(asset.mesh)){
        int i=0;
        for(auto& im:model->source->images){
            ++i;
            if(im.width>2048||im.height>2048)continue;
            add(asset.name+QString(" · %1").arg(i),encode(QImage(im.rgba.data(),im.width,im.height,QImage::Format_RGBA8888)));
        }
    }
    auto browse=new QPushButton("Biblioteca…");browse->setObjectName("chooseTexture");
    auto row=new QHBoxLayout;
    auto importImage=new QPushButton("Importar…");
    row->addWidget(image);row->addWidget(browse);row->addWidget(importImage);
    form->addRow("Biblioteca",row);
    auto color=new QPushButton;
    form->addRow("Tinte",color);
    auto repeat=number("Repeticiones",1);
    repeat->setObjectName("pieceRepeat");
    auto scale=number("Escala",1);
    auto rotation=number("Orientación (°)",0,-360,360);
    rotation->setSingleStep(15);
    auto detail=new QLabel;detail->setWordWrap(true);detail->setMaximumWidth(345);form->addRow(detail);
    auto scope=[&]{
        if(side->currentIndex()==1&&piece.appearance){
            int primary=wall?5:3;
            if(piece.appearance->slotsByTarget.count(primary))return primary;
        }
        return side->currentIndex()-3;
    };
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText(create?"Crear":"Aplicar");
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    layout->addWidget(buttons,1,0,1,2);
    connect(buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    connect(buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    bool loading=false;
    const auto initialTransform=t;
    const auto initialCenter=std::array{x->value(),y->value(),z->value()};
    auto updatePreview=[&]{
        t=initialTransform;
        t.scale={float(length->value()),float(height->value()),float(depth->value())};
        auto desired=Vec3{float(x->value()),float(y->value()+(wall?.5:-.5)*height->value()),float(z->value())};
        t.rotationDegrees[1]=float(angle->value());
        refreshPosition(t);
        auto center=std::array{x->value(),y->value(),z->value()};
        for(int k=0;k<3;k++)if(t.constructed&&center[k]==initialCenter[k])desired[k]=t.position[k];
        translateTo(t,desired);
        auto copy=e;copy.parent.clear();copy.local.constructed.reset();copy.local.position={};
        preview=Scene(scene_.id(),{copy});
        view->camera_.frame(QMatrix4x4(preview.modelMatrix(e.id).data()));
        view->update();
    };
    auto load=[&]{
        loading=true;
        int target=scope();
        auto m=effective(piece,target);
        auto p=binding(piece,target);
        bool overridden=false,all=true;
        for(int j=0;j<6;++j){
            const bool primary=j==(wall?5:3);
            if(side->currentIndex()&&primary!=(side->currentIndex()==1))continue;
            auto effectiveApp=piece.appearance?piece.appearance->resolve(j,primary):nullptr;
            if(effectiveApp!=p)overridden=true;
            else all=false;
        }
        for(QWidget* c:std::initializer_list<QWidget*>{image,browse,importImage,color,repeat,scale,rotation})c->setEnabled(!all);
        detail->setText(describe(piece,target)+(overridden?" · Hay caras sustituidas. Revisalas en Materiales y UV.":"")+
            (p?" · Edición particular. Para compartir o separar U/V usá Materiales y UV.":""));
        detail->setVisible(piece.appearance!=nullptr);
        for(auto spin:{repeat,scale})spin->setRange(p?.0001:.01,p?10000:100);
        rotation->setRange(p?-3600:-360,p?3600:360);
        if(p){
            repeat->setEnabled(!all&&p->projection.repeat[0]==p->projection.repeat[1]);
            scale->setEnabled(!all&&p->projection.size[0]==p->projection.size[1]);
        }
        image->setCurrentIndex(add(QString::fromStdString(m.label),m.png));
        color->setText(QString::fromStdString(m.tint));
        repeat->setValue(m.repeat);scale->setValue(m.scale);rotation->setValue(m.degrees);
        loading=false;
        updatePreview();
    };
    std::shared_ptr<const mapping::Texture> picked;
    auto paint=[&]{
        if(loading)return;
        revise(piece,scope(),{color->text().toStdString(),image->currentText().toStdString(),
                images.at(image->currentIndex()),repeat->value(),scale->value(),rotation->value()},picked);
        detail->setText(describe(piece,scope())+" · Aplicación particular. Las caras específicas conservan prioridad.");
        updatePreview();
    };
    connect(side,&QComboBox::currentIndexChanged,&d,load);
    connect(image,&QComboBox::activated,&d,paint);
    connect(image,&QComboBox::currentIndexChanged,&d,paint);
    connect(color,&QPushButton::clicked,&d,[&]{
        auto c=QColorDialog::getColor(QColor(color->text()),&d,"Tinte");
        if(c.isValid()){color->setText(c.name());paint();}
    });
    connect(importImage,&QPushButton::clicked,&d,[&]{
        auto path=QFileDialog::getOpenFileName(&d,"Importar textura",{},"Imágenes (*.png *.jpg *.jpeg *.bmp)");
        if(path.isEmpty())return;
        QImageReader reader(path);
        auto format=reader.format().toLower();
        auto size=reader.size();
        if((format!="png"&&format!="jpeg"&&format!="bmp")||!size.isValid()||size.width()>2048||size.height()>2048){
            QMessageBox::warning(&d,"Textura","Elegí PNG, JPEG o BMP de hasta 2048 × 2048.");return;
        }
        auto png=encode(reader.read());
        if(png.empty()){QMessageBox::warning(&d,"Textura","Imagen ilegible");return;}
        TexturePanel::get(this)->includeFiles({path});
        picked.reset();
        image->setCurrentIndex(add(QFileInfo(path).fileName(),png));
        paint();
    });
    connect(browse,&QPushButton::clicked,&d,[&]{
        auto chosen=TexturePanel::get(this)->choose(&d);
        if(!chosen.material)return;
        picked=chosen.material->texture;
        auto src=picked->image;
        image->setCurrentIndex(add(QString::fromStdString(src->label),src->png));
        paint();
    });
    for(auto spin:{x,y,z,length,height,depth,angle})
        connect(spin,&QDoubleSpinBox::valueChanged,&d,updatePreview);
    for(auto spin:{repeat,scale,rotation})connect(spin,&QDoubleSpinBox::valueChanged,&d,paint);
    load();
    while(d.exec()==QDialog::Accepted){
        if(std::abs(t.position[1])>9999){
            QMessageBox::warning(&d,"Altura","El centro debe quedar entre −9999 y 9999 m.");
            continue;
        }
        try{
            auto next=state();
            auto items=scene_.entities();
            auto space=scene_.space;
            auto& list=space.supports;
            if(wall){
                auto old=piece.exclusion;
                for(auto& s:list)s.cuts.erase(std::remove_if(s.cuts.begin(),s.cuts.end(),
                    [&](auto& c){return !c.hole&&c.id==old;}),s.cuts.end());
                piece.exclusion.clear();
                if(link->currentIndex()){
                    piece.exclusion=old.empty()?fresh():old;
                    list.at(link->currentIndex()-1).cuts.push_back({piece.exclusion,false,{}});
                }
            }else if(link->currentIndex()&&support.empty()){
                list.push_back({fresh(),e.id,{},e.name+" · apoyo","face",face(.5),{}});
            }else if(!link->currentIndex()&&!support.empty()){
                for(auto& s:list)if(s.id==support&&!s.cuts.empty())
                    throw std::invalid_argument("Quitá primero las regiones del apoyo");
                list.erase(std::remove_if(list.begin(),list.end(),[&](auto& s){return s.id==support;}),list.end());
            }
            if(create)items.push_back(e);
            else for(auto& item:items)if(item.id==e.id)item=e;
            next.scene=Scene(scene_.id(),std::move(items));
            next.scene.space=std::move(space);next.scene.shows=scene_.shows;
            refreshConstruction(next.scene);validate(next.scene);
            next.selection={e.id};
            push(std::move(next));return;
        }catch(const std::exception& ex){
            if(!create)piece.exclusion=scene_.entity(e.id).building->exclusion;
            QMessageBox::warning(&d,"Revisá la pieza",QString::fromUtf8(ex.what()));
        }
    }
}
}
