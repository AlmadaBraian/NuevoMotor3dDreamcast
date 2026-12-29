#pragma once
#include "GameCamera.h"
#include <functional>
class QTabWidget;
class QCheckBox;
class QPainter;
class QWidget;
namespace en {
Scene advancedCameraDemo();
void trackingPage(QTabWidget*,Tracking&,QCheckBox*,const std::vector<Entity>&,const Uuid&,std::function<void()>);
void simulation(QWidget*,GameCamera&);
void drawZone(QPainter&,const Tracking&,QSize,double);
}
