#pragma once
#include "Store.h"

namespace en {
QJsonObject cameraData(const CameraComponent&);
CameraComponent readCameraData(QJsonObject);

// Primitivas internas del almacén, compartidas con el formato de escena.
QByteArray read(QString path,qint64 limit=16*1024*1024);
void write(QString path,QByteArray data);
QString hash(QByteArray data);
QJsonObject decode(QByteArray data);
QString id(QJsonValue);
void check(bool,QString message="Documento inválido");
std::vector<SceneDocument> readScenes(Store::File&);
Store::File loadAuthority(QString root,QString type,Uuid expected,bool reader);
void verifyScenes(QString root,const QJsonObject&);
}
