# Enlace Nocturno · 7D.3c-V.3

**Recomiendo mantener abiertas 7D.3c y A-146.** La base es Interfaz_grafica en `33a219cf3dae7dcb680a1c650df32d4bcf4f4130`. El autor autorizó solo la ejecución local de CV3-01 a CV3-05. Se conserva la [entrega V.2](INFORME_ETAPA7D3C_V2.md) con sus datos históricos. No se propone cambiar un contrato.

## CV3-01 · Incidencia

Los [registros previos](resultados7D3C_V3/) before1 y before2 reproducen el defecto al ejecutar el binario de V.2. La arista x=0 atraviesa dos esquinas. El intervalo del producto cruzado contiene cero porque trata como independientes términos que coinciden. Refínese cuanto se quiera, la igualdad requiere otra prueba.

Sin anclaje las coordenadas de entrada y origen son racionales binarios. La matriz testigo en Oblique.cpp es una similitud lineal después de restar el origen. Para ±45° y ±135° sus coeficientes son un mismo racional positivo con signos y permutaciones. La matriz matemática usa √2/2 en su lugar. Por tanto la segunda imagen es una homotecia positiva de la primera respecto de la intersección de ejes de la cuadrícula. Si det(A,B)=0 para extremos testigo, la recta no se mueve. La incidencia de una esquina P se decide por det(B−A,P)=0 en cpp_rational. Para otros ángulos solo se reutiliza la incidencia con el origen mismo, común a las transformaciones lineales no singulares. Se mantienen las comprobaciones de paso de extremos por lados. No se altera ningún vértice.

Para una única arista candidata que corta por el centro, el contorno simple no puede terminar dentro de la casilla sin otra arista candidata. La cuerda divide la casilla en dos mitades congruentes por rotación de 180°. El certificado exige además área testigo 1/2 y un solo componente. En edge, x=(U−V)/√2 y la integral de la longitud U para 0≤U≤1 es 1/2. El centro está sobre el borde exterior. Con un hueco que ocupa esa misma mitad se excluye el centro y se conserva el área. La altura se evalúa por separado. El predicado de mínimo compara el valor binario exacto del umbral con 1/2.

Para 30° y 150° y sus negativos, el seno vale exactamente ±1/2. Para ±60° y ±120° el coseno vale ±1/2. Si el otro coeficiente multiplica cero, la coordenada de un vértice sin anclaje se reduce a una fracción exacta. Se usa una caja singleton solo cuando la conversión de ida y vuelta conserva esa fracción. En la sonda a 30° el vértice (0,2) tiene U=1. V.3 pasó de cuatro celdas inciertas a ninguna. En la celda (0,0) la condición U≥V/√3 da área 1−√3/6. El control de inclusión eleva al cuadrado extremos racionales no negativos. El caso de 135° inicialmente reproducía el bloqueo de V.2 y motivó comprobar los signos en los cuatro cuadrantes.

## CV3-02 · Alcance de las cotas

Para cada coordenada, testigo e imagen pertenecen a la misma caja. Su diferencia no supera el ancho redondeado hacia fuera ρ máximo. La interpolación afín de ambos mapas desplaza cada punto de un segmento a lo sumo ρ por eje. El test de rango exige un menor proyectado separado de cero para toda la interpolación del plano. Sobre el eje dominante de la arista testigo la pendiente absoluta es ≤1. El residuo transversal de cualquier punto barrido es ≤ρ+ρ. La banda de anchura 4ρ intersecta una casilla unitaria en un área ≤4ρ. La unión de E bandas acota la diferencia simétrica por 4ρE. Para área física se multiplica por el lado al cuadrado. Es una cota absoluta, sin garantía de error relativo.

La transferencia a cada componente requiere correspondencia topológica. Las aristas del mismo plano conservan su incidencia bajo mapas inyectivos. Un cambio en el recorte requiere que un extremo alcance un lado o una arista alcance una esquina, incluida la coincidencia con un lado. Las cajas y signos excluyen esos sucesos o exigen incidencia fija. Con correspondencia estable, fuera de las bandas ningún punto puede cambiar de componente seguido continuamente. El área global por sí sola no identifica propietarios. El caso pinch del adaptador comprueba dos propietarios sin elegir uno. No demuestra que todo contacto múltiple pueda prepararse desde autoría. El banco distingue hueco tangente con fracción uno de cobertura completa, contacto sin área y corredor positivo. Persisten los límites de los intervalos cuando un umbral coincide con un área no certificada exactamente.

## CV3-03 · Autoría

Spatial y la preparación certificada llaman a validateShape. Preparation conserva validateLegacyShape en la ruta histórica. La excepción de corredor requiere separación estricta de intervalos cerrados, paredes opuestas y solapamiento longitudinal positivo dentro de un mismo exterior. Se amplía a los grafos exactos y=±x e y=±z, cuya proyección XZ es inyectiva. No se aplica entre anillos ni a proximidad aislada. GridGeneralTest contrasta las cuatro rampas de una ULP con contacto, cruce, degeneración y hueco inválido. L04 sigue parcial para otras pendientes, transformaciones y validadores históricos.

## CV3-04 · Verificación y recursos

[Instrucciones y límites de reproducción](PRUEBAS_7D3C_V3.md) · [Evidencia final](resultados7D3C_V3/release/) · [Comparación](BENCHMARK_GEOMETRIA_7D3C_V3.csv)

En Release pasaron 10/10 sin editor y [25/25 con editor](resultados7D3C_V3/ON_ctest.log), incluidas las 17 regresiones históricas. La sesión ON duró 439,71 s con actividad concurrente. sketch tardó 62,24 s e import_model 7,79 s. process_integrity omitió symlink con código 1314. La repetición focal ON pasó 10/10. No se alteraron expectativas ni tiempos límite.

Por configuración, 51/51 comparaciones geométricas correctas. Las sondas edge se separan de ese total. Las capas quedaron completas con 25 candidatos cada una. La política central conserva siete celdas y la mínima cinco. El descarte certificado no se almacena en la capa, por eso GridGeneralTest inspecciona directamente la clave. Las cuatro diagonales dan un medio. El oráculo decimal de V.2 es finito y se complementa con las pruebas analíticas, sin asumir que un intervalo estrecho prueba igualdad.

El recorrido de V conserva 512 correctos, 111 no soportados y cinco indeterminados justificados sobre 628 por modalidad. Se repitieron las políticas de V.1, las ocho sondas sintéticas y las 35 consultas libres. El replay histórico registra 280 correctos y dos indeterminados justificados. No se detectaron nuevas discrepancias. La ruta histórica continúa rechazando el corredor de una ULP. Las DLL observadas en grid_generation_test no incluyen Qt ni OpenGL.

### Mediciones OFF para 100.000 candidatos

| Perfil | V.2 ms | V.3 ms, mínimo a máximo de tres | Retención estimada en bytes | Pico residente observado en bytes | Bits observados |
|---|---:|---:|---:|---:|---:|
| Simple | 2300,88 | 2035,90–2163,78 | 148895294 | 155365376 | 408 |
| Cóncavo | 3687 | 3100,04–3268,11 | 134392624 | 111058944 | 508 |
| Hueco | 7535,94 | 6458,68–6550,54 | 125125800 | 104235008 | 654 |
| Regional | 7365,52 | 6159,67–6223,99 | 124569846 | 103686144 | 517 |

Las 48 cargas oblicuas ordinarias completaron el recorrido en cuatro tamaños. Las tres cancelaciones detuvieron la generación tras 618–1252 candidatos. Con 1000 unidades de trabajo se examinaron 51 en cada repetición. El resultado quedó incompleto en ambas situaciones. El pico residente del proceso simple superó el valor final hasta en 32821248 bytes. Esta diferencia no aísla los temporales del adaptador ni las asignaciones internas de Boost. Los bits se miden en puntos de control. No hay cota formal para todos los intermedios.

En [las sondas específicas](resultados7D3C_V3/edges.csv) V.2 terminó cero capas completas de 32 por lote y V.3 terminó las 32. Las medianas de tres lotes pasaron de 186,03 a 320,17 ms para centro y de 188,12 a 291,09 ms para mínimo. V.3 realiza trabajo adicional de recorte y certificación. Se conservó la primera medición de 862,18 ms. Ni esta comparación ni la serie histórica permiten inferir causalidad o rendimiento en Dreamcast.

## CV3-05 · Dictamen

La [matriz de 84 incisos](MATRIZ_TRAZABILIDAD_7D3C_V3.md) distingue alcance comprobado, parcial, bloqueado y diferido. AC03 mantiene la incertidumbre local y el backend condicionado. CB02 conserva ángulos, centros e identidad. H01–H07 mantienen sus comprobaciones históricas, en particular la continuidad de área y el tratamiento de fronteras. O01–O03 impiden extrapolar el banco finito a todas las topologías. O04–O06 limitan plataforma, medición y autorización. Persisten L01–L05 sobre conversiones, jerarquía, entorno aritmético, autoría y certificación global. Siguen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Se conservan los antecedentes intermitentes de import_model y sketch y el timeout de 45 s de import_model. Las consultas funcionales, restricciones, publicación productiva, persistencia e interfaz quedan diferidas. No justifican por sí mismas mantener abierta la geometría.


La clasificación contabiliza 51 incisos verificados en su dominio, 31 parciales y dos diferidos. Los dos bloqueos edge de V.2 dejan de ser contraejemplos. No hay evidencia suficiente para cerrar. En particular, siguen sin prueba general las incidencias con jerarquías rotadas, las igualdades de umbral fuera del caso de bisección, los propietarios oblicuos simultáneos y la equivalencia completa de 7C.1. Se recomienda exigir certificados y oráculos específicos antes de aceptar esos dominios.

## Estado local

Seis rutas modificadas respecto de la base, los tres documentos de coordinación, Oblique.cpp, Spatial.cpp y GridGeneralTest.cpp. Nuevos bancos, informe, matriz, mediciones y registros en el [inventario](INVENTARIO_7D3C_V3.md). El [parche exclusivo](cambios_7D3C_V3.diff) omite inventario y parche para evitar circularidad. Índice sin preparar. Se preservaron los dos documentos locales preexistentes y las evidencias anteriores. Sin commit, publicación, integración ni cierre.
