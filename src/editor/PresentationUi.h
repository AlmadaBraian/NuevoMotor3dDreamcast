#pragma once
#include "GameCamera.h"
#include <QtWidgets>
namespace en {
void presentationPages(QTabWidget*,Scene&,Entity&,std::function<void(int,int,bool)>);
void simulationPanel(QWidget*,GameCamera&,const Scene&);
void addPresentationDemo(Scene&);
}
