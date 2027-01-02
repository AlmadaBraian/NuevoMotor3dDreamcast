#include "lab.h"
#ifdef CGAL_EXACT
#include <CGAL/boost_mp.h>
#include <CGAL/Exact_predicates_exact_constructions_kernel.h>
#else
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#endif
#include <CGAL/Polygon_set_2.h>
#include <chrono>
using Clock=std::chrono::steady_clock;
static double elapsed(Clock::time_point t){return std::chrono::duration<double,std::micro>(Clock::now()-t).count();}
#ifdef CGAL_EXACT
using K=CGAL::Exact_predicates_exact_constructions_kernel;
#else
using K=CGAL::Exact_predicates_inexact_constructions_kernel;
#endif
using Poly=CGAL::Polygon_2<K>;
using Region=CGAL::Polygon_with_holes_2<K>;
using Set=CGAL::Polygon_set_2<K>;
static Poly poly(const Ring& r){
 Poly p;for(auto v:r)p.push_back(K::Point_2(v.x,v.y));
 if(p.is_clockwise_oriented())p.reverse_orientation();
 return p;
}
static Out measure(const Set& s){
 std::vector<Region> regions;
 s.polygons_with_holes(std::back_inserter(regions));
 Out o;int hits=0;
 for(auto& r:regions){
  auto a=r.outer_boundary().area();
  K::Point_2 c(.5,.5);
  bool central=!r.outer_boundary().has_on_unbounded_side(c);
  for(auto j=r.holes_begin();j!=r.holes_end();++j){
   a+=j->area();if(!j->has_on_unbounded_side(c))central=false;
  }
  auto val=CGAL::to_double(a);o.a+=val;o.components.push_back(val);
  if(central){hits++;o.central=val;}
 }
 if(hits!=1)o.central=-1;
 return o;
}
class CgalSurface final:public PreparedSurface {
 Poly surface;
 std::vector<Poly> holes;
 Set exclusions;
public:
 explicit CgalSurface(const Input& in){
  auto t=Clock::now();surface=poly(in.s);
  for(auto& h:in.h)holes.push_back(poly(h));
  for(auto& x:in.e)exclusions.join(poly(x));
  preparation=elapsed(t);
 }
 Out one(double x,double y)override{
  auto t=Clock::now();Poly cell=poly(box(x,y,x+1,y+1));
  Out o;o.prep=elapsed(t);
  t=Clock::now();Set p(surface);p.intersection(cell);for(auto& h:holes)p.difference(h);
  o.boolean=elapsed(t);
  t=Clock::now();Out measured=measure(p);
  o.a=measured.a;o.central=measured.central;o.components=std::move(measured.components);
  if(!exclusions.is_empty()){Set restricted=exclusions;restricted.intersection(p);o.r=measure(restricted).a;}
  o.parts=elapsed(t);return o;
 }
};
std::unique_ptr<PreparedSurface> cgalPrepared(const Input& in){return std::make_unique<CgalSurface>(in);}
Out cgalLab(const Input& in){auto p=cgalPrepared(in);auto o=p->one(0,0);o.prep+=p->preparation;return o;}
