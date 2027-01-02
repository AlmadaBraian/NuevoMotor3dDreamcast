#include "TexturePanel.h"
#include "scene/AppearanceGeometry.h"
#include <QDirIterator>
#include <QImageReader>
#include <QThread>
namespace en {
namespace {
Uuid fresh(){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();}
const char* mime="application/x-en-swatch";
class Swatches:public QListWidget {
    void startDrag(Qt::DropActions)override{
        if(!currentItem())return;
        QDrag drag(this);
        auto data=new QMimeData;
        data->setData(mime,currentItem()->data(Qt::UserRole).toString().toUtf8());
        drag.setMimeData(data);drag.setPixmap(currentItem()->icon().pixmap(64));drag.exec(Qt::CopyAction);
    }
};
QString root(){return QCoreApplication::applicationDirPath()+"/textures";}
}
TexturePanel* TexturePanel::get(QWidget* w){
    return static_cast<TexturePanel*>(w->findChild<QDockWidget*>("texturePanel"));
}
TexturePanel::TexturePanel(QMainWindow* parent,QWidget* v):QDockWidget("Texturas",parent),view(v){
    setObjectName("texturePanel");
    parent->addDockWidget(Qt::RightDockWidgetArea,this);hide();
    auto page=new QWidget;setWidget(page);
    page->setMaximumWidth(340);page->setMinimumWidth(244);
    auto layout=new QVBoxLayout(page);
    query=new QLineEdit;query->setPlaceholderText("Buscar por nombre…");query->setObjectName("textureSearch");
    layout->addWidget(query);
    folders=new QComboBox;folders->addItem("Todas las carpetas");folders->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    layout->addWidget(folders);
    auto row=new QHBoxLayout;layout->addLayout(row);
    filter=new QComboBox;filter->addItems({"Todas","Favoritas","Recientes","Problemas"});row->addWidget(filter);
    slider=new QSlider(Qt::Horizontal);slider->setRange(40,144);row->addWidget(slider);
    list=new Swatches;list->setObjectName("textureIndex");list->setViewMode(QListView::IconMode);
    list->setResizeMode(QListView::Adjust);list->setMovement(QListView::Static);
    list->setDragEnabled(true);list->setSpacing(3);list->setUniformItemSizes(true);
    layout->addWidget(list,1);
    connect(slider,&QSlider::valueChanged,this,[this](int n){
        list->setIconSize({n,n});list->setGridSize({n+26,n+32});settings.setValue("size",n);
    });
    slider->setValue(settings.value("size",64).toInt());
    preview=new QLabel("Elegí una textura");preview->setAlignment(Qt::AlignCenter);
    preview->setFixedHeight(122);layout->addWidget(preview);
    info=new QLabel;info->setWordWrap(true);layout->addWidget(info);
    auto button=[&](QString title,auto fn){
        auto b=new QToolButton;b->setText(title);b->setToolTip(title);
        b->setStyleSheet("QToolButton{padding:5px 3px;background:#293c51;color:#f1f6ff;border-radius:3px;}QToolButton:hover{background:#3e5977;}QToolButton:checked{background:#0a746d;}");
        b->setMinimumWidth(b->fontMetrics().horizontalAdvance(title)+12);
        b->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);
        row->addWidget(b);
        connect(b,&QToolButton::clicked,this,fn);return b;
    };
    row=new QHBoxLayout;layout->addLayout(row);
    button("★",[this]{
        if(current.isEmpty())return;
        if(!favorites.removeAll(current))favorites<<current;
        settings.setValue("favorites",favorites);search();
    })->setToolTip("Añadir o quitar favorita");
    button("Aplicar",[this]{if(apply)apply();});
    button("Quitar",[this]{collect({});})->setToolTip("Desactivar la textura para los próximos dibujos");
    row=new QHBoxLayout;layout->addLayout(row);
    brush=button("Pintar",[this]{picker->setChecked(false);});brush->setCheckable(true);
    picker=button("Gotero",[this]{brush->setChecked(false);});picker->setCheckable(true);
    row=new QHBoxLayout;layout->addLayout(row);
    button("Actualizar",[this]{refresh();});
    button("Abrir",[this]{
        if(!QDir(root()).exists()&&QMessageBox::question(this,"Texturas","¿Crear la carpeta textures junto al editor?")==QMessageBox::Yes)
            QDir().mkpath(root());
        if(QDir(root()).exists())QDesktopServices::openUrl(QUrl::fromLocalFile(root()));
        else info->setText("Carpeta no disponible. Podés añadir otra.");
    });
    row=new QHBoxLayout;layout->addLayout(row);
    button("+ Carpeta",[this]{
        auto path=QFileDialog::getExistingDirectory(this,"Carpeta adicional");
        if(path.isEmpty()||roots.contains(path))return;
        roots<<path;settings.setValue("roots",roots);refresh();
    });
    button("− Carpeta",[this]{
        if(roots.empty())return;
        auto path=QInputDialog::getItem(this,"Quitar del índice","Carpeta",roots,0,false);
        if(roots.removeAll(path)){settings.setValue("roots",roots);refresh();}
    });
    favorites=settings.value("favorites").toStringList();
    recent=settings.value("recent").toStringList();
    connect(query,&QLineEdit::textChanged,this,[this]{search();});
    for(auto box:{folders,filter})connect(box,&QComboBox::currentIndexChanged,this,[this]{search();});
    connect(list,&QListWidget::itemClicked,this,[this](auto i){activate(i->data(Qt::UserRole).toString());});
    connect(list,&QListWidget::itemDoubleClicked,this,[this](auto item){
        if(!activate(item->data(Qt::UserRole).toString()))return;
        QDialog dialog(this);dialog.setWindowTitle(item->text());
        auto layout=new QVBoxLayout(&dialog);
        auto enlarged=new QLabel;
        QPixmap pix;
        pix.loadFromData(QByteArray::fromBase64(QByteArray::fromStdString(active.material->texture->image->png)));
        enlarged->setPixmap(pix.scaled(600,480,Qt::KeepAspectRatio,Qt::SmoothTransformation));
        layout->addWidget(enlarged);
        layout->addWidget(new QLabel(item->toolTip().section('\n',-1)));
        dialog.exec();
    });
    view->installEventFilter(this);
    connect(this,&QDockWidget::visibilityChanged,this,[this](bool visible){
        if(visible){refresh();if(monitor)watch.start(5000);}
        else{watch.stop();brush->setChecked(false);picker->setChecked(false);}
    });
    connect(&watch,&QTimer::timeout,this,[this]{refresh();});
    reloadPreferences(true);
}
void TexturePanel::reloadPreferences(bool startup){
    settings.sync();
    roots=settings.value("roots",QStringList{"./textures"}).toStringList();
    recursive=settings.value("recursive",true).toBool();
    automatic=settings.value("automatic",true).toBool();
    monitor=settings.value("monitor",true).toBool();
    slider->setValue(settings.value("size",64).toInt());
    watch.stop();
    if(isVisible()&&monitor)watch.start(5000);
    if(!startup||automatic)QTimer::singleShot(0,this,[this]{refresh();});
}
bool TexturePanel::matches(const QString& path,QString needle,QString folder,int mode)const{
    auto item=index.value(path);
    if(!item||!item->text().contains(needle,Qt::CaseInsensitive))return false;
    if(!folder.isEmpty()&&!path.startsWith(folder+"/"))return false;
    return mode==0||(mode==1&&favorites.contains(path))||(mode==2&&recent.contains(path))||
        (mode==3&&item->data(Qt::UserRole+1).toBool());
}
void TexturePanel::search(){
    for(auto it=index.begin();it!=index.end();++it){
        auto path=it.key();auto item=it.value();
        bool ok=matches(path,query->text(),folders->currentData().toString(),filter->currentIndex());
        item->setForeground(favorites.contains(path)?QColor("#ffc05e"):list->palette().text());
        item->setHidden(!ok);
    }
}
void TexturePanel::refresh(){
    if(busy){pending=true;return;}
    busy=true;
    QStringList paths;
    for(auto path:roots){
        path=QDir::fromNativeSeparators(path.trimmed());
        if(path.isEmpty())continue;
        path=QDir::cleanPath(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(path));
        if(!paths.contains(path,Qt::CaseInsensitive))paths<<path;
    }
    paths.append(imports);
    const bool deep=recursive;
    auto old=stamps;
    struct Entry{QString path,stamp;QImage thumb;QString detail;};
    auto worker=QThread::create([this,paths,old,deep]{
        QStringList unavailable;
        QSet<QString> seen;
        QHash<QString,QString> found;
        QList<Entry> batch;
        auto deliver=[&]{
            QMetaObject::invokeMethod(this,[this,batch]{
                for(auto& e:batch){
                    auto& item=index[e.path];
                    if(!item)item=new QListWidgetItem(list);
                    item->setText(QFileInfo(e.path).fileName());
                    item->setData(Qt::UserRole,e.path);
                    item->setData(Qt::UserRole+1,e.thumb.isNull());
                    item->setToolTip(e.path+"\n"+e.detail);
                    item->setIcon(e.thumb.isNull()?style()->standardIcon(QStyle::SP_MessageBoxWarning):QIcon(QPixmap::fromImage(e.thumb)));
                }
            },Qt::QueuedConnection);
            batch.clear();
        };
        auto inspect=[&](const QFileInfo& file){
                auto p=file.absoluteFilePath();
                auto identity=file.canonicalFilePath();
                if(identity.isEmpty())identity=p;
                identity=identity.toCaseFolded();
                if(seen.contains(identity))return;
                seen.insert(identity);
                auto stamp=QString::number(file.lastModified().toMSecsSinceEpoch())+"/"+QString::number(file.size());
                found.insert(p,stamp);
                if(old.value(p)==stamp)return;
                QImageReader r(p);
                auto size=r.size();auto fmt=r.format().toLower();
                Entry e{p,stamp,{},"Formato incompatible, imagen dañada o superior a 2048 px"};
                if((fmt=="png"||fmt=="jpeg"||fmt=="bmp")&&size.isValid()&&size.width()<=2048&&size.height()<=2048){
                    r.setScaledSize(size.scaled(144,144,Qt::KeepAspectRatio));
                    e.thumb=r.read();
                    if(!e.thumb.isNull())e.detail=QString("%1 × %2 · %3").arg(size.width()).arg(size.height()).arg(QString::fromLatin1(fmt));
                }
                batch<<e;
                if(batch.size()==24)deliver();
        };
        for(auto path:paths){
            if(QThread::currentThread()->isInterruptionRequested())return;
            QFileInfo file(path);
            if(file.isFile()){inspect(file);continue;}
            if(!QDir(path).isReadable()){unavailable<<path;continue;}
            QDirIterator files(path,QDir::Files|QDir::NoSymLinks,deep?QDirIterator::Subdirectories:QDirIterator::NoIteratorFlags);
            while(files.hasNext()){
                if(QThread::currentThread()->isInterruptionRequested())return;
                files.next();inspect(files.fileInfo());
            }
        }
        if(!batch.empty())deliver();
        QMetaObject::invokeMethod(this,[this,found,paths,unavailable]{
            busy=false;
            if(pending){pending=false;QTimer::singleShot(0,this,[this]{refresh();});}
            auto missing=unavailable.join("\n");
            if(stamps==found&&folders->count()>1&&info->toolTip()==missing)return;
            info->setToolTip(missing);
            stamps=found;
            for(auto p:index.keys())if(!found.contains(p))delete index.take(p);
            QSignalBlocker block(folders);
            auto selected=folders->currentData();
            folders->clear();folders->addItem("Todas las carpetas");errors=0;
            QMap<QString,QString> dirs;
            for(auto it=index.begin();it!=index.end();++it){
                errors+=it.value()->data(Qt::UserRole+1).toBool();
                for(auto base:paths)if(it.key().startsWith(base+"/")){
                    auto dir=QFileInfo(it.key()).absolutePath();
                    while(dir.startsWith(base+"/")){
                        dirs[dir]=QFileInfo(base).fileName()+"/"+QDir(base).relativeFilePath(dir);
                        dir=QFileInfo(dir).absolutePath();
                    }
                    dirs[base]=QFileInfo(base).fileName();break;
                }
            }
            for(auto it=dirs.begin();it!=dirs.end();++it)folders->addItem(it.value(),it.key());
            folders->setCurrentIndex(std::max(0,folders->findData(selected)));
            list->sortItems();search();
            info->setText(QString("%1 disponibles · %2 problemas").arg(index.size()-errors).arg(errors)+
                (unavailable.empty()?QString():QString(" · %1 carpetas sin acceso").arg(unavailable.size())));
        },Qt::QueuedConnection);
    });
    worker->setParent(this);
    connect(worker,&QThread::finished,worker,&QObject::deleteLater);
    worker->start();
}
Paint TexturePanel::readPaint(QString path){
    if(!index.contains(path)||index[path]->data(Qt::UserRole+1).toBool()){
        info->setText("Textura no disponible o dañada");return {};
    }
    QImageReader reader(path);auto size=reader.size();
    auto format=reader.format().toLower();
    if((format!="png"&&format!="jpeg"&&format!="bmp")||!size.isValid()||size.width()>2048||size.height()>2048){
        info->setText("Archivo no disponible o incompatible. Actualizá la biblioteca.");return {};
    }
    auto im=reader.read();
    QByteArray bytes;QBuffer b(&bytes);b.open(QIODevice::WriteOnly);
    if(im.isNull()||!im.save(&b,"PNG")){info->setText("No se pudo leer la imagen");return {};}
    if(current==path&&active.material&&active.material->texture&&active.material->texture->image->png==bytes.toBase64().toStdString())return active;
    auto source=std::make_shared<mapping::Source>();
    source->id=fresh();source->label=QFileInfo(path).fileName().toStdString();source->png=bytes.toBase64().toStdString();
    auto texture=std::make_shared<mapping::Texture>();texture->id=fresh();texture->image=source;
    auto mat=std::make_shared<mapping::Surface>();mat->id=fresh();mat->name=source->label;mat->texture=texture;
    Paint p;p.material=mat;p.projection.mode=mapping::Mode::Box;
    if(auto saved=reused[path].lock();saved&&saved->texture&&saved->texture->image->png==source->png)p.material=saved;
    reused[path]=p.material;
    return p;
}
bool TexturePanel::activate(QString path){
    auto p=readPaint(path);
    if(!p.material)return false;
    collect(p);current=path;
    recent.removeAll(path);recent.prepend(path);while(recent.size()>30)recent.removeLast();
    settings.setValue("recent",recent);
    info->setText(index[path]->toolTip().section('\n',-1)+" · "+QFileInfo(path).fileName());
    return true;
}
void TexturePanel::includeFiles(const QStringList& files){
    for(auto& path:files){
        auto absolute=QFileInfo(path).absoluteFilePath();
        if(!imports.contains(absolute,Qt::CaseInsensitive))imports<<absolute;
    }
    if(!files.empty())refresh();
}
namespace {
class StudioTextures final:public QSortFilterProxyModel{
public:
    using QSortFilterProxyModel::QSortFilterProxyModel;
    std::function<bool(QString)> visible;
    bool filterAcceptsRow(int row,const QModelIndex& parent)const override{
        return visible(sourceModel()->index(row,0,parent).data(Qt::UserRole).toString());
    }
};
}
QWidget* TexturePanel::browser(QWidget* parent,std::function<void(Paint)> assign){
    auto area=new QWidget(parent);area->setMinimumWidth(180);
    auto column=new QVBoxLayout(area);column->setContentsMargins(0,0,0,0);
    auto search=new QLineEdit;search->setPlaceholderText("Buscar textura…");column->addWidget(search);
    auto folder=new QComboBox;folder->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    folder->setModel(folders->model());folder->setCurrentIndex(folders->currentIndex());column->addWidget(folder);
    auto bar=new QHBoxLayout;column->addLayout(bar);
    auto type=new QComboBox;type->setModel(filter->model());type->setCurrentIndex(filter->currentIndex());bar->addWidget(type,1);
    auto refreshButton=new QToolButton;refreshButton->setText("Actualizar");bar->addWidget(refreshButton);
    connect(refreshButton,&QToolButton::clicked,this,&TexturePanel::updateIndex);
    auto proxy=new StudioTextures(area);
    proxy->visible=[=](QString path){return matches(path,search->text(),folder->currentData().toString(),type->currentIndex());};
    proxy->setFilterRole(Qt::UserRole);proxy->setSourceModel(list->model());
    auto grid=new QListView;grid->setObjectName("studioTextures");column->addWidget(grid,1);
    grid->setModel(proxy);grid->setViewMode(QListView::IconMode);grid->setMovement(QListView::Static);
    grid->setResizeMode(QListView::Adjust);grid->setIconSize(list->iconSize());
    grid->setGridSize({std::max(92,list->iconSize().width()+20),list->iconSize().height()+32});
    connect(search,&QLineEdit::textChanged,proxy,&QSortFilterProxyModel::invalidate);
    for(auto combo:{type,folder})connect(combo,&QComboBox::currentIndexChanged,proxy,&QSortFilterProxyModel::invalidate);
    connect(grid,&QListView::clicked,area,[=](const QModelIndex& entry){
        auto paint=readPaint(entry.data(Qt::UserRole).toString());
        if(paint.material)assign(paint);
        else QToolTip::showText(QCursor::pos(),"Imagen incompatible o no disponible",grid);
    });
    auto tick=new QTimer(area);
    connect(tick,&QTimer::timeout,this,[this]{if(monitor&&!isVisible())refresh();});
    tick->start(5000);refresh();
    return area;
}
Paint TexturePanel::choose(QWidget* owner){
    QDialog dialog(owner);dialog.setObjectName("textureChooser");
    dialog.setWindowTitle("Biblioteca de texturas · Elegir para esta aplicación");
    dialog.resize(700,520);
    auto layout=new QVBoxLayout(&dialog);
    auto search=new QLineEdit;search->setPlaceholderText("Buscar por nombre o carpeta…");layout->addWidget(search);
    QSortFilterProxyModel proxy;
    proxy.setSourceModel(list->model());proxy.setFilterRole(Qt::UserRole);proxy.setFilterCaseSensitivity(Qt::CaseInsensitive);
    auto grid=new QListView;grid->setObjectName("libraryGrid");grid->setModel(&proxy);
    grid->setViewMode(QListView::IconMode);grid->setMovement(QListView::Static);
    grid->setResizeMode(QListView::Adjust);grid->setIconSize(list->iconSize());
    grid->setGridSize({std::max(130,list->iconSize().width()+14),list->iconSize().height()+36});
    layout->addWidget(grid);
    connect(search,&QLineEdit::textChanged,&proxy,&QSortFilterProxyModel::setFilterFixedString);
    auto note=new QLabel("La elección no cambia la textura activa de dibujo.");layout->addWidget(note);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Elegir");
    buttons->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    layout->addWidget(buttons);
    auto reload=buttons->addButton("Actualizar",QDialogButtonBox::ActionRole);
    connect(reload,&QPushButton::clicked,this,&TexturePanel::updateIndex);
    auto add=buttons->addButton("Importar…",QDialogButtonBox::ActionRole);
    connect(add,&QPushButton::clicked,&dialog,[&]{
        includeFiles(QFileDialog::getOpenFileNames(&dialog,"Texturas",{},"Imágenes (*.png *.jpg *.jpeg *.bmp)"));
    });
    Paint result;
    auto confirm=[&]{
        result=readPaint(grid->currentIndex().data(Qt::UserRole).toString());
        if(result.material)dialog.accept();
        else note->setText("Seleccioná una imagen disponible y compatible.");
    };
    connect(grid,&QListView::doubleClicked,&dialog,confirm);
    connect(buttons,&QDialogButtonBox::accepted,&dialog,confirm);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    QTimer timer;
    connect(&timer,&QTimer::timeout,this,&TexturePanel::updateIndex);
    if(monitor)timer.start(5000);
    refresh();
    dialog.exec();
    return result;
}
void TexturePanel::collect(Paint p){
    if(active.material&&p.material&&active.material->id==p.material->id&&active.material!=p.material)
        for(auto& [path,weak]:reused)if(weak.lock()==active.material)weak=p.material;
    active=std::move(p);current.clear();preview->clear();
    if(!active.material){preview->setText("Sin textura activa");return;}
    if(active.material->texture){
        auto bytes=QByteArray::fromBase64(QByteArray::fromStdString(active.material->texture->image->png));
        preview->setPixmap(QPixmap::fromImage(QImage::fromData(bytes)).scaled(220,120,Qt::KeepAspectRatio));
    }
    info->setText(QString::fromStdString(active.material->name));
}
void TexturePanel::seed(Entity& e)const{
    if(!active.material||!e.building)return;
    auto a=std::make_shared<mapping::Appearance>();a->slotsByTarget[mapping::Whole]=active;
    a->slotsByTarget[mapping::Whole].manual.clear();e.building->appearance=a;
}
bool TexturePanel::eventFilter(QObject* obj,QEvent* ev){
    if(obj!=view||!paint)return false;
    if(ev->type()==QEvent::DragEnter||ev->type()==QEvent::DragMove||ev->type()==QEvent::Drop){
        auto d=static_cast<QDropEvent*>(ev);
        QString path;
        if(d->source()==list&&d->mimeData()->hasFormat(mime))
            path=QString::fromUtf8(d->mimeData()->data(mime));
        else if(d->mimeData()->urls().size()==1)path=d->mimeData()->urls().first().toLocalFile();
        if(!index.contains(path)||index[path]->data(Qt::UserRole+1).toBool())return false;
        if(ev->type()==QEvent::Drop&&activate(path))paint(d->position(),false);
        d->setDropAction(Qt::CopyAction);d->accept();return true;
    }
    if(ev->type()==QEvent::MouseButtonPress&&(brush->isChecked()||picker->isChecked())){
        auto m=static_cast<QMouseEvent*>(ev);
        if(m->button()==Qt::LeftButton){paint(m->position(),picker->isChecked());picker->setChecked(false);return true;}
    }
    return false;
}
}
