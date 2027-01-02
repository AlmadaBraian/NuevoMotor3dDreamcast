# Pruebas y reproducción de la ampliación 7D.3a

## Entorno observado

- Windows 10.0.19045, proceso x64; PowerShell 5.1.
- `PROCESSOR_IDENTIFIER`: AMD64 Family 23 Model 1 Stepping 1, AuthenticAMD; 12 procesadores lógicos reportados por el entorno.
- GCC MinGW-w64 15.1.0 (`C:\Qt\Tools\mingw1510_64\bin\g++.exe`), CMake 3.30.5, Ninja 1.12.1, Python 3.13 de 32 bits.
- Configuración Release: `-O3 -DNDEBUG -ffp-contract=off`; reloj de fase `steady_clock`; reloj de proceso Python `perf_counter_ns`.
- Las consultas WMI de modelo físico/memoria devolvieron acceso denegado. No se instaló segundo compilador. `cl.exe` y `clang++.exe` no se resolvieron en PATH de la sesión; el intento previo de configurar Visual Studio/CMake no terminó y se canceló, por lo que no cuenta como prueba cruzada.

## Reproducción de la ampliación

Los paquetes están fijados y verificados por SHA-256 en `experiments/7D3a_geometry/dependencies.lock.json`. Clipper2 y Boost se usan en este probe; CGAL/GEOS no se reconstruyen aquí.

```powershell
$extension = 'experiments/7D3a_geometry/ampliacion'
$extensionBuild = "$extension/build-ninja"
$env:PATH = 'C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;' + $env:PATH
& 'C:\Qt\Tools\CMake_64\bin\cmake.exe' -S $extension -B $extensionBuild -G Ninja -DCMAKE_BUILD_TYPE=Release
& 'C:\Qt\Tools\CMake_64\bin\cmake.exe' --build $extensionBuild --target component_probe transform_probe --parallel 2
python "$extension/run_ampliacion.py"
python "$extension/run_native.py" "$extensionBuild/component_probe.exe"
python "$extension/run_transform.py" "$extensionBuild/transform_probe.exe"
python "$extension/benchmark_ampliacion.py" "$extensionBuild/component_probe.exe" BENCHMARK_AMPLIACION_7D3A.csv
python "$extension/benchmark_adapter.py"
```

Resultados observados en esta ejecución:

- CMake configuró y generó el proyecto `ampliacion` con Ninja; ambos targets se compilaron en Release.
- Oráculo: `fixtures=50`, `rows=56`, `passed=56`, `failed=0`; más 8 sondas controladas de estado en el CSV.
- Bibliotecas: 336 filas (56 entradas × 3 variantes × directo/adaptado). Clipper2 10⁶: 35/56 directo y 36/56 adaptado; Clipper2 10⁹: 35/56 y 36/56; Boost: 55/56 en ambos canales.
- Transformación: 9 escenarios persistidos en `experiments/7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv`.
- Benchmark: 153 filas brutas; 90 de backend nativo y 63 del adaptador racional, tres repeticiones por combinación. Backend: simple/cóncava fragmentada/exclusiones múltiples a 100/1.000/10.000 candidatas, 100.000 solo simple. Centro C++ directo `no_medida`; el adaptador Python mide preparación, reconstrucción de componentes y clasificación del centro por separado. Su pico `tracemalloc` se registra hasta 1.000 candidatas y se omite en 10.000 para no distorsionar tiempos.

La salida nativa directa/adaptada se guarda en `RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv` y en `experiments/7D3a_geometry/ampliacion/data/OBSERVACIONES_BACKENDS_AMPLIACION_7D3A.jsonl`. Las entradas, expectativas y observaciones del oráculo quedan en JSON separados dentro de `data/`.

## Pruebas Release existentes

Las 17 suites del prototipo se ejecutaron sin modificar expectativas. Para cargar DLL Qt se añadió solo al proceso actual el directorio `C:\Qt\6.12.1\mingw_64\bin` junto al de MinGW:

```powershell
$env:PATH = 'C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;' + $env:PATH
ctest --test-dir build/stage7C1 --output-on-failure
ctest --test-dir build/stage7C1 -R '^import_model$' --output-on-failure
```

Resultado de la ejecución completa: **16 de 17 suites aprobaron; `import_model` expiró al timeout configurado de 45,07 s**. La repetición dirigida también expiró, a 45,11 s. La duración total que reportó CTest fue 870,89 s; `process_integrity` duró 362,32 s. No se alteraron timeouts ni pruebas. La entrega original de 7D.3a registra históricamente 17/17 aprobadas en 277,63 s; no se sustituyó ese antecedente por el resultado actual.

## Verificación de preservación

La entrega inicial tenía 151 fixtures de resultados geométricos, 1.416 filas de resultado más encabezado y 361 registros de benchmark más encabezado. Los archivos originales no se regeneraron. En el estado final se verifican sus tamaños y SHA-256 contra el inventario anterior y el registro nuevo; ver `INVENTARIO_AMPLIACION_7D3A.md`.

La rama, HEAD, índice, `git diff --check`, archivos productivos protegidos y copias de referencia se verifican al final de `INVENTARIO_AMPLIACION_7D3A.md`. No se creó commit, no se hizo push ni se modificó configuración global de Git.
