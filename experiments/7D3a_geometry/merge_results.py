"""Consolidate the recorded per-method experimental CSVs at the workspace root."""
import csv
import statistics
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent


def read_csv(path):
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        return reader.fieldnames, list(reader)


case_sources = [
    (HERE / "results-verified/RESULTADOS_GEOMETRIA_7D3A.csv", None),
    (HERE / "results-boost/RESULTADOS_GEOMETRIA_7D3A.csv", {"D"}),
    (HERE / "results-cgal/RESULTADOS_GEOMETRIA_7D3A.csv", {"E"}),
    (HERE / "results-cgal-exact/RESULTADOS_GEOMETRIA_7D3A.csv", {"E"}),
    (HERE / "results-geos/RESULTADOS_GEOMETRIA_7D3A.csv", {"F"}),
]
case_header = None
case_rows = []
for path, methods in case_sources:
    header, rows = read_csv(path)
    if case_header is None:
        case_header = header
    elif header != case_header:
        raise RuntimeError(f"Inconsistent result columns: {path}")
    case_rows.extend(r for r in rows if methods is None or r["metodo"] in methods)

case_dest = ROOT / "RESULTADOS_GEOMETRIA_7D3A.csv"
with case_dest.open("w", encoding="utf-8", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=case_header)
    writer.writeheader()
    writer.writerows(case_rows)

bench_sources = [
    (HERE / "results-bench-base/BENCHMARK_GEOMETRIA_7D3A.csv", None),
    (HERE / "results-bench-boost/BENCHMARK_GEOMETRIA_7D3A.csv", {"D"}),
    (HERE / "results-bench-cgal-epick/BENCHMARK_GEOMETRIA_7D3A.csv", {"E"}),
    (HERE / "results-bench-cgal-epeck/BENCHMARK_GEOMETRIA_7D3A.csv", {"E"}),
    (HERE / "results-bench-geos/BENCHMARK_GEOMETRIA_7D3A.csv", {"F"}),
]
bench_header = None
bench_rows = []
for path, methods in bench_sources:
    header, rows = read_csv(path)
    if bench_header is None:
        bench_header = header
    elif header != bench_header:
        raise RuntimeError(f"Inconsistent benchmark columns: {path}")
    bench_rows.extend(r for r in rows if methods is None or r["method"] in methods)

bench_dest = ROOT / "BENCHMARK_GEOMETRIA_7D3A.csv"
with bench_dest.open("w", encoding="utf-8", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=bench_header)
    writer.writeheader()
    writer.writerows(bench_rows)

groups = defaultdict(list)
for row in bench_rows:
    key = (row["method"], row["version"], row["workload"], row["requested"], row["status"])
    groups[key].append(row)
summary_dest = HERE / "BENCHMARK_RESUMEN_7D3A.csv"
summary_fields = [
    "method", "version", "workload", "requested", "status", "repeats",
    "total_min_ms", "total_median_ms", "total_max_ms", "prep_median_ms",
    "geometry_or_boolean_median_ms", "center_median_ms", "components_median_ms",
    "peak_working_set_max_B",
]
with summary_dest.open("w", encoding="utf-8", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=summary_fields)
    writer.writeheader()
    for key, rows in groups.items():
        def nums(column):
            return [float(row[column]) / 1000 for row in rows if row[column] != ""]

        total = nums("total_us")
        prep = nums("prep_us")
        boolean = nums("geometry_or_boolean_us")
        center = nums("center_us")
        components = nums("components_us")
        writer.writerow(dict(zip(summary_fields[:5], key),
            repeats=len(rows),
            total_min_ms=min(total), total_median_ms=statistics.median(total), total_max_ms=max(total),
            prep_median_ms=statistics.median(prep),
            geometry_or_boolean_median_ms=statistics.median(boolean),
            center_median_ms=statistics.median(center),
            components_median_ms=statistics.median(components) if components else "",
            peak_working_set_max_B=max(int(row["peak_ws_B"]) for row in rows)))

print(f"cases={len(case_rows)} -> {case_dest}")
print(f"benchmarks={len(bench_rows)} -> {bench_dest}")
print(f"summary={len(groups)} groups -> {summary_dest}")
