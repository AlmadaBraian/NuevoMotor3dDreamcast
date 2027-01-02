# Enlace Nocturno · 7D.3c-III · Calificación experimental

**Entrega local para revisión. No se recomienda habilitar un backend general para IV.** Los casos A09, la clasificación junto a fronteras y la pérdida de información de medida cero impiden delegar sin condiciones. La ruta híbrida merece evaluación adicional en dominios comprobables. No se solicita alterar H03, H04, CB02 ni las expectativas históricas.

Base `Interfaz_grafica` en [11400d0ca0809cd9b4f48837d6f4b90c0a5f262f](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/11400d0ca0809cd9b4f48837d6f4b90c0a5f262f), coincidente con GitHub al inicio. [II](DICTAMEN_AUDITORIA_7D3C_II.md) cerrada, referencia técnica `0bb60de260817185a949c7eb6bec7ff70e3e2f9b`. El índice inicial estaba limpio. Los dos documentos locales sin seguimiento identificados en el cierre previo permanecen fuera de la entrega.

## III-01 · Banco y antecedentes

La [investigación de 7D.3a](INFORME_ETAPA7D3A.md) aporta 151 casos y 1416 registros. La [ampliación](INFORME_AMPLIACION_7D3A.md) aporta 50 fixtures, 56 evaluaciones por superficie y ocho sondas de estados. Se reutilizaron sus fuentes, el adaptador histórico y su oráculo de fracciones. No se repitió la totalidad de sus benchmarks. Los controles de [7D.3b](INFORME_REVISION_CORRECTIVA_7D3B.md), [I](INFORME_ETAPA7D3C_I.md) y [II](INFORME_ETAPA7D3C_II.md) delimitan qué se puede atribuir a la preparación.

Se reconstruyeron [nueve salidas históricas](resultados7D3C_III/recovered.csv) y se reprodujeron los [18 estados directos y adaptados](resultados7D3C_III/replay.csv) de A09, A12 y A20. Los resultados nuevos usan comparaciones racionales estrictas por propiedad. Una diferencia del último bit en un escalar se registra incluso si la topología coincide. No se identifica automáticamente con un error funcional.

## III-02 · Conversiones

El [puente C++](experiments/7D3c_III/bridge.cpp) usa resolvePrecise, Nominal, verifiedIndex, evaluatePoint y prepare de II. [2292 observaciones](resultados7D3C_III/conversion.csv) separan el término original, la conversión a double y la representación final. Los desplazamientos X y Z de 180 centros se conservan localmente en los cuatro métodos. De los primeros 120 centros solo 84 posiciones X mundiales son exactas al convertir a double y 60 después de cada cuantización. La entrada autoritativa es el valor binario almacenado. La escala decimal no lo reemplaza.

Los 12 restos angulares se contrastaron módulo 360, con orden e identidad comparados respecto de 359°. A 45° la componente Z de presentación elevada al cuadrado difiere de 1/2 en los cuatro métodos. No debe alimentar una decisión exacta. En la jerarquía con padre a 10⁸ m la ruta desde autoridad conserva 0,25 m, mientras Scene pierde el desplazamiento. En torno a 10¹⁶, la estimación ampliada conserva el cuarto y la conversión a double lo pierde. Cerca de 10³⁰ el cálculo mundial señala pérdida. El control local conserva el cuarto al separar la traslación, sin reconstruir una matriz degradada.

## III-03 y III-04 · Booleanas, cobertura y fronteras

[80 casos por configuración](resultados7D3C_III/overlay.csv) incluyen 56 de la ampliación y 24 nuevos. Las siguientes cifras son coincidencias con la referencia en las operaciones que devolvieron resultado. C9 y C42 bloquearon un recorte y un punto por rango. No se cuentan como aciertos.

| Ruta | Área escalar exacta | Área de anillos reconstruida | Lista de áreas de componentes | Clase puntual directa | Significado de pertenencia |
|---|---:|---:|---:|---:|---:|
| Boost.Geometry 1.93 | 65/80 | 75/80 | 75/80 | 21/35 | 28/35 |
| Clipper2 3.0, 10⁶ | 53/80 | 53/80 | 53/80 | 21/35 | 28/35 |
| Clipper2 3.0, 10⁹ | 52/79 | 52/79 | 52/79 | 20/34 | 27/34 |
| Clipper2 3.0, 2⁴² | 58/79 | 58/79 | 58/79 | 20/34 | 27/34 |

En clipSlope, Boost devuelve área 1/2 aunque la integración exacta de sus anillos da 1/2 − 2⁻⁵⁵. En el umbral de 75 %, las escalas enteras convierten el vecino inferior en igualdad. En touchHoleEdge y touchHoleVertex, todas las rutas regularizadas dan área 1 y cero anillos interiores. La referencia con fronteras originales rechaza cobertura completa en ambos y la admite en holeBeyond. Las exclusiones se observan aisladamente. C10 conserva apoyo 1 y unión restringida 1/2. D08 y D09 no restan apoyo ni lo dividen.

Los [clasificadores nativos](resultados7D3C_III/points.csv) confundieron vecinos representables con el borde. Siete errores por método cambian el significado bajo las reglas de exterior, hueco y exclusión. El contraste racional por semiplanos coincide en los 35 casos de anillos convexos. No se calificó como solución para anillos cóncavos.

## III-05 · Localización de las pérdidas

- **A09.** La altura del corredor es 2⁻⁵³. La [traza Boost](resultados7D3C_III/trace.csv) conserva los dos cuerpos en U2 y entrega unión vacía en U3. Invirtiendo el orden, U2 queda vacía y U3 solo conserva un cuerpo de área aproximada 0,4. El problema aparece antes del recorte. En Clipper2 los extremos verticales colapsan antes de la unión en las tres escalas. Quedan dos cuerpos. Ninguna reconstrucción posterior restituye la entrada. La subdivisión racional desde la fuente demuestra una componente y centro apoyado sobre borde. El [validador heredado](resultados7D3C_III/bridge.log) rechaza el contorno equivalente por contacto. En la variante de 2⁻¹⁶ con extremos 0,4 y 0,6, el plano permanece indeterminado por pérdida de cálculo, aunque el control de II con extremos enteros pasa. Ninguno de estos hechos autoriza modificar la validación.
- **A12.** Cada borde está a 2⁻⁴⁰ del eje medio. La separación total es 2⁻³⁹. Boost y la hipótesis 2⁴² mantienen dos regiones. Con 10⁶ y 10⁹, la conversión elimina la distancia y la reconstrucción recibe una única región. Aumentar la escala limita el rango y no resuelve A09.
- **A20.** Los dos lóbulos se tocan solo en un punto. Boost devuelve dos caminos y Clipper2 uno. La reconstrucción recupera dos áreas de 3/8 en todos los casos. Se contrastaron dos tiras y dos triángulos analíticos. A13–A17 y directU conservan 5/8 y un componente con dos triangulaciones, orden y orientación distintos. En lineOnly la franja exterior toca Q sin añadir anchura y se mantienen dos componentes. En A02 el centro tiene apoyo y no se le atribuye un componente central único.

## III-06 · Alternativas, incertidumbre y diagnóstico

La [subdivisión por coordenadas](experiments/7D3c_III/qualify.py) coincidió con el oráculo de bandas en las 68 entradas rectangulares sobre áreas de componentes y área restringida. Rechazó por dominio otras 12. El [recorte racional convexo](resultados7D3C_III/convex.csv) coincidió en nueve casos analíticos. El oráculo racional es referencia experimental y no se autoriza como dependencia. Los métodos exactos parten de la fuente. No se infiere corrección por coincidencia entre bibliotecas.

Los [diagnósticos por propiedad](resultados7D3C_III/diagnostics.csv) localizan discrepancias y bloqueos sin invalidar la escena. Las [nueve sondas de estados](resultados7D3C_III/states.csv) ejercitan la política frente a respuesta contradictoria, incertidumbre, datos inválidos, falta de capacidad o evaluación, cancelación, cupo, fallo interno y control favorable. Son inyecciones controladas, no detección general de fallos. Se preserva evidencia parcial sin habilitar dependencias. Los recuentos de salida no equivalen a número de componentes semánticos.

## III-07 · Costo y distribución

Medianas de tres repeticiones, milisegundos de ciclo nativo mixto. Incluye preparación, unión, recorte, diferencia cuando aplica, extracción, clasificación, control y una ruta rectangular en filas alternas. [Valores brutos](resultados7D3C_III/bench.csv) y [resumen por fase](resultados7D3C_III/timing_summary.csv).

| Candidatos | Boost | C6 | C9 |
|---:|---:|---:|---:|
| 100 | 5,08 | 2,23 | 1,59 |
| 1000 | 40,08 | 15,26 | 15,35 |
| 10.000 | 369,03 | 108,76 | 106,04 |
| 100.000 | 3261,84 | 1037,40 | 1087,08 |

A 100.000 candidatos los intervalos mínimo–máximo fueron 3227–3409, 1022–1114 y 1072–1098 ms. El vector de resultados retuvo 1.600.000 bytes en las tres rutas. Los picos de conjunto residente del proceso alcanzaron respectivamente 5.488.640, 5.271.552 y 5.271.552 bytes. No equivalen a memoria temporal exclusiva. El ensayo cancelado detuvo cada ruta en 17 registros y el presupuesto en 31. El recorte racional convexo costó 416,87 ms por 1000 repeticiones frente a 628,11 ms por 1000 evaluaciones de la referencia más amplia. Estos costos corresponden a tareas diferentes. No hay presupuesto aprobado ni extrapolación a Dreamcast.

Los [cuatro archivos oficiales](DEPENDENCIAS_7D3C_III.md) coincidieron con sus SHA-256. Boost y Clipper2 se compilaron con MinGW fuera del producto. CGAL y GEOS se revisaron documentalmente en III. Continúa pendiente la revisión de licencias del conjunto que eventualmente se distribuya.

## III-08 · Recomendación al autor

1. Mantener Boost como candidato de investigación. Bloquear su uso general sin control de salida. La conversión exacta de entrada por sí sola no detecta A09.
2. Evaluar Clipper2 únicamente con una prueba previa de representabilidad y rango, y verificación posterior de las construcciones y la continuidad. Su ventaja temporal no justifica adoptar una escala.
3. Mantener autoridad sobre límites, centros, identidades y clasificación. Investigar las rutas racionales verificadas para cajas y convexos. Para geometría general sin certificado, preservar el estado indeterminado de cada propiedad afectada. Antes de incorporación hace falta resolver la combinación de recorte general, fronteras de medida cero y conservación topológica, y calificar de forma independiente el costo y licencia de una alternativa robusta.
4. Conservar L01–L05 y P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13 abiertos. Las regresiones son focales. III no habilita IV.

[Calificación por operación](MATRIZ_CALIFICACION_BACKENDS_7D3C_III.md) · [Trazabilidad](MATRIZ_TRAZABILIDAD_7D3C_III.md) · [Pruebas y reproducción](PRUEBAS_7D3C_III.md) · [Inventario](INVENTARIO_7D3C_III.md) · [Manifiesto](MANIFIESTO_7D3C_III.sha256).

Solo se actualizan PROJECT_STATUS, AUTHORISATIONS y TASKS entre los archivos previos. Se mantienen sin cambios el código productivo, las pruebas históricas, CMake, contratos e inventarios previos. Sin commit, push, integración, selección definitiva, aceptación ni cierre.
