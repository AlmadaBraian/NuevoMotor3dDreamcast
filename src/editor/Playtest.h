#pragma once
#include "grid/Motion.h"
#include "EditorCamera.h"
class QWidget;
namespace en {
class Viewport;
struct PlaySetup {
    Entity actor;
    grid::Walker profile;
    grid::Settings grid;
    double speed;
    Uuid start;
    std::shared_ptr<const grid::Exploration> initial;
};
void openPlaytest(QWidget*,Viewport&,const Scene&,const Uuid&);
}
