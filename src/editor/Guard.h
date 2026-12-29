#pragma once
#include "GameCamera.h"
#include "Geometry.h"
#include "scene/ViewRules.h"
#include <QElapsedTimer>
#include <set>
class QTabWidget;
class QPainter;
namespace en {
class Viewport;
struct VisualChange {float opacity=1;bool clip=false;};
struct Guard {
    struct Obstacle {
        Uuid id;
        QMatrix4x4 inverse;
        QVector3D low,high,expansion;
        bool blocks=false,away=false;
        int effect=0;
        Range mesh;
        bool hit(QVector3D,QVector3D,double)const;
    };
    std::map<int,std::pair<QVector3D,QVector3D>> boxes;
    std::vector<Obstacle> obstacles;
    std::map<Uuid,VisualChange> changes;
    std::optional<EditorCamera> previous;
    EditorCamera wanted;
    QVector3D desired,effective,favored;
    QMatrix4x4 frame;
    QVector3D lo,hi;
    QString status;
    Uuid target;
    bool blocked=false,invalid=false,silhouette=false,debug=false,show=false,recovering=false;
    double radius=0,cut=0;
    QElapsedTimer clock;
    std::set<Uuid> absent;
    EditorCamera solve(const Scene&,const Geometry&,const ViewRules&,EditorCamera,QVector3D,double,double);
    void draw(QPainter&,QMatrix4x4,QSize)const;
};
void limitPage(QTabWidget*,CameraLimits&,bool&,const Scene&,const Uuid&,std::function<void(int)>);
void guardPanel(QWidget*,Viewport&,const Scene&);
Scene interiorDemo();
}
