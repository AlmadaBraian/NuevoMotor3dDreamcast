# Enlace Nocturno · 7D.3c-V.4

## Dictamen para el autor

**Recomiendo someter 7D.3c a cierre técnico limitado al dominio comprobado, sujeto a auditoría independiente y decisión expresa del autor.** No identifiqué un bloqueo obligatorio pendiente en las operaciones habilitadas. La matriz distingue 72 incisos satisfechos, diez con incertidumbre gestionada y dos diferidos. La recomendación se basa en la resolución de los desacuerdos reproducidos, el contraste con oráculos independientes y la preservación de propiedades conocidas ante fallos. No certifica cualquier transformación o recorte posible.

Base verificada en GitHub y localmente en Interfaz_grafica, `d4515ca6e2128226fed2a95d9cafc0397e3eaf44`, cierre documental posterior a la entrega técnica `ec0db941175bccc89c4c48e54a3279dd3347100f`. Este informe evalúa la ejecución local autorizada. 7D.3c y A-146 permanecen abiertas.

[Matriz de 84 incisos](MATRIZ_TRAZABILIDAD_7D3C_V4.md) · [Pruebas e incidencias](PRUEBAS_7D3C_V4.md) · [Resultados finales](resultados7D3C_V4/final/) · [Benchmark](BENCHMARK_GEOMETRIA_7D3C_V4.csv) · [Inventario](INVENTARIO_7D3C_V4.md) · [Parche](cambios_7D3C_V4.diff)

## V4-01 · Geometría y precisión

La base dejaba diez candidatos pendientes en una escena cuyo apoyo es un rectángulo en coordenadas de cuadrícula. El producto de matrices trigonométricas con cotas independientes perdía la cancelación entre orientaciones. Se conserva el testigo de V.3 y se añade una factorización verificable de la transformación horizontal original.

Para cada paso se aplica primero la escala y después el giro. En XZ el giro Y de la entidad tiene signo contrario al de la base de cuadrícula. Una jerarquía sin cabeceo ni alabeo admite el producto R(−α)·diag(sx,sz) cuando las escalas posteriores conmutan con el giro acumulado. La implementación es conservadora y exige escala horizontal uniforme después de un giro acumulado no nulo. Se comprueban las sumas y productos y la evaluación de la traslación. Si esta coincide exactamente con el origen y (α+θ)/90 es un entero racional, únicamente se necesitan permutaciones y cambios de signo. Se conserva la identidad angular de la clave. El resto continúa por las rutas aprobadas. La caja para enumerar se obtiene por conversión comprobada y redondeo hacia fuera. Las coordenadas del recorte siguen en cpp_rational.

**Comprobación manual.** En aligned, al sumar 100000000 y 0,25 antes de restar el origen regional, queda traslación cero. Los giros 15° y −15° se cancelan. El intervalo local [0,3/8] por [0,1] pasa a [0,3/4] por [0,3]. Hay tres celdas de área 3/4. Con mínimo inclusivo 3/4 se conservan las tres. El vecino superior se rechaza. GridGeneralTest verifica también dos niveles con giros 11° y 16° frente a −27° y conserva medida y decisión cuando se agotan las bandas de componentes.

Para un apoyo independiente cuya envolvente completa cae en una sola celda, no se recorta área. La matriz testigo tiene determinante (co²+si²)/s², mientras que el giro matemático tiene determinante 1/s². Dividir el área testigo normalizada por co²+si² recupera la fracción exacta. Multiplicar por s² da el área física. El cuadrado de lado 1/4 a 13° confirma 1/16 y los dos vecinos del umbral. No se usa esta corrección escalar para una intersección parcial. La [prueba de bandas de V.3](INFORME_ETAPA7D3C_V3.md) sigue delimitando el resto. Las bisecciones, la tangencia de un hueco con fracción uno y el corte a 30° se volvieron a ensayar.

La altura de una superficie horizontal con traslación y escala vertical verificadas se obtiene como sy·y+ty. No depende de la pertenencia central. Para planos generales se conservan los intervalos y la prueba del divisor. No se ofrece una altura exacta si solo hay cotas.

**Componentes.** Dos franjas de anchura 3/8 dejan área 3/4 y dos componentes en la celda inferior. Al añadir el puente de una ULP, la anchura horizontal del puente es 1/4 y su altura transformada es 3·2⁻⁵⁵. La fracción de la celda pasa a 3/4+3·2⁻⁵⁷. Las otras dos celdas siguen divididas. La referencia directa redondeada se distingue de la transformada en el [registro del primer desacuerdo](PRUEBAS_7D3C_V4.md). La representación cross evita esa pérdida previa. Se preserva el conjunto de propietarios del certificado sin elegir uno cuando existen varios. [ReconstructV4](tests/ReconstructV4.cpp) parte de la misma instantánea y reproduce dos caras, dos caras y una cara en tres celdas consecutivas. Comprueba los vértices permitidos y las áreas 3/4, 3/4 y 1. En el mismo marco a −27° reconstruye dos cuadrados con un único punto común en el centro nominal. La unión neutral mantiene dos propietarios de área 1/4 cada uno. No se admitió un anillo autointersecado para provocar el contacto.

## V4-02 · Autoría y preparación

El primer contraste de [autoría OFF](resultados7D3C_V4/OFF-authoring.csv) y [ON](resultados7D3C_V4/ON-authoring.csv) detectó dos discrepancias reales. Con escala Z de tres y sin giro, convertir el producto exacto a double podía impedir la generación. A 15° la proyección mundial aproximada podía aparentar un contacto aun cuando las paredes opuestas estaban estrictamente separadas en la definición.

Para la primera se conserva el aviso de conversión y se permite la vía afín certificada tras validar la forma evaluada. Las posiciones redondeadas no alimentan el recorte. Para la segunda, en el exterior horizontal anclado solo con giros Y y escalas positivas, se comprueba la separación de los mismos segmentos en el anillo original. La composición de matrices invertibles conserva su disjunción. Esta prueba no autoriza editar ni persistir el contorno mundial redondeado. Se mantienen los controles de plano, longitud, degeneración, identidad y huecos. La excepción no cruza anillos ni convierte la proximidad de un vértice aislado en corredor.

También se comprueban rampas y=m·x+b o y=m·z+b mediante diferencias sin pérdida y comparación de productos y residuos FMA. El filtro de exponente 2⁻⁸⁵⁰ evita usar residuos subnormales para productos muy pequeños en el entorno ensayado. Si la demostración falla, se conserva el control de proximidad. El filtro no fija anchura funcional. La ruta histórica prepare sigue separada para conservar sus controles de regresión. El ámbito activo es prepareCertified.

En [OFF](resultados7D3C_V4/final/OFF-authoring.csv) y [ON](resultados7D3C_V4/final/ON-authoring.csv) las doce filas por modalidad cumplen el resultado esperado. Se rechazaron los cuatro contactos reales de ancho cero, y los cuatro corredores ordinarios y los cuatro de una ULP fueron válidos para autoría y generación. El corredor de una ULP mantiene uno, dos y dos componentes por fila en ambas orientaciones y ambos orígenes. No se amplía este argumento a aristas entre huecos o a jerarquías con inclinaciones arbitrarias.

## V4-03 · Calificación de Windows y AC03

Se reutiliza la autorización condicionada de IV. Boost 1.93.0 se verifica en compilación con BOOST_VERSION 109300. El archivo local boost_1_93_0.zip tiene SHA-256 `bbd41bccca000a50cb1b7ad0cd62a852978edbb851a222a613601b2d35092b6c`. No se añadió otro motor. La selección, fuentes y alternativas históricas se conservan en [III](MATRIZ_CALIFICACION_BACKENDS_7D3C_III.md) y [IV](INFORME_ETAPA7D3C_IV.md).

| Operación | Habilitación y control |
|---|---|
| cpp_rational | Fracciones construidas desde valores binarios finitos, comparación exacta de fracciones, control de bits en puntos explícitos. No vuelve exacta la trigonometría aproximada. |
| correct, is_valid | Cierre y sentido de anillo dentro del adaptador. Se rechazan contornos inválidos. No hay reparación libre de geometría. |
| union_, difference, intersection | Unión de fragmentos admitidos, sustracción de huecos y recorte por casilla. Se verifica la salida frente a la ocupación original en la partición vertical. Las exclusiones no reducen apoyo. |
| Área, centro, fronteras y conectividad | El núcleo comprueba áreas, incidencias, bandas y propietarios. GridCertificateTest inyecta salida faltante, desplazada de igual área y duplicada. Una contradicción impide certificar el recorte. |
| Fallos | Conversión insegura, precisión, entrada inválida, operación no soportada, cancelación, fallo interno y agotamiento tienen rutas de diagnóstico. La capa parcial no acredita inexistencia. |

Ninja identifica las mismas [2294 cabeceras de Boost](resultados7D3C_V4/final/boost_headers.txt) en en_grid para [OFF](resultados7D3C_V4/final/OFF_dependencies.txt) y [ON](resultados7D3C_V4/final/ON_dependencies.txt). Los ejecutables comprobados importan libgcc_s_seh-1.dll, libstdc++-6.dll, KERNEL32.dll y msvcrt.dll. Los dos bancos con hilos también importan libwinpthread-1.dll, cuyos avisos y licencia deben revisarse por separado antes de distribuir. No importan Qt, OpenGL ni una DLL geométrica. No se impone este backend al runtime de Dreamcast.

Para fuentes y derivados de Boost se deben conservar avisos de copyright y licencia completa, incluida su exención de garantías. La [BSL 1.0](https://www.boost.org/LICENSE_1_0.txt) exceptúa las copias compuestas exclusivamente por código objeto ejecutable generado. No se debe extender esa excepción al conjunto de un paquete portable. Si se distribuyeran runtimes MinGW, habría que identificar los binarios y sus licencias, revisar la [excepción de bibliotecas de ejecución de GCC](https://www.gnu.org/licenses/gcc-exception-3.1.html) y los requisitos de redistribución de las propias DLL. Las bibliotecas del sistema se resuelven en Windows. Qt del editor requiere revisión separada según kit y modo de enlace. No se preparó ni se autorizó una distribución. Esta comprobación no es un dictamen legal.

## V4-04 · Recursos

[CSV oblicuo](BENCHMARK_GEOMETRIA_7D3C_V4.csv) · [Cardinal](resultados7D3C_V4/measure/cardinal.csv) · [Marcos relativos](resultados7D3C_V4/measure/relative.csv)

Proceso independiente por carga OFF en serie. Tres pasadas, 100, 1000, 10000 y 100000 candidatos. Las 48 cargas oblicuas ordinarias terminaron sin candidatos pendientes. El cuadro recoge 100000 candidatos. Las columnas de memoria son máximos por columna en bytes, no necesariamente de la misma pasada.

| Perfil | V.3 ms, intervalo | V.4 ms, intervalo | Retención estimada | Compromiso con resultado | Pico de compromiso | Tras liberar | Bits observados |
|---|---:|---:|---:|---:|---:|---:|---:|
| Simple | 2035,90–2163,78 | 2019,35–2376,21 | 148895294 | 159199232 | 194633728 | 2756608 | 408 |
| Cóncavo | 3100,04–3268,11 | 3121,74–3320,98 | 134392624 | 111792128 | 111792128 | 2043904 | 508 |
| Hueco | 6458,68–6550,54 | 6487,09–6550,31 | 125125800 | 107347968 | 107347968 | 2396160 | 654 |
| Regional | 6159,67–6223,99 | 6215,70–6385,43 | 124569846 | 106876928 | 106876928 | 2736128 | 517 |

Las [lecturas de Windows](https://learn.microsoft.com/en-us/windows/win32/api/psapi/ns-psapi-process_memory_counters) separan memoria comprometida y conjunto residente. El perfil simple registró hasta 35442688 bytes por encima del compromiso al terminar la generación en la misma ejecución. En los demás perfiles el pico coincidió con el valor retenido. No implica ausencia de temporales. No hay medición de cada asignación interna de Boost ni límite garantizado del pico. La estimación de retención no es una medición del asignador. La precisión observada no acota todos los intermedios.

En el perfil con hueco, las medianas de instrumentación a 100000 fueron 0,304 ms para envolvente, 3237,265 ms de recorte, 143,880 ms de centro, 2354,704 ms de verificación y componentes y 594,527 ms de plano. La enumeración interior y gestión de resultados también consumen tiempo. Las mediciones agrupan operaciones relacionadas, sin atribuir un tiempo individual de cobertura al total del recorte.

Las cancelaciones interrumpieron entre 844 y 1249 candidatos en 24,33–35,16 ms. Con 1000 unidades de trabajo se examinaron 51 en cada serie. Los seis resultados fueron incompletos. La nueva escena alineada produjo 32/32 capas completas por lote frente a 0/32 en V.3. Las medianas de lote fueron 93,00 y 92,91 ms respectivamente, con arranque y E/S. No se infiere aceleración. En cardinal se completaron 33 cargas y tres cancelaciones controladas. A 100000 candidatos el perfil simple tardó 14,78–15,55 s y el complejo 36,04–36,94 s. En la [referencia V.2](INFORME_ETAPA7D3C_V2.md) los intervalos eran 15,29–18,01 s y 37,86–39,09 s. Las condiciones de carga del equipo no fueron controladas entre versiones. No se extrapola a Dreamcast.

## V4-05 · Auditoría técnica local

Por modalidad, 42 comparaciones de representación, 24 de continuidad y 126 de cuartos de vuelta verifican 192 combinaciones nuevas. Las 51 de V.2 volvieron a pasar por separado. Son combinaciones de escenas, políticas y representaciones, no 243 escenas independientes. Se reprodujeron las ocho sondas sintéticas y las 35 consultas libres. Los 120 centros de CB02 y las comprobaciones H01–H07 se conservan.

El recorrido de compatibilidad de V registra 512 correctos, 111 no soportados y cinco indeterminados justificados de 628 en cada modalidad. No se reclasifican como aciertos. De los 111, 103 corresponden a entradas rechazadas como inválidas y ocho a las dos rutas antiguas para cuatro orientaciones. La ruta activa se contrasta aparte en orig03, sq−0.1, sq−10.1 y sq45. Los cinco indeterminados son tilted en la vía anterior, bands, budget, cancel y range. El replay adicional registra 280 correctos y dos indeterminados justificados. V.1 verifica doce y tres filas de políticas por configuración. La restricción de 7D.3d sigue sin evaluar.

La [primera ejecución ON](resultados7D3C_V4/ON_ctest.log) pasó 25/25 en 222,83 s. sketch tardó 22,25 s e import_model 3,69 s. Tras la coordinación de autoría, [OFF](resultados7D3C_V4/final/regression/after/OFF_ctest.log) pasó 10/10 en 0,31 s. La [ejecución final ON](resultados7D3C_V4/final/ON_ctest.log) pasó 25/25 en 180,39 s, incluidas las 17 regresiones históricas. sketch tardó 2,07 s e import_model 1,98 s. En ambas pasadas ON process_integrity omitió la subprueba symlink por código 1314 de Windows. No se computa dicha subprueba como aprobada. Se conservan los antecedentes intermitentes y el timeout oficial de 45 s de import_model.

De los 31 incisos previamente parciales, 21 se consideran satisfechos en el dominio verificado y diez se mantienen bajo incertidumbre explícita. En C03.10 se ha realizado la revisión solicitada, sin aprobar un paquete de distribución. C03.11 y C05.14 mantienen su alcance diferido. Los controles negativos que protegen esas fronteras siguen vigentes.

La [matriz](MATRIZ_TRAZABILIDAD_7D3C_V4.md) conserva la clasificación previa y evalúa por separado cada uno de los 31 parciales. La incertidumbre se considera admisible únicamente si existe una causa concreta, diagnóstico, conservación de resultados independientes y ausencia de una falsa declaración de completitud. No se exige certificación matemática universal. Sigue siendo necesario bloquear una operación cuando la información no alcanza para decidirla.

AC01 preserva claves y ángulos. AC02 mantiene la definición confirmada como autoridad. AC03 limita el backend al alcance probado. AC04 separa fracción unitaria y pertenencia completa. AC05 conserva propietarios múltiples. AC06 limita la interpretación de recursos y AC07 reserva el cierre al autor. Se mantienen A-143 a A-146, H01–H07, CB02 y los límites de O01–O06 y L01–L05. No se extrapola desde ensayos finitos, coincidencias de área, estimaciones de memoria o una plataforma a dominios sin prueba. Los pendientes P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13 conservan su estado. No se evaluaron restricciones funcionales, regeneración, publicación productiva, interfaz táctica ni persistencia posterior.

**Estado Git.** Rama Interfaz_grafica en la base indicada, sin cambios preparados. El parche comprende los cambios propios y excluye su propio archivo y el inventario. Se preservan ambos documentos locales preexistentes y los registros de etapas anteriores. No se hizo commit, publicación, integración ni cierre.
