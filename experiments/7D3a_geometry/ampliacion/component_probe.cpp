#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#include <clipper2/clipper.h>
#include <boost/geometry.hpp>
#include <boost/geometry/geometries/multi_polygon.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/polygon.hpp>
#include <windows.h>
#include <psapi.h>

namespace cl = Clipper2Lib;
namespace bg = boost::geometry;
using Point = std::pair<double, double>;
using Ring = std::vector<Point>;
using Rings = std::vector<Ring>;
using P = bg::model::d2::point_xy<double>;
using BPolygon = bg::model::polygon<P>;
using Multi = bg::model::multi_polygon<BPolygon>;

struct Input {
    std::string id;
    Rings support, holes, exclusions;
};

struct Result {
    double area = 0;
    double restricted = 0;
    std::vector<double> components;
    Rings outers, holes;
    double prepare_us = 0;
    double boolean_us = 0;
    double components_us = 0;
};

using Clock = std::chrono::steady_clock;
static double micros(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double, std::micro>(b - a).count();
}

static Ring readRing() {
    int n;
    if (!(std::cin >> n) || n < 3 || n > 10000) throw std::runtime_error("invalid_ring_size");
    Ring ring(static_cast<size_t>(n));
    for (auto& p : ring) {
        if (!(std::cin >> p.first >> p.second) || !std::isfinite(p.first) || !std::isfinite(p.second))
            throw std::runtime_error("invalid_or_nonfinite_coordinate");
    }
    return ring;
}

static Rings readRings() {
    int n;
    if (!(std::cin >> n) || n < 0 || n > 10000) throw std::runtime_error("invalid_ring_count");
    Rings result;
    result.reserve(static_cast<size_t>(n));
    while (n--) result.push_back(readRing());
    return result;
}

static cl::Path64 clipPath(const Ring& ring, double scale) {
    cl::Path64 path;
    path.reserve(ring.size());
    for (const auto& p : ring) {
        const double x = p.first * scale, y = p.second * scale;
        if (!std::isfinite(x) || !std::isfinite(y) || std::abs(x) > 1e15 || std::abs(y) > 1e15)
            throw std::runtime_error("quantization_range");
        path.emplace_back(std::llround(x), std::llround(y));
    }
    if (!cl::IsPositive(path)) std::reverse(path.begin(), path.end());
    return path;
}

static cl::Paths64 clipPaths(const Rings& rings, double scale) {
    cl::Paths64 paths;
    for (const auto& ring : rings) paths.push_back(clipPath(ring, scale));
    return paths;
}

static double signedArea(const cl::Paths64& paths) {
    double value = 0;
    for (const auto& path : paths) value += cl::Area(path);
    return value;
}

static void collectClipTree(const cl::PolyPath64& node, double scale, Result& out) {
    for (size_t i = 0; i < node.Count(); ++i) {
        const auto& child = *node.Child(i);
        Ring ring;
        for (const auto& p : child.Polygon()) ring.emplace_back(p.x / scale, p.y / scale);
        if (child.IsHole()) out.holes.push_back(std::move(ring));
        else out.outers.push_back(std::move(ring));
        collectClipTree(child, scale, out);
    }
}

static void collectClipComponents(const cl::PolyPath64& node, double scale, Result& out) {
    for (size_t i = 0; i < node.Count(); ++i) {
        const auto& child = *node.Child(i);
        if (!child.IsHole()) {
            double area = std::abs(cl::Area(child.Polygon()));
            for (size_t j = 0; j < child.Count(); ++j) {
                const auto& inner = *child.Child(j);
                if (inner.IsHole()) area -= std::abs(cl::Area(inner.Polygon()));
            }
            if (area > 0) out.components.push_back(area / (scale * scale));
        }
        collectClipComponents(child, scale, out);
    }
}

static cl::Paths64 clipUnion(const cl::Paths64& paths) {
    return paths.empty() ? cl::Paths64{} : cl::Union(paths, cl::FillRule::NonZero);
}

static Result clipper(const Input& in, double scale) {
    const auto rule = cl::FillRule::NonZero;
    auto t0 = Clock::now();
    auto support = clipUnion(clipPaths(in.support, scale));
    const auto cell = cl::Paths64{clipPath({{0, 0}, {1, 0}, {1, 1}, {0, 1}}, scale)};
    const auto holes = clipUnion(clipPaths(in.holes, scale));
    auto exclusions = clipUnion(clipPaths(in.exclusions, scale));
    const auto t1 = Clock::now();
    Result out;
    out.prepare_us = micros(t0, t1);
    const auto tb = Clock::now();
    support = cl::Intersect(support, cell, rule);
    if (!holes.empty()) support = cl::Difference(support, holes, rule);
    if (!exclusions.empty()) out.restricted = signedArea(cl::Intersect(support, exclusions, rule)) / (scale * scale);
    const auto tc = Clock::now();
    out.boolean_us = micros(tb, tc);
    cl::PolyTree64 tree;
    cl::Clipper64 engine;
    engine.AddSubject(support);
    if (!engine.Execute(cl::ClipType::Union, rule, tree)) throw std::runtime_error("clipper_union_failed");
    const auto tcomponents = Clock::now();
    collectClipComponents(tree, scale, out);
    collectClipTree(tree, scale, out);
    std::sort(out.components.begin(), out.components.end());
    for (double a : out.components) out.area += a;
    out.components_us = micros(tcomponents, Clock::now());
    return out;
}

static BPolygon boostPolygon(const Ring& ring) {
    BPolygon p;
    for (const auto& v : ring) p.outer().emplace_back(v.first, v.second);
    bg::correct(p);
    return p;
}

static Multi boostUnion(const Rings& rings) {
    Multi result;
    for (const auto& ring : rings) {
        BPolygon polygon = boostPolygon(ring);
        if (result.empty()) result.push_back(std::move(polygon));
        else {
            Multi next;
            bg::union_(result, polygon, next);
            result.swap(next);
        }
    }
    return result;
}

template <class RingT>
static void appendBoostRing(const RingT& source, Ring& dest) {
    for (const auto& p : source) dest.emplace_back(bg::get<0>(p), bg::get<1>(p));
    if (dest.size() > 1 && dest.front() == dest.back()) dest.pop_back();
}

static Result boostMethod(const Input& in) {
    const auto t0 = Clock::now();
    const Multi cell = boostUnion({Ring{{0, 0}, {1, 0}, {1, 1}, {0, 1}}});
    Multi support = boostUnion(in.support);
    const Multi holes = boostUnion(in.holes);
    const Multi exclusions = boostUnion(in.exclusions);
    const auto t1 = Clock::now();
    Result out;
    out.prepare_us = micros(t0, t1);
    const auto tb = Clock::now();
    Multi clipped;
    bg::intersection(support, cell, clipped);
    support.swap(clipped);
    if (!holes.empty()) {
        Multi next;
        bg::difference(support, holes, next);
        support.swap(next);
    }
    if (!exclusions.empty()) {
        Multi restricted;
        bg::intersection(support, exclusions, restricted);
        out.restricted = bg::area(restricted);
    }
    const auto tc = Clock::now();
    out.boolean_us = micros(tb, tc);
    const auto tcomponents = Clock::now();
    for (const auto& polygon : support) {
        const double area = bg::area(polygon);
        if (area <= 0) continue;
        out.components.push_back(area);
        Ring outer;
        appendBoostRing(polygon.outer(), outer);
        out.outers.push_back(std::move(outer));
        for (const auto& inner : polygon.inners()) {
            Ring hole;
            appendBoostRing(inner, hole);
            out.holes.push_back(std::move(hole));
        }
    }
    std::sort(out.components.begin(), out.components.end());
    out.area = std::accumulate(out.components.begin(), out.components.end(), 0.0);
    out.components_us = micros(tcomponents, Clock::now());
    return out;
}

static void emit(const Input& in, const Result& r, bool integer, double scale) {
    std::cout << in.id << " ok " << r.area << ' ' << r.restricted << ' ' << r.components.size();
    for (double a : r.components) std::cout << ' ' << a;
    std::cout << ' ' << (r.outers.size() + r.holes.size());
    auto writeRing = [&](int isHole, const Ring& ring) {
        std::cout << ' ' << isHole << ' ' << ring.size();
        for (const auto& p : ring) {
            if (integer) std::cout << ' ' << std::llround(p.first * scale) << ' ' << std::llround(p.second * scale);
            else std::cout << ' ' << p.first << ' ' << p.second;
        }
    };
    for (const auto& ring : r.outers) writeRing(0, ring);
    for (const auto& ring : r.holes) writeRing(1, ring);
    std::cout << ' ' << r.prepare_us << ' ' << r.boolean_us << ' ' << r.components_us;
    std::cout << '\n';
}

int main(int argc, char** argv) {
    std::cout << std::setprecision(17);
    if (argc < 2) return 2;
    const std::string method = argv[1];
    double scale = 1e6;
    if (argc > 2) scale = std::stod(argv[2]);
    const bool summary = argc > 3 && std::string(argv[3]) == "--summary";
    std::uint64_t count = 0;
    double prep = 0, boolean = 0, components = 0, checksum = 0;
    std::string id;
    while (std::cin >> id) {
        try {
            Input in;
            in.id = id;
            in.support = readRings();
            in.holes = readRings();
            in.exclusions = readRings();
            const Result r = method == "clipper" ? clipper(in, scale) :
                             method == "boost" ? boostMethod(in) :
                             throw std::runtime_error("unsupported_operation");
            ++count; prep += r.prepare_us; boolean += r.boolean_us; components += r.components_us;
            checksum += r.area + r.restricted + static_cast<double>(r.components.size());
            if (!summary) emit(in, r, method == "clipper", scale);
        } catch (const std::exception& e) {
            std::cout << id << " internal_error " << e.what() << '\n';
        }
    }
    if (summary) {
        PROCESS_MEMORY_COUNTERS pmc{};
        if (!GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) return 3;
        std::cout << "summary " << count << ' ' << prep << ' ' << boolean << ' ' << components
                  << ' ' << pmc.WorkingSetSize << ' ' << pmc.PeakWorkingSetSize << ' ' << checksum << '\n';
    }
}
