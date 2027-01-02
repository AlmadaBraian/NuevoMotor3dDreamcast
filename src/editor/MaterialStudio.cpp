#include "MainWindow.h"
#include "scene/Spatial.h"
#include "Viewport.h"
#include "TexturePanel.h"
#include "scene/AppearanceGeometry.h"
#include "UVCanvas.h"
#include "scene/UVTools.h"
#include <QJsonObject>
#include <QJsonArray>
#include "store/AppearanceCodec.h"
#include <cmath>
namespace en {
namespace {
Uuid makeId(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
QString text(const std::string& s){return QString::fromStdString(s);}
bool replaceShared(Entity& item,const std::shared_ptr<const mapping::Surface>& material){
    bool changed=false;
    auto replace=[&](auto& entries){
        for(auto& entry:entries){
            auto& m=entry.second.material;
            if(m&&m->id==material->id){m=material;changed=true;}
        }
    };
    if(item.instance.appearance){
        auto a=std::make_shared<mapping::InstanceStyle>(*item.instance.appearance);
        replace(a->bindings);
        if(changed)item.instance.appearance=a;
    }else if(item.building&&item.building->appearance){
        auto a=std::make_shared<mapping::Appearance>(*item.building->appearance);
        replace(a->slotsByTarget);
        if(changed)item.building->appearance=a;
    }
    return changed;
}
class FaceHighlight:public QWidget {
public:
    Viewport* view;
    std::vector<Ring> rings;
    std::vector<std::set<int>> corners;
    std::function<bool(QMouseEvent*)> pick;
    bool eventFilter(QObject*,QEvent* e)override{
        return e->type()==QEvent::MouseButtonPress&&pick&&pick(static_cast<QMouseEvent*>(e));
    }
    explicit FaceHighlight(Viewport* v):QWidget(v),view(v){
        setAttribute(Qt::WA_TransparentForMouseEvents);
        auto tick=new QTimer(this);
        connect(tick,&QTimer::timeout,this,[this]{setGeometry(view->rect());update();});
        tick->start(80);
    }
    void paintEvent(QPaintEvent*)override{
        if(rings.empty())return;
        QPainter p(this);p.setPen(QPen(QColor("#ffbf50"),2));p.setBrush(QColor(255,192,56,55));
        for(size_t i=0;i<rings.size();++i){
            auto polygon=view->screenRing(rings[i]);p.save();p.drawPolygon(polygon);
            p.setBrush(QColor("#ffae20"));p.setPen(QPen(QColor("#182434"),1));
            for(int j:corners[i])if(j<polygon.size())p.drawEllipse(polygon[j],5,5);
            p.restore();
        }
    }
};
}
void MainWindow::materialStudio(){
    using namespace mapping;
    if(!editable()||selection_.size()!=1||viewport_->dragging()){
        statusBar()->showMessage("Seleccioná una figura desbloqueada",4000);return;
    }
    Scene session=scene_;
    Uuid editing=selected_,nextObject;
    bool sharedChanges=false;
    QByteArray placement;
    auto signature=[](const Scene& scene){
        appearance::Writer tables;
        QJsonObject result;
        for(auto& e:scene.entities()){
            if(e.instance.appearance)result[text(e.id)]=appearance::encodeInstance(tables,*e.instance.appearance);
            if(e.building&&e.building->appearance)
                result[text(e.id)]=tables.encode(*e.building->appearance,*mapping::domain(*e.building));
        }
        result["resources"]=tables.tables();
        return result;
    };
    auto applySession=[&](QDialog& dialog,QLabel* message){
        try{
            if(signature(session)==signature(scene_)){sharedChanges=false;message->setText("Sin cambios pendientes.");return true;}
            if(sharedChanges&&QMessageBox::question(&dialog,"Material compartido",
                "Se actualizarán todas las aplicaciones de los materiales compartidos editados. ¿Continuar?",
                QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes)return false;
            auto next=state();next.scene=session;
            next.scene.space=scene_.space;next.scene.shows=scene_.shows;
            auto index=history_.index();push(std::move(next));
            if(history_.index()==index){message->setText(statusBar()->currentMessage());return false;}
            session=scene_;
            auto panel=TexturePanel::get(this);
            if(panel->active.material){
                auto sync=[&](auto& m){
                    if(m&&m->id==panel->active.material->id&&m!=panel->active.material){
                        auto active=panel->active;active.material=m;panel->collect(active);
                    }
                };
                for(auto& e:session.entities()){
                    if(e.instance.appearance)for(auto& entry:e.instance.appearance->bindings)sync(entry.second.material);
                    if(e.building&&e.building->appearance)for(auto& entry:e.building->appearance->slotsByTarget)sync(entry.second.material);
                }
            }
            sharedChanges=false;message->setText("Se aplicaron los cambios de la sesión.");return true;
        }catch(const std::exception& e){message->setText(e.what());return false;}
    };
    auto navigation=[&](QDialog& dialog,QGridLayout* layout,std::function<bool()> stage){
        auto combo=new QComboBox;combo->setObjectName("studioObject");
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        for(auto& entity:session.entities()){
            if(locked_.count(entity.id)||hidden_.count(entity.id))continue;
            if(entity.building||entity.mesh==sample::cube||viewport_->geometry_.find(entity.mesh))
                combo->addItem(text(entity.name)+" · "+text(entity.id.substr(0,7)),text(entity.id));
        }
        combo->setCurrentIndex(combo->findData(text(editing)));
        auto header=new QHBoxLayout;
        header->addWidget(new QLabel("Objeto"));header->addWidget(combo,1);
        header->addWidget(new QLabel("Aplicar confirma todos los cambios pendientes de la sesión."));
        layout->addLayout(header,0,0,1,layout->columnCount());
        connect(combo,&QComboBox::currentIndexChanged,&dialog,[&,combo,stage](int index){
            if(index<0)return;
            if(!stage()){QSignalBlocker block(combo);combo->setCurrentIndex(combo->findData(text(editing)));return;}
            nextObject=combo->currentData().toString().toStdString();
            placement=dialog.saveGeometry();
            dialog.done(32);
        });
        if(!placement.isEmpty())dialog.restoreGeometry(placement);
    };
    auto editObject=[&]{
    auto original=session.entity(editing);

    if(!original.building&&original.mesh==sample::cube)original.building.emplace();
    if(!original.building){
        auto found=viewport_->geometry_.find(original.mesh);
        if(!found){statusBar()->showMessage("Modelo sin regiones disponibles",5000);return;}
        auto source=found->source;
        auto panel=TexturePanel::get(this);
        auto regionsByKey=regions(*source);
        InstanceStyle base;
        if(original.instance.appearance)base=*original.instance.appearance;
        Scene isolated(session.id(),{Entity{original.id,original.name,{},original.mesh,{},original.instance}});
        QDialog trial(this);trial.setWindowTitle("Materiales y UV · "+text(original.name));trial.resize(1160,760);
        auto layout=new QGridLayout(&trial);
        auto parts=new QComboBox;parts->setObjectName("importRegions");
        std::vector<RegionKey> keys;
        for(auto& entry:regionsByKey)keys.push_back(entry.first);
        std::sort(keys.begin(),keys.end(),[&](auto& a,auto& b){
            return regionsByKey.at(a).sections.front()<regionsByKey.at(b).sections.front();
        });
        for(auto& key:keys){
            auto& region=regionsByKey.at(key);
            parts->addItem(QString("Nodo %1 · Malla %2 · Material %3 · %4 primitiva(s)").arg(text(key.node.substr(0,7)))
                .arg(text(key.mesh.substr(0,7))).arg(text(key.material.substr(0,7))).arg(region.sections.size()));
        }
        for(auto& [key,binding]:base.bindings)if(!key.whole()&&!regionsByKey.count(key)){
            keys.push_back(key);parts->addItem("Región ausente · "+text(key.material));
        }
        keys.emplace_back();parts->addItem("Instancia completa");
        auto styles=new QComboBox;styles->setObjectName("importMaterials");styles->addItem("Heredar material");
        using Mat=std::shared_ptr<const Surface>;
        std::vector<Mat> resources{nullptr};
        auto add=[&](Mat m){
            if(!m)return 0;
            for(int i=1;i<int(resources.size());++i)if(resources[i]->id==m->id)return i;
            resources.push_back(m);styles->addItem(text(m->name)+" · "+text(m->id.substr(0,7)));return int(resources.size()-1);
        };
        for(auto& e:session.entities()){
            if(e.building&&e.building->appearance)for(auto& entry:e.building->appearance->slotsByTarget)add(entry.second.material);
            if(e.instance.appearance)for(auto& entry:e.instance.appearance->bindings)add(entry.second.material);
        }
        layout->addWidget(parts,1,0);layout->addWidget(styles,1,1);
        // Offer only imported base materials whose sampler can be represented by the local contract.
        std::map<int,std::shared_ptr<const Source>> copied;
        for(auto& mat:source->materials){
            if(mat.image>=0&&mat.wrapS!=mat.wrapT)continue;
            auto m=std::make_shared<Surface>();m->id=makeId();m->name="Copia glTF "+mat.id.local.substr(0,7);
            auto& c=mat.color;
            m->color=QColor::fromRgbF(std::sqrt(c[0]),std::sqrt(c[1]),std::sqrt(c[2])).name().toStdString();
            m->unlit=mat.unlit;m->twoSided=mat.twoSided;m->alpha=int(mat.alpha);m->opacity=c[3];m->threshold=mat.cutoff;
            if(mat.image>=0){
                auto& originalImage=source->images.at(mat.image);
                if(originalImage.width>2048||originalImage.height>2048)continue;
                auto& image=copied[mat.image];
                if(!image){
                    for(auto& saved:resources)if(saved&&saved->texture){
                        auto known=saved->texture->image;
                        if(known->catalog==source->ref&&known->part==originalImage.id.local){
                            auto stored=QImage::fromData(QByteArray::fromBase64(QByteArray::fromStdString(known->png)));
                            if(stored.convertToFormat(QImage::Format_RGBA8888)==QImage(originalImage.rgba.data(),originalImage.width,
                                originalImage.height,QImage::Format_RGBA8888))image=known;
                        }
                    }
                }
                if(!image){
                    QImage data(originalImage.rgba.data(),originalImage.width,originalImage.height,QImage::Format_RGBA8888);
                    QByteArray png;QBuffer buffer(&png);buffer.open(QIODevice::WriteOnly);
                    if(!data.save(&buffer,"PNG"))continue;
                    auto local=std::make_shared<Source>();local->id=makeId();local->label=m->name;local->catalog=source->ref;
                    local->part=originalImage.id.local;local->png=png.toBase64().toStdString();image=local;
                }
                auto t=std::make_shared<Texture>();t->image=image;t->id=makeId();t->wrap=int(mat.wrapS);m->texture=t;
            }
            add(m);
        }
        auto view=new Viewport(isolated);view->showGrid(false);view->showAxes(false);
        view->registerModel(text(original.name),source);view->select(original.id,{original.id},{});
        auto map=new UVCanvas(&trial);
        auto area=new QSplitter(Qt::Horizontal);area->setChildrenCollapsible(false);
        area->addWidget(panel->browser(&trial,[&](Paint chosen){
            styles->setCurrentIndex(add(chosen.material));
        }));
        area->addWidget(view);area->addWidget(map);area->setSizes({235,430,470});
        auto stack=new QSplitter(Qt::Vertical);
        stack->setChildrenCollapsible(false);stack->addWidget(area);
        auto controls=new QWidget;auto fields=new QVBoxLayout(controls);
        fields->setContentsMargins(0,2,0,2);fields->setAlignment(Qt::AlignTop);
        auto scroll=new QScrollArea;scroll->setWidgetResizable(true);scroll->setWidget(controls);
        scroll->setMinimumHeight(126);stack->addWidget(scroll);stack->setSizes({470,180});
        stack->setStretchFactor(0,1);
        layout->addWidget(stack,2,0,1,2);layout->setRowStretch(2,1);
        layout->setColumnStretch(0,1);layout->setColumnStretch(1,1);
        auto diagnostic=new QLabel;diagnostic->setWordWrap(true);diagnostic->setObjectName("instanceStatus");
        fields->addWidget(diagnostic);
        auto ops=new QHBoxLayout;fields->addLayout(ops);
        auto button=[&](QString name,auto fn){auto b=new QPushButton(name);ops->addWidget(b);connect(b,&QPushButton::clicked,&trial,fn);return b;};
        auto mode=new QComboBox;mode->addItems({"Vértice","Borde","Cara","Isla"});ops->addWidget(mode);
        connect(mode,&QComboBox::currentIndexChanged,&trial,[&](int i){map->mode=i;});
        auto all=button("Todo el mapa",[=]{map->selectAll();});
        auto value=[&](QString label,double start,double low=-10000.){
            auto spin=new QDoubleSpinBox;spin->setPrefix(label);spin->setRange(low,10000);spin->setDecimals(4);
            spin->setValue(start);spin->setSingleStep(.1);ops->addWidget(spin);return spin;
        };
        auto u=value("U ",0),v=value("V ",0),scale=value("Escala ",1),angle=value("Giro ",0);
        auto modify=button("Transformar UV",[&]{Projection p;p.offset={u->value(),v->value()};p.degrees=angle->value();
            map->change([&](UV t){return transform({t[0]*scale->value(),t[1]*scale->value()},p);});});
        auto undo=button("Deshacer UV",[=]{map->history(false);});
        auto redo=button("Rehacer UV",[=]{map->history(true);});
        ops=new QHBoxLayout;fields->addLayout(ops);
        auto enable=new QCheckBox("Transformación particular");ops->addWidget(enable);
        enable->setObjectName("instanceTransform");
        auto ru=value("Repetir U ",1,.0001),rv=value("V ",1,.0001),du=value("Desplazar U ",0),dv=value("V ",0),turn=value("Giro ",0,-3600.);
        turn->setMaximum(3600);ru->setObjectName("instanceRepeat");
        ops=new QHBoxLayout;fields->addLayout(ops);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Apply|QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
        buttons->button(QDialogButtonBox::Ok)->setText("Aceptar");
        buttons->button(QDialogButtonBox::Apply)->setText("Aplicar");
        buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
        layout->addWidget(buttons,3,0,1,2);
        int row=0;
        InstanceStyle draft;
        bool loading=false,dirty=false;
        std::map<Uuid,Mat> shared;
        auto redraw=[&]{
            auto item=isolated.entities().front();
            item.instance.appearance=draft.bindings.empty()?nullptr:std::make_shared<InstanceStyle>(draft);
            isolated=Scene(session.id(),{item});view->update();
            auto key=keys[row];auto result=draft.resolve(key);map->image={};
            auto found=regionsByKey.find(key);
            QString status;
            if(found!=regionsByKey.end()){
                auto& region=found->second;
                auto& src=source->materials.at(region.first->material);
                status="Material efectivo · "+(result.material?text(result.material->name):"Original "+text(key.material.substr(0,7)));
                if(!result.material&&src.image>=0){
                    auto& im=source->images.at(src.image);
                    map->image=QImage(im.rgba.data(),im.width,im.height,QImage::Format_RGBA8888).copy();
                }
                if(result.uv){
                    auto reason=incompatibility(region,*result.uv);
                    status+=reason.isEmpty()?" · UV particulares":" · "+reason+". UV guardadas en pausa. Se usan las originales.";
                }
                if(!region.unique())status+=" · Material y transformación conjuntos. UV bloqueadas por correspondencia ambigua.";
            }else status=key.whole()?"Los ajustes de región tienen prioridad. Elegí una región para editar UV.":"Región ausente. Se conservan sus ajustes hasta que decidas quitarlos.";
            if(result.material&&result.material->texture)map->image=QImage::fromData(QByteArray::fromBase64(QByteArray::fromStdString(result.material->texture->image->png)));
            diagnostic->setText(status);map->update();
        };
        auto update=[&]{
            if(loading)return;
            auto& b=draft.bindings[keys[row]];
            b.material=resources.at(styles->currentIndex());
            if(enable->isChecked()){
                if(!b.transform)b.transform=Projection{};
                auto& p=*b.transform;p.repeat={ru->value(),rv->value()};p.offset={du->value(),dv->value()};p.degrees=turn->value();
            }else b.transform.reset();
            if(b.empty())draft.bindings.erase(keys[row]);
            dirty=true;redraw();
        };
        auto library=button("Ampliar biblioteca…",[&]{auto chosen=panel->choose(&trial);if(chosen.material)styles->setCurrentIndex(add(chosen.material));});
        library->setObjectName("chooseTexture");
        auto tint=[&](bool common){
            auto current=draft.resolve(keys[row]).material;
            if(common&&!current){diagnostic->setText("Elegí un material de escena para editarlo en todas sus aplicaciones.");return;}
            auto color=QColorDialog::getColor(current?QColor(text(current->color)):Qt::white,&trial);
            if(!color.isValid())return;
            auto m=current?std::make_shared<Surface>(*current):std::make_shared<Surface>();
            m->color=color.name().toStdString();
            if(common){
                shared[m->id]=m;
                for(auto& entry:draft.bindings)if(entry.second.material&&entry.second.material->id==m->id)entry.second.material=m;
                int index=add(m);resources[index]=m;styles->setCurrentIndex(index);update();
            }else{m->id=makeId();m->name=current?current->name+" · variante":"Color particular";styles->setCurrentIndex(add(m));}
        };
        button("Color particular…",[&]{tint(false);});
        button("Editar color compartido…",[&]{tint(true);});
        auto clearUV=new QPushButton("Restablecer UV");ops->addWidget(clearUV);
        auto reset=new QPushButton("Heredar región");ops->addWidget(reset);
        auto originalButton=new QPushButton("Original completo");ops->addWidget(originalButton);
        auto load=[&]{
            loading=true;
            auto key=keys[row];Override b;
            if(auto it=draft.bindings.find(key);it!=draft.bindings.end())b=it->second;
            styles->setCurrentIndex(add(b.material));
            auto p=draft.resolve(key).transform.value_or(Projection{});
            enable->setChecked(bool(b.transform));
            ru->setValue(p.repeat[0]);rv->setValue(p.repeat[1]);du->setValue(p.offset[0]);dv->setValue(p.offset[1]);turn->setValue(p.degrees);
            for(auto spin:{ru,rv,du,dv,turn})spin->setEnabled(enable->isChecked());
            map->loops.clear();Chart chart;bool editableUV=false;
            if(auto it=regionsByKey.find(key);it!=regionsByKey.end()&&it->second.unique()){
                auto& primitive=*it->second.first;
                editableUV=!b.uv||incompatibility(it->second,*b.uv).isEmpty();
                chart=editableUV&&b.uv?b.uv->chart:originalUV(primitive);
                for(size_t k=0;k<primitive.indices.size();k+=3)map->loops.push_back({primitive.indices[k],primitive.indices[k+1],primitive.indices[k+2]});
            }
            map->reset(std::move(chart));map->setEnabled(editableUV);
            for(auto b:{modify,all,undo,redo})b->setEnabled(editableUV);
            clearUV->setEnabled(bool(b.uv));reset->setEnabled(!b.empty());
            loading=false;redraw();
        };
        connect(parts,&QComboBox::currentIndexChanged,&trial,[&](int i){
            row=i;load();
        });
        connect(enable,&QCheckBox::toggled,&trial,[&](bool on){
            for(auto spin:{ru,rv,du,dv,turn})spin->setEnabled(on);
            update();
        });
        connect(styles,&QComboBox::currentIndexChanged,&trial,update);
        for(auto spin:{ru,rv,du,dv,turn})connect(spin,&QDoubleSpinBox::valueChanged,&trial,update);
        map->emptySelection=[&]{diagnostic->setText("Seleccioná esquinas o todo el mapa.");};
        map->changed=[&]{
            if(!map->isEnabled())return;
            auto& primitive=*regionsByKey.at(keys[row]).first;
            auto& b=draft.bindings[keys[row]];
            b.uv=map->chart==originalUV(primitive)?nullptr:std::make_shared<CornerMap>(authored(primitive,map->chart));
            clearUV->setEnabled(bool(b.uv));update();
        };
        connect(clearUV,&QPushButton::clicked,&trial,[&]{
            auto key=keys[row];draft.bindings[key].uv.reset();if(draft.bindings[key].empty())draft.bindings.erase(key);
            dirty=true;load();
        });
        connect(reset,&QPushButton::clicked,&trial,[&]{draft.bindings.erase(keys[row]);dirty=true;load();});
        connect(originalButton,&QPushButton::clicked,&trial,[&]{draft.bindings.clear();dirty=true;load();});
        auto stage=[&]{
            if(!dirty)return true;
            auto items=session.entities();
            for(auto& item:items){
                if(item.id==original.id)item.instance.appearance=isolated.entities().front().instance.appearance;
                else for(auto& entry:shared)if(replaceShared(item,entry.second)&&locked_.count(item.id)){
                    diagnostic->setText("Hay una aplicación bloqueada. Usá un color particular.");return false;
                }
            }
            session=Scene(session.id(),std::move(items));sharedChanges|=!shared.empty();
            dirty=false;shared.clear();
            return true;
        };
        navigation(trial,layout,stage);
        auto commit=[&](bool close){
            if(!stage()||!applySession(trial,diagnostic))return;
            base=draft;
            if(close){trial.accept();return;}
            auto restore=map->rememberView();load();restore();
        };
        connect(buttons->button(QDialogButtonBox::Apply),&QPushButton::clicked,&trial,[&]{commit(false);});
        connect(buttons,&QDialogButtonBox::accepted,&trial,[&]{commit(true);});
        connect(buttons,&QDialogButtonBox::rejected,&trial,&QDialog::reject);
        draft=base;load();view->frameSelection();trial.exec();return;
    }
    const auto mesh=figures::evaluate(*mapping::domain(*original.building));
    auto model=scene_.modelMatrix(editing);
    Appearance base;
    if(original.building->appearance)base=*original.building->appearance;
    auto panel=TexturePanel::get(this);
    Scene preview=session;
    QDialog dlg(this);dlg.setObjectName("materials3");dlg.setWindowTitle("Materiales y UV · "+text(original.name));
    dlg.resize(1240,740);
    auto layout=new QGridLayout(&dlg);
    auto target=new QComboBox;target->setObjectName("surfaceTarget");
    target->addItems({"Entidad completa","Tapas y perfiles","Laterales"});
    for(int i=0;i<int(mesh.faces.size());++i)target->addItem(QString("Cara %1").arg(i+1));
    if(!original.building->figure){target->setItemText(1,"Cara principal");target->setItemText(2,"Otras caras");}
    auto materials=new QComboBox;materials->setObjectName("materialList");
    materials->addItem("Nuevo material");
    std::vector<std::shared_ptr<const Surface>> resources{nullptr};
    auto shelf=new ImageShelf(&dlg);shelf->setMinimumWidth(170);
    shelf->importedPaths=[panel](QStringList paths){panel->includeFiles(paths);};
    auto none=new QListWidgetItem("Sin textura",shelf);
    auto addMaterial=[&](std::shared_ptr<const Surface> s){
        if(!s)return 0;
        for(int i=1;i<int(resources.size());++i)if(resources[i]->id==s->id)return i;
        resources.push_back(s);materials->addItem(text(s->name)+" · "+text(s->id.substr(0,6)));
        if(auto t=s->texture)shelf->add(text(t->image->label),QByteArray::fromStdString(t->image->png));
        return int(resources.size()-1);
    };
    for(auto& e:session.entities())if(e.building){
        if(e.building->appearance)for(auto& [key,b]:e.building->appearance->slotsByTarget)addMaterial(b.material);
        for(auto& f:e.building->faces)shelf->add(text(f.label),QByteArray::fromStdString(f.png));
    }
    for(auto& e:session.entities())if(e.instance.appearance)
        for(auto& entry:e.instance.appearance->bindings)addMaterial(entry.second.material);
    int active=addMaterial(panel->active.material);
    std::map<QListWidgetItem*,std::shared_ptr<const Source>> imported;
    for(auto& catalog:store_.project.catalogs)for(auto& resource:catalog.resources)if(resource.preview)
        for(auto& image:resource.preview->images){
            if(image.width>2048||image.height>2048||image.rgba.empty())continue;
            QImage im(image.rgba.data(),image.width,image.height,QImage::Format_RGBA8888);
            QByteArray bytes;QBuffer b(&bytes);b.open(QIODevice::WriteOnly);
            if(!im.save(&b,"PNG"))continue;
            auto src=std::make_shared<Source>();src->id=makeId();src->catalog=resource.ref;src->part=image.id.local;
            src->label=resource.source+" · "+image.id.local.substr(0,6);src->png=bytes.toBase64().toStdString();
            shelf->add(text(src->label),QByteArray::fromStdString(src->png));imported[shelf->currentItem()]=src;
        }
    layout->addWidget(target,1,0);layout->addWidget(materials,1,1);
    auto strategy=new QComboBox;strategy->setObjectName("sharing");
    strategy->addItems({"Usar material seleccionado","Crear variante particular","Editar compartido en esta escena","Quitar asignación y heredar"});
    layout->addWidget(strategy,1,2);
    auto areas=new QSplitter(Qt::Horizontal);areas->setChildrenCollapsible(false);
    layout->addWidget(areas,2,0,1,3);layout->setRowStretch(2,1);
    auto side=new QWidget;areas->addWidget(side);
    auto left=new QVBoxLayout(side);left->setContentsMargins(0,0,0,0);
    left->addWidget(panel->browser(&dlg,[&](Paint chosen){
        materials->setCurrentIndex(addMaterial(chosen.material));strategy->setCurrentIndex(0);
    }),3);
    left->addWidget(new QLabel("Imágenes del proyecto"));
    auto search=new QLineEdit;search->setPlaceholderText("Buscar imagen…");left->addWidget(search);
    connect(search,&QLineEdit::textChanged,&dlg,[=](QString q){
        for(int i=1;i<shelf->count();++i)shelf->item(i)->setHidden(!shelf->item(i)->text().contains(q,Qt::CaseInsensitive));
    });
    left->addWidget(shelf,1);
    auto files=new QPushButton("Importar imágenes…");auto dir=new QPushButton("Importar carpeta…");
    auto library=new QPushButton("Ampliar biblioteca…");library->setObjectName("chooseTexture");left->addWidget(library);
    connect(library,&QPushButton::clicked,&dlg,[&]{
        auto chosen=panel->choose(&dlg);
        if(!chosen.material)return;
        materials->setCurrentIndex(addMaterial(chosen.material));strategy->setCurrentIndex(0);
    });
    left->addWidget(files);left->addWidget(dir);
    connect(files,&QPushButton::clicked,&dlg,[&]{shelf->importPaths(QFileDialog::getOpenFileNames(&dlg,"Texturas",{},"Imágenes (*.png *.jpg *.jpeg *.bmp)"));});
    connect(dir,&QPushButton::clicked,&dlg,[&]{
        auto path=QFileDialog::getExistingDirectory(&dlg,"Texturas");
        if(!path.isEmpty())shelf->importPaths({path});
    });
    auto center=new QSplitter(Qt::Vertical);
    auto view=new Viewport(preview);view->showGrid(false);view->showAxes(false);
    view->select(editing,{editing},{});center->addWidget(view);
    viewport_->copyModelsTo(*view);
    auto highlight=new FaceHighlight(view);
    auto canvas=new UVCanvas(center);center->addWidget(canvas);
    for(auto& face:mesh.faces)canvas->loops.push_back(face.loop);
    areas->addWidget(center);center->setChildrenCollapsible(false);layout->setColumnStretch(1,1);
    auto tabs=new QTabWidget;tabs->setObjectName("materialTabs");areas->addWidget(tabs);areas->setSizes({245,540,385});
    auto page=[&](QString name){
        auto w=new QWidget;auto f=new QFormLayout(w);f->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        tabs->addTab(w,name);return f;
    };
    auto form=page("Material");
    auto number=[&](QString label,double value,double low=-10000,double high=10000){
        auto box=new QDoubleSpinBox;box->setDecimals(4);box->setRange(low,high);box->setValue(value);box->setSingleStep(.1);
        box->setKeyboardTracking(false);form->addRow(label,box);return box;
    };
    auto flag=[&](QString title){auto b=new QCheckBox(title);form->addRow(b);return b;};
    auto choices=[&](QString title,QStringList options){
        auto box=new QComboBox;box->addItems(options);form->addRow(title,box);return box;
    };
    auto name=new QLineEdit("Material");form->addRow("Nombre",name);
    auto tint=new QPushButton("#ffffff");form->addRow("Color base",tint);
    auto unlit=flag("Sin iluminación");auto both=flag("Caras dobles");
    auto emission=number("Emisión visual",0,0,10);
    auto alpha=choices("Alfa",{"Opaco","Máscara","Mezcla"});alpha->setObjectName("alphaMode");
    auto threshold=number("Umbral",.5,0,1);auto opacity=number("Opacidad",1,0,1);
    auto wrap=choices("Borde",{"Repetir","Reflejar","Limitar"});
    auto smooth=flag("Filtrado lineal");auto mip=flag("Niveles mip");
    auto diagnostic=new QLabel;diagnostic->setWordWrap(true);form->addRow(diagnostic);
    auto materialPage=tabs->widget(0);
    form=page("Proyección");
    auto mode=choices("Proyección",{"UV de origen","Planar","Caja","Cilíndrica","Esférica"});mode->setObjectName("projectionMode");
    auto axis=choices("Normal / eje",{"X","Y","Z"});
    auto world=flag("Marco global compartido");auto stretch=flag("Estirar a los límites");
    auto pair=[&](QString label,double start,double min=-10000.){
        auto row=new QHBoxLayout;std::array<QDoubleSpinBox*,2> pair{};
        for(auto& c:pair){c=new QDoubleSpinBox;c->setDecimals(4);c->setRange(min,10000);c->setValue(start);
            c->setKeyboardTracking(false);c->setSingleStep(.1);row->addWidget(c);}
        form->addRow(label,row);return pair;
    };
    auto size=pair("Tamaño U/V (m)",1,.0001);auto lock=flag("Conservar proporciones");
    auto repeat=pair("Repetición",1,.0001);auto offset=pair("Desplazar",0);auto pivot=pair("Pivote",0);
    auto degrees=number("Giro °",0,-3600,3600);auto mirrorU=flag("Reflejar U");auto mirrorV=flag("Reflejar V");
    std::array<QDoubleSpinBox*,3> origin;
    for(int k=0;k<3;++k)origin[k]=number(QString("Origen %1").arg("XYZ"[k]),0);
    form=page("Editar UV");
    auto selection=choices("Elegir",{"Vértice","Borde","Cara","Isla UV"});
    auto delta=pair("Desplazar",0);auto scale=pair("Escala",1);auto angle=number("Giro °",0,-3600,3600);
    auto move=new QPushButton("Transformar selección");form->addRow(move);
    auto command=choices("Operación",{"Reflejar U","Reflejar V","Alinear U","Alinear V","Cuadrícula","Píxeles"});
    auto step=number("Paso UV",.125,.0001,1);
    auto perform=new QPushButton("Aplicar operación");form->addRow(perform);
    auto undo=new QPushButton("Deshacer UV");auto redo=new QPushButton("Rehacer UV");form->addRow(undo,redo);
    auto reset=new QPushButton("Volver a la proyección");form->addRow(reset);
    auto help=new QLabel("Elegí esquinas o el mapa. Rueda para zoom, botón derecho para mover. El giro y el reflejo usan el centro 0,5. Las ediciones por esquina se guardan aparte de la transformación.");
    help->setWordWrap(true);form->addRow(help);
    auto allUV=new QPushButton("Seleccionar mapa");form->addRow(allUV);
    auto fit=new QPushButton("Ver mapa");auto zoom=new QPushButton("Encuadrar selección");form->addRow(fit,zoom);
    connect(allUV,&QPushButton::clicked,canvas,&UVCanvas::selectAll);
    connect(fit,&QPushButton::clicked,canvas,[=]{canvas->frameMap(false);});
    connect(zoom,&QPushButton::clicked,canvas,[=]{canvas->frameMap(true);});
    form=page("Caras");
    auto faces=new QListWidget;faces->setObjectName("materialFaces");
    faces->setSelectionMode(QAbstractItemView::ExtendedSelection);
    auto capAt=[&](int i){return mesh.faces[i].region!=figures::Region::Side;};
    auto refreshFaces=[&]{
    QSignalBlocker block(faces);
    for(int i=0;i<int(mesh.faces.size());++i){
        auto paint=base.resolve(i,capAt(i));
        auto& loop=mesh.faces[i].loop;
        auto vec=[&](int j){auto v=mesh.vertices[loop[j]];return QVector3D(v[0],v[1],v[2]);};
        auto n=QVector3D::normal(vec(0),vec(1),vec(2));
        QString label=capAt(i)?"Tapa":"Lateral";
        if(std::abs(n.y())>.99999)label=n.y()>0?"Superior":"Inferior";
        if(std::abs(n.z())>.99999)label=n.z()>0?"Frontal":"Posterior";
        if(std::abs(n.x())>.99999)label=n.x()>0?"Derecha":"Izquierda";
        auto fallback=text(original.building->faces[capAt(i)?0:1].label);
        if(i==faces->count())faces->addItem(QString());
        faces->item(i)->setText(QString("%1 · %2 · %3").arg(i+1).arg(label).arg(paint?text(paint->material->name):
            (fallback.isEmpty()?"Acabado anterior":fallback)));
    }
    };
    refreshFaces();
    auto instructions=new QLabel("Materiales actuales. Elegí caras aquí o en la vista 3D. Ctrl suma caras. Para unificar, se usa la configuración de la primera cara elegida.");
    instructions->setWordWrap(true);form->addRow(instructions);form->addRow(faces);
    auto allFaces=new QPushButton("Todas las caras");form->addRow(allFaces);
    auto inherit=new QPushButton("Quitar asignación y heredar");form->addRow(inherit);
    auto activeButton=new QPushButton("Usar textura activa");activeButton->setEnabled(active!=0);left->addWidget(activeButton);
    connect(activeButton,&QPushButton::clicked,&dlg,[=]{materials->setCurrentIndex(active);strategy->setCurrentIndex(0);});
    connect(inherit,&QPushButton::clicked,&dlg,[=]{strategy->setCurrentIndex(3);});
    connect(allFaces,&QPushButton::clicked,faces,&QListWidget::selectAll);
    form=page("Islas");
    auto tool=choices("Acción",{"Abrir costura","Coser borde","Separar +1 U","Desplegar por cara","Empaquetar islas","Densidad por cara","Preparar atlas"});
    auto density=number("Píxeles/m",128,1,65536);
    auto execute=new QPushButton("Aplicar a selección UV");form->addRow(execute);
    auto guide=new QLabel("Para costuras elegí un borde UV con vecino único. Las demás operaciones requieren caras completas. Atlas despliega cada cara y organiza la selección en 0–1. Densidad usa el área mundial antes de la transformación de textura.");
    guide->setWordWrap(true);form->addRow(guide);
    auto note=new QLabel;note->setWordWrap(true);layout->addWidget(note,3,0,1,2);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Apply|QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Aceptar");
    buttons->button(QDialogButtonBox::Apply)->setText("Aplicar");
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    layout->addWidget(buttons,3,2);
    connect(buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
    bool loading=false,manual=false;
    auto newMaterial=makeId(),newImage=makeId(),newTexture=makeId();
    Paint current;
    auto targetId=[&]{return target->currentIndex()-3;};
    std::set<int> group,visible;
    auto showFace=[&](int){
        highlight->rings.clear();highlight->corners.clear();
        std::set<int> ids;
        for(auto [i,j]:canvas->selected())ids.insert(i);
        for(int i:ids){
            auto& ring=highlight->rings.emplace_back();
            auto& corners=highlight->corners.emplace_back();
            for(auto id:mesh.faces[i].loop){
                if(canvas->selected().count({i,int(ring.size())}))corners.insert(int(ring.size()));
                ring.push_back(mapped(model,mesh.vertices[id]));
            }
        }
        highlight->update();
    };
    canvas->onFace=showFace;
    canvas->emptySelection=[&]{note->setText("Seleccioná elementos UV antes de transformar.");};
    connect(execute,&QPushButton::clicked,&dlg,[&]{
        try{
            auto g=mesh;
            for(auto& v:g.vertices)v=mapped(model,v);
            auto op=OperationUV(tool->currentIndex());
            if(tool->currentIndex()>1)for(auto [i,j]:canvas->selected())
                for(int k=0;k<int(canvas->chart[i].size());++k)if(!canvas->selected().count({i,k}))
                    throw std::invalid_argument("Elegí caras completas en Editar UV.");
            if(op==OperationUV::Density&&canvas->image.isNull())throw std::invalid_argument("Elegí una textura para ajustar la densidad.");
            canvas->replace(editUV(g,canvas->chart,canvas->selected(),op,canvas->image.isNull()?1024:canvas->image.width(),
                canvas->image.isNull()?1024:canvas->image.height(),density->value()));
            canvas->frameMap(false);
        }catch(const std::exception& e){note->setText(e.what());}
    });
    bool changedUV=false,pending=false;
    auto update=[&]{
        if(loading)return;
        pending=true;
        try{
            auto selected=resources.at(materials->currentIndex());
            int action=strategy->currentIndex();
            auto style=std::make_shared<Surface>();
            style->id=selected&&action==2?selected->id:newMaterial;
            style->name=name->text().trimmed().toStdString();style->color=tint->text().toStdString();
            style->unlit=unlit->isChecked();style->twoSided=both->isChecked();style->emission=emission->value();
            style->alpha=alpha->currentIndex();style->threshold=threshold->value();style->opacity=opacity->value();
            auto entry=shelf->currentItem();
            if(entry&&entry!=none){
                auto png=entry->data(Qt::UserRole).toByteArray();
                auto image=std::make_shared<Source>();image->id=newImage;image->label=entry->data(Qt::UserRole+1).toString().toStdString();image->png=png.toStdString();
                auto t=std::make_shared<Texture>();t->id=newTexture;t->image=image;
                if(imported.count(entry))t->image=imported.at(entry);
                for(auto& r:resources)if(r&&r->texture&&r->texture->image->png==image->png&&r->texture->image->label==image->label)t->image=r->texture->image;
                t->wrap=wrap->currentIndex();t->smooth=smooth->isChecked();t->mips=mip->isChecked();style->texture=t;
                if(selected&&selected->texture){
                    auto& old=*selected->texture;
                    if(old.image->id==t->image->id&&old.wrap==t->wrap&&old.smooth==t->smooth&&old.mips==t->mips)
                        style->texture=selected->texture;
                }
            }
            current.material=selected&&action==0?selected:style;
            auto& p=current.projection;
            p.mode=Mode(mode->currentIndex());p.axis=axis->currentIndex();p.world=world->isChecked();p.stretch=stretch->isChecked();
            for(int k=0;k<3;++k)p.origin[k]=origin[k]->value();
            for(int k=0;k<2;++k){p.size[k]=size[k]->value();p.repeat[k]=repeat[k]->value();p.offset[k]=offset[k]->value();p.pivot[k]=pivot[k]->value();}
            p.degrees=degrees->value();p.mirrorU=mirrorU->isChecked();p.mirrorV=mirrorV->isChecked();
            tabs->widget(1)->setEnabled(action!=3);
            tabs->widget(2)->setEnabled(action!=3&&!visible.empty());
            tabs->widget(4)->setEnabled(action!=3&&!visible.empty());
            canvas->setEnabled(action!=3&&!visible.empty());
            materialPage->setEnabled(action!=3&&(!selected||action!=0));
            shelf->setEnabled(materialPage->isEnabled());
            if(!manual){
                Projection raw;raw.mode=p.mode;raw.axis=p.axis;raw.world=p.world;raw.stretch=p.stretch;raw.origin=p.origin;
                auto next=project(mesh,raw,model);
                if(next!=canvas->chart){canvas->reset(std::move(next));canvas->restrictTo(visible,targetId()>=0);}
            }
            current.manual=manual?canvas->chart:Chart{};
            canvas->image=QImage();
            if(auto t=current.material->texture)
                canvas->image=QImage::fromData(QByteArray::fromBase64(QByteArray::fromStdString(t->image->png)));
            canvas->update();
            diagnostic->setText(canvas->image.isNull()?"Color uniforme":QString("%1 × %2 · %3 KiB RGBA sin mip · Dreamcast sin verificar")
                .arg(canvas->image.width()).arg(canvas->image.height()).arg(canvas->image.sizeInBytes()/1024));
            auto a=std::make_shared<Appearance>(base);
            if(!current.manual.empty()&&group.size()>1&&group.size()>1000000/mesh.faces.size())
                throw std::invalid_argument("Demasiadas copias UV. Elegí una región o la entidad.");
            for(int key:group){
                if(action==3)a->slotsByTarget.erase(key);
                else{
                    auto applied=current;
                    if(group.size()>1&&!changedUV){
                        if(auto old=base.resolve(key,capAt(key)))applied.manual=old->manual;
                        else applied.manual.clear();
                    }
                    a->slotsByTarget[key]=std::move(applied);
                }
            }
            if(action==2&&selected)for(auto& [id,b]:a->slotsByTarget)if(b.material->id==selected->id)b.material=style;
            mapping::bind(*a,mesh);
            auto entities=session.entities();
            for(auto& e:entities){
                if(e.id==original.id){
                    if(!e.building)e.building.emplace();
                    e.building->appearance=a->slotsByTarget.empty()?nullptr:a;
                }
                else if(action==2&&selected&&replaceShared(e,style)&&locked_.count(e.id))
                    throw std::invalid_argument("Hay una aplicación bloqueada. Creá una variante particular.");
            }
            preview=Scene(session.id(),std::move(entities));view->update();
            note->setText(manual?"UV explícitas por esquina · Restablecé para cambiar la proyección":"Prioridad de aplicación · cara, región, entidad y acabado anterior");
            if(group.size()>1)note->setText(QString("%1 caras · Se unifican material y transformación con la primera cara.").arg(group.size()));
            if(targetId()<0)note->setText(note->text()+QString(" · %1 de %2 caras alcanzadas. Las asignaciones más específicas prevalecen.").arg(visible.size()).arg(mesh.faces.size()));
            mode->setEnabled(!manual);world->setEnabled(!manual);stretch->setEnabled(!manual);axis->setEnabled(!manual);
            buttons->button(QDialogButtonBox::Apply)->setEnabled(action==3||((!visible.empty()||action==2)&&!current.material->name.empty()&&(action!=2||selected)));
        }catch(const std::exception& e){note->setText(e.what());buttons->button(QDialogButtonBox::Apply)->setEnabled(false);}
        buttons->button(QDialogButtonBox::Ok)->setEnabled(buttons->button(QDialogButtonBox::Apply)->isEnabled());
    };
    auto loadMaterial=[&](int i){
        loading=true;
        Surface s;if(resources[i])s=*resources[i];else s.name="Material";
        name->setText(text(s.name));tint->setText(text(s.color));both->setChecked(s.twoSided);unlit->setChecked(s.unlit);
        alpha->setCurrentIndex(s.alpha);opacity->setValue(s.opacity);threshold->setValue(s.threshold);emission->setValue(s.emission);
        Texture t;if(s.texture)t=*s.texture;
        if(t.image)shelf->add(text(t.image->label),QByteArray::fromStdString(t.image->png));else shelf->setCurrentItem(none);
        smooth->setChecked(t.smooth);mip->setChecked(t.mips);wrap->setCurrentIndex(t.wrap);
        strategy->setCurrentIndex(0);loading=false;update();
    };
    int previousTarget=0;
    auto stage=[&]{
        if(!pending)return true;
        if(!buttons->button(QDialogButtonBox::Apply)->isEnabled())return false;
        bool shared=strategy->currentIndex()==2;
        session=preview;original=session.entity(editing);
        auto candidate=original.building->appearance;
        base=candidate?*candidate:Appearance{};
        if(shared){
            sharedChanges=true;
            auto i=materials->currentIndex();
            resources[i]=current.material;
            materials->setItemText(i,text(current.material->name)+" · "+text(current.material->id.substr(0,6)));
        }
        newMaterial=makeId();newImage=makeId();newTexture=makeId();
        pending=false;changedUV=false;refreshFaces();return true;
    };
    auto loadTarget=[&](std::set<int> requested){
        if(!stage()){QSignalBlocker block(target);target->setCurrentIndex(previousTarget);return;}
        previousTarget=target->currentIndex();changedUV=false;
        group=std::move(requested);visible.clear();
        QSignalBlocker faceBlock(faces);faces->clearSelection();
        for(int i:group)if(i>=0)faces->item(i)->setSelected(true);
        if(targetId()>=0)visible=group;
        else for(int i=0;i<faces->count();++i){
            int region=capAt(i)?Caps:Sides;
            if(base.slotsByTarget.count(i))continue;
            if(targetId()==region||(targetId()==Whole&&!base.slotsByTarget.count(region)))visible.insert(i);
        }
        canvas->setEnabled(!visible.empty());
        loading=true;
        auto it=base.slotsByTarget.find(targetId());
        Paint b;
        if(it!=base.slotsByTarget.end())b=it->second;
        else if(targetId()!=Whole&&base.slotsByTarget.count(Whole))b=base.slotsByTarget.at(Whole);
        else b.projection.mode=Mode::Box;
        if(it==base.slotsByTarget.end()&&targetId()>=0){
            auto cap=mesh.faces[targetId()].region!=figures::Region::Side;
            if(auto inherited=base.resolve(targetId(),cap))b=*inherited;
        }
        if(!b.material){
            auto& f=original.building->faces[targetId()==Sides||(targetId()>=0&&!capAt(targetId()))];
            auto m=std::make_shared<Surface>();m->id=makeId();m->color=f.tint;
            m->name=f.label.empty()?"Acabado anterior":f.label;
            if(!f.png.empty()){
                auto image=std::make_shared<Source>();image->id=makeId();image->label=f.label;image->png=f.png;
                auto t=std::make_shared<Texture>();t->id=makeId();t->image=image;m->texture=t;
            }
            b.material=m;b.projection.repeat={f.repeat,f.repeat};b.projection.size={f.scale,f.scale};b.projection.degrees=f.degrees;
        }
        if(group.size()>1){
            auto combined=b.manual.empty()?project(mesh,Projection{},model):b.manual;
            bool edited=false;
            for(int i:group)if(auto prior=base.resolve(i,capAt(i))){
                if(!prior->manual.empty()){combined[i]=prior->manual[i];edited=true;}
                else{
                    Projection raw=prior->projection;raw.size=raw.repeat={1,1};raw.offset=raw.pivot={0,0};
                    raw.degrees=0;raw.mirrorU=raw.mirrorV=false;
                    combined[i]=project({mesh.vertices,{mesh.faces[i]}},raw,model).front();
                }
            }
            if(edited)b.manual=std::move(combined);
        }
        auto& p=b.projection;
        mode->setCurrentIndex(int(p.mode));axis->setCurrentIndex(p.axis);world->setChecked(p.world);stretch->setChecked(p.stretch);
        for(int k=0;k<3;++k)origin[k]->setValue(p.origin[k]);
        for(int k=0;k<2;++k){size[k]->setValue(p.size[k]);repeat[k]->setValue(p.repeat[k]);offset[k]->setValue(p.offset[k]);pivot[k]->setValue(p.pivot[k]);}
        degrees->setValue(p.degrees);mirrorU->setChecked(p.mirrorU);mirrorV->setChecked(p.mirrorV);
        manual=!b.manual.empty();canvas->reset(b.manual);canvas->restrictTo(visible,manual&&targetId()>=0);showFace(targetId());
        QSignalBlocker block(materials);materials->setCurrentIndex(addMaterial(b.material));loadMaterial(materials->currentIndex());
        pending=false;
        preview=session;view->update();
    };
    connect(tint,&QPushButton::clicked,&dlg,[&]{auto c=QColorDialog::getColor(QColor(tint->text()),&dlg);if(c.isValid()){tint->setText(c.name());update();}});
    connect(materials,&QComboBox::currentIndexChanged,&dlg,loadMaterial);
    connect(materials,&QComboBox::activated,&dlg,update);
    connect(target,&QComboBox::currentIndexChanged,&dlg,[&]{loadTarget({targetId()});});
    connect(faces,&QListWidget::itemSelectionChanged,&dlg,[&]{
        std::set<int> ids;
        for(auto item:faces->selectedItems())ids.insert(faces->row(item));
        if(ids.empty()){
            QSignalBlocker sync(faces);for(int i:group)if(i>=0)faces->item(i)->setSelected(true);
            return;
        }
        QSignalBlocker block(target);target->setCurrentIndex(*ids.begin()+3);loadTarget(ids);
        QSignalBlocker sync(faces);faces->clearSelection();
        for(int i:group)if(i>=0)faces->item(i)->setSelected(true);
    });
    view->installEventFilter(highlight);
    highlight->pick=[&](QMouseEvent* event){
        if(event->button()!=Qt::LeftButton||tabs->currentIndex()<2)return false;
        auto p=event->position();auto v=view;auto& g=mesh;int face=-1;
        auto m=v->displayMatrix()*QMatrix4x4(model.data());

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
            
        if(face<0)return false;
        bool add=event->modifiers().testFlag(Qt::ControlModifier);
        if(tabs->currentIndex()==3)faces->setCurrentRow(face,add?QItemSelectionModel::Toggle:QItemSelectionModel::ClearAndSelect);
        else if(visible.count(face))canvas->fromView(face,add);
        else note->setText("Cara fuera del destino. Seleccionala en Caras.");
        return true;
    };
    connect(shelf,&QListWidget::currentRowChanged,&dlg,update);
    connect(name,&QLineEdit::textChanged,&dlg,update);
    for(auto c:{strategy,mode,axis,alpha,wrap})connect(c,&QComboBox::currentIndexChanged,&dlg,update);
    for(auto c:dlg.findChildren<QCheckBox*>())connect(c,&QCheckBox::toggled,&dlg,update);
    for(int i=0;i<2;++i)connect(size[i],&QDoubleSpinBox::valueChanged,&dlg,[&,i](double v){
        if(!loading&&lock->isChecked()){QSignalBlocker b(size[1-i]);size[1-i]->setValue(v);}
    });
    for(auto c:dlg.findChildren<QDoubleSpinBox*>())if(!tabs->widget(2)->isAncestorOf(c)&&c!=density)connect(c,&QDoubleSpinBox::valueChanged,&dlg,update);
    canvas->changed=[&]{manual=true;changedUV=true;update();};
    connect(selection,&QComboBox::currentIndexChanged,&dlg,[&](int m){canvas->mode=m;});
    connect(move,&QPushButton::clicked,&dlg,[&]{
        canvas->change([&](UV q){
            Projection x;x.pivot={.5,.5};x.degrees=angle->value();
            for(int k=0;k<2;++k){q[k]=.5+(q[k]-.5)*scale[k]->value();x.offset[k]=delta[k]->value();}
            return transform(q,x);
        });
    });
    connect(perform,&QPushButton::clicked,&dlg,[&]{
        int op=command->currentIndex();
        if(op==5&&canvas->image.isNull()){note->setText("Elegí una imagen para ajustar a píxeles");return;}
        canvas->change([&](UV q){
            if(op<2)q[op]=1-q[op];
            else if(op<4)q[op-2]=delta[op-2]->value();
            else for(int k=0;k<2;++k){
                double unit=op==4?step->value():1./(k?canvas->image.height():canvas->image.width());
                q[k]=std::round(q[k]/unit)*unit;
            }
            return q;
        });
    });
    connect(reset,&QPushButton::clicked,&dlg,[&]{changedUV=manual;manual=false;update();});
    connect(undo,&QPushButton::clicked,&dlg,[&]{canvas->history(false);});
    connect(redo,&QPushButton::clicked,&dlg,[&]{canvas->history(true);});
    navigation(dlg,layout,stage);
    auto confirm=[&](bool close){
        if(!stage()||!applySession(dlg,note))return;
        if(close){dlg.accept();return;}
        auto restore=canvas->rememberView();
        newMaterial=makeId();newImage=makeId();newTexture=makeId();
        changedUV=false;
        refreshFaces();
        loadTarget(group);
        restore();canvas->checkpoint();
        pending=false;
        note->setText("Cambios aplicados · Podés seguir editando.");
    };
    connect(buttons->button(QDialogButtonBox::Apply),&QPushButton::clicked,&dlg,[&]{confirm(false);});
    connect(buttons,&QDialogButtonBox::accepted,&dlg,[&]{confirm(true);});
    loadTarget({Whole});
    auto tabPrefs=[] {return QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C");};
    int last=tabPrefs().value("studio/lastTab",0).toInt();
    if(last>=0&&last<tabs->count()&&tabs->isTabEnabled(last)&&tabs->widget(last)->isEnabled())tabs->setCurrentIndex(last);
    connect(tabs,&QTabWidget::currentChanged,&dlg,[tabPrefs](int index){tabPrefs().setValue("studio/lastTab",index);});
    auto camera=view->camera();
    QVector3D low,high;bool first=true;
    for(auto p:mesh.vertices){
        auto q=mapped(model,p);QVector3D point(q[0],q[1],q[2]);
        if(first){low=high=point;first=false;}
        for(int k=0;k<3;++k){low[k]=std::min(low[k],point[k]);high[k]=std::max(high[k],point[k]);}
    }
    QMatrix4x4 frame;frame.translate((low+high)/2);frame.scale((high-low).length()*.72f);
    camera.frame(frame);view->restoreCamera(camera);
    dlg.exec();
    };
    do{
        nextObject.clear();
        editObject();
        editing=nextObject;
    }while(!editing.empty());
}
}
