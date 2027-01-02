# Modelo de escenas, entidades y componentes

## 1. Escena

Una escena es un contexto de juego con UUID único dentro de su proyecto (A-61); proyectos independientes pueden contener escenas con el mismo UUID. El modelo común para contenido 2D, 3D y mixto está aprobado. Categorías como narrativa, combate o interfaz son perfiles/propósitos posibles, no formatos separados.

Contenido conceptual: ID, nombre, configuración, entidades, jerarquía, referencias a recursos, cámaras de juego, configuración de ejecución y metadatos de editor separados.

### Persistencia de escenas

Según el [contrato de A-138](PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138), cada escena tiene un documento JSON versionado independiente del manifiesto. [6D](../INFORME_ETAPA6D.md) comprobó guardado y reapertura de composiciones y [6E](../INFORME_ETAPA6E.md) amplió las pruebas de integridad y recuperación. La v1 del prototipo admite varias escenas por proyecto y una activa a la vez. Aún carece de [definiciones de transitabilidad](#espacio-transitable-de-la-escena).

- Se restaurarán los UUID de escena y entidad, los vínculos padre/hijo, los componentes, las transformaciones locales y las referencias calificadas. La reapertura no duplicará entidades ni importará recursos de nuevo.
- La escena representará cada `ImportedHierarchyInstance` explícitamente, con su relación con la entidad contenedora, la definición compartida y el estado de autoría propio. El catálogo conservará la jerarquía interna completa y la identidad persistente de sus nodos. El nodo resuelto en una instancia seguirá siendo contextual (A-51).
- Se conservarán las referencias no resueltas aun al volver a guardar. Ante un catálogo ausente, un generador incompatible o una identidad ambigua se informará qué operaciones quedan afectadas. No se sustituirá el recurso por otro parecido ni se asignarán UUID para encubrir el problema.

Por ejemplo, dos entidades que usan el mismo faro deben volver a referenciar una única definición con los mismos nodos, cada una con su transformación y sus indicadores de edición. Cambiar una instancia deja intacta la otra. Se comprobará la equivalencia de datos aunque la previsualización no esté disponible.

## 2. Entidad y jerarquía

Una entidad tiene UUID estable, único dentro del proyecto (A-27/A-60), y se compone de componentes. Toda entidad tiene Transform obligatorio, que no puede eliminarse desde el editor. En la primera versión los componentes no tendrán UUID propio: se identifican por tipo y propiedades dentro de la entidad. Solo se considerará UUID de instancia si surge una necesidad concreta. La representación del Transform y el catálogo/dependencias de componentes siguen pendientes.

Las escenas y componentes referencian recursos mediante una referencia calificada que conserva tipo, catálogo responsable y UUID del recurso. Un UUID aislado no basta cuando el proyecto puede vincular varios catálogos; el contexto de catálogo se resuelve mediante vínculos explícitos del proyecto, sin búsquedas implícitas. Cuando corresponda, la referencia a subrecurso usa `(parentResourceUuid, subresourceUuid)` y conserva también el catálogo que administra el padre (A-67). Proyecto y catálogo tienen identidades persistentes independientes por clase; los localizadores físicos se mantienen separados (A-64–A-66). El componente conoce el contrato semántico del recurso, no su representación técnica ni ubicación. Mover o renombrar recursos no cambia referencias. El vínculo al catálogo persiste sin localizadores; su resolución verifica el UUID declarado y no sustituye el catálogo por nombre, ruta, hash o contenido. Perder una ubicación no elimina el vínculo ni referencias; los estados de resolución son distintos de integridad, compatibilidad y disponibilidad (A-69–A-72). Si se reemplaza un modelo, se revalidan los subrecursos y dependencias afectados. Duplicar una escena genera UUID nuevos para la escena y entidades duplicadas conforme a A-22/A-61. Las referencias internas se actualizan mediante correspondencias explícitas y contextuales (A-63); se conservan referencias a recursos compartidos y entidades externas salvo instrucción distinta. Copiar semánticamente el proyecto cambia su UUID e inicialmente conserva UUID internos (A-21/A-68); restaurarlo conserva su identidad. Importar proyecto o recursos mantiene el contexto de catálogos y requiere correspondencias explícitas, sin reasignaciones silenciosas (A-63/A-68). Los UUID de entidad son únicos dentro del proyecto, no en un espacio universal entre proyectos.

La jerarquía padre/hijo de entidades es acíclica y las transformaciones se heredan. En recursos importados, la jerarquía completa de nodos —incluidos nodos auxiliares— es la fuente de verdad para evaluar transformaciones; no se reconstruye desde una lista de joints. La jerarquía de nodos no implica propiedad de recursos ni relación de gameplay. Las reglas completas de reparentado, borrado de padre y preservación de transformación global siguen pendientes.

Una `Entity` puede contener una `ImportedHierarchyInstance` explícita. Esta instancia tiene identidad propia, distinta de la entidad, del recurso que aporta la definición y de cada `NodeDefinition`. La definición se conserva completa y puede ser reutilizada por varias instancias; no se crea una entidad por cada nodo importado. Cada instancia mantiene identidad y estado mutable independientes. `NodeInstance` nombra un nodo resuelto dentro del contexto de una `ImportedHierarchyInstance`; no se decide aquí una identidad persistente adicional para ese objeto contextual. La representación física y el uso de subárboles parciales siguen abiertos. También siguen pendientes si `ImportedHierarchyInstance` requiere identidad persistente y su ámbito (P-28); A-51 no le asigna UUID.

## 3. Componentes previstos

La siguiente lista es una previsión conceptual, no un catálogo aprobado ni un compromiso de primera versión:

| Grupo | Tipos conceptuales |
|---|---|
| Fundamental | Transform, Visibility, Activation |
| Visual | MeshRenderer, SpriteRenderer, BillboardRenderer, MaterialReference |
| Cámara | Camera, CameraTarget, CameraController |
| Colisión | Collider, CollisionLayer, TriggerArea |
| Animación | Skeleton (referencia conceptual; ver §4), AnimationPlayer, AnimationController, SpriteAnimator |
| Gameplay | Character, Enemy, Interactable, EventReceiver, Health, Inventory; habilidades, aprendizaje/dominio, propiedades defensivas, descubrimiento e investigación, configuración de IA individual/grupal (A-102–A-131) |
| Audio | AudioSource, AudioListener |

El catálogo distingue el recurso utilizado de sus consumidores: una entidad o componente puede referenciar una Action, Image, Material, animación u otro recurso, y un mismo recurso puede tener múltiples consumidores. Cambiar la asignación de un consumidor no cambia por sí solo la identidad del recurso.

Las representaciones técnicas se asocian a las identidades lógicas mediante el registro de correspondencias del catálogo. Las relaciones pueden ser uno a varios, varios a uno o no tener contraparte directa. Custom Properties y `extras` pueden transportar UUID sujetos a validación de formato, ámbito, unicidad y procedencia; su ausencia no autoriza asociaciones inventadas. Se diagnostican colisiones y se requiere resolución explícita. Los estados diferencian identidad embebida/verificada, recuperada, asignada localmente, confirmada, duplicada, ambigua y perdida/no verificable. La evidencia y el linaje pueden describir cambios estructurales, sin inferir continuidad semántica porque persista un UUID.

La identidad compuesta no convierte automáticamente cada nodo, sampler, canal, primitive, accessor ni otro elemento técnico en subrecurso visible. Esa visibilidad se decidirá explícitamente según utilidad para autoría, edición, reutilización y runtime. Las escenas siguen compartiendo el modelo común de entidades y componentes para contenido 2D, 3D y mixto.

El catálogo distingue archivos asociados que componen un recurso de dependencias hacia recursos independientes. Las dependencias directas declaradas son autoritativas y las transitivas se calculan. La escena guarda únicamente sus referencias UUID; el detalle de archivos, dependencias y ubicaciones se consulta al catálogo. Recursos externos también tienen UUID propio.

Los componentes deben agregarse, inspeccionarse y validarse desde el editor. Transform no puede quitarse. Los componentes desconocidos se preservan y generan advertencias; si una escritura no puede garantizar esa preservación, se bloquea. Quedan por definir el catálogo inicial, las dependencias, esquema y valores predeterminados.

### Habilidades y comportamiento de IA

Las habilidades son recursos independientes y reutilizables; personajes y clases no son sus definiciones. Definiciones/clases condicionan qué se puede aprender, mientras cada instancia guarda su aprendizaje y dominio. El modelo distingue lo conocido, lo disponible para aprender, lo registrado en la tienda compartida, lo bloqueado temporalmente por transformación, lo habilitado en un contexto y lo elegible para activación automática. Cambiar clase, forma o definición no borra aprendizaje. No hay límite de habilidades equipadas.

Las habilidades admiten varias categorías, efectos ordenables con condiciones, objetivos flexibles y requisitos separados de aprendizaje/ejecución. Configuraciones globales de uso/progresión se heredan mientras no haya excepción individual; pérdida de dominio por inactividad solo tiene regla global. El contexto limita dónde se usa, sin cambiar la definición. Una ejecución iniciada no se interrumpe; esto no altera las interrupciones aprobadas para transiciones de movimiento libre. Habilidades automáticas respetan costos y límites y pueden encadenarse con límite global.

Enemigos/NPC usan el mismo sistema. La configuración individual de IA puede cambiar entre comportamientos y usar plantillas reutilizables; grupos configurables coordinan roles extensibles y pueden colaborar sin perder identidad. No se añade memoria individual. Los críticos y acciones adicionales siguen el sistema unificado A-105/A-121. Todos estos son contratos conceptuales, no un esquema de componentes ni un algoritmo; véanse A-119–A-131 y P-78–P-88.

## 4. Nodos, mallas, skins y animación

La jerarquía general de nodos describe las relaciones padre/hijo de una definición importada y es la fuente de verdad para evaluar sus transformaciones locales y globales. Conserva nodos auxiliares aunque no tengan geometría, no sean joints o no correspondan a una entidad visible del editor. No equivale a la jerarquía de entidades ni a una lista de joints. La jerarquía de entidades organiza instancias y componentes de la escena; una definición de recurso y una `ImportedHierarchyInstance` tienen identidades distintas. Los cuatro conceptos `Entity`, `ImportedHierarchyInstance`, `NodeDefinition` y `NodeInstance` no se intercambian: la entidad contiene la instancia explícita, la definición conserva el grafo importado compartible y el nodo instancia contextualiza esa definición para resolver referencias dentro de una instancia concreta.

La transformación de la entidad contenedora y la contribución de la raíz importada son independientes. Ambas se conservan y participan en la transformación final; no se sobrescriben, eliminan ni fusionan destructivamente. El orden de composición, su fórmula, los espacios intermedios, las reglas definitivas de escala/rotación y el efecto del reparentado no están fijados y requieren especificación matemática y pruebas.

Un `MeshResource` contiene datos compartibles e inmutables de geometría. Una instancia de malla en una escena o personaje referencia ese recurso y puede asociarse a un `SkinBinding`; tener una malla no exige una skin. Un personaje puede tener varias instancias de malla y varios bindings. No se establece correspondencia uno a uno entre personaje, entidad, objeto de Blender, malla, esqueleto o skin.

`SkeletonResource` representa datos compartibles e inmutables de esqueleto. `SkinDefinition` define el contexto en el que nodos desempeñan roles de joint; no es sinónimo de `SkeletonResource`, `SkinBinding` ni `ImportedHierarchyInstance`. La identidad conceptual de un rol joint es `(SkinDefinitionIdentity, NodeDefinitionIdentity)`: el joint no es un tipo universal de nodo ni requiere UUID independiente. El mismo nodo puede desempeñar roles en distintas definiciones de skin o actuar como nodo auxiliar en otro contexto. Los índices son localizadores técnicos, no identidad. P-29 mantiene abiertos los detalles de persistencia de los nodos importados. P-30 y P-31 mantienen abierta la identidad propia y el ámbito de `SkinDefinition` y `SkinBinding`. El `SkinBinding` es independiente de esos roles: representa la asociación concreta con una instancia de malla, referencia los roles aplicables y conserva sus propias inverse-bind matrices, no en un recurso compartido. Los detalles de pesos, influencias por vértice, índices y representación neutral requieren especificación y validación técnica.

`AnimationClipResource` es un recurso compartible que puede animar cualquier target admitido por el modelo, incluidos nodos auxiliares que no sean joints y objetos no esqueléticos. Los canales conservan la identidad persistente del `NodeDefinition` targeteado; el reproductor resuelve ese target dentro del contexto de la `ImportedHierarchyInstance` concreta hacia el `NodeInstance` correspondiente. Se distinguen la identidad del target, su resolución contextual y el estado mutable de reproducción/pose. El clip puede compartirse entre instancias compatibles con estado de reproducción independiente. Identidad no implica compatibilidad: para usarlo con otra definición se requiere una asociación explícita y verificable que conserve procedencia y evidencia. Nombres, índices, rutas o similitud superficial no prueban esa compatibilidad. La pérdida, duplicación o ambigüedad de un target produce diagnósticos y no reasignación automática. Un clip puede contener tracks parciales; blending, retargeting, looping y múltiples reproductores no se definen aquí.

Los recursos importados se tratan como compartibles e inmutables. Tiempo de reproducción, pose evaluada y estado mutable de deformación pertenecen a cada instancia, de modo que instancias distintas puedan usar los mismos recursos sin compartir estado de ejecución. La importación preserva `STEP`, `LINEAR` y `CUBICSPLINE`, o informa explícitamente cualquier conversión que haga. La cobertura de herramientas no está demostrada por esta definición.

## 5. Escenarios mínimos para validar el modelo

### Personaje 2D

Entidad con transformación, referencia a sprite/atlas (mecanismo pendiente), animación por cuadros, visibilidad, orden/profundidad y datos narrativos. El orden de composición y su relación con cámara/espacio 3D no están definidos.

### Personaje 3D

Entidad con una o más instancias de malla, materiales, cero o más bindings, jugador/controlador de animación y datos de personaje. Debe soportar origen Blender en el flujo de recursos. Los contratos semánticos de nodos, roles de joint, recursos, bindings, clips e interpolación están aprobados; su importación, deformación, compatibilidad y límites Dreamcast requieren investigación y pruebas. DMS no se da por compatible.

### Objeto con colisión independiente

La geometría visual y Collider son componentes/referencias independientes: no se presupone que el collider copie límites de malla. La representación de formas, escalas y capas y la resolución de colisiones siguen pendientes. Las [zonas de activación](#eventos-en-la-escena) de A-133 se definen por su función sin imponer un componente de colisión concreto.

### Cámaras

Debe distinguirse cámara de juego de cámara de edición. La cámara de edición pertenece a metadatos del editor; la cámara de juego es contenido ejecutable. A-133 permite alternar entre cámaras de juego en una secuencia. La coordinación técnica de prioridad y activación queda abierta en P-103. La [presentación narrativa](#presentación-narrativa-en-la-escena) distingue también la cámara virtual 2D.

### Escena mixta

Debe poder describir entorno 3D, sprites superpuestos, texto/elementos narrativos y UI sin dividirlos en sistemas de escena incompatibles. La composición, profundidad, orden y diferencias entre OpenGL y PVR requieren decisión y pruebas.

### Composición visual de escenarios 3D mediante assets

El editor contempla una biblioteca de assets reutilizables, selección de assets para escenarios, colocación de instancias en una escena 3D, modificación de posición, rotación y escala, duplicación y organización, y edición visual de escenarios completos. La composición forma parte de los datos de autoría de la escena y deberá poder reabrirse para edición. El prototipo permite guardarla desde 6D. El ensayo sin proyecto sigue siendo temporal. Un recurso puede tener múltiples instancias en una o varias escenas; cada instancia mantiene transformación y estado propios sin duplicar la identidad del recurso. Este requisito amplía la autoría de `Entity`, componentes, jerarquía y `Transform` ya descritos; no introduce un modelo paralelo ni implica que cada nodo importado sea una entidad.

Se distinguen cuatro operaciones: importar un asset al catálogo, crear una instancia, colocar y organizar esa instancia en una escena, y editar la composición del escenario. Importación y composición están relacionadas, pero no son la misma operación. Quedan por definir el esquema de instancias y la integración definitiva de las herramientas con el renderer. El usuario señaló `Motor_rpg_3d` como antecedente de composición. Los [hallazgos sobre eventos y movimiento](ARCHITECTURE.md#9-antecedentes-del-prototipo) se documentan por separado.

## 6. Transformaciones

A-16 fija X a la derecha, Y hacia arriba, Z de profundidad, metros y sistema diestro. La jerarquía completa de nodos es fuente de verdad para evaluar transformaciones.

**Convenciones provisionales de PE-08.** Se conservan inicialmente las del [prototipo](../PROTOTIPO.md#alcance-de-las-decisiones). Para las entidades se usa origen local fijo, ángulos Euler en grados, vectores columna, matrices por filas, transformación local `T × Rz × Ry × Rx × S` y global `globalPadre × local`. Los límites de los controles y el redondeo de la interfaz no definen la precisión de almacenamiento.

Se conservan por separado la transformación de entidad y la contribución de la raíz importada (A-52). Los parámetros geométricos de una primitiva pertenecen al recurso. Escalar una entidad no modifica el generador ni las demás instancias. Siguen abiertos TRS, pivotes, escalas, espacios, composición definitiva, reparentado y conversiones de importación y por destino (P-03, P-04, P-21 y P-25).

El pivote debe ser independiente de límites de geometría y collider. La jerarquía aplica evaluación de transformaciones locales/globales, con fórmula de composición por precisar. La fórmula candidata de skinning `D_j(t) = inverse(G_m(t)) * G_j(t) * IBM_j` es solo una hipótesis pendiente de validación matemática y de convenciones; no constituye contrato.

## 7. Datos de juego frente a metadatos de editor

La [clasificación de PE-07](PROJECT_FORMAT.md#pe-07-estado-del-editor) se aplica por documento. El seguimiento de cambios sin guardar debe distinguir estos casos.

| Acción | Efecto previsto |
|---|---|
| Editar una entidad, su transformación o una cámara del juego | Modifica datos de juego de la escena. |
| Ocultar o bloquear una entidad en el editor | Modifica metadatos compartidos persistentes. Se recuperan al reabrir. No afecta a la visibilidad, activación o interacción en el videojuego. |
| Mover la cámara de edición, seleccionar o ajustar la cuadrícula de edición | Cambia preferencias personales locales. El proyecto conserva su estado de modificación. |
| Previsualizar una colocación sin confirmarla | Es trabajo temporal. No añade una entidad al documento. |

Un cambio compartido marca el documento correspondiente como modificado. Los datos exclusivos de edición se excluyen de la exportación. La ubicación física de los metadatos queda abierta (P-06). El historial de deshacer y rehacer no persistirá inicialmente. El [registro de recuperación](PROJECT_FORMAT.md#pe-10-integridad-y-recuperación) debe sobrevivir a la interrupción de un guardado.

## Espacio transitable de la escena

[A-139](TECHNICAL_DECISIONS.md#a-139--sistema-espacial-transitabilidad-y-movimiento) amplía la escena común. El [contrato funcional](PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139) distingue lo que el autor define, lo que se calcula y lo que sucede en una partida. Estos conceptos no prescriben componentes, estructuras de código ni campos del formato v1.

### Propiedad, anclaje y apoyo

La escena posee cada superficie con su identidad y contorno. Una superficie puede existir sin entidad asociada. Una misma entidad puede anclar varias. El recurso visual, la instancia importada, la entidad y cada superficie tienen funciones distintas. La asociación sigue la [jerarquía de transformaciones](#6-transformaciones), sin asignar un UUID genérico a cada componente ni cambiar la propiedad de los recursos.

Al generar desde un objeto seleccionado en el viewport, el inspector permite elegir caras o candidatos. El resultado confirmado se edita y guarda independientemente del modelo. Otras instancias que comparten recurso permanecen intactas. Una plantilla de biblioteca permite instanciar definiciones con procedencia y personalizaciones propias. Regenerar, actualizar una plantilla, desactivar la generación o eliminar el anclaje requiere evaluar las referencias afectadas. Ocultar la capa de trabajo solo cambia la vista.

| Elemento | Efecto espacial |
|---|---|
| Superficie | Aporta geometría de apoyo horizontal, inclinada o más compleja. Puede superponerse en X/Z con otras a distintas alturas. La selección visual del impacto más próximo no determina el piso del personaje. |
| Hueco | Retira el apoyo en el contorno y contexto indicados. Una caída requiere una transición reglada. |
| Exclusión | Conserva el apoyo y restringe su uso. Un escritorio puede excluir suelo y ofrecer otra superficie encima. |
| Volumen de restricción | Limita el espacio tridimensional disponible para un cuerpo o recorrido. Se edita por separado aunque se genere desde una entidad. Ni una malla visible ni una zona de evento implican ese bloqueo. |
| Nivel | Agrupa opcionalmente entidades y superficies con identidad de nivel, nombre, orden, color y altura de referencia. Aislarlo o cambiar la referencia de colocación no mueve a sus miembros ni crea conexiones. |

Los huecos y exclusiones se vinculan a superficies o entidades con alcance vertical. Los controles distinguen creación manual, generación, visibilidad y eliminación. Los [contratos aprobados](TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c) precisan la propiedad y la evaluación sin alterar las reglas funcionales de A-139.

### Identidad y cambios de espacio

**A-140.** Cada superficie pertenece a una escena y tiene UUID persistente único dentro del proyecto para su clase. Una referencia tipada conserva proyecto, escena y UUID de superficie. El anclaje opcional es independiente. Renombrar, editar dimensiones, transformar o reasociar conserva la identidad previa validación. Una copia obtiene nuevos UUID y remapea las referencias internas correspondientes sin cambiar las externas válidas. Eliminar o introducir incompatibilidades exige analizar dependencias y resolver explícitamente los conflictos, sin reasignaciones ambiguas ni reparaciones silenciosas.

**A-141.** Las superficies independientes guardan geometría en coordenadas de escena. Las asociadas la guardan en coordenadas locales de entidad. Trasladar, rotar o escalar la entidad o sus padres modifica la geometría evaluada sin cambiar la identidad ni exigir reescribir el contorno local. La evaluación incorpora cada contribución aplicable una sola vez, incluidas las de entidad, instancia y jerarquía importada. Permanecen las [convenciones matemáticas provisionales](#6-transformaciones).

Al asociar, desvincular o cambiar de anclaje se conserva por defecto la geometría global. Si la conversión no puede representarse correctamente se rechaza o se solicita resolución explícita, sin aproximación silenciosa. Todo cambio de transformación relevante exige reevaluar compatibilidad. Una incompatibilidad se diagnostica sin eliminar, regenerar ni reasignar automáticamente el apoyo. Cambiar el modelo visual tampoco lo regenera.

Por ejemplo, al pasar una pasarela del espacio de escena al de una entidad, sus vértices mundiales deben coincidir antes y después. Si luego se mueve el padre, la pasarela acompaña al conjunto. Al desvincularla se conserva su ubicación global actual. El historial, el guardado y la recuperación deben mantener identidad, geometría y asociación según [A-142](PROJECT_FORMAT.md#contratos-espaciales-de-escena).

### Posición y cuadrícula táctica

Una posición apoyada conserva la superficie y las coordenadas relativas. La geometría evaluada y las transformaciones permiten obtener la posición mundial. Se distinguen apoyo, transición, falta temporal de apoyo y posición inválida. Ante una referencia inválida se informa la causa. Las coordenadas mundiales por sí solas no autorizan cambiar de apoyo.

Cuando existe configuración efectiva, la escena comparte una [retícula cuadrada X/Z](#geometría-táctica-de-a-143). Origen, orientación, tamaño y política de cobertura proceden del proyecto o del conjunto propio de la escena. La retícula de colocación personal sigue bajo PE-07. La casilla se deriva para una superficie e índices enteros en el contexto verificable de escena y configuración. Un mismo par de índices admite calle y pasarela con alturas, ocupantes y accesos distintos.

Para evaluar un destino se distinguen cuatro preguntas.

1. ¿La cobertura completa, el centro incluido o el porcentaje configurado permiten crear la candidata?
2. ¿Hay apoyo en el centro horizontal obligatorio y espacio para las dimensiones del personaje?
3. ¿Son válidos el patrón completo, los desniveles permitidos, los giros y la continuidad entre apoyos?
4. ¿Las restricciones actuales, las ocupaciones y las reservas permiten terminar allí?

Un fallo de centrado no habilita puntos alternativos dentro de la casilla. En exploración la posición sigue siendo continua. Para una criatura de varias casillas, el ancla ocupada fija la posición lógica. Cada elemento conserva su apoyo. La orientación del dibujo y la cámara no giran la huella. Un giro lógico inválido conserva la orientación anterior.

### Recorridos, ocupación y transporte

La continuidad real y las restricciones generan conexiones ordinarias salvo exclusión de autoría. En una unión entre suelo y rampa se verifica cada sentido. Un salto, una escalada o una caída requieren transición explícita. Los accesos por punto, segmento o región pertenecen a los apoyos de entrada y salida. Las alternativas conservan sus condiciones, costos y destinos por sentido. La exploración usa el acceso continuo y la táctica deriva centros compatibles. En ambas se comprueban dimensiones, huella y recorrido, salvo las excepciones de [7B-25](PROJECT_FORMAT.md#7b-25--validación-espacial-y-excepciones).

La ocupación describe presencia efectiva. Una reserva protege temporalmente un destino o parte del recorrido. Se actualiza durante el avance y se libera al terminar, fallar o cancelar cuando corresponda. Poder atravesar un lugar no autoriza terminar en él. Cerrar un acceso invalida planes afectados sin borrar la definición. Se respetan [las rutas y las ejecuciones activas](#eventos-en-la-escena).

Un pasajero transportado conserva apoyo y posición relativa salvo movimiento autorizado. Esto no exige reparentarlo. Un ascensor vertical puede mantener centros compatibles. Si una plataforma lateral pierde alineación, se mantiene la presencia espacial del pasajero en transporte. Solo se recupera la ocupación táctica tras comprobar centros, altura, patrón, restricciones y disponibilidad en la misma retícula global. Las acciones permitidas durante el transporte y las salidas obedecen a [7B-23](PROJECT_FORMAT.md#7b-23--transporte-táctico).

### Regiones y participantes

| Concepto | Pregunta que resuelve |
|---|---|
| Zona de activación (D-31 y D-32) | ¿Qué presencia, entrada, salida o interacción puede solicitar el encuentro? |
| Región de despliegue (7B-27) | ¿Dónde puede colocarse cada integrante antes de confirmar? Puede ser fija o relativa a una entidad y abarcar varios apoyos. |
| Región de combate (7B-30) | ¿Dónde rigen los límites del encuentro y qué ocurre al alcanzarlos? Puede comprender toda la escena. |
| Participación (7B-31) | ¿Quién interviene, en qué bando y cuándo? La presencia solo cuenta si la regla de incorporación lo establece. |

Una región de acceso a una conexión cumple otra función. Las regiones pueden coincidir por configuración. Cambiarlas obliga a comprobar posiciones, ocupaciones y reservas. La preparación valida la formación completa antes del primer turno. Un refuerzo debe poder entrar de forma válida y una retirada puede dejar la entidad en escena. La actividad ajena al encuentro se configura aparte. El [estado de partida](PROJECT_FORMAT.md#7b-34--estado-espacial-de-partida) conserva los cambios necesarios sin sobrescribir las definiciones.

## Integridad y disponibilidad de recursos

Los diagnósticos de escenas y entidades siguen el mismo contrato no propietario de A-77–A-84 que los diagnósticos de catálogo: identifican el objetivo y alcance sin alterar ni poseer sus datos, y se aplican también a componentes, recursos, subrecursos, importadores y exportadores. Severidad no equivale a impacto; se comunica por operación qué está afectado y qué permanece disponible, considerando dependencias (A-76–A-79). Validar escenas es no destructivo: no modifica datos ni ejecuta reparaciones, migraciones o normalizaciones implícitas o silenciosas. Una corrección exige acción explícita y precondiciones comprobadas, y si afecta varios archivos usa el mecanismo recuperable aprobado, preservando información desconocida (A-80).

Cada ocurrencia conserva identidad individual temporal; su correlación entre ejecuciones es opcional y nunca equivale al UUID de escena, entidad o recurso (A-81). Relaciones y agrupaciones no fusionan diagnósticos. Los derivados declaran sus causas, pueden tener varias, y se reevalúan sin perderse mientras persista alguna causa (A-82/A-83). Los resultados diferencian Válido, Inválido, Incompleto, No evaluable y No aplicable. Un resultado incompleto conserva lo comprobado e indica lo que falta y por qué; no es éxito y la falta de evidencia no acredita un defecto (A-84). El esquema concreto, taxonomía, correlación, causalidad, interfaz, cálculo de impacto y política de correcciones permanecen abiertos en P-45, P-47–P-53 y P-48.

Cada validador de escenas y recursos representa una responsabilidad identificable, declara entradas, alcance, dependencias y resultados, puede ejecutarse por separado o componerse, y no duplica comprobaciones de otros ni modifica los datos inspeccionados. La composición y sus resúmenes conservan cada resultado, diagnóstico y procedencia (A-85, A-89). La compatibilidad se evalúa por plataforma y operación: las restricciones de Dreamcast no se aplican a la edición general, y la información de capacidad faltante se indica como incompleta o no evaluable. Los diagnósticos identifican contexto de plataforma, operación y elemento cuando corresponda (A-86).

## Sistemas de juego: vulnerabilidades e investigación

El modelo de gameplay admite vulnerabilidades extensibles e independientes de resistencias e inmunidades. La evaluación de vulnerabilidad se separa del cálculo de daño y otros efectos, y su interacción/orden se configura por proyecto. Las acciones y efectos declaran si pueden explotarlas; se requiere impacto y aplicación efectiva del efecto, aunque no haya daño numérico. Curación y mejoras no las explotan por defecto. Aturdimiento y acciones adicionales siguen las condiciones de combate táctico de A-105.

El descubrimiento se registra por vulnerabilidad, con alcance por enemigo, especie/tipo o categoría, y puede compartirse entre grupo, conservarse por personaje o compartirse bajo condiciones. Persiste durante la partida en los casos establecidos por A-108; persistencia entre partidas es configurable. Visibilidad y precisión del conocimiento son configurables por proyecto/enemigo. Las transformaciones defensivas completas o parciales pueden invalidar conocimiento que dejó de describir el valor vigente; el historial no se presenta como actual. Investigación configura probabilidades/condiciones, consecuencias de fallo y recompensas combinables. Plantillas reutilizables admiten personalizaciones e historial/versionado, sin dependencias entre plantillas (A-102–A-118).

La semántica aprobada no fija el esquema de componentes, fórmulas, serialización, algoritmo de resolución de prioridades, persistencia del conocimiento ni combinación/actualización de personalizaciones. Estos aspectos siguen pendientes en P-70–P-77.

La validación de exportación incluye recursos y dependencias obligatorios del resultado solicitado, evalúa destino y capacidades runtime, e identifica conversiones, pérdidas y características no soportadas con diagnósticos trazables al elemento y operación. Informa el alcance evaluado y lo excluido; requisitos obligatorios ausentes impiden declararla válida. La validación no demuestra que el paquete se haya generado o verificado. Las conversiones requieren diagnóstico, pero su aprobación automática o explícita sigue pendiente (A-88, P-58–P-60). Se pueden reutilizar evaluaciones previas solo si continúa demostrada su validez para los objetos, dependencias, reglas, versión y configuración; si el alcance de un cambio es incierto, se reevalúan. La procedencia de resultados reutilizados identifica su ejecución anterior (A-90).

Los perfiles rápida, completa y exportación configuran el mismo sistema. La ejecución comunica comprobaciones realizadas, omitidas o no realizadas, no presenta la rápida como completa y no omite silenciosamente requisitos obligatorios de exportación (A-91). Cada evaluación se vincula a un estado identificable de proyecto, catálogos y contexto relevante, incluyendo revisiones o huellas, validador, configuración, plataforma y tiempo. Cambios durante la evaluación afectan resultados pertinentes; los resultados incompatibles o desactualizados se identifican, y solo se conservan parciales de objetos sin cambios con validez demostrada (A-92). La validación permanece no destructiva y no impone bloqueos innecesarios; mecanismos concretos permanecen abiertos en P-54–P-57.

Las referencias conservan identidad aunque el recurso este dañado, no disponible o tenga una dependencia faltante. Identidad, disponibilidad, integridad, compatibilidad y capacidad operativa son dimensiones independientes (A-73–A-76). Un problema localizado no invalida recursos restantes: solo se utilizan recursos cuya independencia e integridad puedan verificarse. El editor informa el problema y bloquea las operaciones que dependan de los datos afectados; ante dependencias faltantes conserva recurso y referencias y bloquea solo las operaciones que requieran esa dependencia. No repara ni reconstruye datos automáticamente. La validación por recurso/subestructura y la representación de estados parciales siguen pendientes (P-44-P-45).

La consulta, edición, modificación, importación, eliminación, exportación y guardado se evalúan de forma independiente según identidad, acceso, integridad, compatibilidad, dependencias y preservación. Un catálogo válido sin permiso de escritura puede consultarse en solo lectura. Para esquemas futuros se permite lectura cuando sea segura y se bloquean escrituras que puedan perder información desconocida; abrir no ejecuta migraciones automáticas (A-75-A-76). Los criterios técnicos de lectura segura y la matriz de capacidades siguen pendientes (P-46-P-47).

Las operaciones de escena, catálogo e importación siguen las etapas aplicables de solicitud, preparación, evaluación de precondiciones/conflictos, autorización, aplicación, publicación y resultado. Preparar no ejecuta y confirmar autoriza un plan identificado; no anticipa el resultado. La identidad y el registro de una operación describen su alcance y efectos previstos sin confundirse con UUID de escena, entidad o recurso. Antes de aplicar se vuelven a comprobar precondiciones, y los cambios relevantes del plan se reevalúan (A-93/A-94). Las operaciones multiarchivo coordinan consistencia lógica y física por separado. La recuperación conserva evidencia de lo aplicado, publicado y pendiente; estados inciertos no se presentan como completados. Rollback y roll-forward son opciones conceptuales por evaluar, no reglas universales (A-95/A-96). Los mecanismos siguen pendientes en P-61–P-69.

## Sistema de misiones y narrativa

Las escenas pueden aportar acontecimientos narrativos a las misiones: seleccionar una respuesta, revelar información, finalizar una conversación, tomar una decisión o desencadenar un acontecimiento puede actualizar directamente misiones y objetivos, sin exigir un evento intermedio creado manualmente. La integración contempla decisiones explícitas e implícitas y conserva la separación entre escena, diálogo, sistema de eventos y recurso de misión. El modelo funcional completo —incluidos progreso, visibilidad, finales, historial, diario, presentación y guardado por partida— está definido en [Formato de proyecto](PROJECT_FORMAT.md#sistema-de-misiones-a-132).

La escena narrativa no adquiere propiedad de la definición ni de la instancia de misión. Los vínculos entre estos recursos son explícitos y validables conforme a las identidades del proyecto. La definición se conserva aparte del progreso de instancia guardado; cada partida mantiene su progreso. El sistema de eventos compartido gestiona las restricciones de estado del evento y el orden determinista de las ocurrencias simultáneas. Cada misión y cada objetivo conservan las reglas de cómputo de acontecimientos de A-132. Los marcadores de objetivos son elementos de presentación asociados al estado de misión/objetivo sobre entidades o lugares relevantes de la escena; no implican brújula, rutas ni navegación. La serialización del vínculo diálogo/decisión/misión, la evaluación y las capacidades de destino quedan pendientes en P-89–P-94.

## Eventos en la escena

La referencia funcional es [Eventos y scripting (A-133)](PROJECT_FORMAT.md#eventos-y-scripting-a-133). Una ocurrencia que actualiza un objetivo puede proceder de la narrativa o de una acción de juego. Se distingue del recurso ejecutable y de sus ejecuciones. El enlace técnico con misiones y diálogos queda abierto en P-89, P-91 y P-96.

| Elemento | Relación con la escena |
|---|---|
| Vinculación de evento | La entidad referencia la definición por tipo, catálogo y UUID. El estado de activación pertenece por defecto a cada vinculación. Compartir la definición no comparte el estado temporal de sus ejecuciones. |
| Páginas | La página seleccionada por condiciones y prioridad puede cambiar presentación, colisiones e interacción de una entidad conservando su UUID y estado propio. El cambio se coordina con ejecuciones en curso según D-33 a D-38. |
| Zonas dinámicas | La posición y extensión vertical permiten distinguir zonas superpuestas en planta. Una zona puede acompañar a una entidad móvil. Mostrarla u ocultarla en el editor o en el juego para depurar es independiente de su activación (D-31 y D-32). |
| Cinemáticas | Las pistas de la secuencia reutilizable se relacionan con cámaras de juego, entidades y recursos mediante referencias explícitas. El control recuperado al omitir la secuencia respeta restricciones de otros eventos (D-23 a D-26). |
| Rutas | La ruta reutilizable se aplica a una instancia de personaje u objeto. Los destinos pueden referirse al escenario, a la posición y orientación iniciales de la entidad o a la transformación de otra entidad. Las líneas y puntos visibles en pruebas sirven al diagnóstico y quedan separados de los marcadores de misión (D-46 a D-51). |

En escenarios compartidos por exploración libre y combate táctico, los desplazamientos de personajes respetan superficies transitables, capacidades y transiciones verticales sin exigir físicas. Se mantienen las interrupciones admitidas en movimiento libre y la resolución completa de toda habilidad iniciada en ambos modos (A-120). Las rutas respetan las [transformaciones de escena](#6-transformaciones) sin determinar su fórmula de composición.

Al descargar una escena, una ejecución puede finalizar, quedar suspendida hasta el regreso o persistir (D-29). Conservar la referencia a una entidad no garantiza que esté disponible para actuar sobre ella. La resolución en esos casos y la representación de vínculos, páginas, zonas, secuencias y rutas quedan abiertas en P-97, P-99 y P-101 a P-104. A-133 no fija un esquema de componentes ni asigna UUID adicionales a componentes.

## Presentación narrativa en la escena

El [sistema de novela visual y diálogos (A-134)](PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134) aplica el modelo común de A-04. La escena conserva su identidad de proyecto. Una vinculación permite usar el mismo diálogo del catálogo en distintos contextos. Cada ejecución mantiene su punto de lectura y el estado de presentación de sus participantes.

| Caso de composición | Qué debe poder representar la escena |
|---|---|
| Novela visual completa | Fondos, personajes 2D, animaciones, texto y música sin dependencias obligatorias de un mapa o una cámara 3D. |
| Conversación durante la exploración | El escenario 3D permanece visible. El nombre y el retrato de la intervención pueden cambiar sin sustituir la entidad del mundo. |
| Secuencia mixta | Entidades y cámaras 3D coordinadas con personajes y capas 2D, retratos, ilustraciones y animaciones mediante las pistas de A-133. |

### Personajes y recursos compartidos

La intervención puede pedir una expresión de la biblioteca de un personaje. La representación depende del contexto. Un retrato, un sprite completo o por capas y una pose de un modelo 3D pueden representar la misma expresión. La pose evaluada, los cambios de apariencia, el énfasis temporal del hablante y la reproducción pertenecen a cada instancia. Cambiar la boca de un personaje o atenuar a otro no modifica los recursos compartidos.

En 3D rigen los [contratos de jerarquía y animación](#4-nodos-mallas-skins-y-animación). Se preservan las contribuciones de la entidad y de la raíz importada. Los canales de un clip se resuelven dentro de la instancia de jerarquía correspondiente y su uso con otra definición exige compatibilidad explícita y verificable. Las correspondencias de expresiones y poses siguen abiertas en P-109.

### Capas y cámaras

- **Composición 2D.** Las distribuciones de personajes, las capas de un personaje y las de un fondo tienen funciones distintas. Las capas de fondo pueden desplazarse a velocidades diferentes para crear profundidad. Una CG o un video pueden ocupar una región o la pantalla completa, con texto superpuesto. El orden de dibujo, la transparencia y las transiciones deben poder coordinarse con la profundidad de la escena 3D.
- **Cámara narrativa 2D.** Encuadra personajes y fondos y puede desplazarse o cambiar de escala mientras el cuadro de diálogo permanece fijo. Al restaurar el encuadre se recuperan la posición y la escala correspondientes.
- **Cámara de juego 3D.** Controla la vista del mundo y puede participar junto con la cámara narrativa en la [secuencia cinematográfica](PROJECT_FORMAT.md#cámara-y-cinemáticas-d-24-a-d-26). Los movimientos de presentación respetan las [transformaciones](#6-transformaciones) y las reglas de movimiento de las entidades.
- **Cámara de edición.** Pertenece a los metadatos del editor. La vista de composición permite previsualizar las cámaras de ejecución sin convertir el encuadre de trabajo en contenido del juego.

El grafo de diálogos describe el flujo de la conversación. Sus nodos y conexiones no forman parte de la jerarquía de entidades ni de la jerarquía importada de un modelo. Volver a un listado de temas es compatible con la jerarquía acíclica de entidades. La posición de un nodo en el editor se distingue de la posición del personaje en la escena.

Quedan pendientes la correspondencia entre pantalla y mundo, las reglas de composición y transparencia por backend, la coordinación de cámaras y la exportación por destino (P-03, P-08, P-103, P-110, P-116 y P-122). Esta descripción no fija componentes adicionales ni presupone paridad entre Windows y Dreamcast.

## Interfaces y HUD en la escena

En el modelo común de A-04, una escena puede utilizar una [interfaz del catálogo](PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) también usada por otras escenas. La función asignada, el contexto y las prioridades permiten resolver una variante o la predeterminada disponible (UI-18 y UI-19). Pasar de exploración a combate puede cambiar la composición y las acciones ofrecidas en el mismo escenario. Los datos de la unidad siguen perteneciendo a la instancia de juego.

### Capas y espacios de referencia

| Espacio | Anclaje y relación con la cámara | Ejemplo |
|---|---|---|
| Pantalla 2D | La distribución usa la pantalla o el panel contenedor, sus márgenes y la resolución de diseño. Un elemento fijo conserva su anclaje al cambiar el encuadre 3D o mover la cámara narrativa 2D. | Barra de recursos alineada al borde inferior. |
| Mundo 3D proyectado a pantalla | La cámara de juego proyecta la referencia del mundo con su desplazamiento relativo. La interfaz sitúa el elemento 2D a partir de la proyección y actualiza su posición al moverse la referencia o la cámara. | Nombre asociado a una unidad en movimiento. |
| Mundo 3D | La referencia sitúa el elemento en el espacio de la escena. Su orientación puede ser fija o mirar hacia la cámara. La presentación debe contemplar profundidad y obstáculos. | Indicador sobre una puerta. |

UI-09 admite tamaño constante en pantalla o dependiente de la distancia, distancia máxima, oclusión por obstáculos o superposición y visibilidad según eventos y estados. Los marcadores de misión respetan el [seguimiento único de A-132](PROJECT_FORMAT.md#diario-e-interfaz-del-jugador) sin guiar al jugador por el escenario. Mostrar un modelo dentro de un panel (UI-03) requiere evaluar aparte la vista, el recorte y el costo de esa región.

La composición coordina estas capas con la [presentación narrativa](#capas-y-cámaras), incluidos fondos, retratos y cuadros de diálogo. El árbol de componentes de interfaz organiza contenedores y anclajes. Sus conexiones de navegación pueden ser circulares aunque la jerarquía de contenedores deba ser acíclica. El orden visual entre capas, el destinatario de los controles y la pausa se configuran independientemente (UI-02). La cámara de edición, el zoom del lienzo y las guías son metadatos de autoría.

### Referencias e instancias del mundo

El vínculo espacial puede apuntar a una posición, una entidad identificada en el proyecto o un nodo de una [jerarquía importada](#4-nodos-mallas-skins-y-animación). Para seguir el mismo nodo en dos personajes que comparten un modelo, cada indicador debe resolver la `NodeDefinition` en la `ImportedHierarchyInstance` de su personaje. El `NodeInstance` resultante aporta la transformación evaluada en su pose actual, con las contribuciones de la entidad y de la raíz importada. Se conservan los nodos auxiliares sin exigir un joint ni crear una entidad por nodo.

Cambiar de escena, perder la cámara o descargar la entidad puede dejar una referencia temporalmente sin resolver. Conservar su identidad no garantiza que se pueda proyectar. Se deben distinguir ausencia de contexto, referencia rota, punto fuera de campo y ocultamiento elegido por el autor. Quedan pendientes la respuesta en cada caso, la continuidad de la interfaz y sus esperas, las convenciones de proyección y la composición por destino (P-03, P-08, P-28, P-29, P-99, P-103, P-124 a P-126 y P-129).

## Controles y entidades en la escena

Con [A-136](PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136), una misma escena puede pasar de exploración a combate o superponer un diálogo sin que cada entidad tenga que interpretar botones o teclas. Los usos de acciones, contextos y perfiles siguen las [referencias del catálogo](#2-entidad-y-jerarquía). El foco, los controles mantenidos y los bloqueos activos pertenecen a la ejecución. Cambiar de perfil conserva la identidad de las entidades y las preferencias del jugador son independientes de la partida.

| Situación | Qué corresponde a la escena y sus sistemas |
|---|---|
| Interacción con una entidad | La acción lógica puede solicitar interactuar con una puerta. La zona 3D, la página activa de esa puerta y las condiciones del [evento vinculado](#eventos-en-la-escena) determinan si procede, incluso si hay otra puerta en el mismo lugar de un piso distinto. |
| Desplazamiento y cursor táctico | El escenario, la cámara de juego o la orientación del personaje pueden servir de referencia para interpretar la dirección (IN-09). La cámara de edición queda fuera. La dirección puede guiar el desplazamiento continuo o un paso discreto del cursor. Seleccionar una casilla no la vuelve transitable ni crea conexiones entre alturas. |
| Giro de cámara durante el movimiento | Si una secuencia gira la cámara con el control mantenido, se podrá recalcular la dirección o conservarla hasta soltarlo o volver a la posición neutra. El sistema de movimiento determina la velocidad y respeta las [transformaciones](#6-transformaciones), las capacidades del personaje, las transiciones verticales y las interrupciones admitidas en exploración libre. |
| Control manual y rutas | Un evento puede bloquear la entrada de movimiento manual y desplazar al personaje mediante una ruta programada. Al devolver el control se mantienen otros bloqueos y se aplica IN-05. Desconectar el mando no cancela una habilidad iniciada en exploración o combate (A-120). |

En una [escena mixta](#presentación-narrativa-en-la-escena), una interfaz superpuesta puede consumir una confirmación mientras otra acción compatible sigue disponible. La [composición del HUD](#interfaces-y-hud-en-la-escena) conserva sus reglas de visibilidad, interacción y foco. El indicador junto a una entidad mostrará la asignación vigente. La coordinación técnica con cámaras, movimiento, foco y transiciones queda abierta en P-103, P-104, P-125 y P-135 a P-137.

## Audio en la escena

El [sistema de audio de A-137](PROJECT_FORMAT.md#sistema-de-audio-a-137) admite desde un diálogo sin escenario 3D hasta un combate en varios pisos. Una escena podrá referenciar fuentes, ambientes, contextos y perfiles mediante el [catálogo compartido](#2-entidad-y-jerarquía). Los nombres `AudioSource` y `AudioListener` de la lista de componentes son orientativos. No se añaden UUID de componente ni se fija un esquema.

### Emisores, instancias y receptor

| Elemento | Relación con la escena |
|---|---|
| Emisor | Una posición, entidad, objeto móvil, zona o nodo contextualizado podrá aportar la referencia y el desplazamiento. Se configurarán activación, alcance mínimo y máximo, atenuación y panoramización espacial. Una confirmación de menú podrá sonar sin anclaje espacial. |
| Reproducción | Cada paso o voz mantendrá estado, posición temporal y operaciones propios, aun si comparte emisor, recurso o datos derivados. El canal asignado puede cambiar durante la ejecución. |
| Ambiente | Una zona o un evento podrá activar varias capas independientes. Sus instancias podrán coexistir con las de otra zona durante una transición. La prioridad musical y la de admisión de reproducciones cumplen funciones distintas. |
| Receptor | Los eventos podrán situarlo en el personaje, otra entidad, una posición o la cámara de juego, incluida la táctica. Su posición y orientación determinan cómo se evalúan distancia y dirección. |

Si dos personajes comparten modelo y clip, cada emisor vinculado a una mano resolverá la `NodeDefinition` dentro de la `ImportedHierarchyInstance` del personaje correspondiente. El `NodeInstance` aporta la transformación evaluada en esa pose. Se conservan ambas contribuciones de entidad y raíz, así como los nodos auxiliares sin rol de joint. Las [reglas de jerarquía y compatibilidad](#4-nodos-mallas-skins-y-animación) exigen diagnosticar referencias perdidas, duplicadas o ambiguas sin reasignación automática.

Al girar la cámara táctica con el receptor en el personaje, la orientación de escucha sigue la referencia del personaje. Si el receptor sigue a la cámara, el giro de esta sí interviene en la panoramización. La [cámara narrativa 2D](#capas-y-cámaras) puede encuadrar el diálogo sin desplazar el receptor del mundo. La cámara de edición y la visualización de alcance en las pruebas pertenecen a la autoría.

### Zonas acústicas y superficies de contacto

Una zona acústica define propiedades sonoras en un volumen 3D. Puede superponerse con otras, con prioridades configurables, y distinguir interior, exterior y pisos. Son independientes la transmisión de un obstáculo, su visibilidad, la posibilidad de atravesarlo y los disparadores de una [zona de eventos](#eventos-en-la-escena). Por ejemplo, una puerta de vidrio cerrada puede dejar ver el exterior y atenuar sus sonidos. Un script podrá variar la transmisión o las propiedades de zona de inmediato o gradualmente. Falta resolver la combinación de zonas y el costo de la oclusión (P-102 y P-147).

El perfil sonoro podrá asociarse a una superficie transitable, plataforma, zona, objeto o geometría independientemente de su textura. Si una pasarela cruza sobre una calle, un paso en la pasarela usará el contacto a esa altura aunque coincida en planta con el pavimento. En exploración continua y combate por casillas se consultará el apoyo o contacto real para la acción, teniendo en cuenta al personaje, calzado, equipo, transformación y objeto implicado. La posición del cursor táctico no acredita contacto. Se conservan las reglas de movimiento y transiciones verticales sin exigir físicas.

### Marcadores y continuidad

Los [marcadores opcionales de animación](PROJECT_FORMAT.md#au-10-sincronización-con-animaciones) 2D y 3D podrán pedir un sonido o comunicar un acontecimiento al motor común de A-133. El instante se evalúa en la animación de cada instancia. Al acelerar una marcha se adelanta el siguiente apoyo sin acelerar automáticamente el sonido. Los ciclos, fotogramas omitidos y mezclas o transiciones deberán respetar la política de disparo sin duplicar ni perder marcas. Un marcador de contacto resolverá el perfil sobre la superficie efectiva. La correspondencia con clips de Blender sigue pendiente (P-09, P-26, P-28, P-29 y P-148).

Los resultados del combate determinan qué se representa. Un sonido de impacto no decide el acierto ni aplica daño. Un cambio de página, el bloqueo del movimiento manual o una desconexión mantienen las reglas de las rutas programadas y de las habilidades iniciadas (A-120, A-127, A-128 y A-136).

Al destruir una entidad o descargar el escenario se distinguirán la disponibilidad de la referencia, la duración de la reproducción y la conservación de los datos compartidos. La [política de ciclo de vida](PROJECT_FORMAT.md#au-15-ciclo-de-vida) podrá mantener música independiente aunque desaparezca el emisor de un efecto. Las esperas, las pausas concurrentes y la restauración por contexto se coordinarán con D-28 a D-30, P-99, P-100, P-115 y P-145.

## Autoría espacial en 7C

La [edición visual aceptada en 7C.1](../INFORME_CIERRE_ETAPA7C.md) permite elegir por UUID entre superficies superpuestas y mover vértices de apoyos, huecos y exclusiones en su plano. En superficies asociadas se convierte el resultado al marco local de la entidad. La operación conserva las identidades y admite deshacer y rehacer. Mover el apoyo completo después de crearlo queda registrado en [P-172](TECHNICAL_DECISIONS.md#edición-futura-de-superficies-completas).

Las [decisiones 7C-01 a 7C-06](PROJECT_FORMAT.md#decisiones-de-autoría-7c) concretan A-139 a A-142. Cada apoyo guarda su contorno y los de sus huecos y exclusiones. Un hueco retira geometría de apoyo. Una exclusión restringe su uso. La superposición en planta conserva cada UUID, incluso al cruzar una rampa. El nivel agrupa entidades y superficies con una altura de referencia opcional para colocar. Aislar los contornos de un nivel es una preferencia de vista.

El anclaje determina el marco de todos los vértices del apoyo. La geometría global se evalúa a demanda. Al cambiar el anclaje se convierte también cada región. Al duplicar una rama se remapean sus apoyos y regiones, conservando las referencias válidas a niveles. Al duplicar la escena se remapean también los niveles. Antes de quitar la rama se enumeran apoyos, regiones afectadas y pertenencias. El autor elige desvincular, reasociar o eliminar con sus regiones, o cancela la operación completa. Se conserva el nivel.

## Geometría táctica de A-143

[7D.2](TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) define el modelo aprobado. Sus fundamentos en memoria se detallan en A-145. Las superficies de exploración libre y táctica conservan identidad, propietario, asociaciones y transformaciones de A-140 y A-141. Los niveles son organizativos. No determinan la altura ni limitan la cantidad de apoyos de una columna.

### Marco de la escena

Con [modo y configuración efectivos](PROJECT_FORMAT.md#documentos-y-resolución-del-modo), todas las superficies usan el mismo lado positivo s en metros, origen de esquina O en X/Z y rotación θ en grados, positiva de +X hacia +Z. Normalizar ángulos equivalentes. No existe parámetro Y de la retícula. Los proyectos nuevos comienzan con lado 1 m, origen (0,0), giro 0° y mínimo 75 %, modificables. El tamaño del personaje y la guía de colocación del editor son independientes de estos valores.

En orden (X,Z), los ejes son `u=(cos θ,sin θ)` y `v=(−sin θ,cos θ)`. Para un punto horizontal p, los índices con signo son `i=floor(((p−O)·u)/s)` y `j=floor(((p−O)·v)/s)`. El piso matemático de −0,2 es −1. El centro horizontal obligatorio es `O+s[(i+½)u+(j+½)v]`. No se ofrecen puntos alternativos. Comprobar finitud, rango, representabilidad y recursos antes de generar.

Evaluar el plano mundial del apoyo en el centro, después de aplicar la jerarquía y las escalas a la definición asociada. Para un punto de ese plano (x₀,y₀,z₀) y normal mundial n, la altura es `y=y₀−[nₓ(x−x₀)+n_z(z−z₀)]/n_y` si hay apoyo inequívoco y el divisor es válido. Son posibles cotas negativas y pendientes. No atribuir apoyo a la prolongación del plano sobre un hueco. Conservar la incertidumbre si no se puede resolver de forma fiable.

### Cobertura y centro

Para una casilla horizontal Q y una única superficie proyectada S con huecos H, definir `P = Q ∩ (S ∖ H)`. La cobertura es área(P)/s². Se exige área positiva incluso con mínimo 0 %. Un contacto puntual o lineal sin área no genera casilla. Evaluar por separado cada superficie, incluso si coincide exactamente con otra en altura y posición.

|Política|Condición adicional|
|---|---|
|Completa|El apoyo cubre toda la casilla horizontal.|
|Centro incluido|El centro pertenece al apoyo geométrico.|
|Porcentaje mínimo|La fracción alcanza o supera el umbral. El redondeo visual no participa en la comparación.|

Borde y vértices exteriores pertenecen al apoyo. Borde y vértices de un hueco carecen de apoyo. Borde y vértices de una exclusión pertenecen a la región restringida. Si la clasificación es dudosa, intentar un cálculo más robusto. Si persiste la incertidumbre, diagnosticar resultado indeterminado e impedir uso táctico sin desplazar vértices ni centros.

Ejemplo analítico de [7D-12](TECHNICAL_DECISIONS.md#7d-12). Un hueco central de 0,2 × 0,2 m en una casilla de 1 m² apoyada en el resto deja 96 % de cobertura. Se genera al 75 %, pero el centro carece de apoyo. La existencia por cobertura no acredita disponibilidad ni compatibilidad de ocupación.

### Componentes y restricciones

[H03](TECHNICAL_DECISIONS.md#h03) determina los componentes sobre P por continuidad bidimensional. Un punto o un tramo sin anchura como único puente no fusionan áreas. Un borde común dentro de una unión bidimensional continua y las costuras artificiales del recorte o triangulación no crean islas. Una conexión de anchura positiva verificable puede unir áreas. No se fija anchura mínima funcional ni se confunden tolerancias numéricas con dimensiones de personajes. Conservar incertidumbre y diagnosticarla sin corregir contornos.

Sumar sin duplicación las áreas de todos los componentes de la misma superficie. Conservar cantidad de componentes, cobertura total, clasificación del centro y área de su componente cuando sea inequívoca. Una sola casilla por clave aunque haya islas. No sumar áreas entre superficies. La continuidad geométrica no implica conectividad funcional.

Según [H04](TECHNICAL_DECISIONS.md#h04), para la unión U de exclusiones aplicables, `R = P ∩ U`. Medir área(R) una sola vez, incluso ante superposición, anidación o coincidencia. No descontar R de P para generar casillas ni cambiar los componentes. Donde coincidan hueco y exclusión no hay apoyo que restringir. Conservar las identidades responsables y clasificar por separado la relación del centro con la restricción. Una exclusión aplicable que alcanza el centro restringe su uso. Una parcial alejada del centro no bloquea automáticamente toda la casilla. Sin perfil la compatibilidad queda sin evaluar.

### Identidad de casilla

Proyecto, escena, UUID de superficie, índices y contexto canónico verificable distinguen los apoyos, incluso superpuestos. La altura se evalúa y no identifica la casilla. Cambios de marco, política, geometría, altura o restricciones exigen reevaluación. Una referencia no resuelta mantiene identidad y causa. [H02](TECHNICAL_DECISIONS.md#h02) exige continuidad demostrable para recuperación automática de la misma identidad. Si no se demuestra, queda pendiente de revisión y admite confirmación expresa reversible. Nunca reasignar por cercanía, nombre, orden o coincidencia geométrica. Recuperarla no garantiza compatibilidad. Véase la [vigencia de los resultados](ARCHITECTURE.md#vigencia-y-publicación).

### Precisión e incertidumbre en 7D.3a

[A-144](TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) conserva A-143 y H01–H04. La ampliación ensayó fragmentos de una misma superficie, costuras y bordes compartidos frente a contactos puntuales y corredores positivos. Aplicar H03 sobre la unión por identidad. Evaluar por separado cobertura, centro bajo 7D-04 y restricciones de H04 incluso si dos apoyos coinciden en proyección. Las comprobaciones multinivel fueron sintéticas. Queda pendiente la integración con escenas 3D reales del editor.

En la sonda de `Scene::worldMatrix` de `Scene.cpp`, un padre en +100.000.000 m y un hijo a 0,25 m locales dieron 100.000.000 m frente a 100.000.000,25 m esperados. Ampliar después la matriz de `float` a `double` no recupera el desplazamiento. La composición experimental en `double` y el cambio a origen regional lo conservaron en los escenarios medidos. P-03 y P-162 siguen abiertos. No cambia `Transform`.

Cada propiedad puede cumplir, no cumplir o quedar indeterminada. Si se comprueba la cobertura pero se desconoce el número de componentes, conservar la cobertura y diagnosticar causa, alcance e impacto. Impedir usos dependientes del conteo. Las sondas de G02 no establecen un detector general ni un esquema de estados. G03–G05 dejan abiertas precisión e implementación sin extender la autoría de 7C.

### Fundamentos en memoria de 7D.3b

[A-145](TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) diferencia la definición en escena o en el marco local del anclaje y su evaluación mundial. El tipo mundial separado evita tratar un resultado ya transformado como otra definición. Los huecos y exclusiones conservan identidad y asociaciones. La instantánea admite plano mundial y pérdida de precisión heredada. No modifica Transform ni ejecuta transformaciones del editor.

[Grid.cpp](../src/grid/Grid.cpp) usa double para proyectar sobre los ejes de 7D-02 y piso matemático en índices de 64 bits con signo. La convención semiabierta de índices no sustituye 7D-04. Se normaliza a [0°, 360°) con bases cardinales exactas. Si el ángulo normalizado no recupera exactamente el resto negativo original, la resolución no es evaluable. Al proyectar sobre un índice entero se comprueban pérdidas en la resta del origen y la división. Se rechazan conversiones fuera de rango, medios pasos no representables y pérdidas detectadas al sumar el desplazamiento al origen. El mero hecho de que la reproyección quede dentro de la casilla no acredita el centro. En ejes cardinales se comprueba también el retorno exacto al medio paso. Son guardas conservadoras y no una prueba general de exactitud.

El autor cerró formalmente 7D.3b y aceptó provisionalmente estos controles. En la [sonda independiente de CB02](TECHNICAL_DECISIONS.md#cierre-formal-de-7d3b), con lado 1 m y giro 0°, el origen X de 0,1 m dejó sin evaluar los 20 centros. Con 0,25 m se aceptaron los 20. Los giros −0,1° y −10,1° tampoco pudieron normalizarse con los controles actuales. Son configuraciones válidas. P-162 y P-164 deben tratar estas pérdidas y rechazos antes de habilitar la generación real de 7D.3c, aún sin autorizar.

La clave conserva proyecto, escena, superficie, índices y contexto por valor, incluido el umbral solo para mínimo y la versión semántica. La altura, la evidencia, el proveedor y la revisión de ejecución quedan fuera. Una referencia conserva la clave original aunque no pueda probarse su continuidad.

[Model.h](../src/grid/Model.h) distingue candidata, existente, descartada, indeterminada y no evaluada. La altura del plano puede conocerse sobre un hueco sin acreditar posición apoyada. La cobertura sobre Q puede conocerse sin determinar componentes. R se expresa por separado respecto del área positiva de P. Sobre evidencia determinada, la cobertura completa contradice un centro dentro de un hueco y el apoyo nulo contradice un centro interior. Un centro interior requiere el área de su componente aun si hay varios. Si falta, la comprobación queda incompleta. La incertidumbre numérica se conserva en la propiedad afectada. Las [pruebas sintéticas](../PRUEBAS_7D3B.md) contrastan invariantes con valores suministrados. Siguen pendientes el cálculo real de P, U y R, la precisión definitiva y la integración con escenas.

### Generación geométrica prevista en 7D.3c

[A-146](TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) conserva las superficies confirmadas, incluidas las procedentes de cara o caja. Una malla visual no aporta apoyo por sí sola. En [II](../INFORME_ETAPA7D3C_II.md), la preparación parte de la definición independiente o anclada. La evaluación mundial conserva contornos, plano o cotas disponibles y diagnósticos por superficie. La instancia visual no establece el marco del apoyo. La clave contextual mantiene proyecto, escena, superficie, índices y configuración canónica, sin altura ni identidad adicional por componente.

Q es el cuadrado cerrado de área s². La indexación por piso sigue siendo semiabierta. Para cada superficie se evalúa P = Q ∩ (S − H) en X/Z, con la frontera exterior incluida y los huecos y sus fronteras sin apoyo. Un contacto de área cero no genera casilla. El mínimo es inclusivo y la política de centro requiere apoyo en el centro nominal. Ambas exigen área positiva. La política completa exige pertenencia de toda Q, incluidas fronteras. Una frontera de hueco tangente puede impedirla aunque el área dé 100 %. Las exclusiones quedan sin evaluar y no reducen P.

La altura del centro único se obtendrá del plano mundial cuando el divisor vertical sea fiable. No acredita por sí sola posición apoyada. H03 de A-143 exige continuidad bidimensional, sin costuras artificiales ni fusión por un punto o línea. Un corredor positivo verificable conserva la unión. Si el centro pertenece a fronteras de varios componentes, se conserva su apoyo y se distingue la pertenencia múltiple de incertidumbre numérica. No se elige arbitrariamente un componente ni se duplican casillas. I solo contrasta estos requisitos con el modelo disponible.

## Autoría de cámaras de juego

Véanse las formulaciones originales sobre entidades, proyecciones, edición y referencias en [C01](../DECISIONES_SISTEMA_CAMARAS.md#c01--cámaras-como-entidades-del-escenario), [C03](../DECISIONES_SISTEMA_CAMARAS.md#c03--tipos-de-proyección-de-cámara), [C18](../DECISIONES_SISTEMA_CAMARAS.md#c18--edición-visual-y-previsualización-de-cámaras), [C20](../DECISIONES_SISTEMA_CAMARAS.md#c20--desaparición-pérdida-y-recuperación-de-objetivos).

C01, C03, C17, C18 y C20 vinculan la identidad estable de una entidad a su transformación, óptica y comportamiento individuales. La referencia al objetivo distingue al personaje de sesión y las entidades por identidad. Nombre y visibilidad no sustituyen a la identidad. Cada modo puede elegir una cámara de escena. Una referencia rota requiere diagnóstico sin sustitución implícita. Los indicadores y el volumen de edición no aparecen en la ejecución. Las futuras plantillas tendrán identidad de recurso distinta de la entidad.

## CON-1 · Construcción visual

Piso y pared usan UUID de entidad, centro, giro Y y escala del cubo unitario. La cota superior del piso y la base de pared se mantienen al cambiar su espesor o altura desde Construcción. La cara principal es +Y o +Z local respectivamente. El apoyo opcional es una superficie face anclada a la cara superior con UUID propio. La exclusión opcional de pared proyecta su base sobre el apoyo horizontal elegido y debe quedar estrictamente dentro, sin contactos ni cruces. Es una restricción de ese apoyo incluso al elevar la pieza. Desvincular antes de eliminar el apoyo. Se mantienen A-143 y las reglas de cámara.

## CON-1 Fix4 · Edición de rampas

Construcción → Editar rampa… trabaja con apoyos de cuatro vértices y dos extremos horizontales de distinta altura. Inicio corresponde al borde del primer vértice. El centro fijo conserva su posición mundial. La inclinación es atan2(final − inicial, longitud horizontal). El rumbo se mide de +X hacia +Z. La edición de longitud conserva las cotas y recalcula la pendiente.

La previsualización usa el borrador del visor. Al aplicar se convierte el contorno al marco del apoyo y se valida la escena. Se conserva UUID, vínculo, nivel y recortes. La malla visual y los vecinos permanecen en su sitio. El historial y la regeneración siguen el circuito de edición de superficies. Un cambio puede interrumpir el paso o separar el apoyo de la malla. Las pruebas de interior se derivan de la transformación actual y no se serializan.

## CON-1 Fix5 · Pivote de colocación

Anclar puede proponer un padre sin malla para un plano raíz inclinado sobre X o Z. Se requiere confirmación. El padre conserva la rotación, el hijo conserva escala, malla y UUID. La traslación local del hijo coloca el extremo sobre el eje antes de girar. El apoyo conserva su identidad y sus coordenadas locales. El vecino permanece independiente. Se usan entidades y transformaciones existentes. No se serializan conexiones.

Para trasladar u orientar la figura completa, seleccionar el pivote. Mover el hijo respecto del pivote cambia su posición relativa y puede invalidar el contacto. Al comparar candidatos, el editor revisa los bordes certificados y avisa si se pierde una unión. La comparación geométrica no sustituye la regeneración de rutas para el perfil activo.

### A-149 · Posición local construida

La posición construida define el punto de apoyo del pivote local en el espacio del padre. Trasladar cambia la base, rotar y escalar conservan el pivote. La copia de una figura recibe los valores por copia. Separarla o eliminarla no edita las demás. Se vuelven a evaluar apoyos y contactos. El anclaje construido se limita a bordes compatibles de figuras raíz. Las jerarquías previas se conservan. Ver [escena v4](PROJECT_FORMAT.md).

### CON-1.1 · Escena de inicio

La escena inicial v4 contiene una sola entidad de cámara asignada a exploración y táctica. Los modelos, personajes y superficies se añaden posteriormente por acción del autor. Las escenas adicionales conservan la opción de empezar vacías. Ocultar una capa de prueba no cambia entidades, regiones ni apoyos. Sigue pendiente ampliar el anclaje a bordes de orientación arbitraria. En este incremento no se modifica la certificación geométrica.

### CON-2 · Figuras

Construction puede referenciar una definición inmutable de figura. Cada modificación reemplaza la definición en la instantánea de la entidad. El perfil, el tipo de operación y sus parámetros son autoritativos. Las caras evaluadas conservan bucles independientes de los triángulos de dibujo. Las superficies transitables siguen siendo explícitas y pueden asociarse por UUID a una tapa compatible. Ver [formato v5](PROJECT_FORMAT.md).

### CON-2.1 · Autoría directa y movimiento

El plano elegido es temporal. La figura creada mantiene una transformación independiente. La conversión explícita sustituye la fuente geométrica, conserva el UUID y los parámetros de origen y almacena la geometría local editada en la instantánea. Una cara renderizada puede incluir varios triángulos internos. Los apoyos derivados no editados pueden actualizarse al confirmar. Se protege el trabajo manual y se rechazan cambios incompatibles con referencias y restricciones. Los contactos interiores se derivan de la escena. No requieren cortar el suelo ni crear vínculos persistentes. Ver [CON-2.1](CON2_1.md).

### CON-3 · Apariencia

Cada entidad de construcción puede tener una apariencia. La aplicación específica de cara tiene prioridad sobre la de región, luego la general y por último el acabado de construcción. La configuración de aplicación incluye marco, proyección, transformación y, opcionalmente, UV por esquina. Una edición compartida explícita cambia el material con el mismo UUID en su escena. Una variante particular conserva el origen de imagen y recibe identidad de material independiente. Las UV explícitas de aplicación se superponen a las originales y se pueden quitar. Las caras y los índices internos de triangulación son independientes. Los cubos usan un adaptador de presentación que no convierte ni sustituye el componente de construcción. La transparencia no afecta restricciones, apoyos ni colisiones.


### Apariencia de instancia glTF

Los datos son opcionales e inmutables dentro de cada estado del historial. La región sustituye las propiedades indicadas y hereda las demás de la instancia o de la fuente. Las UV se resuelven por esquina antes de transformar la textura. Una región ambigua acepta material y transformación en conjunto, pero bloquea las UV particulares. Se permite descartar expresamente solo las UV, heredar la región o restablecer toda la instancia. El material compartido se modifica únicamente por operación explícita y las aplicaciones bloqueadas impiden la edición conjunta. Véase [formato de escena](PROJECT_FORMAT.md).


### [CON-3.3](CON3_3.md) · Bibliotecas y edición

Las colocaciones nuevas de cubo, esfera, cilindro y plano desde la biblioteca son figuras paramétricas de formato 1. Utilizan la referencia de cubo portadora establecida para figure. La lectura y la identidad de las antiguas primitivas permanecen intactas. Los modelos importados conservan su referencia original.

### [Cierre de CON-3](CIERRE_CON3.md)

Las personalizaciones viven en la escena. La resolución por instancia mantiene aislada la definición compartida. Cancelar conserva las aplicaciones ya confirmadas y descarta únicamente la sesión pendiente.

## Espacio multivista del editor · Cierre integrado

Las vistas del [espacio multivista](CIERRE_UI01.md) comparten entidades, selección e historial. Ocultar una capa o el panel táctico conserva los datos de movimiento. Los perfiles de huecos y exclusiones producen contornos del apoyo y mantienen sus reglas diferenciadas.
