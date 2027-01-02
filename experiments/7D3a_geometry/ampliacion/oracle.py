"""Exact rational arrangement oracle for unions of planar support fragments.

Coordinates are the exact binary64 values delivered to a backend.  Boolean
membership is sampled only inside arrangement cells; cell boundaries are
integrated analytically.  The routine is intentionally small and slow so it
can serve as an independent reference for the focused fixtures.
"""
from collections import defaultdict
from fractions import Fraction as F
from itertools import combinations
from time import perf_counter_ns


def q(value):
    if isinstance(value, F):
        return value
    return F.from_float(float(value))


def relation(ring, x, y):
    inside = False
    for (ax, ay), (bx, by) in zip(ring, ring[1:] + ring[:1]):
        side = (bx - ax) * (y - ay) - (by - ay) * (x - ax)
        if side == 0 and min(ax, bx) <= x <= max(ax, bx) and min(ay, by) <= y <= max(ay, by):
            return 0
        if (ay > y) != (by > y) and ((side > 0) == (by > ay)):
            inside = not inside
    return 1 if inside else -1


def relation_union(rings, x, y):
    values = [relation(r, x, y) for r in rings]
    if any(v == 1 for v in values):
        return 1
    if any(v == 0 for v in values):
        # This is a local sector probe for the finite fixtures, not a product
        # epsilon. The arrangement oracle still decides all area/connectivity.
        d = F(1, 2**128)
        probes = [(1, 0), (-1, 0), (0, 1), (0, -1),
                  (1, 1), (1, -1), (-1, 1), (-1, -1)]
        if all(any(relation(r, x + d * dx, y + d * dy) >= 0 for r in rings)
               for dx, dy in probes):
            return 1
        return 0
    return -1


def _edges(rings):
    zero, one = F(0), F(1)
    edges = {(zero, one, zero, zero), (zero, one, zero, one)}
    cuts = {zero, one}
    for ring in rings:
        for (ax, ay), (bx, by) in zip(ring, ring[1:] + ring[:1]):
            if zero < ax < one:
                cuts.add(ax)
            if zero < bx < one:
                cuts.add(bx)
            if ax == bx:
                continue
            m = (by - ay) / (bx - ax)
            b = ay - m * ax
            edges.add((min(ax, bx), max(ax, bx), m, b))
    for (a, b, m, n), (c, d, k, ell) in combinations(sorted(edges), 2):
        if m == k:
            continue
        x = (ell - n) / (m - k)
        if max(zero, a, c) < x < min(one, b, d):
            cuts.add(x)
    return edges, sorted(cuts)


def _v(line, x):
    return line[0] * x + line[1]


def exact(support, holes=(), exclusions=(), center=(F(1, 2), F(1, 2)), timings=None):
    """Return exact area, restricted area, components, and center classes.

    All rings are clipped to the unit square by arrangement bounds. Support
    fragments are unioned; holes are subtracted from that union; exclusions
    affect only restricted area. Component adjacency requires a positive
    length cross-section across an arrangement cut, implementing H03's
    two-dimensional continuity criterion.
    """
    t0 = perf_counter_ns() if timings is not None else 0
    support = [[(q(x), q(y)) for x, y in ring] for ring in support]
    holes = [[(q(x), q(y)) for x, y in ring] for ring in holes]
    exclusions = [[(q(x), q(y)) for x, y in ring] for ring in exclusions]
    all_rings = support + holes + exclusions
    edges, cuts = _edges(all_rings)
    t_prepare = perf_counter_ns() if timings is not None else 0

    parent, areas = [], []

    def root(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    def join(a, b):
        a, b = root(a), root(b)
        if a != b:
            parent[b] = a

    last = []
    restricted = F(0)
    for left, right in zip(cuts, cuts[1:]):
        mid = (left + right) / 2
        lines = sorted({(m, b) for a, z, m, b in edges
                        if a < mid < z and 0 <= m * mid + b <= 1},
                       key=lambda line: _v(line, mid))
        current_left = []
        current_right = []
        previous = None
        for low, high in zip(lines, lines[1:]):
            sample_y = (_v(low, mid) + _v(high, mid)) / 2
            if not any(relation(r, mid, sample_y) >= 0 for r in support):
                previous = None
                continue
            if any(relation(r, mid, sample_y) >= 0 for r in holes):
                previous = None
                continue

            idx = len(parent)
            parent.append(idx)
            h_left = _v(high, left) - _v(low, left)
            h_right = _v(high, right) - _v(low, right)
            areas.append((right - left) * (h_left + h_right) / 2)
            if previous is not None:
                join(idx, previous)
            if any(relation(r, mid, sample_y) >= 0 for r in exclusions):
                restricted += areas[-1]
            current_left.append((_v(low, left), _v(high, left), idx))
            current_right.append((_v(low, right), _v(high, right), idx))
            previous = idx

        for lo, hi, idx in current_left:
            for old_lo, old_hi, old_idx in last:
                if min(hi, old_hi) > max(lo, old_lo):
                    join(idx, old_idx)
        last = current_right

    by_component = defaultdict(F)
    for i, area in enumerate(areas):
        by_component[root(i)] += area
    components = sorted(by_component.values())
    total = sum(areas, F(0))
    t_components = perf_counter_ns() if timings is not None else 0

    cx, cy = map(q, center)
    surface_class = relation_union(support, cx, cy) if support else -1
    hole_class = relation_union(holes, cx, cy) if holes else -1
    exclusion_classes = [relation(r, cx, cy) for r in exclusions]
    exclusion_class = relation_union(exclusions, cx, cy) if exclusions else -1
    restricted_mask = sum(1 << i for i, c in enumerate(exclusion_classes) if c >= 0)

    central = None
    if surface_class >= 0 and hole_class < 0:
        # Enumerate cells again with their DSU ids; if the center is on an
        # outer boundary, closure membership still identifies its support.
        cell_id = 0
        candidates = set()
        for left, right in zip(cuts, cuts[1:]):
            mid = (left + right) / 2
            lines = sorted({(m, b) for a, z, m, b in edges
                            if a < mid < z and 0 <= m * mid + b <= 1},
                           key=lambda line: _v(line, mid))
            for low, high in zip(lines, lines[1:]):
                y = (_v(low, mid) + _v(high, mid)) / 2
                active = (any(relation(r, mid, y) >= 0 for r in support)
                          and not any(relation(r, mid, y) >= 0 for r in holes))
                if active:
                    if left <= cx <= right and _v(low, cx) <= cy <= _v(high, cx):
                        candidates.add(root(cell_id))
                    cell_id += 1
        if len(candidates) == 1:
            central = by_component[next(iter(candidates))]
    t_center = perf_counter_ns() if timings is not None else 0

    if timings is not None:
        timings.update({
            "preparation_us": (t_prepare - t0) / 1000,
            "component_reconstruction_us": (t_components - t_prepare) / 1000,
            "center_classification_us": (t_center - t_components) / 1000,
        })

    return {
        "area": total,
        "restricted": restricted,
        "components": components,
        "central_component": central,
        "surface_center": surface_class,
        "hole_center": hole_class,
        "exclusion_center": exclusion_class,
        "exclusion_mask": restricted_mask,
        "coverage": total,
        "policies": {
            "complete": total == 1,
            "center": total > 0 and surface_class >= 0 and hole_class < 0,
            "minimum_75": total > 0 and total >= F(3, 4),
        },
    }
