#pragma once
// Private to the geometry adapter. No Boost types cross Generation.h.
#include <boost/multiprecision/cpp_int.hpp>
#include <vector>
#include <array>
#include <stdexcept>
#include <atomic>

namespace en::grid::detail {
using R = boost::multiprecision::cpp_rational;
struct ExactRing { std::vector<std::array<R,3>> points; };
struct XY { R x,y; };
using Loop = std::vector<XY>;
using Rings = std::vector<Loop>;
struct Face { Loop shell; Rings holes; };
using Faces = std::vector<Face>;
struct Cancel {};
struct Budget {};
struct Mismatch {};
struct Guard {
    const std::atomic_bool& stop;
    std::size_t remaining, bits, peak=0;
    void spend(std::size_t n=1) {
        if (stop.load()) throw Cancel{};
        if (remaining<n) throw Budget{};
        remaining-=n;
    }
    void check(const R& x) {
        boost::multiprecision::cpp_int n=abs(numerator(x));
        auto d=denominator(x);
        if(n!=0) peak=std::max(peak,std::size_t(msb(n)+1));
        peak=std::max(peak,std::size_t(msb(d)+1));
        if(peak>bits) throw Budget{};
    }
};
Faces overlay(const Rings&,const Rings&,Guard&);
}
