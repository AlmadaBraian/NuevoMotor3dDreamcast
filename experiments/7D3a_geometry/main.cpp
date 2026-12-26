#include <memory>
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include "lab.h"
#include <clipper2/clipper.h>
#include "scene/Spatial.h"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <numeric>
using namespace std;
namespace cl=Clipper2Lib;
using Clock=chrono::steady_clock;
double us(Clock::time_point t){return chrono::duration<double,micro>(Clock::now()-t).count();}
Ring clip(Ring r){
 for(auto edge=0;edge<4&&!r.empty();edge++){
  auto distance=[=](Pt p){return edge==0?p.x:edge==1?1-p.x:edge==2?p.y:1-p.y;};
  Ring next;
  Pt a=r.back();
  for(Pt b:r){
   double x=distance(a),y=distance(b);
   if((x<0)!=(y<0)){
    double t=x/(x-y);
    next.push_back({a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t});
   }
   if(y>=0)next.push_back(b);
   a=b;
  }
  r.swap(next);
 }
 return r;
}
List ears(Ring r,int variant){
 if(area(r)<0)reverse(r.begin(),r.end());
 if(variant)rotate(r.begin(),r.begin()+1,r.end());
 List tris;
 while(r.size()>3){
  bool ok=false;
  for(size_t i=0;i<r.size();i++){
   size_t j=(i+1)%r.size(),k=(j+1)%r.size();
   Pt a=r[i],b=r[j],c=r[k];
   if(cross(a,b,c)<=0)continue;
   bool blocked=false;
   for(size_t l=0;l<r.size();l++)if(l!=i&&l!=j&&l!=k){
    Pt p=r[l];
    if(cross(a,b,p)>=0&&cross(b,c,p)>=0&&cross(c,a,p)>=0){blocked=true;break;}
   }
   if(!blocked){
    tris.push_back({a,b,c});r.erase(r.begin()+j);ok=true;break;
   }
  }
  if(!ok)throw runtime_error("no_ear");
 }
 tris.push_back(r);
 return tris;
}
bool rectangle(const Ring& r){
 if(r.size()!=4)return false;
 for(int i=0;i<4;i++)if(r[i].x!=r[(i+1)%4].x&&r[i].y!=r[(i+1)%4].y)return false;
 return true;
}
double rectArea(const Ring& r){
 auto a=r[0],b=r[2];
 return max(0.,min(1.,max(a.x,b.x))-max(0.,min(a.x,b.x)))*
        max(0.,min(1.,max(a.y,b.y))-max(0.,min(a.y,b.y)));
}
Out basic(const Input& x,string m){
 Out o;
 if(m=="A"){
  if(rectangle(x.s))o.a=rectArea(x.s);
  else {
   for(size_t i=0;i<x.s.size();i++)
    if(cross(x.s[i],x.s[(i+1)%x.s.size()],x.s[(i+2)%x.s.size()])*area(x.s)<0)
     throw runtime_error("concave");
   o.a=abs(area(clip(x.s)));
  }
  if(!x.h.empty())throw runtime_error("holes");
 }else{
  auto calc=[&](const Ring& p){
   double a=0;
   for(auto& r:ears(p,m=="B2"))a+=abs(area(clip(r)));
   return a;
  };
  o.a=calc(x.s);
  for(auto& r:x.h)o.a-=calc(r);
 }
 return o;
}
struct CData{
 double scale;
 cl::Paths64 s,h,e,prepared;
 cl::Path64 path(const Ring& r){
  cl::Path64 p;
  for(auto v:r){
   if(max(abs(v.x),abs(v.y))>1e15/scale)throw runtime_error("range");
   p.emplace_back(llround(v.x*scale),llround(v.y*scale));
  }
  if(!cl::IsPositive(p))reverse(p.begin(),p.end());
  return p;
 }
 CData(const Input& x,double d,bool pre):scale(d){
  s.push_back(path(x.s));
  for(auto& r:x.h)h.push_back(path(r));
  for(auto& r:x.e)e.push_back(path(r));
  if(pre&&!e.empty())prepared=cl::Union(e,cl::FillRule::NonZero);
 }
 Out one(int i,int j,bool pre){
  Out o;auto t=Clock::now();
  auto rule=cl::FillRule::NonZero;
  auto q=path(box(i,j,i+1.,j+1.));
  o.prep=us(t);
  t=Clock::now();
  cl::Paths64 support=cl::Intersect(s,{q},rule);
  if(!h.empty())support=cl::Difference(support,h,rule);
  if(!e.empty()){
   auto restricted=pre?cl::Intersect(support,prepared,rule):
                        cl::Intersect(support,cl::Union(e,rule),rule);
   o.r=cl::Area(restricted)/(scale*scale);
  }
  o.boolean=us(t);
  t=Clock::now();
  cl::PolyTree64 tree;
  cl::Clipper64 engine;engine.AddSubject(support);
  if(!engine.Execute(cl::ClipType::Union,rule,tree))throw runtime_error("tree");
  cl::Point64 center(llround((i+.5)*scale),llround((j+.5)*scale));
  using PR=cl::PointInPolygonResult;
  int found=0;
  auto walk=[&](auto&& self,const cl::PolyPath64& node)->void{
   for(size_t k=0;k<node.Count();k++){
    auto& p=*node.Child(k);
    if(!p.IsHole()){
     double a=abs(cl::Area(p.Polygon()));
     bool here=cl::PointInPolygon(center,p.Polygon())!=PR::IsOutside;
     for(size_t l=0;l<p.Count();l++){
      auto& hole=p.Child(l)->Polygon();
      a-=abs(cl::Area(hole));
      if(cl::PointInPolygon(center,hole)!=PR::IsOutside)here=false;
     }
     a/=scale*scale;
     if(a>0){o.a+=a;o.components.push_back(a);if(here){found++;o.central=a;}}
    }
    self(self,p);
   }
  };
  walk(walk,tree);
  if(found!=1)o.central=-1;
  o.parts=us(t);
  return o;
 }
};
struct Flags{int s,h,e;unsigned long long mask;};
Flags flags(const Input& x,Pt c={.5,.5}){
 Flags f{classify(x.s,c),-1,-1,0};
 for(auto& h:x.h)f.h=max(f.h,classify(h,c));
 for(size_t k=0;k<x.e.size();k++){
  int r=classify(x.e[k],c);f.e=max(f.e,r);
  if(r>=0)f.mask|=1ULL<<k;
 }
 return f;
}
Out run(const Input& x,const string& m){
 if(m=="A"||m=="B"||m=="B2")return basic(x,m);
 if(m=="C6"||m=="C9")return CData(x,m=="C6"?1e6:1e9,true).one(0,0,true);
#ifdef USE_BOOST
 if(m=="D")return boostLab(x);
#endif
#ifdef USE_CGAL
 if(m=="E")return cgalLab(x);
#endif
#ifdef USE_GEOS
 if(m=="F")return geosLab(x);
#endif
 throw runtime_error("unknown");
}
Ring readRing(){
 int n;cin>>n;if(!cin||n<3||n>10000)throw runtime_error("size");
 Ring p(n);for(auto& v:p)if(!(cin>>v.x>>v.y)||!isfinite(v.x)||!isfinite(v.y))throw runtime_error("input");
 return p;
}
void matrices(){
 for(double shift:{0.,1000000.,100000000.}){
  en::Entity a{},b{};a.id="a";b.id="b";b.parent="a";
  a.local.position={float(shift),-2,0};a.local.scale={2,3,1};
  b.local.position={.125f,.5f,0};
  en::Scene s("s",{a,b});
  en::Support v{};v.anchor="b";v.points={{0,0,0},{1,0,0},{1,1,1},{0,1,1}};
  auto w=en::evaluated(s,v);
  cout<<shift<<" "<<w.points[0][0]<<" "<<w.points[0][1]<<" "<<w.points[2][0]<<" "<<w.points[2][1]<<"\n";
 }
}

struct Record {int i,j,id;double p,r;int n;};
void bench(string m,string name,int count,int repeat,int stop){
 if(count<=0||count>100000||repeat<1||repeat>9)throw runtime_error("budget");
 int layers=name=="levels"?10:1;
 bool sparse=name=="sparse",many=name=="many";
 int width=sparse?1:10, height=sparse?1:10;
 Input tile{box(0,0,width,height),{},{}};
 if(name=="complex"){
  tile.s={{0,0},{10,0},{10,10},{7,10},{7,2.3},{3,2.3},{3,10},{0,10}};
  tile.h={box(.2,.1,2.6,4.5)};
  tile.e={box(1,1,5,5),box(2,1,6,4)};
 }
 if(many)for(int n=0;n<20;n++)tile.e.push_back(box(n*.4,.1+n*.2,n*.4+2,5+n*.2));
 int v=tile.s.size()+4*(tile.h.size()+tile.e.size());
 for(int rep=1;rep<=repeat;rep++){
  auto start=Clock::now();
  vector<Record> temp;
  temp.reserve(count);
  double prep=0,bo=0,ct=0,cp=0,checksum=0;
  int done=0;
  const bool pre=m!="C_local";
  for(int id=0;done<count&&(stop==0||done<stop);id++){
   auto t=Clock::now();
   Input in=tile; // repeated local geometry, independent surface contexts
   unique_ptr<CData> data;
   unique_ptr<PreparedSurface> geometry;
   if(m[0]=='C'){data=make_unique<CData>(in,1e6,pre);prep+=us(t);}
#ifdef USE_BOOST
   else if(m=="D"){geometry=boostPrepared(in);prep+=geometry->preparation;}
#endif
#ifdef USE_CGAL
   else if(m=="E"){geometry=cgalPrepared(in);prep+=geometry->preparation;}
#endif
#ifdef USE_GEOS
   else if(m=="F"){geometry=geosPrepared(in);prep+=geometry->preparation;}
#endif
   else prep+=us(t);
   for(int z=0;z<height&&done<count&&(!stop||done<stop);z++)
   for(int x=0;x<width&&done<count&&(!stop||done<stop);x++){
    auto t1=Clock::now();
    auto f=flags(in,{x+.5,z+.5});
    ct+=us(t1);
    checksum+=f.s+f.h+f.e;
    Out o;
    if(data){o=data->one(x,z,pre);prep+=o.prep;bo+=o.boolean;cp+=o.parts;}
    else if(geometry){o=geometry->one(x,z);prep+=o.prep;bo+=o.boolean;cp+=o.parts;}
    else{
     t1=Clock::now();Input local=in;
     auto moveRing=[&](Ring& r){for(auto& p:r){p.x-=x;p.y-=z;}};
     moveRing(local.s);for(auto& r:local.h)moveRing(r);for(auto& r:local.e)moveRing(r);
     o=run(local,m);
     if(m=="D"||m=="E"||m=="F"){
      prep+=o.prep;bo+=o.boolean;cp+=o.parts;
     }else bo+=us(t1);
    }
    checksum+=o.a+o.r;
    if(o.a>0&&o.a>=.75)temp.push_back({x+(id/layers)*(sparse?1000:10),z,id,o.a,o.r,int(o.components.size())});
    done++;
   }
  }
  auto elapsed=us(start);
  vector<Record> published;
  if(done==count)published.swap(temp);
  PROCESS_MEMORY_COUNTERS pm{};GetProcessMemoryInfo(GetCurrentProcess(),&pm,sizeof(pm));
  cout<<m<<","<<name<<","<<rep<<","<<count<<","<<done<<","<<published.size()<<","<<(done+width*height-1)/(width*height)<<","<<v<<","<<tile.h.size();
  cout<<","<<tile.e.size()<<","<<prep<<","<<elapsed<<","<<bo<<","<<ct<<","<<cp<<","<<published.size()*sizeof(Record)<<","<<(temp.capacity()+published.capacity())*sizeof(Record)<<","<<pm.WorkingSetSize<<","<<pm.PeakWorkingSetSize<<","<<checksum<<","<<(done==count?"complete":"cancelled")<<"\n";
 }
}
int main(int argc,char**argv){
 cout<<setprecision(17);
 if(argc==2){matrices();return 0;}
 if(argc==6){bench(argv[1],argv[2],stoi(argv[3]),stoi(argv[4]),stoi(argv[5]));return 0;}
 string id,m;
 while(cin>>id>>m){
  Input in;in.s=readRing();
  for(auto v:{&in.h,&in.e}){
   int n;cin>>n;if(n<0||n>63)return 2;
   while(n--)v->push_back(readRing());
  }
  cout<<id<<" "<<m<<" ";
  try{
   auto f=flags(in);auto o=run(in,m);
   cout<<o.a<<" "<<o.r<<" "<<o.central<<" "<<f.s<<" "<<f.h<<" "<<f.e<<" "<<f.mask;
   sort(o.components.begin(),o.components.end());
   for(double a:o.components)cout<<" "<<a;
   cout<<"\n";
  }catch(const exception& e){cout<<"error "<<e.what()<<"\n";}
 }
}
