# 7D.3c-IV · Generación geométrica en memoria

27/12/2026 · Interfaz_grafica · base y HEAD local `37169bdd2016619eee223d3e27a3eb0d436ad988`. Entrega para auditoría independiente y aceptación del autor. V no iniciada.

**Resultado.** El núcleo genera apoyo por superficie con las tres políticas y ejes cardinales exactos. Las pruebas focales Release pasaron en ambas configuraciones. El contraste de 100 casos por configuración coincidió con el oráculo. La carga adicional de hueco decimal quedó bloqueada en la preparación de II y el ejecutor conjunto devolvió 1. Tampoco se habilitó la generación con giro oblicuo. El alcance completo de A-146 sigue pendiente.

## Alcance y condiciones de habilitación

El autor autorizó Boost.Geometry 1.93.0 con Boost.Multiprecision `cpp_rational` como backend inicial condicionado para Windows. [Origen oficial](https://archives.boost.io/release/1.93.0/source/boost_1_93_0.zip), SHA-256 recalculado `bbd41bccca000a50cb1b7ad0cd62a852978edbb851a222a613601b2d35092b6c`. [Preparación local](cmake/PrepareGridBoost.cmake) verifica el archivo antes de extraer. Se usó la extracción existente de III y se comprobó la versión por compilación. Una raíz externa requiere verificación previa del operador. CMake no descarga bibliotecas.

Cabeceras privadas, sin enlace a DLL geométrica, CGAL ni Clipper2. [BSL 1.0](https://www.boost.org/LICENSE_1_0.txt) para Geometry y Multiprecision. Preservar avisos y texto en fuentes y derivados, con la excepción documentada para copias exclusivamente en código objeto generado. Antes de distribuir revisar transitivas, avisos, runtimes, Qt y portable según [III](DEPENDENCIAS_7D3C_III.md). No se distribuye Boost con la entrega. La inspección de importaciones directas de grid_generation_test.exe con editor mostró libgcc_s_seh-1, KERNEL32, msvcrt y libstdc++-6, sin Qt ni OpenGL. No se impone dependencia a Dreamcast.

[Generation.h](src/grid/Generation.h) define la interfaz derivada. `generate` recibe un contexto y las superficies inmutables de `prepare`. El consumidor conserva esa instantánea y revisiones para `inspect`. `evaluateCell` admite fragmentos XZ evaluados de una misma superficie con un plano suministrado. Es una operación geométrica de nivel inferior, sin validación de autoría 3D. Una unión explícitamente vacía significa apoyo vacío conocido. No usarla para una entrada ausente. No se conectó al historial, interfaz ni escritura de documentos.

[Generation.cpp](src/grid/Generation.cpp) extrae el significando binario almacenado sin pasar por una aproximación mundial. Origen, lado, índice entero y medio paso se combinan en racionales. Se valida la coherencia del plano con los vértices preparados, las proyecciones y los huecos. Solo se consumen entradas listas de II. Las medidas devueltas son enteros o fracciones exactas como texto en memoria. La cobertura es la razón respecto del área nominal y su porcentaje se obtiene multiplicando por 100. No se redondea antes de decidir.

[Overlay.cpp](src/grid/detail/Overlay.cpp) valida anillos, normaliza orientación y cierre, une fragmentos, resta huecos y recorta en el cuadrado unidad local. [Certificate.cpp](src/grid/detail/Certificate.cpp) corta en extremos, cruces y abscisa central. En cada intervalo abierto las rectas tienen orden estable. Se contrasta la multiplicidad de salida con la pertenencia calculada desde las entradas y se integra cada banda lineal por su altura media. Se comprueba el área orientada en magnitud de cada contorno, descontando huecos. Un desacuerdo bloquea la evidencia dependiente. El verificador comparte la aritmética racional con el adaptador. No garantiza detectar cualquier fallo interno ni valida todas las etiquetas de una salida arbitraria. El núcleo deriva las propiedades de frontera requeridas de la fuente, sin publicar los polígonos regularizados como autoridad.

## Trazabilidad de los 30 incisos

Los números remiten a [C04 y C05 ratificados](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md). Evidencias principales en [pruebas de generación](tests/GridGenerationTest.cpp), [pruebas de discrepancias](tests/GridCertificateTest.cpp) y [contraste detallado](resultados7D3C_IV/run/verified.csv).

| Inciso | C04 · Generación | C05 · Centro, altura y componentes |
|---|---|---|
| 01 | Una capa por superficie y revisión. Dos rampas superpuestas | Centro único de la clave con medio paso exacto |
| 02 | Desde piso del mínimo hasta techo del máximo menos uno. Pruebas de ambos extremos int64 | Cinco clases y estados de propiedad separados |
| 03 | Candidata, existente, descartada, indeterminada y sin evaluar. El estado de capa delimita el alcance | Bordes exteriores incluidos y huecos cerrados excluidos |
| 04 | Q cerrado local, área s², índices negativos y cuatro orientaciones cardinales. Oblicuas bloqueadas | Centro en hueco con mínimo satisfecho |
| 05 | P por superficie sin descontar exclusiones | Ecuación del plano evaluado, divisor nulo diagnosticado |
| 06 | Área horizontal y fracción exactas independientes | Altura matemática conservada sin posición apoyada en huecos |
| 07 | Área unitaria más ausencia de contacto con hueco cerrado. Ensayos touchHoleEdge y touchHoleVertex | CellKey sin altura |
| 08 | Área positiva y centro apoyado | Continuidad H03 por solape transversal positivo entre bandas |
| 09 | Comparación inclusiva, vecino inferior y mínimo cero | Costuras de triangulación eliminadas por adyacencia de bandas |
| 10 | Línea y punto sin área descartados | Suma exacta de áreas por raíz contrastada con P |
| 11 | Preserva existencia y área al agotar presupuesto de componentes | Cero, uno o varios propietarios. Solo uno habilita uniqueArea |
| 12 | Restricciones sin evaluar | Una clave por casilla incluso con dos propietarios |
| 13 | Orden superficie, i, j. Descartes reconstruibles mediante inspect | Misma instantánea, contexto e índice permiten reconstruir Q y el recorte. Sin servicio de consultas |
| 14 | Presupuestos, interrupción y alcance parcial | Sin evaluación de movimiento, ocupación ni conectividad funcional |
| 15 | Ensayos analíticos y reproducción histórica | Pruebas de rampas, contactos, pertenencia múltiple y evidencia parcial |

El criterio de cobertura completa requiere además del área completa comprobar intersección de cada hueco cerrado con Q por recorte paramétrico y contención. Sobre un soporte finito cerrado una falta de pertenencia exterior deja área positiva relativa. La comprobación de huecos sigue siendo imprescindible. En el centro, los sectores incidentes distinguen costura interior y borde exterior. El contacto por un punto no une dos bandas. Las exclusiones nunca participan en la partición.

## Pruebas y reproducción

Windows 10 x64, Ryzen 5 1600X, MinGW GCC 15.1.0, C++17, CMake/Ninja, Qt 6.12.1 para la configuración ON, Python 3.13. Release con -O1 y sin fast-math para la unidad de plantillas Overlay en MinGW. Desde la raíz, con la distribución de Qt indicada en el [ejecutor](tests/run_generation.ps1), usar una ruta de resultados nueva. El primer comando requiere el ZIP fijado en build/III y puede omitirse con la extracción verificada existente.

~~~powershell
cmake -P cmake/PrepareGridBoost.cmake
& ./tests/run_generation.ps1 build/repeticion_IV
cmake --build build/IV/ON --target EnlaceNocturnoEditor -j 3
~~~

El ejecutor configura ambos árboles build/IV, compila objetivos focales y ejecuta CTest, el contraste y las mediciones. No ejecutar simultáneamente otras compilaciones en esos árboles. El último caso decimal reproduce un bloqueo y devuelve código 1 en esta máquina. El estado de cada fase debe comprobarse por separado.

- [Sin editor](resultados7D3C_IV/run/ctest_OFF.log) 8/8 en 0,12 s. [Con editor](resultados7D3C_IV/run/ctest_ON.log) 8/8 en 0,13 s. Se ejecutaron scene, spatial, grid_foundations, grid_contracts, grid_review, grid_precision, grid_generation y grid_certificate. [Editor enlazado](resultados7D3C_IV/final/editor.log). No se ejecutó la interfaz. Se preservaron H01–H07 y el timeout de import_model de 45 s. Las 17 regresiones integrales se reservan a V.
- [Reproducción](tests/run_generation.py) de 80 entradas de III y 20 complementarias de III.1 mediante el oráculo de fracciones de 7D.3a. Fueron 100/100 por configuración en área, clasificación nominal, política completa, áreas de componentes y área central. Las sondas U se recentran en el centro nominal obligatorio de Q. No son 200 geometrías distintas. La comparación de cobertura completa reutiliza la referencia de contacto de III.1. Los ensayos del adaptador aislado no demuestran que el validador histórico admita toda geometría.
- Inspección manual de las filas de ambas configuraciones. A09 mantiene una componente con corredor de 2⁻⁵³. A12 conserva dos regiones separadas, A20 produce 3/8 y 3/8. A02 conserva dos dueños sin área central única. Los contactos de hueco por arista o vértice conservan razón 1 y fallan cobertura completa. El ensayo de inyección rechaza salida ausente, desplazamiento de igual área y duplicación, y reconoce una costura válida.
- [Primer contraste](resultados7D3C_IV/replay.csv) con D07 bloqueada en OFF y ON. La operación de fragmentos se corrigió para representar la unión vacía conocida sin aceptar superficies preparadas ausentes. No se alteraron expectativas. Se descartó una configuración preliminar que pasó la cadena literal $mode a CMake y se corrigió un error de comillas del comando de pruebas. Los cachés finales confirman OFF y ON. Durante otra configuración Ninja devolvió failed recompaction, Permission denied mientras compilaba el editor en el mismo árbol. Se repitió secuencialmente. WrapVulkanHeaders ausente no impidió la compilación. Registros intermedios en [release](resultados7D3C_IV/release/) y [final](resultados7D3C_IV/final/). La ejecución de referencia es [run](resultados7D3C_IV/run/).

## Recursos y límites observados

[Mediciones brutas](resultados7D3C_IV/run/bench.csv) del [ejecutable sin editor](tests/GridGenerationBench.cpp). Un proceso por carga, una muestra final por forma y tamaño. El tiempo de generación excluye prepare. Las columnas en ns separan envolvente, operaciones de Boost, primera clasificación puntual, verificación con reconstrucción y plano. La resolución final de costuras forma parte de la verificación. Los contadores no incluyen todos los costos auxiliares. [Serie preliminar](resultados7D3C_IV/bench.csv) y [bloqueo inicial](resultados7D3C_IV/final/bench.csv) para contraste.

| Forma | Candidatos examinados | Generación ms | Bits observados | Residencia final B | Pico residente B |
|---|---:|---:|---:|---:|---:|
| Rectángulo | 100 | 17,79 | 8 | 4 386 816 | 4 390 912 |
| Rectángulo | 1.000 | 175,21 | 11 | 5 435 392 | 5 439 488 |
| Rectángulo | 10.000 | 1.574,98 | 15 | 14 913 536 | 17 833 984 |
| Rectángulo | 100.000 | 14.865,60 | 18 | 108 814 336 | 111 583 232 |
| Cóncava con hueco triangular | 1.000 | 402,88 | 11 | 5 492 736 | 5 496 832 |
| Cóncava ajustada, origen −0,1 | 1.000 | 445,20 | 118 | 5 369 856 | 5 533 696 |

En 100.000 candidatos el modelo estima 148.200.200 B de almacenamiento conservado. El conjunto residente incluye proceso y asignador y no mide directamente bytes vivos. El pico tampoco es memoria temporal aislada. La cancelación solicitada por otro hilo tras una espera de 20 ms terminó a los 28,98 ms desde el inicio, con 166 examinadas y alcance parcial. No se garantiza latencia dentro de una llamada indivisible de Boost.

Presupuestos de ejecución ajustables en Limits. Por defecto se admiten 100.000 candidatas, 256 MiB estimados, 128 vértices de entrada, 50 millones de unidades de trabajo, 4.096 bits por entero observado y 8.192 bandas. La prueba de carga habilita 500 millones de unidades. Son defensas técnicas frente a número de intersecciones cuadrático, crecimiento de denominadores y almacenamiento de resultados. Se comprueban estimaciones previas por pares de segmentos, un margen de 1 MiB y techos defensivos de 512 vértices de entrada, 2.048 de salida y 16.384 bits configurables. Los límites no cambian las reglas de existencia. Al excederlos se informa alcance parcial o propiedad indeterminada. Las mediciones de bits son máximos en puntos de control, no incluyen temporales internos de Boost. No hay cuota dura de proceso ni garantía ante agotamiento físico. No extrapolar al runtime Dreamcast.

**Bloqueos AC03.** En la carga decimal de 100 candidatos, la preparación de II devolvió Projected area unresolved al calcular el área del hueco con vértices decimales. Se examinaron cero candidatos. No se reinterpretó como soporte vacío. Para habilitarla se requiere certificar la preparación a partir de los valores originales mediante aritmética exacta o cotas demostradas. El caso de origen decimal con preparación válida sí funcionó. Para giros no cardinales hace falta demostrar cotas de proyección, enumeración y pertenencia, sin sustituir el ángulo autorizado por una aproximación. También se bloquean pérdidas heredadas, entradas no certificadas, índices fuera de rango y discrepancias del verificador. No se resuelven globalmente CB02, O01–O06, L01–L05, P-45, P-162, P-163, P-164, P-171, P-173, P-174 ni H13.

## Cambios locales

CMakeLists.txt y cmake/PrepareGridBoost.cmake fijan el entorno. En src/grid se añaden Generation.h/.cpp y detail/Rational.h, Overlay.cpp, Certificate.h/.cpp. En tests se añaden GridGenerationTest.cpp, GridCertificateTest.cpp, GridGenerationBench.cpp y run_generation.py/.ps1. Las evidencias están en resultados7D3C_IV. README.md, docs/ARCHITECTURE.md, PROJECT_STATUS.md, docs/AUTHORISATIONS.md y docs/TASKS.md registran requisitos de compilación, alcance y autorización. Sin cambios a los contratos aprobados, escena, Transform, persistencia, pruebas originales ni evidencias previas. Índice sin cambios y dos archivos locales anteriores preservados. No se realizaron commits ni publicaciones.
