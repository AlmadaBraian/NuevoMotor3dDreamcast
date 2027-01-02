#include "lab.h"
#include <geos_c.h>
#include <memory>
#include <chrono>
struct Api{
 GEOSContextHandle_t ctx=GEOS_init_r();
 ~Api(){GEOS_finish_r(ctx);}
};
static Api api;
using Clock=std::chrono::steady_clock;
static double elapsed(Clock::time_point t){return std::chrono::duration<double,std::micro>(Clock::now()-t).count();}
using G=GEOSGeometry;
struct Destroy{void operator()(G* p)const{GEOSGeom_destroy_r(api.ctx,p);}};
using Owned=std::unique_ptr<G,Destroy>;
static Owned checked(G* p){if(!p)throw std::runtime_error("GEOS");return Owned(p);}
static Owned poly(const Ring& r){
 auto h=api.ctx;
 auto seq=GEOSCoordSeq_create_r(h,r.size()+1,2);
 for(size_t i=0;i<=r.size();i++){
  Pt p=r[i%r.size()];GEOSCoordSeq_setXY_r(h,seq,i,p.x,p.y);
 }
 auto ring=checked(GEOSGeom_createLinearRing_r(h,seq));
 return checked(GEOSGeom_createPolygon_r(h,ring.release(),nullptr,0));
}
static double measure(const G* g){
 double a;if(!GEOSArea_r(api.ctx,g,&a))throw std::runtime_error("area");
 return a;
}
static void visit(const G* g,const G* c,Out& o,int& hits){
 auto h=api.ctx;
 int type=GEOSGeomTypeId_r(h,g);
 if(type==GEOS_POLYGON){
  double a=measure(g);
  if(a>0){
   o.components.push_back(a);o.a+=a;
   if(GEOSCovers_r(h,g,c)==1){hits++;o.central=a;}
  }
 }else if(type==GEOS_MULTIPOLYGON||type==GEOS_GEOMETRYCOLLECTION)
  for(int i=0;i<GEOSGetNumGeometries_r(h,g);i++)visit(GEOSGetGeometryN_r(h,g,i),c,o,hits);
}
class GeosSurface final:public PreparedSurface {
 Owned surface;
 std::vector<Owned> holes;
 Owned exclusions;
public:
 explicit GeosSurface(const Input& in){
  auto t=Clock::now();surface=poly(in.s);
  for(auto& r:in.h)holes.push_back(poly(r));
  for(auto& r:in.e){
   auto next=poly(r);
   if(exclusions)exclusions=checked(GEOSUnion_r(api.ctx,exclusions.get(),next.get()));
   else exclusions=std::move(next);
  }
  preparation=elapsed(t);
 }
 Out one(double x,double y)override{
  auto h=api.ctx;auto t=Clock::now();auto cell=poly(box(x,y,x+1,y+1));
  auto c=checked(GEOSGeom_createPointFromXY_r(h,x+.5,y+.5));
  Out o;o.prep=elapsed(t);
  t=Clock::now();auto p=checked(GEOSIntersection_r(h,surface.get(),cell.get()));
  for(auto& r:holes)p=checked(GEOSDifference_r(h,p.get(),r.get()));
  Owned restricted;if(exclusions)restricted=checked(GEOSIntersection_r(h,exclusions.get(),p.get()));
  o.boolean=elapsed(t);
  t=Clock::now();int hits=0;visit(p.get(),c.get(),o,hits);
  if(hits!=1)o.central=-1;
  if(restricted)o.r=measure(restricted.get());
  o.parts=elapsed(t);return o;
 }
};
std::unique_ptr<PreparedSurface> geosPrepared(const Input& in){return std::make_unique<GeosSurface>(in);}
Out geosLab(const Input& in){auto p=geosPrepared(in);auto o=p->one(0,0);o.prep+=p->preparation;return o;}
