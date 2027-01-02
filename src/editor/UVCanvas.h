#pragma once
#include "scene/Mapping.h"
#include <QtWidgets>
#include <functional>
#include <set>

namespace en {
class UVCanvas final : public QWidget {
    using Key=std::pair<int,int>;
    using UV=mapping::UV;
    using Chart=mapping::Chart;
    std::vector<Chart> past,future;
    std::set<Key> picked;
    QPointF press,pan;
    bool panning=false,customView=false;
    Chart initial;
    std::set<int> allowed;
    bool dragging=false;
    QRectF frame;
    int focusFace=-1;
    QPointF pixel(UV p)const{
        return frame.topLeft()+QPointF(p[0]*frame.width(),p[1]*frame.height());
    }
    void fit(bool selection=false){
        bool subset=selection&&!picked.empty();
        UV lo{subset?1e20:-.1,subset?1e20:-.1},hi{subset?-1e20:1.1,subset?-1e20:1.1};
        for(int i=0;i<int(chart.size());++i){
            if(!allowed.empty()&&!allowed.count(i))continue;
            for(int j=0;j<int(chart[i].size());++j){
                if(subset&&!picked.count({i,j}))continue;
                for(int k=0;k<2;++k){
                    auto v=chart[i][j][k];lo[k]=std::min(lo[k],v-.08);hi[k]=std::max(hi[k],v+.08);
                }
            }
        }
        double size=std::min(width()/(hi[0]-lo[0]),height()/(hi[1]-lo[1]));
        frame={QPointF((width()-(lo[0]+hi[0])*size)/2,(height()-(lo[1]+hi[1])*size)/2),QSizeF(size,size)};
    }
    void paintEvent(QPaintEvent*)override{
        if(!dragging&&!customView)fit();
        QPainter p(this);
        p.fillRect(rect(),QColor("#152030"));
        if(frame.width()>=32){
            auto first=(QPointF()-frame.topLeft())/frame.width();
            for(int x=int(std::floor(first.x()));x<=first.x()+width()/frame.width();++x)
                for(int y=int(std::floor(first.y()));y<=first.y()+height()/frame.height();++y){
                    auto tile=frame.translated(x*frame.width(),y*frame.width());
                    p.setOpacity(x||y?.35:1.);
                    if(!image.isNull())p.drawImage(tile,image);
                    p.setOpacity(1);p.setPen(QColor("#a3abb9"));p.drawRect(tile);
                    if(frame.width()>85)p.drawText(tile.adjusted(4,2,-4,-2),Qt::AlignTop,QString("%1, %2").arg(x).arg(y));
                }
        }else if(!image.isNull())p.drawImage(frame,image);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QColor(170,190,215,90));
        for(int i=0;i<=8;++i){
            double r=i/8.;
            p.drawLine(pixel({r,0}),pixel({r,1}));
            p.drawLine(pixel({0,r}),pixel({1,r}));
        }
        for(int i=0;i<int(chart.size());++i){
            QPolygonF poly;
            for(auto v:chart[i])poly<<pixel(v);
            if(!allowed.empty()&&!allowed.count(i))continue;
            auto hit=picked.lower_bound({i,0});
            bool active=hit!=picked.end()&&hit->first==i;
            p.setBrush(active?QColor(255,189,64,65):Qt::transparent);
            p.setPen(QPen(i==focusFace?QColor("#ffbe53"):QColor("#5fe0ff"),1.6));
            p.drawPolygon(poly);
            p.setPen(QPen(QColor("#ffb83e"),3));
            for(int j=0;j<poly.size();++j)if(picked.count({i,j})&&picked.count({i,(j+1)%poly.size()}))
                p.drawLine(poly[j],poly[(j+1)%poly.size()]);
            p.setPen(QPen(QColor("#122439"),1));
            for(int j=0;j<poly.size();++j){
                p.setBrush(picked.count({i,j})?QColor("#ff9b22"):QColor("#ffffff"));
                p.drawEllipse(poly[j],3.6,3.6);
            }
        }
        p.setPen(Qt::white);
        p.drawText(8,18,QString("%1 esquinas · Ctrl para sumar · Arrastrar para mover").arg(picked.size()));
        if(!picked.empty()){
            auto [i,j]=*picked.begin();
            auto q=chart[i][j];
            p.fillRect(0,height()-26,width(),26,QColor(12,23,39,225));
            p.drawText(8,height()-8,QString("Cara %1 · Esquina %2     U %3     V %4").arg(i+1).arg(j+1).arg(q[0],0,'f',4).arg(q[1],0,'f',4));
        }
    }
    void wheelEvent(QWheelEvent* e)override{
        auto at=e->position();
        auto size=std::clamp(frame.width()*std::pow(1.2,e->angleDelta().y()/120.),.000001,50000.);
        if(frame.width()<=0)return;
        frame=QRectF(at+(frame.topLeft()-at)*(size/frame.width()),QSizeF(size,size));
        customView=true;update();e->accept();
    }
    void mouseMoveEvent(QMouseEvent* e)override{
        if(panning){frame.translate(e->position()-pan);pan=e->position();customView=true;update();return;}
        if(dragging){
            auto d=(e->position()-press)/frame.width();
            chart=initial;
            for(auto [i,j]:picked){chart[i][j][0]+=d.x();chart[i][j][1]+=d.y();}
            update();if(changed)changed();return;
        }
        if(frame.width()<=0)return;
        auto q=(e->position()-frame.topLeft())/frame.width();
        setToolTip(QString("U %1   V %2").arg(q.x(),0,'f',4).arg(q.y(),0,'f',4));
    }
    void mousePressEvent(QMouseEvent* e)override{
        if(e->button()==Qt::MiddleButton||e->button()==Qt::RightButton){panning=true;pan=e->position();return;}
        if(e->button()!=Qt::LeftButton)return;
        press=e->position();
        double best=13;
        Key key{-1,-1};
        for(int i=0;i<int(chart.size());++i){
            if(!allowed.empty()&&!allowed.count(i))continue;
            auto& row=chart[i];
            for(int j=0;j<int(row.size());++j){
                if(mode>=2)break;
                auto a=pixel(row[j]),b=pixel(row[(j+1)%row.size()]);
                if(mode==1){
                    auto d=b-a;
                    double length=QPointF::dotProduct(d,d);
                    if(length>0)a+=d*std::clamp(QPointF::dotProduct(press-a,d)/length,0.,1.);
                }
                auto distance=QLineF(a,press).length();
                if(distance<best){best=distance;key={i,j};}
            }
            if(mode>=2){
                QPolygonF poly;for(auto q:row)poly<<pixel(q);
                if(poly.containsPoint(press,Qt::OddEvenFill)){key={i,0};break;}
            }
        }
        const bool add=e->modifiers().testFlag(Qt::ControlModifier);
        if(!add)picked.clear();
        if(key.first>=0){
            if(mode>=2){
                auto old=picked;picked.clear();selectFace(key.first,mode==3);
                bool remove=add&&std::includes(old.begin(),old.end(),picked.begin(),picked.end());
                if(remove)for(auto corner:picked)old.erase(corner);
                else old.insert(picked.begin(),picked.end());
                picked=std::move(old);
            }
            else{
                Key next{key.first,int((key.second+1)%chart[key.first].size())};
                if(add&&picked.count(key)&&(mode!=1||picked.count(next))){
                    picked.erase(key);if(mode==1)picked.erase(next);
                }else{picked.insert(key);if(mode==1)picked.insert(next);}
            }
            initial=chart;dragging=!picked.empty();customView=true;
            if(onFace)onFace(key.first);
        }else if(onFace)onFace(-1);
        update();
    }
    void mouseReleaseEvent(QMouseEvent* e)override{
        if(panning){panning=false;return;}
        if(!dragging)return;
        dragging=false;chart=std::move(initial);
        auto delta=(e->position()-press)/frame.width();
        if(delta.manhattanLength()==0){update();return;}
        change([&](UV q){return UV{q[0]+delta.x(),q[1]+delta.y()};});
    }
public:
    QImage image;
    Chart chart;
    std::vector<std::vector<size_t>> loops;
    int mode=0;
    std::function<void(int)> onFace;
    std::function<void()> changed;
    explicit UVCanvas(QWidget* parent):QWidget(parent){
        setMouseTracking(true);setMinimumSize(340,320);setObjectName("uvCanvas");
    }
    void checkpoint(){past.clear();future.clear();}
    auto rememberView(){
        return [this,saved=frame,custom=customView,selection=picked,face=focusFace]{
            frame=saved;customView=custom;picked.clear();focusFace=face;
            for(auto key:selection)if(allowed.empty()||allowed.count(key.first))picked.insert(key);
            if(onFace)onFace(face);
            update();
        };
    }
    const auto& selected()const{return picked;}
    void fromView(int face,bool add){
        if(!allowed.empty()&&!allowed.count(face))return;
        if(!add)picked.clear();
        selectFace(face,mode==3);focusFace=face;
        if(onFace)onFace(face);
        update();
    }
    void selectAll(){
        picked.clear();
        for(int i=0;i<int(chart.size());++i)if(allowed.empty()||allowed.count(i))
            for(int j=0;j<int(chart[i].size());++j)picked.emplace(i,j);
        if(onFace)onFace(-1);
        update();
    }
    void frameMap(bool selectedOnly){customView=selectedOnly;fit(selectedOnly);update();}
    void restrictTo(std::set<int> ids,bool select=true){
        allowed=std::move(ids);picked.clear();focusFace=-1;
        if(select&&!allowed.empty())selectAll();
        update();
    }
    void reset(Chart c){customView=false;allowed.clear();chart=std::move(c);past.clear();future.clear();picked.clear();focusFace=-1;update();}
    void focus(int i){allowed.clear();focusFace=i;picked.clear();if(i>=0){allowed.insert(i);selectFace(i,false);}update();}
    void selectFace(int i,bool island){
        using Edge=std::tuple<size_t,size_t,UV,UV>;
        std::multimap<Edge,int> edges;
        if(island)for(int f=0;f<int(chart.size());++f){
            if(!allowed.empty()&&!allowed.count(f))continue;
            for(size_t k=0;k<chart[f].size();++k){
                auto next=(k+1)%chart[f].size();
                edges.emplace(Edge{loops.at(f).at(k),loops[f][next],chart[f][k],chart[f][next]},f);
            }
        }
        std::set<int> pending{i},visited;
        while(!pending.empty()){
            int a=*pending.begin();pending.erase(a);
            if(!visited.insert(a).second)continue;
            auto& row=chart.at(a);
            for(size_t j=0;j<row.size();++j){
                picked.emplace(a,j);
                if(!island)continue;
                auto next=(j+1)%row.size();
                auto adjacent=edges.equal_range(Edge{loops[a][next],loops[a][j],row[next],row[j]});
                for(auto edge=adjacent.first;edge!=adjacent.second;++edge)
                    if(!visited.count(edge->second))pending.insert(edge->second);
            }
        }
        update();
    }
    void history(bool redo){
        auto& src=redo?future:past;
        if(src.empty())return;
        (redo?past:future).push_back(chart);
        chart=std::move(src.back());src.pop_back();
        update();if(changed)changed();
    }
    void change(std::function<UV(UV)> fn){
        if(picked.empty()){if(emptySelection)emptySelection();return;}
        auto next=chart;
        for(int i=0;i<int(next.size());++i)for(int j=0;j<int(next[i].size());++j)
            if(picked.count({i,j})){
                auto value=fn(next[i][j]);
                if(!std::isfinite(value[0])||!std::isfinite(value[1])||std::abs(value[0])>1e7||std::abs(value[1])>1e7){
                    QMessageBox::warning(this,"UV","Coordenadas fuera de rango. Se conserva la edición anterior.");return;
                }
                next[i][j]=value;
            }
        replace(std::move(next));
    }
    std::function<void()> emptySelection;
    void replace(Chart next){
        if(next==chart)return;
        if(past.size()>=32)past.erase(past.begin());
        past.push_back(chart);future.clear();chart=std::move(next);
        update();if(changed)changed();
    }
};

class ImageShelf final : public QListWidget {
    void dragEnterEvent(QDragEnterEvent* e)override{if(e->mimeData()->hasUrls())e->acceptProposedAction();}
    void dragMoveEvent(QDragMoveEvent* e)override{if(e->mimeData()->hasUrls())e->acceptProposedAction();}
    void dropEvent(QDropEvent* e)override{
        QStringList files;
        for(auto& url:e->mimeData()->urls())if(url.isLocalFile())files<<url.toLocalFile();
        importPaths(files);e->acceptProposedAction();
    }
public:
    explicit ImageShelf(QWidget* parent):QListWidget(parent){
        setObjectName("textureShelf");setIconSize({54,54});setAcceptDrops(true);
        setDragDropMode(QAbstractItemView::DropOnly);
    }
    void add(QString label,QByteArray png,QString source={}){
        if(png.isEmpty())return;
        for(int i=0;i<count();++i)
            if(item(i)->data(Qt::UserRole).toByteArray()==png&&item(i)->data(Qt::UserRole+1)==label){
                setCurrentRow(i);return;
            }
        auto image=QImage::fromData(QByteArray::fromBase64(png),"PNG");
        if(image.isNull())return;
        auto caption=QString("%1\n%2 × %3 · PNG · %4 KiB RGBA").arg(label).arg(image.width()).arg(image.height()).arg(image.sizeInBytes()/1024);
        auto entry=new QListWidgetItem(QIcon(QPixmap::fromImage(image.scaled(96,96,Qt::KeepAspectRatio))),caption,this);
        entry->setData(Qt::UserRole,png);entry->setData(Qt::UserRole+1,label);
        entry->setToolTip(source+"\n"+caption+"\nDreamcast sin verificar");
        setCurrentItem(entry);
    }
    std::function<void(QStringList)> importedPaths;
    void importPaths(QStringList paths){
        QStringList added;
        QStringList problems;
        for(auto path:paths){
            QFileInfo file(path);
            if(file.isDir()){
                QDir dir(path);
                for(auto name:dir.entryList({"*.png","*.jpg","*.jpeg","*.bmp"},QDir::Files))importPaths({dir.filePath(name)});
                continue;
            }
            QImageReader reader(path);
            auto format=reader.format().toLower();
            auto size=reader.size();
            if((format!="png"&&format!="jpeg"&&format!="bmp")||!size.isValid()||size.width()>2048||size.height()>2048){
                problems<<file.fileName()+" · PNG, JPEG o BMP hasta 2048 × 2048";continue;
            }
            auto im=reader.read();
            QByteArray bytes;QBuffer b(&bytes);b.open(QIODevice::WriteOnly);
            if(im.isNull()||!im.save(&b,"PNG")){problems<<file.fileName()+" · "+reader.errorString();continue;}
            added<<path;
            add(file.fileName(),bytes.toBase64(),path+" · "+QString::fromLatin1(format));
        }
        if(importedPaths&&!added.empty())importedPaths(added);
        if(!problems.empty())QMessageBox::warning(this,"Texturas no disponibles",problems.join("\n"));
    }
};
}
