"""Persist product/double/regional/long-double transform observations."""
import csv
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def main():
    exe = Path(sys.argv[1]).resolve()
    result = subprocess.run([str(exe)], text=True, capture_output=True, check=True, timeout=60)
    rows = []
    exact_x = {
        "positive_1e8_child_quarter": 100000000.25,
        "negative_1e8_child_quarter": -99999999.75,
        "positive_1e6_child_quarter": 1000000.25,
        "positive_1e8_local_point_quarter": 100000000.25,
        "positive_1e8_rotated_child": 100000000.25,
        "cancellation_two_parents": 0.25,
        "large_then_cancel": 0.25,
        "negative_large_then_cancel": 0.25,
    }
    for line in result.stdout.splitlines():
        t = line.split()
        if len(t) != 13:
            raise RuntimeError(f"unexpected transform output {line!r}")
        case = t[0]
        vals = list(map(float, t[1:]))
        actual, double, extended, regional = vals[0::3][:3], vals[1::3][:3], vals[2::3][:3], vals[9:12]
        expected = exact_x.get(case)
        rows.append({
            "caso": case,
            "metodo": "producto_float_vs_double_vs_local_double_vs_long_double",
            "version": "Scene.cpp actual workspace; MinGW-w64 GCC 15.1.0",
            "esperado_x_analitico": "" if expected is None else format(expected, ".17g"),
            "producto_world_xyz": json.dumps(actual, separators=(",", ":")),
            "double_world_xyz": json.dumps(double, separators=(",", ":")),
            "double_regional_xyz": json.dumps(regional, separators=(",", ":")),
            "long_double_reference_xyz": json.dumps(extended, separators=(",", ":")),
            "error_producto_vs_long_double_x": format(actual[0] - extended[0], ".17g"),
            "error_double_vs_long_double_x": format(double[0] - extended[0], ".17g"),
            "estado": "no_cumple" if expected is not None and actual[0] != expected else "referencia",
            "diagnostico": "regional rebase subtracts the first entity translation before double hierarchy composition",
        })
    out = HERE / "data" / "TRANSFORMACIONES_AMPLIACION_7D3A.csv"
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
    print(f"rows={len(rows)} output={out}")


if __name__ == "__main__":
    main()
