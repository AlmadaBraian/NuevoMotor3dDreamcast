# Enlace Nocturno — Decisiones funcionales de la ampliación del sistema de cámaras

**Fecha de consolidación:** 28/12/2026  
**Proyecto:** Enlace Nocturno  
**Repositorio de referencia:** AlmadaBraian/NuevoMotor3dDreamcast  
**Rama de desarrollo:** Interfaz_grafica  
**Estado:** diseño funcional C01–C21 aprobado por el autor; incorporación formal al repositorio e implementación incremental pendientes de confirmación.

## 1. Naturaleza del documento y alcance

Este documento reúne las decisiones aprobadas explícitamente por el autor durante la conversación de diseño de la ampliación del sistema de cámaras. Es una referencia de entrada para la consolidación documental por Codex, no una afirmación de que las funcionalidades ya estén implementadas.

Las tablas de reglas numeradas de C02 a C21 se transcriben de las propuestas aprobadas en la conversación, manteniendo sus identificadores y formulación. C01 se aprobó mediante la elección expresa de la alternativa D; en la propuesta original no se definió una tabla C01.xx. Se conserva esa decisión en su forma original, sin inventar subidentificadores. Las notas de alcance, ejemplos y pendientes que acompañan las tablas recogen el contexto explicativo de las propuestas; no constituyen nuevas reglas numeradas.

La numeración C01–C21 es local a la ampliación de cámaras y no reemplaza los identificadores C01–C06 de la etapa geométrica 7D.3c. La identificación definitiva en el registro general de decisiones técnicas deberá seguir las convenciones del repositorio, sin reutilizar ni sobrescribir contratos anteriores.

No quedan aprobados por este documento algoritmos, formatos de serialización, dependencias, técnicas de renderizado, mecanismos de optimización ni compatibilidad efectiva con Dreamcast que no hayan sido seleccionados expresamente. Los ejemplos de valores, interfaces y configuraciones son ilustrativos, no requisitos de implementación rígidos.

### Antecedentes y límites

- D-24: cámaras de juego, cambios de posición, orientación y campo de visión, seguimiento, alternancia, transiciones y control mediante scripts.
- D-25 y D-26: secuencias cinematográficas y omisión sin perder consecuencias lógicas ni duplicarlas.
- IN-09: referencias de movimiento respecto del escenario, cámara o personaje y tratamiento de cambios de orientación.
- P-103 y P-137: conservar los pendientes técnicos de cámaras, activación, prioridades, controles e interpretación direccional.
- Modelo de escena: distinguir cámaras de edición y cámaras de ejecución; Camera, CameraTarget y CameraController son conceptos existentes, no una selección definitiva de arquitectura.
- Los mecanismos comunes de identidad, catálogo, recursos, diagnósticos, persistencia, eventos y entrada deben reutilizarse según corresponda.
- El Playtest (Ejecutar juego / F5) conserva su aislamiento respecto de la autoría y las partidas reales.
- La implementación inicial de cámara fija, seguimiento y orbital fue validada por el autor mediante 18/18 comprobaciones manuales. El autor informó que las correcciones de contraste de los tres sectores identificados también se realizaron. La verificación automatizada completa y el estado final de publicación deben confirmarse en el repositorio, sin deducirlos de esta conversación.

## 2. Decisiones funcionales aprobadas

### C01 — Cámaras como entidades del escenario

**Aprobación:** alternativa D, «Combinar entidades de cámara con configuraciones y plantillas reutilizables».

Alternativas originales:
- A: Mantener únicamente configuraciones globales por modo de juego.
- B: Crear cámaras como entidades independientes dentro de cada escena.
- C: Utilizar exclusivamente recursos de cámara externos al escenario.
- D (aprobada): Combinar entidades de cámara con configuraciones y plantillas reutilizables.

Formulación explicativa original de la alternativa recomendada y aprobada:

> Cada cámara tendría identidad propia, transformación y configuración. Podría colocarse manualmente, seguir una entidad o utilizar una plantilla reutilizable.
>
> Esto permitiría que un mismo escenario combine cámaras fijas, orbitales, de seguimiento y cinematográficas, sin limitar al diseñador a una sola cámara por modalidad de juego.
>
> Además, resulta coherente con el modelo de escena existente, que ya contempla conceptualmente Camera, CameraTarget y CameraController.

La propuesta general contemplaba crear múltiples cámaras, colocarlas visualmente, asignarles nombres, seleccionarlas y previsualizar sus encuadres. C16 desarrolla la reutilización y C18 la edición visual. No se asignan retroactivamente códigos C01.xx, porque la decisión se aprobó como alternativa D y no mediante reglas numeradas.

### C02 — Zonas de activación de cámaras

**Aprobación:** las doce reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C02.01 | Las zonas tienen identidad propia y pertenecen al escenario. |
| C02.02 | Pueden crearse y editarse visualmente. |
| C02.03 | Admiten formas rectangulares, circulares, poligonales y volúmenes 3D. |
| C02.04 | Pueden vincularse a cámaras existentes. |
| C02.05 | Una misma cámara puede utilizarse en varias zonas. |
| C02.06 | Las zonas distinguen alturas y superficies de apoyo. |
| C02.07 | Pueden habilitarse y deshabilitarse dinámicamente. |
| C02.08 | Admiten condiciones de activación configurables. |
| C02.09 | Pueden superponerse sin considerarse automáticamente inválidas. |
| C02.10 | Son independientes de las restricciones de movimiento y de la cuadrícula táctica. |
| C02.11 | Permiten configurar el comportamiento al abandonar una zona. |
| C02.12 | Pueden visualizarse u ocultarse durante la edición y depuración. |

**Contexto de la propuesta:** las condiciones consideradas incluyen entrada, permanencia, salida, dirección de ingreso, modo de juego, condiciones lógicas y activación explícita mediante un evento. Las zonas volumétricas y la diferenciación de apoyo impiden confundir pisos superpuestos. Los conflictos de zonas se resuelven en C09 y los cambios visuales en C10.

### C03 — Tipos de proyección de cámara

**Aprobación:** las diez reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C03.01 | Se admiten proyecciones en perspectiva y ortográfica. |
| C03.02 | La proyección es independiente de la modalidad de cámara. |
| C03.03 | Cada cámara puede configurar su propia proyección. |
| C03.04 | Cada proyección dispone de sus parámetros específicos. |
| C03.05 | Se ofrecen encuadres predefinidos y personalizables. |
| C03.06 | El zoom se adapta al tipo de proyección. |
| C03.07 | La proyección puede cambiar durante la ejecución mediante eventos. |
| C03.08 | El editor permite previsualizar ambas proyecciones. |
| C03.09 | El cambio de proyección no modifica las posiciones, dimensiones ni reglas de movimiento del escenario. |
| C03.10 | La compatibilidad con las plataformas de destino se verifica durante la exportación. |

**Contexto:** perspectiva y ortográfica pueden combinarse con cámaras fijas, de seguimiento, orbitales, cinematográficas y sobre recorridos. Campo de visión para perspectiva; tamaño del área visible para ortográfica; distancia, altura, orientación, inclinación y planos de recorte próximo y lejano para ambas. El zoom ortográfico modifica el área visible. Cenital, isométrico, lateral y tercera persona son encuadres iniciales editables, no modalidades rígidas. El encuadre isométrico puede obtenerse mediante orientación de una proyección ortográfica. Las transiciones corresponden a C10. No se da por garantizada la compatibilidad ni el rendimiento en Dreamcast.

### C04 — Colisiones de cámara

**Aprobación:** las catorce reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C04.01 | Las colisiones pueden habilitarse o deshabilitarse por cámara. |
| C04.02 | Las restricciones de cámara son independientes de las restricciones del personaje. |
| C04.03 | Los elementos pueden bloquear selectivamente el desplazamiento de cámaras. |
| C04.04 | Se admiten distintas estrategias de resolución configurables. |
| C04.05 | Se comprueba el volumen de protección de la cámara, no únicamente su posición central. |
| C04.06 | Se consideran los obstáculos durante todo el recorrido de la cámara, no solamente en su destino. |
| C04.07 | Se distingue entre la posición deseada y la posición efectiva de la cámara. |
| C04.08 | La cámara puede recuperar progresivamente su posición deseada cuando desaparece el obstáculo. |
| C04.09 | Se define un comportamiento alternativo cuando no existe una posición válida. |
| C04.10 | Las colisiones de cámara no modifican la posición ni el movimiento del personaje. |
| C04.11 | El sistema contempla escenarios multinivel, techos, rampas y obstáculos verticales. |
| C04.12 | El editor permite visualizar y diagnosticar las restricciones de cámara. |
| C04.13 | El sistema no requiere un motor de físicas dinámicas. |
| C04.14 | La resolución de colisiones es independiente de la gestión visual de oclusiones. |

**Contexto:** las estrategias propuestas son acercamiento al objetivo, reubicación, ignorar obstáculos explícitamente autorizados y mantener la última posición válida; el diseñador puede elegir una estrategia o una secuencia de alternativas. Parámetros considerados: radio protector, margen de separación, distancia mínima, velocidad de recuperación, categorías de obstáculos y comportamiento alternativo. Una pared, barandilla, techo, restricción invisible o decoración pueden tener políticas diferentes de bloqueo de cámara y personaje. Los algoritmos concretos y el rendimiento en Dreamcast quedan pendientes.

### C05 — Gestión de oclusiones

**Aprobación:** las quince reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C05.01 | La gestión de oclusiones puede habilitarse o deshabilitarse por cámara. |
| C05.02 | Se admiten diferentes estrategias de tratamiento visual. |
| C05.03 | El tratamiento puede configurarse por entidad, grupo o categoría. |
| C05.04 | Se pueden excluir elementos del tratamiento automático. |
| C05.05 | Se pueden definir los personajes y objetivos cuya visibilidad debe favorecerse. |
| C05.06 | La transparencia y sus transiciones son configurables. |
| C05.07 | Los elementos recuperan su apariencia original cuando dejan de producir una oclusión. |
| C05.08 | Se admiten grupos de visibilidad asociados a pisos, habitaciones y regiones. |
| C05.09 | La ocultación visual no modifica la geometría utilizada para movimiento, colisiones o navegación. |
| C05.10 | Las modificaciones visuales durante la ejecución no alteran los materiales originales del catálogo. |
| C05.11 | La gestión de oclusiones puede diferenciarse entre exploración y combate táctico. |
| C05.12 | Se pueden activar o desactivar tratamientos mediante eventos. |
| C05.13 | El editor permite previsualizar y diagnosticar los tratamientos aplicados. |
| C05.14 | La visibilidad gráfica no implica automáticamente revelar enemigos, objetos secretos o información desconocida. |
| C05.15 | Se contemplan alternativas compatibles con las capacidades de cada plataforma de destino. |

**Contexto:** las estrategias consideradas son sin tratamiento, transparencia parcial o total, ocultación de elementos, silueta del personaje y recorte localizado. El tratamiento puede ser diferente por pared, techo, columna, piso, puerta secreta u otro elemento. Ocultar una plataforma superior no elimina sus casillas, conexiones ni restricciones. La ocultación de objetos completos, transparencia y grupos de visibilidad son candidatos de estudio para Dreamcast; recortes y contornos requieren evaluación particular. No se admiten sustituciones silenciosas de funcionalidades no verificadas por plataforma.

### C06 — Límites espaciales de cámara

**Aprobación:** las catorce reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C06.01 | Cada cámara puede definir sus propios límites espaciales. |
| C06.02 | Los límites de posición, altura, rotación, inclinación, distancia y zoom son configurables independientemente. |
| C06.03 | Se admiten regiones de restricción tridimensionales. |
| C06.04 | Los límites pueden utilizar referencias espaciales fijas o dinámicas. |
| C06.05 | Cada restricción puede habilitarse o deshabilitarse independientemente. |
| C06.06 | Los límites pueden modificarse mediante eventos durante la ejecución. |
| C06.07 | Las restricciones se aplican tanto a controles manuales como a movimientos automáticos, salvo excepciones explícitas. |
| C06.08 | Los límites son independientes de las colisiones de cámara y de las restricciones del personaje. |
| C06.09 | Se pueden combinar varias restricciones simultáneamente. |
| C06.10 | Se contemplan límites diferentes para exploración y combate táctico. |
| C06.11 | El editor permite representar visualmente los límites configurados. |
| C06.12 | Las configuraciones contradictorias o imposibles generan diagnósticos. |
| C06.13 | Se define un comportamiento alternativo cuando no existe una posición que satisfaga las restricciones aplicables. |
| C06.14 | Las restricciones no modifican el movimiento ni la posición del personaje. |

**Contexto:** rango angular desde orientación fija hasta 360 grados libres, restricciones horizontales y verticales y límites de acercamiento, alejamiento y posición. Las referencias pueden ser el escenario, el personaje seguido, otra entidad o la orientación original de cámara. La prioridad entre restricciones incompatibles y las estrategias concretas siguen pendientes.

### C07 — Cámaras sobre recorridos

**Aprobación:** las quince reglas propuestas, sin modificaciones, incluida la posibilidad de reutilizar los recorridos en otros sistemas.

| ID | Regla |
|---|---|
| C07.01 | Los recorridos tienen identidad propia e independiente de las cámaras. |
| C07.02 | Pueden crearse y editarse visualmente mediante puntos de control tridimensionales. |
| C07.03 | Se admiten recorridos lineales, segmentados, curvos, abiertos y cerrados. |
| C07.04 | Varias cámaras pueden utilizar un mismo recorrido. |
| C07.05 | Se admite desplazamiento automático, manual, vinculado a entidades y controlado mediante eventos. |
| C07.06 | La posición y la orientación de la cámara se configuran independientemente. |
| C07.07 | Se pueden definir velocidades, duraciones y curvas de desplazamiento. |
| C07.08 | Se admiten pausas, repeticiones e inversiones de sentido. |
| C07.09 | Los puntos del recorrido pueden asociarse a eventos. |
| C07.10 | Los parámetros ópticos pueden variar durante el recorrido. |
| C07.11 | Los recorridos respetan las restricciones y colisiones de cámara habilitadas, salvo excepciones explícitas. |
| C07.12 | Se define un comportamiento ante recorridos bloqueados, inválidos o interrumpidos. |
| C07.13 | El editor permite previsualizar los recorridos sin ejecutar el juego completo. |
| C07.14 | El desplazamiento sobre un recorrido no modifica automáticamente la posición del personaje. |
| C07.15 | El diseño permite reutilizar recorridos desde otros sistemas, sin imponerles las reglas de las cámaras. |

**Contexto:** los desplazamientos pueden seguir automáticamente una velocidad o duración, vincularse al movimiento de una entidad, responder a eventos o controles manuales autorizados de C21. La orientación puede seguir al personaje, otra entidad, un punto, la dirección del recorrido, una orientación fija o valores específicos en sus puntos. Se contemplan aceleración y desaceleración. Como posibles reutilizaciones futuras: patrullas, plataformas móviles, ascensores, objetos animados y secuencias. No se autoriza con esto su implementación ni que los personajes ignoren sus propias restricciones. Interpolación, almacenamiento y optimizaciones de Dreamcast quedan pendientes.

### C08 — Cámaras contextuales

**Aprobación:** las dieciséis reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C08.01 | Las cámaras pueden activarse según el contexto del juego. |
| C08.02 | Se admiten cámaras contextuales para diálogos, habilidades, interacciones, movimientos y eventos. |
| C08.03 | Su utilización es opcional y configurable. |
| C08.04 | Una misma acción puede utilizar varias cámaras consecutivamente. |
| C08.05 | Se admiten plantillas reutilizables de cámaras contextuales. |
| C08.06 | Las plantillas pueden recibir referencias dinámicas a entidades y posiciones. |
| C08.07 | Las condiciones de inicio y finalización son configurables. |
| C08.08 | Se puede configurar qué cámara recuperar al finalizar. |
| C08.09 | Los controles del jugador pueden mantenerse, restringirse o deshabilitarse temporalmente. |
| C08.10 | Se puede configurar si una secuencia es omitible por el jugador. |
| C08.11 | Se define el comportamiento ante cancelaciones, interrupciones o desaparición de objetivos. |
| C08.12 | Las cámaras contextuales pueden utilizar recorridos, proyecciones y tratamientos visuales previamente definidos. |
| C08.13 | La presentación mediante cámaras no modifica por sí misma las reglas de resolución del juego. |
| C08.14 | Omitir una presentación visual no elimina los efectos lógicos correspondientes. |
| C08.15 | El editor permite configurar y previsualizar las cámaras contextuales. |
| C08.16 | Los conflictos entre cámaras contextuales se resuelven mediante el sistema común de prioridades. |

**Contexto:** las referencias dinámicas pueden incluir usuario de habilidad, objetivo principal, objetivos afectados, interlocutor, objeto interactuado, punto de interés y personaje controlado. Las condiciones de inicio y final incluyen diálogos, acciones, animaciones, eventos, interacciones, activaciones explícitas y tiempo. Al terminar se contempla recuperar la cámara y estado anterior, reevaluar el contexto vigente, activar otra cámara específica o mantener la cámara contextual. Una secuencia opcional de habilidad puede mostrar atacante, objetivo e impacto y regresar a la vista táctica sin modificar su resolución lógica. La interrupción de la presentación no implica introducir interrupciones en habilidades tácticas que los contratos de combate no permiten. Las prioridades corresponden a C09, las transiciones a C10, y la sincronización con animaciones y eventos se resolverá con esos sistemas.

### C09 — Prioridades y resolución de conflictos entre cámaras

**Aprobación:** las diecisiete reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C09.01 | Existe un controlador común para resolver las solicitudes de activación de cámaras. |
| C09.02 | Las prioridades son configurables. |
| C09.03 | La prioridad puede depender de la cámara, la solicitud y el contexto. |
| C09.04 | Solo participan solicitudes habilitadas, válidas y cuyas condiciones se cumplen. |
| C09.05 | Se admiten solicitudes simultáneas procedentes de diferentes sistemas. |
| C09.06 | Los empates se resuelven mediante criterios configurables y deterministas. |
| C09.07 | Una solicitud temporal no elimina automáticamente las solicitudes anteriores. |
| C09.08 | Al finalizar una activación temporal se reevalúa el contexto vigente, respetando la política de recuperación configurada. |
| C09.09 | Se admiten bloqueos temporales con condiciones explícitas de liberación. |
| C09.10 | Los eventos autorizados pueden realizar activaciones forzadas. |
| C09.11 | Se contempla una cámara de respaldo configurable. |
| C09.12 | Se admiten mecanismos para evitar cambios repetitivos e involuntarios. |
| C09.13 | Las prioridades y condiciones pueden modificarse durante la ejecución. |
| C09.14 | Las solicitudes inválidas o incompatibles generan diagnósticos. |
| C09.15 | El editor permite inspeccionar la cámara activa, las solicitudes candidatas y los motivos de selección o descarte. |
| C09.16 | La selección de cámara es independiente de las transiciones visuales entre cámaras. |
| C09.17 | Los valores predeterminados son personalizables y no imponen una jerarquía fija entre sistemas de juego. |

**Contexto:** criterios de empate: mantener cámara actual, activación más reciente o antigua, orden explícito y proximidad cuando haya referencias espaciales válidas y comparables. La recomendación predeterminada fue conservar la cámara actual cuando siga siendo candidata válida y usar un orden estable y determinista en caso contrario. Las prioridades numéricas mostradas eran ejemplos, no jerarquía fija. Los bloqueos requieren liberación explícita; las solicitudes autorizadas pueden forzar cambios de acuerdo con las reglas vigentes. Prevención de oscilaciones mediante márgenes de activación/desactivación, tiempo mínimo de permanencia, intervalo mínimo entre cambios o conservación de cámara actual; son mecanismos configurables y pueden admitir excepciones autorizadas. Quedan pendientes la estructura interna, la representación de solicitudes y la resolución técnica de bloqueos incompatibles.

### C10 — Transiciones entre cámaras

**Aprobación:** las dieciocho reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C10.01 | La selección de cámara es independiente de la transición visual. |
| C10.02 | Se admiten cortes directos, interpolaciones espaciales, fundidos y transiciones ópticas. |
| C10.03 | Se pueden combinar estrategias de transición compatibles. |
| C10.04 | La duración y las curvas de interpolación son configurables. |
| C10.05 | Se admiten curvas predefinidas y personalizadas. |
| C10.06 | Las transiciones pueden configurarse por proyecto, cámara y combinación de origen y destino. |
| C10.07 | Las transiciones pueden ser diferentes según el sentido del cambio. |
| C10.08 | Se define el comportamiento ante nuevas solicitudes durante una transición. |
| C10.09 | Una transición interrumpida puede continuar desde el encuadre efectivo actual. |
| C10.10 | Los controles del personaje y de la cámara pueden configurarse independientemente durante la transición. |
| C10.11 | Se contempla conservar o recalcular la dirección del movimiento del personaje. |
| C10.12 | Las transiciones espaciales respetan las colisiones y restricciones habilitadas. |
| C10.13 | Se admiten estrategias alternativas cuando una transición no puede completarse. |
| C10.14 | Se contemplan cambios entre diferentes tipos de proyección. |
| C10.15 | Los eventos pueden solicitar transiciones con configuraciones particulares. |
| C10.16 | El editor permite previsualizar y diagnosticar las transiciones. |
| C10.17 | La transición visual no altera por sí misma las reglas lógicas del juego. |
| C10.18 | La compatibilidad de cada estrategia se verifica según la plataforma de destino. |

**Contexto:** se contemplan fundidos cruzados y combinaciones sujetas a capacidad gráfica. Curvas lineales, de aceleración, desaceleración, suaves y personalizadas. Una tercera solicitud durante una transición puede interrumpirla y continuar desde el encuadre efectivo, finalizar la anterior primero, cambiar directamente o descartarse cuando lo permitan prioridades y bloqueos. Se recomendó continuar desde el encuadre efectivo al autorizar una interrupción. Durante la transición, los controles de personaje y cámara, la conservación/reinterpretación de dirección y sus restricciones son independientes. Si no existe recorrido válido puede utilizarse una alternativa configurada, por ejemplo fundido o corte a una posición válida. No se presupone que interpolar directamente parámetros de perspectiva y ortográfica sea correcto. Algoritmos, precedencia entre configuraciones y coste de fundidos cruzados en Dreamcast pendientes.

### C11 — Suavizado y comportamiento del seguimiento

**Aprobación:** las diecisiete reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C11.01 | Se admite seguimiento inmediato y suavizado. |
| C11.02 | El suavizado de posición y rotación es configurable independientemente. |
| C11.03 | Los distintos ejes pueden tener comportamientos independientes. |
| C11.04 | Se pueden bloquear componentes específicos del seguimiento. |
| C11.05 | La velocidad, aceleración y desaceleración son configurables. |
| C11.06 | El retraso temporal es independiente del suavizado. |
| C11.07 | Se admite anticipación configurable del movimiento. |
| C11.08 | La anticipación puede utilizar velocidad, orientación o dirección de desplazamiento. |
| C11.09 | Se configura el comportamiento al detenerse o cambiar de dirección el objetivo. |
| C11.10 | Se pueden establecer límites máximos de separación respecto de la posición deseada. |
| C11.11 | Se define el comportamiento ante desplazamientos instantáneos del objetivo, como teletransportaciones. |
| C11.12 | El seguimiento contempla desplazamientos verticales y escenarios multinivel. |
| C11.13 | El seguimiento respeta las colisiones y límites de cámara habilitados. |
| C11.14 | El comportamiento temporal no debe depender arbitrariamente de la frecuencia de cuadros. |
| C11.15 | Los parámetros pueden modificarse mediante eventos durante la ejecución. |
| C11.16 | El editor permite previsualizar y diagnosticar el comportamiento del seguimiento. |
| C11.17 | El seguimiento no modifica por sí mismo la posición, velocidad ni orientación del personaje. |

**Contexto:** se puede suavizar X/Z y seguir inmediatamente Y al recorrer rampas, o configurar el caso inverso. La rotación horizontal, inclinación y distancia pueden tener comportamientos propios. La anticipación puede conservarse temporalmente al detenerse o retornar de forma progresiva. El retraso explícito no equivale a responder inmediatamente con suavizado. Los algoritmos de suavizado, integración temporal y anticipación quedan pendientes; las zonas muertas pertenecen a C12.

### C12 — Zonas muertas de seguimiento

**Aprobación:** las diecisiete reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C12.01 | Las zonas muertas pueden habilitarse o deshabilitarse por cámara. |
| C12.02 | Se admiten zonas rectangulares, circulares, elípticas y asimétricas. |
| C12.03 | Sus dimensiones y posición son configurables. |
| C12.04 | Se admiten dimensiones relativas al encuadre y expresadas en unidades del escenario. |
| C12.05 | Los márgenes pueden configurarse independientemente por dirección. |
| C12.06 | Se admiten zonas suaves y rígidas complementarias. |
| C12.07 | Las regiones de seguimiento pueden habilitarse independientemente, respetando su coherencia geométrica. |
| C12.08 | Se admiten diferentes estrategias de corrección. |
| C12.09 | Las correcciones pueden utilizar el suavizado definido en C11. |
| C12.10 | La referencia del objetivo utilizada para evaluar las zonas es configurable. |
| C12.11 | Se contemplan desplazamientos horizontales y verticales. |
| C12.12 | Las zonas pueden modificarse dinámicamente mediante eventos. |
| C12.13 | Las correcciones respetan las colisiones y restricciones espaciales habilitadas. |
| C12.14 | Se define un comportamiento alternativo cuando no es posible recuperar el encuadre deseado. |
| C12.15 | Las zonas muertas no impiden por sí mismas los controles manuales ni los cambios de cámara autorizados. |
| C12.16 | El editor permite visualizar y previsualizar las regiones de seguimiento. |
| C12.17 | Las zonas muertas no modifican las posiciones ni las reglas de movimiento del personaje. |

**Contexto:** zona muerta no solicita seguimiento; zona suave solicita corrección progresiva; zona rígida solicita corrección prioritaria sin ignorar automáticamente las colisiones y límites. Estrategias consideradas: corrección mínima, centrado completo, parcial o anticipado. Las dimensiones relativas a pantalla evitan depender de una resolución concreta; también se contemplan medidas espaciales. Quedan pendientes la representación matemática, algoritmos y tratamiento exacto ante cambios de proyección.

### C13 — Enfoque simultáneo sobre múltiples objetivos

**Aprobación:** las dieciocho reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C13.01 | Una cámara puede seguir o enfocar simultáneamente múltiples objetivos. |
| C13.02 | Los objetivos pueden ser entidades, puntos espaciales o grupos dinámicos. |
| C13.03 | Cada objetivo puede definir un peso de influencia sobre el encuadre. |
| C13.04 | La prioridad de visibilidad es independiente del peso de enfoque. |
| C13.05 | Se pueden distinguir objetivos obligatorios y secundarios. |
| C13.06 | La cámara puede ajustar automáticamente posición, orientación y zoom. |
| C13.07 | Los márgenes del encuadre son configurables. |
| C13.08 | Se pueden considerar las dimensiones y volúmenes de los objetivos, no únicamente sus centros. |
| C13.09 | La composición del grupo puede modificarse dinámicamente. |
| C13.10 | Los cambios del encuadre pueden suavizarse mediante las reglas de C11. |
| C13.11 | Se contemplan objetivos ubicados a diferentes alturas y niveles. |
| C13.12 | El encuadre respeta los límites espaciales y las colisiones habilitadas. |
| C13.13 | Se define una estrategia alternativa cuando no es posible encuadrar todos los objetivos. |
| C13.14 | La inclusión de un objetivo en el encuadre es independiente de su visibilidad efectiva y de las oclusiones. |
| C13.15 | El sistema contempla la incorporación, eliminación o desaparición de objetivos. |
| C13.16 | El editor permite previsualizar los grupos, pesos, prioridades y encuadres resultantes. |
| C13.17 | El seguimiento múltiple no modifica las posiciones ni las reglas de movimiento de las entidades. |
| C13.18 | El sistema no revela automáticamente personajes o información que deban permanecer ocultos según las reglas del juego. |

**Contexto:** el peso influye en el punto de enfoque; la prioridad determina a quién favorecer si no se puede encuadrar a todos. Un objetivo obligatorio puede tener poco peso. Los grupos pueden contener entidades seleccionadas, grupo del jugador, participantes de combate o diálogo, objetivos de habilidades, puntos espaciales y grupos condicionales. Ante imposibilidad de encuadrar a todos: alejar, reducir zoom dentro de límites, favorecer obligatorios o prioritarios, excluir secundarios únicamente del cálculo, cambiar de cámara o mantener el último encuadre utilizable. Excluir del cálculo no elimina ni oculta una entidad. La pantalla dividida no forma parte de esta propuesta. Algoritmos 3D y rendimiento por destino pendientes.

### C14 — Sacudidas y efectos de cámara

**Aprobación:** las diecinueve reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C14.01 | Se admiten efectos temporales de cámara. |
| C14.02 | Se contemplan sacudidas, balanceos, impulsos direccionales y pulsaciones ópticas. |
| C14.03 | Los efectos pueden combinar desplazamientos, rotaciones y parámetros ópticos. |
| C14.04 | La intensidad, frecuencia y duración son configurables. |
| C14.05 | Se admiten curvas de intensidad y recuperación personalizables. |
| C14.06 | Los efectos pueden definirse como recursos reutilizables. |
| C14.07 | Pueden activarse mediante habilidades, animaciones, interacciones y eventos. |
| C14.08 | Se admiten efectos temporales y continuos. |
| C14.09 | Se pueden configurar políticas de combinación y prioridad. |
| C14.10 | Se contemplan límites individuales y globales de intensidad. |
| C14.11 | Los efectos pueden detenerse, cancelarse o modificarse durante la ejecución. |
| C14.12 | Su finalización no produce desplazamientos residuales en la cámara base. |
| C14.13 | Los efectos respetan las restricciones espaciales y colisiones habilitadas que les resulten aplicables. |
| C14.14 | Los efectos puramente visuales no alteran por defecto la referencia de los controles de movimiento. |
| C14.15 | Se configura su conservación, cancelación o transferencia durante los cambios de cámara. |
| C14.16 | Se contemplan preferencias de accesibilidad y reducción de intensidad. |
| C14.17 | El editor permite crear, combinar y previsualizar efectos. |
| C14.18 | Los efectos visuales son independientes de la resolución lógica del juego. |
| C14.19 | La compatibilidad y el rendimiento se verifican por plataforma de destino. |

**Contexto:** los efectos son reutilizables para impactos, ambiente, impulsos y tensión narrativa; los valores de ejemplo no son obligatorios. Las políticas propuestas incluyen acumulación, intensidad máxima según métrica, prioridad, sustitución, exclusividad y cola. Se distingue cámara base, seguimiento/controles, efectos temporales y encuadre efectivo. Al terminar un efecto no quedan desplazamientos acumulados residuales. Las preferencias de accesibilidad pueden reducir intensidad y permitir desactivar efectos de rotación u ópticos conforme a la configuración autorizada, sin cambiar dificultad, daño ni resolución lógica. La generación de ruido, algoritmos de sacudida, composición y optimización para Dreamcast quedan pendientes.

### C15 — Permisos de control de cámara por parte del jugador

**Aprobación:** las diecinueve reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C15.01 | Los permisos de control son independientes de las asignaciones físicas de C21. |
| C15.02 | Cada cámara puede definir sus propias acciones permitidas. |
| C15.03 | Los permisos pueden variar según el modo de juego. |
| C15.04 | Las acciones pueden habilitarse o deshabilitarse individualmente. |
| C15.05 | Se admite desplazamiento de cámara independiente del personaje. |
| C15.06 | Se admite una acción configurable para centrar nuevamente la cámara. |
| C15.07 | Se contemplan diferentes estrategias de recuperación del seguimiento automático. |
| C15.08 | La recuperación puede conservar determinados ajustes manuales. |
| C15.09 | Se admite desplazamiento mediante el cursor en los bordes de pantalla cuando corresponda. |
| C15.10 | Los eventos pueden aplicar restricciones temporales de control. |
| C15.11 | Las restricciones temporales no sobrescriben permanentemente la configuración original. |
| C15.12 | La finalización de una restricción no elimina otras restricciones vigentes. |
| C15.13 | El control manual respeta los límites y colisiones habilitados. |
| C15.14 | Los permisos de cámara son independientes de los permisos de movimiento del personaje. |
| C15.15 | El diseñador determina qué opciones puede personalizar el jugador. |
| C15.16 | Las preferencias del jugador no pueden exceder los permisos autorizados. |
| C15.17 | El desplazamiento de cámara no concede automáticamente acceso a información oculta. |
| C15.18 | El editor permite configurar, previsualizar y diagnosticar los permisos efectivos. |
| C15.19 | El sistema reutiliza las acciones y asignaciones definidas en C21. |

**Contexto:** acciones consideradas: rotación horizontal, inclinación vertical, acercar/alejar, desplazamiento horizontal y vertical, cambiar objetivo, recentrar, cambiar cámara, modificar proyección y avanzar por un recorrido. El desplazamiento independiente permite inspeccionar casillas y seleccionar objetivos tácticos sin mover al personaje; puede controlarse por teclado, ratón, mando o cursor en bordes si está autorizado. Recuperación de seguimiento inmediata, temporizada, por movimiento del personaje, manual, por evento o conservación del ajuste; puede ser gradual y conservar propiedades como zoom. El diseñador define permisos y opciones personalizables, el contexto aplica restricciones temporales y el jugador personaliza únicamente lo autorizado. La resolución técnica de restricciones simultáneas y el almacenamiento de preferencias quedan pendientes.

### C16 — Plantillas reutilizables de cámaras

**Aprobación:** las veintiuna reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C16.01 | Las plantillas de cámara son recursos reutilizables con identidad propia. |
| C16.02 | Una plantilla es independiente de las instancias de cámara. |
| C16.03 | Varias instancias pueden utilizar una misma plantilla. |
| C16.04 | Las instancias conservan sus identidades y transformaciones individuales. |
| C16.05 | Se admite herencia de propiedades y personalización individual. |
| C16.06 | El inspector distingue propiedades heredadas y personalizadas. |
| C16.07 | Se pueden restaurar individualmente los valores heredados. |
| C16.08 | Se admite historial de versiones de las plantillas. |
| C16.09 | Se puede identificar qué versión utiliza cada instancia. |
| C16.10 | Se admiten actualizaciones globales y selectivas. |
| C16.11 | Las actualizaciones preservan las personalizaciones compatibles. |
| C16.12 | Las incompatibilidades se diagnostican antes de aplicar una actualización. |
| C16.13 | Una instancia puede desvincularse y conservar una configuración independiente. |
| C16.14 | Se pueden crear plantillas a partir de cámaras existentes. |
| C16.15 | Las plantillas pueden declarar parámetros y referencias dinámicas. |
| C16.16 | Las plantillas pueden referenciar otros recursos reutilizables. |
| C16.17 | Se integran con la biblioteca y el catálogo común de recursos. |
| C16.18 | Se admite su reutilización entre escenas y proyectos. |
| C16.19 | Las plantillas iniciales pueden modificarse y duplicarse. |
| C16.20 | La eliminación o modificación de una plantilla no debe dejar referencias inválidas silenciosamente. |
| C16.21 | El editor permite consultar las instancias y dependencias de cada plantilla. |

**Contexto:** la biblioteca puede incluir plantillas iniciales editables (tercera persona, cenital, isométrica, lateral, táctica, diálogo). Una plantilla reutiliza configuraciones aprobadas y las referencias específicas de una escena pueden resolverse con parámetros. Se contemplan actualizar todas o algunas instancias, conservar versiones anteriores, restaurar una propiedad, desvincular, crear plantilla desde cámara y recuperar versiones históricas. Los parámetros pueden referenciar entidades, posiciones, valores y recursos de transición. El catálogo común conserva identidades y dependencias al compartir recursos entre proyectos. Formato, granularidad de herencia y migración pendientes; no se propone herencia múltiple entre plantillas.

### C17 — Persistencia del sistema de cámaras

**Aprobación:** las veintiuna reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C17.01 | Se distingue la persistencia de proyecto, catálogo, escena, partida y preferencias. |
| C17.02 | Las cámaras y sus recursos conservan identidades estables. |
| C17.03 | Las instancias conservan referencias, transformaciones y personalizaciones. |
| C17.04 | Las referencias a plantillas conservan la información de versión correspondiente. |
| C17.05 | El estado de ejecución es independiente de la configuración original. |
| C17.06 | La persistencia del estado de cámara durante una partida es configurable. |
| C17.07 | Se admite recuperación predeterminada, contextual, completa compatible y selectiva. |
| C17.08 | Se pueden recuperar ajustes manuales de orientación, zoom y desplazamiento. |
| C17.09 | Se contempla recuperar el progreso de recorridos y transiciones. |
| C17.10 | La persistencia de efectos y restricciones temporales es configurable. |
| C17.11 | Las solicitudes de cámara recuperadas deben revalidarse. |
| C17.12 | Se admiten políticas de conservación y recuperación entre escenas. |
| C17.13 | Las referencias recuperadas deben comprobarse antes de utilizarse. |
| C17.14 | Se contemplan estrategias alternativas ante referencias inválidas o estados incompatibles. |
| C17.15 | Las preferencias del jugador se almacenan independientemente de los recursos originales. |
| C17.16 | Las preferencias del editor son independientes de las cámaras del juego. |
| C17.17 | El Playtest conserva su aislamiento y no modifica partidas reales ni recursos originales. |
| C17.18 | La persistencia reutiliza los mecanismos comunes del proyecto. |
| C17.19 | Se contemplan compatibilidad de versiones y migraciones verificables. |
| C17.20 | Los problemas de guardado y recuperación generan diagnósticos. |
| C17.21 | El editor permite configurar las políticas de persistencia de cámara. |

**Contexto:** niveles diferenciados: proyecto (predeterminados, prioridades, controles, políticas, referencias); catálogo (plantillas, versiones, recorridos, efectos, transiciones); escena (instancias, transformaciones, zonas, referencias y personalizaciones); partida (estado de ejecución configurable); preferencias del jugador (asignaciones, sensibilidad, inversión y accesibilidad autorizadas); editor (viewport, guías y preferencias de trabajo). Pueden persistirse, según política, cámara activa, objetivos, orientación, zoom, desplazamiento, recorridos, transiciones, efectos, restricciones, solicitudes recuperables y modificaciones por eventos. Se contemplan recuperar predeterminados, reevaluar el contexto, recuperar estado compatible completo o selección de propiedades. Entre escenas: reiniciar, conservar ajustes compatibles, restaurar estado anterior, reevaluar o configuración explícita por evento. No trasladar referencias sin verificar. Una modificación en Playtest es aislada, no una edición persistente. Serialización, tamaño de datos VMU y recuperación exacta de transiciones interrumpidas quedan pendientes; no crear un sistema de partidas exclusivo de cámaras.

### C18 — Edición visual y previsualización de cámaras

**Aprobación:** las veinticuatro reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C18.01 | Las cámaras se representan visualmente dentro del viewport. |
| C18.02 | Se pueden crear, seleccionar, trasladar, rotar y duplicar visualmente. |
| C18.03 | Se integran con la jerarquía, el inspector y la biblioteca existentes. |
| C18.04 | Se admite asignar objetivos mediante selección visual. |
| C18.05 | Se pueden visualizar los campos de visión y volúmenes de proyección. |
| C18.06 | Se puede alinear una cámara con la vista actual del editor. |
| C18.07 | Se puede observar el escenario desde una cámara seleccionada. |
| C18.08 | Se admite previsualización simultánea con la vista de edición. |
| C18.09 | Se admite comparar varias cámaras, sujeto al rendimiento disponible. |
| C18.10 | Los recorridos, zonas y límites pueden editarse visualmente. |
| C18.11 | Las ayudas visuales pueden habilitarse independientemente. |
| C18.12 | Se pueden previsualizar transiciones y efectos. |
| C18.13 | Se pueden simular condiciones de activación y prioridades. |
| C18.14 | Se distinguen las configuraciones deseadas de los resultados efectivos. |
| C18.15 | Se pueden inspeccionar los objetivos y permisos efectivos. |
| C18.16 | La edición admite valores numéricos precisos. |
| C18.17 | Las operaciones de edición se integran con deshacer y rehacer. |
| C18.18 | La previsualización no modifica el proyecto salvo mediante una operación explícita de edición. |
| C18.19 | Las ayudas visuales del editor no forman parte del juego exportado. |
| C18.20 | La previsualización reutiliza las reglas del sistema de cámaras del juego, sin desarrollar un comportamiento paralelo. |
| C18.21 | Se conserva la independencia entre la cámara del editor y las cámaras del juego. |
| C18.22 | Se reutiliza el sistema común de diagnósticos. |
| C18.23 | Se mantiene la coherencia visual, el contraste y el idioma de la interfaz. |
| C18.24 | Las previsualizaciones pueden adaptarse a las características de la plataforma de destino, sin sustituir las pruebas reales en ella. |

**Contexto:** manipulación visual de posición y orientación, asignación de objetivos, ajuste óptico, duplicación con identidad nueva, alineación con vista, edición de recorridos, zonas y límites. Modalidades de previsualización consideradas: ventana pequeña dentro del viewport, panel acoplable o independiente, vista completa, comparación múltiple y cámara activa durante Playtest. Las ayudas muestran campos de visión, volumen ortográfico, objetivos, posición deseada/efectiva, colisiones, oclusiones, regiones, trayectorias, transiciones, zonas muertas, pesos, márgenes, efectos y permisos. Los diagnósticos deben explicar causas (obstáculo, prioridad, referencia no resuelta, etc.) mediante el sistema común. C18.23 incorpora explícitamente el antecedente de contraste de la ventana Cámara y controles, barra principal y lista de superficies táctica, y coherencia en español. Distribución definitiva de paneles y técnica de implementación pendientes; las maquetas de la conversación no son capturas ni diseños visuales obligatorios.

### C19 — Relación de aspecto, resolución y encuadre multiplataforma

**Aprobación:** las veinticinco reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C19.01 | La resolución y la relación de aspecto son propiedades independientes. |
| C19.02 | Se admiten perfiles reutilizables de visualización. |
| C19.03 | Se contemplan relaciones de aspecto estándar y personalizadas. |
| C19.04 | Se admite conservar el encuadre vertical u horizontal. |
| C19.05 | Se admite conservar una región de referencia. |
| C19.06 | Se admite la utilización de bandas negras. |
| C19.07 | Se admite el recorte configurable del encuadre. |
| C19.08 | No se deforma la imagen por defecto para adaptarla a la pantalla. |
| C19.09 | Se admiten configuraciones particulares por perfil y plataforma. |
| C19.10 | Se contemplan proyecciones ortográficas y perspectivas. |
| C19.11 | Se admiten márgenes seguros de acción e interfaz. |
| C19.12 | Los márgenes pueden configurarse independientemente por borde. |
| C19.13 | Se contempla la diferencia entre proporción de píxeles y relación de aspecto de presentación. |
| C19.14 | Las zonas muertas relativas al encuadre se adaptan al perfil correspondiente. |
| C19.15 | El seguimiento múltiple considera el área visible resultante. |
| C19.16 | La adaptación no modifica las posiciones ni las reglas de movimiento de las entidades. |
| C19.17 | Se contempla la adaptación de la interfaz, los diálogos y los elementos superpuestos. |
| C19.18 | El editor permite previsualizar diferentes perfiles de visualización. |
| C19.19 | Se admite la comparación simultánea de encuadres. |
| C19.20 | El Playtest puede utilizar un perfil de visualización seleccionado. |
| C19.21 | Se contemplan cambios de resolución y tamaño de ventana durante la ejecución. |
| C19.22 | Las coordenadas de selección y del cursor consideran el área efectiva de presentación. |
| C19.23 | Las incompatibilidades de visualización generan diagnósticos. |
| C19.24 | La compatibilidad efectiva se verifica en cada plataforma de destino. |
| C19.25 | La previsualización en Windows no sustituye las pruebas en emulador y hardware real. |

**Contexto:** relaciones ilustrativas 4:3, 16:9, 16:10 y 21:9, además de personalizadas; el tamaño de píxel y la resolución no sustituyen la relación de presentación. Las políticas incluyen conservar el encuadre vertical u horizontal, región de referencia, bandas negras, recorte y configuración particular por plataforma. Para CRT se distingue área total, área segura de acción e interfaz, con márgenes configurables, no porcentajes universales. Las guías se contemplan también para interfaces y novela visual. Ejemplos de perfiles, sin certificar soporte técnico: Dreamcast estándar 640 × 480 y baja resolución 320 × 240, Windows clásico 1024 × 768, HD 1280 × 720, Full HD 1920 × 1080 y ultrapanorámico 2560 × 1080. Previsualizar desde el editor o F5 no equivale a ejecutar Dreamcast. Modos de video definitivos, entrelazado, particularidades de dispositivos y rendimiento pendientes.

### C20 — Desaparición, pérdida y recuperación de objetivos

**Aprobación:** las veinticuatro reglas propuestas, sin modificaciones.

| ID | Regla |
|---|---|
| C20.01 | El sistema contempla la pérdida temporal y permanente de objetivos. |
| C20.02 | Se distingue disponibilidad, validez, visibilidad e identidad. |
| C20.03 | La ocultación visual no invalida automáticamente un objetivo. |
| C20.04 | Cada cámara puede configurar políticas de recuperación. |
| C20.05 | Se admite conservar la última posición o punto de enfoque válido. |
| C20.06 | Se admite esperar la recuperación de un objetivo. |
| C20.07 | Los tiempos y condiciones de espera son configurables. |
| C20.08 | Se admite seleccionar objetivos sustitutos mediante reglas explícitas. |
| C20.09 | Se admite activar cámaras alternativas. |
| C20.10 | Se admite reevaluar las solicitudes mediante C09. |
| C20.11 | El seguimiento múltiple puede continuar con los objetivos restantes. |
| C20.12 | Se distingue la pérdida de objetivos obligatorios y secundarios. |
| C20.13 | Se admiten diferentes políticas de recuperación del objetivo original. |
| C20.14 | La recuperación puede utilizar transiciones y suavizado. |
| C20.15 | Se contemplan mecanismos para evitar cambios repetitivos. |
| C20.16 | Las referencias se resuelven mediante identidades y reglas autorizadas. |
| C20.17 | No se sustituyen silenciosamente entidades por coincidencias de nombre o apariencia. |
| C20.18 | Los eventos pueden intervenir en la pérdida, sustitución y recuperación. |
| C20.19 | Se revalidan las referencias al cambiar de escena o recuperar una partida. |
| C20.20 | Las estrategias alternativas respetan las restricciones y prioridades vigentes. |
| C20.21 | El editor permite simular la desaparición y reaparición de objetivos. |
| C20.22 | Las referencias inválidas y recuperaciones fallidas generan diagnósticos. |
| C20.23 | La pérdida de objetivos no modifica por sí misma el estado lógico del juego. |
| C20.24 | Se contempla una alternativa segura cuando no queda ningún objetivo ni cámara contextual válida. |

**Contexto:** casos de destrucción, eliminación, desactivación, cambios de escena/personaje, derrota, referencias no resueltas, oclusión, reaparición y sustitución. Estrategias combinables: mantener posición/último enfoque, esperar, elegir sustituto explícito, seguir al personaje activo, continuar con el grupo, activar otra cámara, reevaluar contexto o ejecutar un evento. Recuperación inmediata, gradual, condicionada, manual, por evento o sin recuperación automática; validar referencias, prioridades y disponibilidad estable para evitar alternancias. Una nueva entidad de igual nombre o modelo no equivale al objetivo original. La pérdida de objetivo no elimina entidades ni cancela habilidades ni modifica reglas de combate. Notificaciones, resolución de referencias y ciclo de vida técnico pendientes.

### C21 — Controles de cámara configurables

**Aprobación:** las diez reglas propuestas, sin modificaciones, incluyendo rotación continua e incremental y personalización desde editor y futuro menú de opciones del videojuego.

| ID | Regla |
|---|---|
| C21.01 | Las acciones de cámara son independientes de las teclas y dispositivos físicos. |
| C21.02 | Las asignaciones de controles son configurables desde el editor. |
| C21.03 | Una acción puede tener varias asignaciones simultáneas. |
| C21.04 | Los controles pueden diferenciarse entre exploración y combate táctico. |
| C21.05 | Se admite rotación continua y por incrementos configurables. |
| C21.06 | La velocidad, sensibilidad e inversión de ejes son configurables. |
| C21.07 | Las acciones pueden habilitarse o deshabilitarse según la cámara activa. |
| C21.08 | El editor detecta conflictos entre asignaciones de controles. |
| C21.09 | Se admiten configuraciones diferenciadas por plataforma y dispositivo. |
| C21.10 | Las asignaciones reutilizan el sistema general de entrada del juego, sin crear un sistema paralelo exclusivo para cámaras. |

**Antecedente explícito del autor:** girar la cámara mediante Q y E como control adicional seleccionable, conservando la posibilidad de configurar cualquier otra tecla admitida. No se debe imponer el botón derecho y ratón como único mecanismo de rotación. Q/E son ejemplos de asignación, no controles obligatorios ni hardcodeados.

**Contexto:** teclado, ratón (movimiento, botones, rueda), mando de PC y de Dreamcast (botones, gatillos, cruceta/palanca y ejes según dispositivo); una acción puede estar sin asignación. Rotación continua mientras se mantiene la tecla y rotación incremental por un ángulo configurable (por ejemplo 45° o 90°), instantánea o suave; ambas pueden coexistir mediante asignaciones distintas. Acciones consideradas: girar horizontalmente, inclinar, acercar, alejar, centrar, rotación libre con ratón; otros permisos se desarrollan en C15. El diseñador configura predeterminados, restricciones y opciones disponibles; el jugador puede personalizar desde el futuro menú de opciones si se lo permite el diseñador. El menú puede implementarse posteriormente; no implica hacerlo ahora ni dar por verificado el soporte de cada dispositivo.

## 3. Hoja de ruta de implementación aprobada

El autor aprobó expresamente la división en ocho incrementos funcionales. Las decisiones C01–C21 constituyen el alcance global; cada incremento implementa solamente su alcance autorizado y las dependencias imprescindibles. No se exige terminar todas las funciones de diseño en una sola entrega.

| Incremento | Alcance aprobado | Decisiones principales |
|---|---|---|
| CAM-1 | Cámaras como entidades, creación, selección, manipulación visual, proyecciones y persistencia básica de escena. | C01, C03, C17, C18 |
| CAM-2 | Controles configurables, navegación, asignaciones Q/E opcionales, rotación incremental, desplazamiento independiente, zoom y permisos. | C15, C21 |
| CAM-3 | Seguimiento avanzado, suavizado, anticipación, zonas muertas, múltiples objetivos y recuperación. | C11, C12, C13, C20 |
| CAM-4 | Zonas de activación, prioridades, cambios automáticos y transiciones. | C02, C09, C10 |
| CAM-5 | Colisiones, límites espaciales y tratamiento de oclusiones. | C04, C05, C06 |
| CAM-6 | Recorridos editables, cámaras contextuales, sacudidas y efectos reutilizables. | C07, C08, C14 |
| CAM-7 | Plantillas, herencia, versiones, actualización de instancias y persistencia avanzada. | C16, C17 |
| CAM-8 | Perfiles de visualización, áreas seguras, previsualización comparativa e integración final con Playtest. | C18, C19 |

C17 y C18 son transversales. Persistencia, autoría visual, diagnóstico y pruebas se incorporan progresivamente. Las funcionalidades que dependan de sistemas aún no implementados (habilidades, animaciones o eventos avanzados) pueden utilizar mecanismos temporales de demostración sin crear sistemas paralelos definitivos.

### 3.1. Alcance inmediato de CAM-1 (según la instrucción ya aprobada)

- Entidades de cámara: creación, identidad estable, nombre, jerarquía, selección visual, posición/orientación, manipulación y edición numérica, duplicación, eliminación, múltiples cámaras por escena, deshacer/rehacer.
- Configuración individual fija, seguimiento u orbital; perspectiva u ortográfica; distancia, altura, orientación, inclinación, campo de visión, tamaño ortográfico, planos cercano/lejano y objetivo.
- Representación visual de cámaras, selección, campo de visión o volumen, referencia al objetivo, alineación con vista del editor e inspector; ayudas exclusivas de autoría.
- Previsualización y regreso a la vista de edición; previsualización simultánea básica si resulta razonablemente integrable, sin comprometer las vistas comparativas avanzadas de CAM-8.
- Selección explícita de cámara de exploración y táctica, utilización en F5, mantenimiento de movimiento, identidad y posición del personaje; separación de cámara de edición; compatibilidad con escenas antiguas sin cámaras explícitas.
- Persistencia básica de identidad, nombre, transformación, configuración, referencias, proyección y selección por modo; plantillas versionadas y persistencia avanzada quedan para CAM-7.
- Tema oscuro coherente, contraste, español y estados de controles legibles.
- Escena de ejemplo y pruebas en escenarios propios; guardar, cerrar y reabrir, deshacer/rehacer, referencias inválidas, independencia entre cámaras y regresión de ambos modos de desplazamiento.

Conservar las funcionalidades iniciales de cámaras y Playtest previamente validadas. No adelantar CAM-2 a CAM-8, animaciones, combate avanzado, físicas ni exportación Dreamcast. El resto de la instrucción operativa ya enviada a Codex conserva su vigencia.

### 3.2. Flujo de trabajo acordado

1. Confirmar el cierre de la implementación inicial de cámaras y las correcciones visuales mediante regresión completa con y sin editor; publicación solo según la autorización ya concedida.
2. Incorporar este documento como referencia de C01–C21 a la documentación oficial correspondiente, contrastando con los contratos existentes sin reabrir reglas aprobadas salvo contradicción concreta. Mantener numeración, referencias y pendientes.
3. Continuar CAM-1 y entregar el portable Windows Release, ejemplo, resultados de pruebas, instrucciones de comprobación y limitaciones.
4. Esperar validación manual y autorización antes de realizar commit o push de CAM-1.

La consolidación no debe detener innecesariamente el desarrollo funcional. No sustituir reglas por resúmenes, no inventar subreglas C01.xx y no dar por implementados requisitos que continúen pendientes. No realizar nuevas auditorías generales ni investigaciones ajenas a problemas concretos.

## 4. Registro de aprobación

La aprobación se produjo en la misma conversación de diseño, mediante respuestas explícitas del autor a cada propuesta. El orden fue C01, C21, C02–C20. La división CAM-1–CAM-8 fue aprobada a continuación.

| Decisión | Reglas originales | Estado |
|---|---:|---|
| C01 | Alternativa D (sin subnumeración) | Aprobada |
| C02 | 12 | Aprobadas sin modificaciones |
| C03 | 10 | Aprobadas sin modificaciones |
| C04 | 14 | Aprobadas sin modificaciones |
| C05 | 15 | Aprobadas sin modificaciones |
| C06 | 14 | Aprobadas sin modificaciones |
| C07 | 15 | Aprobadas sin modificaciones |
| C08 | 16 | Aprobadas sin modificaciones |
| C09 | 17 | Aprobadas sin modificaciones |
| C10 | 18 | Aprobadas sin modificaciones |
| C11 | 17 | Aprobadas sin modificaciones |
| C12 | 17 | Aprobadas sin modificaciones |
| C13 | 18 | Aprobadas sin modificaciones |
| C14 | 19 | Aprobadas sin modificaciones |
| C15 | 19 | Aprobadas sin modificaciones |
| C16 | 21 | Aprobadas sin modificaciones |
| C17 | 21 | Aprobadas sin modificaciones |
| C18 | 24 | Aprobadas sin modificaciones |
| C19 | 25 | Aprobadas sin modificaciones |
| C20 | 24 | Aprobadas sin modificaciones |
| C21 | 10 | Aprobadas sin modificaciones |

**Total:** 21 decisiones aprobadas; 346 reglas numeradas de C02–C21 más C01 (alternativa D).

La validación de esta consolidación comprobó la continuidad y unicidad de los identificadores y la presencia de los 21 bloques. No equivale a una verificación del repositorio, a una auditoría de implementación ni a una declaración de compatibilidad con Dreamcast.
