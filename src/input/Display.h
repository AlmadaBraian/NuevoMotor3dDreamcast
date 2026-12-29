#pragma once
#include <QJsonArray>
#include <QJsonObject>
#include <QRect>
#include <QSet>
#include <array>
#include <stdexcept>
namespace en {
struct ScreenProfile {
    QString name,platform;
    int width=1280,height=720,x=16,y=9,policy=0,refX=16,refY=9;
    std::array<int,8> margins{5,5,5,5,10,10,10,10};
    double aspect()const{return double(x)/y;}
    double pixel()const{return aspect()*height/width;}
    double scale(double ratio)const{
        double k=double(refX)/refY/ratio;
        switch(policy){case 1:return k;case 2:return std::max(1.,k);case 4:return std::min(1.,k);default:return 1;}
    }
    QRect frame(QSize size)const{
        auto fit=[](QRect r,double a){
            int w=std::min(r.width(),std::max(1,qRound(r.height()*a)));
            int h=std::min(r.height(),std::max(1,qRound(w/a)));
            return QRect(r.x()+(r.width()-w)/2,r.y()+(r.height()-h)/2,w,h);
        };
        auto r=fit(QRect(QPoint(),size),aspect());
        return policy==3?fit(r,double(refX)/refY):r;
    }
    QRect safe(QRect r,int i)const{
        return r.adjusted(qRound(r.width()*margins[i]/100.),qRound(r.height()*margins[i+1]/100.),
            -qRound(r.width()*margins[i+2]/100.),-qRound(r.height()*margins[i+3]/100.));
    }
    QJsonArray encode()const{
        QJsonArray a{name,platform,width,height,x,y,policy,refX,refY};for(int n:margins)a.append(n);return a;
    }
};
struct Displays {
    int active=-1;
    QList<ScreenProfile> list{{"CRT 4:3","Dreamcast · referencia",640,480,4,3,2},
        {"HD 16:9","Windows"},{"Full HD","Windows",1920,1080,16,9,3},
        {"16:10","Windows",1280,800,16,10,1},{"Panorámica","Windows",2520,1080,21,9,4}};
    QJsonObject encode()const{
        QJsonArray a;for(auto& p:list)a.append(p.encode());
        return {{"version",1},{"active",active},{"profiles",a}};
    }
    static Displays read(QJsonObject o){
        Displays d;d.active=o["active"].toInt(-2);d.list.clear();QSet<QString> names;
        auto check=[](bool b){if(!b)throw std::runtime_error("Perfil inválido. Revisá nombres únicos, formato, resolución y márgenes.");};
        for(auto v:o["profiles"].toArray()){
            auto a=v.toArray();check(a.size()==17);
            ScreenProfile p{a[0].toString(),a[1].toString(),a[2].toInt(),a[3].toInt(),a[4].toInt(),a[5].toInt(),a[6].toInt(),a[7].toInt(),a[8].toInt()};
            auto key=p.name.trimmed().toCaseFolded();
            check(!key.isEmpty()&&!names.contains(key)&&!p.platform.trimmed().isEmpty());names.insert(key);
            for(int n:{p.width,p.height,p.x,p.y,p.refX,p.refY})check(n>=1&&n<=16384);
            check(p.policy>=0&&p.policy<=4&&p.aspect()>=.1&&p.aspect()<=10&&p.refX*10>=p.refY&&p.refX<=10*p.refY);
            for(int i=0;i<8;++i){int n=a[9+i].toInt();check(n>=0&&n<=49);p.margins[i]=n;}
            d.list.append(p);
        }
        check(!d.list.empty()&&d.list.size()<=64&&d.active>=-1&&d.active<d.list.size()&&d.encode()==o);return d;
    }
};
}
