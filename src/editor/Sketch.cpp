#include "MainWindow.h"
#include "Viewport.h"
#include "scene/Spatial.h"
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
    return 2*std::abs(d[0]*r[2]-d[2]*r[0])/std::hypot(d[0],d[2]);
}
Ring ramp(Point a,Point b,double width){
    auto d=diff(b,a);
    double len=std::hypot(d[0],d[2]);
    if(!(len>0&&width>0&&a[1]!=b[1]))throw std::invalid_argument("Revisá distancia, desnivel y ancho");
    double x=d[2]*width/(2*len),z=-d[0]*width/(2*len);
    return {{a[0]+x,a[1],a[2]+z},{b[0]+x,b[1],b[2]+z},
            {b[0]-x,b[1],b[2]-z},{a[0]-x,a[1],a[2]-z}};
}
}
const Support* Viewport::findSupport(const Uuid& id)const{
    for(auto& s:scene_.space.supports)if(s.id==id)return &s;
    return nullptr;
}
void Viewport::resetSketch(){
    moving_.reset();path_.clear();cursor3_.reset();conflict_.clear();update();
}
void Viewport::setBrush(Brush mode){
    if(drag_)return;
    cancelPlacement();resetSketch();highlight(-1);
    brush_=mode;
    if(mode==Brush::Entity||mode==Brush::Select)unsetCursor();
    else setCursor(Qt::CrossCursor);
    emit brushChanged();
}

void MainWindow::spatialTools(){
    using B=Viewport::Brush;
    auto v=viewport_;
    addToolBarBreak();
    auto bar=addToolBar("Edición espacial");
    bar->setMovable(false);
    bar->setObjectName("spatialTools");
    auto tool=[&](QString text,B mode){
        auto a=bar->addAction(text);
        a->setCheckable(true);
        a->setChecked(v->brush_==mode);
        connect(a,&QAction::triggered,this,[=]{
            auto selected=v->findSupport(v->support_);
            if((mode==B::Hole||mode==B::Exclusion)&&(!selected||(!v->filterLevel.empty()&&selected->level!=v->filterLevel))){
                v->setBrush(B::Select);
                statusBar()->showMessage("Seleccioná primero el apoyo y después elegí la región");
            }else v->setBrush(mode);
            v->setFocus();
        });
        connect(v,&Viewport::brushChanged,this,[=]{a->setChecked(v->brush_==mode);});
    };
    tool("Entidades",B::Entity);
    bar->addSeparator();
    tool("Seleccionar superficies",B::Select);
    tool("Dibujar superficie",B::Surface);
    tool("Dibujar rampa",B::Ramp);
    tool("Dibujar hueco",B::Hole);
    tool("Dibujar exclusión",B::Exclusion);
    bar->addSeparator();
    for(bool last:{false,true}){
        auto button=new QToolButton;
        auto menu=new QMenu(button);
        button->setMenu(menu);button->setPopupMode(QToolButton::InstantPopup);
        bar->addWidget(button);
        auto plane=last?&v->end_:&v->start_;
        auto sync=[=]{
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
                if(v->brush_==B::Ramp&&last){
                    if(v->path_.size()>1)v->path_.resize(1);
                    v->cursor3_.reset();v->update();
                }else if(!last&&(v->brush_==B::Surface||v->brush_==B::Ramp))v->resetSketch();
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
        if(it==data.end())data.push_back(edited);else *it=edited;
        push(std::move(next));
    });
}

Point Viewport::projectPoint(QPointF px)const{
    bool ok=false;
    auto inv=viewProjection().inverted(&ok);
    if(!ok)throw std::invalid_argument("Vista no invertible");
    auto unproject=[&](float z){
        auto q=inv.map(QVector3D(2*px.x()/width()-1,1-2*px.y()/height(),z));
        return Point{q.x(),q.y(),q.z()};
    };
    auto a=unproject(-1),d=diff(unproject(1),a);
    auto work=brush_==Brush::Ramp&&path_.size()==1?end_:start_;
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
    double den=dot(n,d);
    if(std::abs(den)<=1e-10*std::sqrt(dot(n,n)*dot(d,d)))throw std::invalid_argument("Plano de canto · girá la cámara");
    double t=dot(n,diff(o,a))/den;
    if(!(t>=0&&t<=1))throw std::invalid_argument("Plano fuera de vista");
    Point p{};
    for(int i=0;i<3;i++)p[i]=a[i]+t*d[i];
    if(snap_>0)for(int i:{0,2})p[i]=std::round(p[i]/snap_)*snap_;
    p[1]=o[1]-((p[0]-o[0])*n[0]+(p[2]-o[2])*n[2])/n[1];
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
    if(brush_==Brush::Entity||brush_==Brush::Select||brush_==Brush::Ramp)return;
    try{
        if(brush_==Brush::Surface){
            publishSupport({fresh(),{},start_.level,"Superficie","manual",path_,{}});
        }else{
            auto s=findSupport(support_);
            if(!s)throw std::invalid_argument("Seleccioná el apoyo");
            auto world=evaluated(scene_,*s);world.anchor.clear();
            world.cuts.push_back({fresh(),brush_==Brush::Hole,path_});
            auto local=attached(scene_,world,s->anchor);
            auto result=*s;
            result.cuts.push_back(local.cuts.back());
            result.edited=true;
            publishSupport(result);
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
    auto error=new QLabel;form->addRow(error);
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
            Support s{fresh(),{},{},"Rampa","manual",ramp(parse(from),parse(to),span->text().toDouble()),{}};
            validateShape(s,true);draft=s;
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
    if(s&&brush_!=Brush::Surface&&brush_!=Brush::Ramp&&(filterLevel.empty()||s->level==filterLevel)){
        auto world=evaluated(scene_,*s);
        if(moving_&&cursor3_)contour(world,contour_).at(vertex_)=*cursor3_;
        if(brush_==Brush::Select){
            line(world.points,true);
            for(auto& c:world.cuts)line(c.points,true);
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
        if(brush_==Brush::Ramp){
            hint=path_.empty()?"1 / 3    Inicio":path_.size()==1?"2 / 3    Fin a otra altura":"3 / 3    Ancho";
            if(r.size()==3){
                auto w=widthAt(r[0],r[1],r[2]);
                hint+=QString(" · %1 m").arg(w,0,'f',3);
                try{line(ramp(r[0],r[1],w),true);}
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
    if(!conflict_.isEmpty())hint=conflict_;
    painter.fillRect(QRect(8,height()-40,width()-16,32),QColor("#101926"));
    painter.setPen(accent);
    painter.drawText(QRect(18,height()-40,width()-36,32),Qt::AlignVCenter,
        painter.fontMetrics().elidedText(hint,Qt::ElideRight,width()-36));
    painter.restore();
}
}
