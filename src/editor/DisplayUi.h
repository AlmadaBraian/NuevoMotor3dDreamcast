#pragma once
#include "input/Display.h"
#include <QtWidgets>
#include <optional>
namespace en {
class Viewport;
class Scene;
class ScreenHost:public QWidget{
    Viewport* view;
    QWidget* guides;
    std::optional<ScreenProfile> profile;
    void arrange();
    void resizeEvent(QResizeEvent*)override{arrange();if(resized)resized();}
    void paintEvent(QPaintEvent*)override{QPainter p(this);p.fillRect(rect(),Qt::black);}
public:
    std::function<void()> resized;
    bool referenceSize=false;
    explicit ScreenHost(Viewport*);
    void apply(const ScreenProfile*,bool,bool);
};
void playDisplay(QVBoxLayout*,Viewport*,const Displays&);
void displayPage(QTabWidget*,Displays&,const Scene&,ScreenHost* a=nullptr,ScreenHost* b=nullptr,std::function<void(int)> refresh={});
}
