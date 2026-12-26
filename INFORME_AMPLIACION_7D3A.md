# Informe de ampliación experimental 7D.3a

**Estado:** evidencia preparada para revisión del autor. 7D.3a no se declara cerrada. No se inició 7D.3b ni se eligió backend definitivo.

## 1. Resumen ejecutivo

La ampliación agrega 50 fixtures geométricos, 56 evaluaciones por superficie y ocho sondas controladas de estados. Se compararon Clipper2 3.0.0 en escalas enteras 10⁶/10⁹ y Boost.Geometry 1.93.0 contra un oráculo racional independiente. También se compiló un probe que usa la implementación real de `Scene::worldMatrix` y compara la cadena heredada con evaluaciones `double`, `long double` y rebasadas a origen regional.

Boost.Geometry coincidió con las expectativas estrictas en 55/56 registros; el caso `A09` de un corredor de una ULP no se conservó. Clipper2 coincidió en 35/56 registros en ambas escalas; un adaptador racional posterior elevó a 36/56 al reconstruir correctamente el componente de `A20`, pero no recuperó rasgos borrados o unidos por cuantización. Varias discrepancias estrictas de área son pequeñas diferencias de representación; se informan como tales, sin aceptar un epsilon universal. El adaptador no es una prueba general de corrección.

El `Scene::worldMatrix` actual perdió 0,25 m al componer un hijo situado a 0,25 m de un padre en +100.000.000 m. La cadena `double` conserva ese desplazamiento, y el origen regional conserva la posición relativa en los casos evaluados. Convertir a double después de la matriz float no recuperaría el valor.

La medición focal tiene 153 filas Release: 90 de backend C++ y 63 del adaptador racional sobre salidas guardadas. A 10.000 candidatas, el tiempo mediano nativo de proceso fue 849/865/1.160 ms para geometría simple, 1.304/1.298/1.820 ms para cóncava fragmentada y 1.406/1.418/1.956 ms para exclusiones múltiples (Clipper 10⁶ / Clipper 10⁹ / Boost). El adaptador separa preparación, componentes y centro; su tiempo de referencia Python no se interpreta como futuro costo del producto. Los datos describen microbenchmarks Windows y no se extrapolan a Dreamcast.

## 2. Autorización y alcance

Se ejecutó la ampliación autorizada de la investigación de 7D.3a y las propuestas G01–G05 aprobadas por el autor. Se mantuvieron A-143 y H01–H04 sin edición. No se modificó código productivo, CMake principal, formatos persistentes, runtime Dreamcast ni dependencias productivas. No se seleccionó biblioteca ni tolerancia definitiva.

## 3. Estado inicial del repositorio

Antes de esta ampliación el estado observado fue rama `Interfaz_grafica`, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, índice vacío y workspace con cambios legítimos de documentación y entregables de 7D.2/7D.3a ya presentes. La consulta de Git se hizo con `-c safe.directory=...` solo para ese proceso; no se escribió configuración global.

Los documentos de proyecto ya figuraban modificados y los informes, CSV y banco previos no rastreados según el inventario de 7D.3a. Se conservaron tal cual. `INFORME_AMPLIACION_7D3A.md` y `INVENTARIO_AMPLIACION_7D3A.md` registran hashes, tamaño, estado final y diferencias preexistentes.

## 4. Documentación consultada

Se leyeron íntegramente, continuando por segmentos cuando fue necesario, README, arquitectura, formatos de proyecto/escena, decisiones técnicas, roadmap, informe y matriz originales de 7D.3a, ambos CSV originales, inventario original, instrucciones del banco y registro de las suites previas. Se revisó además `Scene.h`, `Scene.cpp`, `Spatial.cpp`, los adaptadores anteriores, generadores de casos, oráculo racional, lock de dependencias, scripts, CMake y resultados originales.

Se consultó el contrato vigente en A-143, 7D-03 a 7D-07 y H01–H04. La licencia y requisitos se contrastaron con la documentación oficial de [Clipper2](https://github.com/PolyClipping/Clipper2), [Boost.Geometry](https://www.boost.org/latest/libs/geometry/doc/html/geometry/compilation.html), [CGAL](https://doc.cgal.org/latest/Manual/thirdparty.html) y [GEOS](https://libgeos.org/usage/download/), además de los archivos de licencia del código fijado cuando estaban disponibles.

## 5. Trazabilidad G01–G05

| Propuesta | Aplicación y evidencia |
|---|---|
| G01, contrato vigente | H01–H04 y A-143 se trataron como norma. Ninguna limitación del backend altera borde, continuidad o fragmentación aprobados. No se editó documentación normativa. |
| G02, incertidumbre localizada | `U01–U08` separan propiedad verificable, estado parcial, operación no soportada, entrada inválida, cancelación y error interno. Los cambios reales de `A09`, `A12` y del probe de transformaciones se conservaron por propiedad. U01–U04 son sondas de control, no una API productiva. |
| G03, extremo a extremo | Se separó precisión de almacenamiento/jerarquía (probe `Scene.cpp`), entrada al backend, cuantización, booleanos, área y clasificación del centro. No se propuso epsilon global ni se cambió Transform productivo. |
| G04, backend neutral | Las entradas son anillos neutrales. Se ejecutaron Clipper2 y Boost; se conservan GEOS, CGAL, algoritmo propio y oráculo como referencias. No se incorpora dependencia al producto. |
| G05, casos incompletos | `A01–A20`, `B01–B04`, `C01–C16`, `D01–D10` cubren continuidad, superficies independientes, bordes, exclusiones, umbrales y precisión. `A14/A15` prueban triangulaciones alternativas y `A20` el contacto puntual en una geometría cóncava. |

## 6. Trazabilidad respecto de A-143 y H01–H04

- **A-143 / 7D-02–03:** la cuadrícula de cada fixture se mantiene como Q horizontal local; el área de apoyo se evalúa como intersección con S y resta de H. La fracción se divide por el área de Q. El mínimo es inclusivo y requiere área positiva aun con umbral 0%. Centro, existencia y política se conservan como propiedades diferentes.
- **7D-04 / H03:** exterior y vértices cuentan como apoyo; borde/vértices de hueco como hueco; borde/vértices de exclusión como restricción. El punto de centro no se desplaza. Las componentes dependen de continuidad bidimensional del interior: ni punto ni línea sin anchura las unen; una unión que forma área continua y una costura artificial no deben crear fragmentos.
- **7D-05 / H03:** fragmentos de una misma superficie se unen para sumar cobertura sin doble conteo; el centro se clasifica aparte. `A20` distingue conteo directo de Clipper del adaptador posterior.
- **7D-06 / H04:** exclusiones parcialmente superpuestas, coincidentes, anidadas y contra huecos mantienen IDs pero su geometría se une para calcular R. No afectan cobertura ni número de componentes de apoyo.
- **H01/H02:** se preservaron como contratos de configuración/identidad futura. Las pruebas B conservan identidad contextual para no inferir equivalencia persistente; esta ampliación no implementa identidad de casilla ni evidencia de continuidad de referencias.

## 7. Auditoría del banco original

El banco original ya tenía runners independientes, fixtures neutrales, oráculo de fracciones, pruebas de Clipper2, Boost, CGAL y GEOS y benchmarks separados. Su limitación reconocida era que algunos casos solo contrastaban áreas y no la unión de triangulaciones/componentes en bordes compartidos. Se conservaron el oráculo y los resultados; los nuevos escenarios se añadieron en subdirectorio propio `ampliacion/`.

El nuevo oráculo resuelve la unión horizontal por franjas racionales y conecta intervalos solo cuando hay solape de ancho positivo. La entrada efectiva de Clipper se cuantiza en C++ con `llround`, y el script reproduce esa misma representación para clasificar el centro antes de comparar políticas. El adaptador racional posterior analiza solo contornos que el backend ya emitió: no puede recuperar área ni topología eliminada en la conversión de entrada.

## 8. Resolución de las limitaciones de casos 17 y 18

La ampliación completa los dos tipos de evidencia que faltaban, sin reescribir los casos originales: `A14/A15` someten el mismo polígono cóncavo a dos particiones triangulares y comparan área/componentes; `A16/A17` cambian orden de fragmentos y orientación de vértices; `A01/A10/A20` comprueban bordes compartidos, coincidencia parcial y pinza de contacto puntual. El oráculo devuelve el mismo resultado para las triangulaciones equivalentes, y la costura no se convierte en componente.

Clipper2 directo reporta dos componentes en `A20` aunque el área total coincide. La reconstrucción racional posterior devuelve una componente y coincide con la expectativa. Boost conserva la componente directamente. Por tanto, el caso puntual demuestra una adaptación posible, pero la batería no demuestra que dicha adaptación resuelva todos los degenerados.

## 9. Nuevos casos de componentes

`A01–A12` distinguen borde/vértice/línea, solape de área positiva, corredor de ancho decreciente hasta una ULP y separación positiva diminuta. `A13–A20` cubren U cóncava, triangulaciones alternativas, permutaciones, huecos dentro de fragmentos y pinza puntual. Cada fixture registra área, número de componentes, centro cuando corresponde y salida backend directa/adaptada.

El corredor de una ULP `A09` falla en los dos modelos ejecutados: Clipper2 lo pierde en sus representaciones enteras; Boost también difiere del oráculo. `A12`, separado por una distancia positiva diminuta, se fusiona después de cuantización Clipper. Son resultados desfavorables retenidos. En anchuras superiores, el área de Clipper puede diferir de la entrada binaria en una cantidad muy pequeña aun si la topología coincide; no se declara equivalente por tolerancia.

## 10. Separación entre superficies independientes

`B01–B04` evalúan identidades UUID diferentes con proyecciones coincidentes, borde común, tres alturas, superficies geométricamente iguales, una superficie fragmentada frente a varias independientes y permutaciones del orden. Se obtienen seis registros de superficie a partir de cuatro fixtures de contexto. Cada superficie mantiene su propia cobertura/componentes/altura; el resumen de suma existe solo como diagnóstico y declara expresamente que no es cobertura de celda. No se deduce tránsito ni conexión funcional.

Estas pruebas separan la evaluación planar del contexto de identidad/altura sintético. No ejecutan una escena real ni instauran el futuro sistema productivo de identidad de casillas.

## 11. Clasificación de bordes

`C01–C06` prueban borde y vértice exterior, hueco y exclusión. `C07/C08` y `C12–C15` contrastan un valor representable inmediato a cada lado; `C09–C11/C16` comprueban límites coincidentes, superpuestos, anidados y casi coincidentes. El oráculo exacto aplica las inclusiones de 7D-04 sin epsilon.

La clasificación sobre fuente y sobre entrada representada se reporta por separado. Si `llround` convierte dos coordenadas distintas en la misma coordenada entera, el cambio es de representación del backend, no una reclasificación normativa del borde. Los casos de borde casi coincidente no autorizan una tolerancia funcional.

## 12. Cobertura y restricciones

`D01–D07` prueban cobertura completa, centro, 75% exacto y valores a ambos lados, área diminuta positiva y contacto de área nula. `D08–D10` comprueban exclusión completa, exclusión que parece dividir una región y coincidencia/superposición con un hueco. `C09–C11` verifican duplicación, superposición y anidamiento de exclusiones.

La unión evita duplicar R cuando hay exclusiones coincidentes. La cobertura y las componentes se calculan antes de restricciones. Una exclusión completa no suprime por sí sola el apoyo geométrico. Los casos no hablan de ocupación, movimiento, huella ni conectividad funcional.

## 13. Precisión heredada

`Transform::position/rotationDegrees/scale` y `Matrix` son `float`; puntos espaciales son `double`. `Scene.cpp` evalúa matriz local, multiplicación y jerarquía en `float`. `Spatial.cpp::mapped` acumula en `double`, pero recibe coeficientes de matriz ya redondeados. Por ello, castear la matriz a double en la etapa geométrica no recobra la traslación perdida.

El probe enlaza sin modificación el `src/scene/Scene.cpp` vigente. Con raíz `+100.000.000` y hijo `+0,25`, el resultado del producto es `100.000.000`, frente a `100.000.000,25` en la cadena double/long double. A `+1.000.000`, el cuarto de metro sí es representable. La cadena real también pierde desplazamientos pequeños con traslaciones de signo opuesto y el caso con giro. El CSV incluye todos los 9 escenarios, salida x/y/z y diferencia contra `long double`.

## 14. Comparación de alternativas de transformación

| Método | Qué conserva | Coste/riesgo observado |
|---|---|---|
| A. Evaluación productiva | Conserva solo lo representable por campos y matrices float actuales. Es referencia directa, no nueva solución. | Pérdida heredada reproducible; sucede antes del backend planar. No se modifica. |
| B. Composición double de los mismos campos float | Conserva valores de campos float al construir y multiplicar matrices double. | No recupera una coordenada que ya se haya redondeado al guardar en un campo float; el resultado sigue dependiendo de cómo se expresaron las transformaciones. |
| C. Origen regional rebasado | Sustrae la posición de la primera entidad antes de componer la jerarquía en double. En raíz +1e8, el cuarto de metro vuelve a estar en escala local. | Requiere escoger un origen/contexto y preservar su identidad para rebasar/reconstruir; no elimina redondeo de campos float ni reemplaza la evaluación mundial. No se midió el coste de adoptar esto en el motor. |
| D. Referencia long double | Aporta una comparación de mayor precisión para los 9 escenarios sobre MinGW-w64 x64. | En GCC 15.1, `long double` es una representación de mayor precisión local; no es un oráculo matemático general ni un comportamiento portable idéntico en MSVC. |

Se distinguen error de almacenamiento, composición jerárquica, proyección a X/Z, conversión a biblioteca, booleanos/áreas y clasificación. Las diferencias entre orden jerárquico y expresiones equivalentes aún requieren caracterización más amplia antes de una modificación productiva.

## 15. Incertidumbre localizada

U01 demuestra conservar área/cobertura verificable mientras componentes son indeterminados; U02 conserva clasificación central con cobertura indeterminada; U03 conserva cobertura con centro indeterminado; U04 reporta pérdida de información en transformación previa. En los casos parciales solo las propiedades que se pueden resolver quedan disponibles para diagnóstico; operaciones que necesitan un componente/centro indeterminado quedan bloqueadas.

U05–U08 son pruebas controladas de clasificación de estado, no geometrías: operación no soportada, entrada inválida, cancelación y error interno se registran con estados separados. Cancelación descarta resultado parcial. No se afirma que el generador productivo tenga hoy un protocolo de cancelación por propiedad. El banco anterior tiene una sonda de cancelación aislada; no se convirtió aquí en una promesa de producto.

## 16. Resultados directos y adaptados por biblioteca

Clipper2 devuelve anillos/árbol de polígonos y áreas. Boost devuelve multipolígonos. El adaptador común racional vuelve a clasificar componentes sobre los contornos emitidos. En `A20`, Clipper directo falla la cantidad por contacto puntual y el adaptador la corrige. En `A09`, la forma ya no contiene el corredor; el adaptador conserva ese fallo. En los otros cambios de topología por entrada cuantizada, ningún adaptador que reciba solo la salida puede recuperar la fuente.

Boost coincide directamente en 55 registros; en el caso `A09` la salida no conserva el corredor de una ULP. El wrapper racional no remedia el defecto porque trabaja sobre los mismos contornos. Las salidas y adaptaciones se registran por separado. El costo racional se midió aparte en Python sobre salidas guardadas; no incluye booleanos C++ ni parseo JSON.

## 17. Verificación del oráculo

El oráculo implementa operaciones de área por barrido vertical con `Fraction`; no importa ni llama Clipper, Boost, CGAL o GEOS. Las expectativas se construyen analíticamente en los fixtures y se comparan antes con el oráculo. Se guardan entradas, expectativas y observaciones del oráculo en JSON separados, observaciones de biblioteca en JSONL y CSV de comparación.

Invariantes incluidos: apoyo dentro de Q, restricción no mayor que apoyo, orden de fragmentos, permutación de superficies, exclusiones duplicadas/superpuestas, y no fusión de superficies distintas. El acuerdo del oráculo y la adaptación no es por sí solo prueba suficiente; los contactos tienen expectativas analíticas y se contrastan con dos motores de overlay independientes.

## 18. Resultados cuantitativos

| Medida | Resultado |
|---|---:|
| Fixtures geométricos nuevos | 50 |
| Filas de expectativa por superficie | 56, 56/56 cumplen con el oráculo analítico |
| Sondas controladas de estado | 8 |
| Comparaciones nativas directas/adaptadas | 336 = 56 × 3 variantes × 2 etapas |
| Clipper2 10⁶ | 35/56 directas; 36/56 adaptadas |
| Clipper2 10⁹ | 35/56 directas; 36/56 adaptadas |
| Boost.Geometry | 55/56 directas; 55/56 adaptadas |
| Benchmark focal | 153 filas brutas: 90 de backend C++ y 63 de adaptador; 3 repeticiones por carga/método |
| Transformaciones | 9 escenarios, producto + double + regional double + referencia long double |

Los conteos de “cumple” son comparaciones estrictas de área/representación/topología/centro/políticas donde esa propiedad aplica. No deben leerse como tasa estadística ni como valoración global de biblioteca. El principal fallo topológico de Clipper `A20` es solucionable por esta reconstrucción; las modificaciones de cuantización no.

## 19. Rendimiento

Windows; GCC MinGW-w64 15.1.0; CMake 3.30.5; Ninja; Release `-O3 -DNDEBUG -ffp-contract=off`; reloj `steady_clock` en fases y `perf_counter_ns` para proceso/adapter Python. Tres repeticiones. El microbenchmark C++ ejecuta una misma geometría neutral por candidata, sin caché por superficie; mide preparación por registro, booleanos, componentes y tiempo de proceso (incluye lanzamiento/entrada textual). El adaptador racional usa salidas guardadas, mide preparación, reconstrucción de componentes y clasificación de centro por separado, excluyendo booleanos C++ y parseo JSON.

| Carga, mediana ms | Clipper 10⁶ | Clipper 10⁹ | Boost |
|---|---:|---:|---:|
| 100 simple | 17.28 | 18.54 | 23.57 |
| 1.000 simple | 91.88 | 95.95 | 130.79 |
| 10.000 simple | 849.24 | 864.83 | 1.160.02 |
| 100 cóncavas fragmentadas | 20.40 | 20.62 | 26.17 |
| 1.000 cóncavas fragmentadas | 139.48 | 134.83 | 192.65 |
| 10.000 cóncavas fragmentadas | 1.303.63 | 1.298.27 | 1.820.33 |
| 100 con exclusiones múltiples | 23.51 | 23.94 | 29.60 |
| 1.000 con exclusiones múltiples | 149.12 | 155.80 | 228.02 |
| 10.000 con exclusiones múltiples | 1.406.42 | 1.418.12 | 1.955.71 |
| 100.000 simple | 8.532.64 | 8.513.86 | 12.055.14 |

#### Adaptador racional sobre salida booleana guardada

Medianas a 10.000 salidas simples, milisegundos; el trabajo Python clasifica una salida de biblioteca por candidata.

| Adaptador | Preparación racional | Componentes | Centro | Total del lote |
|---|---:|---:|---:|---:|
| Clipper2 10⁶ + racional | 1.491.85 | 4.034.16 | 4.237.73 | 9.930.38 |
| Clipper2 10⁹ + racional | 1.491.45 | 4.065.54 | 4.271.85 | 10.000.18 |
| Boost + racional | 655.76 | 1.510.86 | 1.814.13 | 4.138.38 |

A 1.000 salidas cóncavas, la fase de reconstrucción de componentes fue 1.897/1.906/1.898 ms (Clipper 10⁶ / 10⁹ / Boost); la clasificación central, 333/335/330 ms. En cargas de 100 y 1.000 candidatas se midió pico Python con `tracemalloc` (aprox. 2.1–2.7 KB en estos fixtures); no equivale a RSS ni a memoria total. Para evitar que `tracemalloc` distorsione tiempos, pico de asignaciones no se midió en 10.000. El adaptador mide resultados ya serializados a rings; el parseo JSON y los booleanos quedan excluidos.

Las fases brutas están en `BENCHMARK_AMPLIACION_7D3A.csv`. No se extrapola a otras entradas, uso de caché, editor, exportación ni Dreamcast.

## 20. Memoria

Se registró `WorkingSetSize` final y `PeakWorkingSetSize` del proceso, no memoria atribuible exclusivamente al backend. El pico mediano a 10k quedó entre aproximadamente 3,7 y 4,1 MB de proceso según método/carga. En simple 100k: Clipper 10⁶ 3.825.664 B, Clipper 10⁹ 3.829.760 B y Boost 4.034.560 B como medianas de tres ejecuciones. El CSV conserva valor por repetición.

La compilación completa del adaptador Boost consumió aproximadamente 523 MB de working set en el proceso compilador observado. No se midió allocator temporal por operador. Las cifras anteriores de CGAL/GEOS pertenecen a la entrega original y se mantienen identificadas como tales en la matriz.

## 21. Licencias y dependencias

Las versiones/archivos están fijados en `experiments/7D3a_geometry/dependencies.lock.json` con SHA-256. Clipper2 3.0.0 y Boost 1.93.0 usan BSL-1.0. Boost.Geometry es header-only. Clipper2 se construyó estáticamente dentro del ejecutable experimental; no se copió al producto. Las obligaciones de avisos/distribución deben revisarse si se propone redistribuir esos binarios.

GEOS 3.15.1 declara LGPL-2.1-or-later en el `COPYING` del tarball; requiere atención específica a enlace estático/dinámico y relinkabilidad si algún día se distribuye. CGAL 6.2.1 es por paquete: el Kernel 2D/3D declara LGPL-3.0-or-later y `Polygon_set_2` declara GPL-3.0-or-later o licencia comercial. CGAL usa C++17+, CMake y dependencias de headers/aritmética según componente; su manual indica Boost y GMP/MPFR o Boost.Multiprecision según la configuración. No se emite conclusión legal definitiva.

Referencias: [licencia BSL 1.0](https://www.boost.org/LICENSE_1_0.txt), [licencias y paquetes CGAL](https://doc.cgal.org/latest/Manual/license.html), [paquetes CGAL](https://doc.cgal.org/latest/Manual/packages.html), [licencia GEOS](https://libgeos.org/).

La compilación comparativa nueva incluye Clipper y Boost. CGAL/GEOS mantienen las pruebas de versión original, no fueron reconstruidos para esta ampliación. No se instaló biblioteca global ni se añadió dependencia al proyecto.

## 22. Consideraciones Windows/Dreamcast

Se mantienen separadas geometría de autoría, generación derivada en Windows, datos optimizados futuros, exportación y runtime. Las bibliotecas probadas en Windows no se proponen para Dreamcast automáticamente. Identidad compacta, coste de operaciones dinámicas y equivalencia de cualquier representación futura quedan abiertas. No se compilaron ni modificaron binarios Dreamcast. Las cifras físicas de memoria del hardware no se convierten en presupuesto del subsistema.

## 23. Regresiones

La fuente productiva de transformaciones se compiló y consultó en el probe, sin editarla. Las 17 suites Release existentes se ejecutaron con PATH limitado al proceso para las DLL Qt: 16 terminaron aprobadas y `import_model` agotó su timeout configurado de 45 s. Se repitió `ctest --test-dir build/stage7C1 -R '^import_model$' --output-on-failure`; volvió a agotar el timeout (45,11 s). No se cambiaron expectativas ni se atribuye el timeout a los adaptadores nuevos.

La entrega previa reportó 17/17 suites en una ejecución de 277,63 s; la diferencia actual se mantiene explícita como incidencia de regresión/entorno que el autor puede revisar. No hay test productivo modificado.

## 24. Limitaciones y casos no evaluados

No se ejecutaron Clipper/Boost en otro compilador ni sistema. Las consultas WMI de CPU/memoria fueron denegadas; se conserva el identificador de procesador visible y 12 procesadores lógicos, sin modelo físico/memoria verificados por WMI. No se midió clasificación central dentro de los adaptadores C++ directos, cacheo de unión por superficie, allocator C++ ni cancelación de una operación booleana nativa costosa. La clasificación del adaptador racional sí se midió aparte. U05–U08 son pruebas del canal de estado sintético, no de un generador real.

No se repitieron CGAL/GEOS ni se compiló el archivo GEOS de nuevo. El archivo GEOS se fijó y su `COPYING` se leyó mediante `tarfile`; la extracción con `tar.exe` falló por la falta de `bzip2`. Tampoco se hizo verificación cruzada con MSVC/Clang. No se probaron geometrías autointersecadas, anillos exteriores múltiples de autoría, entradas con huecos superpuestos no autorizados ni geometrías reales del usuario.

## 25. Recomendaciones técnicas

Mantener el modelo neutral independiente del backend y preservar por propiedad estados `cumple/no_cumple/indeterminado`, más estados de error distintos. Para futuras pruebas, usar Boost o GEOS como segundo overlay contra Clipper y un oráculo racional para entradas binarias; no considerar coincidencia de dos overlays como corrección suficiente. Si se explora Clipper, documentar la conversión y generar incertidumbre ante cotas de cuantización con evidencia reproducible; el adaptador posterior debe validar continuidad y área de forma independiente. El caso A09 impide presentar exactitud de corredores de una ULP en los candidatos de este conjunto.

Probar después evaluación regional sin cambiar todavía Transform productivo, incluyendo reglas de contexto/origen y casos grandes. Separar costo de preparación una sola vez por superficie del costo por celda y medir clasificación de centro. Estas recomendaciones no seleccionan biblioteca, escala, tolerancia o arquitectura.

## 26. Cuestiones que requieren aprobación del autor

1. Si la evidencia de componentes, superficies independientes, bordes e incertidumbre satisface las verificaciones complementarias pedidas.
2. Si se acepta la pérdida `Scene.cpp` actual como riesgo para una etapa posterior que diseñe precisión/transforms.
3. Si el timeout de `import_model` se considera una limitación de entorno a investigar antes de la siguiente etapa.
4. Si se aprueba cerrar documentalmente 7D.3a tras revisar esta evidencia o se pide una iteración adicional.

No se solicita aprobación de backend ni de implementación productiva dentro de esta entrega.

## 27. Propuesta fundamentada de cierre o continuación de 7D.3a

La ampliación resuelve con evidencia las brechas explícitas de triangulación/costuras, separación de superficies, bordes próximos, pérdida transformacional y estados parciales. Sin embargo, se observaron fallos reales de precisión/topología en A09/A12 y Clipper mantiene diferencias exactas de área por cuantización. Un suite existente también quedó en timeout. La propuesta es presentar el informe para revisión y decidir si esos límites bastan para concluir 7D.3a o si conviene un último bloque de verificación cruzada/adaptadores.

Esta propuesta no cierra la etapa ni inicia 7D.3b. Cualquier cierre requiere aprobación expresa del autor.

## 28. Estado final e integridad de archivos

Se añadieron los seis entregables raíz pedidos y el archivo suplementario `RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv`. Se añadieron fuente, scripts, entradas JSON, expectativas, observaciones JSONL, resultados transformacionales y CMake aislado bajo `experiments/7D3a_geometry/ampliacion/`; se actualizó solamente `README_EXPERIMENTO.md` para reproducir original y ampliación. No se sobrescribieron archivos originales de resultados, matriz, informe ni inventario. Las copias previas del chat permanecen iguales.

El estado final de Git, tamaños, hashes, pruebas de integridad y comandos quedan en `INVENTARIO_AMPLIACION_7D3A.md` y `PRUEBAS_AMPLIACION_7D3A.md`. `git diff --check` no sustituye la revisión de diffs preexistentes; no se hicieron commit, push, cambio de rama, reset ni stash. El cierre de esta ampliación se presenta al autor para aprobación.
