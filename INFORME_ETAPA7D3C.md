# 7D.3c · Verificación integral V

27/12/2026 · Windows Release · Interfaz_grafica · `6d5f340343c1808eecbcd7ec71ddf162ad14ac31`.

**Recomendación al autor. Mantener abierta 7D.3c.** Existe evidencia favorable para las geometrías cardinales que superan la preparación y certificación. En particular −0,1° y −10,1° ya conservan su identidad angular, pero siguen sin poder generar casillas. C06.03 requiere tratar los casos ordinarios. AC03 obliga a conservar las barreras de seguridad hasta disponer de una solución verificada. No se propone aceptar una limitación por el solo hecho de diagnosticarla correctamente.

[84 incisos](MATRIZ_TRAZABILIDAD_7D3C.md) · [Reproducción](PRUEBAS_7D3C.md) · [Registros](resultados7D3C_V) · [Mediciones](BENCHMARK_GEOMETRIA_7D3C.csv) · [Inventario](INVENTARIO_7D3C.md) · [Diff de V](cambios_7D3C.diff)

## Alcance y antecedentes

V agrega instrumentación externa y contrasta el producto de IV sin cambiar su implementación. [I](INFORME_ETAPA7D3C_I.md) fijó los rechazos de referencia. [II](INFORME_ETAPA7D3C_II.md) aportó la representación compuesta y la preparación. [III](INFORME_ETAPA7D3C_III.md) aisló pérdidas de conversión y topología. [III.1](INFORME_ETAPA7D3C_III_1.md) respaldó el candidato racional en 100 casos y 35 consultas experimentales. [IV](INFORME_ETAPA7D3C_IV.md) incorporó Boost.Geometry 1.93.0 y cpp_rational bajo condiciones. V reutiliza sus pruebas de certificado, generación, límites y vigencia, sin investigar de nuevo las bibliotecas.

## Precisión y alcance observado

- CB02. Con lado 1, giro cero e índices −10 a 9, cada origen 0, 0,1, 0,25, 0,5, 1,1 y 10,1 m obtuvo 20/20 centros frente a 20, 0, 20, 20, 8 y 16 respectivamente en I. También se inspeccionó cada casilla desde la escena. En largeCenter, origen 2⁵¹ y lado 0,75, X fue 18014398509481987/8, conservando 3/8 de desplazamiento.
- En cada configuración las 12 identidades angulares coinciden módulo 360, incluidos −1 y su vecino distinguible. De 2.000 comparaciones de índices, 935 dieron el piso representable y 1.065 indicaron fuera de rango conforme al cálculo independiente. H01 y H02 mantienen el rechazo conservador de las funciones originales. H03 distingue contextos, H04–H06 impiden validar evidencia contradictoria o insuficiente y H07 descarta la respuesta mal tipada aun con cancelación. No se sustituyeron sus expectativas.
- Ocho de nueve escenarios jerárquicos dieron el valor exacto esperado. three_level_scaled_rotated permanece incierto. La rampa anclada al hijo a 0,25 m de un padre situado a 100.000.000 m, escala (2,2,3), coincide con la versión regional en seis claves aceptadas de nueve examinadas. La clave (0,0) tiene cobertura 3/4 y altura 1/4. El centro X cambia de 100.000.000,5 a 0,5 por el rebase. En stack se conservaron alturas 7/2 y 17/2 sin mezclar superficies.
- Revisión manual de las filas de probe.txt y diagnósticos. hole0_edge da área unitaria y cobertura completa falsa por el borde del hueco. hole2_boundary acepta 15/16 por mínimo, con altura del plano 5/2 y sin posición apoyada. Se probaron además la política central, el 75 % inclusivo y sus dos vecinos, el umbral cero y contactos sin área. La sonda pinch de IV preserva dos propietarios centrales sin área central única.

### Clasificación por configuración

313 entradas y 628 observaciones, incluidas dos capas adicionales y una cancelación. Los recorridos comparten casos y no se suman como casos independientes.

| Recorrido | Correcto | No soportado | Indeterminado justificado | Incorrecto |
|---|---:|---:|---:|---:|
| Planar local |309|4|0|0|
| Escena, capas y cancelación |199|107|9|0|
| Total |508|111|9|0|

Los 107 incluyen 103 rechazos de entrada, entre ellos regiones incompatibles con la autoría actual y la capa superior inválida deliberada. Se verificó su aislamiento sin dar por probada la invalidez matemática de cada original. Los otros cuatro son orientaciones sin soporte que también bloquean la vía planar. Las nueve indeterminaciones corresponden a cuatro pérdidas aritméticas, una transformación incierta, dos límites de enumeración, una limitación de componentes y una cancelación. La ausencia de discrepancias en propiedades comparadas no certifica las omitidas.

El banco original aporta 151 proyecciones, incluidos los ejemplos acotados 17 y 18. Se intentó también la vía de escena con sus recortes. Las exclusiones solo preservan referencias, sin alterar apoyo. Las 56 evaluaciones de 50 fixtures ampliados se reutilizan dentro de replay. **No evaluado** en V como función productiva queda el cálculo de restricciones, las ocho sondas sintéticas de estados de ampliación como batería independiente, las 35 consultas de punto libre de III.1 y la totalidad de posibles representaciones de caras, cajas y nodos importados. La comprobación se concentra en superficies confirmadas en memoria, sin recorrido gráfico ni persistencia táctica.

## Bloqueos y propuestas sujetas a autorización

1. En [FrameMap](src/grid/Generation.cpp) solo existen bases certificadas para 0, ±90 y 180°. orig_03angle, −0,1°, −10,1° y 45° conservan estados incompletos sin cobertura conocida. Proponer evaluación por intervalos refinables de la base y certificación de signos, índices, umbral y pertenencia. Cuando un intervalo cruce la frontera se necesita una vía exacta demostrada o mantener el bloqueo. No redondear al cardinal.
2. En [preparación](src/grid/Preparation.cpp), el control de la normal rechaza orig_19 y orig_34a. El área proyectada con huecos rechaza orig_10 y decimal. En ambos grupos la comparación planar de la clave seleccionada sí coincide. Proponer recalcular normal y área con racionales desde los valores conservados, certificar el plano y la conversión de salida antes de habilitar la capa. Esto no recupera pérdidas previas. tilted a 15° exige además certificar la composición jerárquica.
3. La variante de corredor de una ULP conserva una componente en el cálculo directo. La validación espacial heredada informa cruce o contacto antes del generador. Revisar por separado los predicados de validación frente a una referencia exacta bajo L04, preservando 7C.1. No ensanchar el corredor ni admitir automáticamente entradas rechazadas.
4. En bands con presupuesto de bandas cero se conserva cobertura 1, centro interior y altura 0, sin componentes confirmadas. budget y range detienen la enumeración sin convertir una inspección individual en generación completa. En partial la capa válida conserva su evidencia y la ejecución queda incompleta. La cancelación previa produce cero capas. Las pruebas de IV exigen que los estados cancelados, bloqueados o incompletos no tengan vigencia global confirmada. Current solo se refiere a la instantánea entregada. La comprobación contra la escena activa y publicación se difieren a 7D.3e.

Se mantienen A-143 (H01–H04 de cuadrícula), A-144 (G01–G05), A-145 (B01–B10 y R01–R06) y A-146. Las sondas H de revisión son distintas de las resoluciones de A-143. Permanecen CB02, [O01–O06](DICTAMEN_AUDITORIA_7D3C_III.md), [L01–L05](DICTAMEN_AUDITORIA_7D3C_II.md), P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Sin correcciones productivas ni inicio de 7D.3d o 7D.3e.

## Regresiones y comparación histórica

CTest Release pasó [8/8 sin editor](resultados7D3C_V/OFF_ctest.log) en 0,61 s y [23/23 con editor](resultados7D3C_V/ON_ctest.log) en 364,28 s. Las 17 históricas pasaron, incluido import_model en 6,70 s con timeout de 45 s. sketch tardó 81,28 de 90 s. Este antecedente no cierra P-174. Sin instalaciones nuevas. CMake ON avisó de cabeceras Vulkan opcionales ausentes, sin impedir compilación ni pruebas. La sonda enlazó directamente en_grid y en_scene. En ambos modos las dependencias directas del ejecutable geométrico solo fueron libgcc_s_seh-1, KERNEL32, msvcrt y libstdc++-6. No requiere enlazar Qt ni OpenGL.

[Replay](resultados7D3C_V/replay.csv) produjo 100/100 coincidencias por modo, incluidas las variantes de inversión, ciclo, intercambio X/Z y hueco. A09 mantuvo un componente, A12 dos separados por 2⁻⁴⁰ y A20 dos de área 3/8 cada uno. [Contrastes adicionales](resultados7D3C_V/compare.log) verificaron 24 representaciones de un cuadrado por modo, incluidas las dos diagonales y cambios de orientación, y la equivalencia espacial de giros cardinales. Estos resultados sobre entradas planas no suprimen los bloqueos desde escena.

## Mediciones Windows

Ryzen 5 1600X, 12 hilos lógicos, Windows 10 x64, GCC 15.1.0, Release OFF. Dos ejecuciones por carga, sin calentamiento, un proceso por observación, límite de trabajo de 500 millones de unidades. La primera serie pudo coincidir con los contrastes posteriores a CTest. La dispersión incluye planificación y arranque en frío. Se muestran milisegundos de generación sin preparación, bytes retenidos estimados por el generador, máximo de memoria residente del proceso en bytes y pico de bits observado en los puntos de control.

| Forma | Candidatos | ms 1 | ms 2 | Retención | Pico máximo | Bits |
|---|---:|---:|---:|---:|---:|---:|
|flat|100|84.5678|17.4266|148400|4427776|8|
|flat|1000|156.229|153.355|1482200|5464064|11|
|flat|10000|1640.3|1485.25|14820200|17899520|15|
|flat|100000|15264.4|14754.7|148200200|111702016|18|
|complex|100|47.7501|47.8879|98012|4534272|9|
|complex|1000|385.461|376.761|1053902|5410816|11|
|complex|10000|3625.34|3562.45|10553522|12144640|14|
|complex|100000|36130.8|35731.7|105595664|111886336|18|
|offset|100|57.3404|57.4381|103302|4509696|115|
|offset|1000|438.108|429.648|1082772|5431296|118|

flat usa un rectángulo de altura 10. complex añade concavidad y hueco triangular. offset cambia ancho y origen X a −0,1. El [CSV](BENCHMARK_GEOMETRIA_7D3C.csv) conserva preparación por separado y acumulados en ns. En la primera ejecución compleja de 100.000, la envolvente tardó 5.900 ns, las booleanas 28,011 s, la clasificación 0,884 s, certificación con componentes 6,251 s y plano 0,404 s. El resto incluye recorrido, almacenamiento y coordinación. La instrumentación no aísla todo el recorrido de enumeración ni separa componentes de certificación. El tamaño aritmético observado no acota todos los temporales de Boost.

La memoria retenida es una estimación lógica. ws_before y ws_after miden el conjunto residente y peak_ws incluye temporales e inicialización. No se puede atribuir el pico exclusivamente a temporales ni usar 496 bytes históricos como presupuesto. No se extrapola a Dreamcast. Dos solicitudes de cancelación tras una espera programada de 20 ms devolvieron ejecución cancelada con 0 y 175 candidatos examinados, en 56,71 y 28,32 ms de generación total. No son latencias medidas desde la señal. Las dos corridas decimal terminaron con código 1 y cero examinados por área no verificable.

## Estado de entrega

Cambios locales limitados a coordinación, pruebas externas y evidencia de V. Sin cambios en código productivo, CMake, contratos, pruebas previas ni evidencias anteriores. Sin commit, publicación, integración ni cierre. Los dos archivos locales anteriores permanecen fuera del índice. El autor debe revisar el alcance de las correcciones antes de autorizarlas.
