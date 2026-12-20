#pragma once
#include "Project.h"
#include "import/Gltf.h"
#include <QJsonObject>
namespace en {
struct Store {
    struct Lease;
    struct File {
        Authority state;
        std::shared_ptr<Lease> lease;
        QByteArray snapshot;
        QJsonObject json;
    };
    Project project;
    File manifest;
    std::map<Uuid,File> files;
    static void create(QString root, QString name, bool catalog=false);
    void open(QString root,bool reader=false);
    void link(QString root, Uuid expected={});
    void save(QString name);
    void publish(const StaticModel&,QString source,const QMap<QString,QByteArray>&);
    static std::shared_ptr<StaticModel> rebuild(QString root,const Resource&);
    std::function<void(QString)> checkpoint;
private:
    void commit(File&,QJsonObject,QString folder={});
    void resolve(bool reader);
};
}