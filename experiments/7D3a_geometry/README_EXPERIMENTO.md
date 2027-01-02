# Banco aislado de geometría 7D.3a

Este banco compara algoritmos de intersección planar, diferencias por huecos, uniones de exclusiones, clasificación del centro y componentes. No forma parte del producto ni se agrega al CMake principal. Las entradas son anillos XY sintéticos en coordenadas locales; no se escriben proyectos, escenas ni distribuciones del usuario.

## Preparación

Requisitos observados: Windows x86-64, C++17, CMake 3.30.5, Ninja 1.12.1, GCC MinGW-w64 15.1.0 y Python 3. Ejecutar desde PowerShell. Se antepone temporalmente el directorio `bin` de MinGW a `PATH` para compilar y cargar las DLL del ejecutable; el script no cambia variables persistentes.

```powershell
Set-ExecutionPolicy -Scope Process Bypass
./experiments/7D3a_geometry/fetch_dependencies.ps1
$env:PATH = 'C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;' + $env:PATH
$cmake = 'C:\Qt\Tools\CMake_64\bin\cmake.exe'
$ninja = 'C:\Qt\Tools\Ninja\ninja.exe'
$cxx = 'C:\Qt\Tools\mingw1510_64\bin\g++.exe'
$lab = 'experiments/7D3a_geometry'
```

The dependency fetcher checks every archive against `dependencies.lock.json`. Boost extraction keeps only its `boost/` header tree. All sources stay under this experiment's `deps/` directory.

## Independent Release builds

```powershell
& $cmake -S $lab -B "$lab/build-release" -G Ninja -DCMAKE_MAKE_PROGRAM=$ninja -DCMAKE_CXX_COMPILER=$cxx
& $cmake --build "$lab/build-release" --parallel 1

& $cmake -S $lab -B "$lab/build-boost-release" -G Ninja -DCMAKE_MAKE_PROGRAM=$ninja -DCMAKE_CXX_COMPILER=$cxx -DWITH_BOOST=ON
& $cmake --build "$lab/build-boost-release" --parallel 1

& $cmake -S $lab -B "$lab/build-cgal-release" -G Ninja -DCMAKE_MAKE_PROGRAM=$ninja -DCMAKE_CXX_COMPILER=$cxx -DWITH_CGAL=ON
& $cmake --build "$lab/build-cgal-release" --parallel 1

& $cmake -S $lab -B "$lab/build-cgal-exact-release" -G Ninja -DCMAKE_MAKE_PROGRAM=$ninja -DCMAKE_CXX_COMPILER=$cxx -DWITH_CGAL=ON -DCGAL_EXACT=ON
& $cmake --build "$lab/build-cgal-exact-release" --parallel 1

& $cmake -S $lab -B "$lab/build-geos-release" -G Ninja -DCMAKE_MAKE_PROGRAM=$ninja -DCMAKE_CXX_COMPILER=$cxx -DWITH_GEOS=ON
& $cmake --build "$lab/build-geos-release" --parallel 1
```

The build uses C++17 and Release flags `-O3 -DNDEBUG -ffp-contract=off`. CGAL builds also use `-frounding-math`; exact CGAL uses Boost.Multiprecision and does not use GMP. Do not use a build directory outside this experiment.

## Reproduce checks and measurements

```powershell
python "$lab/run.py" "$lab/build-release/lab.exe" "$lab/results-verified" --methods A,B,B2,C6,C9 --only cases
python "$lab/run.py" "$lab/build-boost-release/lab.exe" "$lab/results-boost" --methods D --only cases
python "$lab/run.py" "$lab/build-cgal-release/lab.exe" "$lab/results-cgal" --methods E --cgal-kernel EPICK --only cases
python "$lab/run.py" "$lab/build-cgal-exact-release/lab.exe" "$lab/results-cgal-exact" --methods E --cgal-kernel EPECK --only cases
python "$lab/run.py" "$lab/build-geos-release/lab.exe" "$lab/results-geos" --methods F --only cases
python "$lab/merge_results.py"
```

For benchmarks, use the same commands with `--only bench` and the corresponding `results-bench-*` output directory. Each supported workload is repeated three times. The harness records a separate single-run cancellation check. Its 100,000-candidate runs include only simple, sparse, and repeated independent surface cases; complex and 20-exclusion workloads stop at 10,000. Per-process timeouts are 240 seconds. Results are grouped only after all raw rows are written.

`cases.py` fixes random data with seed `73143`. `oracle.py` uses rational arithmetic over the binary64 input values and vertical decomposition; it does not call any C++ adapter. Fixture expectations are separately authored and checked against the oracle before comparison. `run.py` leaves raw status and diagnostic values in the CSV, including failures and indeterminate quantized cases.

## Methods

| Tag | Method |
| --- | --- |
| A | Rectangle intersection and convex Sutherland–Hodgman clipping |
| B / B2 | Two ear-clipping vertex orderings, triangle clipping and area summation |
| C6 / C9 | Clipper2 Paths64 with integer scales 10^6 / 10^9 |
| C_local | Clipper2 with exclusion union repeated per cell |
| D | Boost.Geometry with exclusion union prepared per surface |
| E EPICK / EPECK | CGAL Polygon_set_2 with inexact / exact constructions |
| F | GEOS C API with exclusion union prepared per surface |
| ref | Independent Python rational oracle and analytic diagnostics |

The benchmark `levels` workload represents repeated independent planar surface instances. The 2D adapters do not model distinct Y elevations or merge surfaces. It is not evidence of 3D or runtime performance.

## Ampliación experimental 7D.3a

La ampliación conserva los casos, resultados y comandos originales anteriores. Los casos nuevos, resultados esperados y observaciones de bibliotecas se guardan bajo `experiments/7D3a_geometry/ampliacion/data/`; los CSV entregables se escriben en la raíz del workspace. El subproyecto no altera el CMake principal.

Configurar y compilar las implementaciones comparadas y el probe de transformaciones reales del producto:

```powershell
$extension = 'experiments/7D3a_geometry/ampliacion'
$extensionBuild = "$extension/build-ninja"
$env:PATH = 'C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;' + $env:PATH
& 'C:\Qt\Tools\CMake_64\bin\cmake.exe' -S $extension -B $extensionBuild -G Ninja -DCMAKE_BUILD_TYPE=Release
& 'C:\Qt\Tools\CMake_64\bin\cmake.exe' --build $extensionBuild --target component_probe transform_probe --parallel 2
```

Reproducir oráculos analíticos, salidas directas/adaptadas y el benchmark focal:

```powershell
python "$extension/run_ampliacion.py"
python "$extension/run_native.py" "$extensionBuild/component_probe.exe"
python "$extension/benchmark_ampliacion.py" "$extensionBuild/component_probe.exe" BENCHMARK_AMPLIACION_7D3A.csv
python "$extension/benchmark_adapter.py"
python "$extension/run_transform.py" "$extensionBuild/transform_probe.exe"
```

`run_ampliacion.py` compara 56 registros geométricos con expectativas analíticas y añade ocho sondas de estado controladas. `run_native.py` ejecuta 56 registros por tres métodos (Clipper2 escalas 10^6 y 10^9, Boost.Geometry) y registra el resultado directo y la reconstrucción racional posterior. `benchmark_ampliacion.py` registra 90 mediciones nativas; `benchmark_adapter.py` agrega 63 mediciones del adaptador sobre salidas guardadas, con preparación, componentes y centro separados. No se mide caché por superficie ni clasificación central dentro del backend C++ directo. `transform_probe.exe` enlaza el `src/scene/Scene.cpp` actual y compara la matriz de producto con evaluaciones `double`, `long double` y posición regional.

No ejecutar de nuevo `ctest` para reproducir únicamente los experimentos geométricos. La comprobación de las suites Release productivas registrada para esta ampliación está en `experiments/7D3a_geometry/ampliacion/PRUEBAS_AMPLIACION_7D3A.md`.
