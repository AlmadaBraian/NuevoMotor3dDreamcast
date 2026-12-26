#include "Precision.h"
#include "Enclosure.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace en::grid {
namespace {
using namespace detail;
// Unsigned multiples of 2^-1074, little endian. 2098 bits for a finite
// binary64 plus 63 for the largest trial divisor and one carry.
static_assert(std::numeric_limits<double>::is_iec559 && sizeof(double)==8);
using Bits = std::array<std::uint32_t,68>;
Bits magnitude(double x, int shift=0) {
    Bits a{};
    int e;
    auto mantissa = std::uint64_t(std::ldexp(std::frexp(std::abs(x),&e),53));
    for (int bit=e+1021+shift; mantissa; ++bit, mantissa>>=1)
        if (mantissa&1) a[bit/32] |= std::uint32_t(1)<<(bit%32);
    return a;
}
bool less(const Bits& a,const Bits& b) {
    return std::lexicographical_compare(a.rbegin(),a.rend(),b.rbegin(),b.rend());
}
void accumulate(Bits& a,const Bits& b,bool subtract) {
    std::uint64_t carry=subtract;
    for (size_t i=0;i<a.size();++i) {
        carry += std::uint64_t(a[i]) + (subtract ? ~b[i] : b[i]);
        a[i]=std::uint32_t(carry);
        carry>>=32;
    }
}
AxisIndex divide(double p,double o,double side) {
    if (!std::isfinite(p)) return {Issue::InvalidInput,{}};
    const bool negative=p<o;
    Bits a=magnitude(p), b=magnitude(o);
    if (less(a,b)) a.swap(b);
    accumulate(a,b,std::signbit(p)==std::signbit(o));
    std::uint64_t q=0;
    for (int k=63;k>=0;--k) {
        auto trial=magnitude(side,k);
        if (!less(a,trial)) {
            q |= std::uint64_t(1)<<k;
            accumulate(a,trial,true);
        }
    }
    constexpr auto limit=std::uint64_t(1)<<63;
    if (q>=limit) {
        if (negative && q==limit && a==Bits{}) return {Issue::None,INT64_MIN};
        return {Issue::UnsafeConversion,{}};
    }
    auto integer=std::int64_t(q);
    return {Issue::None,negative ? -integer-(a!=Bits{}) : integer};
}

AxisIndex decide(Range r) {
    if (!std::isfinite(r.lo)||!std::isfinite(r.hi)) return {Issue::Unrepresentable,{}};
    if (r.lo>=0x1p63L || r.hi< -0x1p63L) return {Issue::UnsafeConversion,{}};
    if (std::floor(r.lo)!=std::floor(r.hi)) return {Issue::Uncertain,{}};
    return {Issue::None,std::int64_t(std::floor(r.lo))};
}
} // namespace

Position verifiedIndex(const Context& c,Horizontal p) {
    auto o=c.origin();
    auto s=c.side(), d=c.signedDegrees();
    if (d==0) return {divide(p.x,o.x,s),divide(p.z,o.z,s)};
    if (d==90) return {divide(p.z,o.z,s),divide(o.x,p.x,s)};
    if (d==180) return {divide(o.x,p.x,s),divide(o.z,p.z,s)};
    if (d==-90) return {divide(o.z,p.z,s),divide(p.x,o.x,s)};
    if (!std::isfinite(p.x)||!std::isfinite(p.z))
        return {{Issue::InvalidInput,{}},{Issue::InvalidInput,{}}};
    if (p.x==o.x && p.z==o.z) return {{Issue::None,0},{Issue::None,0}};
    auto t=radians(d);
    auto x=exact(p.x)+exact(-o.x), z=exact(p.z)+exact(-o.z);
    auto a=series(t,false), b=series(t,true);
    return {decide(quotient(x*a+z*b,s)),decide(quotient(z*a+(-x)*b,s))};
}

std::optional<Horizontal> Nominal::localOffsets() const {
    constexpr auto bound=std::int64_t(1)<<52;
    if (whole.i < -bound || whole.i >= bound || whole.j < -bound || whole.j >= bound)
        return {};
    const double a=whole.i+fraction, b=whole.j+fraction, s=frame.side();
    Horizontal p{a*s,b*s};
    if (!std::isfinite(p.x)||!std::isfinite(p.z)||
        s<std::ldexp(std::numeric_limits<double>::min(),54)||
        std::fma(a,s,-p.x)!=0||std::fma(b,s,-p.z)!=0) return {};
    return p;
}

std::optional<DisplayPoint> display(const Nominal& n) {
    Real d=n.frame.signedDegrees(), t=d*std::acos(-1.L)/180;
    Real a=d==0?1:d==180?-1:std::abs(d)==90?0:std::cos(t);
    Real b=d==0||d==180?0:d==90?1:d==-90?-1:std::sin(t);
    Real u=n.whole.i+.5L, v=n.whole.j+.5L;
    DisplayPoint p{n.frame.origin().x+n.frame.side()*(u*a-v*b),
                   n.frame.origin().z+n.frame.side()*(v*a+u*b)};
    if (!std::isfinite(p.x)||!std::isfinite(p.z)) return {};
    return p;
}
} // namespace en::grid
