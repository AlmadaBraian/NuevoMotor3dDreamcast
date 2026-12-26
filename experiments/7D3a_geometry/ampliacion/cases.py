"""Focused 7D.3a extension fixtures and independently stated expectations."""
import math
from fractions import Fraction as F


def q(x):
    return F.from_float(float(x))


def box(a=0.0, b=0.0, c=1.0, d=1.0):
    return [(a, b), (c, b), (c, d), (a, d)]


def tri(a, b, c):
    return [a, b, c]


def triangle_pair_for_rect(x0, y0, x1, y1, diag=0):
    p00, p10, p11, p01 = (x0, y0), (x1, y0), (x1, y1), (x0, y1)
    if diag == 0:
        return [tri(p00, p10, p11), tri(p00, p11, p01)]
    return [tri(p00, p10, p01), tri(p10, p11, p01)]


def record(name, support=(), holes=(), exclusions=(), *, area, components,
           group="A_componentes", center=(0.5, 0.5), surface_id="surface-a",
           expected_surface=None, expected_hole=None, expected_exclusion=None,
           restricted=F(0), note="", metadata=None):
    return {
        "id": name, "group": group, "support": list(support),
        "holes": list(holes), "exclusions": list(exclusions),
        "center": center, "surface_id": surface_id,
        "expected": {"area": area, "components": components,
                     "surface_center": expected_surface,
                     "hole_center": expected_hole,
                     "exclusion_center": expected_exclusion,
                     "restricted": restricted},
        "note": note, "metadata": metadata or {},
    }


def _component_cases():
    out = []
    out.append(record("A01_edge_shared", [box(0, 0, .5, 1), box(.5, 0, 1, 1)],
                      area=F(1), components=1, expected_surface=1,
                      note="dos fragmentos; borde compartido de longitud 1"))
    out.append(record("A02_point_only", [box(0, 0, .5, .5), box(.5, .5, 1, 1)],
                      area=F(1, 2), components=2, expected_surface=0,
                      note="contacto puntual en el centro; componente central ambiguo"))
    out.append(record("A03_line_zero_width",
                      [box(0, .2, .4, .8), box(.6, .2, 1, .8)],
                      area=2 * q(.4) * (q(.8) - q(.2)), components=2, expected_surface=-1,
                      note="segmento sintético de unión (0.4,0.5)-(0.6,0.5), área cero; bajo nivel"))
    for name, width in [("A04_corridor_1e-1", .1), ("A05_corridor_1e-2", .01),
                        ("A06_corridor_1e-3", .001), ("A07_corridor_2^-30", 2**-30),
                        ("A08_corridor_2^-40", 2**-40)]:
        lo, hi = .5, .5 + width
        area = 2 * q(.4) + (q(.6) - q(.4)) * (q(.5 + width) - q(.5))
        out.append(record(name, [box(0, 0, .4, 1), box(.6, 0, 1, 1),
                                 box(.4, lo, .6, hi)],
                          area=area, components=1, expected_surface=0,
                          note="corredor con anchura positiva, menor que el anterior"))
    # One representable positive height at the center scale.
    one_ulp = math.nextafter(.5, 1.0) - .5
    out.append(record("A09_corridor_one_ulp", [box(0, 0, .4, 1), box(.6, 0, 1, 1),
                                               box(.4, .5, .6, math.nextafter(.5, 1.0))],
                      area=2 * q(.4) + (q(.6) - q(.4)) * q(one_ulp), components=1,
                      expected_surface=0,
                      note="anchura vertical de un ulp; el centro queda sobre el borde del corredor"))
    out.append(record("A10_partial_coincident_edge",
                      [box(0, 0, .5, .75), box(.5, .25, 1, 1)],
                      area=F(3, 4), components=1, expected_surface=1,
                      note="borde compartido parcial, longitud 0.5"))
    out.append(record("A11_positive_overlap",
                      [box(0, 0, .6, 1), box(.4, 0, 1, 1)],
                      area=F(1), components=1, expected_surface=1,
                      note="intersección positiva de área; sin doble conteo"))
    gap = 2**-40
    left_end, right_start = .5 - gap, .5 + gap
    out.append(record("A12_positive_gap_2^-40",
                      [box(0, 0, left_end, 1), box(right_start, 0, 1, 1)],
                      area=q(left_end) + F(1) - q(right_start), components=2,
                      expected_surface=-1, note="distancia positiva exacta entre fragmentos"))

    # U = bottom bar plus two arms; each rectangle is split using two
    # different diagonals, producing two equivalent tessellations.
    base = [box(0, 0, 1, .25), box(0, .25, .25, 1), box(.75, .25, 1, 1)]
    # Rectangles are stored as four vertices; use their axis-aligned extents.
    def triangulate_rect(r, diagonal):
        xs, ys = [p[0] for p in r], [p[1] for p in r]
        return triangle_pair_for_rect(min(xs), min(ys), max(xs), max(ys), diagonal)
    u_tri_a = sum((triangulate_rect(r, 0) for r in base), [])
    u_tri_b = sum((triangulate_rect(r, 1) for r in base), [])
    out.append(record("A13_U_polygon", [box(0, 0, 1, .25), box(0, .25, .25, 1),
                                          box(.75, .25, 1, 1)],
                      area=F(5, 8), components=1, expected_surface=-1,
                      note="polígono U expresado por tres partes de área"))
    out.append(record("A14_U_triangulation_diag_a", u_tri_a, area=F(5, 8),
                      components=1, expected_surface=-1,
                      note="primera triangulación equivalente del polígono U"))
    out.append(record("A15_U_triangulation_diag_b", u_tri_b, area=F(5, 8),
                      components=1, expected_surface=-1,
                      note="segunda triangulación; las costuras no crean componentes"))
    out.append(record("A16_U_fragment_order_reversed", list(reversed(u_tri_a)),
                      area=F(5, 8), components=1, expected_surface=-1,
                      note="permutación inversa del orden de fragmentos"))
    out.append(record("A17_same_fragment_vertices_reversed",
                      [list(reversed(r)) for r in u_tri_a], area=F(5, 8),
                      components=1, expected_surface=-1,
                      note="permutación de orientación y orden de vértices"))
    out.append(record("A18_hole_in_fragments", [box(0, 0, .5, 1), box(.5, 0, 1, 1)],
                      holes=[box(.4, .4, .6, .6)],
                      area=F(1) - (q(.6) - q(.4)) ** 2, components=1,
                      expected_surface=1, expected_hole=1,
                      note="unión de fragmentos y hueco interior; centro sin apoyo"))
    out.append(record("A19_hole_splits_corridor", [box(0, 0, .4, 1), box(.6, 0, 1, 1),
                                                   box(.4, .45, .6, .55)],
                      holes=[box(.49, .44, .51, .56)],
                      area=(q(.4) + F(1) - q(.6)
                            + (q(.6) - q(.4)) * (q(.55) - q(.45))
                            - (q(.51) - q(.49)) * (q(.55) - q(.45))), components=2,
                      expected_surface=1, expected_hole=1,
                      note="hueco atraviesa el corredor y lo elimina; cada brazo queda separado"))
    out.append(record("A20_concave_point_pinch",
                      [[(0, -1), (1, -1), (1, 1), (.75, 1), (.5, 0),
                        (.25, 1), (0, 1)]],
                      area=F(3, 4), components=2, expected_surface=-1,
                      note="polígono cóncavo recortado a Q; dos lóbulos solo se tocan en un punto"))
    return out


def _boundary_and_restriction_cases():
    out = []
    out.append(record("C01_outer_edge_center", [box(.5, 0, 1, 1)], area=F(1, 2),
                      components=1, expected_surface=0, note="centro en borde exterior: incluido"))
    out.append(record("C02_outer_vertex_center", [box(.5, .5, 1, 1)], area=F(1, 4),
                      components=1, expected_surface=0, note="centro en vértice exterior: incluido"))
    out.append(record("C03_hole_edge_center", [box()], [box(.5, .25, .75, .75)],
                      area=F(7, 8), components=1, expected_surface=1,
                      expected_hole=0, note="borde del hueco pertenece al hueco"))
    out.append(record("C04_hole_vertex_center", [box()],
                      [tri((.5, .5), (.75, .5), (.5, .75))],
                      area=F(31, 32), components=1, expected_surface=1,
                      expected_hole=0, note="vértice del hueco pertenece al hueco"))
    out.append(record("C05_exclusion_edge_center", [box()], exclusions=[box(.5, .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=0, restricted=F(1, 8),
                      note="borde de exclusión restringido; P no cambia"))
    out.append(record("C06_exclusion_vertex_center", [box()],
                      exclusions=[tri((.5, .5), (.75, .5), (.5, .75))],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=0, restricted=F(1, 32),
                      note="vértice de exclusión restringido; P no cambia"))
    lo, hi = math.nextafter(.5, 0.0), math.nextafter(.5, 1.0)
    out.append(record("C07_outer_boundary_nextafter_low", [box(0, 0, lo, 1)],
                      area=q(lo), components=1, expected_surface=-1,
                      note="centro exactamente a un ulp fuera del límite"))
    out.append(record("C08_outer_boundary_nextafter_high", [box(0, 0, hi, 1)],
                      area=q(hi), components=1, expected_surface=1,
                      note="centro exactamente a un ulp dentro del límite"))
    out.append(record("C09_coincident_exclusions", [box()],
                      exclusions=[box(.25, .25, .75, .75), box(.25, .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=1, restricted=F(1, 4),
                      note="exclusiones coincidentes; unión cuenta una vez"))
    out.append(record("C10_overlapping_exclusions", [box()],
                      exclusions=[box(0, .25, .6, .75), box(.4, .25, 1, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=1, restricted=F(1, 2),
                      note="solapamiento parcial; R = 0.5, no 0.6"))
    out.append(record("C11_exclusion_nested", [box()],
                      exclusions=[box(.1, .1, .9, .9), box(.25, .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=1, restricted=(q(.9) - q(.1)) ** 2,
                      note="exclusión anidada; R = área exterior"))
    out.append(record("C12_hole_boundary_one_ulp_low", [box()],
                      holes=[box(math.nextafter(.5, 0.0), .25, .75, .75)],
                      area=F(1) - (q(.75) - q(math.nextafter(.5, 0.0))) * F(1, 2),
                      components=1, expected_surface=1, expected_hole=1,
                      note="centro un ulp hacia dentro del hueco"))
    out.append(record("C13_hole_boundary_one_ulp_high", [box()],
                      holes=[box(math.nextafter(.5, 1.0), .25, .75, .75)],
                      area=F(1) - (q(.75) - q(math.nextafter(.5, 1.0))) * F(1, 2),
                      components=1, expected_surface=1, expected_hole=-1,
                      note="centro un ulp fuera del hueco"))
    out.append(record("C14_exclusion_boundary_one_ulp_low", [box()],
                      exclusions=[box(math.nextafter(.5, 0.0), .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=1,
                      restricted=(q(.75) - q(math.nextafter(.5, 0.0))) * F(1, 2),
                      note="centro un ulp dentro de exclusión"))
    out.append(record("C15_exclusion_boundary_one_ulp_high", [box()],
                      exclusions=[box(math.nextafter(.5, 1.0), .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=-1,
                      restricted=(q(.75) - q(math.nextafter(.5, 1.0))) * F(1, 2),
                      note="centro un ulp fuera de exclusión"))
    edge = math.nextafter(.5, 0.0)
    out.append(record("C16_nearly_coincident_exclusion_edges", [box()],
                      exclusions=[box(.25, .25, .5, .75), box(edge, .25, .75, .75)],
                      area=F(1), components=1, expected_surface=1,
                      expected_exclusion=1, restricted=F(1, 4),
                      note="dos límites difieren por un ulp; solapamiento positivo"))
    out.append(record("D01_full_coverage", [box()], area=F(1), components=1,
                      expected_surface=1, note="política completa aprobada"))
    out.append(record("D02_center_policy_partial", [box(.25, 0, .75, 1)],
                      area=F(1, 2), components=1, expected_surface=1,
                      note="existencia por apoyo positivo y centro incluido"))
    below, above = math.nextafter(.75, 0.0), math.nextafter(.75, 1.0)
    out.append(record("D03_threshold_exact_75", [box(0, 0, .75, 1)],
                      area=q(.75), components=1, expected_surface=1,
                      note="umbral inclusivo exactamente alcanzado"))
    out.append(record("D04_threshold_one_ulp_below", [box(0, 0, below, 1)],
                      area=q(below), components=1, expected_surface=1,
                      note="umbral inmediatamente inferior; política 75% no cumple"))
    out.append(record("D05_threshold_one_ulp_above", [box(0, 0, above, 1)],
                      area=q(above), components=1, expected_surface=1,
                      note="umbral inmediatamente superior; política 75% cumple"))
    tiny = 2**-40
    out.append(record("D06_tiny_positive_area", [box(0, 0, tiny, 1)],
                      area=q(tiny), components=1, expected_surface=-1,
                      note="área positiva; política mínima 0% permite existencia"))
    out.append(record("D07_zero_area_contact", [], area=F(0), components=0,
                      expected_surface=-1, note="contacto sintético de área cero; no genera casilla"))
    out.append(record("D08_exclusion_covers_support", [box(.25, .25, .75, .75)],
                      exclusions=[box()], area=F(1, 4), components=1,
                      expected_surface=1, expected_exclusion=1,
                      restricted=F(1, 4),
                      note="exclusión completa; cobertura y componente de P permanecen"))
    out.append(record("D09_exclusion_looks_like_split", [box()],
                      exclusions=[box(.45, 0, .55, 1)], area=F(1), components=1,
                      expected_surface=1, expected_exclusion=1,
                      restricted=q(.55) - q(.45),
                      note="exclusión atraviesa Q pero no fragmenta P; R = 0.1"))
    out.append(record("D10_exclusion_overlaps_hole", [box()],
                      holes=[box(.4, .4, .6, .6)],
                      exclusions=[box(.3, .3, .7, .7)],
                      area=F(1) - (q(.6) - q(.4)) ** 2,
                      components=1, expected_surface=1, expected_hole=1,
                      expected_exclusion=1,
                      restricted=(q(.7) - q(.3)) ** 2 - (q(.6) - q(.4)) ** 2,
                      note="R se limita a P; E no incluye área del hueco"))
    return out


def _identity_cases():
    out = []
    half_a, half_b = box(0, 0, .5, 1), box(.5, 0, 1, 1)
    # Each entry is evaluated independently. The same tactical Q and projected
    # geometry never merge identities or coverage.
    surfaces = [
        {"id": "00000000-0000-0000-0000-000000000001", "support": [half_a],
         "height": 0.0, "area": F(1, 2), "components": 1},
        {"id": "00000000-0000-0000-0000-000000000002", "support": [half_b],
         "height": 0.0, "area": F(1, 2), "components": 1},
    ]
    out.append({"id": "B01_different_uuid_shared_edge", "group": "B_superficies_independientes",
                "surfaces": surfaces, "note": "proyección planar contigua; UUID distintos"})
    out.append({"id": "B02_different_uuid_same_projection", "group": "B_superficies_independientes",
                "surfaces": [
                    {"id": "00000000-0000-0000-0000-000000000011", "support": [box()],
                     "height": 0.0, "area": F(1), "components": 1},
                    {"id": "00000000-0000-0000-0000-000000000012", "support": [box()],
                     "height": 0.0, "area": F(1), "components": 1}],
                "note": "identical projection and height; identities remain distinct"})
    out.append({"id": "B03_different_heights", "group": "B_superficies_independientes",
                "surfaces": [
                    {"id": "00000000-0000-0000-0000-000000000021", "support": [box()],
                     "height": 0.0, "area": F(1), "components": 1},
                    {"id": "00000000-0000-0000-0000-000000000022", "support": [box()],
                     "height": 3.0, "area": F(1), "components": 1},
                    {"id": "00000000-0000-0000-0000-000000000023", "support": [box()],
                     "height": -2.0, "area": F(1), "components": 1}],
                "note": "tres niveles; evaluación plana y altura contextual registradas aparte"})
    out.append({"id": "B04_fragmented_vs_independent", "group": "B_superficies_independientes",
                "surfaces": [
                    {"id": "00000000-0000-0000-0000-000000000031",
                     "support": [half_a, half_b], "height": 0.0,
                     "area": F(1), "components": 1},
                    {"id": "00000000-0000-0000-0000-000000000032",
                     "support": [half_a], "height": 0.0,
                     "area": F(1, 2), "components": 1},
                    {"id": "00000000-0000-0000-0000-000000000033",
                     "support": [half_b], "height": 0.0,
                     "area": F(1, 2), "components": 1}],
                "note": "una superficie fragmentada comparada con dos superficies independientes"})
    return out


def cases():
    return _component_cases() + _boundary_and_restriction_cases() + _identity_cases()
