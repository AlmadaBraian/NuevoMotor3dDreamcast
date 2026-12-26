#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <memory>
struct Pt {double x,y;};
using Ring=std::vector<Pt>;
using List=std::vector<Ring>;
struct Input { Ring s; List h,e; };
struct Out {
 double a=0,r=0,central=-1;
 std::vector<double> components;
 double prep=0,boolean=0,parts=0;
};
inline Ring box(double x=0,double y=0,double u=1,double v=1){return {{x,y},{u,y},{u,v},{x,v}};}
inline double cross(Pt a,Pt b,Pt c){return (b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);}
inline double area(const Ring& r){
 double a=0;
 for(size_t i=2;i<r.size();++i)a+=cross(r[0],r[i-1],r[i]);
 return a/2;
}
inline int classify(const Ring& p,Pt c={.5,.5}){
 bool in=false;
 for(size_t i=0,j=p.size()-1;i<p.size();j=i++){
  auto a=p[j],b=p[i]; double d=cross(a,b,c);
  if(!d&&(c.x-a.x)*(c.x-b.x)<=0&&(c.y-a.y)*(c.y-b.y)<=0)return 0;
  if((a.y>c.y)!=(b.y>c.y)&&((d>0)==(b.y>a.y)))in=!in;
 }
 return in?1:-1;
}
Out geosLab(const Input&);
Out boostLab(const Input&);
Out cgalLab(const Input&);
struct PreparedSurface {
 virtual ~PreparedSurface()=default;
 virtual Out one(double x,double y)=0;
 double preparation=0;
};
std::unique_ptr<PreparedSurface> boostPrepared(const Input&);
std::unique_ptr<PreparedSurface> cgalPrepared(const Input&);
std::unique_ptr<PreparedSurface> geosPrepared(const Input&);
