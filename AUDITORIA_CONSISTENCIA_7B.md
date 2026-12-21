# Enlace Nocturno — Auditoría de consistencia del contrato espacial 7B

**Fecha:** 20/12/2026  
**Alcance:** contraste documental de las 40 decisiones funcionales aprobadas (7B-01–7B-40) contra el contrato oficial vigente, la investigación 7A y la auditoría complementaria del combate histórico.  
**Dictamen:** favorable para consolidación documental, con precisiones de integración y pendientes explícitos. No constituye aprobación de implementación, cierre de pendientes técnicos ni verificación del motor en ejecución.

## 1. Fuentes y alcance de la evidencia

Se obtuvieron copias completas de los seis documentos oficiales y se contrastaron los apartados pertinentes mediante consultas de solo lectura a GitHub, repositorio `AlmadaBraian/NuevoMotor3dDreamcast`, rama `Interfaz_grafica`. Se verificó que sus bytes correspondieran a los SHA de objeto Git devueltos:

| Documento | SHA de blob |
|---|---|
| README.md | f757c94e9ec8e8e7b4542d4020165eaba9d1873d |
| docs/ARCHITECTURE.md | 4763f90dd31c37fdbcd7c72e1d58bc2078fd181a |
| docs/PROJECT_FORMAT.md | 880c26191d58f1f09ed0a63e25a9701df5fac75d |
| docs/ROADMAP.md | a5a963e3d17156dd3067c805195c50d5c8ce268a |
| docs/SCENE_MODEL.md | bf064a4a7b6928cc1c25b27a1350060ac4a61d7d |
| docs/TECHNICAL_DECISIONS.md | aa9f9f61a8b0160c8fd37489f3110198f1a97ce8 |

Fuentes complementarias materializadas a partir de los adjuntos de la conversación:

- `Texto pegado(4).txt` (informe 7A, 4.411 líneas, SHA-256 61c7760e0096eb881c11998c8c64c2acb688379785dca6c62a41e1561c947eb8).
- `Combate_7B.md` (auditoría histórica, 463 líneas, SHA-256 4462bd0fc0348f506eb2eb0c9914d85c553ef2dacc88c387349d78b42b034860).
- `cambios_persistencia.diff` (6B, 694 líneas, SHA-256 4574c7b4802d583d5fb47c54045023dafdc76fb6c377a0f3a19895eaf69eb8a7).

El árbol oficial remoto ya contiene A-138 y PE-01–PE-10. Se utiliza ese árbol, no la copia de proyecto anterior que finalizaba en A-137. Los informes 6C–6E y las verificaciones manuales comunicadas por el autor respaldan el estado del prototipo; no fueron repetidas en esta auditoría.

**Límite de fidelidad:** las filas 7B siguientes son una síntesis funcional del contexto de las aprobaciones, no una transcripción literal de cada redacción original. Los informes aportan antecedentes y propuestas, no sustituyen las aprobaciones posteriores. No se inspeccionó el estado local no publicado del repositorio Windows. La auditoría verifica compatibilidad conceptual documental; no compila ni ejecuta el editor, no modifica archivos oficiales y no confirma compatibilidad en Dreamcast. Antes de incorporar decisiones, Codex deberá cotejar la base documental local vigente y el texto de las aprobaciones disponibles, sin inferir decisiones nuevas por ausencia.

## 2. Resultado general

No se detectó una contradicción arquitectónica que obligue a descartar una de las 40 decisiones. Todas encajan en el modelo común de escena, la independencia del núcleo, las identidades contextuales, la persistencia de autoría y la política de diagnósticos. Sí existen aspectos técnicos abiertos y fronteras semánticas que deben quedar explícitos para que la implementación no contradiga dichos acuerdos.

- Geometría visual, superficie de apoyo, restricciones espaciales y representación táctica son conceptos distintos.
- Una cuadrícula común no convierte la altura en atributo único de cada par X/Z. La identidad de apoyo conserva el contexto vertical.
- El cambio de modo no copia el escenario ni recrea los personajes. El evento solicita el encuentro y el despliegue interactivo precede al primer turno.
- La persistencia de autoría, el estado de una partida y el paquete exportado son tres responsabilidades distintas; las cachés no son autoridad.
- 7B fija el contrato funcional, no el catálogo definitivo de componentes, las fórmulas, el algoritmo de navegación, la arquitectura de gameplay ni los presupuestos de consola.

## 3. Matriz de trazabilidad de las 40 decisiones

En cada fila se indica un resultado **compatible con el marco vigente**, junto a una condición de integración o un detalle aún no resuelto. Las referencias A, PE, D, IN, AU y P remiten al registro técnico y al formato de proyecto oficiales. La columna de comprobación propone criterios observables para etapas posteriores, no resultados ya ejecutados.

### 3.1. Superficies, geometría y autoría

| ID | Síntesis aprobada | Integración / precisión pendiente | Comprobación futura |
|---|---|---|---|
| 7B-01 | Superficies identificables independientes de la malla visual, comunes a ambos modos, con múltiples alturas. | A-01–A-05, A-16; SCENE_MODEL §§5–6 y eventos. No deducir soporte ni colisión de todo triángulo visible. | Dos pisos en las mismas X/Z, apoyos distintos, recorridos independientes. |
| 7B-02 | Propiedad de escena y asociación opcional con entidad; varias superficies por objeto. Identidad y contorno propios. | A-10, A-15, A-26, A-60. Especificar identidad espacial y transformación vinculada sin convertir cada superficie en entidad o recurso de catálogo. | Transformar una entidad y las superficies asociadas; otra instancia del mismo asset permanece intacta. |
| 7B-03 | Representación extensible: rectángulos, polígonos planos convexos/cóncavos, planos inclinados y geometrías trianguladas complejas más adelante. | A-16, P-03, P-14, P-104. Separar geometría autoritativa de índices/triangulación derivada. | Editar una pendiente; reconstrucción conserva identidad y geometría. Rechazar contorno degenerado con diagnóstico. |
| 7B-04 | Activar desde inspector generación de superficies sobre objeto; superior, caras elegidas o candidatos; edición posterior; generación y regeneración explícitas. | A-49, A-80, A-93–A-96, PE-03/06/10. Generación de autoría no es caché; desactivar no autoriza eliminación destructiva de referencias. | Seleccionar cubo, marcar superficie transitable, ver cara superior y guardar. Deshacer/rehacer conserva la identidad; regenerar requiere plan explícito. |
| 7B-05 | Huecos (sin apoyo) y exclusiones (apoyo existente pero restringido) distintos; manuales o generados, controles separados. | A-16, D-31/32, P-14/P-104. Precisar contornos, asociación, altura y evaluación por contexto; no confundir con zona de evento o collider visual. | Hueco real y área prohibida sobre mismo apoyo producen motivos de rechazo diferentes. |
| 7B-06 | Niveles opcionales, identificables, con nombre/altura de referencia, orden y asociación; filtro y visibilidad local. | A-06/17, PE-07. Nivel organiza, no determina altura efectiva, conectividad u ocupación. | Cambiar altura de referencia o aislar un nivel no mueve entidades ni cambia reglas del juego. |
| 7B-07 | Posición de personaje con apoyo contextual y coordenadas relativas; estados soportado, en transición, temporalmente sin soporte o inválido. | A-16, D-46/50, AU-10, P-104. No resolver apoyo usando solo XYZ ni el piso más cercano. | Conservar el apoyo exacto al pasar debajo de un puente y al reconstruir posición mundial. |
| 7B-08 | Plantillas espaciales opcionales reutilizables, superficies/restricciones/conexiones internas y puntos de unión; instancias con identidades, versiones, personalizaciones y desvinculación explícita. | A-37, A-49, A-62/67, PE-06; precedentes A-117/A-130. Diferenciar revisión de contenido y esquema. No imponer a estas plantillas la política de propagación de habilidades. | Actualizar una instancia seleccionada preservando ediciones; otra sigue en su versión; desvincular no rompe referencias válidas. |

### 3.2. Cuadrícula, ubicación y criaturas

| ID | Síntesis aprobada | Integración / precisión pendiente | Comprobación futura |
|---|---|---|---|
| 7B-09 | Una cuadrícula cuadrada global por escena sobre X/Z; origen, orientación y tamaño configurables; valores de proyecto con ajustes de escena. | A-16, IN-09, PE-07. La cuadrícula táctica es dato de juego; ajuste de herramientas y guía de edición son independientes. | Variar snap del editor sin alterar casillas tácticas. |
| 7B-10 | Identidad contextual de celda derivada (escena, superficie, índices X/Z, configuración de cuadrícula verificable), no UUID obligatorio por celda. | A-46/47, A-60/63, PE-03/06. Precisar ámbito de proyecto, configuración/revisión y fragmentos desconectados; no usar índice de array como identidad. | Recalcular sin cambiar entradas mantiene referencias; cambio de retícula detecta incompatibilidades, no reconecta silenciosamente. |
| 7B-11 | Cobertura configurable: completa, centro incluido o porcentaje mínimo; existencia geométrica distinta de compatibilidad y disponibilidad. | A-73–A-76, P-104. Definir tolerancias y pertenencia en borde. | Una cobertura parcial genera candidato según política, sin asegurar que un personaje pueda ocuparlo. |
| 7B-12 | **Alternativa A:** posición táctica obligatoriamente en centro de celda; altura sobre el apoyo. No destinos tácticos subcelda alternativos. | Complementa 7B-11: el porcentaje no elimina la necesidad de centro válido. No introduce ajuste obligatorio en exploración libre. | Si el centro cae en un hueco, no ocupar aunque se satisfaga el porcentaje. |
| 7B-13 | Desplazamiento ordinario 4 u 8 direcciones configurable, diagonales/coste y esquinas sujetos a reglas. Trayectoria válida. | P-104, IN-09 y 7B-18. Vecindad X/Z no prueba continuidad; anchura y recorrido cuentan. | Diagonal con obstáculos en esquina es rechazada según política; no atraviesa hueco. |
| 7B-14 | **Alternativa A:** coste base ordinario uniforme configurable, sin multiplicadores contextuales de terreno. Diagonales y transiciones especiales mantienen sus reglas de coste. | A-119/P-78 y reglas de movimiento previas. Estados/equipo pueden modificar capacidad o presupuesto disponible, no el coste base por terreno. | Suelo de dos tipos consume igual por paso ordinario equivalente; una transición especial aplica su propio coste. |
| 7B-15 | Regla general 1×1; excepción configurable para criaturas de varias casillas, rectángulo o patrón personalizado con ancla; visual, volumen y huella distintos. | A-10, A-105/121, A-129. El ancla cumple 7B-12. Ni identidad ni efectos de habilidad se multiplican por número de celdas; dejar resolución de área al sistema aprobado. | Criatura con patrón L sigue siendo una instancia; validar patrón entero, sin multiplicar coste base por celdas. |
| 7B-16 | Orientación fija por defecto o huella rotatable en pasos de 90° sobre ancla; validación de posición y giro. | A-16, P-03/P-104. Orientación lógica no es cámara ni orientación visual. Coste y momento de giro permanecen pendientes. | Giro inválido por obstáculo conserva la orientación anterior. |
| 7B-17 | Una superficie por defecto; excepciones con apoyo multicapa conectado y compatible, desnivel máximo y ancla primaria. | 7B-07/15, P-104. Cada elemento del patrón conoce su apoyo. Conexión especial (p. ej. teletransporte) no prueba soporte simultáneo. Precisar compatibilidad geométrica, tolerancias y plataformas en movimiento. | Patrón atraviesa dos apoyos contiguos autorizados; rechazar otro piso superpuesto sin continuidad. |

### 3.3. Conexiones, trayectorias y transporte

| ID | Síntesis aprobada | Integración / precisión pendiente | Comprobación futura |
|---|---|---|---|
| 7B-18 | Modelo híbrido: vínculos ordinarios automáticos con continuidad real; transiciones especiales explícitas; exclusiones y control de la generación. | D-46, P-104, PE-03. Distinguir configuración dependiente de escena, excepciones persistentes y adyacencia derivada. | Regenerar preserva conexión manual y exclusión, sin conectar pisos por proximidad. |
| 7B-19 | Conexiones mono o bidireccionales; cada dirección puede poseer condiciones, costes y transiciones diferentes. | A-31 como precedente de relación tipada, D-46. La topología de navegación no es el grafo de dependencias de catálogo. | Permitir una bajada sin inferir subida; invalidar un sentido sin eliminar el otro. |
| 7B-20 | Extremos definidos por puntos, segmentos o regiones de acceso; destinos fijos, correspondencia espacial o alternativas explícitas. | D-50, 7B-12. En táctica derivar destinos centrados válidos sin alterar acceso continuo; justificar pertenencia del patrón. | Acceso ancho sirve a exploración y genera casillas válidas; acceso no equivale a región de despliegue. |
| 7B-21 | Disponibilidad dinámica por condiciones, eventos, personaje y dirección/alternativa. | A-120, A-128, D-21/22/33–38. Identidad permanece; reevaluar recorrido y ejecución en el momento válido sin interrupción prohibida. | Puerta cerrada invalida ruta futura sin interrumpir acción no interrumpible. |
| 7B-22 | Soportes estáticos o móviles gobernados por animaciones/eventos; transporte relativo; posibilidad de movimiento sobre ellos; conexiones dinámicas. | A-16, A-52, D-46/50, AU-10. No presupone física ni herencia de entidad del pasajero. Rotaciones y composición avanzada se aplazan. | Trasladar plataforma conserva coordenada relativa e identidad del pasajero. |
| 7B-23 | Retícula global incluso durante transporte. Si pierde alineación/compatibilidad de celda, conservar apoyo y estado transportado; recuperar ocupación válida al llegar. | 7B-07/10/12/22, 7B-28/29. Pérdida de ocupación táctica válida no implica desaparición del volumen espacial; reglas de acción y sincronización pendientes. | Ascensor entre pisos no crea cuadrícula propia ni mueve al pasajero de forma arbitraria. |
| 7B-24 | Trayectorias especiales paramétricas, personalizadas o directas; plantillas y fases con animación, audio, eventos y puntos de interrupción permitidos. | A-120, D-21/22/46, AU-10/12/15. Separar trayectoria lógica de presentación. Las habilidades iniciadas se completan en ambos modos; reglas distintas para transición de movimiento libre. | Salto/escalada sigue trayectoria autorizada; interrupción libre solo en punto permitido con resultado espacial definido. |
| 7B-25 | Validación de restricciones y volúmenes 3D independientes, manuales o generados, con excepciones explícitas; sin exigir física. | SCENE_MODEL §5, D-31/32, P-14/P-104. Verificar dimensiones y trayectoria, no solo centro. Para traslado directo validar extremos y excepciones aplicables. | Un personaje que cabe por planta pero no por altura no atraviesa; teletransporte no elude destino inválido. |

### 3.4. Encuentros, despliegue y actividad dinámica

| ID | Síntesis aprobada | Integración / precisión pendiente | Comprobación futura |
|---|---|---|---|
| 7B-26 | **Versión revisada:** transición híbrida configurable por encuentro, bando y participante: ajuste conservando posición, destino preestablecido o despliegue. Preparación válida antes de turnos, resultado único y retorno coherente. | A-120/127/133, D-21/23/27/46, IN-08/09, AU-15. Distinguir colocación inicial autorizada de movimiento real. No cambiar escenario ni duplicar identidades. | Evento inicia encuentro; ajusta actores presentes o usa posiciones definidas; imposibilidad devuelve resultado sin publicar ocupación parcial; conserva posiciones finales salvo evento explícito. |
| 7B-27 | Preparación interactiva opcional: regiones limitadas, multialtura, grupos/participantes elegibles, obligatorios u opcionales, formación revisable y confirmación configurables; posiciones enemigas previsibles cuando se configure. | D-31/32, A-135/136. Separar activación, acceso, despliegue y región de combate; no ejecutar turnos/IA táctica antes de confirmar. | Reproducir interacción histórica de colocar integrantes frente a enemigos preestablecidos; añadir recolocación y confirmación según configuración; comunicar falta de espacio. |
| 7B-28 | Ocupación dinámica: atravesar y terminar son permisos distintos; reglas por modo, relaciones, estados/capacidades, validación de huella completa. | 7B-15/17, A-129, D-47. No confundir celda existente, compatible, reservada u ocupada. No aceptar por defecto fin ordinario en lugar ocupado. | Aliado transitable según regla, destino ocupado rechazado; mismo X/Z en otro piso no bloquea automáticamente. |
| 7B-29 | Reservas temporales separadas de ocupación para coordinar movimientos y destinos; actualizar/liberar durante ejecución y ante fallos. | D-21/27/47, A-120. Prioridades, interbloqueos y tiempos pendientes; no reutilizar journal de autoría como arbitraje de juego. | Dos solicitudes compatibles por separado compiten por un destino; arbitraje no crea solapamiento ni reservas huérfanas. |
| 7B-30 | Combate abarca toda escena o regiones configurables multialtura; límites y cambios dinámicos con respuestas explícitas. | D-31/32/36, 7B-27/31. Región de combate no equivale a región inicial ni a lista de participantes. | Modificar límite con participantes dentro/fuera; no expulsar ni recolocar automáticamente. |
| 7B-31 | Pertenencia al encuentro explícita e independiente de presencia en escena; incorporación, retirada, suspensión, reingreso y cambios de bando dinámicos. | A-10/129–131, D-21/27, A-120. Coordinar iniciativa y estado en frontera segura, no interrumpir habilidades. | Incorporar refuerzo con posición válida sin reiniciar el turno ni recrear actores. |
| 7B-32 | Actividad de externos y sistemas configurable (suspensión, continuidad, sincronía por turnos, eventos, excepciones). | D-29/30, A-132, AU-15. La suspensión de un sistema durante combate no equivale por sí sola a pausa global; respetar los relojes y plazos de misión ya aprobados. | NPC suspendido retoma estado conservado; plataforma activa sigue sus reglas; misión no altera su reloj por un mero cambio de modo. |

### 3.5. Persistencia, validación y destino

| ID | Síntesis aprobada | Integración / precisión pendiente | Comprobación futura |
|---|---|---|---|
| 7B-33 | Datos de autoría explícitos persistentes (incluye generación confirmada, excepciones y relaciones); celdas, adyacencias e índices reconstruibles solo cuando sea seguro. | A-36/90/138, PE-03/06/08/10. Contrato de esquema/versión previo a guardar; una modificación manual nunca se descarta como caché. | Reabrir, reconstruir caché, verificar identidades y excepciones, excluir datos puramente derivados. |
| 7B-34 | Estado espacial y de encuentro por partida, entidades y cambios dinámicos, transporte, eventos activos y resultados pendientes; restauración sin repetir efectos. | D-28/29/44, A-132, P-100. No establece guardado en cualquier instante ni modifica autoría. Separar persistencia de partida y proyecto. | Recuperar un estado en punto autorizado preservando apoyo, efectos aplicados y restricciones, sin repetir recompensa. |
| 7B-35 | Análisis de impacto antes de modificaciones, eliminación, división, fusión y regeneración; mantener referencias diagnosticables y remapear solo con autorización/evidencia apropiada. | A-22/23/34/37/63/80, A-93–96, PE-10. Reglas para asociación con entidad eliminada y referencias cruzadas siguen pendientes. | Borrar/reemplazar superficie usada muestra impacto; deshacer/rehacer restaura identidades; sin reparación por proximidad. |
| 7B-36 | Validación progresiva y contextual para edición, guardado, simulación, exportación y ejecución; avisos claros, no reparación silenciosa. | A-73–92 (A-87 absorbida), PE-08. Distinguir dato estructuralmente escribible de estado funcional inválido/no evaluable. | Guardar una edición incompleta preservable no habilita automáticamente simulación/exportación dependiente. |
| 7B-37 | Simulación espacial aislada y reversible en editor con perfiles de prueba, inspección, pasos y overlays; sin alterar autoría ni partida. | A-01/02/06/19, UI-23, AU-17, PE-07. Equivalencia de contrato no significa mismo renderer ni algoritmo. | Simular, pausar, reiniciar y cerrar sin modificar documento ni partida real. |
| 7B-38 | Exportación híbrida: precalcular estático cuando proceda y actualizar dinámico en ejecución; representación compacta con correspondencia comprobable. | A-25/40/47/86/88–92, PE-03/08. No consumir catálogo de autoría directamente en Dreamcast; no usar índice efímero como referencia persistente. | Reexportar preserva correspondencia lógica y verifica paquete; incompatibilidad se diagnostica. |
| 7B-39 | Presupuestos y mediciones por plataforma; advertencias/requisitos separados, estimaciones distinguidas de pruebas reales. Sin límites arbitrarios en núcleo. | A-19/25/86, P-08–13/P-58–60, AU-19. Medir memoria/CPU/E/S, compartición, picos; límites físicos vs recomendaciones. | Cuantificar costes de escena multinivel en Windows, luego emulador y hardware real por separado. |
| 7B-40 | Trazabilidad requisito–implementación–prueba; regresión, recuperación, exportación, escalabilidad y cobertura incremental verificables. | A-84/90/92, PE-10, ROADMAP. Aprobación de diseño no es implementación ni certificación en consola. | Cada criterio informa evidencia, entorno, alcance y estado; una prueba parcial no declara completo el sistema. |

## 4. Hallazgos que deben quedar expresos al consolidar

### H-01. Propiedad, identidad y asociación espacial — alta prioridad para 7C

A-26 no asigna UUID propios a componentes en su primera versión. 7B-02 no contradice esto: una superficie es una estructura espacial explícita de escena, que puede estar asociada a una entidad; no es necesariamente un componente genérico con identidad universal. Identificar superficie, excluir/hueco, nivel, volumen, conexión, extremos y elementos de plantilla según su clase y contexto (A-60–A-67). Diferenciar propietario lógico, anclaje de transformación y recurso visual de procedencia.

**Pendiente técnico:** qué tipos necesitan referencia persistente individual, ámbito concreto, reglas de duplicación, remapeo y eliminación del anclaje. Para 7C debe existir un contrato mínimo de identidad, copia y relaciones del subconjunto implementado. No extrapolar los UUID de nodos glTF ni dar por cerrada P-28.

### H-02. Transformaciones y geometría — alta prioridad para 7C

Una superficie asociada debe seguir el espacio de la entidad, incluidas transformaciones de padres. La geometría generada a partir de la malla debe respetar las transformaciones de la instancia importada y no contar dos veces la raíz (A-52). Las convenciones actuales T × Rz × Ry × Rx × S son provisionales (PE-08, SCENE_MODEL §6). Documentar y probar escalas no uniformes, inclinación, normal de la cara superior, reparentado y tratamiento de formas degeneradas o no admitidas. No asignar automáticamente otro apoyo si una rotación invalida el actual. P-03/P-04 permanecen abiertas.

### H-03. Persistencia y generación explícita — alta prioridad para 7C

El informe 7A §6.12 documenta que el lector v1 comprueba representación canónica e información extendida; agregar campos espaciales sin ampliar el códec puede bloquear escrituras. No migrar silenciosamente al abrir; planificar la lectura compatible de escenas v1 y estrategia de formato/migración explícita, preservar campos desconocidos, utilizar mecanismos recuperables de 6C–6E y sus pruebas. El límite de 16 MiB identificado en 7A es provisional, no presupuesto definitivo.

No generar superficies por abrir una escena anterior. La superficie creada por un checkbox es autoría explícita, incluso si proviene de un cálculo. Una posterior edición del modelo no la reemplaza sola. Asociaciones, geometría, restricciones, identidad y excepciones se guardan; no es necesario guardar derivados sin autoridad. La interfaz debe distinguir activar la generación de visualizar/ocultar la capa espacial; desactivar la generación implica una operación de eliminación con análisis de impacto, no borrar todas las superficies manuales del objeto.

### H-04. Casillas, centros, fragmentos y cambios de cuadrícula — antes de 7D

La clave de 7B-10 es válida solo en el contexto verificable de sus entradas; el índice de array, la altura aproximada o las X/Z no prueban identidad. Cobertura (7B-11), centro obligatorio (7B-12), compatibilidad individual, restricciones dinámicas y ocupación son comprobaciones diferentes. Una celda puede existir como candidato y no admitir a ningún personaje. Si una superficie produce varios fragmentos desconectados en la misma celda, no se deben tratar como conectados solo por compartir clave; precisar tratamiento geométrico sin abandonar el centro obligatorio. Cambiar origen, orientación o tamaño exige detectar referencias afectadas y preservar excepciones o diagnosticar incompatibilidad. Definir tolerancias, límites y política de excepciones manuales sin admitir destinos tácticos subcelda contrarios a 7B-12.

### H-05. Coste, tamaño y conexiones — antes de 7D/7E

7B-14 eligió expresamente coste base ordinario uniforme. No incorporar una tabla de costes de terreno en virtud de las sugerencias exploratorias de 7A. Una criatura grande tiene una sola identidad y una sola ejecución de acción; la huella es espacial, no multiplica daño, críticos o acciones adicionales. A-105 y A-121 mantienen el máximo de una acción adicional por ejecución de ataque; no crear excepciones por tamaño. La compatibilidad multicapa exige apoyos adecuados y conectados, no cualquier vínculo lógico. Separar continuidad ordinaria de transiciones especiales con sus costes y requisitos, tolerancias de cobertura y validación de dimensiones/recorrido.

### H-06. Transiciones, transporte y concurrencia — antes de 7E/7F

A-120 dice expresamente que ninguna habilidad iniciada se interrumpe **tanto en exploración como en combate**. Las interrupciones aprobadas de movimiento libre siguen vigentes; la política táctica no se debe usar para cancelar habilidades ni para prohibir los puntos de interrupción del movimiento libre ya acordados. Los cambios de conexión o soporte deben afectar planificación y ejecución en puntos permitidos; contemplar resultados de contingencia explícitos.

Un pasajero transportado sigue siendo una entidad espacial aunque carezca temporalmente de casilla táctica válida. No perder apoyo, no inventar otra cuadrícula ni generar solapamientos por liberar ocupación lógica. Precisar estados, reservas, arbitraje, resolución de obstrucciones, sincronización por turnos y compatibilidad de huellas sobre varios apoyos móviles. No resolver estos asuntos creando física automática.

### H-07. Encuentro, preparación y evento — antes de su implementación funcional

La auditoría histórica confirma activación por evento, despliegue manual limitado y posiciones enemigas preestablecidas. El sistema anterior comenzaba automáticamente al colocar el último integrante. Las aprobaciones 7B-26 revisada y 7B-27 preservan el caso histórico y lo amplían con opciones de revisión, retirada provisional, orientación, confirmación manual o automática, contingencias y formaciones configurables. No convertirlo en un requisito universal: un encuentro repentino puede ajustar automáticamente y otro usar preparación manual.

Secuencia lógica: solicitud de evento → preparación y resolución de acciones previas incompatibles → propuestas/reservas de despliegue → validación conjunta/confirmación → primer turno → finalización con resultado único → retorno a exploración o consecuencia definida. La propuesta de colocación provisional no es movimiento efectivo ni turno. Una entidad ya presente solo se reubica por ajuste que cumpla las reglas, o por colocación explícitamente autorizada. Si hay falta de espacio, bloqueo cambiante o transporte incompatible, responder según una contingencia definida; no moverla al piso más cercano ni omitir obligatorios. Liberar únicamente restricciones propias (D-23, IN-08).

Distinguir cuatro conjuntos: **zona de activación**, **zona de despliegue**, **región de combate** y **participantes**. Pueden coincidir por decisión de autoría, no por definición. El momento de consumir una activación única, simultaneidad de solicitudes, desempates de formación, iniciativa, retirada/bajas, puntos seguros y guardado en preparación son pendientes de integración con eventos/combate. No se necesitan para 7C.

### H-08. Pausa, guardado y presupuesto — etapas posteriores

7B-32 no deroga D-30 ni los plazos de A-132. Suspender un actor o sistema durante combate no constituye por sí mismo pausa del juego. Los plazos de misiones se detienen solo cuando el juego está pausado. La restauración de 7B-34 se coordina con D-28 y P-100 y no promete guardar en cualquier instante. El estado dinámico no sobrescribe documentos de autoría; evitar repetición de efectos consumidos.

La persistencia de proyecto no tiene el mismo contrato de almacenamiento que la partida en VMU ni el paquete exportado. Las mediciones 6E son una base sobre el prototipo local, no una medición de superficies o cuadrícula ni garantía de hardware. No se fija cantidad máxima de pisos, celdas o personajes sin evidencia y evaluación por destino.

## 5. Lagunas documentales independientes de la coherencia de 7B

1. El registro oficial contiene A-55 y luego A-60; faltan entradas A-56–A-59, como ya señalaba 7A §3.4. Recuperarlas por evidencia verificable o mantener la laguna declarada; no reutilizar sus números.
2. No se dispone del desarrollo completo de las antiguas reglas de movimiento e interrupciones verticales, aunque A-120, D-21/D-22 y otros apartados las reconocen. Conservar su semántica y recuperar el detalle antes de implementar transiciones que dependen de ella. No volver a votar todo 7B por esta ausencia.
3. A-51 reconoce identidad propia de la instancia importada, pero P-28 mantiene abierta su persistencia/ámbito. No asumir que 7B resuelve esta cuestión.
4. README, ROADMAP y SCENE_MODEL aún narran 6C–6E como trabajo futuro o la etapa 5 como composición en memoria. Actualizar estado del prototipo con evidencia de los informes 6C–6E y las pruebas manuales, sin declarar cerrados P-154–P-160 ni garantías no verificadas.
5. ROADMAP separa la numeración de prototipo Windows de las etapas generales 0–7. La etapa general 7 continúa dedicada a animación esquelética; no reemplazarla por navegación.

## 6. Propuesta de consolidación documental (aún no ejecutada)

- Registrar las 40 decisiones como bloque funcional de superficies, navegación y transición entre modos. Verificar numeración vigente antes de asignar ID global (A-139 sería candidato dado el último registro remoto A-138; no se asigna en esta auditoría).
- PROJECT_FORMAT.md: fuente normativa de las 40 decisiones, distinción autoría/derivados/partida/exportación y vínculos con A-133/A-138.
- SCENE_MODEL.md: propiedad, asociaciones, apoyos, volumen, retícula, conexiones, identidades, transformaciones y datos de sesión.
- ARCHITECTURE.md: responsabilidades del núcleo espacial neutral, herramientas, persistencia, consumidores, validación y exportación; antecedentes y limitación multialtura real del prototipo histórico.
- TECHNICAL_DECISIONS.md: registro, referencias y agrupación de pendientes, conservando los anteriores (particularmente P-03/04/05/14/79/99/100/104/154/156/160).
- ROADMAP.md: etapas incrementales 7B–7G del prototipo, dependencias, decisiones no implementadas y criterios de salida. No alterar etapas generales.
- README.md: estado de avance verificable, enlaces y alcance.
- Matriz de trazabilidad: 40/40 referencias y reglas incorporadas, sin reemplazar el texto aprobado por alternativas preliminares de 7A o el texto candidato preaprobación de la auditoría de combate.

La actualización debe ser documental, preservar el árbol y los cambios locales preexistentes, no añadir dependencias ni modificar código, compilación o SDK. No hacer commit ni push por iniciativa propia.

## 7. Secuencia de implementación recomendada después de consolidar

Esta es una recomendación de alcance, no una autorización de desarrollo:

| Etapa del prototipo | Entrega inicial | No exigir todavía |
|---|---|---|
| 7C | Núcleo geométrico neutral, rectángulos/polígonos planos (incluidos inclinados), niveles básicos, asociación a entidad, huecos/exclusiones básicos, inspector con generación superior para cubos/planos, overlay, edición e historial; persistencia compatible y diagnóstico. | Motor de navegación, turnos, plantillas versionadas completas, análisis automático avanzado de glTF, plataformas dinámicas. |
| 7D | Cuadrícula global, cobertura/centro, celdas contextualizadas con alturas y candidatos, visualización, excepciones/invalidación; pruebas de huellas. | Sistema de combate, IA, costes de terreno. |
| 7E | Conexiones ordinarias y explícitas, rampas/escaleras, extremos, dirección, condiciones; definir transición especial y volúmenes según alcance aprobado. | Ejecución completa de cinemáticas, animaciones y eventos. |
| 7F | Simulación espacial aislada con movimiento libre y táctico sobre mismas superficies, recorridos, ocupación y cambio de modo de prueba. | Encuentro de producción, iniciativa, habilidades/IA/combate completo. |
| 7G | Validación transversal: escenas complejas, integridad, recuperación, compatibilidad, historial, rendimiento y preparación para exportación. | Afirmar que todos los 40 requisitos están implementados o que Dreamcast está certificado. |

Antes de empezar 7C deben concretarse los contratos mínimos de su subconjunto (H-01–H-03). No se requiere investigar el sistema de combate entero ni decidir formatos de exportación o algoritmos finales para iniciar un editor de superficies. Las propuestas de alcance serán ratificadas al autorizar la etapa concreta.

## 8. Casos de aceptación y criterio de salida de auditoría

Además de la comprobación propuesta por decisión (sección 3), preparar fixtures reutilizables: habitación, edificio de tres alturas, puente con calle inferior, plataforma con escalera, rampa, salto/escalada/caída explícita, puerta dinámica, escena compartida por dos modos, obstáculos dinámicos. Agregar hueco vs exclusión, ajuste de retícula con referencias antiguas, criatura con huella L, ascensor, despliegue manual con posiciones enemigas fijas y formación imposible. Probar guardado, reapertura en proceso independiente, duplicación/remapeo, historial, recuperación e invariancia de información desconocida; conservar las 13 suites existentes como regresión de base según informe 6E (no ejecutadas aquí). Cada escenario debe indicar entorno, condiciones, alcance, resultados y limitaciones.

**Estado final:** 40 decisiones examinadas en su síntesis; sin contradicción funcional identificada que impida consolidarlas. Pendientes de integración y limitaciones explícitos. Aprobación de 7B por el autor no equivale a implementación. Se recomienda consolidar primero en los seis documentos y solicitar después autorización para 7C. No se modificaron archivos del repositorio, ni se ejecutaron compilaciones, commits o push.
