# Modelo de escenas, entidades y componentes

## 1. Escena

Una escena es un contexto de juego con UUID único dentro de su proyecto (A-61); proyectos independientes pueden contener escenas con el mismo UUID. El modelo común para contenido 2D, 3D y mixto está aprobado. Categorías como narrativa, combate o interfaz son perfiles/propósitos posibles, no formatos separados.

Contenido conceptual: ID, nombre, configuración, entidades, jerarquía, referencias a recursos, cámaras de juego, configuración de ejecución y metadatos de editor separados.

## 2. Entidad y jerarquía

Una entidad tiene UUID estable, único dentro del proyecto (A-27/A-60), y se compone de componentes. Toda entidad tiene Transform obligatorio, que no puede eliminarse desde el editor. En la primera versión los componentes no tendrán UUID propio: se identifican por tipo y propiedades dentro de la entidad. Solo se considerará UUID de instancia si surge una necesidad concreta. La representación del Transform y el catálogo/dependencias de componentes siguen pendientes.

Las escenas y componentes referencian recursos mediante una referencia calificada que conserva tipo, catálogo responsable y UUID del recurso. Un UUID aislado no basta cuando el proyecto puede vincular varios catálogos; el contexto de catálogo se resuelve mediante vínculos explícitos del proyecto, sin búsquedas implícitas. Cuando corresponda, la referencia a subrecurso usa `(parentResourceUuid, subresourceUuid)` y conserva también el catálogo que administra el padre (A-67). Proyecto y catálogo tienen identidades persistentes independientes por clase; los localizadores físicos se mantienen separados (A-64–A-66). El componente conoce el contrato semántico del recurso, no su representación técnica ni ubicación. Mover o renombrar recursos no cambia referencias. Si se reemplaza un modelo, se revalidan los subrecursos y dependencias afectados. Duplicar una escena genera UUID nuevos para la escena y entidades duplicadas conforme a A-22/A-61. Las referencias internas se actualizan mediante correspondencias explícitas y contextuales (A-63); se conservan referencias a recursos compartidos y entidades externas salvo instrucción distinta. Copiar semánticamente el proyecto cambia su UUID e inicialmente conserva UUID internos (A-21/A-68); restaurarlo conserva su identidad. Importar proyecto o recursos mantiene el contexto de catálogos y requiere correspondencias explícitas, sin reasignaciones silenciosas (A-63/A-68). Los UUID de entidad son únicos dentro del proyecto, no en un espacio universal entre proyectos.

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
| Gameplay | Character, Enemy, Interactable, EventReceiver, Health, Inventory |
| Audio | AudioSource, AudioListener |

El catálogo distingue el recurso utilizado de sus consumidores: una entidad o componente puede referenciar una Action, Image, Material, animación u otro recurso, y un mismo recurso puede tener múltiples consumidores. Cambiar la asignación de un consumidor no cambia por sí solo la identidad del recurso.

Las representaciones técnicas se asocian a las identidades lógicas mediante el registro de correspondencias del catálogo. Las relaciones pueden ser uno a varios, varios a uno o no tener contraparte directa. Custom Properties y `extras` pueden transportar UUID sujetos a validación de formato, ámbito, unicidad y procedencia; su ausencia no autoriza asociaciones inventadas. Se diagnostican colisiones y se requiere resolución explícita. Los estados diferencian identidad embebida/verificada, recuperada, asignada localmente, confirmada, duplicada, ambigua y perdida/no verificable. La evidencia y el linaje pueden describir cambios estructurales, sin inferir continuidad semántica porque persista un UUID.

La identidad compuesta no convierte automáticamente cada nodo, sampler, canal, primitive, accessor ni otro elemento técnico en subrecurso visible. Esa visibilidad se decidirá explícitamente según utilidad para autoría, edición, reutilización y runtime. Las escenas siguen compartiendo el modelo común de entidades y componentes para contenido 2D, 3D y mixto.

El catálogo distingue archivos asociados que componen un recurso de dependencias hacia recursos independientes. Las dependencias directas declaradas son autoritativas y las transitivas se calculan. La escena guarda únicamente sus referencias UUID; el detalle de archivos, dependencias y ubicaciones se consulta al catálogo. Recursos externos también tienen UUID propio.

Los componentes deben agregarse, inspeccionarse y validarse desde el editor. Transform no puede quitarse. Los componentes desconocidos se preservan y generan advertencias; si una escritura no puede garantizar esa preservación, se bloquea. Quedan por definir el catálogo inicial, las dependencias, esquema y valores predeterminados.

## 4. Nodos, mallas, skins y animación

La jerarquía general de nodos describe las relaciones padre/hijo de una definición importada y es la fuente de verdad para evaluar sus transformaciones locales y globales. Conserva nodos auxiliares aunque no tengan geometría, no sean joints o no correspondan a una entidad visible del editor. No equivale a la jerarquía de entidades ni a una lista de joints. La jerarquía de entidades organiza instancias y componentes de la escena; una definición de recurso y una `ImportedHierarchyInstance` tienen identidades distintas. Los cuatro conceptos `Entity`, `ImportedHierarchyInstance`, `NodeDefinition` y `NodeInstance` no se intercambian: la entidad contiene la instancia explícita, la definición conserva el grafo importado compartible y el nodo instancia contextualiza esa definición para resolver referencias dentro de una instancia concreta.

La transformación de la entidad contenedora y la contribución de la raíz importada son independientes. Ambas se conservan y participan en la transformación final; no se sobrescriben, eliminan ni fusionan destructivamente. El orden de composición, su fórmula, los espacios intermedios, las reglas definitivas de escala/rotación y el efecto del reparentado no están fijados y requieren especificación matemática y pruebas.

Un `MeshResource` contiene datos compartibles e inmutables de geometría. Una instancia de malla en una escena o personaje referencia ese recurso y puede asociarse a un `SkinBinding`; tener una malla no exige una skin. Un personaje puede tener varias instancias de malla y varios bindings. No se establece correspondencia uno a uno entre personaje, entidad, objeto de Blender, malla, esqueleto o skin.

`SkeletonResource` representa datos compartibles e inmutables de esqueleto. `SkinDefinition` define el contexto en el que nodos desempeñan roles de joint; no es sinónimo de `SkeletonResource`, `SkinBinding` ni `ImportedHierarchyInstance`. La identidad conceptual de un rol joint es `(SkinDefinitionIdentity, NodeDefinitionIdentity)`: el joint no es un tipo universal de nodo ni requiere UUID independiente. El mismo nodo puede desempeñar roles en distintas definiciones de skin o actuar como nodo auxiliar en otro contexto. Los índices son localizadores técnicos, no identidad. Sigue pendiente cuándo `NodeDefinition` requiere identidad persistente y la identidad propia/ámbito de `SkinDefinition` y `SkinBinding` (P-29–P-31). El `SkinBinding` es independiente de esos roles: representa la asociación concreta con una instancia de malla, referencia los roles aplicables y conserva sus propias inverse-bind matrices, no en un recurso compartido. Los detalles de pesos, influencias por vértice, índices y representación neutral requieren especificación y validación técnica.

`AnimationClipResource` es un recurso compartible que puede animar cualquier target admitido por el modelo, incluidos nodos auxiliares que no sean joints y objetos no esqueléticos. Los canales conservan la identidad persistente del `NodeDefinition` targeteado; el reproductor resuelve ese target dentro del contexto de la `ImportedHierarchyInstance` concreta hacia el `NodeInstance` correspondiente. Se distinguen la identidad del target, su resolución contextual y el estado mutable de reproducción/pose. El clip puede compartirse entre instancias compatibles con estado de reproducción independiente. Identidad no implica compatibilidad: para usarlo con otra definición se requiere una asociación explícita y verificable que conserve procedencia y evidencia. Nombres, índices, rutas o similitud superficial no prueban esa compatibilidad. La pérdida, duplicación o ambigüedad de un target produce diagnósticos y no reasignación automática. Un clip puede contener tracks parciales; blending, retargeting, looping y múltiples reproductores no se definen aquí.

Los recursos importados se tratan como compartibles e inmutables. Tiempo de reproducción, pose evaluada y estado mutable de deformación pertenecen a cada instancia, de modo que instancias distintas puedan usar los mismos recursos sin compartir estado de ejecución. La importación preserva `STEP`, `LINEAR` y `CUBICSPLINE`, o informa explícitamente cualquier conversión que haga. La cobertura de herramientas no está demostrada por esta definición.

## 5. Escenarios mínimos para validar el modelo

### Personaje 2D

Entidad con transformación, referencia a sprite/atlas (mecanismo pendiente), animación por cuadros, visibilidad, orden/profundidad y datos narrativos. El orden de composición y su relación con cámara/espacio 3D no están definidos.

### Personaje 3D

Entidad con una o más instancias de malla, materiales, cero o más bindings, jugador/controlador de animación y datos de personaje. Debe soportar origen Blender en el flujo de recursos. Los contratos semánticos de nodos, roles de joint, recursos, bindings, clips e interpolación están aprobados; su importación, deformación, compatibilidad y límites Dreamcast requieren investigación y pruebas. DMS no se da por compatible.

### Objeto con colisión independiente

La geometría visual y Collider son componentes/referencias independientes: no se presupone que el collider copie límites de malla. Forma, escala, capas, triggers y resolución física quedan pendientes.

### Cámaras

Debe distinguirse cámara de juego de cámara de edición. La cámara de edición pertenece a metadatos del editor; la cámara de juego es contenido ejecutable. Para secuencias con múltiples cámaras faltan reglas de prioridad y activación.

### Escena mixta

Debe poder describir entorno 3D, sprites superpuestos, texto/elementos narrativos y UI sin dividirlos en sistemas de escena incompatibles. La composición, profundidad, orden y diferencias entre OpenGL y PVR requieren decisión y pruebas.

## 6. Transformaciones

La convención aprobada es X derecha, Y arriba, Z profundidad, metros y sistema diestro. La jerarquía completa de nodos es fuente de verdad para evaluar transformaciones. La representación matemática definitiva de Transform, matrices, pivotes, escalas, espacios matemáticos y orden de composición sigue pendiente; quaternion interno y edición Euler no están aprobados. También falta definir unidades de importación Blender y conversiones a cada backend.

El pivote debe ser independiente de límites de geometría y collider. La jerarquía aplica evaluación de transformaciones locales/globales, con fórmula de composición por precisar. La fórmula candidata de skinning `D_j(t) = inverse(G_m(t)) * G_j(t) * IBM_j` es solo una hipótesis pendiente de validación matemática y de convenciones; no constituye contrato.

## 7. Datos de juego frente a metadatos de editor

| Datos de juego/runtime | Metadatos de editor |
|---|---|
| Entidades y componentes ejecutables | Layout y estado de paneles |
| Transformaciones y recursos | Selección actual |
| Cámaras del juego | Cámara de viewport |
| Colisiones, animaciones y eventos | Preferencias y herramientas |
| Configuración de ejecución | Estado de inspección |

Los espacios de autoría y runtime están separados semánticamente. Si comparten documento físico o usan documentos separados, y la ubicación definitiva de metadatos, siguen pendientes.

