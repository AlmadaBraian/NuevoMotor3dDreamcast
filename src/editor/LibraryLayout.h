#pragma once
#include <QtWidgets>
namespace en::panels {
inline QSettings preferences(){
    return QSettings(QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Editor6C");
}
inline void recover(QMainWindow& window){
    for(auto dock:window.findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly)){
        if(!dock->isFloating())continue;
        auto frame=dock->frameGeometry();
        auto screen=QGuiApplication::screenAt(frame.center());
        if(!screen)screen=window.screen();
        auto area=screen->availableGeometry();
        if(area.contains(frame))continue;
        auto size=frame.size().boundedTo(area.size()-QSize(12,36));
        if(!dock->minimumSizeHint().boundedTo(size).isValid()||dock->minimumSizeHint().height()>size.height()){
            dock->setFloating(false);continue;
        }
        dock->resize(size);
        dock->move(area.topLeft()+QPoint(6,6));
    }
}
inline void restore(QMainWindow& window,const QByteArray& state){
    if(!state.isEmpty())window.restoreState(state,33);
    recover(window);
    QTimer::singleShot(0,&window,[&window]{recover(window);});
}
inline void reset(QMainWindow& window){
    for(auto dock:window.findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly)){
        bool assets=dock->objectName()=="library";
        if(!assets&&dock->objectName()!="texturePanel")continue;
        dock->hide();window.removeDockWidget(dock);
        window.addDockWidget(assets?Qt::LeftDockWidgetArea:Qt::RightDockWidgetArea,dock);
        dock->setFloating(assets);
        if(assets){dock->resize(360,680);dock->move(window.mapToGlobal(QPoint(12,84)));}
        dock->hide();
    }
    preferences().remove("libraries33");
    recover(window);
}
}
