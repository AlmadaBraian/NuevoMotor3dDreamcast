#include "Preferences.h"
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

void MainWindow::constructionTools(){
    auto menu=menuBar()->addMenu("Construcción");
    using B=Viewport::Brush;
    auto tool=[&](QString label,B mode){
        menu->addAction(label,this,[this,mode]{
            viewport_->setBrush(mode);
            viewport_->setFocus();
            statusBar()->showMessage("Marcá dos puntos · Esc para cancelar");
        });
    };
    tool("Piso rectangular",B::Slab);
    tool("Pared recta",B::Wall);
    menu->addAction(findChild<QAction*>("editExistingRamp"));
    menu->addSeparator();
    menu->addAction("Editar pieza y materiales…",this,[this]{
        if(selection_.size()!=1||!editable()||!scene_.entity(selected_).building){
            statusBar()->showMessage("Seleccioná un piso o una pared sin bloqueo");return;
        }
        constructionDialog(scene_.entity(selected_),false);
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
    auto browse=new QPushButton("Importar…");
    auto row=new QHBoxLayout;
    row->addWidget(image);row->addWidget(browse);
    form->addRow("Biblioteca",row);
    auto color=new QPushButton;
    form->addRow("Tinte",color);
    auto repeat=number("Repeticiones",1);
    repeat->setObjectName("pieceRepeat");
    auto scale=number("Escala",1);
    auto rotation=number("Orientación (°)",0,-360,360);
    rotation->setSingleStep(15);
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
        auto& m=piece.faces[side->currentIndex()==2];
        image->setCurrentIndex(add(QString::fromStdString(m.label),m.png));
        color->setText(QString::fromStdString(m.tint));
        repeat->setValue(m.repeat);scale->setValue(m.scale);rotation->setValue(m.degrees);
        loading=false;
        updatePreview();
    };
    auto paint=[&]{
        if(loading)return;
        for(int i=0;i<2;++i)if(!side->currentIndex()||side->currentIndex()==i+1)
            piece.faces[i]={color->text().toStdString(),image->currentText().toStdString(),
                images.at(image->currentIndex()),repeat->value(),scale->value(),rotation->value()};
        updatePreview();
    };
    connect(side,&QComboBox::currentIndexChanged,&d,load);
    connect(image,&QComboBox::activated,&d,paint);
    connect(image,&QComboBox::currentIndexChanged,&d,paint);
    connect(color,&QPushButton::clicked,&d,[&]{
        auto c=QColorDialog::getColor(QColor(color->text()),&d,"Tinte");
        if(c.isValid()){color->setText(c.name());paint();}
    });
    connect(browse,&QPushButton::clicked,&d,[&]{
        auto path=QFileDialog::getOpenFileName(&d,"Importar textura",{},"Imágenes (*.png *.jpg *.jpeg *.bmp)");
        if(path.isEmpty())return;
        QImageReader reader(path);
        if(!reader.size().isValid()||reader.size().width()>2048||reader.size().height()>2048){
            QMessageBox::warning(&d,"Textura","Elegí una imagen válida de hasta 2048 × 2048.");return;
        }
        auto png=encode(reader.read());
        if(png.empty()){QMessageBox::warning(&d,"Textura","Imagen ilegible");return;}
        image->setCurrentIndex(add(QFileInfo(path).fileName(),png));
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
