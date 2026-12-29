#pragma once
#include <QJsonObject>
#include <stdexcept>
namespace en::input {
struct CameraSave {
    enum Part {Orientation=1,Zoom=2,Pan=4,Path=8,Transition=16,Effects=32,Restrictions=64,Requests=128,Subjects=256};
    int strategy=1,parts=7,between=0,invalid=0;
    bool sensitivity=true,inversion=true,reduction=true,bindings=false;
    QJsonObject encode()const{
        return {{"version",1},{"restore",strategy},{"parts",parts},{"between",between},{"invalid",invalid},
            {"sensitivity",sensitivity},{"inversion",inversion},{"reduction",reduction},{"bindings",bindings}};
    }
    static CameraSave read(QJsonObject o){
        CameraSave p;
        p.strategy=o["restore"].toInt(-1);p.parts=o["parts"].toInt(-1);
        p.between=o["between"].toInt(-1);p.invalid=o["invalid"].toInt(-1);
        p.sensitivity=o["sensitivity"].toBool();p.inversion=o["inversion"].toBool();
        p.reduction=o["reduction"].toBool();p.bindings=o["bindings"].toBool();
        if(p.strategy<0||p.strategy>3||p.parts<0||p.parts>511||p.between<0||p.between>3||
            p.invalid<0||p.invalid>2||p.encode()!=o)throw std::runtime_error("Política de cámara desconocida o incompatible");
        return p;
    }
};
}
