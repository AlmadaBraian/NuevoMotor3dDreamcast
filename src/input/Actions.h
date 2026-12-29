#pragma once
#include "CameraPolicy.h"
#include "Display.h"
#include "store/FlowCodec.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QSet>
#include <Qt>
#include <array>
#include <optional>
#include <QMap>
#include <stdexcept>

namespace en::input {
// Windows keyboard and pointer adapter. Negative codes are pointer inputs.
constexpr int wheelUp=-1,wheelDown=-2,right=-3,middle=-4,back=-5,forward=-6;
enum Action { Left,Right,Up,Down,StepLeft,StepRight,Closer,Farther,
    PanLeft,PanRight,PanUp,PanDown,Orbit,Center,Projection,NextCamera,NextTarget,PathAdvance,PathBack,PathPause,Count,
    WalkLeft,WalkRight,WalkUp,WalkDown };
constexpr int all=(1<<Count)-1;
template<class Logical> struct ActionMap {
    QMap<int,Logical> bindings;
    std::optional<Logical> resolve(int code)const{
        auto i=bindings.constFind(code);
        if(i==bindings.cend())return {};
        return i.value();
    }
    bool held(Logical action,const QSet<int>& keys)const{
        for(int key:keys)if(resolve(key)==action)return true;
        return false;
    }
};
inline const ActionMap<Action>& movement(){
    static const ActionMap<Action> map{{{Qt::Key_W,WalkUp},{Qt::Key_Up,WalkUp},
        {Qt::Key_S,WalkDown},{Qt::Key_Down,WalkDown},{Qt::Key_A,WalkLeft},{Qt::Key_Left,WalkLeft},
        {Qt::Key_D,WalkRight},{Qt::Key_Right,WalkRight}}};
    return map;
}
inline bool reserved(int key,bool tactical){
    return key==Qt::Key_Escape||key==Qt::Key_unknown||key==Qt::Key_Tab||
        key==Qt::Key_Backtab||key==Qt::Key_Return||key==Qt::Key_Enter||
        key==Qt::Key_Alt||key==Qt::Key_Control||key==Qt::Key_Meta||key==Qt::Key_Shift||
        key==Qt::Key_F5||(!tactical&&movement().resolve(key).has_value());
}
struct Context {
    ActionMap<Action> map{{{Qt::Key_Q,Left},{Qt::Key_E,Right},{Qt::Key_R,Up},{Qt::Key_F,Down},
        {Qt::Key_Z,StepLeft},{Qt::Key_X,StepRight},{wheelUp,Closer},{wheelDown,Farther},
        {Qt::Key_Plus,Closer},{Qt::Key_Minus,Farther},{Qt::Key_J,PanLeft},{Qt::Key_L,PanRight},
        {Qt::Key_I,PanUp},{Qt::Key_K,PanDown},{right,Orbit},{Qt::Key_C,Center}}};
    double step=45,speed=110,sensitivity=.35,pan=5,zoom=1,delay=2;
    bool smooth=false,invertX=false,invertY=false,edges=false,keepZoom=true;
    int recovery=0;
    QJsonObject encode()const{
        QJsonObject binds;
        for(auto i=map.bindings.begin();i!=map.bindings.end();++i)binds[QString::number(i.key())]=int(i.value());
        return {{"bindings",binds},{"degrees",step},{"speed",speed},{"sensitivity",sensitivity},
            {"pan",pan},{"zoom",zoom},{"delay",delay},{"smooth",smooth},{"invertX",invertX},
            {"invertY",invertY},{"edges",edges},{"keepZoom",keepZoom},{"recovery",recovery}};
    }
};
struct Profiles {
    Displays displays;
    CameraSave persistence;
    DirectorSettings director{};
    std::array<Context,2> modes{};
    int frame=0;
    bool hold=false;
    Context& operator[](size_t i){return modes.at(i);}
    const Context& operator[](size_t i)const{return modes.at(i);}
};
inline QJsonObject encode(const Profiles& p){
    QJsonObject result{{"version",1},{"movementFrame",p.frame},{"hold",p.hold},{"windows",QJsonArray{p[0].encode(),p[1].encode()}}};
    if(p.displays.encode()!=Displays{}.encode())result["displays"]=p.displays.encode();
    if(p.persistence.encode()!=CameraSave{}.encode())result["cameraSave"]=p.persistence.encode();
    if(flow::encode(p.director)!=flow::encode(DirectorSettings{}))result["director"]=flow::encode(p.director);
    return result;
}
inline Profiles decode(QJsonValue value){
    Profiles profiles;
    if(value.isUndefined())return profiles;
    auto require=[](bool ok){if(!ok)throw std::runtime_error("Controles de entrada incompatibles o en conflicto");};
    if(value.toObject().contains("displays"))profiles.displays=Displays::read(value.toObject()["displays"].toObject());
    if(value.toObject().contains("cameraSave"))profiles.persistence=CameraSave::read(value.toObject()["cameraSave"].toObject());
    if(value.toObject().contains("director"))profiles.director=flow::readDirectorSettings(value.toObject()["director"].toObject());
    auto modes=value.toObject()["windows"].toArray();
    profiles.frame=value.toObject()["movementFrame"].toInt(-1);
    profiles.hold=value.toObject()["hold"].toBool();
    require(modes.size()==2&&profiles.frame>=0&&profiles.frame<=2);
    for(int i=0;i<2;++i){
        auto v=modes.at(i).toObject();
        auto& c=profiles[i];
        c.map.bindings.clear();
        auto b=v["bindings"].toObject();
        for(auto it=b.begin();it!=b.end();++it){
            int k=it.key().toInt(),a=it.value().toInt(-1);
            require(k>=forward&&k!=0&&k<Qt::Key_unknown&&!reserved(k,i)&&a>=0&&a<Count);
            require(a!=Orbit||(k<=right&&k>=forward));
            c.map.bindings[k]=Action(a);
        }
        auto number=[&](QString key,double min,double max){
            auto x=v[key].toDouble(-1);require(x>=min&&x<=max);return x;
        };
        c.step=number("degrees",1,360);c.speed=number("speed",1,720);
        c.sensitivity=number("sensitivity",.01,3);c.pan=number("pan",.1,100);
        c.zoom=number("zoom",.1,5);c.delay=number("delay",.1,60);
        c.recovery=int(number("recovery",0,3));c.smooth=v["smooth"].toBool();
        c.invertX=v["invertX"].toBool();c.invertY=v["invertY"].toBool();
        c.edges=v["edges"].toBool();c.keepZoom=v["keepZoom"].toBool();
    }
    require(value==QJsonValue(encode(profiles)));
    return profiles;
}
}
