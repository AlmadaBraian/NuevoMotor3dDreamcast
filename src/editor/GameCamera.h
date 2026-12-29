#pragma once
#include "EditorCamera.h"
#include "Director.h"
#include "Playback.h"
#include "input/Actions.h"
#include "scene/Scene.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <optional>
#include <QtMath>
#include <deque>

namespace en {

enum class DirectionFrame { World, Camera, Character };
struct CameraPreset {
    CameraStyle style=CameraStyle::Follow;
    double distance=8, height=1, yaw=0, pitch=28, fov=48;
    QVector3D focus{};
    bool trackPlayer=true;
    int access=-1;
    Uuid identity{},targetId{};
    QVector3D pivot{},original{};
    std::optional<Tracking> tracking{};
    double orthoSize=10;
    double vertical=0,nearPlane=0,farPlane=0,roll=0;
};
inline int styleMask(CameraStyle style){
    using namespace input;
    if(style==CameraStyle::Fixed)return (1<<NextCamera)|(1<<Projection)|(1<<PathAdvance)|(1<<PathBack)|(1<<PathPause);
    return style==CameraStyle::Follow?all&~(1<<Orbit):all;
}
inline int effective(const CameraPreset& p){return p.access<0?styleMask(p.style):p.access;}
inline QVector3D scenePoint(const Scene& scene,const Uuid& id){
    return QMatrix4x4(scene.worldMatrix(id).data()).column(3).toVector3D();
}
inline CameraPreset authoredCamera(const Scene& scene,const Entity& entity,int mode=0){
    auto& c=*entity.camera;
    CameraPreset p;
    p.style=c.style;p.distance=c.distance;p.height=c.height;p.fov=c.fov;
    p.vertical=c.ortho?c.size:0;p.nearPlane=c.nearPlane;p.farPlane=c.farPlane;
    auto world=QMatrix4x4(scene.worldMatrix(entity.id).data());
    auto back=world.column(2).toVector3D().normalized();
    p.pitch=qRadiansToDegrees(std::asin(std::clamp(double(back.y()),-1.,1.)));
    auto right=world.column(0).toVector3D().normalized();
    p.yaw=qRadiansToDegrees(std::hypot(back.x(),back.z())<1e-6?
        std::atan2(-right.z(),right.x()):std::atan2(back.x(),back.z()));
    QMatrix4x4 inverse;
    inverse.rotate(p.pitch,1,0,0);inverse.rotate(-p.yaw,0,1,0);
    right=inverse.mapVector(right);
    p.roll=qRadiansToDegrees(std::atan2(right.y(),right.x()));
    p.focus=world.column(3).toVector3D();
    p.access=c.access[mode];p.identity=entity.id;p.targetId=c.target;
    p.pivot=p.focus;p.orthoSize=c.size;
    p.trackPlayer=c.style!=CameraStyle::Fixed&&c.target.empty();
    if(c.style!=CameraStyle::Fixed&&!c.target.empty())p.focus+=scenePoint(scene,c.target);
    p.original=p.focus;p.tracking=c.tracking;
    return p;
}
struct GameSettings {
    std::array<CameraPreset,2> modes{{{}, {CameraStyle::Orbit,14,0,0,62,48}}};
    DirectionFrame frame=DirectionFrame::World;
    bool hold=false;
    input::Profiles inputs{};
};

// Session copy. Each mode keeps its own interactive zoom and orbit.
struct TrackState {
    struct Memory {
        std::optional<QVector3D> last;
        double missing=0,returned=0;
        int simulation=0; // normal, unavailable, invisible, removed, invalid
        bool lost=false;
    };
    std::vector<Memory> targets;
    std::deque<std::pair<double,QVector3D>> history;
    QVector3D focus,velocity,last,anticipation;
    double time=0,yaw=0,pitch=0,zoom=0,span=0;
    bool ready=false,ortho=false;
    QString status;
};
struct GameCamera {
    unsigned recoverySerial=0;
    Director director;
    Playback playback;
    std::map<Uuid,CameraPreset> priorViews;
    CameraPreset defaults[2];
    Uuid support;
    bool characterAllowed()const{return playback.controls<2&&(!director.running||director.blend.character);}
    bool inputAllowed()const{return !playback.controls&&(!director.running||director.blend.camera);}
    TrackState tracks[2];
    double heading=0;
    bool advance(const Scene&,double,double,double scale=1);
    double viewYaw(){
        auto& s=tracks[tactical];
        return s.ready?s.yaw:active().yaw;
    }
    GameSettings settings;
    bool tactical=false;
    int restricted=0; // Session-only restrictions, independent of authored permissions.
    QVector3D player;
    std::optional<QPointF> drag;
    std::optional<double> basis;
    CameraPreset& active(){return settings.modes[tactical];}
    EditorCamera pose(){
        auto& p=active();
        auto target=p.focus;
        if(p.style!=CameraStyle::Fixed&&p.trackPlayer)target+=player;
        auto& s=tracks[tactical];
        bool follow=p.tracking&&s.ready&&p.style!=CameraStyle::Fixed;
        if(follow)target=s.focus+p.pivot+(p.focus-p.original)+QVector3D(p.tracking->offsetX,0,p.tracking->offsetZ);
        bool zoom=follow&&s.zoom>0&&s.ortho==bool(p.vertical);
        EditorCamera result;
        result.restore({target.x(),target.y()+float(p.height),target.z(),
                        float(follow?s.yaw:p.yaw),float(follow?s.pitch:p.pitch),float(zoom&&!p.vertical?s.zoom:p.distance)});
        result.setFov(float(p.fov));
        result.optics(p.nearPlane,p.farPlane,zoom&&p.vertical?s.zoom:p.vertical,p.roll);
        if(director.initialized&&director.mode!=tactical)return director.last;
        return playback.effectsOn(director.render(playback.frame(result)));
    }
    void rotate(QPointF delta){
        auto& p=active();
        if(p.style!=CameraStyle::Orbit)return;
        p.yaw=std::fmod(p.yaw-delta.x()*.35,360.);
        p.pitch=std::clamp(p.pitch+delta.y()*.35,-89.,89.);
    }
    void zoom(double steps,bool granted=false){
        auto& p=active();
        if(p.style==CameraStyle::Fixed&&!granted)return;
        if(p.vertical)p.vertical=std::clamp(p.vertical*std::pow(.85,steps),.1,2000.);
        else p.distance=std::clamp(p.distance*std::pow(.85,steps),.25,500.);
    }
    QPointF direction(double x,double z,double facing){
        if(!x&&!z){basis.reset();return {};}
        // Freeze character heading during a gesture to avoid turn feedback.
        if(settings.frame==DirectionFrame::World)return {x,z};
        if(!basis||(settings.frame==DirectionFrame::Camera&&!(director.running?director.blend.hold:settings.hold)))
            basis=settings.frame==DirectionFrame::Camera?(director.running?director.last.values()[3]:viewYaw()):facing+180.;
        auto a=qDegreesToRadians(*basis);
        return {x*std::cos(a)+z*std::sin(a),z*std::cos(a)-x*std::sin(a)};
    }
};
}
