#pragma once
#include "scene/InstanceStyle.h"
#include <QCryptographicHash>
#include <QtEndian>
#include <cstring>

namespace en::mapping {
// Domain prefix, little-endian u32 counts/indices and binary32 values (+0 for both zeros).
inline std::string fingerprint(const Primitive& p,bool uv){
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(uv?QByteArray("EN-UV0-1"):QByteArray("EN-TOPO-1"));
    QByteArray bytes;
    auto word=[&](quint32 v){
        auto le=qToLittleEndian(v);bytes.append(reinterpret_cast<const char*>(&le),4);
        if(bytes.size()>=16384){hash.addData(bytes);bytes.clear();}
    };
    auto scalar=[&](float x){
        quint32 v=0;
        if(x!=0)std::memcpy(&v,&x,4);
        word(v);
    };
    word(quint32(p.vertices.size()));word(quint32(p.indices.size()));
    if(!uv)for(auto& vertex:p.vertices)for(float x:vertex.position)scalar(x);
    for(auto index:p.indices){
        if(uv)for(float x:p.vertices.at(index).uv)scalar(x);
        else word(index);
    }
    hash.addData(bytes);
    return "sha256:"+hash.result().toHex().toStdString();
}
inline CornerMap authored(const Primitive& p,Chart chart){
    return {fingerprint(p,false),fingerprint(p,true),std::move(chart)};
}
inline QString incompatibility(const Region& region,const CornerMap& uv){
    if(!region.unique())return "Varias primitivas indistinguibles";
    auto& p=*region.first;
    if(uv.chart.size()!=p.indices.size()/3||uv.topology!=fingerprint(p,false))
        return "Cambió la topología o la posición de los vértices";
    if(uv.sourceUV!=fingerprint(p,true))return "Cambiaron las UV de origen";
    return {};
}
}
