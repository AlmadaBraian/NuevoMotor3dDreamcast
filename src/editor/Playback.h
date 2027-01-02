#pragma once
#include "EditorCamera.h"
#include "scene/Scene.h"
#include <map>
#include <optional>
namespace en {
struct GameCamera;
struct Performance {
    ContextSequence sequence;
    Uuid previous;
    size_t index=0;
    double time=0;
    bool started=false;
    const Shot& shot()const{return sequence.shots.at(index);}
};
struct Rail {
    Path3D path;
    PathBinding binding;
    double time=0,total=0;
    int sign=1;
    bool paused=false;
    QVector3D origin;
    QString marker;
    bool load(const Path3D&,PathBinding,QVector3D);
    Waypoint sample(double seconds,QVector3D* tangent=nullptr)const;
    std::vector<double> lengths;
};
struct Pulse {
    ViewEffect effect;
    Uuid owner;
    double time=0,stop=-1;
};
struct Playback {
    std::map<Uuid,Performance> requests;
    Uuid selected,owner,returnTo,participant[2],runningShot;
    int controls=0,returnPriority=0;
    bool missing=false,rotation=true,optical=true,dirty=false;
    double reduction=1;
    std::optional<Rail> rail;
    std::map<Uuid,Rail> suspended;
    std::vector<Pulse> pulses;
    std::optional<QVector3D> point,look;
    std::optional<Waypoint> key;
    QVector3D tangent;
    double offsets[7]{};
    QString status;
    void launch(const ContextSequence&,GameCamera&);
    void finish(const Uuid&,GameCamera&,bool skip=false);
    void play(const ViewEffect&,const Uuid&,int);
    bool start(const Path3D&,PathBinding,QVector3D);
    void stop();
    void blocked(bool);
    bool tick(GameCamera&,const Scene&,double,bool preview=false);
    EditorCamera frame(EditorCamera)const;
    EditorCamera effectsOn(EditorCamera)const;
};
}
