#include "MainWindow.h"
#include "Viewport.h"
#include "scene/Spatial.h"
#include "scene/Figures.h"
#include <QtWidgets>
#include <sstream>
#include <set>
#include <iomanip>

namespace en {
namespace {
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
QString qs(const std::string& s){return QString::fromStdString(s);}
QString ringText(const Ring& r){
    std::ostringstream out;out<<std::setprecision(17);
    for(auto p:r)out<<p[0]<<" "<<p[1]<<" "<<p[2]<<"\n";
    return qs(out.str());
}
Ring parse(QString text){
    Ring result;
    for(auto line:text.split('\n')){
        if(line.trimmed().isEmpty())continue;
        std::istringstream in(line.toStdString());
        Point p;std::string extra;
        if(!(in>>p[0]>>p[1]>>p[2])||(in>>extra))throw std::runtime_error("Usá tres números X Y Z por línea");
        result.push_back(p);
    }
    return result;
}
}
QPolygonF Viewport::screenRing(const Ring& r)const{
    QPolygonF poly;
    auto vp=viewProjection();
    for(auto p:r){
        auto q=vp*QVector4D(p[0],p[1],p[2],1);
        if(q.w()<=0)return {};
        poly<<QPointF((1+q.x()/q.w())*width()/2,(1-q.y()/q.w())*height()/2);
    }
    return poly;
}
Ring Viewport::candidate(const Entity& e,bool approximate)const{
    if(approximate&&e.building&&e.building->figure)figures::checkDerived(*e.building->figure);
    if(!approximate&&e.building&&e.building->figure)return figures::topFace(*e.building->figure);
    auto range=geometry_.entityMesh(e);
    if(auto model=geometry_.find(e.mesh))range=model->range;
    if(!range.count)throw std::runtime_error("Geometría no disponible");
    // La geometría del visor ya incluye los nodos importados. Aplicar solo el offset.
    Matrix offset=Scene("offset",{{"e","",{}, {},e.instance.offset,{}}}).worldMatrix("e");
    Point lo{},hi{};
    Ring vertices;
    for(int i=0;i<range.count;i++){
        auto p=geometry_.data.at(range.first+i).position;
        Point v{p.x(),p.y(),p.z()};
        if(approximate)v=mapped(offset,v);
        vertices.push_back(v);
        if(!i)lo=hi=v;
        for(int j=0;j<3;j++){lo[j]=std::min(lo[j],v[j]);hi[j]=std::max(hi[j],v[j]);}
    }
    double y=hi[1];
    Ring top{{lo[0],y,lo[2]},{lo[0],y,hi[2]},{hi[0],y,hi[2]},{hi[0],y,lo[2]}};
    if(!approximate){
        // Dos triángulos de esquinas con diagonal común cubren el rectángulo.
        std::set<int> triangles;
        for(size_t i=0;i+2<vertices.size();i+=3){
            int mask=0;
            for(int j=0;j<3;j++)for(int k=0;k<4;k++)if(vertices[i+j]==top[k])mask|=1<<k;
            triangles.insert(mask);
        }
        if(!(triangles.count(7)&&triangles.count(13))&&!(triangles.count(11)&&triangles.count(14)))
            throw std::runtime_error("No se comprobó una cara rectangular superior local");
        for(auto& p:top)p=mapped(offset,p);
    }
    return top;
}

void MainWindow::spatialEditor(Uuid id,std::optional<Point> point){
    if(viewport_->dragging())return;
    QDialog dlg(this);
    dlg.setWindowTitle("Superficies · Shift+clic selecciona · Ctrl+clic crea en Y=0");
    dlg.resize(475,530);
    auto bounds=screen()->availableGeometry();
    auto pos=viewport_->mapToGlobal(QPoint(viewport_->width()-80,0));
    dlg.move(std::min(pos.x(),bounds.right()-500),std::min(pos.y(),bounds.bottom()-590));
    auto layout=new QVBoxLayout(&dlg);
    auto form=new QFormLayout;
    layout->addLayout(form);
    auto combo=[&](QString label){
        auto c=new QComboBox;c->setMinimumWidth(220);c->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        form->addRow(label,c);return c;
    };
    auto list=combo("Superficie");
    list->addItem("Nueva");
    for(auto& v:scene_.space.supports)list->addItem(qs(v.name+" · "+v.id));
    auto name=new QLineEdit;
    form->addRow("Nombre",name);
    auto anchor=combo("Asociación");
    anchor->addItem("Escena","");
    for(auto& e:scene_.entities())anchor->addItem(qs(e.name+" · "+e.id),qs(e.id));
    auto level=combo("Nivel");
    level->addItem("Sin nivel","");
    for(auto& f:scene_.space.floors)level->addItem(qs(f.name+" · "+f.id),qs(f.id));
    auto region=combo("Contorno");
    auto info=new QLabel;
    info->setWordWrap(true);layout->addWidget(info);
    auto coords=new QPlainTextEdit;coords->setObjectName("supportPoints");
    layout->addWidget(coords);
    auto error=new QLabel;error->setWordWrap(true);error->setStyleSheet("color:#ffbf80");
    layout->addWidget(error);
    auto buttons=new QGridLayout;layout->addLayout(buttons);
    Support current;
    bool generated=false;
    auto loadRing=[&]{
        auto i=region->currentIndex();
        if(i<0)return;
        coords->setPlainText(ringText(i?current.cuts.at(i-1).points:current.points));
        info->setText("X Y Z en metros por línea · "+(current.anchor.empty()?QString("escena"):QString("local de entidad"))+
            " · "+qs(current.source)+(current.edited?" · editada":""));
    };
    auto refresh=[&]{
        name->setText(qs(current.name));
        anchor->setCurrentIndex(anchor->findData(qs(current.anchor)));
        level->setCurrentIndex(level->findData(qs(current.level)));
        region->clear();region->addItem("Superficie");
        for(auto& c:current.cuts)region->addItem((c.hole?"Hueco · ":"Exclusión · ")+qs(c.id));
        loadRing();
    };
    auto load=[&]{
        generated=false;
        viewport_->draft.reset();viewport_->update();error->clear();
        double x=point?(*point)[0]:0,z=point?(*point)[2]:0;
        current=list->currentIndex()?scene_.space.supports.at(list->currentIndex()-1):
            Support{fresh(),"","","Superficie","manual",{{x-1,0,z-1},{x+1,0,z-1},{x+1,0,z+1},{x-1,0,z+1}},{}};
        refresh();
    };
    connect(list,&QComboBox::currentIndexChanged,&dlg,load);
    int previous=-1;
    connect(region,&QComboBox::currentIndexChanged,&dlg,[&](int index){
        if(index>=0&&previous>=0){
            try{
                auto r=parse(coords->toPlainText());
                auto& old=previous?current.cuts.at(previous-1).points:current.points;
                if(old!=r){old=r;current.edited=true;}
            }catch(const std::exception& ex){
                QSignalBlocker block(region);region->setCurrentIndex(previous);
                error->setText(ex.what());return;
            }
        }
        previous=index;loadRing();
    });
    load();
    for(int i=1;i<list->count();++i)if(scene_.space.supports[i-1].id==id)list->setCurrentIndex(i);
    auto candidate=[&]{
        auto v=current;
        auto i=region->currentIndex();
        auto& r=i?v.cuts.at(i-1).points:v.points;
        auto changed=parse(coords->toPlainText());
        if(changed!=r)v.edited=true;
        r=changed;
        v.name=name->text().trimmed().toStdString();
        v.level=level->currentData().toString().toStdString();
        auto to=anchor->currentData().toString().toStdString();
        if(v.anchor!=to)v=attached(scene_,v,to);
        validateShape(v,false);validateShape(evaluated(scene_,v),true);
        return v;
    };
    auto accept=[&](State next){validate(next.scene);push(std::move(next));dlg.accept();};
    auto confirm=[&](QString msg){
        return QMessageBox::question(&dlg,"Revisar impacto",msg,QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)==QMessageBox::Yes;
    };
    int count=0;
    auto action=[&](QString label,auto fn){
        auto b=new QPushButton(label);b->setAutoDefault(false);
        buttons->addWidget(b,count/3,count%3);++count;
        if(label=="Usar cota"||label=="Eliminar nivel"){
            auto enable=[=]{b->setEnabled(level->currentIndex()>0&&(label!="Usar cota"||list->currentIndex()==0));};
            connect(level,&QComboBox::currentIndexChanged,b,enable);
            connect(list,&QComboBox::currentIndexChanged,b,enable);
            enable();
        }
        connect(b,&QPushButton::clicked,&dlg,[&,fn]{
            try{error->clear();fn();}catch(const std::exception& ex){error->setText(ex.what());}
        });
    };
    for(bool approx:{false,true})action(approx?"Aproximar caja":"Generar cara",[&,approx]{
        if(selected_.empty())throw std::runtime_error("Seleccioná antes una entidad en el visor");
        auto r=viewport_->candidate(scene_.entity(selected_),approx);
        if(approx&&!confirm("La caja local puede cubrir huecos o zonas sin geometría real. ¿Previsualizar igualmente?"))return;
        if(list->currentIndex()){
            if(current.source=="manual"||current.anchor!=selected_||current.source!=(approx?"bounds":"face"))
                throw std::runtime_error("Para generar elegí Nueva o regenerá sobre el mismo anclaje y método");
            if(!confirm("Regenerar "+qs(current.id)+(current.edited?" con modificaciones manuales":"")+
                ". Se reemplaza el contorno y se validan "+QString::number(current.cuts.size())+" regiones. ¿Confirmás la correspondencia?"))return;
        }
        auto proposal=current;
        proposal.anchor=selected_;proposal.points=r;proposal.source=approx?"bounds":"face";
        proposal.edited=false;
        validateShape(proposal,false);validateShape(evaluated(scene_,proposal),true);
        current=std::move(proposal);generated=true;
        refresh();viewport_->draft=candidate();viewport_->update();
    });
    action("Desactivar",[&]{
        auto next=state();auto& v=next.scene.space.supports;
        QStringList impacted;
        for(auto& a:v)if(!selected_.empty()&&a.anchor==selected_&&a.source!="manual")
            impacted<<qs(a.name+" "+a.id)+" · regiones "+QString::number(a.cuts.size())+(a.edited?" · editada":"");
        if(impacted.empty())throw std::runtime_error("Sin superficies generadas en la entidad seleccionada");
        if(!confirm("¿Eliminar las generadas y sus regiones?\n"+impacted.join("\n")))return;
        v.erase(std::remove_if(v.begin(),v.end(),[&](auto& a){return a.anchor==selected_&&a.source!="manual";}),v.end());
        accept(next);
    });
    for(bool hole:{true,false})action(hole?"+ Hueco":"+ Exclusión",[&,hole]{
        current=candidate();
        current.cuts.push_back({fresh(),hole,{}});current.edited=true;
        refresh();region->setCurrentIndex(region->count()-1);
        info->setText("Ingresá los vértices interiores en el plano del apoyo · X Y Z");
    });
    action("Eliminar",[&]{
        auto next=state();auto& v=next.scene.space.supports;
        int i=list->currentIndex()-1,j=region->currentIndex()-1;
        if(i<0)throw std::runtime_error("Cancelá para descartar la nueva superficie");
        if(j>=0){
            if(j>=int(v[i].cuts.size())||!confirm("¿Eliminar "+region->currentText()+"?"))return;
            v[i].cuts.erase(v[i].cuts.begin()+j);v[i].edited=true;
        }else{
            if(!confirm("¿Eliminar "+list->currentText()+" y "+QString::number(v[i].cuts.size())+" regiones?"))return;
            v.erase(v.begin()+i);
        }
        accept(next);
    });
    action("Nivel + / editar",[&]{
        auto next=state();auto& levels=next.scene.space.floors;
        int i=level->currentIndex()-1;
        Floor f=i<0?Floor{fresh(),"Nivel",0,{}}:levels.at(i);
        bool ok;
        auto title=QInputDialog::getText(&dlg,"Nivel","Nombre",QLineEdit::Normal,qs(f.name),&ok);
        if(!ok)return;
        f.name=title.trimmed().toStdString();
        f.height=QInputDialog::getDouble(&dlg,"Nivel","Referencia Y (m)",f.height,-9999,9999,6,&ok);
        if(!ok)return;
        if(!selected_.empty()&&confirm("¿Incluir la entidad seleccionada en este nivel?")){
            for(auto& l:levels)l.members.erase(std::remove(l.members.begin(),l.members.end(),selected_),l.members.end());
            if(std::find(f.members.begin(),f.members.end(),selected_)==f.members.end())f.members.push_back(selected_);
        }
        if(i<0)levels.push_back(f);else levels[i]=f;
        accept(next);
    });
    action("Eliminar nivel",[&]{
        int i=level->currentIndex()-1;
        if(i<0)throw std::runtime_error("Elegí el nivel que querés quitar");
        auto next=state();auto& space=next.scene.space;
        auto& f=space.floors.at(i);
        QStringList links;
        for(auto& v:space.supports)if(v.level==f.id){links<<qs(v.name+" "+v.id);v.level.clear();}
        for(auto& m:f.members)links<<qs(m);
        if(!confirm("¿Eliminar "+level->currentText()+"? Se conservan sin esta pertenencia las siguientes superficies y entidades.\n"+links.join("\n")))return;
        space.floors.erase(space.floors.begin()+i);
        accept(next);
    });
    action("Aislar / todos",[&]{
        auto id=level->currentData().toString().toStdString();
        viewport_->filterLevel=viewport_->filterLevel==id?Uuid{}:id;
        viewport_->update();dlg.reject();
    });
    action("Usar cota",[&]{
        if(!level->currentIndex()||list->currentIndex())throw std::runtime_error("Elegí Nueva y un nivel");
        auto r=parse(coords->toPlainText());
        for(auto& p:r)p[1]=scene_.space.floors[level->currentIndex()-1].height;
        coords->setPlainText(ringText(r));
    });
    action("Previsualizar",[&]{viewport_->draft=candidate();viewport_->update();});
    action("Confirmar",[&]{
        auto v=candidate();
        if(generated&&v.anchor!=selected_)throw std::runtime_error("Confirmá primero la entidad de origen y luego reasociá");
        if(generated&&v.source=="bounds"&&!confirm("¿Confirmar aproximación explícita por caja?"))return;
        auto next=state();auto& listData=next.scene.space.supports;
        if(list->currentIndex())listData.at(list->currentIndex()-1)=v;
        else listData.push_back(v);
        accept(next);
    });
    action("Cancelar",[&]{dlg.reject();});
    dlg.exec();viewport_->draft.reset();viewport_->update();
}
}
