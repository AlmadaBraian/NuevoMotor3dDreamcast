# Enlace Nocturno · 7D.3c-II · Precisión y preparación

Entrega local para revisión del autor. Base de Interfaz_grafica y origin verificada al comenzar en 4d21e561a0afe1ed9e93b3cd624a78a44a0e7632. Índice y directorio inicialmente limpios. I aceptada en 065134dd1a2dedfedc67105be324eb715d739c32. El [registro](docs/AUTHORISATIONS.md) conserva la incidencia anterior y registra la aceptación y el cierre administrativo de MT-01–MT-13 y su regularización. La nueva autorización comprende exclusivamente C01–C02 de [A-146](docs/TECHNICAL_DECISIONS.md#puertas-aprobadas-y-condiciones-de-avance).

- [Matriz individual de los 25 incisos](MATRIZ_TRAZABILIDAD_7D3C_II.md)
- [Pruebas y reproducción, incluidos los dos fallos iniciales](PRUEBAS_7D3C_II.md)
- [Resultados comparados con I](resultados7D3C_II_final/comparacion.csv), [índices](resultados7D3C_II_final/indices.csv) y [observaciones geométricas](resultados7D3C_II_final/neutral_raw.log)

## Comparación manual y automatizada

La repetición previa reprodujo las 188 filas de I. Las rutas complementarias de II permiten conservar el centro nominal local y la identidad angular sin debilitar las expectativas del consumidor histórico. La columna II cuenta resultados comprobados en esa representación.

| Caso | I | II |
|---|---|---|
| Centros con origen X de 0, 0,1, 0,25, 0,5, 1,1 y 10,1 m | 20, 0, 20, 20, 8 y 16 de 20 | 20 de 20 en cada origen |
| Ángulos | 9/12 | 12/12 |
| H01–H07 de la revisión de 7D.3b | 7/7 por configuración | 7/7 por configuración |
| X jerárquica con referencia analítica | Scene coincidió en 2/8 | evaluatePoint coincidió en 8/8 |
| Jerarquía escalada y rotada de tres niveles | Sin referencia exacta | X estimada 1000000,37503693493193, indeterminada |

Inspección manual de la evidencia. Para X de origen 0,1 y k=0, se conservan el racional binario 3602879701896397/36028797018963968 y el desplazamiento 1/2. Colapsar la suma a double pierde el término bajo. H01 conserva la protección de project y verifiedIndex obtiene 0 al restar 2⁻⁵⁴ de 1. H02 mantiene 3/8 separado del origen 2⁵¹. En H03 el vecino de −1 hacia cero conserva su resto distinto aunque la presentación redondee a 359. En H04 y H05 se rechazan contradicciones. H06 continúa incompleta. H07 descarta la respuesta de tipo incorrecto durante cancelación. Los siete controles históricos siguen intactos.

En la jerarquía de +10⁸ m el valor local de 0,25 m se conserva antes de cualquier matriz float. Se comprobó también el signo opuesto y la cancelación con dos padres. El caso sin oráculo coincide visualmente con el control ampliado de I a los dígitos mostrados, sin habilitar decisiones exactas. En el contorno inclinado, 4 × 4 menos el hueco de 1 × 1 da 15 m² horizontales. La exclusión queda referenciada. La variante anclada sin hueco da 16 × 2 × 3 = 96 m². Dos superficies superpuestas permanecen separadas.

## Representaciones y límites

**II-A.** Nominal representa exactamente el origen y dos desplazamientos de (índice + 1/2) lados sobre los ejes del contexto. Mantiene los enteros incluso en extremos de int64. localOffsets solo materializa productos certificados mediante residuo FMA y guardas de rango. display aproxima en long double y queda fuera de decisiones. El centro histórico que exige un único Horizontal sigue siendo conservador. Los 120 aciertos no implican que ahora existan 120 sumas mundiales exactas en double.

En ejes cardinales verifiedIndex expresa los valores binary64 finitos como múltiplos de 2⁻¹⁰⁷⁴ en 68 palabras de 32 bits. La resta con signo y la división por potencias de dos del divisor permiten comparar hasta 2⁶³ sin convertir primero el cociente a double. En negativos se resta una unidad adicional si queda resto. Se admite exactamente −2⁶³. De 2000 comparaciones independientes, 935 dieron índice y 1065 quedaron fuera de rango, todas conforme al oráculo.

En giros oblicuos se encierran seno y coseno por intervalos con redondeo exterior mediante nextafter. Para |x| ≤ π se incluyen términos hasta grado 39 y 40. El resto alternante está limitado por 3,142⁴¹/41! < 10⁻²⁹. Esta cota de truncamiento no es tolerancia geométrica. Se supone aritmética IEEE con redondeo al más cercano, sin fast-math, con subnormales y sin contracción que suprima pasos. En 45° los dos vecinos de (1,1) dieron j de −1 y 0. En el punto exacto la cota de j cruza cero y se conserva únicamente i=1. Queda abierta una ruta especializada para resolver esa simetría. No se ajustó el punto.

**II-B.** El resto IEEE exacto en (−180,180] representa la clase módulo 360. Se unifican los empates en +180 y el cero con signo. Para el orden en [0,360) se comparan primero los restos no negativos y luego los negativos, en orden creciente dentro de cada grupo. El valor normalizado exacto se entiende como dos términos, resto y 360 cuando corresponde. degrees es presentación. resolvePrecise conserva la distinción, resolve mantiene su guarda reversible. No se introdujo un nuevo tipo de clave, huella, versión semántica ni formato. CellKey conserva la comparación por propietario, índices y contexto. Index mantiene el orden lexicográfico. Model.cpp continúa utilizando el centro de un solo double. La ruta nueva es independiente de las decisiones de evidencia de casillas futuras.

**II-C.** Se compararon las rutas float, double, ampliada y regional de I. Se eligió aplicar directamente las transformaciones locales almacenadas a cada punto, de hoja a raíz, en orden escala, X, Y, Z y traslación. Se evitan matrices intermedias y se usan permutaciones con signo para giros cardinales. TwoSum y el residuo FMA detectan pérdidas en pasos elementales. La estimación trigonométrica general no se promueve a valor exacto. El plano dispone además de cotas a partir del vector de área local y las matrices de cofactores, con escala por los otros dos ejes y sin traslación de la normal. No se recuperan datos degradados. La precisión de long double es dependiente de plataforma.

**II-D.** prepare toma definiciones confirmadas de Scene.space.supports. Conserva origen manual, cara o caja, identidad, revisión, ancestros, contornos y cortes. No usa una malla para crear apoyo. Un anclaje de entidad no incorpora automáticamente instance.offset. evaluatePoint admite por separado instancia y una cadena TRS explícita de nodo a instancia, o mundo ya evaluado. La escena actual no declara anclajes persistentes de nodo en Support. El llamador debe aportar esa cadena solo cuando corresponda. No se creó un lector ni una asociación implícita.

La validación reutiliza validateShape en el espacio de definición y sobre los contornos transformados representables, sin el filtro de pendiente de su modo world. La preparación distingue proyección nula por la componente Y sin establecer pendiente máxima. No habilita autoría adicional. Los criterios de coplanaridad, contacto y arista siguen siendo los de Spatial. La normal se deriva de una suma orientada con origen en el primer vértice. El área X/Z descuenta solo huecos. El corredor cóncavo de anchura 2⁻¹⁶ m conservó 6,0000152587890625 m². El de una ULP fue bloqueado por contacto en la validación vigente, sin reparación ni calificación de A09. No se realizaron operaciones booleanas.

**II-E.** Issue distingue entrada inválida, pérdida heredada, pérdida de cálculo, resultado no representable, conversión insegura, incertidumbre, contradicción, proyección nula y operación no soportada. Cada registro conserva identidad, evidencia disponible y diagnóstico en caso de bloqueo. Los contornos estimados de un resultado incierto no son autoridad. Para usar el conjunto preparado se exige ready(). El plano y el área tienen disponibilidad separada. En giros generales, productos no exactos o conversiones al validador con pérdida puede quedar solo evidencia parcial. La comprobación de contornos hereda las limitaciones de Spatial en double. No se certifican robustez topológica universal, cobertura, umbrales, altura central ni completitud de generación.

## Archivos y estado

- [Grid.h](src/grid/Grid.h) y [Grid.cpp](src/grid/Grid.cpp) separan resolución compatible e identidad angular de cálculo.
- [Precision.h](src/grid/Precision.h), [Precision.cpp](src/grid/Precision.cpp) y [Enclosure.h](src/grid/Enclosure.h) aportan centros, índices y cotas.
- [Preparation.h](src/grid/Preparation.h) y [Preparation.cpp](src/grid/Preparation.cpp) implementan evaluación y evidencia por superficie.
- [CMakeLists.txt](CMakeLists.txt) incorpora las unidades a en_grid, enlaza el en_scene existente y añade [GridPrecisionTest](tests/GridPrecisionTest.cpp). [run_precision.py](tests/run_precision.py) reproduce las dos configuraciones y contrasta resultados.
- PROJECT_STATUS, AUTHORISATIONS y TASKS registran los actos y el estado. README, ROADMAP y el índice de TECHNICAL_DECISIONS reflejan el avance. ARCHITECTURE, SCENE_MODEL y PROJECT_FORMAT aclaran las rutas, marcos y límites de persistencia.
- Los directorios resultados7D3C_II_pre, resultados7D3C_II_1, resultados7D3C_II_2, resultados7D3C_II y resultados7D3C_II_final conservan las corridas identificadas en el protocolo. Este informe, la matriz y el protocolo completan la documentación.

Cambios locales sin preparar, sin commit, push ni merge. Pruebas originales y contratos A-143–A-146 preservados. No se alteraron Transform, Scene, Spatial, UI, persistencia, dependencias externas ni bancos previos. Boost.Geometry sigue como candidato provisional. Permanecen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. No se concede avance a III. Pendientes revisión del autor, autorización de publicación y auditoría independiente.
