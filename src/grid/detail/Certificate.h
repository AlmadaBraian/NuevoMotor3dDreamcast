#pragma once
#include "Rational.h"
#include <cstdint>
namespace en::grid::detail {
struct Certificate {
    R area=0;
    int shell=-1,hole=-1;
    bool holeContact=false,limited=false;
    std::vector<R> parts;
    std::vector<std::size_t> owners;
};
Certificate verify(const Rings&,const Rings&,const Faces&,Guard&,std::size_t,std::uint64_t* = nullptr);
}
