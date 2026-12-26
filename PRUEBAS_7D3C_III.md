# Reproducción y controles de III

Usar una copia de trabajo que contenga esta entrega sobre `11400d0ca0809cd9b4f48837d6f4b90c0a5f262f`, con directorios de compilación nuevos. Los comandos requieren la raíz del editor Windows, Qt 6.12.1, MinGW 15.1 x86_64 POSIX SEH, CMake 3.30.5, Ninja 1.12.1, curl y Python 3.13 con aserciones activas. [Entorno medido](resultados7D3C_III/environment.txt). Se necesita acceso de red explícito para los archivos fijados. No hay descarga en CMake del editor. Los scripts usan solo la biblioteca estándar de Python y los archivos históricos referenciados.

~~~powershell
$ErrorActionPreference = 'Stop'
$env:III_OUT = 'build/replica_III'
$lab = 'experiments/7D3c_III'
function Invoke-GeometryTrial([string]$scriptName) {
    python -B -X utf8 "$lab/$scriptName.py"
    if ($LASTEXITCODE) { throw $scriptName }
}
python -B -X utf8 tests/run_precision.py build/regression_III
if ($LASTEXITCODE) { throw 'regression inicial' }
Invoke-GeometryTrial fetch
Invoke-GeometryTrial recover
Invoke-GeometryTrial baseline
Invoke-GeometryTrial conversion
Invoke-GeometryTrial qualify
Invoke-GeometryTrial bench
Invoke-GeometryTrial points
Invoke-GeometryTrial trace
Invoke-GeometryTrial specialized
Invoke-GeometryTrial routing
Invoke-GeometryTrial states
Invoke-GeometryTrial diagnostics
Invoke-GeometryTrial licenses
Invoke-GeometryTrial environment
Invoke-GeometryTrial audit
python -B -X utf8 tests/run_precision.py build/regression_III_post
if ($LASTEXITCODE) { throw 'regression final' }
~~~

Usar otro árbol limpio para repetir. Los CSV se crean en modo exclusivo. El laboratorio reserva build/III para descargas, extracción y ejecutables. El primer intento de descarga completa de Boost pareció detenerse al alcanzar 1 MiB. Se inició una transferencia por rangos. Ambas terminaron con los mismos bytes según SHA-256. Se conservan [descarga completa](resultados7D3C_III/fetch.log) y [rangos](resultados7D3C_III/fetch_ranges.log). El procedimiento reproducible usa solo la ruta por rangos de Boost. Los archivos de CGAL y GEOS se verifican sin instalación.

## Procedencia

- [common.py](experiments/7D3c_III/common.py) importa las funciones históricas con escritura de bytecode desactivada. No ejecutar el escritor principal de run_native.py porque publica en la carpeta histórica. recover reevalúa nueve conjuntos de anillos guardados con el oráculo de bandas. baseline recompila component_probe con DEPS fuera del banco original y contrasta 18 filas por estado, área, componentes, centro y política. [Resultado](resultados7D3C_III/replay.csv). La reproducción conserva los criterios históricos, incluidas sus comparaciones escalares, separados de las comparaciones estrictas de III.
- [conversion.py](experiments/7D3c_III/conversion.py) compila bridge.cpp contra el núcleo de II y Scene/Spatial, sin modificarlo. Mide 180 centros, 12 ángulos, cinco jerarquías y rangos. En [conversion.csv](resultados7D3C_III/conversion.csv) se separan pérdida de casting, representación de backend y discrepancia final. Las coordenadas se contrastan como fracciones del valor binario. Clipper usa magnitud escalada limitada a 10¹⁵ y entero más próximo con empates alejados de cero. La pérdida se registra, nunca se acepta por proximidad.
- [qualify.py](experiments/7D3c_III/qualify.py) usa 56 registros de la ampliación y 24 adicionales. Cierra u orienta según los adaptadores históricos. La referencia integra bandas verticales en Q y conecta únicamente secciones con solape positivo. La alternativa de rectángulos parte el plano por todos los extremos X/Z, suma áreas racionales de celdas abiertas y recorre vecinas por lado. Las diagonales no crean enlaces. Para cobertura completa de rectángulos cerrados en unión finita, una parte ausente del soporte exterior tendría complemento relativamente abierto en Q y área positiva. Tras probar área completa hay que excluir además el contacto cerrado con cualquier hueco. No se emplea la bandera histórica complete basada solo en área. La sonda local de sectores de relation_union se limita a los fixtures históricos y no fundamenta un predicado general.
- [points.py](experiments/7D3c_III/points.py) invoca directamente los clasificadores sobre anillos. Las columnas de significado describen el rol aislado. [routing.py](experiments/7D3c_III/routing.py) contrasta con semiplanos originales en convexos y conserva por separado la referencia de área central. [specialized.py](experiments/7D3c_III/specialized.py) recorta polígonos convexos simples contra cuatro semiplanos de Q con intersecciones racionales y área por determinantes. A20 se descompone manualmente en dos pares tira-triángulo para contrastar sus áreas.
- [trace.py](experiments/7D3c_III/trace.py) compila trace.cpp reutilizando las funciones históricas anteriores a main. Native.cpp incluye el archivo histórico y renombra su main para compartir funciones. GCC advirtió que ese punto de entrada renombrado, nunca invocado, carece de retorno explícito al final. Se conserva en [commands.log](resultados7D3C_III/commands.log). No se modificó la fuente histórica. Los ejecutables usan C++17, -O3, -DNDEBUG y -ffp-contract=off. El núcleo de las regresiones conserva sus opciones originales. El objetivo CMake histórico define CLIPPER2_MAX_DECIMAL_PRECISION=8. Las pruebas emplean Paths64, sin pasos implícitos de PathsD.
- [states.py](experiments/7D3c_III/states.py) inyecta estados sintéticos. El rechazo de clase incorrecta durante cancelación se conserva además mediante H07. [diagnostics.py](experiments/7D3c_III/diagnostics.py) deriva causas, consecuencias y alternativas por propiedad sin borrar los resultados originales. [audit.py](experiments/7D3c_III/audit.py) controla cantidades y relaciones comprobables. Un control exitoso del banco puede incluir resultados geométricos incorrectos.

## Medición

[bench.py](experiments/7D3c_III/bench.py) lanza un proceso nuevo por método, carga y repetición. Tres órdenes rotados, sin descarte de arranque. Alterna un rectángulo que recorta a 3/4 y dos mitades con hueco de 1/64. El valor de control combina área, clasificación y recuento. El reloj estable mide preparación con unión, booleanas restantes, extracción de anillos, consulta de punto sobre el primer anillo, comprobaciones de fixture y recorte especializado de las filas rectangulares. El total incluye bucle y checksum. La columna externa incluye lanzamiento y E/S. En el banco de exactitud, el oráculo Python informa tiempos de reconstrucción por anillo de salida, fuera del ciclo nativo.

La memoria de registros se mide por capacidad del vector multiplicada por tamaño de fila. GetProcessMemoryInfo registra conjunto residente inicial, final y pico vital del proceso en bytes. El máximo no permite aislar temporales por llamada ni sustituye un perfil del asignador. [Alternativas Python](resultados7D3C_III/alternative_bench.csv) usan tres repeticiones de 100 y 1000 recortes y medición separada por tracemalloc con resultados retenidos, sin atribuir memoria nativa a Python. Las interrupciones se solicitan entre candidatos. No se fuerza falta real de memoria.

## Regresiones

| Corrida | Sin editor | Con editor |
|---|---|---|
| Inicial | [6/6, 0,25 s](resultados7D3C_III/neutral_ctest.log) | [6/6, 0,96 s](resultados7D3C_III/editor_ctest.log) |
| Posterior | [6/6, 0,10 s](resultados7D3C_III/post_neutral_ctest.log) | [6/6, 0,12 s](resultados7D3C_III/post_editor_ctest.log) |

Se ejecutaron scene, spatial, grid_foundations, grid_contracts, grid_review y grid_precision. H01–H07 pasaron en las cuatro corridas. Los archivos comparacion.csv e indices.csv de ambas reproducciones coincidieron línea a línea con los de II. El ejecutor conserva los originales bajo build. En la entrega se incluyen logs de configuración, compilación y CTest con finales LF y sin espacios finales. La advertencia WrapVulkanHeaders no impidió configurar. No hubo suites fallidas en III. El timeout de import_model sigue en 45 s, sin ejecutar las 17 regresiones de V. No se ejecutó el editor visual.
