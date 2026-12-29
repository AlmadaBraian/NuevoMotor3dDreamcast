#pragma once
#include "scene/CameraFlow.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <stdexcept>
#include <cmath>
namespace en::flow {
using Object=QJsonObject;
inline void require(bool ok){if(!ok)throw std::runtime_error("Configuración de zonas o transiciones inválida");}
inline std::string ref(QJsonValue v){
    auto s=v.toString();
    require(v.isString()&&(s.isEmpty()||!QUuid(s).isNull()));
    return s.toStdString();
}
inline bool flag(QJsonValue v){require(v.isBool());return v.toBool();}
template<class T> inline T number(QJsonValue v,double low,double high){
    double n=v.toDouble(NAN);require(n>=low&&n<=high&&double(T(n))==n);return T(n);
}
inline Object encode(const Blend& p){
    Object o;
    o["kind"]=p.kind;
    o["curve"]=p.curve;
    o["interrupt"]=p.interrupt;
    o["fallback"]=p.fallback;
    o["seconds"]=p.seconds;
    o["a"]=p.a;
    o["b"]=p.b;
    o["camera"]=p.camera;
    o["character"]=p.character;
    o["hold"]=p.hold;

    return o;
}
inline Blend readBlend(Object o){
    Blend p;
    p.kind=number<decltype(p.kind)>(o["kind"],0,5);
    p.curve=number<decltype(p.curve)>(o["curve"],0,4);
    p.interrupt=number<decltype(p.interrupt)>(o["interrupt"],0,3);
    p.fallback=number<decltype(p.fallback)>(o["fallback"],0,1);
    p.seconds=number<decltype(p.seconds)>(o["seconds"],0,120);
    p.a=number<decltype(p.a)>(o["a"],0,1);
    p.b=number<decltype(p.b)>(o["b"],0,1);
    p.camera=flag(o["camera"]);
    p.character=flag(o["character"]);
    p.hold=flag(o["hold"]);

    return p;
}
inline Object encode(const DirectorSettings& p){
    Object o;
    o["mode"]=p.mode;
    o["manual"]=p.manual;
    o["recovery"]=p.recovery;
    o["tie"]=p.tie;
    o["minimum"]=p.minimum;
    o["allowForce"]=p.allowForce;
    o["blend"]=encode(p.blend);
    return o;
}
inline DirectorSettings readDirectorSettings(Object o){
    DirectorSettings p;
    p.mode=number<decltype(p.mode)>(o["mode"],-999,999);
    p.manual=number<decltype(p.manual)>(o["manual"],-999,999);
    p.recovery=number<decltype(p.recovery)>(o["recovery"],-999,999);
    p.tie=number<decltype(p.tie)>(o["tie"],0,4);
    p.minimum=number<decltype(p.minimum)>(o["minimum"],0,120);
    p.allowForce=flag(o["allowForce"]);
    p.blend=readBlend(o["blend"].toObject());
    return p;
}
inline Object encode(const CameraPolicy& p){
    Object o;
    o["priority"]=p.priority;
    o["backup"]=QString::fromStdString(p.backup);
    if(p.entry)o["entry"]=encode(*p.entry);
    QJsonArray list;
    for(auto& pair:p.pairs)list.append(Object{{"from",QString::fromStdString(pair.from)},{"blend",encode(pair.blend)}});
    o["pairs"]=list;
    return o;
}
inline CameraPolicy readCameraPolicy(Object o){
    CameraPolicy p;
    p.priority=number<decltype(p.priority)>(o["priority"],-999,999);
    p.backup=ref(o["backup"]);
    if(o.contains("entry"))p.entry=readBlend(o["entry"].toObject());
    require(o["pairs"].isArray());
    for(QJsonValue pair:o["pairs"].toArray())p.pairs.push_back({ref(pair["from"]),readBlend(pair["blend"].toObject())});
    return p;
}
inline Object encode(const CameraZone& p){
    Object o;
    o["camera"]=QString::fromStdString(p.camera);
    o["surface"]=QString::fromStdString(p.surface);
    o["alternative"]=QString::fromStdString(p.alternative);
    o["shape"]=p.shape;
    o["mode"]=p.mode;
    o["direction"]=p.direction;
    o["trigger"]=p.trigger;
    o["leave"]=p.leave;
    o["priority"]=p.priority;
    o["order"]=p.order;
    o["width"]=p.width;
    o["length"]=p.length;
    o["height"]=p.height;
    o["margin"]=p.margin;
    o["dwell"]=p.dwell;
    o["duration"]=p.duration;
    o["enabled"]=p.enabled;
    o["guide"]=p.guide;
    o["lock"]=p.lock;
    o["force"]=p.force;
    QJsonArray points;
    for(auto v:p.vertices)points.append(QJsonArray{v[0],v[1]});
    o["vertices"]=points;
    return o;
}
inline CameraZone readCameraZone(Object o){
    CameraZone p;
    p.camera=ref(o["camera"]);
    p.surface=ref(o["surface"]);
    p.alternative=ref(o["alternative"]);
    p.shape=number<decltype(p.shape)>(o["shape"],0,3);
    p.mode=number<decltype(p.mode)>(o["mode"],0,2);
    p.direction=number<decltype(p.direction)>(o["direction"],0,4);
    p.trigger=number<decltype(p.trigger)>(o["trigger"],0,3);
    p.leave=number<decltype(p.leave)>(o["leave"],0,3);
    p.priority=number<decltype(p.priority)>(o["priority"],-999,999);
    p.order=number<decltype(p.order)>(o["order"],-999,999);
    p.width=number<decltype(p.width)>(o["width"],0.001,9999);
    p.length=number<decltype(p.length)>(o["length"],0.001,9999);
    p.height=number<decltype(p.height)>(o["height"],0.001,9999);
    p.margin=number<decltype(p.margin)>(o["margin"],0,500);
    p.dwell=number<decltype(p.dwell)>(o["dwell"],0,120);
    p.duration=number<decltype(p.duration)>(o["duration"],0,120);
    p.enabled=flag(o["enabled"]);
    p.guide=flag(o["guide"]);
    p.lock=flag(o["lock"]);
    p.force=flag(o["force"]);
    p.vertices.clear();
    for(auto v:o["vertices"].toArray()){
        require(v.toArray().size()==2);
        p.vertices.push_back({number<double>(v[0],-9999,9999),number<double>(v[1],-9999,9999)});
    }
    require(p.vertices.size()>=3);
    return p;
}
}
