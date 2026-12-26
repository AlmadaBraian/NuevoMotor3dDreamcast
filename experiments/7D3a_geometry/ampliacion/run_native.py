"""Compare Clipper2 and Boost direct outputs with exact post-boolean checks."""
import argparse
import csv
import json
import math
import subprocess
from fractions import Fraction as F
from pathlib import Path

from cases import cases
from oracle import exact


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
FIELDS = ["caso", "clase", "superficie", "metodo", "version", "esperado", "observado",
          "area_status", "area_salida_consistente", "componentes_status", "centro_status", "area_restringida_status",
          "politicas_status", "estado", "diagnostico"]


def frac(x):
    return f"{x.numerator}/{x.denominator}"


def js(x):
    if isinstance(x, F):
        return frac(x)
    if isinstance(x, dict):
        return {str(k): js(v) for k, v in x.items()}
    if isinstance(x, (list, tuple)):
        return [js(v) for v in x]
    return x


def compact(x):
    return json.dumps(js(x), ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def input_records():
    data = []
    for c in cases():
        if "surfaces" in c:
            for s in c["surfaces"]:
                data.append({"id": c["id"] + "." + s["id"], "case": c["id"],
                             "group": c["group"], "surface_id": s["id"],
                             "support": s["support"], "holes": [], "exclusions": [],
                             "center": (.5, .5),
                             "expected": {"area": s["area"], "components": s["components"],
                                          "surface_center": None, "hole_center": None,
                                          "exclusion_center": None, "restricted": F(0)},
                             "note": c["note"]})
        else:
            data.append({**c, "case": c["id"]})
    return data


def encode(rings):
    values = [str(len(rings))]
    for ring in rings:
        values.append(str(len(ring)))
        values.extend(format(float(x), ".17g") + " " + format(float(y), ".17g") for x, y in ring)
    return "\n".join(values)


def payload(records):
    out = []
    for c in records:
        out.append(c["id"])
        out.append(encode(c["support"]))
        out.append(encode(c["holes"]))
        out.append(encode(c["exclusions"]))
    return "\n".join(out) + "\n"


def parse_rows(stdout, method, scale):
    result = {}
    for line in stdout.splitlines():
        t = line.split()
        if len(t) < 2:
            raise RuntimeError(f"short native output: {line!r}")
        cid, state = t[:2]
        if state != "ok":
            result[cid] = {"native_state": state, "message": " ".join(t[2:])}
            continue
        area, restricted, count = float(t[2]), float(t[3]), int(t[4])
        i = 5
        components = list(map(float, t[i:i + count]))
        i += count
        nrings = int(t[i]); i += 1
        outers, holes = [], []
        for _ in range(nrings):
            is_hole, n = int(t[i]), int(t[i + 1]); i += 2
            ring = []
            for _ in range(n):
                x, y = t[i], t[i + 1]; i += 2
                if method.startswith("Clipper"):
                    ring.append((F(int(x), int(scale)), F(int(y), int(scale))))
                else:
                    ring.append((F.from_float(float(x)), F.from_float(float(y))))
            (holes if is_hole else outers).append(ring)
        timings = list(map(float, t[i:i + 3]))
        i += 3
        if i != len(t):
            raise RuntimeError(f"unexpected native output tokens for {cid}: {t[i:]}")
        result[cid] = {"native_state": state, "reported_area": area,
                       "reported_restricted": restricted, "direct_components": components,
                       "outers": outers, "holes": holes,
                       "prepare_us": timings[0], "boolean_us": timings[1],
                       "components_us": timings[2]}
    return result


def policy_values(r):
    a = r["area"]
    center = r["surface_center"] >= 0 and r["hole_center"] < 0
    return {"complete": a == 1, "center": a > 0 and center,
            "minimum_75": a > 0 and a >= F(3, 4), "minimum_0": a > 0}


def quantize_ring(ring, scale):
    def nearest(v):
        x = float(v) * scale
        # Match std::llround: halfway cases go away from zero.
        n = math.floor(x + .5) if x >= 0 else math.ceil(x - .5)
        return F(n, int(scale))
    return [(nearest(x), nearest(y)) for x, y in ring]


def represented_input(c, method, scale):
    if method.startswith("Clipper"):
        s = [quantize_ring(r, scale) for r in c["support"]]
        h = [quantize_ring(r, scale) for r in c["holes"]]
        e = [quantize_ring(r, scale) for r in c["exclusions"]]
    else:
        s, h, e = c["support"], c["holes"], c["exclusions"]
    return exact(s, h, e, center=c["center"])


def make_backend_rows(records, parsed, method, version, scale):
    rows, raw = [], []
    for c in records:
        native = parsed.get(c["id"])
        expected = c["expected"]
        if not native or native["native_state"] != "ok":
            state = native["native_state"] if native else "missing_output"
            observed = native or {"native_state": state}
            for backend_stage in ("direct", "post_boolean_rational_adapter"):
                rows.append({"caso": c["case"], "clase": c["group"], "superficie": c["surface_id"],
                             "metodo": method + " " + backend_stage, "version": version,
                             "esperado": compact(expected), "observado": compact(observed),
                             "area_status": "indeterminado", "area_salida_consistente": "indeterminado",
                             "componentes_status": "indeterminado",
                             "centro_status": "indeterminado", "area_restringida_status": "indeterminado",
                             "politicas_status": "indeterminado", "estado": "indeterminado",
                             "diagnostico": f"{state}: operación de biblioteca no completada"})
            raw.append({"case": c["case"], "surface": c["surface_id"], "method": method,
                        "version": version, "observed": observed})
            continue

        adapted = exact(native["outers"], native["holes"], center=c["center"])
        area_equal = adapted["area"] == expected["area"]
        components_equal = len(native["direct_components"]) == expected["components"]
        adapted_components_equal = len(adapted["components"]) == expected["components"]
        represented = represented_input(c, method, scale)
        center_checks = []
        for field, key in (("surface_center", "surface_center"), ("hole_center", "hole_center"),
                           ("exclusion_center", "exclusion_center")):
            if expected.get(field) is not None:
                center_checks.append(represented[key] == expected[field])
        center_equal = all(center_checks) if center_checks else None
        expected_r = float(expected["restricted"])
        reported_r = native["reported_restricted"]
        if expected_r == 0:
            restriction_equal = reported_r == 0.0
            bound = 0.0
        else:
            bound = 4 * max(math.ulp(expected_r), math.ulp(reported_r))
            restriction_equal = abs(reported_r - expected_r) <= bound
        direct_area_bound = 4 * max(math.ulp(native["reported_area"]),
                                    math.ulp(float(adapted["area"])))
        direct_area_matches_output = abs(native["reported_area"] - float(adapted["area"])) <= direct_area_bound
        source_oracle = exact(c["support"], c["holes"], c["exclusions"], center=c["center"])
        represented_for_policy = {**adapted,
                                  "surface_center": represented["surface_center"],
                                  "hole_center": represented["hole_center"]}
        observed_policies = policy_values(represented_for_policy)
        expected_policies = policy_values(source_oracle)
        policy_equal = observed_policies == expected_policies
        diagnostics = []
        if not area_equal:
            diagnostics.append("backend representation changed source area")
        if not components_equal:
            diagnostics.append("direct library component count violates the source topology")
        if not adapted_components_equal:
            diagnostics.append("post-boolean reconstruction cannot restore source topology")
        if not restriction_equal:
            diagnostics.append("restriction area differs beyond output-rounding ulps")
        if not direct_area_matches_output:
            diagnostics.append("direct area differs from exact reconstruction of output rings")
        if method.startswith("Clipper") and not area_equal:
            diagnostics.append(f"integer quantization scale={scale}")
        if center_equal is False:
            diagnostics.append("center class changed in backend input representation")
        if not policy_equal:
            diagnostics.append("one or more A-143 coverage policies changed")
        direct_status = "cumple" if all((area_equal, components_equal, restriction_equal, direct_area_matches_output,
                                           center_equal is not False, policy_equal)) else "no_cumple"
        adapted_status = "cumple" if all((area_equal, adapted_components_equal,
                                            center_equal is not False, policy_equal)) else "no_cumple"
        common = {"caso": c["case"], "clase": c["group"], "superficie": c["surface_id"],
                  "version": version, "esperado": compact(expected)}
        observed = {
            "reported_area": native["reported_area"],
            "reported_restricted": reported_r,
            "direct_component_areas": native["direct_components"],
            "post_boolean_exact_area": adapted["area"],
            "post_boolean_exact_components": adapted["components"],
            "represented_input_surface_center": represented["surface_center"],
            "represented_input_hole_center": represented["hole_center"],
            "represented_input_exclusion_center": represented["exclusion_center"],
            "post_boolean_support_only_center": adapted["surface_center"],
            "post_boolean_output_hole_center": adapted["hole_center"],
            "source_area_delta": adapted["area"] - expected["area"],
            "source_component_delta": len(adapted["components"]) - expected["components"],
            "restriction_output_rounding_bound": bound,
        }
        rows.append({**common, "metodo": method + " direct", "observado": compact(observed),
                     "area_status": "cumple" if area_equal else "no_cumple",
                     "area_salida_consistente": "cumple" if direct_area_matches_output else "no_cumple",
                     "componentes_status": "cumple" if components_equal else "no_cumple",
                     "centro_status": "no_aplica" if center_equal is None else ("cumple" if center_equal else "no_cumple"),
                     "area_restringida_status": "cumple" if restriction_equal else "no_cumple",
                     "politicas_status": "cumple" if policy_equal else "no_cumple",
                     "estado": direct_status,
                     "diagnostico": "; ".join(diagnostics) or "salida directa contrastada con oráculo independiente"})
        rows.append({**common, "metodo": method + " post_boolean_rational_adapter",
                     "observado": compact(observed),
                     "area_status": "cumple" if area_equal else "no_cumple",
                     "area_salida_consistente": "cumple" if direct_area_matches_output else "no_cumple",
                     "componentes_status": "cumple" if adapted_components_equal else "no_cumple",
                     "centro_status": "no_aplica" if center_equal is None else ("cumple" if center_equal else "no_cumple"),
                     "area_restringida_status": "cumple" if restriction_equal else "no_cumple",
                     "politicas_status": "cumple" if policy_equal else "no_cumple",
                     "estado": adapted_status,
                     "diagnostico": "; ".join(diagnostics) or "reconstrucción racional exacta de contornos de salida"})
        raw.append({"case": c["case"], "surface": c["surface_id"], "method": method,
                    "version": version, "scale": scale,
                    "observed": js(observed), "output_outers": native["outers"],
                    "output_holes": native["holes"]})
    return rows, raw


def main():
    p = argparse.ArgumentParser()
    p.add_argument("executable", type=Path)
    p.add_argument("--output", type=Path, default=ROOT)
    p.add_argument("--methods", default="Clipper2-S1e6,Clipper2-S1e9,Boost.Geometry")
    args = p.parse_args()
    exe = str(args.executable.resolve())
    records = input_records()
    data = payload(records)
    native_rows, raw_rows = [], []
    for method in args.methods.split(","):
        if method == "Clipper2-S1e6":
            scale, label, version = 1e6, method, "Clipper2-3.0.0/S1e6"
            run = subprocess.run([exe, "clipper", str(scale)], input=data, text=True,
                                 capture_output=True, check=True, timeout=300)
        elif method == "Clipper2-S1e9":
            scale, label, version = 1e9, method, "Clipper2-3.0.0/S1e9"
            run = subprocess.run([exe, "clipper", str(scale)], input=data, text=True,
                                 capture_output=True, check=True, timeout=300)
        elif method == "Boost.Geometry":
            scale, label, version = 1.0, method, "Boost.Geometry-1.93.0"
            run = subprocess.run([exe, "boost"], input=data, text=True,
                                 capture_output=True, check=True, timeout=300)
        else:
            raise ValueError(f"unknown method {method}")
        parsed = parse_rows(run.stdout, label, scale)
        rows, raw = make_backend_rows(records, parsed, label, version, scale)
        native_rows.extend(rows); raw_rows.extend(raw)

    data_dir = HERE / "data"
    data_dir.mkdir(parents=True, exist_ok=True)
    supplement = data_dir / "RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv"
    with supplement.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS); w.writeheader(); w.writerows(native_rows)
    with (data_dir / "OBSERVACIONES_BACKENDS_AMPLIACION_7D3A.jsonl").open("w", encoding="utf-8") as f:
        for x in raw_rows:
            f.write(json.dumps(js(x), ensure_ascii=False, sort_keys=True) + "\n")
    if args.output.exists() and args.output.is_dir():
        (args.output / "RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv").write_bytes(supplement.read_bytes())
    print(f"backend_rows={len(native_rows)} cases={len(records)} supplement={supplement}")
    print("direct/adapted states:")
    counts = {}
    for row in native_rows:
        key = (row["metodo"], row["estado"])
        counts[key] = counts.get(key, 0) + 1
    for key, n in sorted(counts.items()):
        print(key, n)


if __name__ == "__main__":
    main()
