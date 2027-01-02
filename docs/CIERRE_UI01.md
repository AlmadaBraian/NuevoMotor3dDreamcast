# Acta de cierre conjunto de UI-01 y UI-01.1

El autor acepta y cierra ambas entregas en Interfaz_grafica, sobre la base publicada de CON-3 d8fee39d7ee82e368857d88ecc656f4961d7c363. Autoriza commit y publicación en AlmadaBraian/NuevoMotor3dDreamcast.

## Alcance aceptado

- [UI-01](UI01.md). Una, dos o cuatro vistas con perspectiva y ortográficas XZ, XY e YZ, navegación, encuadre, maximización, planos, medición y capas independientes. Escena, selección, historial y recursos gráficos compartidos. Edición en orientaciones compatibles. RUN GAME conserva su visor.
- Jerarquía, inspector, cuadrícula táctica, recursos y texturas acoplables, flotantes y agrupables. Disposiciones predefinidas y personalizadas en preferencias globales.
- U07 completada. Materiales y UV con Ctrl+U conserva Caras, recuerda la última pestaña compatible y vuelve a Material si corresponde. Se retiró el acceso duplicado.
- [UI-01.1](UI01_1.md). Reorganización de herramientas de superficies completada. Barra configurable horizontal y vertical, seis grupos funcionales, última herramienta y parámetros contextuales. Dibujo libre y ocho perfiles para superficies, huecos y exclusiones. Las curvas se segmentan y los recortes se editan por puntos. Los contornos no crean mallas visuales. Sin migraciones.

## Resolución de las cinco observaciones

Al cruzar otra vista en selección de superficies el movimiento del puntero cambiaba la vista activa de 2 a 0 antes del clic. Se reprodujo la falta de cambio en el fotograma de destino. La prueba gráfica acciona menús y compara imágenes en las tres distribuciones.

| Caso | Corrección aceptada |
|---|---|
| C01 | El tránsito del puntero conserva la vista. Sólido usa un tono neutro identificable frente a texturizado y alámbrico. |
| C02 | Cada área conserva su modo. El rótulo identifica la vista y el modo y comparte acciones con Vista activa. |
| C03 | Los contornos de selección respetan las capas independientes de superficies y restricciones. |
| C04 | Se distinguen panel táctico, visibilidad general y capa gráfica por vista. |
| C05 | La cuadrícula de construcción respeta el paso de cada vista sin modificar la táctica. |

## Evidencia y distribución

Validación manual inicial 41/46 con cinco fallos y ninguna pendiente. Validación de UI-01.1 34/34 sin observaciones. El autor confirmó las cinco correcciones.

Las pasadas previas con editor dieron 54/59 y 57/59, seguidas de 2/2 dirigidas. ViewActionsTest espera la exposición y el cierre del menú y comprueba una sola activación. ImportTest aísla preferencias, espera el diálogo y su campo, envía una sola vez y comprueba la solicitud de deselección y la jerarquía. Se conservaron las comparaciones gráficas y los criterios de aceptación. No se demostró una causa única ni un defecto productivo que justificase cambiar el ejecutable.

Release final sin reintentos con CTest en Windows x64. Con editor 59/59 en 406,68 s y sin editor 14/14 en 2,62 s. Véanse [procedimiento e incidencias](UI01_1.md). La verificación posterior solo cambió pruebas y documentos. El ZIP conserva los informes previos.

Portable aprobado e intacto `EnlaceNocturno-UI01.1-Windows-x64.zip`. SHA-256 `78995c3f94948f01a5fbe7550e746be01875ec393f50ca7a5c1f7e519766e9d5`. Integridad 44/44, arranque independiente y escritura y reapertura del taller comprobados. La publicación Git incluye fuentes y documentación, sin binarios.

## Pendientes conservados

- Intermitencia histórica de recenter y causas todavía indeterminadas de algunas incidencias automatizadas. Validación física de desconexión de monitores.
- Magnetismo de entidades completas y conjuntos. Resolución automática no destructiva de uniones entre superficies aprobada para CON-6. Ampliación adaptativa de superficies de movimiento pendiente de aprobación completa.
- Se mantienen los demás pendientes de [CON-2](CIERRE_CON2.md) y [CON-3](CIERRE_CON3.md), incluidas las limitaciones de autointersecciones, proyección triplanar, PBR, versionado avanzado, colocación intermitente y compatibilidad y optimización para Dreamcast.

CON-4 y animaciones no se inician con este cierre.
