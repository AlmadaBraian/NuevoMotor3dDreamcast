# CON-1.1 Fix1 · Continuidad táctica

## Validación manual

1. Extraé el ZIP completo en un directorio local escribible. Abrí Archivo → Abrir proyecto y elegí Cruces/project.json. Es una reconstrucción editable de tres niveles con las medidas de prueba, sin recursos ni cámaras del autor.
2. Abrí Cuadrícula táctica. Para repetir el estado inicial usá lado 1 m, giro 0°, origen X/Z 0, cobertura Mínimo de área del 75 %, radio 0,25 m, altura 1,75 m y pendiente máxima 45°. En Perfil y reglas de paso comprobá Conectar superficies y las tres superficies habilitadas.
3. Generá la cuadrícula y abrí Diagnóstico de conexiones. Compará Piso y Rampa y luego Rampa y Plataforma. Hay bordes a igual altura pero faltan vecinos. Pulsá Usar este origen y regenerar. La propuesta común para este ejemplo da X = −0,4376 m y Z = 0. Si ya se había conservado ese valor local, podés pasar directamente al punto siguiente.
4. Verificá 16 pasos directos por unión y sentido. Cerrá el proyecto y volvé a abrirlo. Comprobá el origen y ejecutá RUN GAME. Caminá por los tres niveles en ambos sentidos. Pasá al modo táctico. Deben aparecer 125 destinos desde una posición válida. Elegí uno del otro lado y confirmá. Repetí el recorrido inverso.
5. Alterná Visualización durante la prueba. La cuadrícula de diagnóstico puede estar apagada. Los indicadores de movimiento siguen disponibles. Probá desactivar Conectar superficies y regenerar. No deben quedar pasos entre apoyos. Reactivalo al terminar.
6. EjemploRampas y CasosPrevios contienen los escenarios de regresión. No traslades el valor X del ejemplo a otra construcción sin revisar su propio diagnóstico.

## Causa y alcance comprobados

Se usaron dos copias independientes del proyecto reciente prueba con cámaras fija, seguimiento y orbital, una rampa de 35,193939° y tres apoyos. El manifiesto y la revisión activa coincidían en ambas. La captura no aporta un identificador inequívoco del archivo.

La primera diferencia reproducida al reabrir está en el origen efectivo. CON-1.1 reaplicaba los parámetros iniciales al panel existente en cada cambio de proyecto. Para proyectos sin archivo de parámetros aplicaba los valores de fábrica. Con X = −0,44 m había pasos. Tras cerrar y reabrir se recuperaba X = 0. La opción de conexión seguía habilitada y no había superficies aisladas.

Las dos uniones se encuentran en X ≈ −3,279932 y 2,404675 m. Con origen cero la mayor cobertura por superficie en las columnas compartidas es 72,01 % y 59,53 %. Ninguna alcanza el 75 %. Existen centros en los tres apoyos, pero faltan centros vecinos para cruzar. Los bordes están certificados. La búsqueda no recibe aristas entre apoyos y la visualización no las elimina. La exploración libre comprueba la huella sin depender de esas casillas.

## Medición en la misma escena

| Configuración | Posiciones | Aristas dirigidas | Entre superficies | Alcanzables desde piso, incluida salida | Ruta ida/vuelta en posiciones |
|---|---:|---:|---:|---:|---:|
| X = 0, 75 %, antes y después | 108 | 660 | 0 | 42 | 0 / 0 |
| X = −0,44 antes de cerrar | 126 | 850 | 64 | 126 | 12 / 12 |
| CON-1.1 al reabrir, X = 0 | 108 | 660 | 0 | 42 | 0 / 0 |
| Fix1 al aceptar y reabrir, X = −0,4376 | 126 | 850 | 64 | 126 | 12 / 12 |
| Mismo origen, conexiones desactivadas | 126 | 786 | 0 | 48 | 0 / 0 |

Con X = 0 y política de centro también hubo 64 aristas entre superficies. Fix1 no cambia la política. La propuesta común se calcula con los bordes paralelos y se aplica solo al confirmarla. No se fuerza una ruta ni se cambia la geometría. El resultado puede seguir bloqueado si la anchura, la cobertura, el perfil o las restricciones lo exigen. No se garantiza que exista un origen común para cualquier cadena.

## Límites de la comparación

Se extrajeron ambos ZIP de referencia y se ejecutó su comprobación integrada de persistencia. El servicio de escritorio no estuvo disponible para abrir la escena del autor dentro de ambos ejecutables históricos. La comparación cuantitativa corresponde a sondas de Release y ventanas Qt sobre copias de la escena, no a instrumentación directa de los dos ZIP. Con idéntica configuración efectiva no se demostró una diferencia del motor. Tampoco se conoce el origen efectivamente utilizado en la sesión histórica del autor. La corrección se limita a la pérdida reproducida del ajuste y al diagnóstico de múltiples uniones.

Las 59 comprobaciones anteriores verificaban por separado cruces con cuadrículas compatibles, preferencias, reapertura de escenas y capas de F5. Faltaba comprobar en la misma sesión un origen no predeterminado indispensable para dos pasos, el cambio de proyecto, la recuperación del origen y el conjunto de destinos tras entrar al modo táctico.

Los ajustes de cuadrícula se conservan localmente por proyecto y escena. No viajan con el ZIP ni cambian configuracion-con1.json. En un equipo nuevo o sin preferencias guardadas, el usuario debe confirmar el ajuste si la cuadrícula inicial deja huecos. No se cambió el formato persistente del proyecto ni de la escena. Estado posterior en el [cierre formal](CIERRE_CON1.md).

## Resultados de Release

49 de 49 con editor y 11 de 11 sin editor. El portable incluye on.txt, off.txt y las mediciones. control.txt aísla la lógica de apertura de Projects.cpp de la referencia Git ba370541 con el motor de la prueba y sin restauración local de cuadrícula. En esa prueba X = −0,44 sobrevivió al cierre y reapertura en la misma ventana. CON11.txt reproduce la pérdida antes de corregirla. after.txt corresponde a la copia de prueba con Fix1. demo.txt corresponde al escenario reconstruido.

La nueva regresión tactical_continuity verifica el hueco inicial, el diagnóstico, la propuesta, el cruce libre y las rutas en ambos sentidos, el rechazo con la conexión deshabilitada, la reapertura y los destinos al alternar capas en F5. Para repetir el ensayo del portable desde una carpeta de trabajo vacía usá EnlaceNocturnoEditor.exe --verificar-cruces. Usa una copia temporal de Cruces y preferencias aisladas. El resultado esperado es código 0 y verificacion-cruces.txt con origen recuperado y 125 destinos.
