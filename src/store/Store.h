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
    using Checkpoint=std::function<void(QString)>;
    static void create(QString root, QString name, bool catalog=false,Checkpoint probe={});
    void open(QString root,bool reader=false);
    void link(QString root, Uuid expected={});
    void save(QString name);
    void saveInputs(const QJsonObject&);
    const SceneDocument& document(const Uuid&) const;
    Store copyV4(const SceneDocument&);
    void saveScene(const SceneDocument&,bool authorizeUpgrade=false);
    void removeScene(const Uuid&);
    SceneDocument duplicate(const Uuid&,QString name) const;
    QString issue(const Entity&) const;
    CameraLink publishCamera(const Uuid& catalog,QString title,CameraComponent,const Presentations&,Uuid series={});
    void updateCameras(const std::vector<SceneDocument>&);
    void publish(const StaticModel&,QString source,const QMap<QString,QByteArray>&);
    static std::shared_ptr<StaticModel> rebuild(QString root,const Resource&);
    Checkpoint checkpoint;
private:
    void appendResource(const MeshRef&,QJsonObject,const QMap<QString,QByteArray>&);
    void commit(File&,QJsonObject,QString folder={},const File* linked=nullptr);
    void resolve(bool reader);
    void changeScenes(const Uuid&,const SceneDocument*);
};
}