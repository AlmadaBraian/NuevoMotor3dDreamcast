# Informe de investigación — Etapa 7D.3a

**Estado:** entregable experimental para revisión del autor. 7D.3a no se declara cerrada. No se inicia 7D.3b.

## 1. Resumen ejecutivo

Se preparó un banco aislado con 151 casos geométricos reproducibles, un oráculo racional independiente, seis alternativas (dos métodos propios y cuatro bibliotecas) y mediciones Release. Las entradas incluyen 44 casos derivados de 7C, 104 variantes sintéticas de H04 y 3 casos sintéticos de bajo nivel. Se comprobó también el cálculo de transformaciones existente.

Boost.Geometry, CGAL EPICK/EPECK y GEOS compilaron con el compilador actual. Clipper2 también compiló en dos escalas. Los mejores resultados no apuntan a un algoritmo único: las rutas propias son rápidas, pero parciales; Clipper2 es veloz con límites de cuantización y un problema observado de conteo en contacto puntual; Boost y GEOS resolvieron más topologías sintéticas en double; CGAL EPECK resolvió predicados y construcciones estrechas, con un costo mucho mayor y una cuestión de licencia relevante.

El banco identificó decisiones que deben preceder cualquier generador: semántica de continuidad positiva, tratamiento de bordes e incertidumbre, precisión heredada de las matrices float, escala de coordenadas, licencia/distribución y arquitectura de preparación por superficie. No se modifica código productivo ni formato persistente.

## 2. Autorización y alcance

Se trabajó bajo la autorización expresada para cerrar documentalmente 7D.2, registrar A-143 con sus 217 reglas, subdividir 7D.3 en 7D.3a–f e iniciar exclusivamente la evaluación experimental 7D.3a. Se permite el banco neutral, descarga local fijada por versión, compilación, ejecución y medición.

El alcance no incluye dependencia de producto, generador definitivo, cambios al CMake principal, formatos persistentes, autoría adicional, ni 7D.3b. H13 y P-161/162/163/164/171 permanecen abiertos; P-172 queda fuera del alcance.

## 3. Estado inicial del repositorio

Antes de iniciar: rama `Interfaz_grafica`, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, upstream `origin/Interfaz_grafica`, sin avance/retroceso frente al upstream. El índice tenía 135 entradas y ningún cambio staged. Ya había seis documentos oficiales modificados sin stage y seis documentos/diffs 7D.2/A-143 sin seguimiento, además del directorio experimental preexistente. Se conservaron como estado legítimo previo.

El estado exacto, los blobs del índice, el estado porcelain v2 y hashes SHA-256 de 150 archivos preexistentes se registraron en `experiments/7D3a_geometry/ESTADO_INICIAL_7D3A.json` y `BASELINE_SHA256_7D3A.csv`. No se restauró estado previo ni se alteró rama, HEAD, índice o configuración global de Git.

`cambios_cierre_7D2.diff` ya existía, era un diff separado de README/roadmap/decisiones, y pasó `git apply --reverse --check` antes de esta investigación. Su hash inicial se registró: `703489aa25e5b0b8e4971b6aeb0b3c24eebbd495741686436e53c31bfdb18845`. El registro autorizado ya estaba reflejado en el diff y en los documentos; se conservó sin editar.

## 4. Inventario de fuentes

Se leyeron íntegramente y sin truncamiento `README.md`, `docs/ARCHITECTURE.md`, `docs/PROJECT_FORMAT.md`, `docs/SCENE_MODEL.md`, `docs/TECHNICAL_DECISIONS.md`, `docs/ROADMAP.md`, `PROTOTIPO.md`, `INFORME_ETAPA7D1.md`, `DECISIONES_TECNICAS_7D2.md`, `AUDITORIA_CONSISTENCIA_7D2.md`, `INFORME_INCORPORACION_A143.md` y `TRAZABILIDAD_A143.md`. Se usó el documento de resoluciones complementarias desde Descargas: 10.504 bytes y SHA-256 `77bc03fe360f149483ebde7e4de99b5c8d73289768dd6d5f42b7d76d5177f3ec`. No estaba en el workspace.

Se consultaron, donde correspondía, informes y evidencia de 7B, 7C, 7C.1 y 6E, incluido el cierre histórico Release de 7C.1. La fuente original de 7A sigue ausente; su ausencia conocida no bloqueó esta fase. Los contratos A-143 gobiernan; recomendaciones históricas de investigación no los sustituyen.

Fuentes externas fijadas y verificadas por hash: Clipper2 3.0.0, Boost 1.93.0, CGAL 6.2.1 y GEOS 3.15.1. URLs, nombres de archivos y hashes están en `experiments/7D3a_geometry/dependencies.lock.json`.

## 5. Auditoría del código existente

- `src/scene/Spatial.h/.cpp` modela y valida regiones, apoyos, huecos, exclusiones y referencias. No implementa generación de casillas A-143 ni conserva componentes derivados.
- `src/scene/Scene.h/.cpp` representa puntos/rings en double, pero `Transform`/`Matrix` y la composición jerárquica se calculan en float. La evaluación espacial convierte luego el resultado a double; esa conversión no recupera bits perdidos.
- `src/editor/Surfaces.cpp` crea/edita superficies asociadas y llama a evaluación y validación existentes. No contiene un generador de cuadrícula reutilizable.
- `src/store/SceneCodec.*` persiste el esquema vigente. No se tocó.
- `tests/SpatialTest.cpp` verifica validación, referencias, límites y transformaciones existentes; no prueba A-143.
- El CMake principal produce motor/editor/pruebas. El CMake del banco es independiente. No se agregó biblioteca ni fuente al producto.
- `third_party/cgltf/cgltf.h` y la jerarquía evaluada utilizan matrices/transformaciones float, relevante para mallas y entidades transformadas.

Funciones de evaluación y validación espacial existentes pueden alimentar una futura proyección mundial, después de definir sus límites numéricos. No hay una API productiva que calcule `P`, `R`, componentes o área central. El banco incluyó `Scene.cpp`/`Spatial.cpp` solo para medir la ruta real de transformación.

**H06:** las tolerancias y predicados de generación siguen abiertos. **H07:** el validador actual rechaza cruces/anidación de contornos en general; H04 permite exclusiones independientes superpuestas en el contrato y exige una ampliación selectiva futura. El experimento no cambió esa validación ni amplió autoría. **H08:** se separó el error previo de matriz float del clipping; se observó pérdida de `0.25` en X a traslación `1e8`. **H09:** se midieron lotes, working set y cancelación; no se establecen límites de producto.

Los epsilons existentes en validación (`1e-6` para borde, `1e-7` plano, `1e-10` área, `1e-8` contacto y `1e-6` pendiente, según el código inspeccionado) pertenecen a validación de autoría. No se reutilizan como tolerancias de cobertura, continuidad, altura o clasificación de la cuadrícula.

## 6. Contrato geométrico de referencia

Se siguió A-143: cuadrícula en X/Z, origen en esquina, lado configurable, rotación e índices enteros con signo. El centro se obtiene con la fórmula aprobada. Para cada par superficie/casilla, `Q` es la región horizontal de la casilla; `S` la proyección de una sola superficie; `H` sus huecos; `E` la unión geométrica de exclusiones; `P = (Q ∩ S) \ H`; `R = P ∩ E`.

La cobertura es `area(P)/area(Q)`. `R` no reduce cobertura ni cambia la fragmentación de P. Solo P determina existencia geométrica y componentes de apoyo. Un contacto de área cero no crea una casilla. Una línea o punto sin anchura no conecta componentes 2D. Las superficies distintas se informan por separado, incluso si coinciden en X/Z o comparten índices; no se suman.

Centro, borde de apoyo, borde de hueco y borde de exclusión se clasifican por separado. La validez del apoyo central no equivale a compatibilidad de personajes. Exclusiones no equivalen a huecos y tampoco eliminan por sí solas la existencia geométrica. La altura central se calculó desde el plano mundial conocido únicamente cuando el centro estaba sobre apoyo válido; el banco no crea centros alternativos.

## 7. Alternativas investigadas

**A. Propios:** intersección rectangular, clipping convexo Sutherland–Hodgman, clasificación simple de punto y área. Es rápido en cajas/convexos y permite casos especializados. No resuelve por sí solo cóncavos, huecos con topología, unión de exclusiones, componentes ni incertidumbre.

**B. Triangulación:** ear clipping de polígonos simples y recorte de cada triángulo contra Q. Dos órdenes de vértices se comparan. Es un comprobador independiente de área para polígonos simples/cóncavos, pero sumar triángulos no reconstruye componentes ni demuestra que costuras artificiales desaparezcan. El banco no trata contornos autointersecados ni entradas inválidas como autoría.

**C. Clipper2:** booleanos enteros `Path64`, escala 10⁶ y 10⁹, diferencia por hueco, unión de exclusiones, intersección restringida y árbol de salida. Se examinó cuantización/rango y componente por área. La versión 3.0.0 cambió el repositorio upstream y no conserva completa compatibilidad de API 2.x.

**D. Boost.Geometry:** intersección/diferencia/unión con polígonos y multipolígonos en double. Se preparó la unión E por superficie y se midió una ruta repetida por celda solo en Clipper como control comparable.

**E. CGAL:** `Polygon_set_2` con EPICK (predicados exactos/construcciones inexactas) y EPECK (predicados y construcciones exactos). Para EPECK se usó `boost::multiprecision::cpp_rational`.

**F. GEOS:** API C reentrante, overlay de floating precision, `Polygon`/`MultiPolygon`, unión E preparada por superficie y visita recursiva de componentes.

Las bibliotecas booleanas reciben anillos simples válidos en los casos funcionales. No se presentan pruebas de contornos inválidos/autointersecados ni de autoría ampliada como ejecutadas.

## 8. Dependencias y licencias

| Biblioteca | Evidencia de fuente/build | Licencia declarada por upstream | Requisitos/dependencias observados | Integración y mantenimiento |
| --- | --- | --- | --- | --- |
| Clipper2 3.0.0 | Tag oficial y ZIP verificado; compiló con C++17/MinGW | Boost Software License 1.0 | C++17, CMake, sin dependencia transitiva en el uso ensayado; enteros escalados | Muy pequeño frente a las suites generales. La rama 3.0 es nueva y tiene cambios de API; fijar release y plan de actualización. |
| Boost.Geometry 1.93.0 | Archivo oficial; headers fijados; compiló con C++17 | Boost Software License 1.0 | Header-only para la parte usada; Boost headers, también usados por EPECK | El archivo completo es grande; se extrajo solo `boost/`. Compilación pesada. Portátil, sin biblioteca binaria requerida. |
| CGAL 6.2.1 | Release/tag verificado; EPICK y EPECK compilaron | `Polygon_set_2` bajo GPL; CGAL ofrece licencias GPL/LGPL según paquete y opción comercial | Boost headers; para exactitud se usó Boost.Multiprecision en vez de GMP/MPFR; C++17 en esta build | Plantillas y configuración complejas. La primera configuración exacta falló por macros/backend incompletos; la build corregida sí compiló. Debe revisarse compatibilidad legal con distribución prevista. |
| GEOS 3.15.1 | Tarball oficial verificado; CMake local compiló 481 pasos Ninja | LGPL-2.1-or-later | CMake; sin dependencia externa requerida en la configuración usada; API C estable frente a API C++ menos estable | C++17 según fuente local. Compilación completa y estática funcionó. Una distribución estática exige análisis de obligaciones LGPL. Upstream publica período de soporte de esta versión. |

No se instalaron paquetes, bibliotecas ni herramientas globalmente. Las fuentes descargadas estuvieron aisladas en `experiments/7D3a_geometry/deps/`. El CMake raíz no se modificó. La matriz y las URLs oficiales están en [MATRIZ_ALGORITMOS_7D3A.md](MATRIZ_ALGORITMOS_7D3A.md).

## 9. Metodología experimental

La entrada funcional común es un anillo S, listas de anillos H/E, parámetros de grilla, plano y expectativas. C++ opera sobre un Q normalizado unitario; Python escala áreas por `lado²`. `cases.py` define 151 entradas, con semilla fija `73143` para 32 exclusiones aleatorias. Cada aleatoria tiene secuencia original, invertida y duplicada (96 filas metamórficas). `oracle.py` interpreta cada double como la fracción racional exacta del valor binario recibido y calcula una descomposición vertical independiente de los adaptadores.

Antes de comparar métodos se cotejan expectativas analíticas con el oráculo; sus áreas deben diferir como máximo `1e-12` solo en esa comprobación de fixtures. No se propuso `1e-12` como tolerancia general de producto. Además se repite la salida dos veces en procesos independientes para detectar no determinismo en la misma máquina.

Cada adaptador recibe las mismas entradas y conserva estado/fallo/diferencia. Las comprobaciones incluyen rango `0 ≤ R ≤ P ≤ Q`, políticas inclusivas, componentes, centro, identidades y altura. Un acuerdo entre bibliotecas no se tomó como prueba suficiente: se compara con áreas analíticas/fracciones y oráculo diferente.

## 10. Implementaciones experimentales

El banco vive en `experiments/7D3a_geometry/`. A/B/B2 son código acotado propio. C6/C9/C_local usan Clipper2. D usa Boost.Geometry. E selecciona EPICK/EPECK. F usa GEOS C API. `main.cpp` registra entradas/salidas y `run.py` evalúa casos y bench. La construcción usa C++17/Release (`-O3 -DNDEBUG -ffp-contract=off`) en proyectos CMake separados.

Boost, CGAL y GEOS convierten superficie/huecos/exclusiones y preparan unión E una vez por superficie. Cada casilla construye Q y hace overlay local. C6 prepara E una vez; C_local la vuelve a unir por casilla. El banco registra por separado preparación, booleano, clasificación central, componentes y total.

## 11. Casos analíticos

Se construyeron fixtures para los 40 puntos mínimos: seis casillas de rectángulo 2×3; desplazamiento parcial; rotación y coordenadas negativas; triángulo, L y U; huecos interior/atravesado/de 0.2×0.2; cero área; centros en bordes; toque puntual y puente lineal; corredores estrechos; exclusiones parciales, centrales, superpuestas, coincidentes, anidadas y contra huecos; superficies independientes a alturas distintas/coincidentes; plano inclinado; entidad y jerarquía transformadas; offsets grandes; tamaños `1e-4` y `1e5`; degeneración, entradas no finitas/guardas, overflow, umbrales exactos, 0% con contacto y cancelación. Las fixtures 17 y 18 no ejercitaron completamente los probes de unión descritos abajo.

No todo caso es autoría válida actual: 44 pertenecen al alcance probado en 7C; 104 exploran reglas H04; tres son sintéticos de bajo nivel. No se infiere permiso para contornos autointersecados, exteriores múltiples o huecos superpuestos.

Hay dos límites importantes en la evidencia de casos: `17` codifica una frontera rectangular con vértices colineales en un solo anillo; no son dos objetos de apoyo unidos. `18` es un cuadrado usado por triangulación de áreas; no ejecuta reconstrucción de componentes desde una unión de triángulos. Por tanto, la eliminación de costuras artificiales y una unión 2D explícita de soportes separados requieren un probe adicional en 7D.3b antes de afirmar que están demostradas.

## 12. Resultados de corrección

| Método | Resultado sobre 151 fixtures geométricos |
| --- | --- |
| A | 137 OK, 14 fuera de alcance (concavidad/huecos). |
| B / B2 | 150 OK, un fallo de cobertura completa estricta en `03angle`. Área observada `0.9999999999999998` frente a 1. |
| Clipper C6 / C9 | 146 OK, 4 indeterminados por escala/cercanía y un fallo de topología de contacto puntual. Hay además una fila aparte de control cancelado. |
| Boost.Geometry | 150 OK, una diferencia numérica de área absoluta `1.1102230246251565e-16`, sin cambiar política. |
| CGAL EPICK | 150 OK, un fallo de componentes de contacto puntual. |
| CGAL EPECK | 149 OK, un fallo de contacto puntual y la diferencia numérica de `1.1102230246251565e-16` en área convertida a double. |
| GEOS | 150 OK, una diferencia numérica absoluta de `1.1102230246251565e-16`, sin cambio de política. |

`03angle` demuestra que la suma de áreas trianguladas en double puede decidir incorrectamente un umbral inclusivo. En `15`, Clipper/CGAL representan el contacto de dos zonas con área positiva mediante una salida de área total correcta pero una sola región; la regla de componentes A-143 no se obtiene del conteo directo del árbol/polygon set.

El hueco de 0.2×0.2 produce cobertura 96% y centro sin apoyo, pero sigue siendo una casilla existente. La cobertura usa P; exclusiones modifican R y diagnóstico central, no P. Las superficies permanecen registros separados. El oráculo también comprobó exclusiones superpuestas, duplicadas, orden inverso y anidadas, con conteo de áreas geométricas sin suma duplicada.

Los diagnósticos numéricos independientes registraron 28 igualdades exactas y 25 diferencias de representación en posición/altura/área, ángulos, predicados, intersecciones y cuantización. Son probes deliberados de sensibilidad y no una tasa de fallos del generador.

## 13. Resultados de robustez

Las tres configuraciones de Clipper conservaron la diferencia en el caso analítico principal, pero la cuantización pierde el corredor `2^-45` a las escalas usadas y altera áreas apenas por debajo/encima del 75%. El estado `INDETERMINADO` de esos casos es una regla diagnóstica del harness basada en su nivel de escala; no es una función propia de Clipper ni un umbral aprobado.

Boost y GEOS conservaron el área pequeña positiva del caso estrecho dentro de error de redondeo observado. CGAL EPECK conservó la construcción estrecha en racional exacto y al convertir área produjo solo el redondeo informado. EPICK también pasó ese caso concreto; un éxito de fixture no demuestra robustez exacta general.

La repetición byte a byte de stdout fue estable. Las permutaciones/duplicados de exclusiones aleatorias mantuvieron el área objetivo con el oráculo. Esto cubre estas entradas acotadas, no paralelismo, plataformas distintas ni cualquier orden de vértices autoritativo.

## 14. Análisis de tolerancias

No hay tolerancia universal. Se registran por separado error de posición, ángulo, coplanaridad, área, cobertura, intersección, borde, altura, continuidad, índices, centros y normalización. El reporte de precisión incluye offsets `0`, `1e6`, `1e9`, `1e12`, `1e15`, rotaciones cardinales y cercanas, determinantes pequeños y cuantización a escalas 10⁶/10⁹.

En Clipper, `llround(coord × scale)` afecta posición y topología; celdas estrechas pueden desaparecer o fusionarse. La documentación advierte degradación de intersección con magnitudes enteras altas y rango práctico asociado a 62 bits. En double, área puede diferir pocos ULP aunque predicado/política se conserve. Los métodos probados no ofrecen diagnóstico universal de indeterminación; la aplicación futura debe conservar diagnóstico indeterminado en vez de ajustar geometría autoritativa.

Los guards propios verifican finite, lado positivo, índices int64, centros indistinguibles y producto/reserva/candidatas. Sus límites son solo del banco. Ningún número se convierte en tolerancia de movimiento o parámetro definitivo.

## 15. Transformaciones y precisión heredada

El banco llamó la evaluación real de entidades de `Spatial.cpp` en jerarquías y registró un rectángulo de prueba antes de proyectarlo. Traslaciones 0 y `1e6` conservaron la posición esperada. A `1e8`, la traslación float perdió el `0.25` local; el resultado evaluado fue `100000000.0` en lugar de `100000000.25`. La proyección y recorte doble no pueden reparar ese error de upstream.

La salida `32` alimenta una geometría de superficie para aislar el efecto de la transformación de la geometría planar. Para la altura, se evalúa la ecuación del plano mundial sobre el centro de apoyo. El banco separa así: pérdida de transformación, proyección doble, cuantización de Clipper, overlay/área y evaluación de altura.

No se midió coplanaridad autoritativa en un parser nuevo ni se cambió el tipo de matrices. Futuro requiere decidir si la cuadrícula consume geometría evaluada en double o una ruta nueva con acumulación de mayor precisión y compatibilidad con datos existentes.

## 16. Componentes y continuidad

El oráculo une intervalos de barrido solo si el solape tiene ancho positivo. Dos áreas que se tocan solo en punto o línea siguen separadas; corredores de anchura positiva cuentan como una región. Cada método general emite componentes de área positiva y componente central solo si es inequívoco.

Boost y GEOS pasaron los contactos puntuales/lineales y el corredor más estrecho sintético. Clipper y CGAL mostraron que la salida regularizada puede unir cierres que solo se tocan en punto; EPECK no cambia esa semántica. Una capa futura debe reconstruir conectividad de interiores/áreas y no basarse solo en contornos de salida. Las costuras de triangulación no quedaron verificadas como una unión de triángulos; el caso 18 solo verifica área de una forma triangulable.

## 17. Huecos y exclusiones

Cada método general calcula P descontando cada hueco. E se une geométricamente antes de intersectarse con P; R se mide una vez, así duplicados/superposiciones no inflan área. Se probaron exclusiones coincidentes, anidadas, parciales, superpuestas, compartiendo borde, contra borde de hueco y repeticiones con orden invertido.

Esto es una prueba sintética de booleanos, no un cambio al validador 7C. Actualmente H07 restringe ciertos contactos de contorno. Autorizar que una entrada se use en una futura función no altera sus reglas de autoría ni su política de reparación.

## 18. Mediciones de rendimiento

Hardware visible: AMD64 Family 23 Model 1, 12 procesadores lógicos; la consulta de modelo físico y memoria fue denegada por WMI y queda explicitada. Windows 10 10.0.19045. GCC MinGW-w64 15.1.0, CMake 3.30.5, Ninja 1.12.1. Release `-O3 -DNDEBUG -ffp-contract=off`. Reloj `steady_clock`, tres repeticiones, total y fases en microsegundos.

Medianas observadas (ms por lote; simple salvo donde dice many):

| Método | 100 simple | 10k simple | 100k simple | 10k, 20 exclusiones |
| --- | ---: | ---: | ---: | ---: |
| A | 0.036 | 2.908 | 28.156 | — |
| B | 0.279 | 23.516 | 241.444 | — |
| Clipper unión preparada | 0.631 | 44.370 | 447.791 | 91.701 |
| Clipper unión por celda | — | — | — | 240.602 |
| Boost | 0.857 | 63.463 | 623.778 | 177.647 |
| CGAL EPICK | 5.467 | 368.569 | 3,589.945 | 2,776.844 |
| CGAL EPECK | 7.604 | 500.532 | 4,941.991 | 3,320.473 |
| GEOS | 2.470 | 226.326 | 2,244.798 | 551.142 |

Se midieron 100, 1.000, 10.000 y 100.000 candidatas cuando fueron seguras. Para 100.000 se omiten los casos `complex` y `many`; estos se midieron a 10.000. Los CSV guardan candidatas solicitadas y `area75_candidates`, que solo cuenta P de área ≥75% de Q; no significa aceptada, centralmente válida o libre de restricciones. También registran superficies independientes, complejidad de entrada, fases, working set, working set pico, memoria de resultados, checksum y estado.

Los tiempos incluyen un harness sintético muy pequeño y no equivalen a la aplicación real. A/B reportan su algoritmo completo en `geometry_or_boolean_us`, no una fase booleana aislada. Las bibliotecas comparten unión E por superficie; C_local repite unión por candidata. La comparación medida favorece preparación por superficie en la carga de exclusiones, pero no fija arquitectura definitiva ni actualización/caché.

## 19. Mediciones de memoria

El máximo working set a 100k simple osciló entre 7.23 MiB (A) y 8.13 MiB (GEOS). Incluye proceso, runtime y librería, y no permite aislar memoria temporal de cada operador. `result_B` y `reserved_B` cubren solo registros publicados/capacidad vectorial. No se instrumentó cada allocator ni se midió pico por operación; las cifras son límite observado del proceso de prueba, no presupuestos de producto.

La compilación Boost alcanzó alrededor de 1.3 GiB de working set según la ejecución observada. CGAL templates y la build completa GEOS también aumentan complejidad de build. No hay medición de Dreamcast.

## 20. Seguridad de recursos y cancelación

Entradas no finitas, lado no positivo, índices fuera de int64, centro indistinguible, multiplicación de dimensiones desbordada, memoria estimada y más de 100k candidatas se tratan en guards sintéticos. Se rechazan antes de llamar a algoritmos. Esos límites documentados son del banco.

La cancelación se simuló solicitando 100k y deteniéndose tras 1.234 candidatas: estado `cancelled`, cero resultados publicados. El resultado parcial no se etiquetó como generación completa. No se incorporó generación asíncrona ni cancelación al producto.

## 21. Matriz comparativa

La comparación detallada, trade-offs, cifras y fuentes están en [MATRIZ_ALGORITMOS_7D3A.md](MATRIZ_ALGORITMOS_7D3A.md). El consolidado bruto está en `BENCHMARK_GEOMETRIA_7D3A.csv`; resumen de 3 repeticiones en `experiments/7D3a_geometry/BENCHMARK_RESUMEN_7D3A.csv`.

## 22. Implicaciones para Dreamcast

Se distinguen geometría de autoría, generación derivada en Windows, representación optimizada futura y operaciones dinámicas futuras. Una biblioteca Windows puede preparar datos derivados sin ser el runtime de Dreamcast. Algunas consultas o cambios dinámicos podrían seguir requiriendo operaciones en runtime; no se asume que exportación resuelva todo.

Los 16 MiB RAM principal, 8 MiB video y 2 MiB sonido son referencias físicas, no presupuesto disponible para A-143. Esta fase no midió Dreamcast ni añade exportación, runtime o formato.

## 23. Recomendación técnica

No adoptar todavía una biblioteca. Mantener como candidata una ruta híbrida futura: especializaciones para rectángulo/convexo con validación de dominio, backend de booleanos para casos generales, reconstrucción explícita de componentes según H03 y un oráculo de mayor precisión en pruebas. Clipper2 fue el más rápido de los booleanos medidos; sus resultados por escala/contacto requieren adaptación. Boost ofrece un punto medio permisivo y compiló limpio, pero no da exactitud. GEOS pasó las topologías de contacto probadas y tiene mayor costo medido. CGAL EPECK es útil como comprobador exacto y resultó más lento; la licencia del paquete debe resolverse.

La investigación siguiente debe comparar backend y especializaciones con idéntica preparación por superficie y fijar diagnósticos/semántica de continuidad, sin convertir tiempos Windows a límites de producto. Esta recomendación no selecciona dependencia ni autoriza integración.

## 24. Alternativas descartadas y motivos

No se descarta definitivamente una biblioteca general. Se descartan como solución única probada: clipping propio (dominio incompleto), suma triangulada (fallo por ULP y sin componentes), extracción directa de componentes de Clipper/CGAL (contacto puntual) y float overlay sin diagnóstico como garantía universal. C9 no se midió por rendimiento separado al compartir backend con C6. EPECK no se propone como generador principal por costo y GPL del paquete ensayado; queda como referencia exacta posible sujeto a licencia.

## 25. Limitaciones de evidencia

Solo se compiló/ejecutó en Windows, GCC MinGW, y un equipo. No hay variación entre compiladores/SO, hardware de destino ni perfil de producción. El modelo de entradas usa anillos 2D simples y válidos. No prueba contornos auto-intersectados, huecos superpuestos, múltiples anillos exteriores autoritativos, mallas no coplanares ni todas las rotaciones/traslaciones posibles.

Faltan pruebas explícitas de unión de triángulos con eliminación de costura, unión de dos objetos de apoyo con borde compartido, políticas de normalización de configuración, representabilidad de identidad persistente, modo concurrente y medición de allocator. GEOS/Boost/CGAL no exponen incertidumbre genérica en este adaptador. Los random se limitan a rectángulos con endpoints de rejilla racional y semilla fija.

El caso `32` usa la evaluación real, pero no sustituye una campaña completa de transformaciones mal condicionadas. Los resultados de 7C pueden incluir dependencias de herramientas DLL; las pruebas de producto se ejecutaron con PATH de proceso, sin cambiar el entorno permanente.

## 26. Decisiones que requieren aprobación

1. Semántica final para continuidad de componentes frente a conjuntos cerrados que comparten punto o borde, incluyendo la evidencia representable exigida por H02/H03.
2. Política de `INDETERMINADO`: qué resultados se exponen cuando error/rango no permite decidir umbral o borde.
3. Precisión de entrada y proyección: qué pérdida heredada de float se tolera y cuándo se rechaza con diagnóstico.
4. Reglas explícitas de frontera para centro en apoyo/hueco/exclusión.
5. Revisión legal de CGAL GPL y GEOS LGPL frente al modo de distribución previsto; aceptación de BSL de Clipper/Boost.
6. Criterios de rendimiento/memoria por destino y decisión posterior de backend/híbrido.
7. Alcance y autorización de 7D.3b. Ninguna dependencia ni arquitectura se selecciona aquí.

## 27. Propuesta de alcance de 7D.3b

Proponer un spike neutral de contratos internos, todavía no código productivo: (a) incorporar los casos faltantes de unión de soportes y costuras de triangulación; (b) contrastar componentes por interiores con un método independiente; (c) modelar resultados clasificados/indeterminados y diagnóstico por operación; (d) comparar geometría global y local bajo preparación por superficie, incluyendo invalidez/cache y cancelación; (e) definir entradas válidas de 7C/H04 sin ampliar autoría; y (f) repetir una muestra en segundo compilador. La etapa no debería elegir persistencia, implementar editor ni comenzar movimiento/conectividad.

Esta es una propuesta para aprobación, no el inicio de 7D.3b.

## 28. Regresiones

Pruebas productivas existentes Release: el primer CTest no pudo iniciar porque faltaban DLL de Qt/MinGW en PATH (`0xc0000135`). Se repitió con PATH limitado al proceso, sin cambiar variables globales: **17/17 suites pasaron en 277.63 s**, igual que la referencia de cierre 7C.1. El fallo de arranque se conserva como diagnóstico de entorno y no se atribuye a producto.

El registro de comando y resultado está en [`experiments/7D3a_geometry/PRUEBAS_EXISTENTES_7D3A.md`](experiments/7D3a_geometry/PRUEBAS_EXISTENTES_7D3A.md).

Los casos experimentales conservaron los fallos y diferencias arriba descritos; no se cambiaron expectativas para obtener resultado favorable. El primer intento de CGAL EPECK sin backend Boost.MP falló al compilar; la configuración documentada/corregida construyó y ejecutó.

## 29. Integridad final del workspace

Se preservaron rama/HEAD/índice y las seis modificaciones documentales legítimas iniciales. El contenido nuevo fuera de los experimentos es `INFORME_ETAPA7D3A.md`, `RESULTADOS_GEOMETRIA_7D3A.csv`, `BENCHMARK_GEOMETRIA_7D3A.csv`, `MATRIZ_ALGORITMOS_7D3A.md` e `INVENTARIO_7D3A.md`. El cambio documental 7D.2 sigue separado en el `cambios_cierre_7D2.diff` previo.

No se tocaron código productivo, CMake raíz, registros normativos A-143, proyectos, catálogos, escenas ni distribuciones anteriores. El inventario registra los hashes de archivos, el diff previo, los resultados de las pruebas, `git diff --check` y el estado final.

## 30. Conclusión

Hay evidencia suficiente para revisar compromisos y riesgos, pero no para cerrar unilateralmente 7D.3a ni elegir una biblioteca. El banco deja resultados brutos, fallos, límites y scripts de reproducción. Quedan pendientes decisiones de semántica, diagnóstico, precisión, licencia y alcance. La aprobación expresa del autor sigue siendo necesaria para cerrar 7D.3a y para iniciar una etapa posterior.
