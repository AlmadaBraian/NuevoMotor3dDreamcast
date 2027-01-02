#pragma once
#include "scene/AppearanceGeometry.h"
#include "InstanceCompatibility.h"
#include <QImageReader>
#include <QJsonArray>
#include <QJsonObject>
#include <QUuid>
#include <QBuffer>

namespace en::appearance {
using namespace mapping;
using Object=QJsonObject;
using Array=QJsonArray;
inline QString q(const std::string& s){return QString::fromStdString(s);}
inline void require(bool ok){if(!ok)throw std::invalid_argument("Datos o referencias de apariencia incompatibles");}
inline Uuid key(QString s){
    require(!QUuid(s).isNull()&&QUuid(s).toString(QUuid::WithoutBraces)==s);
    return s.toStdString();
}
template<size_t N> Array coords(const std::array<double,N>& a){
    Array r;for(auto x:a){require(std::isfinite(x)&&std::abs(x)<=1e7);r.append(x);}return r;
}
template<size_t N> void read(std::array<double,N>& a,QJsonValue v){
    auto r=v.toArray();require(r.size()==N);
    for(size_t i=0;i<N;++i)a[i]=r[i].toDouble(NAN);
    coords(a);
}
struct Writer {
    Object images,textures,materials;
    void put(Object& table,Uuid id,Object data){
        auto k=q(id);key(k);
        if(table.contains(k))require(table.value(k)==data);
        else table.insert(k,data);
    }
    void resource(const Surface& s){
        QString texture;
        if(s.texture){
            auto& t=*s.texture;texture=q(t.id);
            require(bool(t.image));
            auto& i=*t.image;
            put(images,i.id,{{"name",q(i.label)},{"png",q(i.png)},{"catalog",q(i.catalog.catalog)},
                {"resource",q(i.catalog.resource)},{"part",q(i.part)}});
            put(textures,t.id,{{"image",q(i.id)},{"wrap",t.wrap},{"smooth",t.smooth},{"mips",t.mips}});
        }
        put(materials,s.id,{{"name",q(s.name)},{"color",q(s.color)},{"texture",texture},
            {"alpha",s.alpha},{"opacity",s.opacity},{"threshold",s.threshold},
            {"unlit",s.unlit},{"twoSided",s.twoSided},{"emission",s.emission}});
    }
    Object tables()const{return {{"images",images},{"textures",textures},{"materials",materials}};}
    Object encode(const Appearance& a,const figures::Definition& d){
        verify(a,figures::evaluate(d));
        Array entries,loops;
        for(auto& loop:a.topology){Array row;for(auto i:loop)row.append(int(i));loops.append(row);}
        for(auto& [target,b]:a.slotsByTarget){
            resource(*b.material);
            auto& p=b.projection;
            Array manual;
            for(auto& face:b.manual){Array row;for(auto uv:face)row.append(coords(uv));manual.append(row);}
            entries.append(Object{{"target",target},{"material",q(b.material->id)},{"mode",int(p.mode)},
                {"axis",p.axis},{"world",p.world},{"stretch",p.stretch},{"origin",coords(p.origin)},
                {"size",coords(p.size)},{"repeat",coords(p.repeat)},{"offset",coords(p.offset)},
                {"pivot",coords(p.pivot)},{"mirrorU",p.mirrorU},{"mirrorV",p.mirrorV},
                {"degrees",p.degrees},{"manual",manual}});
        }
        return {{"format",1},{"bindings",entries},{"loops",loops}};
    }
};
struct Reader {
    std::map<Uuid,std::shared_ptr<const Surface>> materials;
    explicit Reader(const Object& data){
        if(data.isEmpty())return;
        std::map<Uuid,std::shared_ptr<const Source>> images;
        std::map<Uuid,std::shared_ptr<const Texture>> textures;
        Writer canonical;
        for(auto [name,ref]:data["images"].toObject().asKeyValueRange()){
            QJsonValue v=ref;
            auto i=std::make_shared<Source>();i->id=key(name.toString());
            i->label=v["name"].toString().toStdString();i->png=v["png"].toString().toStdString();
            if(v["catalog"]!=""){
                i->catalog={key(v["catalog"].toString()),key(v["resource"].toString())};
                i->part=key(v["part"].toString());
            }
            QByteArray bytes=QByteArray::fromBase64(QByteArray::fromStdString(i->png),QByteArray::AbortOnBase64DecodingErrors);
            QBuffer buffer(&bytes);buffer.open(QIODevice::ReadOnly);
            QImageReader reader(&buffer,"PNG");auto size=reader.size();
            require(!i->label.empty()&&size.isValid()&&size.width()<=2048&&size.height()<=2048&&!reader.read().isNull());
            images[i->id]=i;
        }
        for(auto [name,ref]:data["textures"].toObject().asKeyValueRange()){
            QJsonValue v=ref;
            auto t=std::make_shared<Texture>();t->id=key(name.toString());
            t->image=images.at(key(v["image"].toString()));
            t->wrap=v["wrap"].toInt(-1);t->mips=v["mips"].toBool();t->smooth=v["smooth"].toBool();
            require(!images.count(t->id)&&t->wrap>=0&&t->wrap<=2);
            textures[t->id]=t;
        }
        for(auto [name,ref]:data["materials"].toObject().asKeyValueRange()){
            QJsonValue v=ref;
            auto s=std::make_shared<Surface>();s->id=key(name.toString());
            require(!images.count(s->id)&&!textures.count(s->id));
            s->name=v["name"].toString().toStdString();s->color=v["color"].toString().toStdString();
            if(v["texture"]!="")s->texture=textures.at(key(v["texture"].toString()));
            s->alpha=v["alpha"].toInt(-1);s->opacity=v["opacity"].toDouble(-1);
            s->threshold=v["threshold"].toDouble(-1);s->emission=v["emission"].toDouble(-1);
            s->unlit=v["unlit"].toBool();s->twoSided=v["twoSided"].toBool();
            require(!s->name.empty()&&QColor(q(s->color)).isValid()&&s->alpha>=0&&s->alpha<=2&&
                s->opacity>=0&&s->opacity<=1&&s->threshold>=0&&s->threshold<=1&&s->emission>=0&&s->emission<=10);
            materials[s->id]=s;canonical.resource(*s);
        }
        require(data.isEmpty()||canonical.tables()==data);
    }
    std::shared_ptr<const Appearance> decode(Object data,const figures::Definition& d){
        auto a=std::make_shared<Appearance>();
        for(QJsonValue v:data["bindings"].toArray()){
            Application b;
            b.material=materials.at(key(v["material"].toString()));
            auto& p=b.projection;
            p.mode=Mode(v["mode"].toInt(-1));p.axis=v["axis"].toInt(-1);
            require(int(p.mode)>=0&&int(p.mode)<=4&&p.axis>=0&&p.axis<=2);
            p.world=v["world"].toBool();p.stretch=v["stretch"].toBool();
            read(p.origin,v["origin"]);read(p.size,v["size"]);read(p.repeat,v["repeat"]);
            read(p.offset,v["offset"]);read(p.pivot,v["pivot"]);
            for(int i=0;i<2;++i)require(p.size[i]>=.0001&&p.repeat[i]>=.0001&&p.repeat[i]<=10000);
            p.mirrorU=v["mirrorU"].toBool();p.mirrorV=v["mirrorV"].toBool();
            p.degrees=v["degrees"].toDouble(NAN);require(std::abs(p.degrees)<=3600);
            for(auto face:v["manual"].toArray()){
                auto& row=b.manual.emplace_back();
                for(auto uv:face.toArray())read(row.emplace_back(),uv);
            }
            require(a->slotsByTarget.emplace(v["target"].toInt(-4),b).second);
        }
        mapping::bind(*a,figures::evaluate(d));
        require(Writer{}.encode(*a,d)==data);
        return a;
    }
};

inline Object encodeInstance(Writer& writer,const InstanceStyle& style){
    Array bindings;
    for(auto& [k,b]:style.bindings){
        require(!b.empty());
        Object target;
        if(!k.whole()){
            for(auto& id:{k.node,k.mesh,k.material})key(q(id));
            target={{"node",q(k.node)},{"mesh",q(k.mesh)},{"material",q(k.material)}};
        }
        Object entry{{"target",target}};
        if(b.material){writer.resource(*b.material);entry["material"]=q(b.material->id);}
        if(b.transform){
            auto& t=*b.transform;
            for(int i=0;i<2;++i)require(t.size[i]>=.0001&&t.size[i]<=10000&&t.repeat[i]>=.0001&&t.repeat[i]<=10000);
            require(std::abs(t.degrees)<=3600&&t.mode==Mode::Original&&!t.world&&!t.stretch);
            entry["transform"]=Object{{"size",coords(t.size)},{"repeat",coords(t.repeat)},{"offset",coords(t.offset)},
                {"pivot",coords(t.pivot)},{"degrees",t.degrees},{"mirrorU",t.mirrorU},{"mirrorV",t.mirrorV}};
        }
        if(b.uv){
            auto& u=*b.uv;
            require(!k.whole()&&!u.chart.empty()&&u.chart.size()<=8000000/3);
            for(auto& h:{u.topology,u.sourceUV})require(h.size()==71&&h.substr(0,7)=="sha256:"&&
                h.find_first_not_of("0123456789abcdef",7)==std::string::npos);
            Array corners;
            for(auto& triangle:u.chart){
                require(triangle.size()==3);
                for(auto& point:triangle)corners.append(coords(point));
            }
            entry["compatibility"]=Object{{"version",1},{"topologyHash",q(u.topology)},{"sourceUVHash",q(u.sourceUV)}};
            entry["uv"]=Object{{"channel",0},{"corners",corners}};
        }
        bindings.append(entry);
    }
    require(!bindings.isEmpty());
    return {{"format",2},{"bindings",bindings}};
}
inline std::shared_ptr<const InstanceStyle> decodeInstance(const Reader& reader,const Object& data){
    auto style=std::make_shared<InstanceStyle>();
    for(QJsonValue item:data["bindings"].toArray()){
        auto t=item["target"].toObject();
        RegionKey k;
        if(!t.isEmpty())k={key(t["node"].toString()),key(t["mesh"].toString()),key(t["material"].toString())};
        Override b;
        if(!item["material"].isUndefined())b.material=reader.materials.at(key(item["material"].toString()));
        if(!item["transform"].isUndefined()){
            auto v=item["transform"];auto& p=b.transform.emplace();
            read(p.size,v["size"]);read(p.repeat,v["repeat"]);read(p.offset,v["offset"]);read(p.pivot,v["pivot"]);
            p.degrees=v["degrees"].toDouble(NAN);p.mirrorU=v["mirrorU"].toBool();p.mirrorV=v["mirrorV"].toBool();
        }
        if(!item["uv"].isUndefined()){
            auto u=std::make_shared<CornerMap>();
            auto c=item["compatibility"];
            u->topology=c["topologyHash"].toString().toStdString();u->sourceUV=c["sourceUVHash"].toString().toStdString();
            auto corners=item["uv"]["corners"].toArray();
            require(corners.size()<=8000000&&corners.size()%3==0);
            for(auto v:corners){
                if(u->chart.empty()||u->chart.back().size()==3)u->chart.emplace_back();
                read(u->chart.back().emplace_back(),v);
            }
            b.uv=u;
        }
        require(style->bindings.emplace(k,std::move(b)).second);
    }
    Writer writer;require(encodeInstance(writer,*style)==data);
    return style;
}
}
