#pragma once
#include "scene/Scene.h"
#include <QScrollArea>

class QHBoxLayout;
namespace en {
struct PlaySetup;
class Viewport;
class TacticalPanel : public QScrollArea {
public:
    virtual Point cameraSubject() const=0;
    virtual const Entity* character()=0;
    virtual void draw(QPainter&)=0;
    virtual bool pick(QPointF)=0;
    virtual void run()=0;
    virtual PlaySetup capture()=0;
    virtual void beginGame(const PlaySetup*,QHBoxLayout*)=0;
    virtual void suspend(bool)=0;
};
TacticalPanel* makeTactical(Viewport&,const Scene&,const Uuid&);
Scene cameraDemo();
Scene tacticalDemo(bool connected=true);
void frameTacticalDemo(Viewport&);
}
