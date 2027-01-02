#pragma once
#include "Preparation.h"
#include <set>

namespace en::grid {
// Geometric evidence only. No slope, clearance or route is implied.
std::set<size_t> interiorContacts(const Prepared& edge,const Prepared& host);
}
