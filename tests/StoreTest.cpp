#include "store/Store.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <iostream>
using namespace en;
static void ok(bool value){if(!value)throw std::runtime_error("Comprobación fallida");}
template<class F> void fails(F fn){try{fn();}catch(...){return;}ok(false);}
static QByteArray bytes(QString p){
    QFile f(p);ok(f.open(QIODevice::ReadOnly));return f.readAll();
}
static void put(QString p,QByteArray b){
    QFile f(p);ok(f.open(QIODevice::WriteOnly));ok(f.write(b)==b.size());
}
static void add(Store& s,QString path){
    QMap<QString,QByteArray> data;
    auto m=readGltf(path,s.project.catalogs[1].id,&data);
    s.publish(m,path,data);
}
static void example(QString root){
    Store::create(root,"Puerto nocturno");
    Store s;s.open(root);
    Store::create(root+"/Puerto","Puerto",true);
    s.link(root+"/Puerto");
    add(s,MODELS_DIR "/Faro.gltf");
    add(s,MODELS_DIR "/Faro.glb");
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    if(argc==2){example(argv[1]);return 0;}
    QTemporaryDir tmp;ok(tmp.isValid());
    auto root=tmp.path()+"/Project",internal=root+"/Assets",ext=tmp.path()+"/Shared",doc=root+"/project.json";
    Uuid project,catalog;
    Resource first;
    auto path=tmp.path()+"/Faro.gltf";
    for(QString name:{"Faro.gltf","Faro.bin","Faro.glb","Mosaico.png"})
        ok(QFile::copy(QString(MODELS_DIR "/")+name,tmp.path()+"/"+name));
    Store::create(root,"Proyecto");
    fails([&]{Store::create(root,"Otro");});
    {
        Store s;s.open(root);project=s.project.id;
        ok(s.project.catalogs.at(0).id==sample::catalog && !s.project.catalogs[0].writable);
        Store::create(internal,"Interno",true);Store::create(ext,"Externo",true);
        s.link(internal);s.link(ext);catalog=s.project.catalogs[1].id;
        fails([&]{s.link(ext,catalog);});
        s.save("Prueba");
        add(s,path);add(s,tmp.path()+"/Faro.glb");add(s,path);
        auto& resources=s.project.catalogs[1].resources;
        first=resources.at(0);
        ok(resources.size()==3 && first.ref.resource!=resources[2].ref.resource);
        ok(first.mapping.size()>19 && first.originals.size()==3);
        auto before=bytes(doc);
        Store second;second.open(root);ok(!second.project.writable && !second.project.catalogs[1].writable);
        fails([&]{second.save("Otro");});fails([&]{add(second,path);});
        ok(bytes(doc)==before);
        for(auto& [k,v]:first.originals){
            auto file=tmp.path()+"/"+QString::fromStdString(k);
            ok(bytes(file)==bytes(internal+"/"+QString::fromStdString(first.ref.resource)+"/original/"+QString::fromStdString(k)));
            ok(QFile::remove(file));
        }
    }
    auto bundle=internal+"/"+QString::fromStdString(first.ref.resource);
    auto image=bundle+"/original/Mosaico.png";
    auto saved=bytes(image);
    {
        Store r;r.open(root,true);
        ok(r.project.id==project && !r.project.writable && r.project.catalogs.size()==3);
        auto& c=r.project.catalogs[1];ok(c.resources.size()==3 && c.id==catalog);
        auto& x=c.resources[0];ok(x.ref.resource==first.ref.resource && x.mapping.size()==first.mapping.size());
        for(auto& [k,v]:x.mapping) ok(v.local==first.mapping.at(k).local && v.parent==first.ref.resource);
        ok(Store::rebuild(bundle,x)->nodes[0].id.local==first.preview->nodes[0].id.local);
    }
    for(int i:{0,1}){
        if(i)put(image,"alterada");else ok(QFile::remove(image));
        Store r;r.open(root);ok(!r.project.catalogs[1].diagnostic.empty() && r.project.catalogs[1].resources.size()==2);
    }
    put(image,saved);
    ok(QDir().rename(ext,ext+"2"));
    {
        Store s;s.open(root);ok(!s.project.catalogs[2].readable);
        s.link(ext+"2",s.project.catalogs[2].id);
        ok(s.project.catalogs[2].readable);
    }
    auto resourceDoc=bundle+"/resource.json";
    auto resourceBytes=bytes(resourceDoc);
    put(resourceDoc,"{}");
    {Store s;s.open(root);ok(!s.project.catalogs[1].writable && s.project.catalogs[1].resources.size()==2);}
    put(resourceDoc,resourceBytes);
    auto good=bytes(doc);
    for(auto data:QList<QByteArray>{"{",QByteArray(good).insert(1,"\"na\\u006de\":null,")}){
        put(doc,data);fails([&]{Store s;s.open(root);});
    }
    put(doc,QByteArray(good).insert(1,"\"future\":null,"));
    {Store s;s.open(root);ok(!s.project.writable);fails([&]{s.save("No");});}
    put(doc,good);
    for(QString phase:{"prepared","publish","published"}){
        {Store s;s.open(root);
         s.checkpoint=[&](QString p){if(p==phase)throw std::runtime_error("fallo");};
         fails([&]{add(s,tmp.path()+"/Faro.glb");});}
        Store s;s.open(root);ok(s.project.catalogs[1].writable);
        ok(s.project.catalogs[1].resources.size()==(phase=="published"?4u:3u));
    }
    {Store s;s.open(root);
     s.checkpoint=[&](QString p){if(p=="publish")put(doc,QByteArray(good).replace("Prueba","Ajeno"));};
     fails([&]{s.save("Conflicto");});ok(bytes(doc).contains("Ajeno"));}
    {Store s;s.open(root);ok(!s.project.writable && QFileInfo::exists(root+"/journal.json"));}
    std::cout<<"Persistencia y recuperacion OK\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
