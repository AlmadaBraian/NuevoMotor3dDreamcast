#pragma once
#include "EditorCamera.h"
#include "scene/Scene.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <optional>
#include <QtMath>

namespace en {

enum class DirectionFrame { World, Camera, Character };
struct CameraPreset {
    CameraStyle style=CameraStyle::Follow;
    double distance=8, height=1, yaw=0, pitch=28, fov=48;
    QVector3D focus{};
    bool trackPlayer=true;
    double vertical=0,nearPlane=0,farPlane=0,roll=0;
};
inline QVector3D scenePoint(const Scene& scene,const Uuid& id){
    return QMatrix4x4(scene.worldMatrix(id).data()).column(3).toVector3D();
}
inline CameraPreset authoredCamera(const Scene& scene,const Entity& entity){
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
    p.trackPlayer=c.style!=CameraStyle::Fixed&&c.target.empty();
    if(c.style!=CameraStyle::Fixed&&!c.target.empty())p.focus+=scenePoint(scene,c.target);
    return p;
}
struct GameSettings {
    std::array<CameraPreset,2> modes{{{}, {CameraStyle::Orbit,14,0,0,62,48}}};
    DirectionFrame frame=DirectionFrame::World;
    bool hold=false;
};

// Session copy. Each mode keeps its own interactive zoom and orbit.
struct GameCamera {
    GameSettings settings;
    bool tactical=false;
    QVector3D player;
    std::optional<QPointF> drag;
    std::optional<double> basis;
    CameraPreset& active(){return settings.modes[tactical];}
    EditorCamera pose(){
        auto& p=active();
        auto target=p.focus;
        if(p.style!=CameraStyle::Fixed&&p.trackPlayer)target+=player;
        EditorCamera result;
        result.restore({target.x(),target.y()+float(p.height),target.z(),
                        float(p.yaw),float(p.pitch),float(p.distance)});
        result.setFov(float(p.fov));
        result.optics(p.nearPlane,p.farPlane,p.vertical,p.roll);
        return result;
    }
    void rotate(QPointF delta){
        auto& p=active();
        if(p.style!=CameraStyle::Orbit)return;
        p.yaw=std::fmod(p.yaw-delta.x()*.35,360.);
        p.pitch=std::clamp(p.pitch+delta.y()*.35,-89.,89.);
    }
    void zoom(double steps){
        auto& p=active();
        if(p.style==CameraStyle::Fixed)return;
        if(p.vertical)p.vertical=std::clamp(p.vertical*std::pow(.85,steps),.1,2000.);
        else p.distance=std::clamp(p.distance*std::pow(.85,steps),.25,500.);
    }
    QPointF direction(double x,double z,double facing){
        if(!x&&!z){basis.reset();return {};}
        // Freeze character heading during a gesture to avoid turn feedback.
        if(settings.frame==DirectionFrame::World)return {x,z};
        if(!basis||(settings.frame==DirectionFrame::Camera&&!settings.hold))
            basis=settings.frame==DirectionFrame::Camera?active().yaw:facing+180.;
        auto a=qDegreesToRadians(*basis);
        return {x*std::cos(a)+z*std::sin(a),z*std::cos(a)-x*std::sin(a)};
    }
};
}
