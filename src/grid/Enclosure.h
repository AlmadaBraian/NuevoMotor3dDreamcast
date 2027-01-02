#pragma once
#include <algorithm>
#include <cmath>

namespace en::grid::detail {
// Outward rounding after each elementary operation, including near zero.
using Real=long double;
struct Range { Real lo,hi; };
inline Real down(Real x) { return std::nextafter(x,-HUGE_VALL); }
inline Real up(Real x) { return std::nextafter(x,HUGE_VALL); }
inline Range operator+(Range a,Range b) { return {down(a.lo+b.lo),up(a.hi+b.hi)}; }
inline Range operator-(Range a) { return {-a.hi,-a.lo}; }
inline Range operator*(Range a,Range b) {
    auto bounds=std::minmax({a.lo*b.lo,a.lo*b.hi,a.hi*b.lo,a.hi*b.hi});
    return {down(bounds.first),up(bounds.second)};
}
inline Range quotient(Range a,Real s) { return {down(a.lo/s),up(a.hi/s)}; }
inline Range exact(Real x) { return {x,x}; }
inline Range series(Range x,bool sine) {
    Range term=sine ? x : exact(1), total=term;
    for (int n=sine?3:2;n<=40;n+=2) {
        term=quotient(-term*x*x,n*(n-1));
        total=total+term;
    }
    // |x| <= pi. First omitted term <= 3.142^41/41! < 1e-29.
    return total+Range{-1e-29L,1e-29L};
}
inline Range radians(Real d) {
    constexpr Real pi=3.141592653589793238462643383279502884L;
    return quotient(exact(d)*Range{down(pi),up(pi)},180);
}
} // namespace en::grid::detail
