#pragma once
#include "EditorCamera.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <optional>
#include <QtMath>

namespace en {
enum class CameraStyle { Fixed, Follow, Orbit };
enum class DirectionFrame { World, Camera, Character };
struct CameraPreset {
    CameraStyle style=CameraStyle::Follow;
    double distance=8, height=1, yaw=0, pitch=28, fov=48;
    QVector3D focus{};
};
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
        auto target=p.style==CameraStyle::Fixed?p.focus:player;
        EditorCamera result;
        result.restore({target.x(),target.y()+float(p.height),target.z(),
                        float(p.yaw),float(p.pitch),float(p.distance)});
        result.setFov(float(p.fov));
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
        if(p.style!=CameraStyle::Fixed)
            p.distance=std::clamp(p.distance*std::pow(.85,steps),.25,500.);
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
