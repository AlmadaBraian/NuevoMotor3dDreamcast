#include "grid/Grid.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace en::grid;
#define CHECK(...) do { if (!(__VA_ARGS__)) throw std::runtime_error(#__VA_ARGS__); } while (false)
static const auto inherit = Declaration::inherited();

static Context frame(double angle = 0, double x = 0, double z = 0, double side = 1) {
    ProjectSettings p{Settings{side,x,z,angle,Policy::Minimum,.75}};
    return resolve(p,inherit).context.value();
}

static void configuration() {
    auto p = ProjectSettings::fresh();
    const auto c = resolve(p, inherit).context.value();
    CHECK(c.side() == 1 && c.origin().x == 0 && c.origin().z == 0 && c.degrees() == 0);
    CHECK(c.policy() == Policy::Minimum && c.threshold() == .75);
    ProjectSettings old{};
    for (int version : {1,2}) {
        Declaration legacy{version,{},{}};
        CHECK(resolve(old, legacy).state == Resolution::Unresolved);
        CHECK(resolve(p,legacy).context == c);
        CHECK(legacy.sceneVersion == version && !legacy.mode && !old.general);
    }
    // Visual state belongs to the caller and cannot enter the effective context.
    struct EditorState { bool gridVisible, placementGuide; ProjectSettings project; };
    EditorState editor{false,true,p};
    const auto before = resolve(editor.project,inherit).context;
    editor.gridVisible = true;
    editor.placementGuide = false;
    CHECK(editor.gridVisible && !editor.placementGuide && resolve(editor.project,inherit).context == before);
    CHECK(resolve(p,{}).state == Resolution::Incomplete);
    CHECK(resolve(p,{4,Mode::Inherit,{}}).context == before);
    CHECK(resolve(p,{5,Mode::Inherit,{}}).state == Resolution::Unevaluable);
    CHECK(resolve(p,{3,Mode::Disabled,{}}).state == Resolution::Disabled);
    auto own = Declaration::customize(p);
    p.general->side = 2;
    CHECK(resolve(p,own).context == c && resolve(old,own).context == c);
    CHECK(resolve(p,inherit).context->side() == 2);
    own.own->x.reset();
    CHECK(resolve(p,own).state == Resolution::Incomplete);
    CHECK(resolve(old,Declaration::customize(old)).state == Resolution::Incomplete);
    CHECK(resolve(old,inherit).state == Resolution::Unresolved && !old.general);
    for (double bad : {0.,-1.,std::nan(""),HUGE_VAL}) {
        p.general->side = bad;
        CHECK(resolve(p,inherit).state == Resolution::Invalid);
    }
    p = ProjectSettings::fresh();
    for (double bad : {-1.,1.01,std::nan(""),HUGE_VAL}) {
        p.general->minimum = bad;
        CHECK(resolve(p,inherit).state == Resolution::Invalid);
    }
    p.general->minimum.reset();
    CHECK(resolve(p,inherit).state == Resolution::Incomplete);
    p.general->policy = Policy::Full;
    CHECK(!resolve(p,inherit).context.value().threshold());
    p.general->z = HUGE_VAL;
    CHECK(resolve(p,inherit).state == Resolution::Invalid);
    p.general->z = 0;
    p.general->degrees = std::nan("");
    CHECK(resolve(p,inherit).state == Resolution::Invalid);
    p.general->degrees = -1e-20;
    CHECK(resolve(p,inherit).state == Resolution::Unevaluable);
}

static void coordinates() {
    auto c = frame(0,4,-2,2);
    auto origin = project(c,{4,-2}).value();
    CHECK(origin.u == 0 && origin.v == 0);
    CHECK(locate(project(c,{9,-5}).value()) == Index{2,-2});
    CHECK(locate({-1,1}) == Index{-1,1});
    CHECK(locate({std::nextafter(-1.,-2.),std::nextafter(1.,0.)}) == Index{-2,0});
    CHECK(locate({std::nextafter(-1.,0.),std::nextafter(1.,2.)}) == Index{-1,1});
    CHECK(locate({std::nextafter(0.,-1.),0}) == Index{-1,0});
    for (auto a : {0,90,180,270}) {
        const auto d = frame(a);
        const auto p = center(d,{0,0}).value();
        CHECK(p.x == (a==0 || a==270 ? .5 : -.5));
        CHECK(p.z == (a<180 ? .5 : -.5));
        CHECK(locate(project(d,p).value()) == Index{0,0});
    }
    CHECK(project(frame(90),{-2,3})->u == 3 && project(frame(90),{-2,3})->v == 2);
    CHECK(project(frame(std::nextafter(90.,0.)),{1,0})->u != 0);
    auto rotated = center(frame(45),{0,0}).value();
    CHECK(std::abs(rotated.x) < 1e-15 && std::abs(rotated.z-std::sqrt(.5)) < 1e-15);
    CHECK(center(c,{-1,2})->x == 3 && center(c,{-1,2})->z == 3);
    CHECK(!project(c,{std::nan(""),1}) && !project(c,{1,HUGE_VAL}));
    CHECK(!locate({0,std::nan("")}) && !locate({HUGE_VAL,0}));
    CHECK(!locate({0x1p63,0}) && !locate({std::nextafter(-0x1p63,-HUGE_VAL),0}));
    CHECK(locate({-0x1p63,std::nextafter(0x1p63,0.)}) == Index{INT64_MIN,INT64_MAX-1023});
    CHECK(!center(c,{INT64_MAX,0}) && !center(c,{0,INT64_MIN}));
    CHECK(!center(frame(),{1LL<<52,0}) && center(frame(),{-(1LL<<52),0}));
    CHECK(!center(frame(0,1e20),{0,0}));
    CHECK(center(frame(0,1e8),{0,0})->x == 100000000.5);
    const double max = std::numeric_limits<double>::max();
    CHECK(!project(frame(0,max),{-max,0}) && !center(frame(0,0,0,max),{2,0}));
    CHECK(!project(frame(0,0,0,max),{-std::numeric_limits<double>::min(),0}));
}

static void identity() {
    CHECK(frame(-90) == frame(630) && frame(0) == frame(-720));
    CellKey a{{"p","s","a"},{-1,0},frame()};
    CHECK(a.identified());
    auto b = a;
    b.owner.surface = "b";
    CHECK(!(a == b));
    b = a; b.owner.project.clear();
    CHECK(!b.identified() && !(a == b));
    b = a; b.owner.scene = "s2";
    CHECK(!(a == b));
    b = a; b.index.j++;
    CHECK(!(a == b));
    CHECK(!(a.context == frame(0,0,0,std::nextafter(1.,2.))));
    auto p = ProjectSettings::fresh();
    CHECK(!(resolve(p,inherit,2).context == a.context));
    p.general->minimum = .5;
    CHECK(!(resolve(p,inherit).context == a.context));
    p.general->policy = Policy::Center;
    auto c = resolve(p,inherit).context;
    p.general->minimum.reset();
    CHECK(c == resolve(p,inherit).context && !(c == a.context));
}

int main() {
    configuration();
    coordinates();
    identity();
    std::cout << "configuration coordinates identity OK\n";
}
