# Enlace Nocturno — Decisiones funcionales 7B

**Estado:** 40 decisiones aprobadas funcionalmente. Consolidación reconstruida para revisión del autor; no es una transcripción literal. A-139 es el identificador propuesto, sujeto a disponibilidad. No autoriza implementación ni modificación documental hasta que el autor valide esta reconstrucción.

## Criterio de lectura

Cada apartado distingue el contrato funcional (reconstruido de las aprobaciones), el alcance inicial recomendado y los pendientes. Los ejemplos no fijan valores, algoritmos ni formatos. Las recomendaciones no son obligaciones adicionales. Las decisiones posteriores precisan las anteriores. La auditoría AUDITORIA_CONSISTENCIA_7B.md es evidencia complementaria, no fuente normativa sustitutiva. No se recuperaron íntegramente los mensajes originales 7B-01 a 7B-32; las formulaciones siguientes deben contrastarse con ellos cuando estén disponibles. 7B-33 a 7B-38 también se reconstruyen de los antecedentes disponibles; 7B-39 y 40 se basan en las propuestas completas de la conversación.

## I. Fundamentos espaciales

### 7B-01 — Superficies explícitas
**Contrato:** La unidad fundamental de transitabilidad es una superficie explícita, identificable e independiente de la geometría visual. Pueden coexistir superficies a distintas alturas y con proyecciones horizontales superpuestas. Exploración libre y combate táctico utilizan las mismas definiciones espaciales; la cuadrícula es derivada. La geometría visual por sí sola no implica transitabilidad ni bloqueo.

**Pendientes:** representación geométrica, consultas y relaciones espaciales, desarrolladas en decisiones posteriores.

### 7B-02 — Identidad y asociación
**Contrato:** Las superficies pertenecen a la escena y tienen identidad persistente propia, independiente de las entidades. Pueden asociarse explícitamente a una entidad para evaluar posición y orientación según sus transformaciones. Una entidad puede tener varias superficies. La asociación no fusiona identidades; modificar la geometría visual no modifica automáticamente la definición espacial.

**Pendientes:** ámbito exacto de unicidad, referencias, composición matemática de transformaciones, eliminación de entidades asociadas y tratamiento de conexiones y ocupaciones móviles.

### 7B-03 — Geometría extensible
**Contrato:** Representación híbrida extensible: rectángulos, polígonos planos, inclinaciones y superficies tridimensionales complejas. La representación de autoría puede diferir de las derivadas para consultas, movimiento, validación y exportación. Cambiar la forma no implica automáticamente cambiar identidad. Las extensiones no deben invalidar innecesariamente las definiciones existentes.

**Inicial recomendado:** rectángulos horizontales, polígonos planos convexos y cóncavos, planos inclinados. Posteriormente superficies trianguladas de altura variable y terrenos.

**Pendientes:** triangulación, tolerancias, límites, regiones compuestas y tratamiento de referencias afectadas.

### 7B-04 — Generación desde objetos
**Contrato:** El usuario podrá seleccionar un objeto del viewport y activar un check o control equivalente en el inspector para generar automáticamente una superficie transitable (por ejemplo, la cara superior de un cubo). Admitir generación por caras superiores, caras seleccionadas y detección de regiones candidatas; un modelo complejo puede originar varias superficies independientes, sin considerar automáticamente transitable toda cara horizontal. Las superficies generadas tienen identidad persistente propia, asociación explícita y edición manual independiente. Acompañan las transformaciones de la entidad, con validación de rotaciones y escalas. Cambiar el modelo visual no las reemplaza automáticamente. Regenerar es una operación explícita con análisis de referencias; desactivar el control solicita eliminar las superficies generadas correspondientes, sujeto a comprobación de dependencias. Integrar deshacer/rehacer. Conservar creación manual.

**Inicial recomendado:** cubos, planos y plataformas rectangulares; ampliar luego a rampas, selección de caras y glTF complejo.

**Pendientes:** detección, agrupación, tolerancia de pendiente y reconciliación al regenerar.

### 7B-05 — Huecos y exclusiones
**Contrato:** Distinguir huecos (ausencia de apoyo) de regiones de exclusión (restricción sin eliminar apoyo). Asociarlos explícitamente a superficies o entidades con contexto espacial y vertical. Permitir edición manual y generación desde objetos seleccionados mediante control de inspector. Ambos modos comparten definiciones. Un hueco no causa automáticamente una caída física: las transiciones se definen por reglas. Un escritorio puede excluir parte del suelo y ofrecer apoyo superior sin bloquear indiscriminadamente otros pisos.

**Inicial recomendado:** huecos poligonales, exclusiones rectangulares/poligonales, generación simple y visualización diferenciada.

**Pendientes:** cobertura parcial, restricciones dinámicas, ocupación y algoritmos.

### 7B-06 — Niveles organizativos
**Contrato:** Niveles opcionales con identidad persistente, nombre, altura de referencia y metadatos organizativos (orden/color). Entidades y superficies pueden pertenecer a niveles o quedar sin asignar. La pertenencia no determina altura real, conectividad, transitabilidad ni ocupación. El editor permite seleccionar, mostrar, ocultar y aislar niveles y usar su altura como referencia de colocación. Cambiar dicha referencia no desplaza automáticamente miembros. Ocultar un nivel es una operación editorial, no una regla de ejecución.

**Pendientes:** operaciones colectivas de traslado, duplicación y eliminación.

### 7B-07 — Posición contextual
**Contrato:** Una posición apoyada identifica explícitamente la superficie y la posición contextual respecto de ella. La posición global se calcula a partir de geometría y transformaciones; no sustituye la identidad del apoyo. Distinguir apoyo, transición, ausencia temporal de apoyo y ubicación inválida. Coincidencia horizontal no implica conflicto de ocupación. Una referencia inválida produce diagnóstico, no reasignación automática. Un pasajero puede conservar su posición local mientras se mueve su plataforma.

**Inicial recomendado:** apoyos estáticos horizontales e inclinados; móviles posteriormente.

**Pendientes:** coordenadas exactas, ocupación y transferencia de apoyo.

### 7B-08 — Plantillas espaciales
**Contrato:** Recursos de biblioteca pueden tener plantillas espaciales explícitas reutilizables: superficies, huecos, restricciones, conexiones internas y puntos de conexión. Al colocar un recurso se pueden instanciar estas definiciones con identidad propia y procedencia explícita. Personalizaciones por instancia independientes. Admitir versiones, actualización explícita de todas o determinadas instancias, preservación de personalizaciones y referencias compatibles y desvinculación. No sustituye creación manual ni generación automática.

**Inicial recomendado:** plantillas simples de superficies, huecos y restricciones; versionado avanzado y propagación de conexiones después.

**Pendientes:** almacenamiento y reconciliación de versiones.

## II. Cuadrícula táctica

### 7B-09 — Cuadrícula común
**Contrato:** Cuadrícula cuadrada horizontal X/Z común a toda la escena, con configuración predeterminada por proyecto y posible excepción por escena. Origen, orientación y tamaño horizontal comunes a todas las superficies. Las casillas superpuestas se distinguen por su apoyo; su altura se evalúa desde la geometría, sin exigir separación vertical uniforme. Independiente de la cuadrícula editorial de colocación.

**Pendientes:** tamaño predeterminado, cambios de configuración, cobertura e identidad.

### 7B-10 — Identidad contextual
**Contrato:** Casillas derivadas identificables mediante contexto de escena, superficie, índices horizontales enteros y configuración de cuadrícula verificable; no exigir UUID persistente individual para cada casilla. Altura efectiva, disponibilidad, ocupación y restricciones temporales no constituyen identidad. Cambios que invalidan referencias se detectan y diagnostican sin remapeo ambiguo. Cambiar nombre o altura conservando contexto horizontal puede preservar identidad; ampliar/reducir superficie o crear huecos puede añadir/eliminar casillas. Duplicar genera contexto nuevo. Cambiar cuadrícula requiere revisar referencias. Exportación puede usar representación optimizada.

**Pendientes:** regiones desconectadas dentro de una casilla, superficies móviles, versionado de configuración y representación de destino.

### 7B-11 — Cobertura geométrica
**Contrato:** Políticas configurables de cobertura completa, inclusión del centro o porcentaje mínimo, con valor predeterminado por proyecto y excepción por escena. Distinguir existencia geométrica de casilla, compatibilidad espacial del personaje y disponibilidad dinámica. Una casilla utilizable requiere apoyo válido; 7B-12 fija su centro como único punto táctico. Cambios de política requieren reevaluar referencias.

**Inicial recomendado:** superficies planas horizontales/inclinadas, huecos, visualización de casillas aceptadas/rechazadas y diagnósticos.

**Pendientes:** porcentaje predeterminado, tolerancias, regiones desconectadas y dimensiones de personajes.

### 7B-12 — Centro obligatorio (alternativa A elegida)
**Contrato:** El personaje táctico se posiciona obligatoriamente en el centro horizontal de la casilla, con altura evaluada en la superficie en ese punto. Si el centro carece de apoyo válido o resulta incompatible con restricciones espaciales del personaje, no se puede utilizar la casilla. No admitir puntos alternativos ni posicionamiento manual dentro de ella. La cobertura geométrica de 7B-11 no garantiza utilización. Exploración libre conserva posición continua.

**Alternativa descartada:** combinación de centros automáticos y puntos alternativos/manuales dentro de una casilla.

**Pendientes:** dimensiones, ocupación múltiple y cambio de modalidad, precisados posteriormente.

### 7B-13 — Direcciones y adyacencia
**Contrato:** Configurar por proyecto movimiento de cuatro u ocho direcciones, costo diagonal y reglas de paso por esquinas (ambos vecinos ortogonales libres, al menos uno o sin condición adicional de vecinos). Incluso sin condición adicional, la trayectoria debe respetar restricciones espaciales. Adyacencia horizontal no garantiza movimiento válido; considerar superficies, capacidades y conexiones. Movimiento táctico ordinario de centro a centro. Adyacencia no constituye identidad.

**Inicial recomendado:** adyacencias dentro de una superficie.

**Pendientes:** valores predeterminados, algoritmos de búsqueda y conexión entre superficies.

### 7B-14 — Costo uniforme (alternativa A elegida)
**Contrato:** Costo base uniforme de movimiento táctico ordinario configurable por proyecto, independiente del terreno. No aplicar modificadores contextuales al costo base normal (equipamiento, estados, pasivas u otros). Conservar costo diagonal de 7B-13 y costos propios de transiciones especiales. Capacidades y restricciones determinan si se permite el movimiento; equipamiento, estados y habilidades pueden modificar capacidad o cantidad de movimiento disponible, no su costo base normal. No introducir editor de costos por terreno.

**Alternativa descartada:** costos normales dependientes del terreno o modificadores contextuales.

**Pendientes:** valor numérico, presupuesto de movimiento y unidades.

### 7B-15 — Patrones de ocupación
**Contrato:** Una casilla por defecto; excepciones configurables por definición de personaje, no exclusivamente enemigos. Admitir patrones rectangulares y personalizados. Casilla ancla explícita ocupada, cuyo centro es la posición lógica. Desplazamiento visual opcional para dimensiones pares. Dimensión visual, dimensión espacial y patrón táctico independientes. Todas las casillas pertenecen a una sola instancia. Validar patrón completo y trayectoria. Cantidad de casillas no multiplica costo normal de movimiento. Editor gráfico de patrones.

**Inicial recomendado:** representación por desplazamientos relativos. Considerar selección desde casillas ocupadas, evitar impactos múltiples automáticos por área, validar cambios de tamaño y liberar ocupación según reglas de derrota; resolución detallada de combate pendiente.

**Pendientes:** patrones desconectados, cambios de tamaño, orientación y ocupación multisuperficie.

### 7B-16 — Rotación de patrones
**Contrato:** Orientación fija o rotatable por personaje; rotaciones lógicas en incrementos de 90 grados alrededor del centro ancla. Orientación visual independiente. Validar casillas resultantes y restricciones; si no es válida, conservar orientación anterior. Identidad y patrón original no cambian. Previsualizar en editor y validar espacio necesario para rotar.

**Inicial recomendado:** orientación fija predeterminada (propuesta, no valor técnico cerrado).

**Pendientes:** costo/acción de rotación, rotación automática durante movimiento y validación del volumen barrido.

### 7B-17 — Ocupación multisuperficie
**Contrato:** Permitir opcionalmente por personaje ocupar varias superficies; configurar diferencia máxima de altura entre casillas ocupadas, incluso en una misma superficie inclinada. Exigir conectividad verificable y compatibilidad espacial entre apoyos. Cada casilla conserva identidad de su superficie; coincidencia horizontal insuficiente. Ancla mantiene posición lógica principal. Validar patrón completo al mover y rotar. Sin físicas obligatorias.

**Inicial recomendado:** una superficie como comportamiento predeterminado; sin adaptación visual avanzada/IK inicial.

**Pendientes:** puntos de apoyo, adaptación visual, transiciones especiales y superficies móviles.

## III. Movimiento y conexiones

### 7B-18 — Conectividad híbrida
**Contrato:** Conexiones ordinarias derivadas automáticamente de continuidad geométrica y restricciones; habilitar/deshabilitar derivación por superficie y excluir conexiones individuales. Transiciones especiales que requieren capacidades, acciones, animaciones o condiciones son explícitas; no inferir automáticamente salto, escalada o caída. Proximidad sola insuficiente. Ambos modos comparten base espacial con reglas propias. Recalcular sin perder conexiones explícitas ni exclusiones del autor.

**Inicial recomendado:** uniones horizontales compatibles y suelo/rampa, conexiones manuales, exclusiones y visualización.

**Pendientes:** tolerancias, identidad, direcciones y regiones de acceso.

### 7B-19 — Direcciones independientes
**Contrato:** Conexiones unidireccionales o bidireccionales; cada dirección puede tener disponibilidad, tipo, requisitos, costos, animaciones y condiciones independientes. Validez de ida no implica validez de vuelta. Conexión ordinaria automática bidireccional solo si ambas direcciones son válidas. Permitir excluir direcciones automáticas individuales. Búsqueda de recorridos respeta dirección en ambos modos.

**Pendientes:** identidad de conexiones y direcciones, accesos y condiciones dinámicas.

### 7B-20 — Accesos y destinos
**Contrato:** Puntos, segmentos o regiones poligonales de entrada/salida asociados a sus respectivas superficies, independientes por dirección. Admitir destino fijo, correspondencia espacial relativa y destinos alternativos explícitos; selección automática o por jugador conforme a reglas anteriores. Exploración usa posiciones continuas; táctica deriva casillas compatibles con centro obligatorio. Validar disponibilidad, dimensiones y patrón completo en entrada/destino. Editor visual y previsualización de casillas compatibles.

**Pendientes:** tolerancias de punto/segmento frente a centros, correspondencia, destinos ocupados e identidad persistente de accesos.

### 7B-21 — Disponibilidad dinámica
**Contrato:** Disponibilidad de conexiones configurable por eventos, estados y condiciones globales o individuales, usando sistema general de condiciones (incluidas combinaciones AND/OR) y eventos. Independiente por dirección y alternativa. No cambia identidad. Evaluar al planificar y ejecutar. Si no está disponible antes de iniciar, impedir uso; durante exploración aplicar tipos y puntos de interrupción y resultados definidos; acción táctica se resuelve íntegramente según reglas aprobadas. Tras completar, impedir usos nuevos cuando corresponda. No provocar caída, teletransporte ni reasignación automática.

**Inicial recomendado:** estado inicial, condiciones/eventos, visualización y actualización de recorridos afectados.

**Pendientes:** persistencia, invalidación de rutas, prioridad de condiciones/eventos y conexiones móviles.

### 7B-22 — Superficies móviles
**Contrato:** Superficies estáticas o móviles, desplazadas mediante eventos, animaciones o trayectorias definidas. Transporte configurable de personajes apoyados conservando asociación y posición local salvo acción/evento explícito. Posición global según transformación actual. Disponibilidad de conexiones depende de posición y movimiento. Configurar movimiento de pasajeros durante transporte. Identidad estable, sin físicas, con reglas e interrupciones explícitas.

**Inicial recomendado:** traslación horizontal/vertical, paradas, varios pasajeros, eventos, actualización de conexiones y previsualización. Rotación/inclinación después.

**Pendientes:** orientación de pasajeros, criaturas multisuperficie y conflictos.

### 7B-23 — Transporte táctico
**Contrato:** Superficies móviles pueden desplazarse durante combate según configuración, sin abandonar cuadrícula global. Si un pasajero pierde compatibilidad con ella, entra en estado de transporte espacial conservando apoyo y posición local; no reasignar casilla arbitrariamente. Paradas compatibles pueden definirse. Restaurar ocupación táctica solo tras validar alineación con centros, apoyo, patrón completo, restricciones y disponibilidad. Si mantiene compatibilidad (p. ej. ascensor vertical), puede conservarla. Acciones durante transporte configurables (ataques, recibir ataques, objetos, habilidades, interacciones); desplazamiento táctico requiere posiciones válidas, salida mediante transición válida, posibilidad de terminar turno. Resolver conflictos explícitamente sin físicas ni cambio de identidad.

**Inicial recomendado:** plataformas verticales/horizontales con paradas; rotación/inclinación después.

**Pendientes:** sincronización con turnos, reservas, alcance de objetivos y conflictos.

### 7B-24 — Trayectorias especiales
**Contrato:** Trayectorias parametrizadas (línea, arco, segmentos), personalizadas y cambio directo de posición/teletransporte. Plantillas reutilizables con parámetros particulares. Trayectoria espacial independiente de animación visual; duración, orientación, eventos, interrupciones y costo separados. Fases pueden sincronizar animación, audio, eventos y puntos de interrupción. Reglas explícitas sin físicas; validar resultado final y apoyo. Mantener ejecución táctica íntegra y centro obligatorio final. Configuración y previsualización en viewport.

**Inicial recomendado:** líneas, arcos, segmentos, cambio directo y plantillas; curvas complejas después.

**Pendientes:** obstáculos en trayectoria, sincronización exacta, representación matemática, superficies móviles y optimización.

### 7B-25 — Validación espacial y excepciones
**Contrato:** Validar restricciones a lo largo de toda trayectoria normal o especial considerando dimensiones espaciales del personaje, independientes de aspecto visual y patrón táctico. Excepciones explícitas y controladas por transición especial. Teletransporte/cambio directo valida origen y destino, no recorrido intermedio. Volúmenes 3D de restricción independientes complementan exclusiones de superficie; malla visual no bloquea automáticamente. Creación manual o generación desde entidad seleccionada mediante inspector, con identidad/configuración propia y edición independiente. Mismas restricciones en ambos modos. Sin masa, gravedad, fuerzas ni respuesta física obligatoria.

**Inicial recomendado:** volúmenes rectangulares, edición gráfica, generación, validación de recorridos, excepciones y visualización de conflictos. Cilindros/cápsulas son candidatos, no selección definitiva.

**Pendientes:** intersecciones, tolerancias, volúmenes complejos, obstáculos dinámicos y rendimiento Dreamcast.

## IV. Modos de juego y ocupación

### 7B-26 — Cambio de modalidad
**Contrato:** Mismas entidades, superficies y definiciones en exploración y combate. Cada encuentro define participantes y políticas por bando/participante: conservar posición actual con ajuste controlado, posiciones predefinidas o regiones autorizadas. Antes del primer turno resolver acciones anteriores incompatibles y validar conjuntamente posiciones, apoyos, restricciones y patrones completos. Desplazamientos necesarios respetan conexiones, trayectorias y capacidades. Si resulta imposible, aplicar respuesta definida sin dejar escena parcialmente modificada. No iniciar turnos ni IA táctica hasta completar preparación. Identidades conservadas. Al finalizar, aplicar resultados/consecuencias una sola vez, comunicar a eventos, regresar a exploración conservando posiciones finales de participantes restantes salvo cambio explícito, liberar únicamente restricciones de control propias del encuentro. Despliegue interactivo se regula en 7B-27.

**Pendientes:** máximo ajuste, prioridad de asignación, coordinación exacta de fases. No imponer máquina de estados técnica particular.

### 7B-27 — Despliegue interactivo
**Contrato:** Configurable por encuentro, bando y participante: manual, automático, predefinido o combinado. Una o varias regiones fijas o relativas a entidades, incluyendo distintas alturas/superficies. Participantes obligatorios/opcionales, mínimo/máximo, permiso de reposicionar y retirar provisionalmente, rotación lógica según personaje, confirmación manual/automática, visibilidad de enemigos y autocompletado configurable. Regiones no limitadas a rectángulos. Respetar centros, apoyos, huecos, restricciones, patrones y alturas. Validar conjuntamente todos los obligatorios y ausencia de conflictos antes de confirmar. Sin acciones de combate, turnos ni IA táctica durante preparación. Si no existe formación válida, informar y aplicar respuesta configurada; nunca bloquear indefinidamente ni omitir obligatorios silenciosamente.

**Pendientes:** cancelación, persistencia durante despliegue, refuerzos, cambios dinámicos y algoritmos.

### 7B-28 — Ocupación y paso
**Contrato:** Distinguir ocupar, atravesar y finalizar movimiento. Reglas dinámicas por proyecto, independientes por modo, según relaciones aliado/enemigo/neutral, estados, capacidades, habilidades y condiciones. Movimiento táctico ordinario no finaliza en ocupación incompatible de otro personaje. Validar dimensiones, patrón completo, superficie y restricciones durante recorrido. Permitir paso no elimina restricciones espaciales ni altera costo base uniforme. Ocupación no cambia identidad de superficie/casilla. Un cuerpo derrotado puede bloquear según configuración.

**Pendientes:** prioridad de reglas contradictorias, reservas simultáneas y ocupación compartida especial. Sin matriz de paso predeterminada fijada.

### 7B-29 — Reservas
**Contrato:** Diferenciar ocupación real y reserva temporal. Reservar destino y regiones necesarias, actualizar progresivamente y liberar cuando dejen de ser necesarias. Coordinar movimientos simultáneos y detectar incompatibilidades con ocupaciones, restricciones y reservas, respetando superficies, dimensiones y patrones completos. Reserva no necesariamente impide atravesar según 7B-28. Conflictos pueden resolverse mediante espera, recálculo, destino alternativo autorizado, cancelación o evento explícito. No desplazar arbitrariamente, solapar incompatiblemente ni interrumpir contra reglas previas. No dejar reservas obsoletas; no alteran identidad persistente.

**Inicial recomendado:** reserva de destino/patrón, coordinación, conflictos, espera/cancelación, liberación y visualización de depuración. Reservas espaciotemporales complejas después.

**Pendientes:** prioridades, interbloqueos, espera máxima, representación continua y optimización.

### 7B-30 — Regiones de combate
**Contrato:** Encuentro puede abarcar escena completa o regiones explícitas, independientes de despliegue y selección de participantes, con múltiples alturas/superficies. Límites configurables: bloquear, solicitar retirada, evento explícito, expansión o transición especial autorizada. Cruzar no implica retirada automática; no exigir muros físicos. Regiones dinámicas por eventos/condiciones; modificar validando posiciones, ocupaciones y reservas existentes sin desplazamiento arbitrario ni estados incompatibles. Estar dentro no implica participar. Editor visual.

**Inicial recomendado:** escena completa, rectángulos/polígonos, alturas múltiples, restricción de movimiento, habilitación por eventos y validación.

**Pendientes:** ataques a través de límites, reducción con personajes dentro, retirada individual/grupal y actividad externa.

### 7B-31 — Participación dinámica
**Contrato:** Selección inicial por referencias, grupos, regiones mediante regla explícita, condiciones o creación de instancias. Participación independiente de existencia y ubicación. Admitir refuerzos, retirada, suspensión temporal, reincorporación y cambio de bando por eventos/condiciones. Incorporar respetando regiones autorizadas, apoyo, restricciones, ocupaciones y reservas; falta de espacio aplica espera/alternativa/cancelación según reglas. Orden de turnos configurable (p. ej. siguiente ronda, iniciativa, fin de ronda o momento explícito), sin interrumpir acción táctica en curso. Actualizar relaciones, objetivos, ocupación, IA y victoria/derrota sin cambiar identidad. Retirada no implica eliminación de escena. Estados funcionales pueden distinguir no participante, pendiente, activo, temporalmente inactivo, retirado y derrotado; no exigir un enum único.

**Inicial recomendado:** selección explícita, refuerzos por evento existentes/nuevos, retirada, cambio de bando, validación y orden de turnos.

**Pendientes:** recuperación de derrotados, prioridades, iniciativa, persistencia y victoria/derrota.

### 7B-32 — Actividad ajena al encuentro
**Contrato:** Configurar por entidad y sistema actividad suspendida, continua en tiempo real, sincronizada con turnos/rondas o controlada por eventos. No implica participación automática. Actividad visual independiente de lógica (p. ej. animación idle de comerciante suspendido). Política general y excepciones por contexto; prioridad exacta pendiente. Consecuencias espaciales respetan superficies, conexiones, restricciones, ocupaciones y reservas. No interrumpir arbitrariamente acción táctica; cambios incompatibles esperan resolución válida. Suspender no significa borrar, ocultar, perder identidad, reiniciar ni descargar de memoria. Reanudar conservando estado sin ejecutar automáticamente todas las acciones acumuladas.

**Inicial recomendado:** suspensión/reanudación, separación visual/lógica, actividad continua, sincronización por turnos/rondas, eventos, conflictos y editor.

**Pendientes:** prioridad de políticas, relojes lógicos, sincronización, persistencia y rendimiento Dreamcast.

## V. Persistencia, validación y destino

### 7B-33 — Definiciones persistentes y caché
**Contrato:** Persistir como autoridad las definiciones creadas/modificadas por el autor: superficies, geometría, asociaciones, huecos, restricciones, volúmenes, niveles, conexiones explícitas, exclusiones de conexiones automáticas, configuración de cuadrícula y regiones. Casillas, conexiones automáticas, adyacencias e índices son derivados regenerables; caché descartable. Verificar dependencias y configuración de generación, invalidar/regenerar antes de uso si cambian. Preservar modificaciones autoritativas e identidades, reevaluar referencias con diagnósticos sin remapeo ambiguo. Regeneración total o parcial válida; ampliar alcance si dependencias inciertas. Separar proyecto, caché editorial, partidas y exportación.

**Inicial recomendado:** persistencia, generación reproducible, exclusiones explícitas, detección de obsolescencia, regeneración total, referencias y guardado recuperable de etapa 6. Incremental después.

**Pendientes:** formato de caché, versiones de generador, dependencias, invalidación y representación Dreamcast.

### 7B-34 — Estado espacial de partida
**Contrato:** Guardar información necesaria para reconstruir posiciones y apoyos, cambios/creaciones/eliminaciones, disponibilidad, identidades de instancia, transformaciones móviles, transporte y posiciones locales de pasajeros, conexiones/restricciones, regiones y participantes de combate, actividades suspendidas y estado de eventos necesario para evitar repetición. Restaurar sin reejecutar eventos ni modificar definiciones originales. Regenerar derivados si conserva estado lógico. Políticas de duración/persistencia configurables (permanente durante partida, temporal, encuentro, duración y existencia). Distinguir estados estables y transitorios (salto, escalada, ascensor en movimiento, habilidad, despliegue). El contrato debe poder representar transitorios, sin imponer guardar en cualquier momento. Si se permite guardar durante una acción, restaurar sin duplicar costos, efectos, recompensas o eventos.

**Inicial recomendado:** posiciones/apoyos estables, cambios dinámicos, entidades creadas/eliminadas, plataformas en estados estables, regeneración y validación, separación proyecto/partida. Acciones parciales posteriormente según política de guardado.

**Pendientes:** formato, compatibilidad entre versiones, restauración transitoria, reservas, compresión y VMU.

### 7B-35 — Impacto y referencias
**Contrato:** Conservar identidades y referencias válidas ante cambios. Analizar dependencias directas/indirectas y reevaluar compatibilidad al modificar, eliminar, dividir, unir o regenerar. Referencias incompatibles conservan información para identificación y diagnóstico; no reasignar ambiguamente. Editor muestra impacto, dependencias y sugerencias; permitir resolución explícita verificable (conservar, reasignar, aplicar correspondencia, eliminar si admisible, diferir o cancelar). Admitir problemas funcionales pendientes durante edición si integridad estructural intacta. Coordinar cambios relacionados de forma coherente, recuperable y con deshacer/rehacer. Regeneración no sustituye decisiones de autor. División puede conservar una identidad y crear otras; unión puede conservar una o crear nueva explícitamente, nunca decidir por tamaño/proximidad automáticamente. Cambios simples compatibles no requieren diálogo obligatorio.

**Inicial recomendado:** referencias afectadas, diagnósticos, localización, reasignación manual, confirmación destructiva, deshacer/rehacer y regeneración. División/unión y operaciones masivas avanzadas después.

**Pendientes:** dependencias, correspondencias geométricas, identidad en división/unión, clasificación y rendimiento.

### 7B-36 — Validación contextual
**Contrato:** Integrar diagnósticos generales y validación progresiva: edición rápida de afectados, confirmación de operaciones, guardado (integridad estructural), validación explícita completa, antes de simulación/exportación y ejecución cuando corresponda. Distinguir integridad estructural, compatibilidad funcional y compatibilidad de destino. Identificar elementos, causas, consecuencias y acciones seguras. Considerar superficies, conexiones, restricciones, posiciones, ocupaciones, capacidades, regiones y condiciones. Información dinámica/no disponible debe distinguirse de incompatibilidad confirmada. Permitir pendientes funcionales durante edición con integridad preservada; bloquear operaciones cuyos requisitos obligatorios no se cumplan. Región aislada intencional no es necesariamente error. Superposiciones visuales y navegación a elementos afectados, sugerencias sin cambios automáticos.

**Inicial recomendado:** geometría/referencias, falta de apoyo, conexiones, ocupación, despliegue, diagnósticos, localización y preexportación. Accesibilidad avanzada multiestado después.

**Pendientes:** algoritmos, tolerancias, validación incremental, severidades y límites comprobados del destino.

### 7B-37 — Simulación espacial
**Contrato:** Distinguir edición, prueba espacial y ejecución completa del juego. Usar personajes existentes o perfiles temporales configurables (dimensiones, capacidades, patrón, orientación, ocupación multisuperficie) sin exigir recurso persistente. Probar ambos modos, conexiones, restricciones, ocupaciones y transiciones. Estado mutable de prueba aislado de definiciones editables/persistentes, sin transferir cambios automáticamente; admitir escena coherente no guardada. Controles iniciar, pausar, avanzar por pasos, reiniciar y detener; visualizar superficies, cuadrícula, restricciones, conexiones, rutas, ocupaciones, reservas, despliegue, límites de combate y diagnósticos. Contrato funcional equivalente Windows/Dreamcast, sin exigir mismos algoritmos/código; éxito Windows no garantiza rendimiento Dreamcast.

**Inicial recomendado:** personaje temporal, ambos modos, inicio desde viewport, validación de movimiento, rutas, inspección, reinicio y detención. Juego completo después.

**Pendientes:** aislamiento técnico, sincronización, reutilización de código, controles y verificación de equivalencia.

### 7B-38 — Representación y exportación
**Contrato:** Modelo autoritativo independiente de plataforma. Exportar representaciones optimizadas híbridas: estructuras estáticas precalculadas cuando sea posible (superficies, casillas, alturas, adyacencias, índices, restricciones, trayectorias), con actualizaciones dinámicas de disponibilidad, posiciones, ocupación y configuración. Identificadores compactos de ejecución con correspondencia verificable con identidad original cuando sea necesaria; partidas no dependen de índices temporales sin correspondencia compatible. No alterar comportamiento silenciosamente; reducción de precisión sujeta a política de pérdidas. Integrar diagnósticos, validación y verificación de paquete. Permitir futuras sectorización/carga parcial y actualizaciones localizadas sin imponerlas inicialmente ni alterar organización lógica; sectores técnicos no equivalen a niveles, superficies o regiones de combate. Límites determinados por investigación y mediciones específicas del destino.

**Inicial recomendado:** separación modelo editable/ejecución, precálculo, correspondencias, ocupación/disponibilidad dinámica, validación, medición de memoria y equivalencia funcional. Compresión, sectorización e incremental después.

**Pendientes:** binario, precisión, tamaños, compresión, navegación, memoria y rendimiento real.

### 7B-39 — Presupuestos y límites por plataforma
**Contrato (redacción propuesta aprobada):** El sistema permitirá establecer perfiles de capacidades, límites técnicos y presupuestos de recursos específicos para cada destino de ejecución.

El modelo espacial autoritativo no estará restringido universalmente por las capacidades particulares de una plataforma.

El editor podrá proporcionar estimaciones de consumo de memoria, almacenamiento, procesamiento y complejidad espacial durante la construcción de escenarios.

Se distinguirá entre límites físicos, límites técnicos comprobados y presupuestos recomendados.

Las estimaciones deberán diferenciarse de las mediciones efectivas obtenidas durante la exportación, la ejecución emulada y la ejecución en hardware real.

La evaluación podrá considerar tanto el tamaño total de los recursos como su utilización simultánea, sus dependencias y los picos de consumo.

Los límites técnicos y presupuestos deberán fundamentarse mediante investigaciones, pruebas y mediciones reproducibles.

El sistema podrá ofrecer diagnósticos y propuestas de optimización, sin alterar automáticamente las definiciones originales ni las reglas funcionales del escenario.

La exportación deberá impedirse cuando no puedan satisfacerse los requisitos obligatorios del destino seleccionado.

**Precisiones:** RAM, VRAM, memoria de sonido, procesamiento, renderizado, almacenamiento y carga son presupuestos diferenciados. Exceder recomendación puede advertir; incumplir requisito obligatorio bloquea exportación si no hay representación compatible. No eliminar pisos, superficies o personajes ni aumentar tamaño de casilla automáticamente. Carga parcial opcional futura. Perfiles Windows/Dreamcast independientes del modelo lógico. No implica desarrollar otros destinos ahora.

**Inicial recomendado:** perfil Dreamcast, contadores espaciales, estimaciones de memoria, medición de estructuras exportadas, diagnósticos, escenarios reproducibles, comparación estimación/medición y validación previa. Monitor avanzado y optimización asistida después.

**Pendientes:** instrumentación, mediciones en consola, presupuestos por subsistema, picos, tiempos y criterios de rendimiento. No fijar máximos ni FPS obligatorios.

### 7B-40 — Verificación y aceptación
**Contrato (redacción propuesta aprobada):** El desarrollo del modelo espacial deberá incorporar mecanismos de verificación funcional, integración, persistencia, regresión, exportación y rendimiento.

Las funcionalidades implementadas deberán mantener trazabilidad con las decisiones aprobadas y sus criterios de aceptación.

Se utilizarán escenarios reproducibles que permitan comprobar comportamientos normales, situaciones excepcionales, modificaciones dinámicas y recuperación de estados.

La verificación combinará pruebas automatizadas, comprobaciones manuales y pruebas específicas para los destinos de ejecución correspondientes.

Los resultados deberán distinguir entre funcionalidades aprobadas, documentadas, implementadas y verificadas, incluyendo implementaciones parciales y limitaciones conocidas.

Las pruebas deberán contemplar la conservación de las funcionalidades existentes y detectar regresiones introducidas por nuevas implementaciones.

Los resultados obtenidos en Windows, emuladores y hardware real deberán identificarse independientemente.

La aprobación de una etapa no implicará considerar implementadas o verificadas aquellas funcionalidades que permanezcan fuera de su alcance.

Los resultados, incidencias y limitaciones deberán documentarse mediante evidencia verificable.

**Precisiones:** suites unitarias, integración, persistencia, regresión, manuales, exportación, rendimiento y hardware real, agrupables por costo/alcance. Escenarios reproducibles: edificio multinivel, circuito vertical, criaturas grandes, plataformas móviles, despliegue, escenario dinámico persistente. Registrar versiones, herramientas, entorno, escenarios y resultados. Emulador no prueba rendimiento real. No exigir implementar las 40 decisiones durante etapa 7.

**Inicial recomendado:** matriz de 40 decisiones, criterios de aceptación, escenarios, CTest, persistencia/recuperación, regresión, guías manuales, informes y pruebas Dreamcast cuando exista implementación correspondiente.

**Pendientes:** suites definitivas, tolerancias, instrumentación, automatización gráfica y métricas cuantitativas.

## VI. Relaciones críticas y criterios de revisión

| Decisiones | Invariante a comprobar |
|---|---|
| 01–04, 35 | Generación no confunde identidad visual y espacial; regeneración no elimina referencias silenciosamente. |
| 05, 25, 28 | Huecos, exclusiones, volúmenes y permisos de paso son conceptos distintos. |
| 06, 09–12 | Nivel organizativo no determina altura; casilla geométrica no garantiza centro utilizable. |
| 13–14, 24 | Costo normal uniforme; diagonal configurable; transición especial con costo propio. |
| 15–17 | Patrón completo, ancla central, orientación lógica y apoyos compatibles. |
| 18–21 | Conexiones derivadas no sustituyen especiales explícitas; direcciones y condiciones independientes. |
| 07, 22–23 | Transporte conserva apoyo y posición local; restauración táctica requiere centro válido. |
| 24–25 | Trayectoria independiente de animación; validar recorrido salvo cambio directo y excepciones explícitas. |
| 26–27, 30–31 | Preparación, despliegue, región y participación no se confunden; no iniciar combate incompleto. |
| 28–29, 32 | Ocupación, reservas y actividad externa coordinadas sin interrupciones tácticas arbitrarias. |
| 33–35 | Autoría, derivados y partida separados; preservar referencias y recuperación. |
| 36–40 | Diagnóstico, simulación, exportación y rendimiento verificables sin modificar reglas silenciosamente. |

## VII. Alcance de implementación y autorización

Plan provisional: 7C superficies y persistencia; 7D cuadrícula y ocupación; 7E conexiones y transiciones; 7F prototipo de movimiento libre/táctico; 7G integración, regresión y rendimiento. No implica implementar combate completo, IA, animaciones, físicas ni exportación definitiva en etapa 7.

Antes de 7C, proponer y aprobar contratos técnicos de identidad/referencias de superficies, composición de transformaciones asociadas y evolución compatible del formato de escena. Preservar decisiones anteriores de catálogo, UUID, persistencia recuperable, bloqueo de escritura ante datos desconocidos y ausencia de migración automática. Las interrupciones de exploración deben respetar tipos, puntos y resultados explícitos ya aprobados; habilidades tácticas no se interrumpen durante ejecución.

## VIII. Control de procedencia y limitaciones

Este archivo es una reconstrucción funcional detallada basada en el contexto recuperado de las aprobaciones, no un original literal certificado. No se recuperó la transcripción íntegra de 7B-01–38; se preservaron las elecciones explícitas conocidas, particularmente 7B-12 y 7B-14 (A), 7B-15 (patrones excepcionales rectangulares/personalizados), 7B-04 (check de generación) y 7B-27 (despliegue manual configurable). Las redacciones de 7B-39 y 40 sí están disponibles en la conversación. Las etiquetas de alcance recomendado y pendientes no constituyen nuevas aprobaciones. Si surge diferencia con un mensaje original, prevalece la aprobación original y se corrige este archivo. La validación del autor puede ratificar esta consolidación como fuente normativa sin repetir toda la discusión funcional. Hasta entonces Codex debe permanecer en espera y no editar documentos oficiales. No se modificó el repositorio ni se ejecutaron pruebas del motor al elaborar este documento.
