"""Measure the rational post-boolean component/center adapter on saved outputs."""
import csv
import json
import sys
import time
import tracemalloc
from fractions import Fraction as F
from pathlib import Path

from oracle import exact

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
RAW = HERE / "data" / "OBSERVACIONES_BACKENDS_AMPLIACION_7D3A.jsonl"
OUT = ROOT / "BENCHMARK_AMPLIACION_7D3A.csv"
FIELDS = ["carga", "metodo", "version", "repeticion", "candidatas", "salida_count",
          "fase", "preparacion_us", "booleanas_us", "componentes_us",
          "reconstruccion_componentes_us", "clasificacion_us", "tiempo_proceso_us",
          "memoria_estable_bytes", "pico_memoria_proceso_bytes", "memoria_python_pico_bytes",
          "checksum", "compilador", "configuracion", "diagnostico"]


def rings(value):
    return [[(F(x), F(y)) for x, y in ring] for ring in value]


def main():
    repetitions = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    outputs = {}
    for line in RAW.read_text(encoding="utf-8").splitlines():
        record = json.loads(line)
        if record["case"] not in {"A01_edge_shared", "A13_U_polygon", "C10_overlapping_exclusions"}:
            continue
        outputs[(record["method"], record["case"])] = (
            rings(record["output_outers"]), rings(record["output_holes"]), record["version"])
    loads = [("simple", "A01_edge_shared", 100), ("simple", "A01_edge_shared", 1000),
             ("concava_fragmentada", "A13_U_polygon", 100),
             ("concava_fragmentada", "A13_U_polygon", 1000),
             ("exclusiones_multiples", "C10_overlapping_exclusions", 100),
             ("exclusiones_multiples", "C10_overlapping_exclusions", 1000),
             ("simple_10000", "A01_edge_shared", 10000)]
    methods = ["Clipper2-S1e6", "Clipper2-S1e9", "Boost.Geometry"]
    adapter_rows = []
    for load, case, count in loads:
        for method in methods:
            outer, holes, version = outputs[(method, case)]
            for repetition in range(1, repetitions + 1):
                prep = component = center = checksum = 0.0
                trace_memory = count <= 1000
                if trace_memory:
                    tracemalloc.start()
                start = time.perf_counter_ns()
                for _ in range(count):
                    timings = {}
                    value = exact(outer, holes, center=(F(1, 2), F(1, 2)), timings=timings)
                    prep += timings["preparation_us"]
                    component += timings["component_reconstruction_us"]
                    center += timings["center_classification_us"]
                    checksum += float(value["area"]) + len(value["components"])
                elapsed = (time.perf_counter_ns() - start) / 1000
                if trace_memory:
                    _, peak = tracemalloc.get_traced_memory()
                    tracemalloc.stop()
                else:
                    peak = "no_medida"
                adapter_rows.append({
                    "carga": load, "metodo": method + "+RationalAdapter", "version": version + "/local-rational-v1",
                    "repeticion": repetition, "candidatas": count, "salida_count": count,
                    "fase": "adaptador_racional_post_booleanos", "preparacion_us": f"{prep:.3f}",
                    "booleanas_us": "no_aplica", "componentes_us": "no_aplica",
                    "reconstruccion_componentes_us": f"{component:.3f}",
                    "clasificacion_us": f"{center:.3f}", "tiempo_proceso_us": f"{elapsed:.3f}",
                    "memoria_estable_bytes": "no_medida", "pico_memoria_proceso_bytes": "no_medida",
                    "memoria_python_pico_bytes": peak, "checksum": f"{checksum:.17g}",
                    "compilador": "Python 3.13 (32-bit), MinGW output fixtures",
                    "configuracion": "rational exact adapter; input rings parsed before timing; tracemalloc peak",
                    "diagnostico": "reconstruye contornos guardados de un backend; C++ booleanos y JSON parse excluidos",
                })
                print(load, method, repetition, f"{elapsed/1000:.1f} ms", flush=True)
    old_rows = []
    if OUT.exists():
        with OUT.open(encoding="utf-8-sig", newline="") as f:
            old_rows = [r for r in csv.DictReader(f) if r.get("fase") != "adaptador_racional_post_booleanos"]
        for row in old_rows:
            row["fase"] = row.get("fase") or "backend_directo"
            row["reconstruccion_componentes_us"] = row.get("reconstruccion_componentes_us") or "no_aplica"
            row["memoria_python_pico_bytes"] = row.get("memoria_python_pico_bytes") or "no_aplica"
    with OUT.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS); w.writeheader(); w.writerows(old_rows); w.writerows(adapter_rows)
    print(f"native_rows={len(old_rows)} adapter_rows={len(adapter_rows)} total={len(old_rows)+len(adapter_rows)} output={OUT}")


if __name__ == "__main__":
    main()
