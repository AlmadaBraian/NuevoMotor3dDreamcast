#pragma once
#include "GameCamera.h"
#include <QtWidgets>
namespace en {
struct CameraMemory {
    struct Snapshot {
        int version=2;
        Uuid scene;
        GameCamera state;
    };
    std::optional<Snapshot> saved;
    GameSettings defaults;
    void capture(const Scene&,const GameCamera&);
    QString recover(const Scene&,GameCamera&,bool crossing=false)const;
    void panel(QWidget*,const Scene&,GameCamera&);
};
void memoryPage(QTabWidget*,GameSettings&,bool);
}
