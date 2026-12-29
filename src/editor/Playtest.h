#pragma once
#include "grid/Motion.h"
#include "EditorCamera.h"
class QWidget;
namespace en {
class Viewport;
struct Store;
struct PlaySetup {
    Entity actor;
    grid::Walker profile;
    grid::Settings grid;
    double speed;
    Uuid start;
    std::shared_ptr<const grid::Exploration> initial;
};
void configureGameCamera(QWidget*,Viewport&,const Scene&,Store&);
void openPlaytest(QWidget*,Viewport&,const Scene&,const Uuid&);
}
