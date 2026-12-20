#include "store/SceneCodec.h"
#include <QCoreApplication>
#include <QDir>
#include <QTemporaryDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>
#include <iostream>
using namespace en;
static void overwrite(QString path,QByteArray bytes){
    QFile f(path);check(f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size());
}
int main(int argc,char** argv)try{
    QCoreApplication app(argc,argv);
    QTemporaryDir t;check(t.isValid());
    int failures=0;
    for(QString test:{"journal","old","link"}){
        auto root=t.path()+"/"+test,cat=root+"/Catalog";
        Store::create(root,"Inicial");Store::create(cat,"Objetos",true);
        Store s;s.open(root);
        auto project=read(root+"/project.json");
        QString target;
        const QByteArray marker="evidencia externa";
        s.checkpoint=[&](QString phase){
            if(test=="link" && phase=="prepared"){
                target=cat+"/catalog.json";overwrite(target,marker);
            }
            if(phase!="published")return;
            if(test=="journal")target=root+"/journal.json";
            if(test=="old")target=root+"/"+QDir(root).entryList({"*.next.old"},QDir::Files).at(0);
            if(test=="journal"||test=="old")overwrite(target,marker);
        };
        bool failed=false;
        try{
            if(test=="link")s.link(cat);
            else s.save("Modificado");
        }catch(const std::exception&){failed=true;}
        bool ok=failed&&QFile::exists(target)&&read(target)==marker&&QFile::exists(root+"/journal.json")
            && (test!="link"||read(root+"/project.json")==project);
        std::cout<<test.toStdString()<<" "<<(ok?"protected":"FAILED")<<std::endl;
        failures+=!ok;
    }
    {
        auto root=t.path()+"/state";
        Store::create(root,"Estado");
        Store s;s.open(root);
        s.checkpoint=[](QString phase){if(phase=="prepared")throw std::runtime_error("corte");};
        try{s.save("Prueba");}catch(const std::exception&){}
        bool ok=!s.manifest.state.writable&&!s.project.writable;
        std::cout<<"permission-state "<<(ok?"protected":"FAILED")<<std::endl;
        failures+=!ok;
    }
    return failures;
}catch(std::exception& e){std::cerr<<e.what();return 10;}
