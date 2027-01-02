#pragma once
#include "scene/PresentationFields.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QUuid>
#include <set>
#include <cmath>
#include <stdexcept>
namespace en::show {
inline void valid(bool ok){if(!ok)throw std::runtime_error("Configuración de presentación inválida");}
template<class T> QJsonObject encode(T v){
    QJsonObject o;
    fields(v,[&](const char* k,auto& x,auto...){
        if constexpr(std::is_same_v<std::decay_t<decltype(x)>,std::string>)o[k]=QString::fromStdString(x);
        else o[k]=x;
    });
    return o;
}
template<class T> T decode(QJsonValue value){
    valid(value.isObject());auto o=value.toObject();T v;
    fields(v,[&](const char* k,auto& x,const char*,auto... args){
        using V=std::decay_t<decltype(x)>;
        if constexpr(std::is_same_v<V,std::string>){
            valid(o[k].isString());x=o[k].toString().toStdString();
            if constexpr(sizeof...(args)==1)valid(x.empty()||!QUuid(QString::fromStdString(x)).isNull());
        }else{
            double n=o[k].toDouble(NAN),a=-9999,b=9999;
            if constexpr(sizeof...(args)==1){a=0;b=QString(args...).count('|');}
            if constexpr(sizeof...(args)==2){double range[]={double(args)...};a=range[0];b=range[1];}
            valid(n>=a&&n<=b&&(!std::is_integral_v<V>||n==std::floor(n)));x=V(n);
        }
    });
    return v;
}
inline QJsonObject save(const Presentations& v){
    auto o=encode(v);
    auto pack=[&](QString key,const auto& rows,auto details){
        QJsonArray arr;
        for(auto& r:rows){
            auto item=encode(r);item["id"]=QString::fromStdString(r.id);item["name"]=QString::fromStdString(r.name);
            details(item,r);arr.append(item);
        }
        o[key]=arr;
    };
    auto children=[](auto& list){QJsonArray arr;for(auto& x:list)arr.append(encode(x));return arr;};
    pack("paths",v.paths,[&](auto& o,auto& p){o["points"]=children(p.points);});
    pack("contexts",v.contexts,[&](auto& o,auto& c){o["shots"]=children(c.shots);});
    pack("effects",v.effects,[](auto&,auto&){});
    return o;
}
inline Presentations load(QJsonValue value){
    auto v=decode<Presentations>(value);std::set<std::string> seen;
    auto read=[&](QString key,auto& rows,auto details){
        valid(value[key].isArray());
        for(auto x:value[key].toArray()){
            auto y=x.toObject();auto r=decode<typename std::decay_t<decltype(rows)>::value_type>(y);
            r.id=y["id"].toString().toStdString();r.name=y["name"].toString().toStdString();
            valid(!QUuid(y["id"].toString()).isNull()&&seen.insert(r.id).second&&!r.name.empty());
            details(y,r);rows.push_back(std::move(r));
        }
    };
    read("paths",v.paths,[](auto& o,auto& r){valid(o["points"].isArray());for(auto x:o["points"].toArray())r.points.push_back(decode<Waypoint>(x));});
    read("contexts",v.contexts,[](auto& o,auto& r){valid(o["shots"].isArray());for(auto x:o["shots"].toArray())r.shots.push_back(decode<Shot>(x));});
    read("effects",v.effects,[](auto&,auto&){});
    return v;
}
}
