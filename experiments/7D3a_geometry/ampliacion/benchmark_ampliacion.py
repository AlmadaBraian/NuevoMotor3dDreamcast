"""Raw Release microbenchmarks for the 7D.3a extension geometry probe."""
import argparse
import csv
import subprocess
import time
from pathlib import Path

from cases import cases
from run_native import encode


FIELDS = ["carga", "metodo", "version", "repeticion", "candidatas", "salida_count",
          "fase", "preparacion_us", "booleanas_us", "componentes_us",
          "reconstruccion_componentes_us", "clasificacion_us",
          "tiempo_proceso_us", "memoria_estable_bytes", "pico_memoria_proceso_bytes",
          "memoria_python_pico_bytes", "checksum", "compilador", "configuracion", "diagnostico"]


def records_for(base, count, label):
    records = []
    for i in range(count):
        records.append({"id": f"{label}-{i:06d}", "support": base["support"],
                        "holes": base.get("holes", []), "exclusions": base.get("exclusions", [])})
    return records


def payload(records):
    out = []
    for r in records:
        out.extend([r["id"], encode(r["support"]), encode(r["holes"]), encode(r["exclusions"])])
    return "\n".join(out) + "\n"


def method_spec(name):
    if name == "Clipper2-S1e6": return ["clipper", "1000000"], "Clipper2 3.0.0; integer scale 1e6"
    if name == "Clipper2-S1e9": return ["clipper", "1000000000"], "Clipper2 3.0.0; integer scale 1e9"
    if name == "Boost.Geometry": return ["boost", "1"], "Boost.Geometry 1.93.0; double"
    raise ValueError(name)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("executable", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("--repetitions", type=int, default=3)
    args = p.parse_args()
    all_cases = {c["id"]: c for c in cases() if "surfaces" not in c}
    workloads = [("simple", all_cases["A01_edge_shared"]),
                 ("concava_fragmentada", all_cases["A13_U_polygon"]),
                 ("exclusiones_multiples", all_cases["C10_overlapping_exclusions"])]
    sizes = [100, 1000, 10000]
    schedule = [(name, case, n) for name, case in workloads for n in sizes]
    schedule.append(("simple_100k", all_cases["A01_edge_shared"], 100000))
    methods = ["Clipper2-S1e6", "Clipper2-S1e9", "Boost.Geometry"]
    rows = []
    exe = str(args.executable.resolve())
    for load, base, count in schedule:
        data = payload(records_for(base, count, load))
        for method in methods:
            argv, version = method_spec(method)
            for repetition in range(1, args.repetitions + 1):
                start = time.perf_counter_ns()
                proc = subprocess.run([exe, *argv, "--summary"], input=data, text=True,
                                      capture_output=True, check=True, timeout=900)
                elapsed = (time.perf_counter_ns() - start) / 1000
                t = proc.stdout.split()
                if len(t) != 8 or t[0] != "summary":
                    raise RuntimeError(f"unexpected summary {proc.stdout!r}")
                n, prep, boolean, components, stable, peak, checksum = t[1:]
                if int(n) != count:
                    raise RuntimeError(f"incomplete workload {load}: expected {count}, got {n}")
                rows.append({"carga": load, "metodo": method, "version": version,
                             "repeticion": repetition, "candidatas": count, "salida_count": int(n),
                             "fase": "backend_directo",
                             "preparacion_us": prep, "booleanas_us": boolean,
                             "componentes_us": components, "reconstruccion_componentes_us": "no_aplica",
                             "clasificacion_us": "no_medida",
                             "tiempo_proceso_us": f"{elapsed:.3f}",
                             "memoria_estable_bytes": stable, "pico_memoria_proceso_bytes": peak,
                             "memoria_python_pico_bytes": "no_aplica",
                             "checksum": checksum, "compilador": "MinGW-w64 GCC 15.1.0",
                             "configuracion": "Release, -O3 -DNDEBUG -ffp-contract=off; CMake 3.30.5/Ninja",
                             "diagnostico": "misma geometría de entrada reevaluada por candidata; sin caché por superficie"})
                print(load, method, repetition, f"{elapsed/1000:.1f} ms", flush=True)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS); w.writeheader(); w.writerows(rows)
    print(f"rows={len(rows)} output={args.output}")


if __name__ == "__main__":
    main()
