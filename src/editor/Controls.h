#pragma once
class QTabWidget;
namespace en {
class Scene;
class Viewport;
struct GameSettings;
struct GameCamera;
class ControlsView;
void showActiveControls(Viewport&,const Scene&);
struct CameraComponent;
void installNavigation(Viewport&,const Scene&);
void controlPage(QTabWidget*,GameSettings&,const Scene&,bool);
void permissionPage(QTabWidget*,CameraComponent&,const GameSettings&);
}
