#pragma once
#include "GameCamera.h"
#include <unordered_set>
class QPainter;
class QTabWidget;
class QWidget;
namespace en {
void projectPage(QTabWidget*,DirectorSettings&);
void policyPage(QTabWidget*,CameraComponent&,const std::vector<Entity>&,const Uuid&,const DirectorSettings&);
void inspectDirector(QWidget*,GameCamera&,const Scene&);
Scene zoneDemo();
Uuid drawZones(const Scene&,QMatrix4x4,QSize,QPainter*,QPointF,const std::unordered_set<Uuid>&,const std::unordered_set<Uuid>&,bool);
}
