#pragma once
#include "Playtest.h"
#include <QtWidgets>
namespace en {
struct GameSettings;
void gamePages(QTabWidget*,GameSettings&,const Scene&,Store&);
void bindGameSettings(QDialog&,QDialogButtonBox*,GameSettings&,Viewport&,Store&);
void cameraManager(QDialog&,QTabWidget*,QVBoxLayout*,QDialogButtonBox*,QComboBox*,int,bool);
}
