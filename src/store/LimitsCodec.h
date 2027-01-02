#pragma once
#include "FlowCodec.h"
#include "scene/ViewRules.h"
namespace en::flow {
inline QString key(const std::string& id){return QString::fromStdString(id);}
inline QJsonArray encodeLimits(const CameraLimits& modes){
    QJsonArray a;
    for(auto& p:modes){
        Object o{{"reference",key(p.reference)},{"target",key(p.target)},{"collision",p.collision},{"diagram",p.diagram}};
        o["strategy"]=p.strategy;
        o["alternative"]=p.alternative;
        o["obstacles"]=p.obstacles;
        o["occluders"]=p.occluders;
        o["effect"]=p.effect;
        o["frame"]=p.frame;
        o["group"]=p.group;
        o["radius"]=p.radius;
        o["padding"]=p.padding;
        o["minimum"]=p.minimum;
        o["returnSpeed"]=p.returnSpeed;
        o["alpha"]=p.alpha;
        o["fade"]=p.fade;
        o["cut"]=p.cut;
        o["angle"]=p.angle;
        QJsonArray bounds,objects;
        for(auto& b:p.ranges)bounds.append(QJsonArray{b.on,b.low,b.high});
        for(auto& v:p.objects)objects.append(Object{{"id",key(v.id)},{"region",key(v.region)},{"category",v.category},
            {"collision",v.collision},{"visual",v.visual},{"group",v.group}});
        o["ranges"]=bounds;o["objects"]=objects;a.append(o);
    }
    return a;
}
inline CameraLimits readLimits(QJsonArray data){
    require(data.size()==2);
    CameraLimits result;
    int mode=0;
    for(QJsonValue item:data){
        auto o=item.toObject();
        auto& p=result[mode++];
        p.collision=flag(o["collision"]);p.diagram=flag(o["diagram"]);
        p.target=ref(o["target"]);p.reference=ref(o["reference"]);
        p.strategy=number<int>(o["strategy"],0,3);
        p.alternative=number<int>(o["alternative"],0,2);
        p.obstacles=number<int>(o["obstacles"],0,31);
        p.occluders=number<int>(o["occluders"],0,31);
        p.effect=number<int>(o["effect"],0,4);
        p.frame=number<int>(o["frame"],0,4);
        p.group=number<int>(o["group"],0,99);
        p.radius=number<double>(o["radius"],0.001,100);
        p.padding=number<double>(o["padding"],0,100);
        p.minimum=number<double>(o["minimum"],0.01,500);
        p.returnSpeed=number<double>(o["returnSpeed"],0,500);
        p.alpha=number<double>(o["alpha"],0,1);
        p.fade=number<double>(o["fade"],0,30);
        p.cut=number<double>(o["cut"],2,2000);
        p.angle=number<double>(o["angle"],-360,360);
        auto bounds=o["ranges"].toArray();
        require(bounds.size()==int(p.ranges.size())&&o["objects"].isArray());
        for(int i=0;i<bounds.size();i++){
            auto b=bounds[i].toArray();
            require(b.size()==3);
            p.ranges[i]={flag(b[0]),number<double>(b[1],-10000,10000),number<double>(b[2],-10000,10000)};
        }
        for(QJsonValue v:o["objects"].toArray()){
            p.objects.push_back({ref(v["id"]),ref(v["region"]),number<int>(v["category"],0,4),
                number<int>(v["collision"],0,2),number<int>(v["visual"],0,5),number<int>(v["group"],0,99)});
        }
    }
    return result;
}
}
