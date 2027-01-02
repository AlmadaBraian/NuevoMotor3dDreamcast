# 7D.3c-V.1 · Correcciones y verificación local

**Recomendación al autor. Mantener abiertas 7D.3c y A-146.** Las rutas nuevas permiten resolver los casos objetivo en un dominio acotado. Falta decidir cómo consumir los resultados acotados en el generador general sin sustituir una fracción exacta por una estimación. La auditoría debe valorar también la diferencia entre preparación táctica y validación de autoría.

## Alcance y referencias

Se integró V por avance rápido desde `6d5f340343c1808eecbcd7ec71ddf162ad14ac31` hasta [20a472d](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/20a472d81fe88ac3684f48e416cf8298de309f6b). La rama de revisión se conservó. El único [commit administrativo](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/528db1ef03968641ec87ff7f3bcb0021145db73a) publicó el cierre **exclusivo de V**. Es la base de V.1 en Interfaz_grafica. El autor autorizó después la publicación exclusiva de V.1 en `revision/7D3c-V.1` para auditoría independiente. El [inventario SHA-256](INVENTARIO_7D3C_V1.sha256) cubre la entrega salvo el propio inventario.

[Informe de V](INFORME_ETAPA7D3C.md) · [Matriz normativa](MATRIZ_TRAZABILIDAD_7D3C.md) · [Registros de V.1](resultados7D3C_V1) · [Contraste posterior](resultados7D3C_V1/after)

## Trazabilidad y resultados

| Corrección | Requisitos aplicables de A-146 | Antes | V.1 |
|---|---|---|---|
| CV01 | C01.04–06, C04.01–11, C05.01–06, C06.03 y 06–09 | FrameMap rechaza orientaciones oblicuas | generateBounded decide existencia por intervalos en paralelogramos sin recortes. Se compararon 15 combinaciones de geometría, ángulo y política por configuración |
| CV02 | C01.08–11, C02.04–08, C04.05–07, C06.05–07 | orig_10 y decimal sin área certificada, orig_19 y orig_34a sin plano | Los cuatro pasan preparación, generación, clasificación y contraste independiente de claves en la ruta habitual |
| CV03 | H03 de A-143, C02.06, C05.08–11, C06.08–10 | Contacto espurio por la zona de proximidad de la validación | prepareCertified discrimina separación estricta de aristas en contorno horizontal. Una componente en el corredor de una ULP y rechazo de contacto y cruce reales |
| CV04 | C01.07–12, C02.02–05 y 12, C05.05–06, C06.05 y 13 | three_level_scaled_rotated incierto y tilted sin preparación exacta | boundPoint acota la jerarquía y generateBounded resuelve las 12 decisiones de tilted, con tres casillas existentes |

### CV01 y CV04

[Bounded.cpp](src/grid/Bounded.cpp) usa la identidad angular firmada y la serie con redondeo hacia fuera de II. Las coordenadas de los cuatro vértices se acotan desde la autoridad, incluidas las transformaciones de ancestros. Se comprueba el paralelogramo en racionales y la invertibilidad de su proyección por intervalos. El recorrido incluye la envolvente conservadora. En cada cuadrado local [0,1]² los parámetros son no negativos. Para cada semiplano afín, tomar los extremos inferiores de sus coeficientes da una condición suficiente de inclusión y los superiores una condición necesaria. El recorte de ambos polígonos con cpp_rational encierra el área real. La convexidad garantiza un componente si el área es positiva. La altura se acota por interpolación afín separada de la pertenencia central.

Las decisiones usan prueba de área positiva y la política solicitada. En este dominio cerrado y sin huecos, la inclusión del cuadrado en la intersección interior queda probada si su área es uno. En las geometrías generales de IV sigue siendo indispensable verificar las fronteras. Si los extremos no deciden la política se conserva la incertidumbre. No se redondean ángulos al cardinal ni se introduce un epsilon. Cada clave conserva contexto e índices. El indicador decisionsComplete se refiere solo a las decisiones de existencia. No certifica exactitud puntual, vigencia activa ni publicación.

| Superficie y giro | Examinadas por política | Completa | Centro | Mínimo 75 % |
|---|---:|---:|---:|---:|
| [−2,2]² a −0,1° |36|8|16|16|
| [−2,2]² a −10,1° |36|8|16|16|
| [−2,2]² a 45° |36|4|12|12|
| [−2,2]² a 33° |36|8|16|12|
| orig_03angle, [−2,3]² a 33° |64|13|25|21|

Los recuentos son casillas existentes. El control independiente de Python usa 100 dígitos decimales para trigonometría y recorta la superficie en coordenadas de cuadrícula con Fraction, a diferencia del recorte de la casilla en el producto. Se comparan totales para las tres políticas. En los tres giros solicitados y tilted se contrastan además las cotas de cobertura y la decisión por clave para el mínimo, y las alturas de tilted. La prueba numérica independiente no demuestra exactitud universal.

Para three_level_scaled_rotated, X quedó en [1000000.37503693493187, 1000000.375036934931984] m con entradas float originales. La referencia independiente está dentro del intervalo. No se conoce X como racional exacto. El valor central de presentación nunca sustituye el intervalo. La rampa tilted mantiene la traslación de 100.000.000 m del padre, 0,25 m locales, escala (2,2,3) y giro Y de 15°.

### CV02 y CV03

[Preparation.cpp](src/grid/Preparation.cpp) reintenta el cálculo cuando la aritmética comprobada detecta pérdida en la normal o el área. Requiere transformación sin pérdida y conversión mundial reversible. Suma productos cruzados racionales, comprueba coplanaridad, descuenta únicamente huecos y exige área positiva. Conserva exactArea como texto racional derivado. El campo projectedArea solo se rellena en el reintento cuando la conversión es exacta. Consumidores de Prepared deben considerar ambas representaciones. Si la normal escalada no cabe exactamente, la preparación permanece bloqueada. Una pérdida previa de autoridad no se reconstruye.

[Spatial.cpp](src/scene/Spatial.cpp) conserva el camino histórico de 7C.1. La ruta táctica explícita puede demostrar que dos segmentos horizontales del mismo contorno son disjuntos si sus intervalos cerrados en X o Z están estrictamente separados. La comparación se hace sobre los extremos almacenados. No se relajan cruces entre contornos, bordes degenerados ni reglas de huecos. Se contrastaron tanto nextafter(0,5 hacia 1) como nextafter(1 hacia 2), este último con área exacta 6 + 2⁻⁵². La confirmación de autoría por el validador anterior sigue siendo un límite de extremo a extremo.

## Alcance verificado y clasificaciones

- La reproducción OFF anterior a los cambios dio 508 correctos, 111 no soportados y 9 indeterminados sobre 628 observaciones. Ver [antes](resultados7D3C_V1/OFF_integral.csv) y [diagnósticos](resultados7D3C_V1/OFF_diagnostics.txt). El código original de V volvió a ejecutarse después en cada configuración con 512 correctos, 111 no soportados, 5 indeterminados justificados y cero discrepancias en los campos contrastados. Las 103 entradas rechazadas y las 8 observaciones de ángulos no soportados corresponden al recorrido histórico. Las cinco indeterminaciones son tilted, bands, budget, cancel y range. Las vías nuevas se probaron aparte, sin recategorizar las filas previas.
- Se conservaron H01–H07, 120 centros, 12 identidades angulares, 2.000 pisos y 24 representaciones por modo. El comparador de V sigue informando el escenario incierto de la interfaz puntual anterior. Replay dio 100/100 por modo, incluidas A09, A12 y A20. Las importaciones directas del ejecutable de generación no incluyen Qt ni OpenGL.
- [8/8 sondas de estados](resultados7D3C_V1/states.csv) reproducidas y comparadas con los registros originales. Son controles sintéticos de política. [35/35 consultas libres](resultados7D3C_V1/free.csv) reproducidas con el ejecutable racional de III.1 y el oráculo independiente. No equivalen a un servicio productivo de consultas.
- **No soportado por la ruta acotada** queda el caso oblicuo general con concavidad, recortes, niveles explícitos o varias componentes. **No evaluado** queda el uso de estas cotas con publicación activa, restricciones o navegación. Se conserva la separación entre generación de IV y la evidencia suplementaria de V.1. La ruta de IV sigue rechazando rotaciones oblicuas y la de validación ordinaria conserva su respuesta histórica. Esas expectativas están explícitas en GridGenerationTest y GridPrecisionTest.
- Resultados incorrectos iniciales del instrumental y fallos se documentan abajo. Ningún bloqueo se suma como éxito geométrico. Se mantienen AC03, CB02, O01–O06, L01–L05, P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13.

## Rendimiento y memoria

[Mediciones de V](BENCHMARK_GEOMETRIA_7D3C.csv) y [mediciones locales](resultados7D3C_V1/bench.csv), dos repeticiones por carga con el mismo controlador. Se muestran los tiempos de generación en ms, separados de la preparación, y el máximo residente del proceso en bytes. La estimación lógica de retención de V.1 es independiente del pico de proceso.

| Caso | N | V ms | V.1 ms | Pico V | Pico V.1 | Retención V.1 | Bits V.1 |
|---|---:|---|---|---:|---:|---:|---:|
| flat | 100 | 84.5678 / 17.4266 | 17.5465 / 17.504 | 4427776 | 4386816 | 148400 | 8 |
| flat | 1000 | 156.229 / 153.355 | 155.198 / 158.464 | 5464064 | 5484544 | 1482200 | 11 |
| flat | 10000 | 1640.3 / 1485.25 | 1521.96 / 1618.79 | 17899520 | 17874944 | 14820200 | 15 |
| flat | 100000 | 15264.4 / 14754.7 | 15123.5 / 14942.3 | 111702016 | 111652864 | 148200200 | 18 |
| complex | 100 | 47.7501 / 47.8879 | 48.8715 / 47.8323 | 4534272 | 4538368 | 98012 | 9 |
| complex | 1000 | 385.461 / 376.761 | 501.798 / 380.792 | 5410816 | 5529600 | 1053902 | 11 |
| complex | 10000 | 3625.34 / 3562.45 | 3712.06 / 3706.6 | 12144640 | 12144640 | 10553522 | 14 |
| complex | 100000 | 36130.8 / 35731.7 | 36755.8 / 36545.9 | 111886336 | 111853568 | 105595664 | 18 |
| offset | 100 | 57.3404 / 57.4381 | 57.0376 / 54.8804 | 4509696 | 4452352 | 103302 | 115 |
| offset | 1000 | 438.108 / 429.648 | 448.082 / 437.279 | 5431296 | 5439488 | 1082772 | 118 |
| decimal | 100 | bloqueo / bloqueo | 62.7165 / 60.1454 | 3686400 | 4599808 | 99084 | 359 |

En decimal, V examinó cero candidatos. El pico anterior corresponde al rechazo. En V.1 ambas corridas completaron 100 y el crecimiento observado alcanzó 359 bits. Con 100.000 candidatos, las estimaciones retenidas de flat y complex se mantuvieron. Las cancelaciones programadas a 20 ms devolvieron estado cancelado con 210 y 129 examinados a los 53,14 y 21,49 ms desde el inicio, sin garantizar una latencia máxima. El CSV separa envolvente, booleanas, centro, verificación con componentes y altura. Dos muestras no permiten atribuir variaciones pequeñas al cambio.

Las tablas anteriores miden la vía habitual. Los archivos OFF/ON_policies_2/3.csv contienen las mediciones específicas de generateBounded con 36 o 64 candidatos por ejecución. El pico es acumulativo dentro de cada proceso. No hay medición equivalente de V porque la rotación estaba bloqueada. No se extrapolan estas cargas pequeñas a 100.000 candidatos oblicuos ni los tiempos Windows a Dreamcast.

## Compilaciones, regresiones e incidencias

Windows 10 AMD64, Ryzen 5 1600X, GCC MinGW 15.1, Qt 6.12.1, CMake y Ninja, Release con el Boost 1.93.0 ya verificado en IV. No se instalaron dependencias. Se utilizaron árboles nuevos build/V1/OFF y build/V1/ON. Se comprobó en ambos la configuración efectiva de CMake. Se descartó un intento preliminar en build/7D3cV1 que había recibido literalmente $mode. Se reanudaron las compilaciones en serie después de interrumpir compilaciones concurrentes lentas, y se recompiló tras corregir el caso de altura cero. CMake ON advirtió de cabeceras opcionales de Vulkan ausentes.

| Ejecución | Resultado | Evidencia |
|---|---|---|
| Inicial OFF | 8/9. Falló la nueva prueba grid_bounds | [Registro](resultados7D3C_V1/OFF_first_ctest.log) |
| Inicial ON | 22/24. sketch excedió 90 s en 90,20 s y grid_bounds aún tenía la versión anterior | [Registro](resultados7D3C_V1/ON_ctest.log) |
| Final OFF | 9/9 en 0,66 s | [Registro](resultados7D3C_V1/after/OFF_ctest.log) |
| Final ON | 24/24 en 187,04 s, incluidas las 17 históricas | [Registro](resultados7D3C_V1/ON_final_ctest.log) |

El redondeo hacia fuera de alturas idénticamente cero introducía subnormales cuya representación racional agotaba el presupuesto de bits. Para un plano horizontal sin ancla se conserva directamente la constante autoritativa. El oráculo inicialmente obtuvo un residuo al recortar en decimal una cobertura completa. Se conserva el [fallo](resultados7D3C_V1/OFF_initial_oracle.log). El recorte de referencia se corrigió usando fracciones sin flexibilizar la comparación. También se corrigió el desempaquetado de argumentos del controlador adicional de políticas antes de ejecutarlo.

El timeout intermitente de sketch queda abierto. La prueba había emitido sus cuatro grupos de comprobaciones antes del timeout. La repetición con el mismo límite pasó en 2,89 s. Causa sin determinar. import_model pasó en 6,11 y 1,98 s con 45 s de límite. La segunda ejecución no descarta intermitencia.

## Reproducción

Usar el entorno de [V](PRUEBAS_7D3C.md) y destinos limpios en una copia de trabajo con V.1. Para el antecedente se ejecutaron grid_precision_test y tests/audit_scene_7d3c.py OFF con los binarios de V antes de los cambios. Las filas, salidas y diagnósticos de escena coincidieron con V al normalizar finales de línea. Para reproducir V.1 con el kit en PATH y CMAKE_PREFIX_PATH configurado, sin sobrescribir entregas anteriores, ejecutar desde la raíz en un entorno donde resultados7D3C_V1 sea nuevo.

```powershell
New-Item -ItemType Directory resultados7D3C_V1
foreach ($mode in 'OFF','ON') {
    cmake -S . -B "build/V1/$mode" -G Ninja -DCMAKE_BUILD_TYPE=Release "-DEN_BUILD_EDITOR=$mode" -DBUILD_TESTING=ON
    cmake --build "build/V1/$mode" --parallel 1 --target all grid_generation_bench
}
ctest --test-dir build/V1/ON -C Release -j 1 -V --no-tests=error
python -B -X utf8 tests/verify_v1.py OFF ON
python -B -X utf8 tests/verify_policies_v1.py resultados7D3C_V1 build/V1 OFF
python -B -X utf8 tests/verify_policies_v1.py resultados7D3C_V1 build/V1 ON
python -B -X utf8 tests/replay_v1.py resultados7D3C_V1
python -B -X utf8 tests/bench_7d3c.py build/V1 resultados7D3C_V1/bench.csv
```

El ejecutor de verificación ejecuta CTest OFF y reutiliza compare_7d3c, audit_scene_7d3c y run_generation sin cambios. La repetición libre requiere build/III1/rational.exe, SHA-256 local `6cf52923fecafcadbc91fb48104c2a8a88d8e4702f2deb4b1258ab3e75d9f9df`. Si falta, compilar solo la ruta rational de [III.1](experiments/7D3c_III_1/reproduce.ps1). Se conservaron los intentos iniciales y se normalizaron los registros nuevos a UTF-8 y LF. De objdump se conservan el formato y las importaciones.

## Archivos y estado Git

- CMakeLists.txt registra la compilación de Bounded.cpp y la suite grid_bounds. src/grid/Bounded.h y .cpp contienen generación acotada. src/grid/Preparation.h y .cpp implementan recuperación racional, preparación certificada y cotas de punto. src/scene/Spatial.h y .cpp incorporan la prueba de separación.
- tests/GridBoundsTest.cpp y tests/check_bounds.py verifican CV01–CV04. tests/BoundsBench.cpp y tests/verify_policies_v1.py miden y contrastan las políticas. tests/replay_v1.py y tests/verify_v1.py reproducen antecedentes y verificaciones. Registros bajo resultados7D3C_V1/.
- PROJECT_STATUS.md y docs/TASKS.md indican presentación local. Este informe reúne los resultados. Los documentos de coordinación de V se verificaron en su commit, las demás huellas del inventario contra los archivos conservados. DECISIONES_7D3C_PROPUESTA_RATIFICACION.md e INSTRUCCION_CODEX_7D3C_I.md siguen sin seguimiento y con sus huellas iniciales.
- Sin cambios en las pruebas históricas, contratos, persistencia, interfaz ni Dreamcast. Índice vacío de cambios. Sin integración ni cierre de V.1 y sin inicio de 7D.3d.
