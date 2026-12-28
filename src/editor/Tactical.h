#pragma once
#include "scene/Scene.h"
#include <QScrollArea>

namespace en {
class Viewport;
class TacticalPanel : public QScrollArea {
public:
    virtual const Entity* character()=0;
    virtual void draw(QPainter&)=0;
    virtual bool pick(QPointF)=0;
    virtual void run()=0;
};
TacticalPanel* makeTactical(Viewport&,const Scene&,const Uuid&);
Scene tacticalDemo(bool connected=true);
void frameTacticalDemo(Viewport&);
}
