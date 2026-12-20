#pragma once
#include <functional>
#include <QMap>
#include <QString>
#include "scene/StaticModel.h"
class QString;

namespace en {
// Inspección de solo lectura. Los fallos se notifican mediante std::runtime_error.
StaticModel readGltf(const QString& file, const Uuid& catalog, QMap<QString,QByteArray>* files=nullptr, std::function<Uuid()> next={});
}
