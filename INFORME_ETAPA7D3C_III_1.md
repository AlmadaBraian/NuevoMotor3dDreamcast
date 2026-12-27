# 7D.3c-III.1 · Construcciones exactas y verificación de apoyo

Base `61ee53a1351181089be1cb859715700cd06fb7e6` de Interfaz_grafica. Investigación local del 27/12/2026 presentada al autor. El [dictamen de III](DICTAMEN_AUDITORIA_7D3C_III.md) y el cierre de III permanecen vigentes.

**Recomendación para revisión.** Priorizar un solo adaptador neutral de Boost.Geometry 1.93.0 con coordenadas Boost.Multiprecision `cpp_rational` en el dominio ensayado. Es la opción con menos piezas adicionales que resolvió directamente los casos críticos. Reservar CGAL 6.2.1 EPECK como contraste experimental. No habilitar todavía el uso productivo. A-146 y AC03 exigen resolver las condiciones de entrada, de verificación y de distribución descritas abajo y obtener autorización expresa.

## Qué cambió respecto de III

Reutilizamos los 80 casos de [III](experiments/7D3c_III/qualify.py), sus [35 consultas](experiments/7D3c_III/points.py) y el [oráculo racional](experiments/7D3a_geometry/ampliacion/oracle.py). Añadimos 20 casos de superposición, entre ellos una U con hueco y sondas de borde, las tres geometrías críticas con hueco, una separación oblicua y barreras en contacto con Q. La serie U repite la geometría para variar el punto. Los recuentos no miden diversidad independiente ni probabilidad de corrección.

La [evidencia anterior](resultados7D3C_III/overlay.csv) sigue siendo la referencia para Boost double (75/80 áreas) y Clipper2 (53/80 a 10⁶, 52/79 a 10⁹ y 58/79 a 2⁴², con un bloqueo de rango por cada escala superior). No repetimos esas corridas. En III.1 los dos adaptadores reciben los mismos valores binary64 finitos de los fixtures por texto de 17 dígitos y emiten fracciones sin conversión final a double. La exactitud se refiere a esos valores. No se reconstruyen decimales originales, centros compuestos ni transformaciones perdidas.

| Propiedad contrastada | [CGAL Polygon_set_2 EPECK](experiments/7D3c_III_1/exact.csv) | [Boost racional](experiments/7D3c_III_1/rational.csv) |
|---|---:|---:|
| Área de P y coincidencia en celdas abiertas | 100/100 | 100/100 |
| Área de R y coincidencia en celdas abiertas | 100/100 | 100/100 |
| Componentes directas contrastadas con continuidad H03 | 91/100 | 100/100 |
| Área central o ausencia de propietario único, directa | 98/100 | 100/100 |
| Clasificación del punto sobre apoyo, huecos y exclusiones de entrada | 100/100 | 100/100 |
| Consultas independientes de anillo antes del recorte | 35/35 | 35/35 |
| Separador experimental adicional, con verificación de P y área central | 98 verificadas, 2 bloqueadas | 99 verificadas, 1 bloqueada |

La última fila evalúa una adaptación opcional, incluso donde el resultado directo era correcto. En los CSV, `SHE` codifica exterior, frontera e interior con −1, 0 y 1. Las filas query solo evalúan el anillo indicado. Una celda vacía en propiedades no aplicadas no cuenta como éxito. P se obtiene uniendo fragmentos de una sola superficie, restando huecos y recortando por Q. R se calcula aparte sobre una copia para contrastar H04. No se modifican los componentes de P por exclusiones. No se ha implementado funcionalidad de restricciones.

### Continuidad y fronteras

- **A09.** Ambas rutas conservaron el paso de 2⁻⁵³ y una componente, también al invertir, ciclar, intercambiar ejes y añadir el hueco ensayado. El centro está sobre el borde del corredor. La cuantización previa de Clipper2 no se puede remediar reconstruyendo después.
- **A12.** Ambas mantuvieron dos regiones de 549755813887/1099511627776 cada una y el centro fuera. También conservaron la separación oblicua de `slantGap`.
- **A20.** Boost devolvió dos piezas de 3/8. CGAL entregó un recorrido de área 3/4 que visita dos veces (1/2, 0). Separarlo allí recuperó las dos piezas. Con hueco se obtuvieron 11/32 y 3/8. A02 y pinch muestran el riesgo de adjudicar el centro a una sola pieza cuando toca dos. El apoyo puntual se conserva y la propiedad de área central queda sin dueño único.
- **Límite de la adaptación.** El [separador](experiments/7D3c_III_1/run.py) corta solo en vértices exactamente repetidos, exige conservación de área y un dueño interior único por hueco. Los siete fallos iniciales de agrupación de CGAL se resolvieron en esa batería. Al añadir barreras aparecieron otros dos fallos directos en hit y cross. En hit un hueco toca ambos lados de Q y CGAL agrupa dos regiones. En miss queda un paso inferior de 2⁻⁵⁴. El extremo superior ya redondeó a 1 en las tres entradas. El separador bloqueó hit y miss en CGAL y miss en Boost por contacto del hueco con la envolvente. Cross se separó correctamente. Por ello no se recomienda aplicar el separador indiscriminadamente.

## Qué puede detectar el verificador

El contraste Python utiliza fracciones y la subdivisión vertical del oráculo, independiente de ambos motores C++. Reúne aristas de entrada y salida, corta en abscisas de vértices e intersecciones y prueba cada intervalo entre rectas consecutivas dentro de Q. En cada celda abierta la pertenencia es constante. Se exige multiplicidad cero o uno según la expresión de origen y se rechazan vértices fuera de Q. P_witness y R_witness guardan el primer desacuerdo. La comprobación de áreas por componente se complementa con la de conectividad interior de cada pieza. Dos motores de acuerdo no sustituyen a esta referencia.

Los [siete controles](experiments/7D3c_III_1/controls.csv) distinguen traslado de igual área, hueco desplazado, corredor suprimido, separación rellenada, agrupación puntual indebida y dos falsos completos por contacto de hueco en borde o vértice. En estos dos últimos el área vale uno. Para la cobertura completa del dominio de polígonos cerrados finitos se exige además descartar intersección de huecos cerrados con Q por recorte paramétrico exacto y contención. Una parte faltante del soporte cerrado tendría área positiva relativa en Q. La columna complete es una decisión de referencia condicionada a la coincidencia interior.

**Límite O01–O03.** Este control de interiores no prueba todas las etiquetas de frontera, identidad de cada componente, equivalencia de recorridos degenerados ni ausencia de autointersecciones arbitrarias. El oráculo histórico usa ocho sondas locales en costuras ambiguas. No generalizar a sectores arbitrariamente estrechos. La verificación de referencia comparte rutinas con el oráculo y no constituye otra prueba independiente de éste. Para ampliar el dominio se propone validar anillos y procedencias, verificar incidencias y lados en cada segmento subdividido y vértice, y contrastar la partición componente por componente. Bloquear solo la propiedad dependiente si falta esa evidencia. No considerar un resultado incorrecto como indeterminado ni contar bloqueos como aciertos.

## Costos y reproducibilidad

[Mediciones brutas](experiments/7D3c_III_1/times.csv). Cinco procesos consecutivos por ruta, 135 entradas por proceso, orden fijo, salidas geométricas idénticas entre repeticiones. Windows 10 x64, Ryzen 5 1600X, MinGW GCC 15.1 de Qt, C++17 -O1, sin fast-math, contracción desactivada, redondeo controlado, CGAL sin GMP. Python 3.13 de 32 bits. Véase [entorno de III](resultados7D3C_III/environment.txt).

| Ruta | Mediana interna por lote | Pared mediana (mín.–máx.) | Máximo pico residente del proceso |
|---|---:|---:|---:|
| CGAL | 22,27 ms | 49,02 ms (47,36–52,88) | 4 431 872 B |
| Boost racional | 75,68 ms | 109,17 ms (107,31–110,56) | 4 423 680 B |

El reloj interno abarca unión, clasificación, diferencia, intersecciones y emisión racional, excluyendo lectura y validación inicial. Pared incluye lanzamiento y transporte. La verificación Python del primer lote por ruta tardó 0,99 y 0,89 s respectivamente, separada de ambos tiempos. Los picos se consultaron después de cada caso con GetProcessMemoryInfo. No miden memoria retenida, compilación ni el verificador. La diferencia de memoria es insuficiente para decidir. No se midieron cargas productivas, entradas grandes ni crecimiento adverso de numeradores. O04–O05 siguen vigentes. No extrapolar a Dreamcast ni comparar tiempos absolutos con la carga distinta de III.

Los [adaptadores CGAL](experiments/7D3c_III_1/exact.cpp) y [Boost](experiments/7D3c_III_1/rational.cpp) usan cabeceras y el mismo protocolo. Boost añade Multiprecision bajo BSL 1.0 y evita mantener un segundo motor y el separador en los casos probados. CGAL fue más rápido, pero Polygon_set_2.h declara GPL-3.0-or-later o licencia comercial y requiere resolver la semántica de contacto. Se comprobaron los avisos locales y SHA-256 de ambos archivos comprimidos frente a [fuentes, hashes y condiciones de III](DEPENDENCIAS_7D3C_III.md). Revisar avisos, transitivas, runtimes y distribución antes de cualquier adopción. No se distribuyen bibliotecas ni ejecutables.

Desde la raíz y con los archivos fijados en build/III según [las instrucciones anteriores](PRUEBAS_7D3C_III.md), ejecutar en PowerShell

```powershell
& ./experiments/7D3c_III_1/reproduce.ps1
```

El [script](experiments/7D3c_III_1/reproduce.ps1) reúne los comandos de compilación y ejecución. El ejecutor toma solo el prefijo de construcción de fixtures de los scripts de III en la base indicada. Dejar III1_RESULTS sin definir para escribir en build/III1/replay. Comparar exact.csv, rational.csv y controls.csv con los adjuntos. Se ejecutaron los comandos de compilación por separado y se comprobó igualdad de esos tres CSV por SHA-256 en una segunda ejecución del banco. Los tiempos varían. En preparación falló la búsqueda inicial de cabeceras con rutas relativas y se intentó ejecutar antes de terminar la compilación. Se usaron rutas absolutas de inclusión y ambos binarios completos para las mediciones finales.

**Puerta pendiente.** Conservar por separado centro nominal, S, H, exclusiones y sus identidades. Exigir conversión demostrablemente fiel desde II o diagnóstico localizado, no aplanar coordenadas compuestas. Verificar las precondiciones de validez del motor y acotar recursos antes de admitir casos fuera del banco. Siguen abiertas L01–L05, la resolución productiva de CB02 y la autorización del autor. El verificador racional es adecuado para auditoría acotada. Su costo y las lagunas de frontera impiden presentarlo como certificador general en ejecución. No se selecciona dependencia ni se habilitan IV o V.
