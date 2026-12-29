#pragma once
#include "EditorCamera.h"
#include "scene/Scene.h"
#include <QSet>
#include <QStringList>
#include <map>
namespace en {
struct GameCamera;
struct ZoneState {
    bool inside=false,qualified=false,latched=false;
    double age=0,until=0;
};
struct Director {
    bool initialized=false,mode=false,debug=false;
    double now=0,lastChange=-10000,elapsed=0;
    std::array<Uuid,2> base,manual;
    int lastPriority=0;
    Uuid released,recovering[2];
    double returned[2]{};
    bool restore[2]{};
    Uuid chosen;
    Uuid current,locked,lockOwner,forced,discarded;
    std::map<Uuid,ZoneState> states;
    std::map<Uuid,double> entered;
    std::map<Uuid,bool> enabled;
    std::map<Uuid,int> priorities;
    QVector3D previous;
    EditorCamera source,last;
    Blend blend;
    QStringList log;
    QString reason;
    bool running=false;
    float opacity=0;
    bool resolve(GameCamera&,const Scene&,double);
    EditorCamera render(EditorCamera);
    void release(){released=lockOwner;locked.clear();lockOwner.clear();forced.clear();}
};
double curveValue(const Blend&,double);
EditorCamera mixPose(EditorCamera,EditorCamera,const Blend&,double,float&);
bool containsZone(const CameraZone&,QVector3D,double);
}
