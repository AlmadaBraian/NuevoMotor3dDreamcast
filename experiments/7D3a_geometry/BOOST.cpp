#include "lab.h"
#include <chrono>
#include <boost/geometry/algorithms/area.hpp>
#include <boost/geometry/algorithms/covered_by.hpp>
#include <boost/geometry/algorithms/correct.hpp>
#include <boost/geometry/algorithms/difference.hpp>
#include <boost/geometry/algorithms/intersection.hpp>
#include <boost/geometry/algorithms/union.hpp>
#include <boost/geometry/geometries/multi_polygon.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/polygon.hpp>
namespace bg=boost::geometry;
using Clock=std::chrono::steady_clock;
static double elapsed(Clock::time_point t){return std::chrono::duration<double,std::micro>(Clock::now()-t).count();}
using P=bg::model::d2::point_xy<double>;
using Poly=bg::model::polygon<P>;
using Multi=bg::model::multi_polygon<Poly>;
static Poly poly(const Ring& r){
 Poly p; for(auto v:r)p.outer().emplace_back(v.x,v.y);
 bg::correct(p);return p;
}
class BoostSurface final:public PreparedSurface {
 Poly surface;
 std::vector<Poly> holes;
 Multi exclusions;
public:
 explicit BoostSurface(const Input& in){
  auto t=Clock::now();surface=poly(in.s);
  for(auto& h:in.h)holes.push_back(poly(h));
  for(auto& x:in.e){
   auto p=poly(x);
   if(exclusions.empty())exclusions.push_back(std::move(p));
   else {Multi q;bg::union_(exclusions,p,q);exclusions.swap(q);}
  }
  preparation=elapsed(t);
 }
 Out one(double x,double y)override{
  auto t=Clock::now();auto cell=poly(box(x,y,x+1,y+1));
  Out o;o.prep=elapsed(t);
  t=Clock::now();Multi p;bg::intersection(surface,cell,p);
  for(auto& h:holes){Multi q;bg::difference(p,h,q);p.swap(q);}
  if(!exclusions.empty()){Multi q;bg::intersection(p,exclusions,q);o.r=bg::area(q);}
  o.boolean=elapsed(t);
  t=Clock::now();int hits=0;
  for(auto& a:p){double v=bg::area(a);if(v<=0)continue;o.components.push_back(v);o.a+=v;if(bg::covered_by(P(x+.5,y+.5),a)){hits++;o.central=v;}}
  if(hits!=1)o.central=-1;o.parts=elapsed(t);return o;
 }
};
std::unique_ptr<PreparedSurface> boostPrepared(const Input& in){return std::make_unique<BoostSurface>(in);}
Out boostLab(const Input& in){auto p=boostPrepared(in);auto o=p->one(0,0);o.prep+=p->preparation;return o;}
