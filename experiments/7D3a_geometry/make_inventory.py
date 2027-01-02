"""Create the final file inventory and integrity summary for 7D.3a."""
import csv
import hashlib
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
BASELINE = HERE / "BASELINE_SHA256_7D3A.csv"
INVENTORY = HERE / "INVENTARIO_ARCHIVOS_7D3A.csv"
REPORT = ROOT / "INVENTARIO_7D3A.md"
GIT_SAFE = str(ROOT).replace("\\", "/")


def sha(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def git(*args):
    return subprocess.run(
        ["git", "-c", f"safe.directory={GIT_SAFE}", *args],
        cwd=ROOT, text=True, capture_output=True, check=True,
    ).stdout.strip()


def relative(path):
    return path.relative_to(ROOT).as_posix()


with BASELINE.open(encoding="utf-8-sig", newline="") as f:
    baseline = {r["path"]: r for r in csv.DictReader(f)}

expected_experiment_edits = {
    "experiments/7D3a_geometry/BOOST.cpp",
    "experiments/7D3a_geometry/CGAL.cpp",
    "experiments/7D3a_geometry/CMakeLists.txt",
    "experiments/7D3a_geometry/GEOS.cpp",
    "experiments/7D3a_geometry/lab.h",
    "experiments/7D3a_geometry/main.cpp",
    "experiments/7D3a_geometry/run.py",
}
changed, missing, unchanged = [], [], []
for name, row in baseline.items():
    path = ROOT / name
    if not path.is_file():
        missing.append(name)
        continue
    now = sha(path)
    if now == row["sha256"]:
        unchanged.append(name)
    else:
        changed.append(name)

if set(changed) != expected_experiment_edits:
    raise RuntimeError(f"Unexpected pre-existing file changes: {sorted(changed)}")
if missing:
    raise RuntimeError(f"Pre-existing files are missing: {missing}")

preserved_diff = ROOT / "cambios_cierre_7D2.diff"
baseline_diff = baseline["cambios_cierre_7D2.diff"]["sha256"]
if sha(preserved_diff) != baseline_diff:
    raise RuntimeError("The pre-existing 7D.2 documentation diff changed")

artifact_paths = [
    ROOT / "INFORME_ETAPA7D3A.md",
    ROOT / "RESULTADOS_GEOMETRIA_7D3A.csv",
    ROOT / "BENCHMARK_GEOMETRIA_7D3A.csv",
    ROOT / "MATRIZ_ALGORITMOS_7D3A.md",
    ROOT / "cambios_cierre_7D2.diff",
]
for path in HERE.rglob("*"):
    if not path.is_file():
        continue
    if path in {INVENTORY, REPORT}:
        continue
    relparts = path.relative_to(HERE).parts
    if relparts[0] in {"deps", "__pycache__"} or relparts[0].startswith("build-"):
        continue
    artifact_paths.append(path)

unique = {}
for path in artifact_paths:
    unique[relative(path)] = path
artifact_paths = [unique[k] for k in sorted(unique)]

fields = ["path", "status", "bytes", "sha256", "baseline_sha256"]
with INVENTORY.open("w", encoding="utf-8", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=fields)
    writer.writeheader()
    for path in artifact_paths:
        name = relative(path)
        old = baseline.get(name)
        if name == "cambios_cierre_7D2.diff":
            status = "preexistente_preservado"
        elif old and sha(path) == old["sha256"]:
            status = "preexistente_sin_cambio"
        elif old:
            status = "preexistente_experimental_modificado"
        else:
            status = "nuevo_7D3a"
        writer.writerow({
            "path": name,
            "status": status,
            "bytes": path.stat().st_size,
            "sha256": sha(path),
            "baseline_sha256": old["sha256"] if old else "",
        })

branch = git("branch", "--show-current")
head = git("rev-parse", "HEAD")
index_changes = git("diff", "--cached", "--name-only").splitlines()
status = git("status", "--short", "--branch").splitlines()
diff_check = subprocess.run(
    ["git", "-c", f"safe.directory={GIT_SAFE}", "diff", "--check"],
    cwd=ROOT, text=True, capture_output=True,
)
reverse_check = subprocess.run(
    ["git", "-c", f"safe.directory={GIT_SAFE}", "apply", "--reverse", "--check", "cambios_cierre_7D2.diff"],
    cwd=ROOT, text=True, capture_output=True,
)

primary = [
    ROOT / "INFORME_ETAPA7D3A.md",
    ROOT / "MATRIZ_ALGORITMOS_7D3A.md",
    ROOT / "RESULTADOS_GEOMETRIA_7D3A.csv",
    ROOT / "BENCHMARK_GEOMETRIA_7D3A.csv",
    preserved_diff,
]
lines = [
    "# Inventario e integridad — 7D.3a",
    "",
    "## Estado Git",
    "",
    f"- Rama final: `{branch}`",
    f"- HEAD final: `{head}`",
    f"- Cambios en índice: {len(index_changes)}",
    f"- `git diff --check`: {'correcto' if diff_check.returncode == 0 else 'falló'}",
    f"- `git apply --reverse --check cambios_cierre_7D2.diff`: {'correcto' if reverse_check.returncode == 0 else 'falló'}",
    "- No se hizo commit, push, cambio de rama, reset ni stash.",
    "",
    "## Baseline protegido",
    "",
    f"- Archivos preexistentes registrados: {len(baseline)}.",
    f"- Sin cambio de hash: {len(unchanged)}.",
    f"- Faltantes: {len(missing)}.",
    f"- Modificados dentro del banco experimental: {len(changed)} (solo los siete fuente/configuración del banco, detallados en el CSV).",
    f"- `cambios_cierre_7D2.diff`: SHA-256 preservado `{sha(preserved_diff)}`.",
    "- No cambió ningún archivo productivo, proyecto, catálogo, escena o distribución del baseline.",
    "",
    "## Pruebas",
    "",
    "- Release, directorio `build/stage7C1`: 17/17 suites en la repetición con PATH de proceso (277.63 s). El primer arranque sin DLL en PATH falló con `0xc0000135`; no se tocó el entorno persistente.",
    "- Los resultados geométricos y estados se conservan en los CSV principales y en los CSV por método del banco.",
    "",
    "## Archivos principales",
    "",
    "| Archivo | Bytes | SHA-256 |",
    "| --- | ---: | --- |",
]
for path in primary:
    lines.append(f"| `{relative(path)}` | {path.stat().st_size} | `{sha(path)}` |")
lines += [
    "",
    "## Inventario completo",
    "",
    f"El listado completo de {len(artifact_paths)} artefactos nuevos, preservados o modificados experimentalmente, con tamaño y hash, está en [`{relative(INVENTORY)}`]({relative(INVENTORY)}). El manifiesto no incluye su propio hash ni el de este resumen para evitar una referencia recursiva.",
    "",
    "Los directorios temporales de build y las fuentes descargadas se retiraron después de verificar los resultados. `fetch_dependencies.ps1` y `dependencies.lock.json` permiten recuperarlos por versión y SHA-256; no hubo instalación global.",
    "",
    "7D.3a queda pendiente de revisión/aprobación del autor; este inventario no declara su cierre.",
]
REPORT.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"protected={len(unchanged)}/{len(baseline)} unchanged; experimental source edits={len(changed)}")
print(f"inventory={len(artifact_paths)} files; git diff --check={diff_check.returncode}; reverse diff check={reverse_check.returncode}")
