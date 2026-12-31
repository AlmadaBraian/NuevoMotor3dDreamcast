#include "Scene.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <stdexcept>

namespace en {
namespace {
void require(bool valid){
    if(!valid)throw std::invalid_argument("Posición construida fuera del dominio exacto o de sus límites");
}
double add(double a,double b){
    double sum=a+b,z=sum-a;
    require(std::isfinite(sum)&&(a-(sum-z))+(b-z)==0);
    return sum;
}
void append(ConstructionPosition& p,Term term){
    auto& v=term.vector;
    if(term.turns.size()==1){
        int k=term.turns[0].axis;
        p.base[k]=add(p.base[k],v[k]);v[k]=0;
    }
    if(v==Point{})return;
    if(term.turns.empty()){
        for(int i=0;i<3;i++)p.base[i]=add(p.base[i],v[i]);
        return;
    }
    auto it=std::lower_bound(p.terms.begin(),p.terms.end(),term,[](auto& a,auto& b){return a.turns<b.turns;});
    if(it!=p.terms.end()&&it->turns==term.turns){
        for(int i=0;i<3;i++)it->vector[i]=add(it->vector[i],v[i]);
        if(it->vector==Point{})p.terms.erase(it);
    }else{
        require(p.terms.size()<64);
        p.terms.insert(it,std::move(term));
    }
}
}
std::string exactDecimal(double n){
    require(std::isfinite(n)&&std::abs(n)<=1e9);
    if(n==0)return "0";
    // Print the exact binary value, not a shortest round-trip approximation.
    char buf[1152];
    auto r=std::to_chars(buf,buf+sizeof(buf),n,std::chars_format::fixed,1074);
    require(r.ec==std::errc());
    auto last=r.ptr;
    while(last>buf&&last[-1]=='0')--last;
    if(last>buf&&last[-1]=='.')--last;
    require(last-buf<=256);
    return {buf,last};
}
ConstructionPosition positionOf(const Transform& t,Point q){
    ConstructionPosition p;
    if(t.constructed)p=*t.constructed;
    else for(int k=0;k<3;k++)p.base[k]=t.position[k];
    for(int k=0;k<3;k++){
        double d=add(q[k],-p.pivot[k]);
        q[k]=d*t.scale[k];
        require(std::isfinite(q[k])&&std::fma(d,double(t.scale[k]),-q[k])==0);
    }
    p.pivot={};
    Term term{{},q};
    for(int k=0;k<3;k++){
        double a=std::remainder(t.rotationDegrees[k],360.);
        if(!a)continue;
        if(term.turns.empty()&&std::remainder(a,90.)==0){
            auto& v=term.vector;
            for(int j=0;j<(int(a/90)+4)%4;j++){
                auto x=v[(k+1)%3];v[(k+1)%3]=-v[(k+2)%3];v[(k+2)%3]=x;
            }
        }else term.turns.push_back({k,a});
    }
    append(p,std::move(term));
    return p;
}
Point estimate(const ConstructionPosition& p){
    Point v=p.base;
    for(auto& term:p.terms){
        auto q=term.vector;
        for(auto turn:term.turns){
            int i=(turn.axis+1)%3,j=(turn.axis+2)%3;
            double a=turn.degrees*std::acos(-1.)/180.,x=q[i],y=q[j];
            q[i]=x*std::cos(a)-y*std::sin(a);q[j]=x*std::sin(a)+y*std::cos(a);
        }
        for(int k=0;k<3;k++)v[k]+=q[k];
    }
    return v;
}
void refreshPosition(Transform& t){
    if(!t.constructed)return;
    auto& p=*t.constructed;
    require(p.terms.size()<=64);
    auto validate=[](Point v){for(double d:v)exactDecimal(d);};
    validate(p.base);validate(p.pivot);
    for(size_t i=0;i<p.terms.size();i++){
        auto& term=p.terms[i];
        require(!term.turns.empty()&&term.turns.size()<=8&&term.vector!=Point{});
        require(!i||p.terms[i-1].turns<term.turns);
        validate(term.vector);
        int prev=-1;
        for(auto a:term.turns){
            require(a.axis>=0&&a.axis<3&&a.axis!=prev&&std::abs(a.degrees)<=180&&a.degrees!=0);
            exactDecimal(a.degrees);prev=a.axis;
        }
        if(term.turns.size()==1)require(term.vector[prev]==0);
    }
    auto value=estimate(positionOf(t,{}));
    for(int k=0;k<3;k++){
        require(std::isfinite(value[k])&&std::abs(value[k])<=9999);
        t.position[k]=float(value[k]);
    }
}
void translateTo(Transform& t,Vec3 desired){
    if(t.constructed){
        auto& p=*t.constructed;
        for(int k=0;k<3;k++)p.base[k]=add(p.base[k],double(desired[k])-t.position[k]);
        refreshPosition(t);
    }else t.position=desired;
}
bool constructedScene(const Scene& scene){
    for(auto& e:scene.entities())if(e.local.constructed)return true;
    return false;
}
}
