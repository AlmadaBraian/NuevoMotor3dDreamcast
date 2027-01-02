#include "grid/Grid.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace en::grid;

int main() {
    std::cout << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const double origin : {0., .1, .25, .5, 1.1, 10.1}) {
        const auto effective = resolve({Settings{1,origin,0,0,Policy::Minimum,.75}},
                                       Declaration::inherited());
        if (!effective.context) return 2;
        for (int i = -10; i < 10; ++i) {
            const auto p = center(*effective.context,{i,0});
            std::cout << "center " << origin << ' ' << i;
            if (p) std::cout << ' ' << p->x << ' ' << p->z;
            std::cout << '\n';
        }
    }
    for (const double angle : {-.1,-10.1,0.,90.,180.,270.,360.,-90.,-360.,-1.,
                               std::nextafter(-1.,0.),359.}) {
        const auto effective = resolve({Settings{1,0,0,angle,Policy::Minimum,.75}},
                                       Declaration::inherited());
        std::cout << "angle " << angle;
        if (effective.context) std::cout << ' ' << effective.context->degrees();
        else if (effective.state != Resolution::Unevaluable) return 3;
        std::cout << '\n';
    }
}
