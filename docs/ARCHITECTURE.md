# Arquitectura general

## 1. Propósito

Definir límites y responsabilidades para que el editor Windows, la validación de proyectos y los runtimes de destino puedan evolucionar sin acoplar el modelo de autoría a una API gráfica o al sistema operativo.

## 2. Principios

1. **Modelo neutral:** los datos de proyecto, escena, entidades y componentes no dependen de Qt, OpenGL, KallistiOS, KGL, PVR ni del hardware.
2. **Núcleo sin ventana:** lectura, modificación, validación y persistencia del modelo deben poder realizarse sin iniciar una ventana o renderer.
3. **Responsabilidades separadas:** modelo, persistencia, importación de recursos, herramientas de editor, sistemas de juego, validación de plataforma y renderers tienen límites explícitos.
4. **Autoría distinta de ejecución:** preferencias, selección y cámaras del editor quedan fuera de la exportación del videojuego (PE-07).
5. **Compatibilidad declarada:** cada destino declara capacidades y restricciones; validación/exportación informa incompatibilidades, conversiones y pérdidas.
6. **Extensión controlada:** tipos de componentes y recursos deben poder ampliarse sin convertir cada sistema consumidor en una lista cerrada de casos.

Los principios aprobados y el registro de los aspectos que siguen pendientes se mantienen en [Decisiones técnicas](TECHNICAL_DECISIONS.md). A-73–A-76 separan identidad, disponibilidad, integridad, compatibilidad y capacidad operativa, y requieren evaluar cada operación según sus requisitos. A-85–A-86 y A-88–A-92 precisan composición de validadores, contexto de compatibilidad, evaluación integral de exportación y trazabilidad de resultados. A-93–A-96 establecen el ciclo conceptual de operaciones, la autorización de un plan identificado, consistencia lógica/física y recuperación verificable. Las capacidades reales por plataforma aún requieren investigación.

## 3. Vista lógica propuesta

```text
Editor Windows
  ├─ herramientas de proyecto, escena e inspección
  ├─ viewport y cámara de edición
  └─ servicios de autoría
          │
          ▼
Modelo neutral ◄──► Persistencia y migraciones
    │     │
    │     ├────► Validación de proyecto y capacidades de destino
    │     ├────► Importación/gestión de recursos
    │     └────► Servicios de juego y ejecución
    │                  │
    ├────► Renderer Windows (API/capacidades por definir)
    └────► Renderer Dreamcast (API/capacidades por definir)
```

El diagrama representa límites conceptuales, no procesos, bibliotecas ni una decisión sobre lenguaje o estructura de código. Los renderers son independientes; la validación consulta las capacidades de cada plataforma. APIs y capacidades exactas siguen pendientes.

## 4. Responsabilidades

| Área | Responsabilidad | No debe asumir |
|---|---|---|
| Modelo de proyecto/escena | Identidad, propiedades, componentes, jerarquía y referencias | Tipos de Qt o recursos de GPU |
| Evaluación neutral de escena | Conservar la jerarquía completa de nodos; contener instancias explícitas de jerarquías importadas en entidades; evaluar transformaciones y resolver targets por contexto de instancia, además de referencias entre recursos, mallas y bindings | Confundir entidad, instancia importada, NodeDefinition y NodeInstance; fijar convenciones matemáticas aún pendientes o asumir capacidades de renderer |
| Persistencia | Leer, validar estructura, guardar, versionar y migrar datos | Que una escena requiera renderer |
| Editor | Interacción, inspector, jerarquía, viewport y metadatos de autoría | Ser dueño del formato de runtime |
| Interfaz lógica del catálogo | Buscar recursos por UUID/tipo, resolver referencias, consultar archivos, dependencias, subrecursos y sus correspondencias, disponibilidad, integridad y validación; diagnosticar capacidades por operación y preparar operaciones | Exponer decisiones del almacenamiento físico a escenas o componentes |
| Adaptador de almacenamiento del catálogo | Leer/escribir datos autoritativos en JSON modular versionado; preservar datos desconocidos o impedir una escritura insegura, permitiendo solo lectura segura cuando corresponda | Definir identidad o semántica de recursos |
| Resolución y validación | Resolver ubicaciones y referencias, comprobar archivos, integridad global y localizada, dependencias y compatibilidad por operación/destino; conservar diagnósticos específicos | Reparar o reasignar automáticamente por nombre o hash |
| Importadores/operaciones físicas | Incorporar, vincular, convertir y mover archivos; usar staging, journal y recuperación en operaciones multiarchivo | Publicar cambios parciales como operaciones completadas |
| Importadores y adaptadores de recursos | Importar jerarquías completas, conservar o registrar identidad y correspondencias, y reportar pérdidas o conversiones de animación según evidencia | Equiparar uno a uno Object/Mesh/Armature/Bone/Action con conceptos neutrales o tratar nombres/índices como identidad |
| Sistemas neutrales de animación y deformación | Evaluar clips con identidad persistente de targets de definición y resolverlos en la instancia importada concreta; mantener reproducción, pose y deformación mutable por instancia; consumir recursos compartidos sin modificarlos | Inferir compatibilidad de targets por nombre/índice; reasignar targets perdidos/ambiguos; fijar blending, looping, retargeting, algoritmos matemáticos o límites de plataforma aún no aprobados |
| Eventos y scripting | Coordinar ejecuciones, esperas, resultados y restricciones mediante operaciones autorizadas de los sistemas de juego | Sustituir las reglas del dominio o depender de las vistas de edición, Qt o un backend gráfico |
| Presentación narrativa | Componer texto, personajes, capas y medios a partir del estado de cada conversación | Ejecutar por su cuenta consecuencias de juego o duplicar el motor de A-133 |
| Audio | Gestionar reproducciones, mezcla y recursos temporales para todos los contextos y comunicar sus resultados | Confundir el recurso con un canal o inferir el fin audible a partir de los bytes leídos |
| Validador/exportador de destino | Calcular dependencias transitivas, resolver externos y comparar requisitos con capacidades declaradas | Producir paquete válido con dependencias obligatorias ausentes o dar por soportado algo solo porque funciona en Windows |
| Renderer Windows | Mostrar contenido mediante backend de Windows | Definir el modelo neutral |
| Runtime Dreamcast | Ejecutar contenido convertido/compatible en hardware objetivo | Depender de Qt u OpenGL |

Estas responsabilidades son objetivos de diseño; sus APIs y asignación a módulos están pendientes.

El flujo de importación separa la inspección de lectura de cualquier modificación del proyecto o catálogo. El alcance se declara como recurso individual, conjunto de recursos o escena completa; los elementos inspeccionados se clasifican conforme a identidad, función, relaciones y alcance autorizado. Reconocer un recurso existente no autoriza modificarlo, y evaluar dependencias precede la publicación. Para Blender/GLTF/GLB se inspeccionan las clases de elementos y relaciones relevantes sin exigir que cada una se convierta en recurso independiente. Los tratamientos posibles y límites siguen los contratos A-97–A-101; políticas de conversión, actualización, importación parcial y resolución permanecen abiertas.

La composición visual de escenarios 3D consume recursos del catálogo a través de instancias de escena. Una identidad de recurso puede ser compartida por múltiples instancias, cada una con transformación y estado propios, sin duplicar la identidad original. La autoría debe permitir seleccionar assets reutilizables, colocar, duplicar y organizar instancias, editar escenarios completos y reabrir la composición guardada. Esto enlaza catálogo, entidades/componentes, jerarquía y transformaciones del modelo neutral con la vista de edición; los renderers de Windows/OpenGL y Dreamcast consumen conceptos compartidos mediante adaptadores y capacidades propias. El esquema de instancias y la integración definitiva de las herramientas con el renderer siguen abiertos. El usuario señaló `Motor_rpg_3d` como antecedente de composición. La [revisión estática](#9-antecedentes-del-prototipo) se limita a eventos y movimiento.

Los sistemas de juego contemplan propiedades defensivas extensibles, vulnerabilidades independientes de resistencias e inmunidades, y evaluación separada del cálculo de daño y otros efectos. Combate, descubrimiento e investigación usan reglas configurables de proyecto conforme a A-102–A-118. A-119–A-131 extienden la arquitectura con recursos de habilidad reutilizables, aprendizaje/progreso por instancia, configuración global con excepciones, tienda compartida, ejecución no interrumpible, automatismos, y la misma interfaz general de habilidades para jugador, enemigos y NPC. Las restricciones de clase/forma afectan aprender o usar sin borrar aprendizajes; los contextos habilitan uso sin alterar valores de la definición. Los perfiles de IA pueden ser individuales o coordinados por grupos, con plantillas versionables independientes; no se incorpora memoria individual. La división entre autoría y runtime, neutralidad de plataforma y preservación de datos desconocidos se mantienen. Contratos físicos, fórmulas y algoritmos siguen abiertos en P-70–P-88.

El sistema neutral de misiones agrega definiciones como recursos independientes y progreso por instancia/partida. Misiones y objetivos se actualizan desde eventos, decisiones y resultados de diálogos/escenas narrativas; su evaluación no pertenece a Qt ni al renderer. El guardado restaura instancia, decisiones, resultados, recompensas pendientes e identidad de la versión de definición. El editor concentra catálogo de misiones, generación, plantillas, validación, simulación y depuración aisladas; estas herramientas no son dependencias del juego exportado. La interfaz de juego consume solo los datos y capacidades narrativas que el runtime destino soporte y que la exportación valide. Los detalles de contratos y restricciones aprobadas están en [Formato de proyecto, sistema de misiones](PROJECT_FORMAT.md#sistema-de-misiones-a-132); pendientes técnicos en P-89–P-94.

Las misiones referencian explícitamente los recursos del proyecto y se integran con eventos, diálogos/novela visual, personajes, objetos, inventario, decisiones y guardados. No se presupone que todo sistema de autoría esté disponible en Dreamcast. Las APIs neutrales, el formato de persistencia, la evaluación y la frontera exacta del subconjunto de runtime quedan pendientes de diseño; no se introducen navegación de objetivos, multijugador ni variaciones dinámicas de contenido.

La evaluación neutral usa la jerarquía completa de nodos como fuente de transformaciones; no deriva la jerarquía de la lista de joints ni convierte cada nodo en entidad de escena. Una `Entity` puede contener una `ImportedHierarchyInstance` conceptualmente distinta de la entidad, del recurso de definición y de sus `NodeDefinition`. Sigue pendiente determinar si la instancia requiere identificador persistente propio y en qué ámbito (P-28). Varias instancias pueden compartir una definición y mantener estados mutables independientes. `NodeInstance` es la resolución contextual de un nodo dentro de una instancia. Las contribuciones de transformación de entidad y raíz importada se conservan separadas y ambas participan en la evaluación final; orden y fórmula siguen pendientes. Los canales conservan identidad de target de definición y se resuelven por instancia. Identidad no implica compatibilidad con otra definición: se exige asociación explícita verificable y evidencia, con diagnósticos ante pérdida, duplicación o ambigüedad. `SkinDefinition` contextualiza roles joint con identidad conceptual `(SkinDefinitionIdentity, NodeDefinitionIdentity)`. PE-06 exige identidad persistente de los nodos de modelos importados. Siguen abiertos los detalles de representación de nodos y la identidad de `SkinDefinition` y `SkinBinding` (P-29 a P-31). `SkeletonResource` y `SkinBinding` siguen siendo conceptos separados, y las inverse-bind matrices pertenecen al binding concreto. Las reglas matemáticas, formatos y su implementación siguen pendientes.

Proyectos y catálogos tienen identidades persistentes independientes, cada una con ámbito de unicidad por clase (A-64/A-65). Un proyecto puede vincular varios catálogos y cada catálogo puede usarse desde varios proyectos; no existe catálogo principal obligatorio (A-66). Las referencias califican el recurso por tipo, catálogo responsable y UUID, agregando identidad compuesta y contexto del padre para subrecursos (A-67). Copia semántica, restauración, clonación, vinculación e importación conservan las semánticas distintas aprobadas en A-68. El vínculo conserva el UUID esperado aunque falten localizadores; la resolución consulta cada localizador y verifica la identidad declarada por el catálogo, sin sustituciones heurísticas (A-69–A-72). Los mecanismos físicos y operativos siguen abiertos en P-36-P-43.

### Autoridades y persistencia de autoría

El [diseño de A-138](PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) separa la persistencia del contexto gráfico. [6C](../INFORME_ETAPA6C.md) incorporó proyectos y catálogos, [6D](../INFORME_ETAPA6D.md) agregó escenas y [6E](../INFORME_ETAPA6E.md) comprobó recuperación y límites en Windows. Los ensayos de almacenamiento sin viewport usan adaptadores del prototipo. Las responsabilidades siguientes mantienen abierto el diseño definitivo.

| Responsable | Datos y operaciones |
|---|---|
| Proyecto neutral | Mantiene su identidad, configuración, escenas y vínculos explícitos. Comprueba la unicidad de escenas y entidades en todo el proyecto, incluso entre escenas distintas. |
| Escena | Conserva entidades, jerarquía, transformaciones, instancias y referencias calificadas. Si falta un catálogo, conserva las referencias de la [composición guardada](SCENE_MODEL.md#persistencia-de-escenas) durante la lectura segura. |
| Cada catálogo | Administra sus recursos, originales, dependencias, subrecursos, nodos de definición y correspondencias permanentes. Puede tener raíz interna o externa. El catálogo básico integrado es de solo lectura y se vincula explícitamente cuando se usa. |
| Persistencia y resolución | Interpreta los documentos versionados, verifica identidades y acceso, conserva lo desconocido y diagnostica referencias no resueltas. Reabrir recupera los datos permanentes sin activar una importación nueva. |
| Importadores y generadores | Preparan recursos y derivados. El importador copia originales y dependencias al catálogo. Los generadores respetan parámetros y versiones. Ambos conservan las identidades registradas al reconstruir cachés. |
| Editor y viewport | El editor distingue cambios en contenido o metadatos compartidos de preferencias locales y gestos temporales. El viewport consume representaciones de previsualización. Sus buffers y miniaturas carecen de autoridad sobre el catálogo. |
| Exportación | Resuelve las dependencias desde el modelo y los catálogos, valida y prepara representaciones específicas del destino. Excluye el estado exclusivo del editor. |

La posición física de un catálogo bajo la raíz del proyecto no concede permiso de escritura sobre él. Un proyecto editable puede usar una primitiva del catálogo básico o un recurso de un catálogo compartido de solo lectura. Si una operación además modifica el catálogo, requiere acceso de escritura en esa autoridad y coordinación con las demás.

### Sistema espacial en el modelo neutral

El [contrato de generación de A-143](#generación-táctica-de-a-143) precisa la parte de cuadrícula que corresponde a 7D.

El [contrato funcional de A-139](PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139) aplica a una [escena compartida](SCENE_MODEL.md#espacio-transitable-de-la-escena). El núcleo debe poder interpretar definiciones, evaluar apoyos y validar relaciones sin abrir un viewport ni depender de Qt, OpenGL, KOS, KGL o PVR. La distribución es conceptual. No elige bibliotecas, algoritmos de navegación, estructuras C++ ni un motor de físicas.

| Responsabilidad | Entrada, resultado y límite |
|---|---|
| Autoría y recursos | Inspector y viewport proponen geometría, muestran conflictos y registran operaciones confirmadas en el historial. Las plantillas referencian recursos calificados. La escena posee las superficies instanciadas. Una nueva malla no reemplaza la autoría espacial. |
| Evaluación espacial | Combina geometría, transformaciones y estado vigente para consultar apoyo, altura, restricciones de volumen y continuidad. Deriva casillas y accesos compatibles. Distingue destino inexistente, personaje incompatible y lugar temporalmente indisponible. Conserva evidencia de configuración y dependencias para invalidar derivados. |
| Personajes y movimiento | El personaje aporta dimensiones, capacidades, patrón, ancla y orientación lógica. El movimiento comprueba recorrido, dirección, costo, ocupación y reservas. El transporte actualiza la posición mundial sin cambiar la identidad del pasajero. El permiso de paso y la admisión de destino se consultan por separado. |
| Eventos y scripting (A-133) | Páginas, condiciones y zonas pueden cambiar accesos o solicitar encuentros. Las rutas D-46 a D-51 usan las mismas definiciones. D-21 a D-23 y D-27 rigen conflictos, cancelación, restricciones y contingencias. Una prioridad no concede un punto de interrupción nuevo. |
| Habilidades e IA (A-119 a A-131) | Jugador, aliados y enemigos comparten las comprobaciones espaciales. La IA consulta alternativas admisibles antes de planificar y revalida al ejecutar. Las habilidades conservan costos, efectos y contextos propios. Cada ejecución iniciada termina en ambos modos. Una huella grande no multiplica ataques ni acciones adicionales. |
| Combate | El encuentro decide participantes, regiones y colocación. Coordina acciones previas y reservas, valida de forma conjunta y solo inicia turnos e IA táctica tras confirmar. Los cambios de bando, refuerzos y actividad externa se coordinan en momentos compatibles. El cierre entrega a eventos un resultado único, sin turnos posteriores ni liberación de bloqueos ajenos. |
| Animación y audio (A-137) | La trayectoria lógica establece desplazamiento y apoyo. Las fases sincronizan animación, eventos y sonido. AU-09 y AU-10 consultan el contacto real y los marcadores de cada instancia. El dibujo, el sonido y la cámara no deciden impactos ni transitabilidad. AU-15 conserva su política de continuidad. |
| Interfaces y controles (A-135 y A-136) | El contexto interpreta dirección y foco. El cursor muestra candidatos y causas de rechazo. La confirmación de despliegue no debe activar también una orden del primer turno. IN-05, IN-08 e IN-09 coordinan entradas mantenidas, restricciones propias y orientación. |
| Tiempo y partida | La suspensión de una entidad preserva su estado y puede mantener animación visual. Solo la pausa global detiene los plazos de A-132. D-28 a D-30 y D-44 coordinan restauración, temporizadores, versiones y resultados pendientes sin repetir efectos. |
| Persistencia y diagnósticos | A-138 conserva definiciones, vínculos, ediciones y excepciones. A-73 a A-96 exigen verificar operación, alcance y vigencia, conservar información desconocida o impedir escrituras inseguras y presentar impacto antes de una corrección explícita. La simulación opera sobre estado aislado. |
| Exportación | Validar el cierre de dependencias y capacidades del destino, preparar datos compactos y verificar el paquete y sus correspondencias. El runtime actualiza lo dinámico sin consumir el catálogo de autoría. Las mediciones distinguen estimación, exportación, Windows, emulador y hardware real. |

El [antecedente de combate](#14-antecedentes-espaciales-y-de-combate) fundamenta casos de regresión. Los [contratos técnicos aprobados](TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c) distribuyen las responsabilidades siguientes para la autoría de 7C y la ejecución futura.

| Contrato | Responsabilidad y frontera |
|---|---|
| A-140 | La escena posee las superficies y el proyecto comprueba la unicidad de sus UUID entre escenas. La resolución verifica clase y contexto. Editor, generador, duplicación, historial y almacenamiento comparten las mismas reglas de identidad e impacto. |
| A-141 | El modelo neutral evalúa el apoyo desde el espacio de escena o el local de la entidad. El generador distingue la transformación de la fuente importada de la evaluación posterior del apoyo. Un cambio jerárquico exige reevaluación y diagnóstico. El viewport solo presenta el resultado. |
| A-142 | El adaptador de persistencia distingue lectura v1, lectura v2 y actualización autorizada. La administración de proyectos comprueba el conjunto mixto. El guardado recuperable de A-138 protege el contenido anterior, verifica la publicación y conserva evidencia ante incertidumbre. |

La [evolución del documento](PROJECT_FORMAT.md#contratos-espaciales-de-escena) no cambia el contrato de partida ni el formato de exportación. El [ensayo con el lector 6E](../resultados7C/lector6E.txt) cubre una copia v2 generada por 7C.

### Eventos y scripting en el modelo neutral

El [contrato funcional A-133](PROJECT_FORMAT.md#eventos-y-scripting-a-133) distribuye responsabilidades entre autoría, servicios de juego y destino. Los detalles técnicos se registran en [P-95 a P-107](TECHNICAL_DECISIONS.md#aspectos-pendientes).

- **Autoría.** Las vistas visual y textual editan una misma lógica y comparten el catálogo de instrucciones de la API. La sección de eventos, scripts, funciones y rutas usa la autoridad de identidad del catálogo de recursos. El editor concentra también la línea de tiempo, la edición espacial y las pruebas aisladas. Los cambios de un futuro asistente externo para Codex pasan por la misma validación que cualquier edición externa.
- **Ejecución.** Un motor común coordina las acciones a través de los sistemas responsables. El modelo distingue definición compartida, estado de cada vinculación y estado temporal de cada ejecución. El guardado por partida debe poder reanudar estas últimas con su versión y sus restricciones, sin repetir efectos. Esta continuidad es independiente de la recuperación de escrituras de autoría.
- **Narrativa y misiones.** El motor mantiene el orden determinista de las ocurrencias de A-132. El enlace de esas ocurrencias con ejecuciones, resultados y actualizaciones directas desde diálogos y escenas sigue pendiente en P-89, P-91, P-96 y P-114. Una misión conserva el control de cómo computa el progreso de cada objetivo.
- **Escena y movimiento.** [Páginas, zonas, rutas y cámaras](SCENE_MODEL.md#eventos-en-la-escena) operan sobre el escenario compartido por exploración y combate. Se evaluará qué servicios de movimiento y búsqueda de caminos pueden compartir scripts, IA y ambos modos de juego sin modificar las reglas de cada uno ni la resolución íntegra de habilidades de A-120.
- **Destino.** Se valida el subconjunto ejecutable y sus dependencias por plataforma. Dreamcast no consume el catálogo de autoría ni requiere editores, depurador integrado o IA de generación de scripts. La instrumentación selectiva de compilaciones de prueba requiere mediciones en consola real (P-107).

### Presentación narrativa y servicios de juego

La [referencia funcional de A-134](PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134) se aplica a las tres modalidades de presentación. La [composición de la escena](SCENE_MODEL.md#presentación-narrativa-en-la-escena) determina qué se muestra. El único motor de A-133 coordina la ejecución y solicita al dominio las operaciones que cambian la partida.

| Responsabilidad | Integración |
|---|---|
| Definición y estado | El catálogo resuelve diálogos y recursos por tipo, catálogo responsable y UUID. Cada vinculación identifica el contexto de uso, por ejemplo una escena o una entidad. La ejecución conserva su versión, punto de lectura, opciones y presentación por instancia. La identidad del interlocutor se mantiene aunque cambie su apariencia o nombre visible. |
| Invocaciones y flujo | D-12 a D-15 coordinan llamadas, resultados y esperas. D-16 a D-20 aportan el scripting común, sus estructuras de control, funciones y protecciones. Esperar el fin de una conversación y elegir una respuesta son operaciones distintas. El vencimiento de una espera de script no resuelve una elección. |
| Cambios en el juego | El dominio evalúa condiciones, inventario, decisiones y consecuencias. Una respuesta puede actualizar directamente un objetivo de A-132 sin un evento intermedio de autoría. Se conservan los ámbitos de las decisiones explícitas e implícitas y el orden determinista de los acontecimientos. Dibujar de nuevo una página no vuelve a producir el acontecimiento. |
| Control y cinematografía | D-21 a D-23 gobiernan concurrencia, conflictos, cancelación y restricciones del jugador. D-24 a D-26 coordinan cámaras y pistas. La omisión conserva el estado final y los efectos necesarios sin duplicarlos ni liberar restricciones de otras ejecuciones. Se mantienen las reglas de movimiento y combate, incluida A-120. |
| Continuidad | D-27 a D-30 gobiernan errores, guardado, cambios de escena y pausa. D-44 y D-45 se aplican a versiones y dependencias de las ejecuciones conservadas. El registro de lectura o de desbloqueos por perfil no comparte el progreso de misiones entre partidas. |
| Autoría y aislamiento | El grafo, la composición, la línea de tiempo y las vistas de script comparten operaciones del modelo neutral, independientes de Qt y del backend. D-39 y D-40 extienden las pruebas aisladas de A-132. D-41 a D-43 establecen una API común y la validación de toda edición externa, incluida la del futuro asistente para Codex. Consultar el historial, reproducir desde la galería o simular una conversación deja intactas las partidas reales. |
| Destino | D-53 y D-54 integran diagnóstico y validación por plataforma. Se separan el contenido ejecutable y los datos de autoría, como posiciones de nodos del editor y casos de prueba. Los adaptadores de presentación y audio dependen de las capacidades verificadas del destino. |

Los cambios de autoría respetan la compatibilidad y las reglas de operaciones recuperables. Se bloquean las escrituras que puedan perder datos desconocidos. Si la lectura es segura, el contenido puede abrirse en modo de solo lectura. Abrirlo no inicia migraciones. Los [pendientes de A-134](TECHNICAL_DECISIONS.md#aspectos-pendientes) complementan P-89 a P-107 sin fijar la representación de ejecución.

### Interfaces y servicios de juego

El [diseño funcional de A-135](PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) distribuye el trabajo entre las responsabilidades existentes. Los límites siguientes permiten probar la lógica sin una ventana y evaluar la presentación por destino.

| Responsabilidad | Alcance previsto |
|---|---|
| Autoría en Windows | Componer, vincular, previsualizar y depurar en la aplicación principal. Compartir catálogo, inspector, edición de eventos y línea de tiempo. Aplicar las [operaciones recuperables](#operaciones-recuperables) al modificar contenido y aislar las simulaciones de las partidas. |
| Modelo neutral | Describir componentes, distribución, estilos, plantillas, funciones asignadas, condiciones, referencias y acciones lógicas. Separar definición, versión, parámetros y estado de instancia. El modelo no requiere tipos de Qt, recursos gráficos de una plataforma ni dispositivos concretos. |
| Runtime | Resolver las variantes de contexto y mantener capas, estados, foco, historial y resultados. Usar el motor de A-133 para scripts, esperas, cancelación y errores. Dreamcast recibirá el subconjunto exportado que pueda validarse con sus dependencias. |
| Presentación | Resolver [espacios y cámaras](SCENE_MODEL.md#interfaces-y-hud-en-la-escena) y representar los valores autorizados. Compartir con A-134 estilos, texto, fuentes, localización y presentación narrativa, y con los sistemas comunes animación y audio. Cada renderizador declara sus propias capacidades. |
| Controles | El sistema de controles traduce la asignación física en acciones lógicas e informa los iconos correspondientes. La interfaz gestiona navegación y foco. El orden de dibujo por sí solo no decide quién recibe una acción ni si avanza el juego. |
| Sistemas de juego | Exponer datos según contexto y conocimiento del jugador. Validar y ejecutar acciones con el estado vigente. Inventario, combate y misiones mantienen sus reglas aunque cambie la vista, se repita un aviso o se cierre el menú. |

Por ejemplo, al [presentar un objeto durante una conversación](PROJECT_FORMAT.md#n-22-presentación-de-objetos), la interfaz puede devolver una selección o una cancelación. El invocador continúa según el resultado. Inventario comprueba la disponibilidad actual y la narrativa resuelve la respuesta. Volver a la conversación respeta las restricciones de otros eventos y el punto de lectura. La espera no elige por el jugador. Las cuestiones de concurrencia, transición y validación se coordinan en P-98, P-99, P-114 y P-125 a P-127.

### Controles y sistemas de juego

El [contrato funcional de A-136](PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136) centraliza la entrada del jugador. El siguiente flujo describe responsabilidades. El orden técnico exacto de evaluación, los algoritmos, las clases y las estructuras binarias quedan abiertos.

**Dispositivos físicos → lectura de entradas → procesamiento digital y analógico → asignaciones y perfiles → acciones lógicas → contextos, prioridades, consumo y bloqueos → sistemas consumidores.**

| Responsabilidad | Integración |
|---|---|
| Estado físico | La lectura depende de la plataforma. El sistema central gestiona disponibilidad, cambios de conexión y valores de los controles. Consumir una entrada conserva el estado físico. Neutralizar un dispositivo desconectado evita generar una liberación involuntaria. |
| Intención del jugador | El modelo neutral relaciona controles y acciones con el perfil y el contexto. Distingue activación, continuidad al cambiar de contexto y entrega a cada consumidor. Las asignaciones vigentes alimentan los indicadores de UI-17. |
| Ejecución de las acciones de juego | [Exploración y combate táctico](SCENE_MODEL.md#controles-y-entidades-en-la-escena) interpretan solicitudes de movimiento, selección e interacción. Personajes y habilidades conservan requisitos, costos, límites y reglas de ejecución. Un contexto de entrada activo no habilita por sí solo el uso de una habilidad en A-127. |
| Eventos y scripting | El motor de A-133 consulta acciones, gestiona esperas y puede solicitar cambios de contexto, prioridad y bloqueos. Las restricciones de D-23 conservan su responsable. Los conflictos entre ejecuciones de D-21 y el orden de acontecimientos de A-132 se resuelven en sus respectivos sistemas. |
| Narrativa e interfaces | El sistema narrativo (A-134) decide cómo avanzar según la página, las elecciones pendientes y los permisos de omisión. La interfaz (A-135) controla la navegación, el foco y su propio estado. La prioridad de entrada se coordina con las capas interactivas sin deducirse de la visibilidad ni del orden de dibujo. |
| Autoría y destino | Los editores de Windows comparten definiciones y dependencias del catálogo, simulación aislada, pruebas y diagnósticos. Las preferencias persistentes del jugador y el estado de ejecución se mantienen separados de las definiciones. La exportación valida las acciones y los controles necesarios para el destino sin trasladar el catálogo de autoría al runtime. |

Por ejemplo, al confirmar una selección del inventario durante un diálogo (N-22), el inventario puede consumir la entrada. El invocador recibirá el resultado de la selección según UI-15. Si recupera el foco con el control aún presionado, la transición puede exigir liberarlo y volver a pulsarlo antes de avanzar el texto. El resultado, el consumo de la entrada y la prevención de una nueva activación son tres cuestiones distintas (P-125, P-126, P-135, P-136 y P-140).

### Audio y servicios de juego

El [diseño funcional de A-137](PROJECT_FORMAT.md#sistema-de-audio-a-137) separa las responsabilidades que deben coordinarse cualquiera sea la alternativa técnica. Se podrá probar la lógica de solicitudes, prioridades y esperas sin abrir un dispositivo de sonido. La evaluación audible requiere la salida del destino.

| Responsabilidad | Alcance |
|---|---|
| Catálogo, autoría y exportación | Conservar originales, identidades, relaciones y versiones. Preparar derivados por plataforma, comprobar su vigencia y diagnosticar pérdidas. Integrar la forma de onda, las regiones, la mezcla y la simulación aislada con las herramientas comunes. Dreamcast consume los datos exportados. |
| Servicios de juego | Resolver contextos musicales, ambientes, preferencias, emisores y políticas de duración. La [escena](SCENE_MODEL.md#audio-en-la-escena) aporta transformaciones, orientación y contacto. El dominio resuelve los resultados que se presentan. |
| Eventos y presentación | El motor de A-133 solicita operaciones y recibe resultados por instancia. Comparte relojes y pistas con animación, narrativa, video e interfaces. Coordina pausas, omisión y continuación sin repetir consecuencias. |
| Gestión de reproducciones | Distinguir definición, emisor, instancia, datos compartidos y asignaciones temporales. Coordinar ganancias y transiciones, admisión y desplazamiento, referencias activas, fallos, liberación y fin efectivo. |
| Adaptación al destino | Traducir las solicitudes a capacidades comprobadas. Coordinar bajo un propietario común el *streaming*, los canales y el apagado. Distinguir posición solicitada, datos leídos o entregados, cursor observado y salida audible. Registrar qué se midió y con qué precisión. |

Por ejemplo, al avanzar un diálogo antes del fin de la voz podrá quedar un fundido en curso. Si al mismo tiempo se cierra un menú, se liberarán solo sus restricciones. La siguiente intervención tendrá otra reproducción aunque reutilice la grabación. Ni un identificador físico reciclado ni el vencimiento de una espera acreditan que haya terminado la voz anterior. Los [pendientes P-143 a P-153](TECHNICAL_DECISIONS.md#aspectos-pendientes) incluyen el contrato de ese retorno y la comparación de transportes.

## 5. Catálogo lógico de recursos

El catálogo es una interfaz lógica autoritativa del editor, separada del mecanismo físico de almacenamiento. El adaptador inicial utilizará JSON modular (PE-02). Escenas, entidades y componentes dependen del contrato de la interfaz. Un futuro índice regenerable carecería de autoridad sobre las identidades. La interfaz debe permitir buscar recursos por UUID y tipo dentro del catálogo responsable, resolver referencias calificadas con contexto explícito (A-62/A-67), consultar ubicación/disponibilidad, dependencias directas y transitivas, subrecursos, integridad, validación y compatibilidad con Dreamcast; también registrar/actualizar recursos, gestionar vínculos externos, registrar derivados con procedencia y preparar, validar y confirmar eliminaciones.

Cada entrada representa la identidad de un recurso, no necesariamente un archivo. Los archivos asociados que lo componen tienen roles y pueden verificarse individualmente (existencia, tamaño y SHA-256 cuando corresponda). Las dependencias directas declaradas son autoritativas; las transitivas se calculan. Las referencias desde escenas/componentes y las relaciones informativas o de procedencia son relaciones distintas. Resultados calculados/cacheados se distinguen de datos autoritativos y señalan cuando no pudieron verificarse. Consultar no modifica datos autoritativos.

La identidad lógica de un subrecurso se compone de `(parentResourceUuid, subresourceUuid)` y el catálogo es su autoridad (A-28/A-37). Los UUID se validan por clase y ámbito (A-60): escenas y entidades son únicas dentro del proyecto (A-27/A-61), y los recursos dentro del catálogo que los administra (A-62). No se exige unicidad global de `subresourceUuid`. Blender, GLTF y GLB son representaciones técnicas, nunca autoridades de identidad. El registro de correspondencias entre identidades lógicas y representaciones forma parte del mecanismo normal del catálogo, con relaciones de cardinalidad flexible: una identidad puede tener varias representaciones, una representación puede derivar de varias identidades y puede no haber contraparte directa. Este contrato lógico no depende del backend físico del catálogo.

Los índices GLTF, nombres, rutas y referencias internas pueden localizar elementos solo dentro de la representación concreta inspeccionada; no son identidad persistente. Los objetos consumidores (por ejemplo, entidades que usan una Action, Image o Material) mantienen identidad separada del recurso y no alteran su identidad al cambiar la asignación. UUID coincidentes entre clases o ámbitos independientes no son por sí solos colisión; la autoridad que valida no amplía el ámbito (A-60). Los catálogos se seleccionan mediante vínculos explícitos del proyecto, sin búsqueda implícita entre ellos. La identidad del catálogo no es su localizador físico (A-65/A-66).

Custom Properties de Blender y `extras` GLTF/GLB pueden transportar UUID, pero se validan en formato, ámbito, unicidad y procedencia. La ausencia de UUID transportado no autoriza a inventar correspondencias. Las colisiones se determinan dentro de clase y ámbito, se diagnostican y no se resuelven automáticamente por heurísticas. Copias, importaciones e integraciones usan correspondencias explícitas tipadas y contextualizadas de origen/destino; solo se actualizan referencias dirigidas al objeto afectado. Evidencia insuficiente o ambigua deja el conflicto sin resolver con diagnóstico (A-63). Se distinguen estados como identidad embebida y verificada, recuperada por correspondencia, asignada localmente, confirmada por el usuario, duplicada, ambigua y perdida/no verificable; no se fija aquí un enum.

Las correspondencias deben poder conservar evidencia de procedencia, herramienta y versión, representación inspeccionada, localizadores contextualizados, huellas, fundamento de asociación y conflictos. Un hash identifica una representación o archivo concreto, pero no demuestra equivalencia semántica. El registro debe poder expresar linaje ante copias, divisiones, fusiones, reemplazos y transformaciones estructurales; conservar un UUID no prueba continuidad semántica. La decisión de continuidad queda abierta. Solo los elementos cuya utilidad de autoría, edición, reutilización o runtime lo justifique serán subrecursos visibles; nodos, samplers, canales, primitives y accessors no se exponen automáticamente.

La arquitectura distingue almacenamiento (interno/externo vinculado), identidad/resolución (A-69–A-72), disponibilidad, integridad global y localizada, validación, compatibilidad por operación/destino y capacidad operativa/acceso (A-73–A-76). Ningún resultado determina automáticamente los demás: identidad coincidente no garantiza integridad ni compatibilidad, y falta de escritura no invalida el catálogo. Los diagnósticos identifican dimensión y alcance. Un problema localizado conserva identidad y referencias del elemento afectado; otros recursos solo se utilizan si su independencia y seguridad pueden verificarse. La naturaleza derivada y su procedencia son información aparte. Referencias rotas, dependencias ausentes, ciclos relevantes, recursos compartidos y posibles recursos sin uso se expresan como diagnósticos del grafo cuando corresponda. Los ciclos se evalúan según la semántica del tipo de dependencia.

El editor determina por separado si puede consultar, editar metadatos, modificar recursos, importar, eliminar, exportar o guardar. Cada operación comprueba identidad, acceso, integridad, compatibilidad, dependencias y preservación pertinentes. Una dependencia faltante se conserva y se informa, bloqueando solo las operaciones que la requieran. Un catálogo válido sin permisos de escritura puede abrirse en solo lectura. Un esquema futuro admite lectura solo si está es segura; escrituras que no garanticen preservar estructuras desconocidas se bloquean y no se migra automáticamente al abrir. Estos son contratos de A-73–A-76; metodología de integridad, diagnósticos y matriz de capacidades siguen pendientes en P-44–P-47.

La resolución, migración, validación y operaciones físicas son responsabilidades conceptualmente separadas. Un SHA-256 puede registrarse por archivo; un manifiesto determinista opcional puede resumir archivos y roles de un recurso compuesto, sin sustituir sus hashes individuales. La política y frecuencia de verificación siguen pendientes. No hay reparación ni remapeo automático por nombre, ruta, índice, hash, contenido, similitud o localizador técnico (A-34/A-63). Las posibles vinculaciones o reparaciones se presentan al usuario para confirmación.

### Diagnósticos y validación

Los diagnósticos son observaciones no propietarias: no modifican el objeto ni toman posesión de sus datos. Pueden originarse en el catálogo, proyecto, escena, entidad, componente, recurso, subrecurso, importador o exportador. Cuando corresponda incluyen identidad de ocurrencia, código, severidad, subsistema, objetivo, descripción, causa técnica disponible, consecuencia, contexto y acciones seguras. Su alcance es localizado; dependencias y operaciones afectadas determinan el impacto y sus consecuencias. Severidad e impacto operativo son independientes: cada diagnóstico comunica las operaciones afectadas y las que siguen disponibles, sin bloquear automáticamente el proyecto (A-77–A-79, A-76).

La validación ordinaria no modifica archivos ni datos inspeccionados y no realiza reparaciones, migraciones ni normalizaciones implícitas o silenciosas. Las correcciones son operaciones explícitas separadas, con precondiciones verificadas; las que modifican varios archivos usan staging/journal recuperable y validación previa. Si no se puede garantizar seguridad o preservar datos desconocidos, se informa y se bloquea la escritura (A-80, A-75). Cada ocurrencia tiene identidad temporal propia, con correlación estable opcional entre ejecuciones; no es un UUID de recurso ni se convierte automáticamente en recurso persistente (A-81). Relaciones causales, dependencia, agrupación e impacto no fusionan diagnósticos. Los derivados conservan una o varias causas, se presentan como consecuencias y se reevalúan cuando estas cambian; persisten mientras quede alguna causa activa. Los resúmenes de interfaz mantienen acceso a cada diagnóstico individual (A-82/A-83).

Los resultados distinguen Válido, Inválido, Incompleto, No evaluable y No aplicable. Un resultado incompleto no equivale a éxito: conserva hallazgos verificados e informa qué quedó sin comprobar y por qué. La ausencia de evidencia no se convierte en hallazgo (A-84). El esquema de datos, códigos, correlación e historial, relaciones causales, visualización, impacto detallado, comportamiento incompleto y precondiciones/catálogo de correcciones siguen abiertos en P-45, P-47–P-53 y P-48.

Cada validador representa una responsabilidad identificable, declara entradas, alcance, dependencias y resultados, puede ejecutarse individualmente o componerse, y no duplica comprobaciones ajenas. No modifica los datos que inspecciona. La composición y los resúmenes globales conservan resultados, diagnósticos y procedencia individuales. Los validadores se organizan mediante dependencias explícitas, sin exigir una secuencia lineal; entradas requeridas ausentes se expresan como incompletas o no evaluables según corresponda (A-85, A-89).

La compatibilidad se evalúa para una plataforma y operación concretas. Las restricciones Dreamcast no limitan la edición general; los diagnósticos identifican plataforma, operación y elemento afectado cuando corresponda. Se distinguen capacidades requeridas de disponibles, y la falta de información se expresa como no evaluable o incompleta, no como incompatibilidad supuesta. Los perfiles configurables de A-91 aplican este contexto (A-86).

Los resultados anteriores solo se reutilizan si se demuestra que objetos inspeccionados, dependencias, reglas, versión del validador y configuración siguen siendo válidos. Los cambios alcanzan los resultados afectados; ante incertidumbre se reevalúan en vez de reutilizarlos. El resultado reutilizado conserva procedencia de su ejecución anterior. Nombres, rutas y fechas de modificación no demuestran equivalencia por sí solos (A-90).

Los perfiles rápida, completa y exportación son configuraciones del mismo sistema. Cada ejecución declara qué comprobaciones realizó, omitió o no pudo realizar; rápida no equivale a completa y no se omiten silenciosamente requisitos obligatorios de exportación. Se conserva la trazabilidad de la configuración personalizada (A-91).

La validación de exportación cubre el conjunto de recursos y dependencias requerido por el resultado solicitado, identifica requisitos obligatorios, evalúa el destino y las capacidades del runtime, y diagnostica conversiones, pérdidas y características no soportadas con vínculo al elemento y operación. Declara el alcance evaluado y lo excluido. La falta de un requisito obligatorio impide declarar válida la exportación. Validar, generar el paquete y verificarlo son operaciones distintas; la verificación técnica y una posible segunda validación siguen pendientes (A-88, P-60). La política de aprobación de conversiones y configuración de pérdidas permanece abierta en P-58/P-59.

Cada ejecución queda asociada a un estado identificable de los datos y conserva contexto de proyecto, catálogos, revisiones o huellas relevantes, validadores, configuración, plataforma y tiempo. Los cambios ocurridos durante la evaluación afectan los resultados correspondientes; una combinación de estados incompatibles no se presenta como completa y consistente. Los resultados que ya no representan el estado actual se identifican como desactualizados. Los parciales pueden conservarse para objetos sin cambios si su validez sigue demostrada. La validación no modifica datos ni impone bloqueos innecesarios (A-92). El mecanismo concreto de consistencia y otros detalles permanecen pendientes en P-54–P-57.

### Operaciones recuperables

Cada proyecto y catálogo permite un escritor y múltiples lectores. La coordinación comprueba la autoridad localizada, los permisos, la exclusividad efectiva y las modificaciones externas. La igualdad de UUID entre ubicaciones no acredita sincronización. Antes de recuperar acceso de escritura se revisan las operaciones pendientes. La mera presencia o antigüedad de un archivo de bloqueo resulta insuficiente para decidir.

Desde la primera escritura de 6C se aplica el [ciclo de PE-10](PROJECT_FORMAT.md#pe-10-integridad-y-recuperación). Si el resultado conjunto de varias autoridades no puede recuperarse de forma consistente, se rechaza el plan antes de modificar datos autoritativos. La sustitución atómica de archivos individuales no acredita durabilidad ni transacción multiarchivo. Si la evidencia es ambigua, se conserva y se bloquean las escrituras afectadas.

Toda operación que afecte varios archivos o el catálogo usa staging y un journal persistente con tipo e ID, recursos, ubicaciones anterior/nueva, archivos, tamaños y hashes esperados, etapas, estado de publicación y diagnósticos/decisiones pendientes. Antes de publicar se verifican archivos, referencias y dependencias afectadas. La operación solo se completa cuando archivos y catálogo son consistentes. Para reemplazos se mantiene snapshot recuperable de lo anterior hasta verificar el resultado. La recuperación tras interrupciones (incluidos permisos, disco lleno, bloqueos o cambios inesperados de origen) es automática únicamente si el resultado no es ambiguo; de lo contrario requiere intervención. Antes de eliminar se evalúan referencias directas e indirectas y se bloquea o exige resolver explícitamente el impacto.

El ciclo de una operación puede distinguir solicitud, preparación, evaluación de precondiciones/conflictos, autorización, aplicación, publicación y resultado final, según su naturaleza. Preparar no ejecuta; confirmar autoriza el plan concreto, y las precondiciones vuelven a comprobarse antes de aplicar. La identidad de la operación y su registro lógico identifican tipo, alcance, entradas, dependencias, efectos previstos, estado/progreso, resultado y evidencia pertinente, separados de las identidades de los objetos afectados. Una modificación relevante del plan requiere reevaluación y nueva autorización cuando corresponda (A-93/A-94). La coordinación protege la consistencia lógica del alcance mientras se comprueba por separado la consistencia física de archivos/datos publicados (A-95). Un fallo no equivale a éxito: la evidencia persistente informa qué etapas y cambios se completaron y qué queda pendiente; el estado incierto permanece explícito hasta resolución segura. Rollback y roll-forward son estrategias conceptuales posibles, no una política universal (A-96). La forma del registro y journal, estrategias por operación, confirmación, escrituras entre catálogos, publicación y retención siguen abiertas en P-61–P-69.

## 6. Flujo conceptual

1. Abrir manifiesto y comprobar versión/identidad.
2. Resolver referencias calificadas conservando tipo, catálogo responsable, UUID y, para subrecursos, `(parentResourceUuid, subresourceUuid)` con contexto del catálogo padre (A-60/A-62/A-67). El catálogo se determina por vínculos explícitos, no por búsqueda entre catálogos. Identidad y localizador físico son datos separados.
3. Validar estructura, tipos, jerarquía y recursos ausentes.
4. Presentar/editar mediante servicios neutrales y herramientas del editor.
5. Para previsualizar o exportar, consultar capacidades del destino y reportar problemas. La exportación identifica recursos raíz usados, resuelve UUID y cierre transitivo, resuelve o incorpora externos, comprueba existencia/integridad/formato y capacidades Dreamcast, ejecuta conversiones, genera un manifiesto de runtime y verifica el paquete final. Dependencias obligatorias ausentes o conversiones fallidas invalidan el paquete.
6. Convertir recursos mediante importadores/adaptadores explícitos. Todo remapeo por copia, importación o integración usa correspondencias explícitas/contextuales; conflictos ambiguos permanecen sin resolver y se diagnostican (A-63). Un catálogo externo conserva su autoridad. La importación inicial copia los originales al catálogo incluso si este es externo al proyecto. Vincular directamente la fuente sin copiarla queda pendiente. Reparaciones por hash y fusiones por contenido requieren confirmación.

## 7. Límites técnicos que requieren diseño

- Esquema de componentes extensible, validación de propiedades desconocidas y compatibilidad entre versiones.
- Esquemas JSON, manifiestos auxiliares, distribución concreta, frecuencia de hashes, rendimiento y control de conflictos bajo PE-02, PE-04 y PE-09.
- Identidad persistente propia y ámbito de `ImportedHierarchyInstance`, representación de la identidad de nodos importados y tratamiento de `SkinDefinition` y `SkinBinding` (P-28 a P-31). Los mecanismos operativos de proyecto y catálogo quedan abiertos en P-36 a P-43.
- La investigación experimental inicial y complementaria de identidad Blender/GLTF/GLB está documentada; faltan pruebas adicionales de operaciones estructurales, terceros y versiones. El diseño físico del registro de correspondencias y su integración con el catálogo siguen pendientes.
- Detalles de staging/journal/recuperación y su interacción con edición concurrente.
- Matrices, orden de composición y conversiones de unidades y ejes de importación y de cada backend respecto de la convención neutral aprobada en A-16.
- Modelo de capacidades del destino y severidad de diagnósticos; la validación contextual está aprobada (A-86), el catálogo concreto de capacidades sigue pendiente.
- Granularidad de integridad, estados/diagnósticos parciales, criterios de lectura segura de esquemas futuros y matriz detallada de capacidades por operación siguen pendientes en P-44–P-47; reparación explícita recuperable sigue pendiente en P-48. Los detalles de A-77–A-84 permanecen abiertos en P-45 y P-47–P-53.
- Pipeline Blender → formato intermedio → runtime, incluyendo materiales, esqueletos, pesos y animaciones.
- Contratos y pruebas de jerarquía completa, instancias importadas, identidades/resolución contextual de nodos y targets, compatibilidad explícita de clips, roles de joint, multiplicidad de mallas y bindings, curvas e interpolaciones, y estado por instancia; las decisiones semánticas están aprobadas, pero cobertura de importadores e implementación no están demostradas.
- Evaluación de transforms y skinning, incluyendo validación matemática de fórmulas candidatas, espacios y convenciones de matrices.
- Render mixto 2D/3D y diferencias entre la previsualización OpenGL y PVR.

## 8. Riesgos arquitectónicos

- **Falsa portabilidad:** que el renderer Windows muestre efectos sin equivalente Dreamcast. Mitigación: perfiles/capacidades de destino y pruebas sobre hardware o emulador pertinente.
- **Complejidad prematura del ECS:** diseñar extensibilidad genérica sin conocer serialización, inspección y necesidades reales. Mitigación: fijar contratos pequeños y validar con escenarios representativos.
- **Pérdida de datos en conversiones:** los formatos de destino pueden reducir materiales o animaciones. Mitigación: reportes explícitos y pruebas de ida/salida con recursos de referencia.
- **Acoplamiento del editor:** guardar estado de viewport junto a runtime. Mitigación: separar espacios de autoría y ejecución en el formato.
- **Pérdida o inconsistencia en operaciones multiarchivo:** una interrupción puede separar archivos y catálogo. Mitigación: staging, journal persistente, snapshots y publicación solo tras validación.
- **Referencias frágiles:** una implementación que confunda identidad con ubicación puede romper referencias al mover/renombrar. Mitigación: UUID estable y resolución por catálogo.

## 9. Antecedentes del prototipo

La revisión estática y de solo lectura de [AlmadaBraian/Motor_rpg_3d, revisión `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`](https://github.com/AlmadaBraian/Motor_rpg_3d/tree/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6) aporta ejemplos para el diseño. No se ejecutó el prototipo ni se realizaron pruebas en Dreamcast. Estos hallazgos corresponden a esa revisión. Las reglas aprobadas para Enlace Nocturno se consultan en [A-133](PROJECT_FORMAT.md#eventos-y-scripting-a-133).

### Comandos y movimiento observados

| Archivo en la revisión inspeccionada | Comportamiento observado |
|---|---|
| [EventManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L32-L84) | Avance secuencial de instrucciones, esperas, movimientos, [llamadas a funciones](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L191-L222) y [disparadores de eventos](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L1297-L1548). |
| [SceneCommands.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneCommands.py#L1-L261) | Catálogo de comandos y valores predeterminados de parámetros. |
| [SceneCreator.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneCreator.py#L884-L1000) | Edición visual y reordenamiento de comandos. [`show_move_actor_to_editor()`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneCreator.py#L1603-L1690) permite elegir un personaje y seleccionar una casilla de destino sobre el mapa. |
| [SceneManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneManager.py#L44-L171) | Carga, normalización e [inicio de scripts](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneManager.py#L202-L254). |
| [RuntimeActor.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeActor.py#L320-L645) | Animaciones, colisiones, desplazamiento y [movimiento vertical parcial](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeActor.py#L645-L982). |
| [RuntimeCombat.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L470-L553) | Búsqueda de caminos de combate que consulta reglas de [diferencia de altura](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L5122-L5155) y [capacidad de escalada](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L5269-L5291). |
| [OpglManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L4245-L4283) | Dibujo de marcadores de eventos y [actualización de movimientos programados](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L570-L596). |
| [scenes/testScene.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/testScene.json#L31-L195) | Coordinación de cámara, desplazamiento, animaciones, diálogos y esperas. |

En `EventManager.py`, [`move_actor`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L773-L826) genera pasos por dirección y cantidad de casillas. [`move_actor_to`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L911-L948) busca un camino hasta el destino con [`build_world_path()`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L142-L189). [`update_world_actor_move()`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L1056-L1295) consume una cola de posiciones, aplica la velocidad de desplazamiento, ajusta la orientación visual y las animaciones direccionales y reproduce sonidos de pasos.

Este [fragmento de la escena de prueba](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/testScene.json#L132-L137) ilustra exclusivamente el JSON del prototipo. Ni el formato, ni el uso de nombres para identificar actores, ni sus coordenadas se adoptan como contrato para Enlace Nocturno.

```json
{
    "action": "move_actor_to",
    "actor": "Carlos",
    "x": 4,
    "y": 9
}
```

En `OpglManager.py`, `draw_event_markers()` dibuja marcadores semitransparentes sobre casillas. Usa cian para `step`, naranja para `action`, rojo para `autorun` y violeta para `proximity`. La visualización de A-133 amplía el concepto a volúmenes de activación 3D y rutas programadas. Los colores históricos no fijan la paleta del editor.

### Límites de la revisión y posible reutilización

- Los caminos de eventos usan una cuadrícula bidimensional y [`world_cell_walkable()`](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L86-L111) comprueba colisiones a altura fija. El actualizador inspeccionado no vuelve a comprobar obstáculos durante cada desplazamiento. Eventos y combate calculan caminos por separado.
- Los comandos buscan al actor por nombre. La ejecución depende de estados globales del gestor, como el script y su índice actuales. La espera de movimiento usa un estado compartido del evento (`event_wait_move`). El fragmento inspeccionado de `OpglManager.py` llama explícitamente al actualizador para el personaje principal y los integrantes del grupo.
- Los marcadores sobre casillas no describen volúmenes completos de activación 3D. En el alcance revisado no se identificó un sistema completo de rutas independientes y reutilizables con las capacidades de D-46 a D-51.

Se conservan como referencias los comportamientos, ejemplos y conceptos de edición. Queda por investigar qué algoritmos adaptar o rediseñar y qué infraestructura de movimiento compartir (P-104). A-08 mantiene el prototipo como fuente de consulta. No se inicia reutilización de código ni se trasladan sus estados globales, dependencias de Tkinter/OpenGL o acoplamientos entre edición y ejecución.

## 10. Antecedentes narrativos

Esta sección recoge la auditoría previa comunicada para el diseño y distingue sus resultados del [contraste local de esta actualización](#contraste-local-de-esta-actualización). A-08 conserva ambos prototipos como referencias de consulta. Las decisiones vigentes y las exclusiones de alcance se encuentran en [A-134](PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134).

### Prototipo de Dreamcast

La auditoría de `AlmadaBraian/VisualNovel_Engine_For_Dreamcast` inspeccionó la revisión `5d67225d98c3816e0d78065ee9eeac2300c114f5`, con referencias a Enlace Nocturno v0.06. También revisó archivos principales de la rama `EnlaceNocturno`. No se presume correspondencia exacta con la carpeta local `VisualNovel_v6` ni con cambios posteriores sobre escenarios 3D y DMS.

El flujo observado abarca introducción, video, menú y ejecución de escenas narrativas. El usuario comunicó que las escenas JSON, el video MPEG con audio asociado y el sonido funcionaban en Dreamcast. Esta experiencia constituye el antecedente funcional de N-32 y de la integración de D-16.

| Archivo | Responsabilidad observada |
|---|---|
| `main.c` | Estados del juego, entrada y bucle principal. |
| `scene.c` | Carga de escenas, composición y representación. |
| `script.c` | Interpretación de instrucciones y animaciones. |
| `script.h` | Tipos, estados y límites de instrucciones. |
| `sprite.c` | Representación de sprites. |
| `font.c` | Representación del texto y de caracteres españoles. |
| `audio.c` | Reproducción de audio. |
| `video_player.c` | Reproducción de video. |
| `menu.c` | Menú y acceso al juego. |

El intérprete reconoce las instrucciones `show_sprite`, `off_sprite`, `play_sound`, `play_sound_L`, `animate`, `show_text`, `play_music`, `play_video`, `stop_music`, `next_scene`, `space` y `end`. Reconocer una instrucción en el código no demuestra el funcionamiento de todas sus modalidades.

Se identificaron las animaciones `caminar_derecha`, `caminar_izquierda`, `entrar_izquierda`, `entrar_derecha`, `salir_izquierda`, `salir_derecha`, `traveling_x`, `traveling_y`, `subir`, `bajar`, `quedarse`, `fade_in` y `fade_out`. Sus comportamientos sirven de referencia para el catálogo de instrucciones de A-133 sin fijar nombres, sintaxis ni formato.

#### Hallazgos de la auditoría anterior

| Aspecto | Evidencia y alcance |
|---|---|
| Truncamiento | `MAX_TEXT_LINES` limita cada acción a 16 entradas. Una del prólogo tiene 17. El cargador aislado descartó la última. |
| Posible bloqueo de `off_sprite` | La instrucción oculta el sprite, pero la lógica de avance inspeccionada no completa la acción. |
| Avance automático | En una intervención de varias páginas se podría pasar a la instrucción siguiente tras la primera página. |
| Instrucciones desconocidas | `parse_action_type()` devuelve `ACTION_SHOW_TEXT` para valores no reconocidos. |
| Velocidad de escritura | El avance de caracteres depende de la frecuencia de fotogramas. |
| UTF-8 | El uso de cantidades de bytes plantea el riesgo de presentar caracteres incompletos. |
| Memoria | Se requiere comprobar si al sustituir scripts se acumula memoria. |
| Video | Se recomendó revisar el ciclo de vida de texturas y otros recursos al reiniciar secuencias. |

### Narrativa en Motor_rpg_3d

La auditoría narrativa de `AlmadaBraian/Motor_rpg_3d` corresponde a la revisión `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6` citada en la [revisión de eventos y movimiento](#9-antecedentes-del-prototipo). Amplía los antecedentes de A-133 con las siguientes observaciones.

| Archivo | Comportamiento narrativo observado |
|---|---|
| `SceneManager.py` | Escenas de novela visual independientes de mapas 3D y capas narrativas superpuestas al mundo. |
| `SceneCreator.py` | Edición visual de escenas, comandos, diálogos, nombres de interlocutores y recursos, con previsualización. |
| `VisualNovelScene.py` | Estado de sprites, capas, animaciones y textos. |
| `RuntimeSystem.py` | Escritura progresiva por tiempo transcurrido y avance manual. Una pulsación completa el texto y la siguiente cambia de página o termina la intervención. |
| `EventManager.py` | Coordinación de eventos con acciones narrativas, animaciones y diálogos. |
| `SceneCommands.py` | Catálogo de instrucciones. |
| `OpglManager.py` | Representación de capas narrativas y composición visual. |
| `motor_rpg/domain/scenes.py` | Lectura, conservación y serialización de documentos de escena mediante `SceneDocument`. |

También se conservan como referencias la configuración de posiciones, transparencias y animaciones, los menús interactivos y la coordinación de movimientos, cámara, diálogos y animaciones.

La auditoría señaló confusión entre `wait` y `wait_input` en algunas operaciones del editor, uso inconsistente de `wait_input` y `event_wait_input` y eliminación de propiedades al cambiar ciertas modalidades de escena. La validación era principalmente estructural. Se identificaron estados compartidos durante la ejecución, referencias por nombres y rutas y dependencias de Tkinter y de estados globales del editor. Estos acoplamientos quedan fuera de los contratos del modelo neutral.

### Evidencia experimental previa

Las pruebas aisladas que siguen pertenecen a la auditoría anterior. No se repitieron durante esta actualización documental.

**Carga de escenas de Dreamcast.** Se compiló con GCC una extracción del cargador original y el cJSON del repositorio. De las 48 entradas de diálogo originales se cargaron 47 por el truncamiento del prólogo.

| Archivo | Instrucciones | Entradas de diálogo cargadas |
|---|---:|---:|
| `Intro.json` | 11 | 0 |
| `escena.json` | 30 | 37 |
| `escena2.json` | 9 | 5 |
| `escenaEjemplo.json` | 11 | 5 |
| **Total** | **61** | **47** |

**Lectura y escritura con `SceneDocument`.** Se comparó la estructura de los datos JSON tras la lectura y escritura. Conservar esa estructura no demuestra compatibilidad de ejecución ni exige importar escenas antiguas.

| Procedencia | Documentos | Instrucciones | Conservación estructural |
|---|---:|---:|---:|
| `Motor_rpg_3d` | 15 | 158 | 15/15 |
| Dreamcast | 4 | 61 | 4/4 |
| **Total** | **19** | **219** | **19/19** |

**Animaciones de Windows.** La lógica de actualización de `VisualNovelSceneState` recibió pasos simulados de 1/60 de segundo. Las tres operaciones alcanzaron sus estados finales en la prueba lógica.

| Animación | Actualizaciones hasta finalizar |
|---|---:|
| `fade_in` | 60 |
| `entrar_izquierda` | 66 |
| `salir_derecha` | 105 |

**Límites de la evidencia.** Se usaron fragmentos de C con sustituciones mínimas de dependencias de plataforma. No se usaron DreamSDK, KallistiOS, Flycast ni una Dreamcast real. No se midieron RAM, VRAM ni rendimiento real, no se comprobó visualmente la representación completa y la cobertura fue parcial en ambos prototipos. Estos ensayos no certifican compatibilidad ni rendimiento en consola.

### Contraste local de esta actualización

La consulta fue estática y de solo lectura. En `Motor_rpg_3d` la revisión local coincidía con la citada. En `RuntimeSystem.py` se comprobó la distinción entre completar el texto visible y avanzar de página en `advance_runtime_dialog()`, así como la acumulación del tiempo transcurrido para la escritura.

En `VisualNovel_v6` la base local era `e4ea86b800b9d4620604fc687b99b06cdff6087f` (rama `EnlaceNocturno_v2`) con cambios locales. Se observaron referencias a `scene3d` en `main.c` y a DMS en `scene3d.c`. En los cuatro JSON de `romdisk` con los nombres de la tabla se contaron 61 instrucciones y 48 entradas de texto en origen. Una acción de `escena.json` contiene 17 entradas y el código de `script.h` y `script.c` limita la carga a 16. El recuento describe los archivos locales, sin atribuir su contenido exacto a la revisión auditada. No se compiló, ejecutó ni corrigió ninguno de los prototipos.

## 11. Antecedentes de interfaces, menús y HUD

Para [A-135](PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) se contrastaron en modo de solo lectura los objetos Git de las dos carpetas hermanas, sus ramas y las diferencias locales. Los enlaces apuntan al contenido de las revisiones indicadas. Se cotejaron las identidades de los archivos con GitHub. Esta revisión fue estática. Los [ensayos históricos de menús](#pruebas-históricas-de-menús) se distinguen tanto de este contraste como de la [auditoría narrativa de A-134](#10-antecedentes-narrativos).

### Motor_rpg_3d en Windows

La rama local `main` y la referencia `origin/main` apuntaban a `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`, sin cambios locales. El prototipo combina Python, Tkinter y OpenGL.

**Apertura y retorno.** [RuntimeMenu.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeMenu.py#L1-L30) conserva visibilidad, título, elementos, selección, posición, ancho y acciones de selección y cancelación. [SceneCommands.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneCommands.py#L117-L123) declara `open_menu`. [EventManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L391-L414) recibe opciones con sus posibles acciones, título, posición y ancho, abre el menú y activa la espera de entrada. Al [confirmar una opción](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L439-L451), el menú se oculta y libera la espera. Si la opción incluye `event`, queda en `pending_menu_event` para que el [actualizador del evento](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L32-L45) lo consuma.

**Destinos en la revisión.** El [cambio de escena](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L891-L906) pasa el destino al [gestor de escenas](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneManager.py#L256-L263). Este [busca el archivo](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/SceneManager.py#L20-L62) por ruta o nombre en varias ubicaciones, incluida la carpeta `scenes`. Lee el nombre interno después de abrirlo. Se contrastaron las cadenas con el árbol de la revisión.

| Origen | Acciones y destino |
|---|---|
| [scenes/main_title.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/main_title.json#L1-L47) | `New game` apunta a [init_scene.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/init_scene.json#L1-L12), que deriva a `scenes/scene_inicial.json`. Ambos archivos existen. `Save` y `Load` apuntan a `save_menu.json` y `load_menu.json`, ausentes del árbol. `Options` apunta a `options_menu.json`, presente. |
| [scenes/options_menu.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/options_menu.json#L1-L40) | Deslizadores de volumen general, música y efectos. `Volver` apunta a `main_title.json`, presente. |
| [scenes/game_over.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/game_over.json#L52-L75) | `Retry` apunta a `init_scene.json`. `Main title` pasa por [scenes/to_main_menu.json](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/to_main_menu.json#L1-L12) y solicita `scenes/main_menu.json`, ausente. El valor interno `main_menu` de `main_title.json` no satisface esa búsqueda. |

**Dibujo y controles.** La [ruta narrativa 2D](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L643-L651) llama al menú general. El título literal `Options` activa una ruta especial que [dibuja los deslizadores](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L3203-L3294) antes de comprobar la visibilidad ordinaria. El [procesamiento de teclado](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L453-L484) continúa tras llamar al manejador del menú. Hay que probar si esto permite que otra acción consuma la misma entrada o que las opciones sigan dibujándose tras ocultarse. El [ancho de la lista](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L3110-L3128) se estima por la longitud máxima de las representaciones de texto multiplicada por `w`. [FontRenderer.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/FontRenderer.py#L8-L50) mide texto y guarda texturas por texto y color. Conviene contrastar los anchos con las métricas reales y medir el crecimiento de la caché con valores cambiantes. No se midieron pérdidas de memoria.

**Exploración y combate.** [HUDManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/HUDManager.py#L2-L39) actualiza las [etiquetas de Tkinter](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L130-L150) de proximidad y diálogo. El [indicador animado](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L774-L775) se [proyecta junto al personaje](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L4400-L4464) y se muestran iconos y acciones contextuales A/B/X/Y. Los iconos no acreditan entrada física de mando en Windows.

El [dibujo de combate](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L732-L758) incluye [nombre, vida y recurso especial con barras](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L289-L346), [daño flotante](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L3431-L3484), [cursor](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L131-L145) e [información del grupo y menús de comandos, habilidades y objetos](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/OpglManager.py#L3532-L3600). Los menús de la unidad seleccionada parten de su proyección a pantalla. [RuntimeCombat.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L2001-L2010) condiciona Mover, Atacar, Especial, Items, Interactuar y Guardia al estado de la unidad. El [despacho de acciones](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L1724-L1841) comprueba la disponibilidad y compara el texto seleccionado.

### VisualNovel_v6 en Dreamcast

La rama publicada `EnlaceNocturno`, su referencia local `origin/EnlaceNocturno` y la base de la copia local `EnlaceNocturno_v2` coincidían en `e4ea86b800b9d4620604fc687b99b06cdff6087f` de `AlmadaBraian/VisualNovel_Engine_For_Dreamcast`. Esta revisión de C y KallistiOS es distinta de la citada en la auditoría narrativa. La copia local tenía cambios en el índice y en el árbol de trabajo, además de archivos sin seguimiento. Entre los siete archivos contrastados se observaron diferencias en `main.c` (inicialización gráfica y prueba 3D), `menu.h` (estados adicionales) y `scene.c` (cabeceras de Lua). Los enlaces describen la revisión publicada.

- **Entrada al menú.** [video_player.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/video_player.c#L122-L129) activa e inicializa el menú al salir del video. [main.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L62-L70) configura 640 × 480. El [bucle del menú](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L161-L214) dibuja el fondo y las opciones, condiciona la entrada a `menu_active` y solicita volver a la introducción tras 60 segundos de inactividad.
- **Presentación y acciones.** [menu.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L10-L38) fija el fondo, las posiciones, la música y las opciones Nueva Partida, Cargar Partida, Guardar Partida y Salir. El [manejo de la cruceta y A](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L75-L129) detecta pulsaciones comparando con el estado anterior. [audio.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/audio.c#L21-L46) carga efectos y reproduce música. Los [sonidos de cursor y aceptación](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/audio.c#L73-L81) se seleccionan por nombre.
- **Transiciones.** Nueva Partida solicita un [fundido de 600 ms](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L40-L63) cuya finalización cambia a la escena de juego. [Cargar y Guardar](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L65-L73) tienen cuerpos vacíos. Guardar deja el menú activo. Cargar desactiva su entrada sin cargar datos ni completar una transición de estado. El bucle puede seguir dibujándolo. Estas opciones no demuestran soporte de VMU.
- **Otros elementos.** [scene.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/scene.c#L29-L58) dibuja una pantalla de carga con barra y texto. La [presentación del diálogo](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/scene.c#L545-L574) incluye cuadro, nombre del interlocutor e indicador animado. [font.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/font.c#L30-L95) resuelve caracteres y glifos en un atlas.

### Pruebas históricas de menús

El informe previo describe ensayos parciales y aislados. En esos ensayos no se validaron los recorridos en las aplicaciones completas, Flycast ni hardware real. En esta actualización no se repitieron las pruebas ni se compiló o ejecutó código.

| Entorno del informe anterior | Resultado comunicado y punto de contraste |
|---|---|
| Python | Funcionaron el recorrido circular, la prevención de repetición al mantener la tecla, la confirmación con evento y el cambio de volumen de 100 a 95. Escape sin acción de cancelación vinculada no produjo respuesta. Espacio sobre un deslizador ocultó el menú y liberó la espera sin acción pendiente. Pulsar abajo con una lista vacía produjo `ZeroDivisionError`. El [manejo de opciones](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L593-L712) usa el resto de la división por la cantidad de elementos y condiciona la cancelación a una acción vinculada. |
| GCC del anfitrión con dependencias simuladas | Nueva Partida solicitó el fundido. Guardar dejó el menú activo sin guardar. Cargar lo desactivó sin cargar. Al subir desde la primera opción se obtuvo `4294967295`. La selección es un [valor de enumeración](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.h#L8-L28) que [se decrementa antes de compararlo con cero](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L84-L96). El resultado depende de la representación del tipo elegida por el compilador. Falta contrastarlo con el compilador de Dreamcast. |

Estos casos orientan las [pruebas futuras](ROADMAP.md#etapa-4--herramientas-de-autoría-windows). A-08 conserva los prototipos como referencias. Sus archivos JSON, nombres, coordenadas, botones fijos y mecanismos internos no se adoptan como contratos. La revisión no demuestra implementación de A-135 en el motor nuevo ni compatibilidad de sus interfaces con el destino.

## 12. Antecedentes de controles y dispositivos de entrada

Para [A-136](PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136) se contrastó la auditoría funcional previa con los archivos de las revisiones indicadas, leídos directamente de los objetos Git locales. La revisión fue estática y de solo lectura. Los ejemplos describen los prototipos. Conforme a A-08, su código sirve únicamente de referencia.

### Evidencia estática de entrada

En `AlmadaBraian/Motor_rpg_3d`, revisión `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`, se comprobaron los siguientes comportamientos.

- **Exploración e interacción.** [RuntimeSystem.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L453-L573) trata pulsaciones y liberaciones, consulta el menú, el diálogo, la proximidad a personajes y los eventos de casilla. Mantiene estados de dirección que intervienen en el [desplazamiento continuo](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L718-L742). El manejo de una tecla puede continuar después de llamar al menú.
- **Menús y diálogo.** [RuntimeMenu.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeMenu.py#L1-L30) conserva la selección y las acciones de la lista. [EventManager.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L391-L414) abre el menú y activa una espera. Se distinguen la [navegación con prevención de repeticiones](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L631-L665) y el [avance del diálogo por páginas](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L407-L437).
- **Combate.** [RuntimeCombat.py](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L1278-L1344) omite el procesamiento durante el intervalo de espera o con una habilidad activa. La [dirección del cursor táctico](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L1372-L1458) depende de la orientación de la cámara. Se observan tiempos distintos para navegar por menús, mover el cursor e interactuar durante la exploración.

En `AlmadaBraian/VisualNovel_Engine_For_Dreamcast`, revisión `e4ea86b800b9d4620604fc687b99b06cdff6087f`, se comprobó el uso de [KallistiOS y Maple](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L1-L4). Al realizar el contraste, el `main.c` de la copia local de `VisualNovel_v6` tenía cambios respecto de esa revisión. Los enlaces apuntan a la revisión de controles, que difiere de la usada en la [auditoría narrativa original](#prototipo-de-dreamcast).

- **Mando y menú.** [main.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L103-L127) lee el estado del mando. El [bucle del menú](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L170-L203) mide la inactividad. [menu.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L75-L129) compara los estados actual y anterior de la cruceta y del botón A para navegar y confirmar.
- **Narrativa.** El [bucle de juego](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L216-L218) comunica el estado de A. [script.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/script.c#L413-L419) detecta una nueva pulsación para el [avance manual del texto](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/script.c#L553-L587).
- **Video y retorno.** [video_player.c](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/video_player.c#L39-L73) vuelve a leer el mando y permite omitir el video con A. Al [completar el fundido](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/video_player.c#L119-L129) se activa el menú. En `main.c` la [marca de espera de liberación](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L85) comienza en cero. El [control de acceso al menú](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L191-L203) la consulta y puede devolverla a cero. No se encontró una asignación que la active en esa revisión.

### Riesgos y alcance de la auditoría de controles

La auditoría previa señaló lecturas distribuidas, asignaciones físicas directas y temporizaciones de navegación, interacción y prevención de repeticiones mezcladas en los consumidores. La detección de nuevas pulsaciones ofrece protección parcial. Conviene reproducir el posible uso de una pulsación en más de una interfaz y el paso de video a menú con A mantenido. En los archivos revisados de Dreamcast no se identificó procesamiento analógico ni un mecanismo centralizado explícito de desconexión y reconexión.

Los ensayos anteriores usaron fragmentos, dependencias simuladas y, para C, GCC del anfitrión. No demuestran que todos los estados preparados sean alcanzables en una partida completa. No fueron pruebas integrales del motor, compilaciones para SH-4 ni pruebas en Flycast o Dreamcast real. Esta revisión documental no los repitió. Los [casos de prueba futuros](ROADMAP.md#etapa-4--herramientas-de-autoría-windows) conservan los comportamientos pertinentes sin adoptar botones, tiempos ni algoritmos de los prototipos.

## 13. Antecedentes e investigación de audio

La [especificación de A-137](PROJECT_FORMAT.md#sistema-de-audio-a-137) es funcional. Esta sección distingue la revisión de código, las simulaciones históricas, el análisis de binarios y medios, el enlace y la ejecución parcial. En esta revisión documental se consultaron objetos Git locales de las revisiones públicas, las copias de trabajo y los artefactos del laboratorio. No se compiló, ejecutó ni modificó el software examinado. Rige A-08. Los nombres, valores y estructuras de los prototipos sirven para identificar casos de prueba.

### Audio en Motor_rpg_3d

La base de `main` y `origin/main` en `AlmadaBraian/Motor_rpg_3d` es [`0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`](https://github.com/AlmadaBraian/Motor_rpg_3d/tree/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6). Los archivos revisados coinciden con la copia de trabajo al comparar su contenido normalizando solo los finales de línea para el cotejo.

| Referencia estática | Comportamiento y límites |
|---|---|
| [AudioManager.py (10–167)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/AudioManager.py#L10-L167) | Pygame y SDL_mixer, 32 canales para efectos y vía musical separada. Pistas con identificador, categorías, caché de sonidos y conversión auxiliar por FFmpeg a WAV PCM. No se identificó una política explícita de presupuesto de caché. |
| [AudioManager.py (169–484)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/AudioManager.py#L169-L484) | Multiplica volumen individual, general y de categoría. Incluye reproducción, pausa, reanudación, parada, fundidos, actualización por tiempo y llamadas diferidas. Música y efectos se controlan por caminos distintos. |
| [RuntimeMusic.py (21–142)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeMusic.py#L21-L142), [RuntimeCombat.py (4936–4957)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeCombat.py#L4936-L4957) y [EventManager.py (230–237)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L230-L237) | El prototipo guarda la configuración del mapa y distingue música de combate por parámetros y origen, con una heurística adicional que busca `combat` o `battle` en identificador y ruta. Se observa la parada al salir del combate y la posibilidad de diferir la restauración. Cuando vuelve a lanzar la pista de mapa, la reinicia sin recuperar el cursor. |
| [EventManager.py (452–505)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/EventManager.py#L452-L505) y [RuntimeSkill.py (1094–1137)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSkill.py#L1094-L1137) | Los comandos del mundo y los de habilidades solicitan operaciones de reproducción, volumen y fundido. [scenes/audioTest.json (1–6)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/audioTest.json#L1-L6) solicita música en bucle y [scenes/testScene2.json (137–142)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/testScene2.json#L137-L142) solicita recuperar la del mapa. |
| [Toolkit.py (5120–5234)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/Toolkit.py#L5120-L5234) y [RuntimeSystem.py (50–51)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L50-L51) | El prototipo vincula el paso a la textura del suelo. La última casilla, textura y hora se controlan en el estado compartido del editor, aunque el identificador de reproducción incluya al actor. Es un caso para contrastar con el contacto real de AU-09. |
| [scenes/options_menu.json (1–40)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/scenes/options_menu.json#L1-L40) y [RuntimeSystem.py (614–631)](https://github.com/AlmadaBraian/Motor_rpg_3d/blob/0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6/RuntimeSystem.py#L614-L631) | Los deslizadores de volumen general, música y efectos llegan al gestor por clave. |

**Simulación histórica comunicada.** Una auditoría anterior con mezclador simulado reprodujo la composición de ganancias y cuatro problemas de seguimiento. `fade_volume` busca el identificador en las pistas de efectos y deja fuera la vía musical. Repetir un identificador con `replace=False` sobrescribe el seguimiento de la pista previa. La parada general deja desactualizada la referencia musical. En `RuntimeMusic.py` se registra la pista solicitada antes de conocer el éxito de la carga, incluso cuando esta falla. Se contrastaron los caminos de código, sin repetir la simulación ni inferir calidad audible.

### Audio en VisualNovel_v6

Se examinó [`e4ea86b800b9d4620604fc687b99b06cdff6087f`](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/tree/e4ea86b800b9d4620604fc687b99b06cdff6087f) de `AlmadaBraian/VisualNovel_Engine_For_Dreamcast`, base de `origin/EnlaceNocturno` y de la rama local `EnlaceNocturno_v2`. Se distingue de la [revisión narrativa anterior](#prototipo-de-dreamcast). Los enlaces corresponden a la revisión Git.

- **Efectos y música.** [audio.h (4–15)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/audio.h#L4-L15) y [audio.c (8–101)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/audio.c#L8-L101) usan efectos residentes de KOS y libwav para música y sonidos largos. Se precargan dos efectos de interfaz. [menu.c (20–21)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L20-L21) inicia música en bucle y [menu.c (84–102)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/menu.c#L84-L102) solicita movimiento y aceptación. `fx_98_pcm.wav` y `fx_06_pcm.wav` son PCM16 mono a 22050 Hz según `cabeceras.tsv`. Para SFX mono, `CENTER=255` solicita derecha. El centro es 128 según `include/dc/sound/sfxmgr.h` de la arquitectura Dreamcast, líneas 183–189.
- **Acciones.** [script.c (27–40)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/script.c#L27-L40) reconoce `play_music`, `stop_music`, `play_sound`, `play_sound_L` y `play_video`. El despacho en [script.c (496–522)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/script.c#L496-L522) y el control de avance en [script.c (626–710)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/script.c#L626-L710) muestran solicitudes y avance por tiempos configurados cuando corresponde, con comprobación adicional de estado para video. `play_sound_L` cambia el volumen global de efectos. [romdisk/escena.json (13–244)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/romdisk/escena.json#L13-L244) combina `city.wav`, escaleras y subte. [romdisk/escenaEjemplo.json (5–77)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/romdisk/escenaEjemplo.json#L5-L77) inicia y detiene música.
- **Introducción.** [main.c (62–68)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L62-L68) inicializa el audio y [main.c (156–168)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/main.c#L156-L168) solicita `intro.mpg` y `video_audio.wav`. [Makefile (47–48)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/Makefile#L47-L48) enlaza `-lwav` y [Makefile (111–140)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/Makefile#L111-L140) prepara medios externos. [video_player.c (20–107)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/video_player.c#L20-L107) desactiva el audio integrado, solicita el WAV por la vía de música y toma el reloj de inicio. Espera el tiempo de presentación (PTS en el comentario) antes de convertir y dibujar. En esta revisión, `video_player.c` incluye [mpegDC.h (2757–2759)](https://github.com/AlmadaBraian/VisualNovel_Engine_For_Dreamcast/blob/e4ea86b800b9d4620604fc687b99b06cdff6087f/mpegDC.h#L2757-L2759), que calcula `frame->time` a partir del conteo de cuadros y la tasa. El informe del laboratorio cita `pl_mpeg.h`. No se verificó una correspondencia directa con los PTS del contenedor ni con el inicio audible.
- **Riesgos estáticos.** La música comprueba el resultado de creación. Las precargas y la carga dinámica de efectos pueden pasar un identificador fallido a reproducción. El camino genérico no conserva el identificador para descargarlo y otra solicitud larga sobrescribe `large_sound`. Esto permite acumulación, sin demostrar una fuga medida. `thd_sleep(1)` solicita una espera de 1 ms, sin garantizar un fotograma ni que haya terminado el hilo. El arranque asíncrono, la conversión, la E/S y el tratamiento de fin u omisión pueden desfasar las pistas. Falta comprobar la parada del WAV y la liberación al reiniciar.

**Copia local y evidencia anterior.** Coinciden `audio.c`, `audio.h`, `menu.c`, `script.c` y `video_player.c`. Hay cambios locales en `main.c` y `Makefile` relacionados con 3D, KGL y otras dependencias, y adiciones gráficas en `romdisk/Intro.json` y `romdisk/escena.json`. La auditoría previa usó GCC del anfitrión y sustituciones para simular solicitudes y gestión de identificadores. No verificó la salida audible.

**Medios de la copia local.** En `ffprobe.jsonl`, `cd_root/intro.mpg` tiene video MPEG-1 de 256 × 128 con `r_frame_rate=48/1`, inicio en 0,968356 s y duración de pista de 118,520833 s. El MP2 empieza en 0,500000 s y dura 119,015978 s. El WAV externo PCM16 estéreo de 22050 Hz dura 121,642676 s. Las huellas de ambos archivos coinciden con el laboratorio y su contenido con la revisión Git. La tasa declarada difiere de la referencia histórica comunicada de 30 fps, cuyo origen exacto no se comprobó aquí. Estas diferencias justifican medir marcas comunes sin deducir una deriva audible exacta.

### Entorno y fuentes del laboratorio

La investigación local del **19 de diciembre de 2026** se conserva en `Investigacion_actualizada.zip`, SHA-256 `614f080b0eb23ea574b59a1c82e5d4a618ee3e56e24ea114a0c615ea4ce79e39`. Se verificaron la huella, las 185 entradas y sus CRC sin errores. Los nombres siguientes son relativos a esa copia. La carpeta temporal del laboratorio no es una dependencia del proyecto.

| Fuente | Qué permite comprobar |
|---|---|
| `Informe_actualizado.md`, `Resultados.md`, `Matriz.md` | Inventario, inspección, hipótesis por AU y alternativas. `Flycast.md` y la traza actualizan el alcance de las primeras tentativas de ejecución. |
| `inicio/kos.txt`, `inicio/ports.txt`, `gcc.log`, `kos.txt`, `juego.txt` | DreamSDK activo en `C:/DreamSDK`, base de referencia de KOS en `C:/DreamSDK/opt/toolchains/dc/kos`. KallistiOS 2.2.2, revisión `6e42550a3e06a960e16e248ea48eae53fe20e5cb` del 19/10/2025, GCC SH-ELF 13.2.0 y KOS Ports `57fb1f4b332e1d2af4b8becaa0aa994602b3f72d`. La referencia `62f93b8a` corresponde a respaldos. |
| `inventario.tsv`, `recetas.txt`, cabeceras y listados `.nm` | Versiones declaradas, licencias, dependencias, símbolos y huellas. La receta identifica libwav 1.0.0. La biblioteca instalada `lib/libwav.a` de 41582 bytes coincide con el SHA-256 del inventario, `4e437ba14388c42964dc8456907f08aa1080620101fe176c9de62a3b7c8e2d12`. |
| `antes/`, `despues/`, `cierre/`, `inicio/` y `final/` | En las tres primeras capturas coinciden las 211 entradas de `huellas.tsv` y las 11 fichas de repositorio. Las fichas de editor, VisualNovel_v6, KOS y Ports coinciden entre inicio y final. La cobertura de submódulos de Flycast y respaldos es parcial. Las capturas solo acreditan la selección y el período del laboratorio. |

Las revisiones locales consultadas de KOS y Ports coinciden con las de referencia. La base indicada para `KOS_BASE` no presupone que la variable esté definida en toda sesión. El laboratorio registró cambios locales previos, incluidos archivos de configuración y compilación de Ports. Cada ensayo futuro deberá identificar su instalación y binarios efectivos. No se certifica la correspondencia de todo el SDK con una revisión limpia.

### Inspección de KOS y libwav

Las rutas de KOS se refieren a `kernel/arch/dreamcast/` en la revisión indicada. Se contrastaron en lectura los siguientes puntos con el código local.

- **Memoria de AICA.** `sound/arm/aica_cmd_iface.h` y `sound/snd_iface.c` sitúan el inicio del área compartida en `0x30000` de 2 MiB. Quedan 1856 KiB teóricos (1900544 bytes) antes de reservar muestras y búferes. En `sound/snd_mem.c` (266–284), `snd_mem_available()` toma el mayor bloque sin filtrar `inuse`. Puede informar un bloque ocupado y tampoco suma la memoria libre. Registrar asignaciones reales, alineación, bloques contiguos, retornos, fallos y liberaciones para evaluar consumo y fragmentación.
- **Efectos residentes.** En `sound/snd_sfxmgr.c` (390–444 y 721–870) la selección automática consulta bits de reserva sin comprobar si el canal sigue sonando. La vía revisada advierte y limita la reproducción a 65534 muestras por canal. El estéreo utiliza el canal base y el siguiente con panoramas extremos. Hay que verificar ambos, controlar su parada y liberación y evitar descargar mientras haya usos activos. `sound/arm/aica.c` (169–177) usa una máscara de sincronización de 32 bits. Verificar canales altos y reutilización de identificadores.
- **Lectura continua.** `include/dc/sound/stream.h` (40) declara cuatro entradas. Con la inicialización estándar de `sound/snd_stream.c` (321–486), cada asignación reserva dos canales y espacio para dos búferes, incluso para mono. No se comprueban todos los fallos internos. La reposición depende de atender el cursor circular a tiempo. Los filtros reciben bytes suministrados (línea 740). La reserva de una entrada no mide el caudal sostenible.

**Implementación de libwav.** El directorio `build` del port no conservaba los fuentes instalados. La evidencia procede de la receta, `include/wav/sndwav.h` y el análisis del binario instalado en `wav.asm`, `wav.dwarf`, `wav.data` y `libwav.nm`. No se atribuye a un árbol de fuentes externo.

- El análisis de `wav.asm` (801–989, 1281–1422 y 2075–2235) describe cuatro registros y un hilo compartido con espera solicitada de 50 ms. Inicio y parada se procesan de forma asíncrona. La cabecera ofrece controles de reproducción, pausa, parada, volumen, estado y filtros. No expone operaciones específicas de posición, salto temporal, región, panoramización o velocidad.
- La lectura adelantada y el tratamiento de una lectura corta (991–1090) pueden separar pausa o fin lógico del último sonido emitido. Existe riesgo de detener antes de vaciar la cola. Un lector lento puede afectar a los demás. El recuento de bytes del filtro no sustituye una medición del cursor audible.
- La creación (1448–1805) presenta un posible camino a `snd_stream_destroy(-1)` al fallar la reserva. KOS comprueba el rango con una aserción en `sound/snd_stream.c` (437). **No forzar un quinto `wav_create`** hasta resolver esa ruta. Ni la inspección del binario ni los mecanismos de control del hardware demuestran seguridad concurrente de todas las operaciones. Se debe coordinar la propiedad de lectores, canales y apagado.

### Enlace y conversión de muestras

Los programas `probe_*.c` conservan direcciones de símbolos. El primer intento de KOS agotó el tiempo disponible según `probe_kos.log`. Sus registros y los reintentos `retry_kos.log`, `extra_opusfile.log`, `retry_al.log` y `retry_tremor.log` documentan enlaces satisfactorios de KOS, libwav, ADX, MP3, libogg, Vorbis, oggvorbisplay, Opus, opusfile, opusplay, libmpeg, ModPlug y SDL, además de OpenAL con pthread y Tremor con el directorio de cabeceras de ogg. `probe_ray.log` y `extra_ray.log` registran fallos de resolución de símbolos de audio de raylib4dc. El enlace no demuestra reproducción, rendimiento ni compatibilidad mutua. Revisar bibliotecas y licencias antes de seleccionar o distribuir.

`conversion.log`, `cabeceras.tsv`, `ffprobe.jsonl` y las señales de `rom/` permiten contrastar las conversiones sintéticas de FFmpeg y `wav2adpcm`. Se inspeccionaron cabeceras y datos en Windows. Conservar PCM16 como referencia experimental y comprobar signo de U8, disposición estéreo y equivalencia audible de las variantes Yamaha `0x14` y `0x20`. Los retornos a PCM de `round14.wav` y `round20.wav` tienen huellas diferentes. Ningún formato queda adoptado para exportación.

### Ejecución parcial en Flycast

Los dos primeros arranques sin traza y el tercer intento de captura serie sin datos no acreditan reproducción. La cuarta ejecución documentada en `Flycast.md` usó Flycast `v2.5-132-g4b3704953` (referencia de `inicio/flycast.txt`), REIOS, romdisk y una VMU virtual aislada. `vu/emu.cfg` indica **volumen cero**. `vu/flycast.log` registra el arranque de REIOS. La evidencia de ejecución del ensayo proviene de la VMU.

**Comprobación independiente del archivo.** La auditoría de ChatGPT y el cotejo documental de esta copia siguieron la FAT de `vu/data/vmu_save_A1.bin`. Se verificó `ENA_START` y se reconstruyó `ENA_END` en el orden 191, 190, 189, 188, 187, 186, 185, 184. Los 1918 bytes útiles, 39 líneas, coinciden byte por byte con `traza.txt`, SHA-256 `a4047c9732e6861f8199372cfe0e5a4371a45251a093189fdc8bae4699020161`. La marca `END` aparece a los 13909 ms del reloj del ensayo.

`registro.elf` es ELF de 32 bits *little-endian* para SuperH (máquina 42). Contiene las referencias a KOS, ambas marcas y las señales PCM de `rom/mono.wav`, `rom/a.wav` y `rom/b.wav`. Los registros de enlace `ensayo.log` y `registro.log` indican `exit 0`. El cotejo no requirió ejecutar el ELF. **No usar `registro.elf` con una VMU personal.** La variante escribe las marcas del ensayo en la primera tarjeta de memoria detectada.

| Líneas de `traza.txt` y operación en `registro.c` | Resultado observado | Límite de la evidencia |
|---|---|---|
| 1–11. Apertura | SFX aceptó PCM S16 mono y estéreo, U8 estéreo y las muestras Yamaha `0x14` y `0x20`. Rechazó IMA `0x11`, MS ADPCM `0x02` y el archivo ausente. libwav devolvió el identificador válido 0 para cada apertura individual existente, incluidas IMA y MS, y −1 para el ausente. | No se reprodujeron IMA ni MS. Abrir el contenedor no acredita interpretar el códec. |
| 12–14. Recarga y reservas | Se completaron 40 ciclos de carga y descarga mono en romdisk. Se reservaron 64 canales y, en otra serie, cuatro entradas de `snd_stream` con `callback=NULL` y búfer de 16384 bytes. La petición adicional de cada serie devolvió `-1`. | Reservas lógicas. No se probaron 64 voces audibles, cuatro lectores activos ni ausencia de fugas o fragmentación. |
| 15–21. Una muestra en dos canales | Canales 0 y 1 con volumen y panorama solicitados de 98/0 y 65/255. El izquierdo pidió bucle de 2048 a 8192 y frecuencia de 16538 Hz. A 2131 ms se leyeron posiciones 7873 y 10494. A 2290 ms el izquierdo seguía activo en 4362 y el derecho estaba inactivo. | Evidencia parcial de independencia, región y frecuencia por estado y cursor. Quedan sin verificar ganancias, panorama y continuidad audible. |
| 22–24. Dos WAV y solicitud de efecto residente | `a.wav` y `b.wav`, PCM16 mono a 22050 Hz, con 393216 bytes de datos cada uno. B comenzó silenciado. Tras la solicitud inicial ambos figuraban inactivos. A 2952 ms ambos estaban activos con 65536 bytes suministrados por lector. | No prueba mezcla audible correcta ni latencia exacta de arranque. |
| 25–26. Pausa y continuación | A figuraba inactivo a 3261 ms y activo a 3620 ms. B siguió activo. | Los filtros miden suministro adelantado. Falta localizar la muestra de reanudación en la salida. |
| 27. Cruce | Once ajustes complementarios de volumen en el código. Ambos estados seguían activos a 4621 ms. | No se comprobó que el cruce se escuchara ni su continuidad bajo carga. |
| 28–39. Fin y repetición | A sin repetición quedó inactivo a 10927 ms con 393216 bytes. B seguía activo y alcanzó 524288 bytes, superando su fuente, antes de detenerse. | Compatible con fin natural lógico de A, repetición y detención de B. No verifica el fin audible exacto ni un bucle sin saltos. |
| 2, 12, 23–39. Memoria informada | 1900544 bytes al inicio y al final, 1613824 durante los dos lectores. La diferencia de 286720 concuerda con dos reservas de 131072 y una muestra de 24576. | Comprobación de consistencia limitada por `snd_mem_available()`. La vuelta al valor inicial no descarta fugas. |

Estas operaciones aportan evidencia parcial para AU-03, AU-04, AU-06 y AU-13 a AU-15, y casos negativos de aceptación para AU-19. No hubo verificación audible, prueba de caudal del medio de distribución, video sincronizado en este ensayo ni medición en Dreamcast física.

### Alternativas de transporte en estudio

| Alternativa bajo el mismo contrato de gestión | Cuestión que debe resolver la comparación |
|---|---|
| SFX de KOS y libwav | Referencia experimental por los casos disponibles. Medir si los límites de control de posición, pausa, cola y fin son compatibles con las esperas, voces y cruces previstos. |
| SFX de KOS y transporte propio sobre `snd_stream` | Evaluar si el control de lectura, búferes, posición y fin compensa la complejidad y el costo de atenderlos y recuperarse de errores. |

Reutilizar el código y las señales del ensayo en la [comparación por destino](ROADMAP.md#pruebas-de-audio-en-flycast-y-dreamcast-física). OpenAL queda como candidato secundario si ofrece una ventaja medible en espacio o mezcla. La premezcla fuera de línea y la decodificación selectiva podrán estudiarse para casos concretos con diagnóstico y políticas de pérdida. No se elige arquitectura de producción ni se presupone la necesidad de escribir otro motor o extender KOS.

## 14. Antecedentes espaciales y de combate

**Alcance de las fuentes.** La investigación 7A (§§4–6 y 19.4) fue estática. La auditoría complementaria *Del evento al primer turno* (20/12/2026, §§2–10, pruebas T1–T10) añadió ejecuciones aisladas de `Motor_rpg_3d` en la [revisión histórica de la sección 9](#9-antecedentes-del-prototipo). Una consulta de código, una prueba lógica y una comprobación gráfica tienen alcances diferentes. Ninguna prueba histórica acredita una implementación en Enlace Nocturno.

### Evidencia estática y limitación de altura

`Tile` agrupa suelo, bloque opcional, paredes, objetos, actores y evento en una posición horizontal. `Toolkit.py` (2522–2538) y `RuntimeActor.py` (928–944) eligen la cota mayor entre suelo y techo del bloque. `RuntimeCombat.py` (5122–5131) usa el techo si hay bloque y el suelo en otro caso. Ambos enfoques producen **un solo apoyo efectivo**. La base del bloque interviene en el dibujo, pero la prueba de obstáculo por su techo impide deducir un paso inferior. La búsqueda y la ocupación tampoco distinguen dos apoyos en la misma columna.

El prototipo representa desniveles mediante suelos de distinta cota, bloques, trepadas por fases, paredes segmentadas y objetos desplazados. También admite cambios de mapa y teletransportes. Esos recursos no resuelven una calle transitable bajo un puente en la misma escena. No se pudo identificar cuál usó el autor en cada caso. La posible doble suma de altura al dibujar un actor se dedujo de usos distintos de `offz`, sin reproducción visual. Las consultas de eventos, exploración y combate divergen en obstáculos, alturas y capacidades. Comprobar el centro de destino puede omitir una barrera en el recorrido.

### Del evento al primer turno en Map001

En `combate_test.json`, pisar (10,11) activa `testScene.json`. Su comando 34, `start_combat`, cierra el guion de entrada y configura ramas de resultado. La orden narrativa `deploy_party` mueve acompañantes automáticamente. La preparación táctica posterior ofrece una elección al jugador. También existe una entrada directa por datos de casilla. En la revisión examinada se recorre el mapa por equipos sin filtrar por `enemy_id`. Las posiciones enemigas proceden de las instancias presentes, sin una lista propia de apariciones del encuentro.

Las versiones antiguas estudiadas incluyen inicios sin preparación y una colocación secuencial. En la revisión principal el jugador elige integrante y casilla. Se proponen hasta 15 lugares en un rectángulo de 5 × 3 alrededor del líder. Dos bloques dejan 13 candidatas en el ejemplo. No se encontró revisión de una colocación aceptada. La última abre automáticamente la iniciativa. El orden de colocación no determina quién comienza.

### Pruebas aisladas y límites observados

La auditoría ejecutó lógica original con un controlador en memoria, entradas y tiempo simulados, sustituyendo ventana, gráficos y audio. Las llamadas de dibujo registradas para zona y cursor no verifican los píxeles, la audibilidad, el rendimiento ni la consola.

| Evidencia del informe de combate | Resultado y límite |
|---|---|
| T1–T4 y T6 | Tres integrantes elegibles, tres rivales presentes y ninguna unidad en turno durante la preparación. Se rechazó un bloque y el solapamiento con otro combatiente. Comenzó un enemigo o un aliado según la prueba. La última pulsación llegó a abrir también el menú del aliado. |
| T5 y T7 | La derrota cargó `game_over.json` con una habilidad aún activa en memoria. En la victoria se registró otro turno durante el cierre. Tras `testScene2.json`, el líder conservó (15,15) y 3 HP. No se demostró continuidad equivalente de todos los acompañantes. |
| T8 | El líder recuperó movimiento, pero al volver al disparador consumido quedó bloqueado sin evento activo. |
| T9 y T10, variantes de borde | Sin candidatas hubo una excepción. Una sola plaza dejó dos pendientes. Se admitió compartir lugar con un neutral. También fallaron el centrado de cámara antes del turno y un cálculo de alcance en un borde. Una entrada directa con identificador inexistente reunió a los tres enemigos. |

Las tres pruebas históricas de reglas de combate invocadas aparte fallaron en expectativas sobre tiradas, críticos y daño. La auditoría distingue esas llamadas del contexto real del atacante. No prueba un fallo universal de los ataques. Tampoco se ensayaron todas las ramas posteriores a la derrota.

### Consecuencias para Enlace Nocturno

El [contrato de A-139](PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139) permite reproducir la elección previa al turno y conservar posiciones enemigas previstas. Exige apoyo contextual, validación conjunta y respuesta ante imposibilidad. La revisión y la confirmación configurables amplían el caso histórico. El cierre entrega un resultado único y libera las restricciones propias. Las pruebas futuras deben distinguir victoria de recuperación efectiva del control.

No se adoptan por defecto el grupo fijo, el rectángulo, la incorporación de todo el mapa, la identificación por nombre, los umbrales, la iniciativa, las búsquedas históricas ni el cierre forzoso del guion. Los algoritmos y la coordinación técnica siguen abiertos. La [planificación del prototipo](ROADMAP.md#sistema-espacial-del-prototipo-de-windows) separa las pruebas espaciales del combate completo.

## Alcance implementado en 7C

El [cierre de 7C y 7C.1](../INFORME_CIERRE_ETAPA7C.md) registra la aceptación funcional del editor en Windows. En 7C.1, el visor calcula la intersección del puntero con el plano elegido y presenta el borrador. El modelo neutral valida la geometría antes de incorporar el cambio al historial. El arrastre continuo de un vértice produce una sola orden al confirmarse. La edición de una superficie completa queda fuera de esta entrega.

[7C-01 a 7C-06](PROJECT_FORMAT.md#decisiones-de-autoría-7c) amplían A-139 a A-142. El módulo neutral de escena valida contornos, referencias y cambios de marco sin Qt ni OpenGL. La ventana prepara una copia completa, valida y publica una orden de historial. El visor proyecta contornos para selección y previsualización. La generación lee los vértices con la jerarquía importada ya aplicada, suma una vez la transformación de instancia y deja la evaluación de la entidad y sus padres al modelo.

El gestor de escenas solicita consentimiento para pasar de v1 a v2. El almacén comprueba las identidades de todas las escenas y reutiliza la publicación por revisiones de A-138. El respaldo de actualización identifica las revisiones anteriores mediante una copia del manifiesto. Deben conservarse juntas. Ningún cambio incorpora simulación, navegación ni exportación.

## Generación táctica de A-143

[Contrato aprobado de 7D.2](TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel). La frontera entre responsabilidades es la siguiente. La implementación de fundamentos se describe en A-145. La generación funcional continúa pendiente.

|Responsabilidad|Entradas y resultados|
|---|---|
|Autoría|Proyecto y escena conservan modo, parámetros aplicables, geometría, asociaciones, recortes, referencias y evidencia necesaria. Cada exclusión conserva identidad independiente.|
|Generador neutral|Resuelve configuración y transformaciones mundiales. Calcula [apoyo, componentes y restricciones](SCENE_MODEL.md#geometría-táctica-de-a-143) sin depender de Qt, OpenGL ni de la selección en pantalla. La unión de exclusiones es derivada.|
|Consulta|Vectores dispersos ordenados por superficie, con índice horizontal inverso según necesidad. La consulta devuelve todos los apoyos en orden reproducible, sin capacidad fija por columna ni almacenamiento innecesario de vacíos.|
|Editor|Separa vista provisional cancelable y resultado confirmado. Inspecciona causas y navega hacia definiciones. Solo modifica autoría con historial y [persistencia recuperable](PROJECT_FORMAT.md#persistencia-táctica-de-a-143).|

### Identidad y continuidad

La identidad se compara por proyecto verificable, escena, superficie, índices y configuración canónica. Solo cuentan parámetros activos, giro normalizado y versión semántica. La equivalencia exacta debe sobrevivir a la reapertura. Una tolerancia geométrica no acredita igualdad de configuraciones. Una huella puede acelerar la consulta, pero se coteja el contexto. Una revisión interna del generador puede invalidar el cálculo sin cambiar identidad.

Distinguir qué se identifica, si existe según la política, si la referencia mantiene continuidad, si es compatible con la operación y si el cálculo está vigente. La desaparición confirmada conserva referencia y contexto. [H02](TECHNICAL_DECISIONS.md#h02) permite recuperación automática con evidencia verificable de continuidad, incluso tras edición ordinaria o restauración. Ante evidencia insuficiente queda pendiente de revisión. La confirmación expresa de la misma identidad es reversible y recuperable. Una referencia recuperada puede seguir siendo incompatible. Conservar la evidencia necesaria después de reabrir sin exigir historial exhaustivo ni persistir cada casilla.

### Vigencia y publicación

Comenzar con regeneración completa de referencia. Invalidar de inmediato al confirmar altas, bajas, duplicaciones, cambios de geometría, huecos, exclusiones, altura, ancla, transformación o ancestros, reglas o configuración efectiva. Revisar la dependencia de herencia aunque los valores coincidan hoy. Alcanzar también escenas cerradas afectadas. Nombre, filtros, cámara y guía no requieren recalcular geometría si las entradas no cambian. Reconstruir al deshacer, rehacer, recuperar o reabrir.

Distinguir vigente, pendiente, fallido y desactualizado. Estimar candidatas, memoria y temporales antes de reservar, comprobar rangos y permitir cancelación. Validar las entradas de origen al publicar. Descartar resultados tardíos y publicar conjuntamente los registros y sus índices. No ofrecer resultados parciales, fallidos u obsoletos como válidos ni deducir desapariciones de ellos. La previsualización nunca altera referencias confirmadas.

Una regeneración localizada posterior requiere equivalencia demostrada y mediciones. Cualquier representación optimizada para Dreamcast debe preservar comportamiento y correspondencia verificable con la identidad original. Quedan abiertos biblioteca, tolerancias, formato de evidencia, paralelismo, organización binaria y optimización avanzada. Ver [7D-07 a 7D-09](TECHNICAL_DECISIONS.md#7d-07) y P-161 a P-164 y P-171.

## Contratos del cálculo geométrico tras 7D.3a

[A-144](TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) consolida G01–G05 tras el cierre experimental. A-143 y H01–H04 rigen con independencia de la biblioteca. La autoría Windows proporciona geometría e identidades. La generación evalúa las fuentes y produce una representación táctica derivada y regenerable. La exportación deberá verificar la equivalencia de las conversiones por destino. El runtime Dreamcast puede requerir consultas y actualizaciones en ejecución. Queda por determinar qué se precalcula y qué implementación conviene en cada plataforma.

**Precisión de extremo a extremo.** Seguir cada dato desde el almacenamiento original y la transformación local por la composición jerárquica, evaluación mundial, proyección y conversiones hasta predicados, construcciones, áreas y clasificaciones. Distinguir tolerancias por finalidad. Un epsilon global no puede cambiar la continuidad de H03, la inclusión de bordes de 7D-04 ni los umbrales. La [pérdida en la matriz mundial](SCENE_MODEL.md#precisión-e-incertidumbre-en-7d3a) precede a la elección del algoritmo planar.

**Incertidumbre localizada.** Para cada propiedad distinguir «cumple», «no cumple» e «indeterminado». Conservar resultados parciales comprobados. Informar causa disponible, alcance y consecuencias, y bloquear las operaciones que requieran una propiedad sin verificar. Aplicar A-77–A-84 a resultados incompletos o no evaluables. Separar duda numérica, entrada inválida, operación no soportada, cancelación y error interno. Las ocho sondas demostraron políticas. Faltan detección automática general, estados y diagnósticos productivos.

**Alternativas abiertas.** Clipper2 y Boost.Geometry siguen como candidatos principales. La reconstrucción racional sobre contornos corrigió A20 con Clipper2, pero ninguna variante recuperó el corredor perdido en A09. GEOS, CGAL EPICK/EPECK y rutas propias aportan alternativas con dominios y costos distintos. El oráculo racional sirve de referencia sobre los datos recibidos. P-162, P-164, P-171 y P-173 mantienen abiertos precisión, arquitectura del generador, combinación de métodos, caché y dependencias.

## Núcleo neutral de 7D.3b

[A-145](TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) se materializa en [en_grid](../src/grid/), destino C++17 sin dependencias de enlace con el editor. Reutiliza tipos de valor de Scene y Spatial. La resolución de configuración y las operaciones de coordenadas no consultan documentos, preferencias ni selección visual. La instantánea posee una copia constante de las entradas, separa geometría de definición y mundial e incluye procedencia, revisiones, transformaciones de ancestros y diagnósticos de pérdida previa.

[Contracts.h](../src/grid/Contracts.h) distingue validar, clasificar, intersectar, restar, unir, medir área, identificar componentes, evaluar altura y calcular envolvente. Cada solicitud contiene operación, instantánea, ejecución, opciones y cancelación. El coordinador comprueba capacidades y el tipo de respuesta. Los dobles sintéticos ejercitan respuestas válidas y errores de contrato. El coordinador verifica el tipo antes de conservar una respuesta cancelada. Una respuesta incompatible se descarta y conserva el diagnóstico de contrato junto al de cancelación. No hay backend productivo.

Los estados de A-84 se separan de ejecución, completitud, vigencia y compatibilidad. La ejecución distingue pendiente y en curso. Una propiedad sin evaluar, indeterminada, no evaluable o no aplicable carece de valor conocido. Las causas distinguen incertidumbre numérica, pérdida heredada, entrada inválida, datos insuficientes, operación no soportada, recursos, cancelación, error interno y origen desconocido. El contrato permite conservar evidencia parcial con diagnósticos enlazados.

La comprobación de publicación compara ejecución, revisiones, contexto, orden y marcas conjuntas de registros e índice. El control estructural solo verifica los registros suministrados. Incluso una vista vacía puede ser coherente. Sin prueba independiente del alcance, inspectPublication mantiene la cobertura del trabajo sin verificar y publishable impide la publicación productiva. El modo de prueba solo ejercita la estructura. La vista prevé vectores dispersos por superficie y continuación en la misma publicación. Las consultas distinguen centro nominal, apoyo puntual e intersección nominal o real. El contrato expresa búsquedas por encima, por debajo o por proximidad a una altura, con empate o incertidumbre. Las consultas regionales distinguen área positiva y contacto sin área por punto o borde. La solicitud explicita si incluye esos contactos. No se impone un máximo de apoyos por columna. No se construyen índices ni se ejecutan consultas. La regeneración completa será la referencia (R04).

Las tres [suites de fundamentos](../PRUEBAS_7D3B.md) verifican estos controles en memoria. El autor aceptó los fundamentos y cerró formalmente 7D.3b mediante [CB01–CB04](TECHNICAL_DECISIONS.md#cierre-formal-de-7d3b). Quedan pendientes la generación real y los servicios completos de consulta y publicación. Los 496 bytes por candidato se midieron en el modelo original. No hay una medición equivalente del modelo corregido.

La aceptación de las comprobaciones de representabilidad es provisional. P-162 y P-164 deben tratar las configuraciones válidas que hoy se rechazan antes de habilitar generación productiva. Siguen abiertas tolerancias, representación angular y numérica, estrategia de coordenadas y selección del backend. La [hoja de ruta](ROADMAP.md#7d3--modelo-neutral-y-generación) reserva las autorizaciones posteriores.

## Diseño geométrico de 7D.3c

En [II](../INFORME_ETAPA7D3C_II.md), en_grid reutiliza en_scene. Para preparación se incorporan resolvePrecise, Nominal, verifiedIndex y prepare. El resto angular firmado conserva identidad, mientras que la presentación mundial puede redondear. Las rutas históricas de un solo double mantienen sus límites. El cálculo TRS parte de los valores locales de cada entidad. Las estimaciones sin certificar no habilitan geometría dependiente.

[A-146](TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) separa la autoridad espacial, su preparación, el cálculo por operación y la evaluación de evidencia. El núcleo neutral deberá seguir la precisión desde valores almacenados y jerarquías hasta proyección, predicados, construcciones, áreas, índices y alturas. Se distinguirán pérdida heredada, conversión insegura e incertidumbre localizada. Un marco regional deberá conservar identidad, orden y relaciones. Cambiar identidad, versión semántica o persistencia exige decisión separada (AC01).

La preparación prevista parte de superficies confirmadas y aplica una sola vez sus transformaciones pertinentes. Una instantánea derivada podrá conservar contornos mundiales, plano, proyección, límites conservadores, dependencias, referencias y diagnósticos. El núcleo mantiene índices, centro y altura. Los adaptadores deberán delimitar capacidades y verificar conversiones antes y después de cada operación sin exponer tipos de biblioteca.

Boost.Geometry 1.93.0 es candidato principal provisional para Windows. III deberá contrastar cada operación con referencias independientes, incluido el corredor A09, revisar licencias y fijar huellas. Una operación incorrecta o sin soporte fiable queda bloqueada. El autor decide antes de IV. No se impone tecnología a Dreamcast. I no incorpora proveedores ni implementa estas rutas. El alcance completo de una generación en memoria no certifica vigencia o publicación productiva.

### Aplicación de A-146 en IV

Tras la calificación de III y III.1, el autor aprobó para Windows el uso inicial condicionado de Boost.Geometry 1.93.0 con `cpp_rational`. [Generation.h](../src/grid/Generation.h) recibe proyecciones preparadas de II. Las claves y la pertenencia a superficies siguen siendo neutrales. El adaptador privado contrasta la salida regularizada con una partición racional de la fuente. Los contactos de huecos se comprueban sobre la entrada cerrada. Se conservan el centro nominal compuesto y medidas exactas derivadas en memoria. El [informe de IV](../INFORME_ETAPA7D3C_IV.md) delimita conversiones, bloqueos y presupuestos. No se incorpora un backend al runtime de Dreamcast.

## Cámaras de juego y ejecución

La separación de autoría y ejecución, la reutilización de recursos y el arbitraje se rigen por [C01](../DECISIONES_SISTEMA_CAMARAS.md#c01--cámaras-como-entidades-del-escenario), [C09](../DECISIONES_SISTEMA_CAMARAS.md#c09--prioridades-y-resolución-de-conflictos-entre-cámaras), [C16](../DECISIONES_SISTEMA_CAMARAS.md#c16--plantillas-reutilizables-de-cámaras), [C17](../DECISIONES_SISTEMA_CAMARAS.md#c17--persistencia-del-sistema-de-cámaras), [C18](../DECISIONES_SISTEMA_CAMARAS.md#c18--edición-visual-y-previsualización-de-cámaras). Los controles se coordinan con [C15](../DECISIONES_SISTEMA_CAMARAS.md#c15--permisos-de-control-de-cámara-por-parte-del-jugador), [C21](../DECISIONES_SISTEMA_CAMARAS.md#c21--controles-de-cámara-configurables).

D-24 mantiene la vista de autoría independiente. La previsualización lee una configuración de escena sin sustituir la vista del editor. F5 resuelve por modo una copia temporal y comparte personaje y navegación. La proyección no determina el comportamiento. El controlador común futuro arbitrará solicitudes, restricciones y recuperación sin cambiar la lógica ni los materiales originales. IN-09 sigue rigiendo la referencia del movimiento. P-103 y P-137 conservan los detalles técnicos pendientes. La viabilidad de efectos y exportación se verifica por destino.

## CON-1 · Construcción visual

Sketch aporta los puntos y el anclaje. Construction prepara una entidad y una vista OpenGL aislada. El historial valida la escena y recalcula el contorno de exclusión en el marco del apoyo. Viewport comparte el cubo, la iluminación y el tratamiento de cámara con F5. El tinte y la proyección son locales a cada aplicación.

Fix1 conserva la huella racional de las exclusiones cuando la transformación horizontal cardinal de raíz permite certificarla. La generación, el acceso y el movimiento comparten ese contorno. En rectángulos horizontales girados sin recortes, el movimiento puede demostrar por intervalos que todo el disco barrido queda dentro del apoyo. Esta prueba interior no certifica uniones. Anclar propone traslaciones sobre X o Z para bordes rectangulares alineados con los ejes y verifica la igualdad después de almacenar la posición en la precisión de la entidad. La conectividad sigue dependiendo del perfil y del contacto geométrico.

Fix2 reutiliza Anclar para dibujo y traslación. El radio en píxeles solo interviene en la selección de candidatos. En Mover, X y Z buscan bordes y extremos de apoyos rectangulares horizontales alineados con los ejes. Y compara cotas con proyecciones en contacto. Se vuelven a preparar los apoyos con la transformación representable antes de indicar contacto. Si queda un residuo sobre el eje de arrastre y puede compensarse trasladando la otra raíz, el editor solicita confirmación y registra ambas posiciones como una operación del historial. El diagnóstico táctico sigue evaluando el paso por separado. No hay vínculo persistente entre las figuras.

Fix3 compara extremos horizontales de apoyos con proyección rectangular alineada con X/Z. La previsualización utiliza evaluated sobre la transformación almacenada y verifica igualdad de coordenada longitudinal y cota, además del intervalo común. El eje del manipulador guía el movimiento libre. Al captar un extremo, el radio también limita el desnivel fuera del plano de pantalla y se muestra XYZ. La compensación requiere confirmación. Un giro no cardinal puede coincidir en la matriz de escena sin certificar el plano en prepareCertified. En ese caso se informa la limitación. Las aristas visuales aproximadas no se transfieren a la red ni a la exploración.

## CON-1 Fix4 · Seguridad local

Una generación parcial por incertidumbre numérica o geometría no soportada puede entregar posiciones independientes. Se comprueban estado, superficie, revisión y evidencia de celda. La cancelación y los fallos globales siguen bloqueando. Los apoyos sin plano resuelto conservan la envolvente afín de todos sus vértices como posible obstáculo para el volumen barrido. La falta de cotas impide aislarlos. La selección automática busca un origen válido y respeta una elección explícita.

En rectángulos locales horizontales asociados y sin recortes, la red y la exploración reutilizan FloorShape. Los cuatro semiplanos transformados con redondeo exterior deben contener estrictamente el disco en ambos extremos del segmento. La convexidad cubre el barrido. Se acota la pendiente por la normal y se reserva toda la banda vertical para comprobar interferencias. El plano medio da una altura representativa para dibujar y ordenar. No demuestra coincidencia de bordes. Se conservan los diagnósticos de preparación y generación. Solo las uniones con prueba geométrica independiente pueden habilitar paso. El radio del imán nunca entra en esta prueba.

## CON-1 Fix5 · Bordes certificados

La preparación de cuadriláteros conserva la evidencia exacta de cada vértice por separado. La cadena local puede cancelar la traslación del extremo antes de un giro no cardinal. edgeContact comprueba colinealidad, longitud común positiva, lados opuestos y altura afín. Las cotas disjuntas permiten rechazar. Que los intervalos se toquen no prueba igualdad.

En un rectángulo inclinado asociado sin recortes, FloorShape usa un extremo horizontal demostrado y alineado con X o Z. El borde finito se comprueba con el mismo mecanismo de uniones que las rampas dibujadas. Las otras tres desigualdades deben contener la cápsula. Siguen vigentes pendientes, esquinas, exclusiones, altura libre y controles de perfil. El cálculo oblicuo puede probar la cobertura completa de una casilla cardinal por convexidad y coincidencia exacta sobre un borde. La evidencia interior de Fix4 continúa disponible cuando no hay unión.

Un caso de dos pendientes en marcos independientes comparte dos bordes distintos de un piso. Para unir simultáneamente ambos extremos de una sola pendiente arbitraria a plataformas independientes, la traslación del extremo opuesto puede contener un término trigonométrico no representable directamente en las posiciones actuales. El certificado no convierte dicha expresión en un valor redondeado. Se requiere decisión adicional para persistir expresiones de colocación.

### A-149 · Autoría y ejecución

Las expresiones acotadas de escena v4 pertenecen a la autoría. La evaluación visual deriva del mismo origen que la preparación geométrica. La identidad de una expresión de borde compartido permite demostrar contacto sin tolerancia de tránsito. La huella, perfil, obstáculos y cobertura táctica conservan sus propios controles. La futura exportación a Dreamcast deberá convertir los puntos comunes de forma coherente, certificar de nuevo los contactos, recorridos y espacios libres tras cuantizar e informar cualquier pérdida. No se fija un formato de ejecución.

### CON-1.1 · Configuración y RUN GAME

Preferences integra las preferencias del usuario, la copia de valores iniciales por proyecto y el diálogo Configuración. Reutiliza el editor de atajos, el almacén de catálogos, la cámara existente y las señales de la barra de herramientas. La persistencia de usuario se ubica fuera de la distribución portable y del proyecto.

Visualización en F5 filtra únicamente el dibujo. Las capas de geometría, superficies, restricciones y cuadrícula son independientes de Límites, la simulación de objetivos y la resolución de cámara. La exploración solicita la cuadrícula de diagnóstico en segundo plano con una copia de la escena y los límites del generador existente. En modo táctico se reutilizan los resultados de la sesión. Destinos, selección y ruta permanecen activos con la capa de diagnóstico apagada.

### CON-1.1 Fix1 · Propuesta de origen

La carga de proyecto precede a la restauración de la vista de escena. El panel táctico recupera su cuadrícula después de cargar el proyecto. F5 recibe los mismos parámetros mediante la captura de sesión o al crear su propio panel.

En una cuadrícula sin giro con cobertura mínima, el diagnóstico de un borde sin centros vecinos considera los bordes paralelos de uniones a igual altura conectadas por pasos o alineables. Calcula las coordenadas perpendiculares módulo el lado de celda y propone centrar el arco más corto que las contiene. El valor se redondea a la precisión del control del editor. Es una propuesta de traslación de la cuadrícula, no una prueba de transitabilidad. Solo se aplica por indicación del usuario y la regeneración ejecuta las comprobaciones normales de centros, perfil, huella, restricciones y pasos. Para una sola unión, otras políticas o cuadrículas giradas, se conserva la propuesta individual previa. Ver CON1_1_FIX1.md.

### CON-2 · Evaluación de figuras

scene/Figures evalúa perfiles y volúmenes sin Qt. El visor almacena tramos derivados por entidad y comparte el resultado entre dibujo y selección. El almacén serializa la definición y vuelve a evaluarla durante la lectura. Los apoyos usan los puntos de la tapa en doble precisión, sin reconstruirlos desde el buffer gráfico. La certificación de tránsito sigue en grid.

### CON-2.1 · Separación de responsabilidades

GeometryTool proyecta los elementos de autoría sobre el visor. Editable valida y modifica una copia de la geometría, SceneCodec conserva el formato de cada entidad y Geometry deriva triángulos y UV. Motion recorta intervalos en coordenadas racionales, comprueba la igualdad de alturas y evalúa el paso por pares. La selección por distancia de pantalla no concede permisos de movimiento.

### CON-3 · Apariencia y biblioteca

TexturePanel indexa las carpetas en un hilo de trabajo y envía lotes de miniaturas al hilo de Qt. La caché en memoria compara ruta, tamaño y fecha de modificación. Una imagen indexada carece de autoridad sobre la escena. Al usarla se captura una fuente PNG con UUID. MaterialStudio trabaja sobre una escena de previsualización, aplica un cambio al historial y conserva espacio y presentaciones. Mapping calcula las coordenadas antes de triangular. Geometry mantiene los rangos por cara y Viewport usa el mismo shader para edición y juego. Las texturas OpenGL se crean según la demanda y se liberan al dejar de estar referenciadas. AppearanceCodec centraliza la representación de escena v5. El renderizado no altera el grafo de movimiento.


### [CON-3.1](CON3_1.md) · Integración local

El inspector y Construcción consultan la aplicación efectiva. El administrador prepara una escena temporal y publica un único cambio al aplicar. UVTools opera por esquina. El ensayo de importados trabaja sobre una copia aislada de StaticModel y descarta sus cambios al cerrar.


### CON-3.2 · Instancias

InstanceStyle resuelve las sustituciones por propiedad e InstanceCompatibility comprueba las huellas. Geometry conserva los rangos compartidos de posiciones y normales. Las secciones tienen sustituciones de material y, si procede, un flujo adicional de coordenadas UV. Para nodos reflejados se aplica la misma permutación de esquinas que al dibujar. Viewport usa este mecanismo en edición, previsualización y RUN GAME. No se cambian apoyos, movimiento ni geometría de colisión.


### [CON-3.3](CON3_3.md) · Bibliotecas y edición

El administrador usa una vista filtrada sobre el modelo de TexturePanel y su caché. El borrador reúne cambios de apariencia de varios objetos antes de generar un único comando de escena. La vista de edición se reconstruye al cambiar de objeto. La disposición de los dos QDockWidget vive en Editor6C, fuera de los proyectos. La colocación de las cuatro entradas integradas se resuelve mediante Definition y el generador de figuras existente. La importación temporal también puede usar el catálogo integrado y se identifica por la presencia de la malla importada. Construcción agrupa tarjetas con iconos y términos de búsqueda. Cada tarjeta usa la QAction original como acción predeterminada. Se conservan los controles y la lógica de dibujo del visor.

### [Cierre de CON-3](CIERRE_CON3.md)

La biblioteca central reutiliza las acciones de construcción y el índice de texturas. La disposición Qt pertenece al editor. El borrador de apariencia agrupa cambios entre objetos en una sola operación de historial.

## UI-01 · Áreas del editor

Un QOpenGLWidget dibuja solo las áreas visibles mediante glViewport y glScissor. Las áreas usan la misma escena, geometría, buffers, texturas, historial y controladores. Cada una conserva cámara y opciones de visualización. Los eventos se expresan en coordenadas locales del área. La sesión de juego mantiene su visor propio.

La disposición usa QMainWindow y QDockWidget con el estado Qt de versión 33. Se conservan las preferencias compatibles de CON-3.3 y se guardan por separado los datos de vistas y espacios personalizados en Editor6C. No se amplía ningún formato de proyecto. [Guía](UI01.md).

### UI-01.1

El mero tránsito del puntero no cambia la vista elegida. El rótulo y Vista activa comparten menú y acciones. El panel táctico, la visibilidad general de las casillas y la máscara de cada área se gestionan por separado. La barra Edición espacial usa QToolBar y se guarda junto con los paneles mediante saveState. Para huecos y exclusiones el perfil genera un anillo temporal en XZ sobre el plano del apoyo. El mismo camino que el dibujo libre transforma el contorno al espacio del soporte, valida y publica la edición en el historial. Se conservan los contratos de escena y las identidades existentes.

## Espacio multivista del editor · Cierre integrado

El [cierre multivista](CIERRE_UI01.md) incluye U07. Materiales y UV recuerda la pestaña en preferencias globales y recupera Material cuando la anterior es incompatible.
