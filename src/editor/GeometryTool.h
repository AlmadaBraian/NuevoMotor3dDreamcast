#pragma once
#include "scene/Figures.h"
#include <functional>
class QWidget;
namespace en {
class Viewport;
void geometryTool(Viewport*,const Scene&,const Entity&,int,std::function<void(Entity,bool)>);
void anchorTool(Viewport*,const Scene&,const Entity&,std::function<void(Transform)>);
void endGeometryTool(Viewport*);
}
