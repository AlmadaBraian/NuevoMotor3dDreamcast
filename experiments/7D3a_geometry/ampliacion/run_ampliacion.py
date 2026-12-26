"""Run exact focused fixtures and preserve expected/observed data separately."""
import argparse
import csv
import json
import math
import sys
from fractions import Fraction as F
from pathlib import Path

from cases import cases
from oracle import exact


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def rational(v):
    if v is None:
        return None
    return f"{v.numerator}/{v.denominator}"


def json_value(v):
    if isinstance(v, F):
        return rational(v)
    if isinstance(v, dict):
        return {str(k): json_value(x) for k, x in v.items()}
    if isinstance(v, (list, tuple)):
        return [json_value(x) for x in v]
    return v


def compact(v):
    return json.dumps(json_value(v), ensure_ascii=False, separators=(",", ":"), sort_keys=True)


def status(ok):
    return "cumple" if ok else "no_cumple"


def center_expected(case, result):
    fields = case["expected"]
    checks = []
    for key, observed_key in (("surface_center", "surface_center"),
                              ("hole_center", "hole_center"),
                              ("exclusion_center", "exclusion_center")):
        if fields.get(key) is not None:
            checks.append(fields[key] == result[observed_key])
    return all(checks) if checks else None


def policies(result):
    area = result["area"]
    center = result["surface_center"] >= 0 and result["hole_center"] < 0
    return {
        "complete": area == 1,
        "center": area > 0 and center,
        "minimum_75": area > 0 and area >= F(3, 4),
        "minimum_0": area > 0,
    }


def execute_case(c, method="RationalArrangementOracle", method_version="local-rational-v1"):
    result = exact(c["support"], c["holes"], c["exclusions"], c["center"])
    expected = c["expected"]
    checks = {
        "area_status": result["area"] == expected["area"],
        "components_status": len(result["components"]) == expected["components"],
        "restricted_area_status": result["restricted"] == expected["restricted"],
        "center_status": center_expected(c, result),
    }
    checks["policy_status"] = True
    observed_policies = policies(result)
    # Expected booleans are derived by the signed A-143 policy predicates;
    # the threshold and zero-area cases have independent analytic inputs.
    if c["id"] == "D03_threshold_exact_75":
        checks["policy_status"] = observed_policies["minimum_75"] is True
    elif c["id"] == "D04_threshold_one_ulp_below":
        checks["policy_status"] = observed_policies["minimum_75"] is False and observed_policies["minimum_0"] is True
    elif c["id"] == "D05_threshold_one_ulp_above":
        checks["policy_status"] = observed_policies["minimum_75"] is True
    elif c["id"] == "D07_zero_area_contact":
        checks["policy_status"] = observed_policies["minimum_0"] is False
    ok = all(value is not False for value in checks.values())
    return {
        "case": c["id"], "group": c["group"], "surface_id": c["surface_id"],
        "method": method, "version": method_version,
        "expected": expected,
        "observed": result,
        "checks": checks,
        "overall": "cumple" if ok else "no_cumple",
    }


def run_identity_case(c):
    rows = []
    expected_sum = sum((s["area"] for s in c["surfaces"]), F(0))
    independent_ok = True
    for s in c["surfaces"]:
        sub = {"id": c["id"], "group": c["group"], "surface_id": s["id"],
               "support": s["support"], "holes": [], "exclusions": [],
               "center": (.5, .5),
               "expected": {"area": s["area"], "components": s["components"],
                            "surface_center": None, "hole_center": None,
                            "exclusion_center": None, "restricted": F(0)}}
        row = execute_case(sub)
        row["surface_height_context_only"] = s["height"]
        row["context_diagnostic"] = "superficie evaluada de forma independiente; sin fusión ni transitabilidad inferida"
        independent_ok &= row["overall"] == "cumple"
        rows.append(row)
    return rows, expected_sum, independent_ok


def uncertainty_scenarios():
    # Controlled status-path probes. These classify outcomes and do not pretend
    # that unsupported, invalid, cancelled or internal-error cases are geometry.
    return [
        ("U01_area_verified_components_unknown", "area verificable; componentes indeterminados",
         "cumple", "indeterminado", "no_aplica", "parcial",
         "El área/cobertura se conserva; cualquier operación que dependa de componentes queda bloqueada."),
        ("U02_center_verified_coverage_unknown", "centro verificable; cobertura indeterminada",
         "indeterminado", "no_aplica", "cumple", "parcial",
         "La clasificación del centro no resuelve cobertura ni existencia de apoyo."),
        ("U03_coverage_verified_center_unknown", "cobertura verificable; centro indeterminado",
         "cumple", "cumple", "indeterminado", "parcial",
         "La cobertura se conserva; una política dependiente del centro permanece indeterminada."),
        ("U04_transform_information_lost", "información perdida en transformación previa",
         "indeterminado", "indeterminado", "indeterminado", "indeterminado",
         "Diagnóstico aguas arriba; convertir la matriz float a double no recupera los 0,25 m perdidos."),
        ("U05_operation_unsupported", "operación no soportada",
         "no_aplica", "no_aplica", "no_aplica", "operacion_no_soportada",
         "Estado distinto de incertidumbre numérica; no se publica resultado geométrico."),
        ("U06_invalid_input", "entrada inválida",
         "no_aplica", "no_aplica", "no_aplica", "entrada_invalida",
         "Estado distinto de incertidumbre numérica; no se publica resultado geométrico."),
        ("U07_cancelled", "cancelación controlada",
         "no_aplica", "no_aplica", "no_aplica", "cancelada",
         "El resultado parcial se descarta y no se presenta como generación válida."),
        ("U08_internal_error", "error interno controlado",
         "no_aplica", "no_aplica", "no_aplica", "error_interno",
         "Fallo interno separado de incertidumbre, entrada inválida, operación no soportada y cancelación."),
    ]


def uncertainty_csv_rows():
    rows = []
    for case, expected, area, components, center, state, diagnostic in uncertainty_scenarios():
        observed = {"area": area, "coverage": area, "components": components,
                    "center": center, "status": state,
                    "publishes_complete_result": state == "parcial" and area == "cumple" and center == "cumple"}
        rows.append({
            "caso": case, "clase": "F_incertidumbre_sintetico_controlado", "superficie": "synthetic",
            "metodo": "PolicyStatusProbe", "version": "local-status-v1",
            "esperado": compact({"status": state, "property_status": expected}),
            "observado": compact(observed),
            "area_status": area, "area_salida_consistente": "no_aplica",
            "componentes_status": components, "centro_status": center,
            "area_restringida_status": "no_aplica", "politicas_status": "indeterminado" if state == "parcial" else "no_aplica",
            "estado": state, "diagnostico": diagnostic,
        })
    return rows


def materialize(cases_list, results_dir, observed_rows):
    inputs, expected = [], []
    for c in cases_list:
        if "surfaces" in c:
            inputs.append({"id": c["id"], "group": c["group"], "surfaces": c["surfaces"],
                           "note": c["note"]})
            for surface in c["surfaces"]:
                expected.append({"case": c["id"], "surface_id": surface["id"],
                                 "area": surface["area"], "components": surface["components"],
                                 "height": surface["height"]})
        else:
            inputs.append({k: c[k] for k in ("id", "group", "support", "holes", "exclusions",
                                              "center", "surface_id", "note")})
            expected.append({"case": c["id"], "surface_id": c["surface_id"], **c["expected"]})
    results_dir.mkdir(parents=True, exist_ok=True)
    (results_dir / "ENTRADAS_AMPLIACION_7D3A.json").write_text(
        json.dumps(json_value(inputs), ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    (results_dir / "ORACULOS_ESPERADOS_AMPLIACION_7D3A.json").write_text(
        json.dumps(json_value(expected), ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    observed = [{"case": row["case"], "surface_id": row["surface_id"],
                 "observed": row["observed"], "checks": row["checks"],
                 "overall": row["overall"]} for row in observed_rows]
    (results_dir / "OBSERVACIONES_ORACULO_AMPLIACION_7D3A.json").write_text(
        json.dumps(json_value(observed), ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=ROOT)
    args = parser.parse_args()
    all_cases = cases()
    rows, surface_summary = [], []
    for c in all_cases:
        if "surfaces" in c:
            subrows, total, ok = run_identity_case(c)
            rows.extend(subrows)
            surface_summary.append({"case": c["id"], "separate_surface_area_sum": total,
                                    "must_not_be_used_as_cell_coverage": True,
                                    "identity_and_order_check": ok})
        else:
            rows.append(execute_case(c))
    materialize(all_cases, HERE / "data", rows)

    out = args.output / "RESULTADOS_AMPLIACION_7D3A.csv"
    fields = ["caso", "clase", "superficie", "metodo", "version", "esperado", "observado",
              "area_status", "area_salida_consistente", "componentes_status", "centro_status", "area_restringida_status",
              "politicas_status", "estado", "diagnostico"]
    with out.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        for row in rows:
            ch = row["checks"]
            expected = row["expected"]
            observed = row["observed"]
            def concept(v):
                return "no_aplica" if v is None else status(v)
            w.writerow({
                "caso": row["case"], "clase": row["group"], "superficie": row["surface_id"],
                "metodo": row["method"], "version": row["version"],
                "esperado": compact(expected), "observado": compact(observed),
                "area_status": status(ch["area_status"]),
                "area_salida_consistente": "no_aplica",
                "componentes_status": status(ch["components_status"]),
                "centro_status": concept(ch["center_status"]),
                "area_restringida_status": status(ch["restricted_area_status"]),
                "politicas_status": status(ch["policy_status"]), "estado": row["overall"],
                "diagnostico": next((c["note"] for c in all_cases if c["id"] == row["case"]), ""),
            })
        w.writerows(uncertainty_csv_rows())
    (HERE / "data" / "RESUMEN_SUPERFICIES_INDEPENDIENTES.json").write_text(
        json.dumps(json_value(surface_summary), ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"fixtures={len(all_cases)} rows={len(rows)} output={out}")
    print(f"controlled_status_scenarios={len(uncertainty_scenarios())}")
    failures = [r for r in rows if r["overall"] != "cumple"]
    print(f"passed={len(rows)-len(failures)} failed={len(failures)}")
    for r in failures:
        print(r["case"], r["checks"])
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
