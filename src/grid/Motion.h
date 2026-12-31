#pragma once
#include "Access.h"
#include <set>
#include <memory>
namespace en::grid {
enum class Contact { Certified, Incompatible, Indeterminate };
// Geometric contact only. The walker, clearance and exclusions are separate.
Contact edgeContact(const Prepared&,size_t,const Prepared&,size_t);
struct Walker {
    double radius,height,slope,orthogonal,diagonal;
    bool eight,join;
    std::set<Uuid> isolated;
};
// Continuous motion owns a prepared snapshot, never a tactical cell or graph.
struct Network;
class Exploration {
    struct State;
    std::unique_ptr<State> state;
public:
    Exploration(const std::vector<Prepared>&,const Walker&);
    Exploration(const Exploration&);
    ~Exploration();
    bool place(const Uuid&,double x,double z);
    bool resume(const Address&,const Network&);
    std::optional<Address> entry(const Network&)const;
    bool move(double dx,double dz);
    Point position()const;
    Uuid surface()const;
    std::string message()const;
};
struct Step {
    Address to;
    double cost;
    std::optional<Point> seam;
};
struct Place { Point position; std::vector<Step> edges; Center3 center; };
enum class SlopeState { Within, Exceeds, Uncertified };
struct SlopeCheck {
    SlopeState state=SlopeState::Uncertified;
    std::optional<double> displayDegrees;
    double maximum=0;
};
struct Junction {
    Point origin{},middle{};
    bool level=false;
    bool canAlign=false;
    size_t passages=0;
    std::set<std::string> obstacles;
};
struct Network {
    std::map<Uuid,SlopeCheck> slopes;
    std::map<Address,Place> places;
    std::map<Address,std::string> refused;
    std::map<std::pair<Uuid,Uuid>,Junction> junctions;
    std::map<Uuid,std::set<std::string>> issues;
    std::string unavailable;
    double minimumCost=0;
    std::set<Address> reachable(const Address&) const;
    std::vector<Address> route(const Address&,const Address&) const;
    const Step* edge(const Address&,const Address&) const;
};
Network buildNetwork(const std::vector<Prepared>&,const Generation&,const AccessMap&,const Walker&,const std::atomic_bool&);
}
