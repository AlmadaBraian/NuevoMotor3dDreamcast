#pragma once
#include <QtWidgets>
#include "store/SceneCodec.h"
namespace en {
const Resource* findVersion(const Store&,const CameraLink&);
QStringList templateChanges(const CameraComponent&,const CameraComponent&);
CameraComponent inheritCamera(const CameraComponent& instance,const TemplateVersion* old,const TemplateVersion& next,
                              const Scene&,Presentations&,const Uuid& self,QString reset={},QString target={});
struct TemplatePlan {
    std::optional<Scene> scene;
    Uuid select;
    std::vector<SceneDocument> others;
};
void templatePage(QTabWidget*,Store&,const Scene&,const Uuid&,const std::unordered_set<Uuid>&,TemplatePlan&);
}
