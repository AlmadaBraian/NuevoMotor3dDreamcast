# Registro de decisiones técnicas

Este registro separa acuerdos arquitectónicos de propuestas y preguntas. “Aprobada” significa que el principio está establecido por la especificación y el encargo actual; no significa que cada detalle de implementación esté resuelto.

## Decisiones aprobadas

Las siguientes decisiones fueron aprobadas formalmente. Esta aprobación fija principios arquitectónicos; no cierra las políticas y detalles que se enumeran en «Aspectos pendientes».

| ID | Decisión | Alcance |
|---|---|---|
| A-01 | El modelo de proyecto/escena será neutral respecto de Qt, APIs gráficas, SO y hardware. | El núcleo no almacenará tipos de renderer como contrato de datos. |
| A-02 | La lectura/validación del núcleo no requerirá ventana gráfica. | Debe poder operar sin renderer. |
| A-03 | El proyecto contempla edición Windows y destino principal Dreamcast con consumidores gráficos separados. | OpenGL Windows y KGL/PVR Dreamcast son backends previstos; detalles técnicos siguen pendientes. |
| A-04 | Escenas 2D, 3D, narrativa y mixtas compartirán un modelo de escena común. | Diferenciación por componentes/perfiles, no formatos incompatibles por defecto. |
| A-05 | Entidades se componen de componentes y pueden tener jerarquía padre/hijo. | Tipos concretos y semántica detallada por definir. |
| A-06 | Datos de ejecución y metadatos exclusivos del editor se distinguen. | El editor no debe contaminar el runtime. |
| A-07 | Se requieren persistencia versionada, referencias relativas a la raíz y detección de referencias rotas. | Formatos/esquemas concretos pendientes. |
| A-08 | `VisualNovel_v6` y `Motor_rpg_3d` se conservan como referencias; sus estructuras no son contratos obligatorios. | No modificarlos. |
| A-09 | Compatibilidad de DMS con esqueletos/animación no está demostrada y debe investigarse. | No declararla soportada sin evidencia de conversión y ejecución. |
| A-10 | Proyecto, escena, entidad y recurso tienen identificadores UUID estables. | Las políticas aprobadas de copia/duplicación se detallan en A-21/A-22; el formato UUID sigue pendiente. |
| A-11 | Las referencias internas se hacen por UUID y se resuelven mediante catálogo; su identidad es independiente de ubicación y contenido. | La ruta relativa ubica el recurso y SHA-256 registra su huella; detalles operativos del catálogo siguen pendientes. |
| A-12 | Contenido 2D, 3D y mixto comparte un modelo de escena. | La composición y el renderizado concretos siguen pendientes. |
| A-13 | El modelo usa entidades y componentes. | Catálogo inicial y dependencias de componentes pendientes. |
| A-14 | Toda entidad tiene Transform obligatorio, que no puede eliminarse desde el editor. | Su representación matemática definitiva sigue pendiente. |
| A-15 | La jerarquía padre/hijo es acíclica y hereda transformaciones. | A-41 establece que la jerarquía completa de nodos es fuente de verdad para evaluar transformaciones; reglas completas de reparentado y convenciones matemáticas siguen pendientes. |
| A-16 | El sistema de coordenadas es neutral: X derecha, Y arriba, Z profundidad, metros y sistema diestro. | Matrices, pivotes, escalas y otras decisiones matemáticas siguen pendientes. |
| A-17 | Los metadatos exclusivos del editor se separan de los datos consumidos por el runtime. | Su ubicación física definitiva sigue pendiente. |
| A-18 | Los componentes desconocidos se preservan y generan advertencias; nunca se descartan silenciosamente. | Si una escritura no puede garantizar la preservación, se bloquea; el formato y las migraciones deben cumplirlo. |
| A-19 | Windows y Dreamcast usan renderers independientes, con validación de capacidades por plataforma. | Capacidades exactas y composición/render 2D/3D siguen pendientes. |
| A-20 | Un catálogo central identifica recursos con UUID estable; ubicación y hashes son metadatos separados de la identidad. Escenas y entidades referencian recursos por UUID. | Aclarado por A-29–A-33: puede haber varios archivos asociados y SHA-256 por archivo; el catálogo resuelve recursos internos y externos. |
| A-21 | Copiar un proyecto independiente genera UUID nuevo solo para el proyecto y conserva inicialmente UUID internos de escenas, entidades y recursos. | Colisiones durante importaciones entre proyectos requieren detección y remapeo explícito. |
| A-22 | Duplicar escena genera UUID nuevos para escena y entidades duplicadas, remapea referencias internas, conserva recursos compartidos y referencias a entidades externas salvo instrucción distinta. | La operación debe mantener unicidad de entidades dentro del proyecto, conforme a A-27/A-60. |
| A-23 | Reparar referencias por hash y fusionar archivos idénticos requiere confirmación explícita, con informe previo de cambios. | No reparar por nombre/hash ni fusionar silenciosamente. |
| A-24 | Se permiten recursos externos vinculados o copiados al proyecto como internos; ubicación y disponibilidad son dimensiones distintas. | Mantener UUID propio aunque cambie la ubicación. Se recomienda copiar al proyecto los recursos que formen parte del juego. |
| A-25 | La exportación Dreamcast resuelve y valida referencias/dependencias, recursos externos/ausentes y compatibilidad, e informa conversiones, limitaciones y pérdidas. | No produce paquete aparentemente válido si faltan recursos necesarios. |
| A-26 | Componentes no tienen UUID propio en la primera versión; se identifican por tipo y propiedades dentro de la entidad. | UUID de instancia solo si una necesidad concreta lo justifica. |
| A-27 | UUID de entidades son únicos dentro del proyecto. | Facilita referencias entre escenas y herramientas; tipo y contexto de proyecto forman parte de su interpretación, conforme a A-60. |
| A-28 | Subrecursos de modelos tienen identidad lógica compuesta `(parentResourceUuid, subresourceUuid)`, con UUID propio del subrecurso dentro del ámbito de su recurso padre. | No se exige unicidad global de `subresourceUuid`. A-37 desarrolla el contrato y sus correspondencias; nombres, índices, jerarquía y orden de importación no son identidad persistente. |
| A-29 | Cada entrada del catálogo identifica un recurso mediante UUID estable, independiente de nombre, ubicación y archivo físico único. | Un recurso puede ser interno o externo vinculado y componerse de uno o varios archivos asociados. Los externos también tienen UUID propio. |
| A-30 | Los archivos asociados se distinguen de dependencias a recursos independientes, referencias desde escenas/componentes y relaciones informativas/de procedencia. | Los archivos tienen roles y permiten verificar existencia, tamaño y SHA-256 individualmente cuando corresponda. |
| A-31 | Las dependencias directas declaradas son autoritativas; las transitivas se calculan. | Una dependencia puede expresar rol, obligatoriedad y plataforma de destino cuando aplique. Los ciclos se evalúan según semántica, no se invalidan todos por defecto. |
| A-32 | El catálogo separa dimensiones de almacenamiento, disponibilidad, integridad, validación, compatibilidad por destino y operación recuperable. | Diagnósticos del grafo (referencias rotas/incompletas, dependencias ausentes, recursos compartidos o posiblemente sin uso) no son estados absolutos. Los derivados se distinguen por naturaleza y procedencia, no como almacenamiento. |
| A-33 | Puede haber SHA-256 individual por archivo y, opcionalmente, un manifiesto determinista para archivos asociados y roles. | El hash de manifiesto no sustituye hashes individuales. Política/frecuencia de verificación siguen pendientes. |
| A-34 | Reparaciones o vinculaciones no se asignan automáticamente por nombre o hash. | Presentar al usuario para confirmación. |
| A-35 | Proyecto y catálogo tienen versiones independientes: `projectFormatVersion` y `catalogSchemaVersion`. | No hay versión individual por recurso por defecto; versiones por familia requieren necesidad técnica concreta. |
| A-36 | Migraciones explícitas, encadenadas, deterministas y validadas comprueban origen, resultado y referencias. | Abrir no migra ni guarda automáticamente. Se preservan datos desconocidos; si no se puede garantizar en una escritura, se bloquea. Versiones futuras no escribibles con seguridad se abren en solo lectura cuando sea posible. |
| A-37 | Las doce reglas del contrato lógico de identidad y correspondencias de subrecursos fueron aprobadas: la identidad autoritativa es `(parentResourceUuid, subresourceUuid)` y es independiente de Blender, GLTF/GLB u otra representación técnica. | El catálogo contempla como mecanismo normal un registro de correspondencias de cardinalidad flexible, incluso sin contraparte directa. Localizadores técnicos solo valen dentro de la representación inspeccionada. Custom Properties y `extras` son transportes condicionados que requieren validar formato, ámbito, unicidad y procedencia; su ausencia no autoriza inferir asociaciones. Se diagnostican colisiones sin resolverlas automáticamente. Se distinguen estados de identidad embebida/verificada, recuperada por correspondencia, asignada localmente, confirmada, duplicada, ambigua y perdida/no verificable. Se conserva evidencia y linaje para copias, divisiones, fusiones, reemplazos y transformaciones, sin inferir continuidad semántica por UUID persistido ni por hash. Consumidores y recursos mantienen identidades separadas. La visibilidad de elementos técnicos como subrecursos requiere decisión explícita. La evidencia experimental Blender 3.0.0/4.3.1 es acotada y no garantiza otras versiones ni herramientas. |

### A-37 — Doce reglas aprobadas

La siguiente lista desarrolla A-37 y forma parte del registro canónico de decisiones. Son reglas aprobadas; no son hallazgos experimentales ni recomendaciones de implementación.

1. **Identidad lógica autoritativa:** cada subrecurso se identifica mediante `(parentResourceUuid, subresourceUuid)`. No se exige unicidad global de `subresourceUuid`.
2. **Identidad independiente de representación:** Blender, GLTF y GLB son representaciones técnicas; ninguna constituye la autoridad de identidad.
3. **Correspondencias como parte del catálogo:** el registro de correspondencias entre identidades lógicas y representaciones técnicas forma parte normal del diseño del catálogo, no es un fallback opcional.
4. **Cardinalidad flexible:** una identidad lógica puede tener varias representaciones técnicas; una representación puede derivar de varias identidades; también puede no existir contraparte directa.
5. **Identificadores técnicos contextualizados:** nombres, índices, rutas y referencias internas son localizadores limitados a una representación concreta, nunca identidad persistente.
6. **Transporte condicionado:** Custom Properties y `extras` pueden transportar UUID, pero deben validarse en formato, ámbito, unicidad y procedencia. Su ausencia no autoriza a inventar correspondencias.
7. **Detección de colisiones:** las duplicaciones que copien UUID deben generar diagnósticos. No se resuelven automáticamente.
8. **Estados diferenciados:** contemplar identidad embebida y verificada, recuperada mediante correspondencia, asignada localmente, confirmada por usuario, duplicada, ambigua y perdida/no verificable.
9. **Evidencia de asociación:** conservar procedencia, herramienta y versión, representación inspeccionada, huella y evidencia que justifique la asociación. Un hash no demuestra equivalencia semántica.
10. **Relaciones y linaje:** poder registrar copias, divisiones, fusiones, reemplazos y transformaciones estructurales. Conservar un UUID no demuestra continuidad semántica.
11. **Separación entre identidad y consumidores:** los objetos que utilizan Actions, Images, Materials, animaciones u otros recursos no son la identidad de esos recursos. Un recurso puede tener múltiples consumidores.
12. **Subrecursos visibles bajo decisión explícita:** no convertir automáticamente cada nodo, sampler, canal, primitive, accessor u otro detalle técnico GLTF en subrecurso visible del catálogo.

La evidencia experimental y sus límites se documentan por separado en los informes de investigación. Las cuestiones abiertas de A-37 se mantienen en «Ambigüedades y cuestiones abiertas».

| ID | Decisión aprobada | Alcance / aclaración |
|---|---|---|
| A-38 | El catálogo se presenta mediante interfaz lógica independiente de su almacenamiento físico. | Consultas de UUID/tipo, referencias, ubicación/disponibilidad, dependencias, subrecursos, integridad/validación, compatibilidad Dreamcast, registro, importación/vinculación, derivados y operaciones de eliminación. Consultar no modifica datos autoritativos; datos calculados/cacheados se identifican y pueden marcarse no verificados. |
| A-39 | Operaciones sobre varios archivos o catálogo requieren staging y journal persistente recuperable. | Registrar operación/recursos/ubicaciones/archivos, hashes y tamaños, etapas, publicación y decisiones; validar antes de publicar y conservar snapshot ante reemplazo. Completar solo con consistencia. Recuperar automáticamente solo resultados inequívocos. Analizar dependencias directas e indirectas antes de eliminar. |
| A-40 | Escenas y componentes almacenan UUID, no rutas; el catálogo es herramienta de autoría y no se consume directamente en runtime Dreamcast. | Exportar resuelve recursos raíz y dependencias transitivas, externos, existencia, integridad, formatos y capacidades, convierte, genera manifiesto de runtime y verifica paquete completo. Recursos obligatorios ausentes o conversiones fallidas invalidan el paquete. |
| A-41 | La jerarquía completa de nodos es la fuente de verdad para evaluar transformaciones. | No se reduce a la lista de joints de una skin. La representación matemática y el orden de composición siguen pendientes según P-03. |
| A-42 | Un joint es el rol que un nodo puede cumplir dentro de una skin; no es un tipo universal de nodo. | La jerarquía general incluye nodos auxiliares y nodos que no son joints. |
| A-43 | `MeshResource`, instancia de malla y `SkinBinding` son conceptos distintos. | Una instancia referencia geometría compartible; el binding expresa la asociación concreta de skin y sus datos propios. |
| A-44 | Un personaje puede contener múltiples instancias de malla y múltiples `SkinBinding`. | No se impone una relación uno a uno entre personaje, malla, esqueleto o binding. |
| A-45 | `AnimationClipResource` puede animar cualquier target admitido, no solamente joints. | Los targets pueden incluir nodos auxiliares y otros objetos animables admitidos por el modelo neutral. |
| A-46 | La identidad persistente no depende de nombres ni índices de arrays. | Se aplica a nodos, targets, joints y referencias de recursos; nombres e índices son localizadores contextualizados, nunca identidad. |
| A-47 | Identidad y compatibilidad son conceptos independientes. | La identidad de recursos o subrecursos no implica soporte por un importador, renderer o destino. |
| A-48 | Las inverse-bind matrices pertenecen al `SkinBinding` concreto, no al `SkeletonResource` compartido. | Las convenciones de matrices y fórmulas de deformación siguen pendientes. |
| A-49 | Los recursos importados son compartibles e inmutables; el estado de animación y deformación pertenece a cada instancia. | Incluye reproducción/pose y datos mutables de deformación; no fija política de blending, looping o retargeting. |
| A-50 | La importación preserva los modos `STEP`, `LINEAR` y `CUBICSPLINE`, o informa explícitamente toda conversión que realice. | La cobertura real de cada importador/exportador debe verificarse; tangentes y tiempos se conservan según la semántica del modo o se informa la conversión. |
| A-51 | Una entidad de escena puede contener una instancia explícita de una jerarquía importada, con identidad propia e independiente de la entidad contenedora, el recurso que aporta la definición y sus nodos. | Distinguir `Entity`, `ImportedHierarchyInstance`, `NodeDefinition` y `NodeInstance`. Se conserva la jerarquía completa, incluidos nodos auxiliares; no se crea automáticamente una entidad por nodo. Una definición puede reutilizarse en instancias con identidad y estado mutable independientes. Almacenamiento físico y subárboles parciales siguen abiertos. |
| A-52 | La transformación de la entidad y la contribución de transformación de la raíz importada son independientes, se conservan ambas y participan en la evaluación final sin sobrescritura, eliminación ni fusión destructiva. | Orden de multiplicación, fórmula, espacios intermedios, política de escalas/rotaciones y comportamiento ante reparentado requieren especificación matemática y pruebas. |
| A-53 | Los canales de `AnimationClipResource` conservan la identidad persistente de los nodos de definición targeteados; la reproducción resuelve cada target en el contexto de una instancia concreta de jerarquía importada. | Distinguir identidad persistente del target, resolución contextual a `NodeInstance` y estado mutable de reproducción/pose. Un clip puede compartirse entre instancias compatibles con estado independiente; nodos auxiliares también son targets. Pérdida, duplicación o ambigüedad produce diagnósticos, sin reasignación automática. Blending, retargeting, looping y múltiples reproductores siguen abiertos. |
| A-54 | La identidad del target y la compatibilidad del clip con una definición importada son dimensiones separadas. | Usar un clip con otra definición requiere asociación/correspondencia explícita y verificable, con procedencia y evidencia. Nombres, índices, rutas o similitudes superficiales no prueban compatibilidad. No se fija algoritmo universal ni retargeting. |
| A-55 | El joint es un rol contextual con identidad conceptual `(SkinDefinitionIdentity, NodeDefinitionIdentity)`, no un tipo universal de nodo. | Un nodo puede cumplir roles distintos en definiciones de skin distintas o ser auxiliar en otro contexto. `SkinBinding` es independiente del rol, referencia los roles aplicables y conserva sus propias inverse-bind matrices. No se agregan UUID independientes a cada joint; índices son localizadores técnicos, no identidad. Formato binario, skinning, influencias por vértice y rendimiento siguen abiertos. |
| A-60 | Cada clase de identidad persistente tiene un ámbito de unicidad explícito; no se presume un espacio universal de UUID compartido entre clases. | Reutilizar el mismo UUID entre clases distintas no es por sí solo colisión. Referencias, validaciones, asociaciones y remapeos conservan tipo y contexto. La autoridad que verifica una identidad no amplía su ámbito. |
| A-61 | Cada escena tiene UUID único dentro de su proyecto; proyectos independientes pueden tener escenas con el mismo UUID. | Duplicar una escena genera identidad nueva para la escena y las entidades duplicadas conforme a A-22; las referencias internas se actualizan según las reglas de duplicación aprobadas. |
| A-62 | Cada recurso tiene UUID único dentro del catálogo que lo administra; catálogos diferentes pueden contener el mismo UUID. | Las referencias a recursos incluyen contexto suficiente para identificar inequívocamente el catálogo responsable. La identidad sigue independiente de nombre, ubicación, contenido y representación física. La identidad propia del catálogo y su uso entre proyectos se definen en A-65/A-66; su organización física sigue abierta. |
| A-63 | Toda copia, importación o integración que requiera remapeo usa correspondencias explícitas entre identidades de origen y destino, considerando tipo, ámbito y contextos de origen/destino. | El remapeo actualiza solo referencias cuyo destino corresponde al objeto afectado. No resuelve colisiones/asociaciones por nombre, ruta, índice, hash, contenido, similitud ni localizadores técnicos. Evidencia insuficiente o ambigua conserva el conflicto sin resolver y produce diagnóstico explícito. |
| A-64 | Cada proyecto tiene identidad persistente propia, representada por un UUID cuyo ámbito de unicidad es la clase Proyecto. | La identidad no depende del nombre, ruta, ubicación física ni contenido y no requiere registro central obligatorio. La herramienta puede detectar duplicados entre proyectos que conoce, sin presumir conocimiento universal. Restaurar una copia de seguridad conserva la identidad; crear un proyecto independiente a partir de otro genera identidad nueva conforme a A-21. Un UUID duplicado no se cambia automáticamente: si no se puede determinar si son copias de una identidad o proyectos independientes, se requiere resolución explícita. |
| A-65 | Cada catálogo tiene identidad persistente propia, representada por un UUID cuyo ámbito de unicidad es la clase Catálogo. | La identidad es independiente de ubicación, nombre, almacenamiento, contenido y versión de esquema. Mover o renombrar conserva identidad; restaurar la misma autoridad conserva identidad; clonar un catálogo independiente genera identidad nueva. UUID iguales de autoridades independientes producen conflicto explícito. La identidad no determina ubicación, almacenamiento, disponibilidad ni concurrencia. |
| A-66 | Un proyecto puede vincularse explícitamente a uno o varios catálogos simultáneamente, y un catálogo puede ser utilizado por uno o varios proyectos. | No hay catálogo principal obligatorio. La interfaz puede ofrecer uno predeterminado o preferido por comodidad. Cada vínculo identifica inequívocamente el catálogo y mantiene separadas identidad y localización. Ausencia/inaccesibilidad no cambia identidades. Compartir no implica réplicas sincronizadas ni define concurrencia/escritura. |
| A-67 | Toda referencia persistente a un recurso identifica su clase o tipo, el catálogo responsable de resolverlo y el UUID del recurso dentro de ese catálogo. | Un UUID de recurso sin contexto de catálogo no basta cuando hay varios catálogos. Las referencias conservan el contexto requerido para resolver el catálogo mediante los vínculos explícitos del proyecto. Las referencias a subrecursos agregan `(parentResourceUuid, subresourceUuid)` y el contexto del catálogo del padre. Los localizadores físicos son información separada. No se completan referencias mediante búsquedas implícitas en otros catálogos, nombres, rutas, hashes o similitudes; la identificación no inequívoca genera diagnóstico explícito. Define contrato lógico, no formato físico ni serialización. |
| A-68 | Copia semántica de proyecto, restauración, copia física, clonación/restauración/vinculación de catálogo e importación son operaciones distintas con semánticas explícitas. | Copia semántica da UUID nuevo al proyecto y conserva inicialmente identidades internas conforme a A-21; restauración conserva la identidad lógica. Una copia física de carpeta no es operación semántica reconocida y no cambia identidades automáticamente. Clonación independiente de catálogo da UUID nuevo al catálogo y puede conservar UUID de recursos bajo el nuevo ámbito; restauración conserva la autoridad; vincular un catálogo existente no duplica ni modifica identidades. Importar recursos identifica catálogos de origen/destino, establece correspondencias explícitas y actualiza solo referencias afectadas conforme a A-63. Importar proyecto completo conserva contexto de catálogos y exige resolver vínculos no disponibles. Ninguna operación resuelve colisiones por nombre, ruta, contenido, hash, índice o similitud. Si intención/correspondencia es indeterminada, se detiene en el punto afectado y diagnostica sin reasignación silenciosa. |
| A-69 | El vínculo entre un proyecto y un catálogo identifica al catálogo por su UUID dentro del contexto del proyecto, y es conceptualmente independiente de sus localizadores. | El vínculo persiste sin localizadores conocidos o disponibles. Agregar, modificar o eliminar localizadores no altera la identidad del catálogo ni del proyecto. Un localizador no prueba identidad; toda resolución verifica la identidad declarada por el catálogo. La desaparición de un localizador no elimina el vínculo ni las referencias a recursos. |
| A-70 | Un vínculo de proyecto puede tener cero, uno o varios localizadores para su catálogo. | Cada localizador conserva tipo de ubicación y contexto de interpretación; puede agregarse, actualizarse o eliminarse sin afectar identidad. La inaccesibilidad de uno no invalida automáticamente otros. Puede existir uno preferido por conveniencia, sin autoridad sobre identidad. Ubicaciones diferentes no prueban catálogos independientes y UUID iguales en ubicaciones distintas no prueban copias sincronizadas o equivalentes. |
| A-71 | Resolver un catálogo vinculado parte del UUID esperado y verifica la identidad declarada por el catálogo localizado. | Se consultan los localizadores conocidos, se intenta acceder a cada ubicación, se lee la identidad declarada y se compara con el UUID esperado. Solo una coincidencia permite continuar validaciones posteriores. Una identidad diferente no sustituye silenciosamente al catálogo esperado. Nombres, rutas, hashes y coincidencias de contenido no reemplazan esta verificación; si la identidad no puede leerse, el resultado es indeterminado. |
| A-72 | La resolución distingue al menos: sin localizadores, no encontrado, inaccesible, identidad no verificable, identidad diferente, identidad coincidente, múltiples candidatos y conflicto de identidad. | Estos estados describen la resolución del catálogo; no sustituyen ni combinan los estados de integridad, compatibilidad o disponibilidad operativa. |
| A-73 | Identidad, disponibilidad, integridad, compatibilidad y capacidad operativa son dimensiones independientes, y el resultado de una no determina automáticamente las demás. | Verificar identidad es requisito para aceptar un catálogo como destino de una referencia persistente; identidad coincidente no descarta problemas de integridad o compatibilidad. No poder escribir no invalida el catálogo. Los diagnósticos identifican la dimensión afectada. El editor conserva la información interpretable de forma segura sin descartar silenciosamente información desconocida. |
| A-74 | La integridad se evalúa a nivel de catálogo y, cuando corresponda, de recurso o subestructura; un problema localizado no invalida automáticamente todo el catálogo. | Elementos afectados conservan identidad y referencias aunque no puedan utilizarse. Se bloquean operaciones dependientes de datos no íntegros. No se reparan, eliminan ni reconstruyen datos dañados automáticamente sin operación explícita y recuperable. La integridad global refleja los problemas individuales. Caso A: recursos independientes íntegros pueden utilizarse cuando su independencia y seguridad sean verificables; el daño localizado no invalida los restantes. Caso D: conservar recurso y referencias ante dependencia faltante, informar y bloquear solo operaciones que la necesiten. |
| A-75 | La compatibilidad se evalúa según las capacidades necesarias para cada operación; una versión futura del esquema no implica necesariamente que el catálogo sea ilegible. | Estructuras desconocidas se preservan cuando pueda garantizarse; de lo contrario se bloquean escrituras que puedan afectarlas. Puede permitirse lectura segura en solo lectura. Conversiones y migraciones son explícitas, verificables y recuperables; nunca hay migración automática al abrir. Caso B: permitir lectura segura cuando sea posible y bloquear escrituras que no preserven lo desconocido. |
| A-76 | El editor evalúa individualmente las operaciones y su alcance: consultar recursos, editar metadatos, modificar recursos, importar, eliminar, exportar y guardar. | Cada operación verifica requisitos pertinentes de identidad, acceso, integridad, compatibilidad, dependencias y preservación. No poder realizar una operación no bloquea necesariamente las demás. Las capacidades se diagnostican específicamente. Caso C: catálogo válido sin permisos de escritura puede abrirse en solo lectura; la falta de permisos no lo invalida. |
| A-77 | Cada diagnóstico puede contener identidad cuando corresponda, código de clasificación, severidad, origen/subsistema, objetivo afectado, descripción comprensible, causa técnica disponible, consecuencia, contexto y acciones posibles y seguras. | Un diagnóstico no modifica el objeto diagnosticado ni se convierte en propietario de sus datos. Se aplica a catálogos, proyectos, escenas, entidades, componentes, recursos, subrecursos, importadores y exportadores. |
| A-78 | Severidad e impacto operativo son conceptos independientes. | El impacto se determina por las operaciones y el alcance afectados. Un error no bloquea automáticamente todo el proyecto. Los diagnósticos indican qué operaciones se afectan y cuáles siguen disponibles, conforme a A-76. |
| A-79 | Los diagnósticos identifican su alcance real y sus consecuencias se evalúan mediante dependencias y operaciones afectadas. | Los problemas no se propagan automáticamente al proyecto. Los derivados se distinguen de los originales y se reevalúan cuando cambia la causa. No se modifica ni elimina información para ocultar diagnósticos. |
| A-80 | La validación ordinaria no modifica archivos ni datos inspeccionados; no realiza reparaciones, migraciones ni normalizaciones implícitas o silenciosas. | Toda corrección es una operación explícita, separada de la validación, con precondiciones verificadas. Las operaciones multiarchivo usan mecanismos recuperables y validación previa conforme a las operaciones aprobadas. No se descarta información desconocida. Si no puede garantizarse la seguridad, se informa y bloquea la corrección. |
| A-81 | Cada ocurrencia de diagnóstico tiene identidad temporal propia y puede tener una correlación estable opcional entre ejecuciones. | La correlación reconoce problemas relacionados en distintas validaciones. Los diagnósticos no se convierten automáticamente en recursos persistentes del proyecto ni se confunden con UUID de recursos, entidades u otros objetos. |
| A-82 | Cada diagnóstico conserva identidad individual y puede relacionarse por causa, dependencia, agrupación e impacto. | Agrupar no fusiona ni elimina diagnósticos; un diagnóstico puede pertenecer a más de una agrupación. La interfaz puede resumirlos, pero permite consultar cada uno individualmente. |
| A-83 | Se distinguen diagnósticos originales y derivados; cada derivado conserva relación con una o varias causas. | Un derivado no se presenta como hallazgo independiente cuando expresa una consecuencia. Al cambiar o desaparecer una causa se reevalúa; solo desaparece si no persisten otras causas. |
| A-84 | Los estados de validación distinguen como mínimo Válido, Inválido, Incompleto, No evaluable y No aplicable. | Válido significa validación completada sin problemas detectados; Inválido, completada con problemas detectados; Incompleto, que no pudo comprobarse todo lo necesario; No evaluable, que faltan datos suficientes; y No aplicable, que la validación no corresponde al objeto u operación. Incompleto nunca se presenta como exitoso; ausencia de evidencia no demuestra un problema; resultados parciales conservan diagnósticos verificados e indican qué quedó sin comprobar y por qué. |
| A-85 | Cada validador representa una responsabilidad de comprobación identificable y puede ejecutarse individualmente o componerse en una ejecución más amplia. | Declara entradas, alcance, dependencias y resultados; no duplica comprobaciones asignadas a otro validador ni modifica los datos inspeccionados. La composición conserva resultados y diagnósticos individuales; los resúmenes globales no ocultan procedencia ni resultados particulares. Se complementa con A-89. |
| A-86 | La compatibilidad se evalúa respecto de una plataforma y una operación concretas. | Las restricciones de destino no se aplican indiscriminadamente a la edición general; un recurso puede ser válido para edición y no exportable a Dreamcast. Se distinguen capacidades requeridas y disponibles. La falta de información sobre una capacidad se informa como no evaluable o incompleta, no como incompatibilidad automática. Los diagnósticos identifican plataforma, operación y elemento afectado cuando corresponda; exportación usa el contexto de su destino. Los perfiles de A-91 configuran esta evaluación. |
| A-88 | La validación de exportación considera el conjunto completo de recursos y dependencias necesarios para el resultado solicitado y declara el alcance evaluado y lo excluido. | Comprueba dependencias obligatorias e identificadas, compatibilidad con destino y capacidades del runtime, y detecta conversiones, pérdidas de información y características no soportadas. Cada conversión o pérdida genera un diagnóstico trazable al elemento y operación. La falta de un requisito obligatorio impide declarar válida la exportación. Una validación satisfactoria no equivale a generar ni verificar el paquete; estas son operaciones distintas. Sus resultados respetan A-90 y A-92. |
| A-89 | Las validaciones se organizan mediante dependencias explícitas entre validadores, no mediante una secuencia lineal obligatoria. | Cada validador declara la información y los resultados que requiere; las fases sin dependencias pueden ejecutarse independientemente, y una validación individual puede ejecutarse al disponer de sus entradas. La falta de información o de resultados requeridos se refleja como Incompleto o No evaluable, según corresponda. La validación global agrega sin ocultar resultados particulares. No prescribe ejecución paralela ni límites de concurrencia. |
| A-90 | Se pueden reutilizar resultados de validaciones anteriores solo cuando se demuestre que sus entradas y contexto siguen siendo válidos. | La evaluación considera objetos inspeccionados, dependencias, reglas, versión del validador y configuración; los cambios invalidan o reevalúan resultados afectados. Si el alcance no puede determinarse con suficiente certeza, no se reutilizan resultados de validez incierta. Los resultados reutilizados conservan procedencia que identifica la ejecución anterior. Nombres, rutas o fechas de modificación no bastan por sí solos para demostrar equivalencia. |
| A-91 | El sistema admite perfiles configurables de validación, inicialmente rápida, completa y exportación, como configuraciones de ejecución de un mismo sistema. | Cada ejecución declara comprobaciones realizadas, omitidas o no realizadas. Una ejecución rápida no se presenta como completa; los perfiles no omiten silenciosamente requisitos obligatorios de exportación. La personalización conserva trazabilidad de su configuración. |
| A-92 | Cada ejecución de validación se asocia a un estado identificable de los datos inspeccionados y conserva contexto suficiente para determinar su consistencia temporal. | Se identifican proyecto, catálogos, revisiones o huellas relevantes, versiones de validadores, configuración, plataforma y contexto temporal. Los cambios durante la validación afectan los resultados correspondientes; no se presenta como completa y consistente una evaluación que mezcle estados incompatibles. Resultados que no representan el estado actual se identifican como desactualizados. Se pueden conservar resultados parciales de objetos sin cambios cuando su validez siga demostrada. La validación no modifica datos ni realiza reparaciones, migraciones o normalizaciones implícitas; cualquier corrección es una operación explícita separada conforme a A-80. No impone bloqueos innecesarios ni prescribe un mecanismo concreto de consistencia. |
| A-93 | Las operaciones complejas tienen un ciclo de vida con etapas conceptualmente diferenciadas. | Según corresponda, se distinguen solicitud, preparación, evaluación de precondiciones y conflictos, autorización o confirmación, aplicación, publicación de resultados y resultado final. Preparar no ejecuta; confirmar autoriza un plan concreto, pero no prueba el éxito. Los estados permiten identificar preparación, confirmación, ejecución, finalización, cancelación, fallo o recuperación pendiente. No todas las operaciones deben recorrer todas las etapas. |
| A-94 | Cada operación tiene identidad propia y un registro lógico suficiente para identificar qué intentó realizar. | Según corresponda, registra tipo, alcance (proyectos, catálogos, recursos y archivos), entradas, precondiciones, dependencias, efectos previstos, estado/progreso, resultado y evidencia para verificación y recuperación. Su identidad es distinta de las identidades de los elementos afectados. La confirmación autoriza un plan concreto; cambios relevantes requieren reevaluación y nueva autorización cuando corresponda. Las precondiciones se comprueban otra vez antes de aplicar cambios; conflictos nuevos impiden continuar de forma insegura. |
| A-95 | Las modificaciones relacionadas se coordinan para evitar publicar estados lógicos incoherentes. | Se distingue consistencia lógica de los elementos afectados y consistencia física de archivos y datos almacenados/publicados. Operaciones multiarchivo requieren preparación, staging y publicación controlada, en coherencia con A-39 y A-80. No se presume atomicidad física para cualquier conjunto de archivos, directorios o catálogos externos; la consistencia se evalúa sobre el alcance real. |
| A-96 | Las operaciones detectan y tratan fallos o interrupciones sin declarar éxito prematuramente ni descartar información automáticamente. | La recuperación usa evidencia persistente suficiente para identificar operación, etapas completadas, cambios aplicados/publicados, elementos pendientes y acciones seguras. Se contemplan rollback y roll-forward sin imponer estrategia universal. La recuperación es verificable, controlada y conserva evidencia. Un estado incierto permanece identificado como tal hasta resolverse de forma segura. |
| A-97 | El alcance de cada importación se define explícitamente y no se deduce solo del contenido del archivo. | Se distinguen la importación de un recurso individual, un conjunto de recursos y una escena completa. Importar un conjunto no implica incorporar una escena; importar una escena no convierte automáticamente cada nodo en una entidad independiente del proyecto. |
| A-98 | La importación inspecciona el origen en una etapa de lectura antes de modificar el proyecto o catálogo. | La inspección identifica elementos relevantes, relaciones, dependencias, identidades recuperables, limitaciones y datos ininterpretables. Para Blender y GLTF/GLB considera según corresponda escenas, nodos, mallas, materiales, imágenes, skins, animaciones, extensiones y sus relaciones. Inspeccionar no exige convertir cada elemento interno en recurso independiente. |
| A-99 | Cada elemento identificado durante la importación recibe un tratamiento explícito según identidad, función, relaciones y alcance autorizado. | Los tratamientos conceptuales son incorporar, reconocer, asociar mediante correspondencia, preservar sin convertir en recurso independiente, omitir, requerir resolución explícita o no importar. La clasificación respeta las reglas aprobadas de identidad, ámbitos, correspondencias y preservación de datos desconocidos. |
| A-100 | Reconocer un recurso existente no autoriza reemplazarlo ni modificarlo. | Identificar un recurso, reconocerlo dentro de una importación y modificar sus datos son operaciones conceptualmente distintas. Una importación no se convierte automáticamente en actualización de recursos existentes. |
| A-101 | Las dependencias relevantes se identifican y evalúan antes de publicar una importación. | Se distinguen dependencias internas, externas, compartidas, ausentes, ambiguas e incompatibles. Se respeta la autoridad de las dependencias directas y el cálculo de las transitivas aprobado para el catálogo. Resolver dependencias no inventa identidades ni correspondencias. |
| A-102 | Las vulnerabilidades son extensibles y se mantienen independientes de resistencias e inmunidades. | Los proyectos definen categorías de vulnerabilidad, que pueden abarcar efectos, ataques, condiciones, estados u otras categorías propias. La evaluación de vulnerabilidades se separa del cálculo de daño y otros efectos; cada proyecto configura su interacción y orden de evaluación. |
| A-103 | Una vulnerabilidad se considera explotada solo cuando la acción puede explotarla, el ataque o efecto impacta y el efecto vulnerable se aplica efectivamente. | No requiere daño numérico directo. Un fallo o una inmunidad temporal que impida aplicar el efecto excluye la explotación. Cada vulnerabilidad se evalúa independientemente. |
| A-104 | El editor permite configurar qué acciones y efectos explotan vulnerabilidades. | Curaciones y mejoras de atributos no las explotan por defecto; el proyecto puede establecer otra regla. |
| A-105 | Aturdimiento y acciones adicionales por explotación son configurables y se conceden según las condiciones aprobadas. | El aturdimiento puede depender de vulnerabilidad y acción; no es obligatorio por explotación. En combate táctico, el objetivo pierde su siguiente turno completo y sale automáticamente del estado al llegar ese turno; luego puede actuar normalmente y volver a ser aturdido. Una acción elegible concede una acción adicional solo al explotar una vulnerabilidad que aturde a un objetivo que aún no estaba aturdido. Objetivos ya aturdidos no conceden otra acción. Los encadenamientos contra distintos enemigos se permiten; cada ejecución de ataque concede como máximo una acción adicional, incluso en área o si explota varias vulnerabilidades sobre el mismo objetivo. En área, los objetivos se evalúan independientemente y basta uno elegible. El límite por turno se configura por proyecto, desde cero hasta prácticamente ilimitado. |
| A-106 | Cada vulnerabilidad se descubre de forma independiente mediante métodos configurables. | Métodos posibles incluyen explotación en combate, análisis, libros/documentos, diálogos, misiones, eventos u otros. Descubrimientos ajenos al combate no aturden ni conceden acciones adicionales por defecto; los eventos pueden configurar excepciones y otras consecuencias. |
| A-107 | El proyecto configura el alcance del conocimiento y sus reglas de intercambio. | Alcances: enemigo individual, especie/tipo o categoría. Intercambio: todo el grupo, individual por personaje o compartido bajo condiciones configurables, como habilidades, comunicación o eventos. |
| A-108 | El conocimiento descubierto persiste durante la partida y su persistencia entre partidas es configurable. | Durante una partida sobrevive a salida del descubridor del grupo, muerte/incapacitación, desaparición y reaparición del enemigo, y cambio de escenario; eventos o reglas especiales pueden establecer excepciones. Entre partidas puede ser solo de la partida actual, persistente en el perfil o independiente por campaña/modo. |
| A-109 | Visibilidad defensiva y precisión del descubrimiento son configurables por proyecto y enemigo. | La información puede ser básica (vulnerable/resistente/inmune/neutral), detallada (porcentajes o multiplicadores) o completa (tipos de efectos, modificadores y consecuencias conocidas). Lo no descubierto puede ocultarse, mostrar indicios, indicarse como desconocido sin valor o ser visible desde el principio. La precisión descubierta puede ser cualitativa, aproximada (rango/estimación) o exacta (valor real). Cada vulnerabilidad conserva estado de descubrimiento propio. |
| A-110 | Las habilidades pueden transformar dinámicamente propiedades defensivas de enemigos, de forma completa o parcial, y repetirse durante un combate. | Pueden modificar vulnerabilidades, resistencias/inmunidades, multiplicadores de daño recibido y probabilidad, duración o intensidad de efectos recibidos. Una transformación completa reemplaza toda la configuración; una parcial solo las propiedades indicadas y conserva las demás. |
| A-111 | Si una transformación cambia una propiedad, el conocimiento que ya no describe su valor vigente queda invalidado y ese valor debe redescubrirse. | El historial puede conservarse internamente, pero no mostrarse como actual. Las habilidades de transformación también pueden ocultar información defensiva actual al jugador. |
| A-112 | Cada habilidad de transformación configura su duración como temporal, condicionada, reemplazable o permanente. | Temporal dura una cantidad determinada de turnos; condicionada, hasta un evento/condición; reemplazable, hasta que otra transformación la sustituya; permanente, no se revierte automáticamente durante el combate. |
| A-113 | El proyecto configura acumulación y prioridad de transformaciones. | Políticas: reemplazar la anterior, acumular transformaciones que afectan propiedades diferentes, o resolver conflictos por prioridad. Para prioridades iguales se configura última aplicada, primera aplicada o regla personalizada. |
| A-114 | Las investigaciones admiten probabilidades de éxito y fallo, y sus resultados pueden depender de resistencias, protecciones, probabilidades configuradas y requisitos/condiciones del proyecto. | El bloque aprobado no fija fórmulas ni orden de evaluación. |
| A-115 | Las consecuencias de fallar una investigación son configurables y combinables. | Opciones: ninguna, consumir recursos, consumir acción/turno, reacción del enemigo y consecuencias personalizadas mediante eventos. |
| A-116 | Las recompensas de una investigación exitosa son configurables y combinables; ninguna es obligatoria. | Pueden descubrir vulnerabilidades, revelar resistencias/inmunidades o multiplicadores, revelar habilidades, registrar información en enciclopedia, activar eventos o desbloquear diálogos. |
| A-117 | El editor permite plantillas reutilizables de investigación con instancias que heredan configuración y admiten personalizaciones propias. | Se pueden actualizar todas las instancias vinculadas, instancias seleccionadas o desvincular una para mantener configuración independiente. Las plantillas conservan historial versionado y permiten consultar/recuperar versiones, identificar la versión usada por cada instancia, detectar instancias desactualizadas, comparar versiones y actualizar preservando personalizaciones propias. |
| A-118 | Las plantillas de investigación son independientes y no pueden depender unas de otras. | No se introduce composición ni dependencia entre plantillas. |
| A-119 | Las habilidades son recursos reutilizables independientes de personajes y clases; el aprendizaje y progreso pertenecen a cada instancia de personaje. | Definiciones y clases determinan disponibilidad para aprender. Los requisitos para aprender y ejecutar pueden depender de nivel, clase, atributos, equipo, objetos, recursos, estados, condiciones, ubicación y eventos; cada ámbito mantiene configuración AND/OR independiente. Una habilidad puede combinar categorías activa, pasiva, reactiva y contextual, múltiples efectos ordenables con condiciones propias y objetivos de distinto alcance o ninguno. Los costos pueden ser fijos o variables, por ejecución o continuos y condicionales; pueden ser simultáneos y combinables, con reembolsos por fallo cuando correspondan. Acierto, críticos, aplicación probabilística de efectos, modificadores y fallos parciales son configurables; se permiten acciones sin probabilidad de fallo. A-127 precisa acceso por contexto; ninguna categoría impone una lista cerrada. |
| A-120 | Una habilidad no puede interrumpirse una vez iniciada y se completa en combate táctico y exploración libre. | No hay configuración de interrupción por habilidad. No modifica las reglas de interrupción de transiciones de movimiento en exploración libre ya aprobadas. |
| A-121 | Todas las habilidades que causan daño pueden producir críticos, pero los críticos solo se calculan durante el combate; todo crítico aturde al objetivo y concede una acción adicional al atacante. | El multiplicador predeterminado es global y configurable por proyecto, con excepciones para habilidades especiales. La concesión se tramita mediante el sistema común de acciones adicionales: fuentes como vulnerabilidades y críticos no se acumulan dentro de una misma ejecución; máximo una acción adicional por ejecución de ataque, incluso con varios objetivos. El proyecto configura límites por turno, acumulación y encadenamiento, incluida la posibilidad de que una acción adicional genere otra. Complementa y precisa A-105, respetando sus condiciones de explotación, aturdimiento y elegibilidad. |
| A-122 | El proyecto define valores globales de frecuencia de uso de habilidades con excepciones individuales optativas. | Incluye enfriamientos por tiempo/turnos y límites por combate, escenario, descanso o partida. Las habilidades vinculadas heredan cambios globales automáticamente; los valores globales no se copian como configuración independiente. |
| A-123 | El dominio de habilidades es opcional y configurable por proyecto; cada habilidad puede definir sus propios niveles y modificaciones. | Progreso y niveles pertenecen a cada instancia de personaje. Métodos globales configurables incluyen uso, experiencia específica, entrenamiento, puntos de desarrollo, eventos y adquisición automática por requisitos, con excepciones individuales por habilidad. Las vinculadas reciben cambios globales futuros. La pérdida por inactividad usa una sola regla global de proyecto (conservar o disminuir, período y frecuencia); lo perdido puede recuperarse mediante progresión normal. No hay reglas individuales de pérdida por habilidad en esta etapa. |
| A-124 | El proyecto configura un límite de habilidades conocidas por personaje y una regla global para aprender al alcanzar el límite. | Al aprender una nueva en el límite, se puede elegir una conocida para olvidar y reemplazar; olvidar la elimina de las conocidas de esa instancia. Este límite no representa equipamiento; no existe un límite separado de equipadas y todas las habilidades aprendidas que cumplan condiciones están disponibles para usar. |
| A-125 | El proyecto puede habilitar una tienda de habilidades compartida por el grupo, que registra habilidades aprendidas por primera vez y permite su adquisición por otros personajes elegibles. | Olvidar no borra el registro; readquirir requiere compra y el dominio comienza desde cero. Cada habilidad puede combinar precios en dinero, puntos, recursos u objetos. Disponibilidad y restricciones exclusivas pueden depender de aprendizaje inicial, nivel, capítulo, hitos, misiones, diálogos, decisiones, eventos y restricciones de personaje/clase/definición; pertenecer al registro no concede elegibilidad. |
| A-126 | Cambios de clase, forma o definición de personaje no eliminan habilidades aprendidas. | Clase, forma y definición siguen siendo dimensiones independientes. Sus restricciones determinan qué puede aprenderse o utilizarse; una transformación puede bloquear uso temporalmente sin olvidar. Al recuperar forma compatible, la habilidad vuelve a estar disponible si cumple los demás requisitos. |
| A-127 | Cada habilidad puede habilitarse en uno o más contextos de ejecución, incluidos exploración libre, combate táctico, menús/pantallas especiales y eventos/situaciones. | El contexto solo determina dónde puede usarse; la misma definición conserva costos, efectos, alcance y potencia en todos sus contextos habilitados. |
| A-128 | Se permiten activaciones automáticas por condiciones, con prioridad individual y una regla global de orden para activaciones simultáneas. | Pueden sucederse respetando el orden. Se admiten encadenamientos; el proyecto fija límite global contra bucles. Usan los mismos costos, enfriamientos y límites que las activadas manualmente. El jugador no tiene interruptor manual para desactivar habilidades pasivas o reactivas. |
| A-129 | Enemigos y NPC usan el mismo sistema general de habilidades que los personajes controlados por el jugador. | Las diferencias se expresan mediante configuración del personaje y su IA; no hay sistema paralelo. |
| A-130 | Cada personaje puede tener configuración de comportamiento de IA para prioridades, condiciones, objetivos, recursos, reacciones y preferencias; se permiten plantillas reutilizables. | Las plantillas siguen las reglas generales aprobadas de actualización global/selectiva, desvinculación, historial/versiones, comparación y actualización preservando personalizaciones. No dependen unas de otras. Un personaje puede cambiar automáticamente entre varios comportamientos, cada uno con plantilla opcional, prioridades, condiciones y acciones propias. |
| A-131 | Se permite coordinación configurable entre grupos de IA con roles extensibles definidos por proyecto. | Plantillas de coordinación pueden definir roles, prioridades, condiciones, tamaños mínimo/máximo y respuesta al tamaño; grupos pueden reorganizar roles y estrategia al perder integrantes. Un combate admite varios grupos independientes con estrategias/plantillas propias y colaboración opcional que no elimina su identidad. La coordinación no requiere memoria individual de acontecimientos; no se incorpora memoria individual de IA. |
| A-132 | El sistema de misiones usa definiciones independientes de eventos y progreso propio por instancia y partida. | Se aprueban los estados, disponibilidad, objetivos, relaciones, decisiones, resultados, recompensas, plazos, historial, guardado, diario/presentación y herramientas de autoría descritos en [Formato de proyecto](PROJECT_FORMAT.md#sistema-de-misiones-a-132). Generación, simulación y depuración pertenecen al editor; no hay generación dinámica de misiones en ejecución. Esta decisión funcional no fija esquema, algoritmos ni disponibilidad de todos los sistemas en runtime. |
| A-133 | Eventos reutilizables y scripting centralizado con edición visual y textual, secuencias cinematográficas y rutas programadas. | Se aprueban las [reglas funcionales D-01 a D-54](PROJECT_FORMAT.md#eventos-y-scripting-a-133), incluida la asistencia externa futura mediante Codex. Se rechaza el generador de scripts con IA integrado en el editor. Se mantienen A-120 y A-132. Los contratos técnicos y la viabilidad por destino siguen abiertos en P-95 a P-107. |
| A-134 | Sistema de novela visual y diálogos. | Se aprueban las [39 decisiones funcionales de A-134](PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134) sobre presentación, conversaciones reutilizables, recursos, continuidad, autoría y validación. Las tres modalidades comparten el modelo de escena de A-04 y el motor de A-133. Se mantienen A-120 y A-132. N-20 y N-38 quedan expresamente rechazadas. P-108 a P-122 reúnen los contratos y pruebas aún pendientes. |
| A-135 | Sistema de interfaces de usuario, menús y HUD. | Se aprueban las [25 decisiones funcionales UI-01 a UI-25](PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) sobre autoría visual, composición, interacción con mando, datos, reutilización, personalización, simulación y validación. Se mantienen A-120, A-132, A-133 y las exclusiones de A-134. Los [antecedentes](ARCHITECTURE.md#11-antecedentes-de-interfaces-menús-y-hud) no acreditan implementación ni compatibilidad en consola. P-123 a P-133 reúnen los aspectos técnicos pendientes. |
| A-136 | Sistema de controles y dispositivos de entrada para un jugador. | El usuario aprobó expresamente las [16 decisiones funcionales IN-01 a IN-16](PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136), sin rechazos en este bloque. Windows y Dreamcast comparten acciones lógicas. Se mantienen las reglas de ejecución de A-120 y la integración con A-133 a A-135. P-134 a P-142 agrupan el trabajo técnico pendiente. |
| A-137 | Sistema centralizado de audio. | El usuario aprobó las [19 decisiones funcionales AU-01 a AU-19](PROJECT_FORMAT.md#sistema-de-audio-a-137) sobre recursos, mezcla, reproducción, espacio, sincronización, autoría y validación. Se mantienen A-120, A-127, A-128 y A-132 a A-136, incluidas sus exclusiones. La [ejecución parcial en Flycast](ARCHITECTURE.md#ejecución-parcial-en-flycast) no cierra los pendientes técnicos P-143 a P-153 ni acredita implementación del sistema. |
| A-138 | Sistema de persistencia de proyectos y catálogos. | Se aprueban las [diez decisiones PE-01 a PE-10](#a-138--sistema-de-persistencia-de-proyectos-y-catálogos) de la etapa 6B del prototipo. [6C a 6E](ROADMAP.md#persistencia-del-prototipo-de-windows) aportan implementación y pruebas acotadas en Windows. P-154 a P-160 siguen abiertos. |
| A-139 | Sistema espacial, transitabilidad y movimiento. | [7B-01 a 7B-40](#a-139--sistema-espacial-transitabilidad-y-movimiento) aprobadas y documentadas. El autor aceptó el alcance de autoría de 7C y 7C.1. La ejecución del sistema espacial sigue fuera de ese alcance. |
| A-140 | Identidad de superficies. | [Alternativa B](PROJECT_FORMAT.md#a-140--identidad-persistente-de-superficies) de P-161. UUID único en el proyecto por clase y propiedad de escena. |
| A-141 | Transformaciones de superficies. | [Alternativa C](PROJECT_FORMAT.md#a-141--geometría-persistente-y-evaluada) de P-162. Espacio según asociación y conservación global por defecto al cambiarla. |
| A-142 | Evolución del documento de escena. | [Alternativa B](PROJECT_FORMAT.md#a-142--versión-explícita-v2-del-documento-de-escena) de P-163. v2 explícita con lectura v1 y actualización autorizada recuperable. |
| A-143 | Cuadrícula táctica multinivel. | [Doce decisiones de 7D.2 y cuatro resoluciones complementarias](#a-143--cuadrícula-táctica-multinivel) aprobadas y documentadas. Implementación y verificación funcional pendientes. |
| A-144 | Investigación geométrica de 7D.3a. | [G01–G05 y CF01–CF04](#a-144--investigación-geométrica-de-7d3a) aprobadas. Investigación cerrada. Backend abierto. |
| A-145 | Fundamentos neutrales de 7D.3b. | [108 decisiones por bloques y R01–R06](#a-145--fundamentos-neutrales-de-7d3b) aprobadas. [Cierre formal por CB01–CB04](#cierre-formal-de-7d3b). |
| A-146 | Generación geométrica de la cuadrícula táctica multinivel. | [Diseño aprobado y puertas I–V](#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c). I aceptada. [II en revisión](../INFORME_ETAPA7D3C_II.md). III–V sin autorización. |
| A-147 | Ampliación del sistema de cámaras. | [Diseño funcional aprobado](#a-147--ampliación-del-sistema-de-cámaras). Ejecución incremental según la hoja de ruta. |

### Restricciones de alcance de A-134

- **N-20 rechazada.** Se excluyen las elecciones con límite de tiempo. Se mantienen los plazos de misiones y las esperas de scripts.
- **N-38 rechazada.** Se excluye el importador de escenas antiguas de `VisualNovel_v6`. La [restricción sobre escenas antiguas](PROJECT_FORMAT.md#propuestas-rechazadas-de-a-134) deja abierta la elección del formato. El uso histórico de JSON no obliga a adoptarlo ni a descartarlo.
- Las tres modalidades usan el motor de A-133. El lenguaje sigue pendiente en P-95 y Lua no es una dependencia obligatoria. Se mantienen D-41 a D-43, sin generación de scripts por IA integrada en el editor ni dependencias de IA en Dreamcast.
- Se conserva el alcance para un jugador, sin multijugador ni requisito de un sistema de físicas. Siguen vigentes las reglas de misiones, combate y movimiento. No se permite descartar contenido silenciosamente ni asumir como límites del modelo las restricciones de los prototipos.
- La aprobación es funcional. Los [antecedentes y pruebas aisladas](ARCHITECTURE.md#10-antecedentes-narrativos) no acreditan implementación en el nuevo editor ni viabilidad de sus capacidades en consola.

### A-138 — Sistema de persistencia de proyectos y catálogos

El [contrato de almacenamiento](PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) desarrolla las diez decisiones aprobadas. Se aplican a la autoría del editor. La exportación, las partidas y las preferencias del jugador mantienen sus propios contratos.

| Decisión | Requisito aprobado |
|---|---|
| [PE-01. Formato de proyectos y escenas](PROJECT_FORMAT.md#pe-01-formato-de-proyectos-y-escenas) | Manifiesto y escenas independientes en JSON versionado, con binarios separados. |
| [PE-02. Persistencia de catálogos](PROJECT_FORMAT.md#pe-02-persistencia-de-catálogos) | Manifiesto y un JSON por recurso bajo la autoridad de cada catálogo. |
| [PE-03. Originales y representaciones derivadas](PROJECT_FORMAT.md#pe-03-originales-y-representaciones-derivadas) | Originales, dependencias y ediciones no reconstruibles permanentes. Solo se descartan derivados regenerables. |
| [PE-04. Organización física](PROJECT_FORMAT.md#pe-04-organización-física) | Raíces diferenciadas, vínculos múltiples y traslados explícitos sin cambio de identidad. |
| [PE-05. Primitivas geométricas](PROJECT_FORMAT.md#pe-05-primitivas-geométricas) | Catálogo básico de solo lectura y generadores versionados para las cuatro primitivas existentes. |
| [PE-06. Identidades y correspondencias](PROJECT_FORMAT.md#pe-06-identidades-y-correspondencias) | Identidades persistentes y correspondencias permanentes. Reabrir o regenerar conserva los UUID. |
| [PE-07. Estado del editor](PROJECT_FORMAT.md#pe-07-estado-del-editor) | Datos de juego, metadatos compartidos, preferencias locales y trabajo temporal separados. |
| [PE-08. Versionado y compatibilidad](PROJECT_FORMAT.md#pe-08-versionado-y-compatibilidad) | JSON UTF-8 determinista, formatos por tipo, preservación de desconocidos y migraciones autorizadas. |
| [PE-09. Acceso y concurrencia](PROJECT_FORMAT.md#pe-09-acceso-y-concurrencia) | Un escritor y múltiples lectores por autoridad, con detección de conflictos externos. |
| [PE-10. Integridad y recuperación](PROJECT_FORMAT.md#pe-10-integridad-y-recuperación) | Guardado manual seguro, registro previo, staging, publicación coordinada y recuperación verificable desde 6C. |

La [arquitectura](ARCHITECTURE.md#autoridades-y-persistencia-de-autoría) delimita responsabilidades y el [modelo de escenas](SCENE_MODEL.md#persistencia-de-escenas) aplica A-51 y A-52. Las [etapas 6C a 6E del prototipo](ROADMAP.md#persistencia-del-prototipo-de-windows) documentan resultados en Windows. Los esquemas físicos, las bibliotecas y los mecanismos definitivos permanecen abiertos.

Los antecedentes sobre JSON de A-134 se refieren a las escenas históricas y al lenguaje de scripts. PE-01 no incorpora el importador rechazado en N-38 ni decide P-95.

### A-139 — Sistema espacial, transitabilidad y movimiento

Se aprueban las 40 decisiones funcionales del [contrato espacial](PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139). Se conservan los identificadores individuales. La [escena](SCENE_MODEL.md#espacio-transitable-de-la-escena) es común a ambos modos y el [modelo neutral](ARCHITECTURE.md#sistema-espacial-en-el-modelo-neutral) separa autoría, evaluación y ejecución. Las recomendaciones de implementación siguen sujetas a autorización. Los [contratos previos a 7C](#contratos-técnicos-aprobados-para-7c) están aprobados.

| Decisión y contrato | Pendiente relacionado | Etapa de referencia |
|---|---|---|
| [7B-01 — Superficies explícitas](PROJECT_FORMAT.md#7b-01--superficies-explícitas) | P-161 | 7C |
| [7B-02 — Identidad y asociación](PROJECT_FORMAT.md#7b-02--identidad-y-asociación) | P-161 | 7C |
| [7B-03 — Geometría extensible](PROJECT_FORMAT.md#7b-03--geometría-extensible) | P-162 | 7C |
| [7B-04 — Generación desde objetos](PROJECT_FORMAT.md#7b-04--generación-desde-objetos) | P-162 | 7C |
| [7B-05 — Huecos y exclusiones](PROJECT_FORMAT.md#7b-05--huecos-y-exclusiones) | P-162 | 7C |
| [7B-06 — Niveles organizativos](PROJECT_FORMAT.md#7b-06--niveles-organizativos) | P-169 | 7C y ampliaciones posteriores |
| [7B-07 — Posición contextual](PROJECT_FORMAT.md#7b-07--posición-contextual) | P-162 | 7C |
| [7B-08 — Plantillas espaciales](PROJECT_FORMAT.md#7b-08--plantillas-espaciales) | P-169 | 7C y ampliaciones posteriores |
| [7B-09 — Cuadrícula común](PROJECT_FORMAT.md#7b-09--cuadrícula-común) | P-164 | 7D |
| [7B-10 — Identidad contextual](PROJECT_FORMAT.md#7b-10--identidad-contextual) | P-164 | 7D |
| [7B-11 — Cobertura geométrica](PROJECT_FORMAT.md#7b-11--cobertura-geométrica) | P-164 | 7D |
| [7B-12 — Centro obligatorio (alternativa A elegida)](PROJECT_FORMAT.md#7b-12--centro-obligatorio-alternativa-a-elegida) | P-164 | 7D |
| [7B-13 — Direcciones y adyacencia](PROJECT_FORMAT.md#7b-13--direcciones-y-adyacencia) | P-165 | Fuera de 7D según A-143 |
| [7B-14 — Costo uniforme (alternativa A elegida)](PROJECT_FORMAT.md#7b-14--costo-uniforme-alternativa-a-elegida) | P-165 | Fuera de 7D según A-143 |
| [7B-15 — Patrones de ocupación](PROJECT_FORMAT.md#7b-15--patrones-de-ocupación) | P-165 | Fuera de 7D según A-143 |
| [7B-16 — Rotación de patrones](PROJECT_FORMAT.md#7b-16--rotación-de-patrones) | P-165 | Fuera de 7D según A-143 |
| [7B-17 — Ocupación multisuperficie](PROJECT_FORMAT.md#7b-17--ocupación-multisuperficie) | P-165 | Fuera de 7D según A-143 |
| [7B-18 — Conectividad híbrida](PROJECT_FORMAT.md#7b-18--conectividad-híbrida) | P-166 | 7E |
| [7B-19 — Direcciones independientes](PROJECT_FORMAT.md#7b-19--direcciones-independientes) | P-166 | 7E |
| [7B-20 — Accesos y destinos](PROJECT_FORMAT.md#7b-20--accesos-y-destinos) | P-166 | 7E |
| [7B-21 — Disponibilidad dinámica](PROJECT_FORMAT.md#7b-21--disponibilidad-dinámica) | P-166 | 7E |
| [7B-22 — Superficies móviles](PROJECT_FORMAT.md#7b-22--superficies-móviles) | P-167 | 7E–7F |
| [7B-23 — Transporte táctico](PROJECT_FORMAT.md#7b-23--transporte-táctico) | P-167 | 7E–7F |
| [7B-24 — Trayectorias especiales](PROJECT_FORMAT.md#7b-24--trayectorias-especiales) | P-166 | 7E |
| [7B-25 — Validación espacial y excepciones](PROJECT_FORMAT.md#7b-25--validación-espacial-y-excepciones) | P-166 | 7E |
| [7B-26 — Cambio de modalidad](PROJECT_FORMAT.md#7b-26--cambio-de-modalidad) | P-168 | 7F e integración posterior |
| [7B-27 — Despliegue interactivo](PROJECT_FORMAT.md#7b-27--despliegue-interactivo) | P-168 | 7F e integración posterior |
| [7B-28 — Ocupación y paso](PROJECT_FORMAT.md#7b-28--ocupación-y-paso) | P-165 | Fuera de 7D según A-143 |
| [7B-29 — Reservas](PROJECT_FORMAT.md#7b-29--reservas) | P-167 | 7E–7F |
| [7B-30 — Regiones de combate](PROJECT_FORMAT.md#7b-30--regiones-de-combate) | P-168 | 7F e integración posterior |
| [7B-31 — Participación dinámica](PROJECT_FORMAT.md#7b-31--participación-dinámica) | P-168 | 7F e integración posterior |
| [7B-32 — Actividad ajena al encuentro](PROJECT_FORMAT.md#7b-32--actividad-ajena-al-encuentro) | P-168 | 7F e integración posterior |
| [7B-33 — Definiciones persistentes y caché](PROJECT_FORMAT.md#7b-33--definiciones-persistentes-y-caché) | P-163 | 7C |
| [7B-34 — Estado espacial de partida](PROJECT_FORMAT.md#7b-34--estado-espacial-de-partida) | P-170 | 7F–7G |
| [7B-35 — Impacto y referencias](PROJECT_FORMAT.md#7b-35--impacto-y-referencias) | P-161 | 7C |
| [7B-36 — Validación contextual](PROJECT_FORMAT.md#7b-36--validación-contextual) | P-163 | 7C |
| [7B-37 — Simulación espacial](PROJECT_FORMAT.md#7b-37--simulación-espacial) | P-170 | 7F–7G |
| [7B-38 — Representación y exportación](PROJECT_FORMAT.md#7b-38--representación-y-exportación) | P-171 | 7G y destino |
| [7B-39 — Presupuestos y límites por plataforma](PROJECT_FORMAT.md#7b-39--presupuestos-y-límites-por-plataforma) | P-171 | 7G y destino |
| [7B-40 — Verificación y aceptación](PROJECT_FORMAT.md#7b-40--verificación-y-aceptación) | P-171 | 7G y destino |

La tabla señala una relación principal por decisión. El detalle y las dependencias complementarias figuran en [Aspectos pendientes](#aspectos-pendientes). Las etapas indican cuándo revisar cada asunto y no comprometen la implementación completa. El [plan de Windows](ROADMAP.md#sistema-espacial-del-prototipo-de-windows) conserva la numeración arquitectónica independiente.

**Elecciones y límites.** En 7B-12 y 7B-14 se eligió la alternativa A. Se excluyen destinos tácticos alternativos dentro de la casilla y modificadores contextuales del costo base ordinario. En 7B-26 se admite una combinación por encuentro, bando y participante. Una política exclusivamente automática o exclusivamente predefinida no cubre por sí sola el despliegue interactivo de 7B-27.

El registro pasa de A-55 a A-60. No se reconstruyen ni reutilizan A-56 a A-59. Antes de implementar las transiciones afectadas, recuperar o ratificar el detalle de tipos, puntos y resultados de interrupción de exploración con P-79 y P-104. Se conserva A-120 en ambos modos.

### Contratos técnicos aprobados para 7C

El autor aprobó los [contratos de escena](PROJECT_FORMAT.md#contratos-espaciales-de-escena) sin autorizar su implementación. Se mantienen las 40 decisiones de A-139. Los pendientes siguientes conservan su numeración y se limitan en cada caso al trabajo restante.

### A-143 — Cuadrícula táctica multinivel

**Aprobada y documentada en 7D.2.** El ejecutable de 7C.1 no ofrece esta cuadrícula. La entrega parcial de fundamentos se documenta en A-145. La cuadrícula funcional sigue pendiente. El autor aprobó el cierre documental de 7D.2, A-143 con sus 217 reglas y la subdivisión 7D.3a–7D.3f. La autorización inicial se limitó a 7D.3a, cerrada en A-144.

El bloque desarrolla A-139 y conserva A-138 y A-140 a A-142. Léase junto con el [modelo geométrico](SCENE_MODEL.md#geometría-táctica-de-a-143), la [arquitectura](ARCHITECTURE.md#generación-táctica-de-a-143), el [contrato lógico de persistencia](PROJECT_FORMAT.md#persistencia-táctica-de-a-143) y la [secuencia del prototipo](ROADMAP.md#7d--cuadrícula-táctica-multinivel). El registro conserva las alternativas aprobadas. Las reglas de 7D-01 a 7D-06 proceden de una reconstrucción contextual, sin certificación literal de las conversaciones. Las restantes se consolidaron desde los contratos visibles.

Las resoluciones pertenecen a A-143. Prevalecen solo en el aspecto que precisan. Subsisten las demás obligaciones originales. Las viñetas iniciales se numeran en orden de origen para su trazabilidad.

|Resolución aprobada|Contrato refinado|Alcance vigente|
|---|---|---|
|[H01 B](#h01)|7D-01 y 7D-10|Base opcional y tres modos. El modo sin configuración amplía las dos opciones iniciales.|
|[H02 C](#h02)|7D-08 y 7D-09|Recuperación condicionada y prueba de continuidad tras reapertura.|
|[H03 B](#h03)|7D-04, 7D-05 y 7D-07|Continuidad de área y clasificación independiente del centro.|
|[H04 B](#h04)|7D-06 y 7D-07|Autoría de exclusiones independientes superpuestas. Precisa qué contactos entre contornos admite 7C-01 en la evolución futura.|

La auditoría fue estática. H01–H04 resuelven las cuatro ambigüedades contractuales. H13 sigue abierto en P-163. No se eligen bibliotecas, tolerancias, representación de evidencia, esquema físico, binario de destino, paralelismo ni optimizaciones incrementales avanzadas. Ejemplos, maquetas y tamaños de ensayo orientan la verificación sin constituir valores obligatorios de rendimiento.

#### 7D-01

**Configuración y herencia (A)**

- **7D-01.01** Configuración táctica general por proyecto; cada escena hereda el conjunto completo o posee una configuración propia completa. No hay herencia por campo.
- **7D-01.02** Las escenas nuevas heredan si existe configuración general. Al personalizar, copiar la configuración general como punto de partida; permitir restablecer la herencia.
- **7D-01.03** Mostrar origen y valores efectivos, previsualizar impacto antes de confirmar. Independencia respecto de la guía de colocación.
- **7D-01.04** No imponer valores nuevos a proyectos anteriores automáticamente.

#### 7D-02

**Coordenadas e índices (A)**

- **7D-02.01** Cuadrícula cuadrada común a todas las superficies de una escena, en plano horizontal X/Z; lado en metros, origen X/Z y rotación en grados; sin parámetro Y.
- **7D-02.02** Origen en esquina, índices enteros con signo mediante piso matemático; índices negativos válidos. Ángulo positivo de +X hacia +Z; normalizar ángulos equivalentes.
- **7D-02.03** Base u=(cos θ,sin θ), v=(-sin θ,cos θ); centro O+s[(i+0.5)u+(j+0.5)v]. Altura derivada de la superficie. La fórmula explicita la convención aprobada.
- **7D-02.04** Proyectos nuevos: lado 1 m, origen (0,0), rotación 0°. Modificables; no aplicar automáticamente a anteriores. Tamaño de casilla independiente del tamaño del personaje.
- **7D-02.05** Verificar finitud, rango, representabilidad y recursos; no fijar extensión arbitraria. Cambios de origen, tamaño o rotación obligan a reevaluar referencias, sin remapeo silencioso.

#### 7D-03

**Cobertura (A)**

- **7D-03.01** Tres políticas: cobertura completa, centro incluido, porcentaje mínimo. Predeterminada para proyectos nuevos: mínimo 75%, configurable.
- **7D-03.02** Cobertura horizontal proyectada X/Z: intersección de casilla con superficie menos huecos, dividida por área horizontal de casilla. Exclusiones no restan apoyo.
- **7D-03.03** Umbral inclusivo; exigir área positiva incluso con mínimo 0%; contacto de área cero no genera casilla.
- **7D-03.04** Separar existencia, validez del centro y compatibilidad de utilización. Centro horizontal obligatorio, sin puntos alternativos; altura evaluada sobre la superficie.
- **7D-03.05** Inspeccionar candidatos descartados y sus causas. Tolerancias según 7D-07.

#### 7D-04

**Bordes (B)**

- **7D-04.01** Borde exterior y vértices pertenecen al apoyo; borde y vértices de hueco pertenecen al hueco, sin apoyo; borde y vértices de exclusión pertenecen a región restringida.
- **7D-04.02** Clasificación geométrica no equivale a compatibilidad de personaje. Ante incertidumbre intentar cálculo más robusto; si persiste, resultado indeterminado no utilizable tácticamente.
- **7D-04.03** No corregir geometría ni fusionar o conectar superficies por coincidencia de bordes. Cada superficie se evalúa independientemente: dos apoyos de 50% no suman 100%; bajo política de centro pueden existir ambos si cumplen los requisitos.

#### 7D-05

**Fragmentos (A)**

- **7D-05.01** Sumar áreas de todos los fragmentos de una misma superficie; conservar información de componentes y área del componente central cuando sea inequívoca.
- **7D-05.02** Contacto exclusivamente puntual no constituye continuidad de área; costuras artificiales de triangulación no crean fragmentos.
- **7D-05.03** Una casilla por superficie, índices y contexto; no crear casillas adicionales ni centros alternativos; no sumar superficies diferentes.
- **7D-05.04** Inspeccionar y diagnosticar fragmentación sin tratarla necesariamente como error. Una casilla puede existir por porcentaje y carecer de apoyo central. Compatibilidad de personaje posterior.

#### 7D-06

**Exclusiones (C)**

- **7D-06.01** Exclusiones no reducen cobertura de apoyo ni eliminan identidad de casilla. Calcular área de apoyo afectada por la unión de exclusiones, sin doble conteo.
- **7D-06.02** Clasificar centro dentro o sobre borde de exclusión; una exclusión parcial que no alcanza el centro no bloquea automáticamente toda la casilla. Una exclusión aplicable que alcanza el centro restringe su uso.
- **7D-06.03** Compatibilidad efectiva futura según dimensiones, patrón de ocupación, capacidades y restricciones del personaje; evaluar posición final y trayectoria.
- **7D-06.04** Conservar referencias a exclusiones responsables; distinguir visualmente apoyo, huecos y restricciones parciales/completas. No desplazar centro.
- **7D-06.05** En 7D calcular áreas, clasificación central, indicadores parciales y referencias; sin personajes, colisiones dinámicas, físicas ni movimiento. Sin perfil, indicar compatibilidad no evaluada, no transitabilidad universal.

#### 7D-07

**Precisión y algoritmos (D)**

- **7D-07.01** Intersecciones poligonales capaces de identificar componentes, huecos y áreas.
- **7D-07.02** Métodos especializados sencillos permitidos si equivalentes.
- **7D-07.03** Triangulación y recorte como posibles comprobaciones independientes.
- **7D-07.04** Muestreo aproximado no autoritativo.
- **7D-07.05** Nuevos cálculos en doble precisión o método robusto equivalente.
- **7D-07.06** Tolerancias diferenciadas posicionales, angulares, área, cobertura, intersección y altura.
- **7D-07.07** Valores justificados con pruebas reproducibles.
- **7D-07.08** Coordenadas locales de trabajo para reducir errores sin alterar geometría autoritativa.
- **7D-07.09** No corregir automáticamente vértices, contornos o centros.
- **7D-07.10** Diagnosticar indeterminación e impedir utilización táctica.
- **7D-07.11** Altura central mediante plano mundial evaluado.
- **7D-07.12** Reproducibilidad con entradas/configuraciones equivalentes.
- **7D-07.13** Independencia de Qt y OpenGL.
- **7D-07.14** Evaluar dependencias externas antes de solicitar autorización para incorporarlas.
- **7D-07.15** Verificar con casos analíticos, límite y comparaciones independientes.

No reutilizar automáticamente tolerancias de 7C; distinguir error absoluto/relativo y redondeo de presentación. La precisión perdida en transformaciones existentes no se recupera convirtiendo a double; demostrar necesidad antes de proponer reescritura. No fijar aún biblioteca, memoria, precisión de exportación ni rendimiento Dreamcast.

#### 7D-08

**Identidad y referencias (A)**

- **7D-08.01** Identidad contextual derivada: proyecto, escena, superficie, índices horizontales y contexto de cuadrícula.
- **7D-08.02** Sin UUID individual obligatorio.
- **7D-08.03** Configuración canónica verificable: lado, origen, rotación normalizada, política, umbral cuando aplica, versión semántica; huella opcional como acelerador, no autoridad.
- **7D-08.04** Separar versión semántica de versión interna del generador.
- **7D-08.05** Separar identidad, existencia, compatibilidad y vigencia.
- **7D-08.06** Conservar identidad cuando continuidad geométrica verificable.
- **7D-08.07** Reevaluar referencias ante cambios de geometría, altura, cobertura, restricciones o configuración.
- **7D-08.08** Independencia de superficies incluso coincidentes espacialmente.
- **7D-08.09** Conservar referencias originales no resueltas/incompatibles y diagnósticos.
- **7D-08.10** Sin reasignación por proximidad, altura, nombre u orden.
- **7D-08.11** Remapeo en duplicación solo con correspondencia verificable y autorizada.
- **7D-08.12** Deshacer/rehacer puede recuperar compatibilidad al restaurar condiciones.
- **7D-08.13** Diferir incompatibilidades funcionales durante edición si integridad conservada.
- **7D-08.14** Impedir operaciones que exijan referencias válidas no verificadas.
- **7D-08.15** Futuras identidades compactas Dreamcast con correspondencia verificable, sin sustituir autoridad.

Estados: resuelta compatible, resuelta incompatible, casilla inexistente, superficie inexistente, contexto incompatible, pendiente de regeneración, indeterminada. Contexto de proyecto implícito solo si inequívoco y verificado. Altura no forma parte de identidad; cambiarla exige reevaluar dependencias. No seleccionar formato binario, huella ni serialización concreta todavía.

#### 7D-09

**Estructuras y regeneración (D)**

- **7D-09.01** Representación dispersa.
- **7D-09.02** Vectores ordenados por superficie inicialmente.
- **7D-09.03** Índice inverso horizontal para consultas multinivel, incorporación según necesidad.
- **7D-09.04** Sin cantidad fija de apoyos por posición.
- **7D-09.05** Evitar almacenar regiones vacías innecesariamente.
- **7D-09.06** Orden reproducible de generación y consulta.
- **7D-09.07** Regeneración completa inicial como referencia.
- **7D-09.08** Localizada posterior previa verificación de equivalencia.
- **7D-09.09** Invalidación inmediata ante cambios confirmados.
- **7D-09.10** Distinguir vigente, pendiente, fallido y desactualizado.
- **7D-09.11** Separar previsualización y estado confirmado.
- **7D-09.12** Descartar resultados correspondientes a entradas antiguas.
- **7D-09.13** Publicar registros e índices conjuntamente, sin incoherencia.
- **7D-09.14** Reconstruir al deshacer, rehacer, reabrir o recuperar.
- **7D-09.15** Conservar definiciones y referencias autorales independientemente.
- **7D-09.16** No guardar inicialmente casillas derivadas en documentos autoritativos.
- **7D-09.17** Permitir representaciones optimizadas Dreamcast sin alterar contrato.
- **7D-09.18** Justificar optimizaciones con mediciones reproducibles.

Invalidar por cambios de contorno, hueco, exclusión, altura, transformación asociada o ancestros, configuración efectiva, creación/eliminación; nombre, cámara, guía y filtros no requieren regeneración geométrica si entradas no cambian. Previsualización cancelable, no autoritativa. Sin elección de multihilo, ancho de índices ni presupuesto definitivo. Cachés persistentes futuras solo regenerables y verificables.

#### 7D-10

**Persistencia (B)**

- **7D-10.01** Evolución independiente de proyecto y escena.
- **7D-10.02** Proyecto v2 y escena v3 para datos autoritativos nuevos.
- **7D-10.03** Catálogo v1 sin cambios.
- **7D-10.04** Lectura de proyecto v1 y escenas v1/v2.
- **7D-10.05** Coexistencia de versiones de escena.
- **7D-10.06** Ausencia de configuración reconocible explícitamente.
- **7D-10.07** Valores predeterminados solo para proyectos nuevos, no impuestos a existentes.
- **7D-10.08** Configuración general persistente en proyecto.
- **7D-10.09** Configuración propia completa persistente en escena.
- **7D-10.10** No duplicar configuración heredada.
- **7D-10.11** No actualizar documentos solo por generar datos derivados.
- **7D-10.12** Autorización previa a actualizar documentos existentes.
- **7D-10.13** Conservar versión anterior si escritura verificablemente compatible.
- **7D-10.14** Invalidar derivados de escenas afectadas.
- **7D-10.15** Conservar referencias incompatibles y diagnósticos sin reasignación.
- **7D-10.16** Reutilizar persistencia recuperable.
- **7D-10.17** Coordinar modificaciones relacionadas entre documentos.
- **7D-10.18** Conservar datos desconocidos o bloquear escrituras con riesgo de pérdida.
- **7D-10.19** Sin conversiones descendentes ni eliminación automática de respaldos.
- **7D-10.20** Verificar lectores anteriores, recuperación ante interrupciones y reconstrucción equivalente.

Escenas heredadas antiguas pueden evaluar configuración del proyecto sin reescritura solo por generación; escena v1 sin superficies no genera casillas por configuración sola. Una personalización de escena no obliga por sí sola a actualizar proyecto. Cambios generales afectan escenas heredadas incluso cerradas, sin reescribirlas automáticamente. Cancelación conserva originales. Si coordinación recuperable existente es insuficiente, informar antes de implementar. Nombres JSON de ejemplos no aprobados como esquema definitivo. Auditar semántica de ausencia frente a herencia explícita y compatibilidad real de combinaciones de versiones.

#### 7D-11

**Herramientas visuales (C)**

- **7D-11.01** Visualización táctica en viewport principal.
- **7D-11.02** Independencia de guía de colocación.
- **7D-11.03** Activar/ocultar ambas independientemente.
- **7D-11.04** Modo selección e inspección.
- **7D-11.05** Selección entre apoyos superpuestos.
- **7D-11.06** Conservar vistas perspectiva y ortográficas.
- **7D-11.07** Filtros por superficie, nivel y estado geométrico.
- **7D-11.08** Mostrar/ocultar/aislar niveles sin consecuencias funcionales.
- **7D-11.09** Visualizar centros obligatorios.
- **7D-11.10** Distinguir aceptadas, descartadas, fragmentadas, restringidas, indeterminadas y pendientes.
- **7D-11.11** Símbolos y patrones además de colores.
- **7D-11.12** Propiedades calculadas de solo lectura.
- **7D-11.13** Navegación hacia definiciones responsables.
- **7D-11.14** Ventana especializada de configuración.
- **7D-11.15** Identificar herencia o configuración propia.
- **7D-11.16** Previsualizar antes de confirmar.
- **7D-11.17** Informar impacto sobre escenas y referencias.
- **7D-11.18** Deshacer/rehacer de modificaciones autoritativas según ámbito.
- **7D-11.19** Separar resultados provisionales y confirmados.
- **7D-11.20** Conservar composición y dibujo existentes.
- **7D-11.21** Contraste adecuado, evitar conflictos de herramientas y atajos.
- **7D-11.22** Sin movimiento, ocupación ni combate.

Selección directa más lista de candidatos ambiguos; incluir superficies sin nivel. Inspector: identidad, índices, centro XYZ, origen configuración, cobertura total/central, fragmentos, apoyo central, restricciones y causas, compatibilidad sin evaluar. Verde no equivale a transitabilidad universal. Mostrar descartadas bajo demanda cuando proceda. Maquetas y atajos no son especificación gráfica definitiva. P-172 fuera del alcance.

#### 7D-12

**Alcance y aceptación (C)**

- **7D-12.01** Limitar a generación, representación, consulta, inspección y persistencia de cuadrícula multinivel.
- **7D-12.02** Mantener 7D.3 modelo neutral/generación, 7D.4 editor visual/persistencia, 7D.5 integración/validación.
- **7D-12.03** Verificar cada subetapa.
- **7D-12.04** Geometría independiente de Qt/OpenGL.
- **7D-12.05** Implementar once decisiones anteriores sin alteración unilateral.
- **7D-12.06** Persistencia antes de habilitar modificaciones autoritativas permanentes.
- **7D-12.07** Reutilizar recuperación existente.
- **7D-12.08** Pruebas analíticas y automatizadas.
- **7D-12.09** Regresiones de etapas anteriores.
- **7D-12.10** Medir generación, regeneración, consulta y visualización.
- **7D-12.11** Medir memoria permanente y picos temporales.
- **7D-12.12** Escenarios de distintas cantidades y complejidades.
- **7D-12.13** Detectar configuraciones inválidas o inseguras.
- **7D-12.14** Cancelar operaciones costosas; no publicar resultados parciales como válidos.
- **7D-12.15** Sin límites definitivos de casillas, memoria o FPS sin evidencia.
- **7D-12.16** Mantener posibilidad de representación optimizada Dreamcast.
- **7D-12.17** Proyecto de ejemplo y portable.
- **7D-12.18** Verificación manual antes de cierre.
- **7D-12.19** Documentar resultados, limitaciones, pendientes y trazabilidad.
- **7D-12.20** Sin movimiento, conexiones funcionales, ocupación dinámica, combate ni exportación definitiva Dreamcast.

Objetivos de ensayo (no garantías): 100, 1.000, 10.000 y 100.000 casillas, geometrías simples/complejas, dispersión y alturas. Registrar hardware, compilación, metodología, apertura/guardado además de métricas anteriores. Estimar candidatos y recursos antes de asignaciones, comprobar desbordamientos, no modificar configuración para reducir consumo. Memorias físicas Dreamcast 16 MiB principal, 8 video, 2 audio, no presupuesto intercambiable. Mantener persistencia desde introducción de estructuras autoritativas utilizables; auditar frontera 7D.3/7D.4 antes de programar.

**Matriz mínima de verificación futura**

Coordenadas y límites; rectángulos, convexos/cóncavos; tres políticas; bordes/vértices; fragmentos y contactos puntuales; huecos; exclusiones parciales/centrales/completas/superpuestas; alturas/rampas/transformaciones; apoyos coincidentes; identidad y duplicación; invalidación y resultados obsoletos; historial; versiones; recuperación; lectores anteriores; regresiones; robustez; rendimiento. Ejemplo analítico: hueco central 0,2×0,2 m en casilla 1 m²: 96% cobertura, generada al 75%, centro sin apoyo.

Verificación manual preliminar: proyecto nuevo y anterior; configuración propia; tamaño/origen/rotación; rectángulo y cóncavo; tres políticas; hueco central; exclusión parcial; fragmentación; rampa; apoyos superpuestos; filtros; guía independiente; edición y regeneración; entidad asociada; historial; cancelación; guardado/reapertura; herramientas anteriores. Cierre exige documentación, trazabilidad, corrección, recuperación, regresiones, mediciones, usabilidad, portable y aceptación del usuario. No cerrar pendientes arquitectónicos automáticamente.

#### H01

**Ausencia de configuración general y comportamiento de la herencia (B)**

- **H01-01** La configuración táctica general del proyecto será opcional.
- **H01-02** Los proyectos nuevos tendrán inicialmente la configuración predeterminada aprobada en 7D-02 y 7D-03.
- **H01-03** El formato proyecto v2 admitirá la ausencia explícita de configuración general.
- **H01-04** Las escenas v3 podrán declarar tres modos: sin configuración, heredada o propia.
- **H01-05** La configuración propia deberá contener todos los parámetros necesarios.
- **H01-06** Una escena heredada sin configuración general permanecerá en estado de herencia sin resolver y no generará casillas.
- **H01-07** Una escena explícitamente sin configuración no generará casillas aunque el proyecto disponga de configuración general.
- **H01-08** Las escenas antiguas v1 y v2 se interpretarán como implícitamente heredadas, sin necesidad de modificar sus documentos.
- **H01-09** Una escena v3 con configuración propia podrá coexistir con un proyecto v1.
- **H01-10** Las escenas nuevas utilizarán inicialmente el modo heredado.
- **H01-11** Cuando no exista una configuración general que copiar, el usuario podrá introducir manualmente una configuración propia completa.
- **H01-12** Restablecer la herencia no creará automáticamente una configuración general.
- **H01-13** Eliminar la configuración general requerirá analizar previamente el impacto sobre las escenas dependientes y sus referencias.
- **H01-14** Una escena v3 sin declaración de modo se considerará incompleta, no una escena deliberadamente desactivada.
- **H01-15** Los datos inválidos o incompletos no serán reemplazados silenciosamente por los valores predeterminados.
- **H01-16** La ausencia de configuración táctica no eliminará superficies, huecos, exclusiones ni otras definiciones espaciales.
- **H01-17** La visualización de la cuadrícula seguirá siendo independiente de su configuración.
- **H01-18** Los cambios de modo deberán ser explícitos, reversibles, diagnosticables y persistidos mediante los mecanismos recuperables aprobados.
- **H01-19** No se introducirán configuraciones, migraciones ni escrituras automáticas al abrir proyectos anteriores.

#### H02

**Continuidad de identidad de casillas que desaparecen y reaparecen (C)**

- **H02-01** La desaparición de una casilla derivada no eliminará automáticamente sus referencias persistentes.
- **H02-02** Se conservará la identidad contextual original de cada referencia.
- **H02-03** La regeneración no constituirá por sí misma una pérdida de continuidad.
- **H02-04** Las previsualizaciones y los resultados provisionales no modificarán las referencias autoritativas.
- **H02-05** Una desaparición confirmada deberá distinguirse de una regeneración pendiente, fallida o indeterminada.
- **H02-06** La coincidencia de identidad contextual será necesaria, pero no siempre suficiente, para recuperar automáticamente una referencia.
- **H02-07** La recuperación automática requerirá evidencia verificable de continuidad.
- **H02-08** Deshacer, rehacer y restaurar estados verificables podrán restablecer esa continuidad.
- **H02-09** Una edición ordinaria también podrá recuperar referencias automáticamente cuando la continuidad pueda demostrarse.
- **H02-10** Cuando la evidencia sea insuficiente, la referencia permanecerá pendiente de revisión.
- **H02-11** El usuario podrá confirmar explícitamente la recuperación de una referencia a la misma identidad contextual.
- **H02-12** La recuperación de identidad será independiente de la evaluación de compatibilidad funcional.
- **H02-13** Una referencia recuperada podrá permanecer funcionalmente incompatible.
- **H02-14** Una superficie nueva no heredará las referencias de otra superficie por coincidencia geométrica.
- **H02-15** Los cambios de contexto no provocarán reasignaciones silenciosas.
- **H02-16** Se conservará la evidencia necesaria para verificar la continuidad después de guardar, cerrar y reabrir el proyecto.
- **H02-17** No será obligatorio convertir cada casilla derivada en un recurso persistente ni asignarle un UUID individual.
- **H02-18** No será obligatorio mantener un historial permanente de todas las casillas generadas; deberá conservarse la información necesaria para las referencias autoritativas afectadas.
- **H02-19** Las confirmaciones explícitas serán reversibles y estarán sujetas a los mecanismos de persistencia y recuperación correspondientes.
- **H02-20** Los mecanismos concretos de representación de evidencia y verificación de continuidad deberán diseñarse y probarse durante las subetapas posteriores.

#### H03

**Componentes conectados mediante contactos lineales (B)**

- **H03-01** Los componentes de apoyo se determinarán a partir de la geometría resultante de la intersección entre la casilla y una superficie, descontando sus huecos.
- **H03-02** La continuidad de componentes se basará en la continuidad bidimensional del área de apoyo.
- **H03-03** Los contactos exclusivamente puntuales no fusionarán componentes.
- **H03-04** Las conexiones exclusivamente lineales y sin anchura tampoco fusionarán componentes.
- **H03-05** Los bordes compartidos entre regiones cuya unión forme un área continua no constituirán necesariamente una discontinuidad.
- **H03-06** Las divisiones artificiales introducidas por triangulación, recorte u otros algoritmos no generarán fragmentos ficticios.
- **H03-07** Las conexiones con anchura positiva verificable podrán establecer continuidad geométrica.
- **H03-08** No se establecerá durante 7D una anchura mínima funcional para considerar conectados dos fragmentos.
- **H03-09** Las tolerancias numéricas no sustituirán los futuros requisitos de dimensiones, ocupación o movimiento de personajes.
- **H03-10** Cuando no pueda determinarse la continuidad de manera fiable, se conservará y diagnosticará la incertidumbre.
- **H03-11** No se modificarán automáticamente los contornos para resolver discontinuidades o problemas numéricos.
- **H03-12** La cobertura total seguirá calculándose mediante la suma de las áreas de apoyo de los componentes de una misma superficie, sin duplicaciones.
- **H03-13** La clasificación del centro seguirá siendo independiente de la cantidad de componentes.
- **H03-14** Las exclusiones no modificarán la fragmentación del apoyo geométrico, aunque puedan dividir posteriormente las regiones utilizables por un personaje.
- **H03-15** La coincidencia de regiones pertenecientes a superficies diferentes no fusionará sus componentes ni sus casillas.
- **H03-16** La continuidad geométrica dentro de una casilla no implicará automáticamente transitabilidad ni conectividad funcional.
- **H03-17** El inspector permitirá identificar la cantidad de componentes y los resultados indeterminados.
- **H03-18** Las pruebas automatizadas deberán incluir contactos puntuales, conexiones lineales, bordes compartidos, costuras artificiales, corredores estrechos y casos numéricamente indeterminados.

#### H04

**Autoría de exclusiones superpuestas (B)**

- **H04-01** El editor permitirá crear exclusiones geométricamente superpuestas.
- **H04-02** Se admitirán contactos puntuales y lineales entre exclusiones.
- **H04-03** Se admitirán exclusiones parcialmente superpuestas, anidadas y completamente coincidentes.
- **H04-04** Cada exclusión conservará su UUID e identidad independiente.
- **H04-05** Cada exclusión conservará su geometría autoritativa.
- **H04-06** Se conservarán sus asociaciones individuales con entidades y superficies.
- **H04-07** La coincidencia geométrica no implicará equivalencia de identidad.
- **H04-08** No se fusionarán automáticamente las definiciones autoritativas.
- **H04-09** Las exclusiones podrán modificarse, eliminarse, duplicarse y seleccionarse individualmente.
- **H04-10** El generador calculará la unión geométrica de las exclusiones aplicables.
- **H04-11** Las áreas superpuestas no se contabilizarán varias veces.
- **H04-12** La unión geométrica será una representación derivada y regenerable.
- **H04-13** Las exclusiones no reducirán la cobertura de apoyo utilizada para generar casillas.
- **H04-14** Se permitirá la coincidencia parcial o completa entre exclusiones y huecos.
- **H04-15** El área restringida se calculará únicamente sobre el apoyo geométrico existente.
- **H04-16** La clasificación de huecos y exclusiones conservará las reglas de bordes aprobadas.
- **H04-17** Las restricciones actuales de validez individual de los contornos permanecerán vigentes.
- **H04-18** No se ampliarán automáticamente las reglas de autoría de huecos superpuestos ni de regiones exteriores a la superficie.
- **H04-19** Las modificaciones confirmadas invalidarán los resultados derivados correspondientes.
- **H04-20** Se conservará la información sobre las exclusiones responsables de cada restricción.
- **H04-21** Las herramientas visuales permitirán distinguir y seleccionar exclusiones coincidentes.
- **H04-22** Las modificaciones estarán integradas con deshacer, rehacer y persistencia recuperable.
- **H04-23** Las pruebas verificarán superposiciones dobles y múltiples, contactos, anidamientos, coincidencias completas e interacciones con huecos.
- **H04-24** La ampliación del validador deberá preservar la lectura de escenas anteriores y evitar que lectores antiguos puedan escribir configuraciones nuevas de manera insegura.

### A-144 — Investigación geométrica de 7D.3a

**Aprobada por el autor.** CF01 acepta la investigación original, la ampliación y la verificación complementaria. Los resultados desfavorables demostrados satisfacen objetivos de investigación aunque ningún método acredite todo el contrato. CF02 conserva abierta la incidencia P-174. CF03 incorpora G01–G05 a los seis documentos oficiales. CF04 **cierra formalmente 7D.3a** por consolidación documental. Al cierre de 7D.3a quedó pendiente la autorización de 7D.3b, otorgada después en A-145.

#### Decisiones complementarias

- **G01**. Conservar las 217 reglas de [A-143](#a-143--cuadrícula-táctica-multinivel), incluidas H01–H04. Las limitaciones de representación o biblioteca no cambian H03 ni los bordes de 7D-04.
- **G02**. Distinguir por propiedad «cumple», «no cumple» e «indeterminado». Conservar evidencia parcial verificable, indicar causa conocida o indeterminada, alcance y consecuencias, y bloquear operaciones dependientes de lo no comprobado. Distinguir incertidumbre numérica de entrada inválida, operación no soportada, cancelación y error interno. Aplicar A-77–A-84. Las sondas de políticas no demuestran detección automática general ni definen estados productivos.
- **G03**. Evaluar [precisión de extremo a extremo](ARCHITECTURE.md#contratos-del-cálculo-geométrico-tras-7d3a), desde la geometría almacenada hasta las clasificaciones. Separar tolerancias por finalidad sin epsilon global que altere reglas. Quedan abiertas la representación y la composición de transformaciones.
- **G04**. Mantener neutral el modelo. Clipper2 y Boost.Geometry siguen como candidatos principales. Conservar GEOS, CGAL EPICK/EPECK y algoritmos propios como alternativas, y el oráculo racional como referencia independiente. No se selecciona backend ni se incorporan dependencias.
- **G05**. Alcance experimental autorizado y satisfecho. Se investigaron reconstrucción de componentes, unión de fragmentos, eliminación de costuras artificiales, precisión heredada, clasificación próxima a límites numéricos y separación de superficies independientes. No se exige repetir indefinidamente el estudio.

#### Investigación original

El [informe](../INFORME_ETAPA7D3A.md), la [matriz](../MATRIZ_ALGORITMOS_7D3A.md) y los [1.416 registros](../RESULTADOS_GEOMETRIA_7D3A.csv) abarcan 151 casos geométricos, controles y sondas. La referencia racional independiente contrasta la geometría recibida. La cobertura de cada método limita la interpretación de sus aciertos.

| Método | Propiedades observadas y límites |
|---|---|
| A, rectángulo y recorte convexo | 137 casos dentro del dominio y 14 fuera. No resuelve huecos, unión de exclusiones, componentes ni borde central. |
| B/B2, triangulación por orejas y recorte | Solo área en dos órdenes. En `03angle`, 0,9999999999999998 frente a 1 cambió la decisión de cobertura completa. |
| Clipper2 C6/C9 | Booleanas con huecos y exclusiones. Cuatro indeterminaciones por escala por variante. En el caso 15, el contacto puntual dio un componente en vez de dos pese al área correcta. |
| CGAL EPICK/EPECK | El conteo directo también falló en 15. EPECK mostró una diferencia de área de aproximadamente 1,11 × 10⁻¹⁶ al convertir a `double`. |
| Boost.Geometry y GEOS | Las booleanas resolvieron ese contacto. Cada uno mostró una diferencia de área de esa magnitud sin cambio de política. |

El caso 17 tenía un solo anillo con vértices colineales. El 18 sumaba áreas de un cuadrado triangulado. Ninguno demostraba la reconstrucción desde fragmentos independientes. Las 53 sondas numéricas registraron 28 igualdades y 25 diferencias de representación.

#### Ampliación y precisión heredada

La [ampliación](../INFORME_AMPLIACION_7D3A.md) y su [matriz](../MATRIZ_AMPLIACION_7D3A.md) documentan 50 fixtures. El [oráculo de barrido racional](../RESULTADOS_AMPLIACION_7D3A.csv) coincidió con las 56/56 expectativas analíticas por superficie. Ocho sondas adicionales separaron estados y propiedades, por ejemplo cobertura comprobable con componentes indeterminados. Los [336 registros de backends](../RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv) dan estas coincidencias estrictas.

| Variante | Directo | Adaptado |
|---|---:|---:|
| Clipper2, escala 10⁶ | 35/56 | 36/56 |
| Clipper2, escala 10⁹ | 35/56 | 36/56 |
| Boost.Geometry | 55/56 | 55/56 |

En A20 la reconstrucción racional de la salida de Clipper2 corrigió el conteo de dos a uno. En A09 ambos perdieron el corredor de una ULP. En A12 Clipper2 fusionó regiones separadas por una distancia positiva diminuta. La adaptación de contornos no puede recuperar información perdida por cuantización. Boost logró la mayor coincidencia en esta batería. No hay garantía universal.

A14–A17 contrastaron triangulaciones, orden y orientación. Los bordes compartidos y las costuras internas de una unión continua no crean islas. El contacto puntual no basta para unir áreas. Se contrastaron corredores positivos, cobertura, unión de restricciones y clasificación sobre fuente y entrada representada cerca de bordes exteriores, huecos y exclusiones. Los apoyos de identidad distinta se evaluaron por separado. Los ensayos multinivel sintéticos no prueban integración 3D real ni amplían la autoría de 7C.

En [nueve escenarios](../experiments/7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv) se compararon alternativas de transformación. La [sonda de Scene.cpp](SCENE_MODEL.md#precisión-e-incertidumbre-en-7d3a) confirmó 100.000.000 m frente a 100.000.000,25 m esperados. Convertir la matriz final a mayor precisión llega tarde. La composición en `double` y el origen regional conservaron el desplazamiento ensayado. Ninguna alternativa queda aprobada.

#### Rendimiento y memoria

Banco aislado en Windows 10 19045, AMD64 con 12 procesadores lógicos, C++17, GCC MinGW-w64 15.1.0, CMake 3.30.5, Ninja, Release `-O3 -DNDEBUG -ffp-contract=off`. Medianas de tres repeticiones. Se usaron `steady_clock` para fases nativas y `perf_counter_ns` para proceso y adaptación Python en la ampliación.

- [Benchmark original](../BENCHMARK_GEOMETRIA_7D3A.csv). 361 registros, 360 ejecuciones completas y una cancelación controlada. Para 100.000 candidatas simples, A y B tardaron 28,156 y 241,444 ms frente a 447,791 de Clipper2 preparado, 623,778 de Boost, 2.244,798 de GEOS y 3.589,945/4.941,991 de EPICK/EPECK. Las capacidades difieren. Con 10.000 candidatas y 20 exclusiones, preparar la unión por superficie redujo el tiempo de Clipper2 de 240,602 a 91,701 ms frente a repetirla por casilla.
- [Benchmark ampliado](../BENCHMARK_AMPLIACION_7D3A.csv). 153 registros, 90 directos y 63 del adaptador. Sin caché productiva, con preparación por registro, lanzamiento y entrada textual, 100.000 simples tomaron 8.532,64/8.513,86 ms con Clipper2 y 12.055,14 ms con Boost. No se midió clasificación central directa en C++. Sobre 10.000 salidas simples guardadas, solo reconstruir componentes en Python costó 4.034,16/4.065,54 y 1.510,86 ms respectivamente, sin booleanas ni lectura JSON. No sumar ni comparar directamente lotes de distinta metodología.
- El pico del conjunto residente del proceso original en 100.000 simples osciló entre 7,23 y 8,13 MiB. En la ampliación las medianas de pico fueron de 3.825.664 a 4.034.560 bytes. Incluyen el proceso completo. La capacidad de vectores y las asignaciones parciales de `tracemalloc` no aíslan el costo total por operador. Sin verificación con otro compilador ni mediciones en Dreamcast. No fijar presupuestos ni extrapolar tiempos de Windows.

#### Condiciones experimentales de las dependencias

Según los inventarios y los apartados 8 y 21 de los informes original y ampliado, Clipper2 3.0.0 y Boost.Geometry 1.93.0 usan Boost Software License 1.0. Clipper2 se ensayó sin transitivas externas y Boost mediante cabeceras. GEOS 3.15.1 se compiló estáticamente bajo LGPL-2.1-or-later. En CGAL 6.2.1 el kernel 2D/3D indica LGPL-3.0-or-later y `Polygon_set_2` GPL-3.0-or-later u opción comercial. EPECK usó Boost.Multiprecision en lugar de GMP/MPFR. La ampliación no volvió a medir GEOS ni CGAL. El uso experimental no decide integración ni redistribución (P-173).

#### Regresiones y cierre

El [informe complementario](../INFORME_REGRESION_7D3A.md) y los [registros conservados](../experiments/7D3a_geometry/regression_diagnostics/) sustentan CF02.

| Verificación | Resultado |
|---|---|
| Investigación original | 17/17 en 277,63 s |
| Ampliación | 16/17 en 870,89 s |
| `import_model` durante la ampliación | Timeout de 45,07 s |
| Repetición individual | Timeout de 45,11 s |
| Reproducción complementaria | Timeout de 45,06 s |
| Ejecución directa diagnóstica | Finalizó en 18,21 s, sin valor de aprobación CTest |
| CTest focal | Aprobada en 14,75 s |
| Release final anterior al cierre | 17/17 en 253,29 s |
| `import_model` en esa corrida | Aprobada en 6,05 s |

**Incidencia intermitente de causa indeterminada.** La reproducción alcanzó la interfaz gráfica tras los casos negativos del lector glTF. No hay evidencia suficiente para atribuirla exclusivamente al entorno o al producto. No se demostró regresión persistente ni se descartó un defecto intermitente. Se conservaron los registros anteriores y nuevos, sin cambios de fuentes, pruebas, timeout ni corrección productiva. El autor aceptó P-174 como pendiente no bloqueante. La consolidación documental no repitió las suites ni los benchmarks.

### A-145 — Fundamentos neutrales de 7D.3b

**Diseño y fundamentos aceptados por el autor. 7D.3b formalmente cerrada.** El autor aprobó sin modificaciones las 108 decisiones, la auditoría de consistencia, R01–R06 y la delimitación del incremento. Esta síntesis operativa refleja la instrucción aprobada. No se localizaron las redacciones individuales originales en el repositorio. Los rangos registran la aprobación por bloque y no certifican equivalencia literal por inciso.

| Bloque aprobado | Cantidad | Alcance y evidencia en memoria |
|---|---:|---|
| B01.01–B01.05 | 5 | Separar general opcional, declaración y resolución efectiva según H01. Proyecto nuevo con lado 1 m, X/Z cero, giro 0° y mínimo 75 %. Escena nueva heredada. Copia completa al personalizar, sin herencia por campo ni escritura. |
| B02.01–B02.07 | 7 | Proyección X/Z, piso matemático, índices de 64 bits con signo y centro nominal. Comprobar rango y representabilidad en double. Cardinales exactos sin ajuste por proximidad. |
| B03.01–B03.08 | 8 | Clave por proyecto, escena, superficie, índices y valores canónicos con versión semántica. Referencias por valor independientes de existencia, continuidad, compatibilidad y vigencia. |
| B04.01–B04.09 | 9 | Instantánea inmutable con definición, geometría mundial diferenciada, plano, huecos, asociaciones de exclusiones, dependencias, procedencia y revisiones. Admitir pérdida de precisión anterior. |
| B05.01–B05.10 | 10 | Resultados por escena, superficie y candidata. Centro único, alturas, áreas, componentes, clasificaciones y responsables separados. Cobertura sobre área nominal y restricción sobre apoyo positivo. Ausencia de registro no demuestra inexistencia. |
| B06.01–B06.11 | 11 | A-84, ejecución, completitud, vigencia, compatibilidad y evidencia por propiedad separadas. Diagnósticos causales. Conservar evidencia parcial y bloquear usos sin comprobación. |
| B07.01–B07.13 | 13 | Contratos de nueve operaciones, capacidades, solicitud, proveedor, diagnósticos, cancelación y métricas opcionales. Coordinación mínima con doble de prueba. Sin proveedor geométrico real. |
| B08.01–B08.14 | 14 | Distinguir revisiones de autoría, entrada y publicación de la ejecución. Comprobar impacto de cambios confirmados y coherencia de una vista. Sin planificador, caché ni publicación efectiva. |
| B09.01–B09.14 | 14 | Contrato de lectura multinivel por clave, índices, columna, punto, altura o región con filtros, empates, límites y continuación sobre la misma vista. Sin servicio de consultas. |
| B10.01–B10.17 | 17 | Pruebas analíticas y sintéticas, regresión, mediciones de estructuras y documentación de límites. |
| Total | 108 | [Trazabilidad por bloques](../MATRIZ_TRAZABILIDAD_7D3B.md). |

#### Precisiones y frontera

- **R01**. La altura del plano no acredita apoyo. La posición apoyada exige clasificación favorable y el único centro nominal.
- **R02**. Una cobertura conocida no determina las demás propiedades. Se conserva la evidencia parcial.
- **R03**. Una clave coincidente no prueba continuidad. H02 sigue rigiendo la recuperación.
- **R04**. La regeneración completa será la referencia. Toda optimización localizada requerirá equivalencia demostrada.
- **R05**. Resultados parciales, cancelados, provisionales, tardíos u obsoletos no se publican como plenamente válidos.
- **R06**. Los contratos de etapas siguientes no autorizan su implementación.

Se mantienen la persistencia recuperable de A-138, la separación funcional de A-139, las identidades y marcos de A-140 y A-141 y las versiones de A-142. A-143 y H01–H04 conservan sus 217 reglas. De A-144 siguen vigentes G01–G04 y el alcance experimental ya satisfecho de G05. Las comparaciones exactas de casos sintéticos no fijan tolerancias geométricas.

Las [pruebas](../PRUEBAS_7D3B.md) cubren las bases y los controles de contrato. Siguen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Permanecen diferidos el backend, la generación, las consultas funcionales, la continuidad verificable, el historial integrado, la persistencia y la interfaz según la [hoja de ruta](ROADMAP.md#7d3--modelo-neutral-y-generación).

#### Revisión correctiva de 7D.3b

La [revisión](../INFORME_REVISION_CORRECTIVA_7D3B.md) precisa los controles de A-145 dentro del alcance aprobado. Los identificadores H01–H07 de la revisión nombran sondas locales independientes de las resoluciones normativas H01–H04 de A-143.

- B02–B03. Cuando se detecta pérdida decisiva al proyectar en un límite o trasladar el centro, el cálculo no entrega coordenadas. Una normalización angular negativa que no conserva el resto original deja la configuración no evaluable. La identidad mantiene igualdad exacta.
- B05–B06. Distinguir contradicción, comprobación incompleta y causa numérica localizada. Sin evaluar, indeterminado, no evaluable y no aplicable se representan por separado de un valor conocido. La ejecución puede estar en curso.
- B07. Comprobar la respuesta incluso si se recibió cancelación durante la llamada. Un tipo incompatible no acredita evidencia parcial. Se conservan ambos diagnósticos.
- B08. La coherencia de la vista no certifica el alcance de la evaluación. La publicación productiva permanece bloqueada sin esa evidencia.
- B09. El contrato representa selección vertical superior, inferior y más próxima, empates, incertidumbre y contactos regionales sin área. No se implementan consultas funcionales.
- B10. Se conserva la pareja de suites original y se suma [grid_review](../tests/GridReviewTest.cpp). Los resultados previos y posteriores constan en [Pruebas](../PRUEBAS_7D3B.md). El autor aceptó la revisión correctiva. Los pendientes técnicos siguen abiertos.

#### Cierre formal de 7D.3b

El autor aprobó expresamente las cuatro resoluciones sin modificaciones.

- **CB01**. Se aceptan la [implementación original](../INFORME_ETAPA7D3B.md) y la [revisión correctiva](../INFORME_REVISION_CORRECTIVA_7D3B.md), incluidas sus siete sondas locales H01–H07.
- **CB02**. Se aceptan provisionalmente los controles numéricos conservadores para los fundamentos. P-162 y P-164 deben tratar los rechazos excesivos antes de habilitar la generación geométrica productiva de 7D.3c.
- **CB03**. Se consolida A-145 y **queda formalmente cerrada 7D.3b**. La aceptación abarca los fundamentos en memoria y las comprobaciones aisladas. Los contratos de generación, publicación y consultas no acreditan servicios funcionales completos.
- **CB04**. Permanecen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. 7D.3c no se inició y requiere definición, revisión y autorización independientes. El cierre tampoco autoriza 7D.3d–7D.3f.

**Antecedentes de Codex en Windows Release.** Se conservan los resultados ya obtenidos, sin ejecutar pruebas ni mediciones durante el cierre.

| Verificación | Resultado | Tiempo |
|---|---|---:|
| [Neutral antes de corregir](../resultados_revision_7D3B/antes_ctest.log) | 2/3, las siete sondas fallaron | 0,06 s |
| [Neutral corregida](../resultados_revision_7D3B/neutral_ctest.log) | 3/3 | 0,06 s |
| [Corregida con editor](../resultados_revision_7D3B/editor_ctest.log) | 3/3 | 0,14 s |
| [Regresiones existentes](../resultados_revision_7D3B/regresiones.log) | 17/17 | 152,81 s |
| import_model, dentro de esa corrida | Aprobada | 1,93 s |

P-174 sigue abierto con timeout oficial de 45 s. Una corrida favorable no descarta la incidencia intermitente. Los 496 bytes por candidato corresponden a la medición histórica del vector del modelo original. No se volvió a medir el tamaño tras la corrección.

**Revisión independiente de ChatGPT comunicada por el autor.** En Linux, con GCC 14.2, C++17 y optimización Release, ChatGPT reconstruyó y verificó los 18 archivos del parche correctivo. Reprodujo los siete fallos iniciales y confirmó que las siete sondas corregidas, las tres suites neutrales y las 25 comprobaciones de GridReviewTest.cpp pasaron. Verificó la preservación de las dos pruebas originales y de A-143 y A-144 íntegras. Esta revisión no incluyó las regresiones de Windows ni el cotejo completo de las 40 entradas del manifiesto correctivo.

**Limitación de CB02.** ChatGPT evaluó 20 centros por origen X con lado 1 m, rotación 0° e índices horizontales de −10 a 9 inclusive.

| Origen X | Centros aceptados |
|---|---:|
| 0 m | 20/20 |
| 0,1 m | 0/20 |
| 0,25 m | 20/20 |
| 0,5 m | 20/20 |
| 1,1 m | 8/20 |
| 10,1 m | 16/20 |

Los ángulos −0,1° y −10,1° también resultaron no evaluables por los controles de representabilidad al normalizar. Los controles evitan determinados errores, pero pueden rechazar configuraciones habituales. Esto no impide aceptar los fundamentos.

Una configuración matemáticamente inválida incumple el dominio, por ejemplo un lado no positivo. Una configuración válida puede quedar sin evaluación si los controles actuales no permiten calcularla. La incertidumbre numérica deja una propiedad sin determinar. La pérdida de precisión indica que la representación descartó información. Un resultado matemáticamente incorrecto contradice el valor esperado demostrado. Un rechazo conservador por sí solo no demuestra invalidez ni un resultado erróneo.

Quedan sin elegir las tolerancias, las representaciones angular y numérica definitivas, el uso de coordenadas locales o regionales y el backend geométrico. Véanse el [informe de cierre](../INFORME_CIERRE_7D3B.md) y la [matriz de cierre](../MATRIZ_TRAZABILIDAD_CIERRE_7D3B.md).

### A-146 — Diseño de la generación geométrica de la cuadrícula táctica multinivel (7D.3c)

**Diseño aprobado. Implementación y verificación integral pendientes.** El estado de CB04 corresponde al cierre de 7D.3b. Posteriormente el autor ratificó C01–C05, mantuvo la aprobación de C06 y aprobó AC01–AC07, las cinco puertas y la propuesta de la sección 6 de la auditoría. El autor aceptó la entrega de I y su auditoría independiente. [Registro de autorizaciones](AUTHORISATIONS.md). La aprobación posterior prevalece sobre los estados históricos de las referencias conservadas.

> El autor aprobó C01–C06 (84 decisiones). Ante la pérdida de la redacción histórica completa de C01–C05, ratificó expresamente las nuevas redacciones de sus 67 incisos recogidas en DECISIONES_7D3C_PROPUESTA_RATIFICACION.md, conservando las 17 decisiones textuales de C06 y su aprobación previa. La reconstrucción ratificada constituye la referencia de diseño vigente; no acredita transcripción literal histórica. La matriz normativa establece la relación con A-143, A-144 y A-145, sin sustituirlas ni cerrar pendientes. La generación se limita a preparación y precisión de geometría, enumeración y apoyo horizontal por superficie, tres políticas de cobertura, centro nominal, altura y componentes de área. Se preservan las fronteras y la continuidad 2D, la incertidumbre por propiedad, los diagnósticos y la independencia de Qt/OpenGL y del backend. Las exclusiones no sustraen apoyo; su evaluación funcional, consultas, publicación, persistencia y UI se reservan a sus etapas respectivas. Boost.Geometry 1.93.0 es candidato provisional Windows, condicionado a evaluación y autorización expresas. Se conserva la ejecución controlada I–V y la revisión individual de sus entregas. La aprobación de A-146 es exclusivamente documental y no constituye permiso de ejecución, contratación de dependencias, commit, push ni cierre formal de 7D.3c.

#### Referencias normativas integrantes de A-146

Se incorporan por referencia íntegra, en su orden original, los [84 incisos C01–C06](7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md) y la [auditoría normativa con la matriz AN04](7D3c/AUDITORIA_NORMATIVA_7D3C.md). Ambos archivos son locales y se conservan sin cambios. Las 108 decisiones B se mantienen por bloques. La [matriz técnica de I](../MATRIZ_TRAZABILIDAD_7D3C_I.md) contrasta el código actual sin certificar implementación del diseño.

#### Precisiones aprobadas AC01–AC07

- **AC01 — Representabilidad frente a precisión (C01.04, C01.06).** B02/B03 y la revisión correctiva de A-145 fijan controles conservadores, no la representación definitiva (CB02). La nueva evaluación puede devolver una posición compuesta o regional fiable, sin que una coordenada mundial aproximada se interprete como exacta. Para ángulos, preservar equivalencia matemática módulo 360° y diferencias autoritativas. Demostrar compatibilidad con igualdad, orden y claves existentes; si una representación exige migrar identidades, cambiar versión semántica o formato persistente, detenerse y presentar una decisión separada. Las siete sondas deben conservar su objetivo semántico; cualquier cambio de expectativa requiere autorización expresa (C06.04). No concluir que una limitación resuelta justifica cerrar P-162 o P-164 en su conjunto.
- **AC02 — Autoridad geométrica (C02.01).** Las superficies confirmadas que proceden de una cara o caja siguen siendo fuente válida de apoyo según su definición autoritativa. La exclusión de mallas visuales no elimina esa autoría ni permite reinterpretar el recurso visual como apoyo automáticamente.
- **AC03 — Candidato y puerta de autorización (C03.02, C03.12).** Boost.Geometry 1.93.0 es el candidato provisional de Windows, no dependencia autorizada para producción. II y III deben demostrar precisión suficiente y calificación por operación, registrar casos incorrectos y causas de indeterminación, condiciones de licencia/distribución, versión y huella. Verificar H03 y los aspectos aplicables de H04 (exclusiones no reducen apoyo), sin adelantar unión ni restricciones de d. La evidencia A09 impide aceptar automáticamente una pérdida de corredor. Si una operación necesaria permanece incorrecta o no soportada sin alternativa verificada, no habilitarla. Un resultado indeterminado justificado no se contabiliza como correcto. El autor decide la incorporación y alcance antes de IV.
- **AC04 — Cobertura completa (C04.07).** La precisión explícita de C04.07 y C06.06 no contradice la cobertura por área de 7D-03.02: la política completa tiene una condición de pertenencia de fronteras adicional conforme a 7D-04.01. Conservar por separado evidencia de pertenencia y porcentaje. Demostrar el caso de frontera de hueco tocando Q con área no reducida. Si el contrato actual de 7D.3b no expresa toda la evidencia requerida, ampliarlo de manera neutral sin suponer que el área basta ni alterar expectativas sin autorización.
- **AC05 — Pertenencia central múltiple (C05.11).** Un centro soportado puede pertenecer a las fronteras de varios componentes. No convertir esa ambigüedad en falta de apoyo ni duplicar casillas; conservar evidencia de la clasificación central y declarar componente central/área central no inequívocos. Si el modelo actual confunde ambigüedad con error numérico o con evidencia incompleta, proponer su representación neutral antes de habilitar la propiedad.
- **AC06 — Memoria y comparación (C06.15).** Registrar memoria permanente y picos temporales por separado conforme a 7D-12.11. Documentar hardware, compilación, geometría, metodología y límites. Los 496 bytes por candidato de 7D.3b son históricos, no un presupuesto ni la medida del modelo corregido. Medir operaciones presentes sin declarar cumplidas las mediciones de consultas, regeneración funcional y visualización de etapas posteriores. Las cargas de 100, 1.000, 10.000 y 100.000 son objetivos de ensayo, no máximos funcionales.
- **AC07 — Revisión y cierre (C06.17).** Realizar la comprobación manual pertinente a cada incremento en su dominio, sin anticipar el editor visual o el portable táctico integral. La verificación manual y demás requisitos de A-143 permanecen vigentes para 7D.4/7D.5. Ninguna ejecución exitosa equivale a cierre formal. Mantener el timeout oficial de 45 s y P-174 abierto.

Además, aplicar los diagnósticos A-77–A-84 (G02) a todas las operaciones: conservar causa, alcance, consecuencia y evidencia original/derivada cuando corresponda. La clasificación de un resultado como inválido, indeterminado, no soportado, no evaluado, cancelado o error interno no puede derivarse únicamente de una excepción o de ausencia de registro.

#### Puertas aprobadas y condiciones de avance

| Incremento | Alcance permitido tras autorización | Evidencia mínima y condición de avance |
|---|---|---|
| 7D.3c-I | Consolidar documentación de diseño ratificada; auditar código y contratos neutrales actuales; reproducir CB02, siete sondas H01–H07 y escenario de precisión heredada, y establecer estado Git e inventario. | Informe inicial, inventario/hash, matriz y resultados basales con instrucciones de reproducción. Identificar cambios requeridos y cualquier discrepancia sin arreglar código productivo. Autor revisa antes de II. |
| 7D.3c-II | C01–C02: precisión numérica y preparación de geometría, manteniendo neutralidad. | Comparación con baseline, casos ordinarios de CB02 resueltos, sondas anteriores y escenarios jerárquicos, controles locales y estados; nuevas pruebas y regresiones del alcance; documentar decisiones no resueltas. Autor revisa antes de III. |
| 7D.3c-III | C03 y pruebas relevantes de C04–C06, adaptadores y banco experimental aislados. | Calificación verificable por operación, referencias independientes, caso A09 y restantes casos pertinentes, condiciones de licencia y versiones/huellas, rendimiento y límites. No integrar dependencia productiva. Presentar recomendación incluida alternativa o bloqueo; autorización expresa del autor antes de IV. |
| 7D.3c-IV | C04–C05: generación de apoyo, centro, altura y componentes mediante tecnología expresamente autorizada; resultados en memoria. | Pruebas de cobertura y fronteras, componentes, áreas, altura, estados y alcance; cancelación y límites; no habilitar publicación productiva ni consultas; revisión del autor antes de V. |
| 7D.3c-V | C06: comprobación integral del alcance c implementado y documentación de resultados. | Suites neutrales, nuevas pruebas y 17 regresiones Release (timeout 45 s); independencia Qt/OpenGL, medidas por fase, memoria permanente/picos y cancelación, reproducción, trazabilidad e integridad. Entrega para revisión, cierre únicamente por aprobación expresa posterior. |

No invadir 7D.3d, 7D.3e, 7D.3f, 7D.4 ni 7D.5. La capacidad de demostrar alcance completo de una generación en memoria no autoriza publicación productiva: la vigencia y publicación efectivas son de 7D.3e. No introducir persistencia ni reescribir Transform global, no seleccionar formato binario Dreamcast ni efectuar commits/push.

P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13 permanecen abiertos. Véase el [informe del incremento I](../INFORME_ETAPA7D3C_I.md).

### A-147 — Ampliación del sistema de cámaras

El [documento original del autor](../DECISIONES_SISTEMA_CAMARAS.md) se incorpora por referencia íntegra. Sus formulaciones, contextos, refinamientos y [aprobaciones](../DECISIONES_SISTEMA_CAMARAS.md#4-registro-de-aprobación) rigen el diseño. Los identificadores locales C01–C21 de cámaras son independientes de C01–C06 de A-146. C01 se aprobó como **alternativa D**, sin subnumeración. Las otras veinte decisiones conservan sus 346 reglas sin modificaciones. Orden de aprobación del autor — C01, C21, C02–C20 y luego los ocho incrementos.

| Decisión original | Tema | Identificadores aprobados |
|---|---|---|
| [C01](../DECISIONES_SISTEMA_CAMARAS.md#c01--cámaras-como-entidades-del-escenario) | Cámaras como entidades del escenario | Alternativa D |
| [C02](../DECISIONES_SISTEMA_CAMARAS.md#c02--zonas-de-activación-de-cámaras) | Zonas de activación de cámaras | C02.01–C02.12 |
| [C03](../DECISIONES_SISTEMA_CAMARAS.md#c03--tipos-de-proyección-de-cámara) | Tipos de proyección de cámara | C03.01–C03.10 |
| [C04](../DECISIONES_SISTEMA_CAMARAS.md#c04--colisiones-de-cámara) | Colisiones de cámara | C04.01–C04.14 |
| [C05](../DECISIONES_SISTEMA_CAMARAS.md#c05--gestión-de-oclusiones) | Gestión de oclusiones | C05.01–C05.15 |
| [C06](../DECISIONES_SISTEMA_CAMARAS.md#c06--límites-espaciales-de-cámara) | Límites espaciales de cámara | C06.01–C06.14 |
| [C07](../DECISIONES_SISTEMA_CAMARAS.md#c07--cámaras-sobre-recorridos) | Cámaras sobre recorridos | C07.01–C07.15 |
| [C08](../DECISIONES_SISTEMA_CAMARAS.md#c08--cámaras-contextuales) | Cámaras contextuales | C08.01–C08.16 |
| [C09](../DECISIONES_SISTEMA_CAMARAS.md#c09--prioridades-y-resolución-de-conflictos-entre-cámaras) | Prioridades y resolución de conflictos entre cámaras | C09.01–C09.17 |
| [C10](../DECISIONES_SISTEMA_CAMARAS.md#c10--transiciones-entre-cámaras) | Transiciones entre cámaras | C10.01–C10.18 |
| [C11](../DECISIONES_SISTEMA_CAMARAS.md#c11--suavizado-y-comportamiento-del-seguimiento) | Suavizado y comportamiento del seguimiento | C11.01–C11.17 |
| [C12](../DECISIONES_SISTEMA_CAMARAS.md#c12--zonas-muertas-de-seguimiento) | Zonas muertas de seguimiento | C12.01–C12.17 |
| [C13](../DECISIONES_SISTEMA_CAMARAS.md#c13--enfoque-simultáneo-sobre-múltiples-objetivos) | Enfoque simultáneo sobre múltiples objetivos | C13.01–C13.18 |
| [C14](../DECISIONES_SISTEMA_CAMARAS.md#c14--sacudidas-y-efectos-de-cámara) | Sacudidas y efectos de cámara | C14.01–C14.19 |
| [C15](../DECISIONES_SISTEMA_CAMARAS.md#c15--permisos-de-control-de-cámara-por-parte-del-jugador) | Permisos de control de cámara por parte del jugador | C15.01–C15.19 |
| [C16](../DECISIONES_SISTEMA_CAMARAS.md#c16--plantillas-reutilizables-de-cámaras) | Plantillas reutilizables de cámaras | C16.01–C16.21 |
| [C17](../DECISIONES_SISTEMA_CAMARAS.md#c17--persistencia-del-sistema-de-cámaras) | Persistencia del sistema de cámaras | C17.01–C17.21 |
| [C18](../DECISIONES_SISTEMA_CAMARAS.md#c18--edición-visual-y-previsualización-de-cámaras) | Edición visual y previsualización de cámaras | C18.01–C18.24 |
| [C19](../DECISIONES_SISTEMA_CAMARAS.md#c19--relación-de-aspecto-resolución-y-encuadre-multiplataforma) | Relación de aspecto, resolución y encuadre multiplataforma | C19.01–C19.25 |
| [C20](../DECISIONES_SISTEMA_CAMARAS.md#c20--desaparición-pérdida-y-recuperación-de-objetivos) | Desaparición, pérdida y recuperación de objetivos | C20.01–C20.24 |
| [C21](../DECISIONES_SISTEMA_CAMARAS.md#c21--controles-de-cámara-configurables) | Controles de cámara configurables | C21.01–C21.10 |

La aprobación funcional complementa D-24–D-26 e IN-09 y conserva P-103 y P-137. Siguen pendientes los detalles técnicos de prioridades, entrada, serialización, recuperación y verificación por plataforma. No se seleccionan algoritmos, dependencias, formatos binarios ni optimizaciones. Los ejemplos no fijan valores universales.

El [alcance de CAM-1](../DECISIONES_SISTEMA_CAMARAS.md#31-alcance-inmediato-de-cam-1-según-la-instrucción-ya-aprobada) delimita esta entrega. La aprobación del diseño no implica ejecución de los ocho incrementos, publicación ni compatibilidad demostrada con Dreamcast.

SHA-256 del original — `d56f4f417a3d37059031abe06f362b4ca6577ad3677a9147c488abdb6ae77b48`.

## Aspectos pendientes

Las cuestiones de la columna «Qué falta definir» permanecen abiertas. Cuando una decisión posterior precisa parte de un pendiente, se conserva su número y se indica el trabajo restante.

| ID | Tema pendiente | Qué falta definir |
|---|---|---|
| P-01 | Reglas operativas del catálogo y referencias. | Precisar el esquema JSON modular, la verificación de consistencia y las operaciones para mover o renombrar recursos. Distinguir datos permanentes de índices reconstruibles (PE-02 y PE-03). |
| P-02 | Procedimiento de remapeo contextual al copiar, importar e integrar. | A-60–A-63 fijan correspondencias tipadas/contextuales, referencias afectadas y diagnóstico sin resolución automática ante ambigüedad. Siguen pendientes el procedimiento operativo, alcance transaccional y experiencia de resolución explícita. |
| P-03 | Representación matemática definitiva de Transform y matrices. | Definir espacios, convenciones, pivotes, escalas y orden de composición. A-41 fija la fuente jerárquica, no estas convenciones. |
| P-04 | Reglas completas de reparentado. | Definir preservación de transformaciones y manejo de cambios de padre. |
| P-05 | Esquemas de autoría y migraciones. | Definir esquemas por tipo, compatibilidad, evolución, respaldos y pruebas de migración bajo PE-01, PE-02 y PE-08. |
| P-06 | Ubicación física de los metadatos. | Precisar documentos, asociación, ámbitos locales y seguimiento de cambios respetando las cuatro categorías de PE-07. |
| P-07 | Catálogo inicial y dependencias de componentes. | Definir alcance y restricciones de primera versión. |
| P-08 | Composición y renderizado 2D/3D en PVR. | Investigar y definir comportamiento del destino. |
| P-09 | Formato de intercambio e importación desde Blender/glTF/GLB. | Validar cobertura del pipeline, jerarquías, identidad/correspondencias, bindings, targets y conversiones; A-41–A-55 fijan contratos semánticos sin afirmar soporte de herramientas. |
| P-10 | Compatibilidad real de DMS con esqueletos y animaciones. | Requiere evidencia técnica y pruebas en destino. |
| P-11 | Skinning en tiempo real frente a animación precalculada. | Evaluar capacidades y presupuesto Dreamcast; no fijar estrategia sin fixtures y mediciones. |
| P-12 | Capacidades exactas de OpenGL y KGL/PVR. | Inventariar capacidades por plataforma. |
| P-13 | Formato binario de exportación Dreamcast. | Definir junto con runtime y requisitos de destino. |
| P-14 | Sistema de física y resolución de colisiones. | Definir comportamiento y alcance. |
| P-15 | Cobertura y reconciliación de identidad en importación. | El contrato lógico y la necesidad de correspondencias están aprobados. Ampliar pruebas con operaciones estructurales, terceros y versiones adicionales; definir cómo validar y reconciliar sin automatismos no aprobados. |
| P-16 | Almacenamiento físico del catálogo. | Concretar distribución, nombres, extensiones y costos del JSON modular. Evaluar si conviene un índice regenerable como SQLite u otra alternativa explícita (PE-02). |
| P-17 | Esquema físico de correspondencias/auxiliares y manifiesto de recursos compuestos. | Persistir correspondencias y evidencia es requisito conceptual; definir su estructura solo tras validar necesidades. El manifiesto determinista es opcional y su formato sigue abierto. |
| P-18 | Política de integridad. | Determinar frecuencia/costo de verificación de SHA-256 y rendimiento en catálogos grandes. |
| P-19 | Concurrencia y colaboración Git. | Precisar detección y tratamiento de conflictos de edición y de control de versiones con independencia de Git para la recuperación (PE-09 y PE-10). |
| P-20 | Pipeline completo de exportación Dreamcast. | Determinar importadores, conversiones, manifiesto final y validación contra runtime; DMS no se presume suficiente. |
| P-21 | Evaluación matemática de transformaciones y skinning. | Validar espacios, convenciones y fórmulas candidatas con fixtures. La fórmula `D_j(t) = inverse(G_m(t)) * G_j(t) * IBM_j` es una hipótesis de investigación, no un contrato aprobado. |
| P-22 | Cobertura de curvas y modos de interpolación en importadores/exportadores. | Verificar preservación de tiempos, valores y tangentes para `STEP`, `LINEAR` y `CUBICSPLINE`, y que toda conversión se informe. |
| P-23 | Capacidad y costo Dreamcast de deformación. | Medir joints, influencias, vértices, memoria, normales/tangentes y rendimiento SH-4; no hay límites aprobados. |
| P-24 | Representación física de instancias de jerarquía importada y posible selección de subárboles. | Definir almacenamiento y validar si se admiten subárboles parciales, sin alterar la identidad independiente establecida por A-51. |
| P-25 | Evaluación matemática de las contribuciones de transformación de entidad y raíz importada. | Definir fórmula, orden, espacios, escalas/rotaciones y casos de reparentado con pruebas; A-52 exige conservar ambas contribuciones sin fijar esas reglas. |
| P-26 | Resolución de targets y compatibilidad entre clips y definiciones distintas. | Validar correspondencias explícitas con procedencia/evidencia y diagnósticos de targets perdidos, duplicados o ambiguos; no inferir por nombre/índice ni fijar algoritmo universal. |
| P-27 | Pipeline de `SkinDefinition`, roles de joint y `SkinBinding`. | Validar correspondencias de roles y datos del binding; definir formatos y algoritmos solo tras pruebas. Las inverse-bind matrices pertenecen al binding concreto. |
| P-28 | Identidad y ámbito de `ImportedHierarchyInstance`. | Determinar si requiere identidad persistente y, solo si corresponde, su ámbito; A-51 establece independencia conceptual, no UUID ni ámbito. |
| P-29 | Identidad de `NodeDefinition`. | PE-06 exige persistencia para los nodos de modelos importados. Precisar su representación, correspondencias y relación con los subrecursos visibles conforme a A-28 y A-37. No extrapolar a otros tipos de nodo. |
| P-30 | Identidad de `SkinDefinition`. | Determinar si tiene identidad persistente y ámbito; la identidad conceptual del rol joint de A-55 no resuelve esta cuestión. |
| P-31 | Identidad de `SkinBinding`. | Determinar si tiene identidad persistente y ámbito; A-43/A-48 definen función y datos, no UUID propio. |
| P-36 | Política operativa para UUID de proyecto. | Definir generación y detección de duplicados, alcance de la comprobación y tratamiento de carpetas duplicadas abiertas simultáneamente; A-64 fija clase/ámbito y prohíbe reasignación automática sin resolver la intención. Integra el ámbito antes registrado en P-35. |
| P-37 | Política operativa para UUID de catálogo. | Definir generación, detección y resolución de conflictos entre autoridades, incluida restauración, clonación y réplicas; A-65 fija identidad/clase y semántica base, pero no estos mecanismos. Integra P-32. |
| P-38 | Persistencia y localización de vínculos proyecto-catálogo. | Especificar persistencia de bindings explícitos múltiples, roles opcionales y localizadores separados de identidad; A-66 aprueba multiplicidad sin catálogo principal obligatorio. Integra P-33 y los aspectos de organización/compartición física de P-34 que siguen abiertos. |
| P-39 | Diagnóstico y recuperación de catálogos ausentes, inaccesibles o con identidad duplicada. | Definir recuperación de localizadores y diagnóstico sin alterar identidad ni resolver por heurísticas; no implica recuperación automática aprobada. |
| P-40 | Actualización frente a fork al reemplazar un catálogo por una versión más reciente. | Definir cómo distinguir continuidad de autoridad y clonación independiente sin inferirla por ubicación, nombre o contenido. |
| P-41 | Transacción e historial de importaciones y actualización de referencias. | Especificar límites transaccionales, historial y recuperación al importar recursos/proyectos y actualizar solo referencias afectadas conforme a A-63/A-68. |
| P-42 | Autoridad de escritura y sincronización. | Concretar la exclusividad por proyecto y catálogo de PE-09 y el tratamiento de copias divergentes. Siguen abiertos la replicación, sincronización distribuida, colaboración en tiempo real y escritura en red. |
| P-43 | Migración de referencias UUID-only al modelo calificado. | Definir migración concreta para referencias actuales que solo contienen UUID de recurso, recuperando contexto de catálogo sin búsquedas implícitas ni reasignación silenciosa, conforme a A-67. |
| P-44 | Granularidad y metodología de validación de integridad. | Precisar validaciones de catálogo, recurso y subestructura, y cómo la integridad global refleja resultados locales; A-74 fija el aislamiento conceptual, no algoritmos ni umbrales. Reutiliza P-18 para política/costo de verificación de hashes. |
| P-45 | Representación de diagnósticos y estados parciales. | Definir esquema de datos, contenido, severidad y presentación del diagnóstico conforme a A-77–A-84, preservando ocurrencias individuales, dimensiones y alcances; no fijar códigos antes de resolver P-49. Con G02, distinguir resultados por propiedad y coordinar la detección automática de incertidumbre con P-164. |
| P-46 | Criterios técnicos de lectura segura para esquemas futuros. | Determinar cuándo pueden interpretarse y preservarse estructuras desconocidas y qué escrituras deben bloquearse conforme a A-75; las migraciones siguen explícitas y nunca automáticas al abrir. |
| P-47 | Matriz de capacidades por operación y alcance. | Detallar el impacto por operación y alcance conforme a A-76/A-78, indicando operaciones afectadas y disponibles; reutiliza P-20 para el pipeline y P-41 para transacciones. |
| P-48 | Reparación explícita y recuperable de datos dañados. | Definir catálogo de correcciones, precondiciones, verificaciones y recuperación para operaciones explícitas conforme a A-80; no implica reparación automática conforme a A-74. |
| P-49 | Taxonomía y estabilidad de códigos de diagnóstico. | Definir clasificación, alcance y política de evolución de códigos, sin fijar todavía códigos concretos. |
| P-50 | Identidad y correlación de ocurrencias de diagnóstico. | Definir identidad temporal, correlación entre ejecuciones y si/cuándo persistir historiales opcionales, sin convertir diagnósticos en recursos del proyecto. |
| P-51 | Relaciones causales, agrupaciones y reevaluación de diagnósticos derivados. | Definir modelo de relaciones múltiples y reglas para reevaluar e invalidar derivados cuando cambian causas, conservando diagnósticos si persisten otras causas. |
| P-52 | Estados de validación y resultados incompletos. | Definir comportamiento y representación de Válido, Inválido, Incompleto, No evaluable y No aplicable, incluida evidencia parcial y causas de lo no comprobado. |
| P-53 | Representación visual y navegación de diagnósticos. | Definir resúmenes, relaciones, filtros y acceso a cada ocurrencia individual en la interfaz. |
| P-54 | Dependencias y agregación de validadores. | Especificar cómo se declaran y presentan dependencias, resultados no disponibles y agregación sin ocultar resultados particulares; A-89 no fija un planificador ni concurrencia. |
| P-55 | Reutilización e invalidación de resultados. | Definir criterios y mecanismo de prueba de validez, alcance de reevaluación y gestión de resultados inciertos conforme a A-90; no usar nombre, ruta o fecha como prueba única. La persistencia temporal o permanente de resultados también sigue abierta. |
| P-56 | Perfiles y trazabilidad de configuración. | Detallar comprobaciones de los perfiles rápida, completa y exportación, personalización y registro de comprobaciones omitidas/no realizadas, garantizando requisitos obligatorios de exportación conforme a A-91. |
| P-57 | Consistencia temporal y frescura de resultados. | Definir cómo identificar el estado inspeccionado, detectar cambios concurrentes y marcar resultados desactualizados conforme a A-92. Permanecen abiertas la estrategia de huellas de archivos grandes, snapshots físicos o revisiones lógicas, coordinación con modificaciones externas, cancelación y conservación de parciales, y mecanismo concreto de consistencia. |
| P-58 | Política de conversiones durante exportación. | Decidir si cada conversión requiere aprobación explícita del usuario o puede ejecutarse automáticamente según una política configurada; A-88 exige diagnosticarla, pero no fija esa política. |
| P-59 | Configuración de pérdidas aceptables. | Decidir si las pérdidas aceptables se configuran por proyecto, plataforma o exportación; A-88 exige informar las pérdidas y no establece tolerancias. |
| P-60 | Verificación técnica del paquete generado. | Definir cómo se verifica el paquete exportado y si requiere una segunda validación posterior a la generación; la validación previa y la generación/verificación son operaciones distintas según A-88. |
| P-61 | Registro lógico e identidad de operaciones. | Precisar el contenido requerido por tipo de operación y su relación con el alcance; A-94 fija el contrato conceptual, no formato de almacenamiento ni esquema. |
| P-62 | Almacenamiento del registro de operaciones. | Comparar JSON, SQLite u otras alternativas; ninguna está aprobada por A-94. |
| P-63 | Implementación del journal persistente. | Definir mecanismo, evidencia y persistencia concreta conforme a A-39/A-96; esta decisión no la fija el contrato lógico. |
| P-64 | Estrategias de recuperación por operación. | Determinar cuándo rollback, roll-forward u otra acción es segura para cada tipo, conservando evidencia conforme a A-96. |
| P-65 | Coordinación de escrituras entre catálogos. | Definir cómo coordinar autoridades múltiples y sus límites; A-95 no presume transacción física atómica entre catálogos. |
| P-66 | Política de confirmación interactiva. | Definir qué operaciones requieren confirmación y cómo se presenta el plan autorizado; A-93/A-94 no imponen una política universal. |
| P-67 | Operaciones externas no reversibles. | Definir tratamiento, evidencia y estado de operaciones externas que no admiten reversión. |
| P-68 | Mecanismo de publicación controlada. | Evaluar publicación atómica o equivalente según alcance y capacidades; A-95 no garantiza atomicidad física universal. |
| P-69 | Conservación y limpieza del historial de operaciones. | Definir retención y limpieza sin perder evidencia necesaria para verificar o recuperar operaciones conforme a A-96. |
| P-70 | Modelo de propiedades defensivas y resolución de interacciones. | Precisar tipos/datos extensibles para vulnerabilidades, resistencias e inmunidades, así como cómo se configura el orden e interacción con daño y otros efectos, sin alterar su independencia aprobada por A-102. |
| P-71 | Resolución de explotación, aplicación de efectos, aturdimiento y acciones adicionales. | Precisar reglas técnicas para determinar impacto/aplicación efectiva, momento de resolución, duración/limpieza de aturdimiento y contabilización de límites configurables conforme a A-103–A-105. |
| P-72 | Representación, alcance y vigencia del conocimiento descubierto. | Definir representación persistente y resolución de alcance/intercambio entre enemigo, especie/tipo, categoría, personajes, grupo, perfil, campaña y modo; concretar excepciones por eventos y vigencia al cambiar propiedades conforme a A-106–A-111. |
| P-73 | Evaluación y presentación de propiedades defensivas. | Precisar datos que soportan niveles de visibilidad, indicios y precisiones cualitativa/aproximada/exacta; resolver presentación cuando se combinan ocultación, desconocimiento y conocimiento previo, sin mostrar historial como valor actual (A-109/A-111). |
| P-74 | Aplicación, reversión y resolución de conflictos entre transformaciones. | Definir representación técnica de cambios completos/parciales, vencimiento temporal/condicionado, sustitución, acumulación y prioridades/tie-break personalizados, sin añadir reglas fuera de A-110–A-113. |
| P-75 | Resolución de éxito y fallo de investigaciones. | Definir cómo se combinan resistencias, protecciones, probabilidades, requisitos y condiciones y cuál es el procedimiento de resolución; A-114 no fija fórmulas ni orden. |
| P-76 | Ejecución y combinación de consecuencias/recompensas de investigación. | Precisar datos y momento de consumo de recursos/acciones, reacción/eventos, descubrimientos y demás resultados configurables de A-115/A-116, sin hacer obligatoria ninguna recompensa o consecuencia. |
| P-77 | Versionado, herencia y actualización de plantillas de investigación. | Precisar representación de versiones, personalizaciones, comparación/recuperación y reglas para actualizar todas/seleccionadas preservando personalizaciones, identificar desfases y desvincular, conforme a A-117. Las plantillas permanecen independientes según A-118. |
| P-78 | Contrato técnico de habilidades y sus requisitos/efectos/costos. | Definir representación extensible de requisitos por nivel, clase, atributos, equipo, objetos, recursos, estados, condiciones, ubicación y eventos, con resolución AND/OR independiente para aprendizaje y ejecución; secuencia de efectos, objetivos, acierto/fallo parcial; y costos fijos o variables, por ejecución o continuos, condicionales, simultáneos y combinables, incluidos reembolsos por fallo cuando correspondan, sin fijar listas cerradas, conforme a A-119. |
| P-79 | Resolución de ejecución no interrumpible y coordinación con transiciones. | Precisar ciclo técnico de ejecución y su interacción con eventos/estados, conservando A-120 y sin alterar interrupciones ya aprobadas para movimiento libre. |
| P-80 | Resolución unificada de críticos, aturdimiento y acciones adicionales. | Definir elegibilidad, contabilización por ejecución/objetivos, orden de fuentes, límites, encadenamiento y compatibilidad técnica con A-105 y A-121. No reabrir sus reglas funcionales. |
| P-81 | Persistencia y precedencia de configuraciones globales y excepciones de uso/dominio. | Definir cómo se expresan vínculos a valores globales, excepciones, cambios posteriores, reloj/turnos y reglas de enfriamiento/límites conforme a A-122/A-123. |
| P-82 | Progresión, niveles y recuperación de dominio. | Definir datos/momento de progreso, umbrales, período/frecuencia de inactividad y recuperación, preservando la regla global de pérdida sin excepciones individuales aprobadas (A-123). |
| P-83 | Aprendizaje, olvido, tienda compartida y elegibilidad. | Definir persistencia/alcance del registro grupal, transacción de compra/reemplazo, dominio reiniciado y evaluación de condiciones combinadas/exclusividad, conforme a A-124–A-126. |
| P-84 | Restricciones de uso por clase, forma y definición. | Precisar evaluación de compatibilidad, bloqueo temporal y reactivación sin borrar aprendizaje ni fusionar las dimensiones independientes de A-126. |
| P-85 | Activaciones automáticas y prevención de ciclos. | Definir eventos desencadenantes, orden/tie-break de prioridades, límites de encadenamiento y resultados de activaciones múltiples, conforme a A-128. |
| P-86 | Representación/versionado de plantillas de IA individual. | Especificar versiones, vínculos de instancias, actualización selectiva/global preservando personalizaciones, comparación/recuperación, desvinculación y transiciones de comportamientos sin dependencias entre plantillas (A-130). |
| P-87 | Coordinación de grupos de IA. | Definir asignación/reorganización de roles, elegibilidad por tamaños, colaboración entre grupos y cambios de estrategia sin memoria individual ni roles impuestos por el motor (A-131). |
| P-88 | Representación neutral para runtime y datos de autoría de habilidades/IA. | Precisar qué datos consume el runtime y cuáles son exclusivos del editor, preservación de campos/componentes desconocidos y validación por destino, manteniendo neutralidad tecnológica y sin cerrar fórmulas o algoritmos no aprobados. |
| P-89 | Contratos de datos y evaluación de misiones. | Definir esquema/versionado de definiciones e instancias, referencias explícitas a objetivos/eventos/recursos, reglas de elegibilidad y transición, idempotencia y semántica de eventos históricos/repetidos, orden estable de eventos simultáneos, plazos/relojes, decisiones y resultados; sin reabrir las reglas funcionales A-132. |
| P-90 | Guardado, versiones de definición y ciclo de vida de instancias. | Precisar serialización/restauración por partida, compatibilidad de instancias con versiones fijadas, eliminación/retiro de recursos referenciados, políticas de solo lectura y migración explícita no destructiva. |
| P-91 | Integración técnica de escenas, diálogos, eventos y sistemas del juego. | Definir contratos de actualización directa narrativa, resolución de consecuencias y recompensas, acceso a personajes/inventario/mundo, orden con otros sistemas y el subconjunto soportado por cada destino; no presuponer sistemas del editor en runtime. |
| P-92 | Generador, plantillas y validación de misiones. | Definir interfaz/proceso del generador, datos de contexto consultables, límites de referencias, representación/versionado de plantillas, historial de propuestas y alcance/diagnósticos de validación, manteniendo prohibido crear o modificar automáticamente otros recursos. |
| P-93 | Simulación, depuración, pruebas guardadas y cobertura. | Definir aislamiento técnico, modelo de ejecución/paso, informes comparables, persistencia de casos, secuenciación de suites, significado de cobertura y asociación con versiones. Simulaciones nunca escriben guardados o recursos reales. |
| P-94 | Diario y presentación al jugador. | Definir datos de consulta, prioridad/favoritos, selección de seguimiento único, avisos y marcadores de escena, personalización de presentación y validación por capacidades del runtime. No añadir navegación de objetivos ni seguimiento simultáneo de varios. |
| P-95 | Lenguaje y representación de scripts. | Evaluar tecnología, sintaxis, tipos, semántica, interpretación o compilación y modelo interno. Precisar cómo garantizar equivalencia funcional en ambos sentidos entre texto válido y edición visual, incluidas funciones y bibliotecas. |
| P-96 | API de instrucciones e integración con los sistemas de juego. | Definir estructura del catálogo de instrucciones, contratos de parámetros y resultados, operaciones autorizadas y capacidades por destino. Coordinar con P-89 y P-91 la relación entre ejecuciones y acontecimientos de misión, las actualizaciones narrativas directas y la continuidad de las funciones de novela visual del prototipo JSON conforme a A-134 y N-38. |
| P-97 | Identidad, datos y ámbitos. | Especificar representación y referencias de definiciones, vinculaciones, instancias, ejecuciones, funciones, bibliotecas y recursos asociados. Resolver acceso, duración, almacenamiento y compartición explícita de estado, variables e interruptores por ámbito sin inferir nuevos UUID ni autoridades. |
| P-98 | Planificación, concurrencia y protección. | Definir orden estable y desempates, prioridades, conflictos por entidad o recurso, invocaciones síncronas y asíncronas, disponibilidad de resultados y procesos paralelos. Determinar límites de encadenamiento y trabajo por fotograma, distribución de bucles, detección y detención de anomalías. Coordinar con P-79, P-85 y P-89. |
| P-99 | Esperas, cancelación y cambios de contexto. | Precisar relojes, vencimientos, errores, reintentos, puntos seguros, resultados y propagación a invocaciones. Resolver restricciones superpuestas, pausas y reanudaciones, cambios de escenario y referencias temporalmente indisponibles sin interrumpir habilidades ni alterar los plazos de A-132. |
| P-100 | Guardado, historial y ciclo de vida. | Especificar puntos seguros, serialización y restauración por partida de ejecuciones y efectos pendientes sin repetir consumos ni recompensas. Resolver conservación de versiones, compatibilidad de API, referencias desde guardados, retiro y comprobación de dependencias antes de eliminar, en coordinación con P-90. |
| P-101 | Evaluación de páginas de eventos. | Investigar detección eficiente de cambios y dependencias de condiciones, desempate de prioridades, aplicación de propiedades y coordinación de entrada, salida y cambios de página con ejecuciones en curso y cancelaciones no permitidas. |
| P-102 | Zonas de activación 3D. | Definir representación de volúmenes, transformaciones y detección de entrada, salida, permanencia e interacción en distintos pisos y en zonas móviles. Evaluar rendimiento, ciclo de vida de instancias dinámicas y visualización de diagnóstico independiente de la detección. |
| P-103 | Cámaras y secuencias cinematográficas. | Resolver activación y prioridad de cámaras, línea de tiempo, pistas, curvas, interpolación, sincronización y exportación. Precisar cómo omitir una secuencia y conservar resultados, estado final y control sin duplicar consecuencias. |
| P-104 | Rutas programadas y movimiento. | Especificar rutas reutilizables, referencias espaciales y composición conforme a A-16 y P-03. Investigar superficies transitables, conexiones 3D, capacidades, transiciones verticales, obstáculos dinámicos, repetición y reanudación. Evaluar qué mecanismos de búsqueda de caminos y movimiento pueden compartir scripts, IA, exploración y combate con sus reglas propias (P-79). |
| P-105 | Autoría, cambios externos y pruebas. | Diseñar la integración de ambas vistas y el catálogo, la detección y validación no destructiva de cambios externos o concurrentes, el análisis estático y la recuperación segura (P-57 y P-61 a P-69). Precisar simulación aislada, depuración, pruebas por versión, ejecución conjunta e informes de regresión junto con P-93. |
| P-106 | Asistente externo para Codex. | Tras definir el lenguaje y la API, determinar cómo configurar el asistente y qué documentación, ejemplos, recursos y herramientas de validación y pruebas podrá consultar o utilizar. Quedan fuera el generador integrado de scripts por IA y las dependencias de IA en el runtime. |
| P-107 | Exportación, ejecución y diagnóstico en Dreamcast. | Delimitar el subconjunto soportado, representación ejecutable, conversiones y validación previa por destino junto con P-13, P-20 y P-58 a P-60. Medir memoria, instrucciones, tiempos por fotograma y costo de instrumentación selectiva con pruebas que incluyan consola real. |
| P-108 | Modelo narrativo. | Precisar estructura de definiciones, intervenciones, vinculaciones por contexto, instancias y puntos de continuación. Resolver referencias calificadas, identidad interna y estado por ejecución con P-91 y P-97, sin inferir nuevos UUID (N-01 a N-04). |
| P-109 | Representación de personajes. | Resolver expresiones y poses según modalidad, correspondencias verificables entre retratos, sprites y animaciones 2D/3D, composición, almacenamiento y optimización de capas y estado por instancia. Coordinar con P-24 a P-27 (N-05 a N-07). |
| P-110 | Composición visual. | Relacionar coordenadas, distribuciones reutilizables, énfasis del hablante y restauración con orden de dibujo, profundidad, transparencia y fondos en escenas mixtas. Coordinar con P-03 y P-08 (N-08, N-09 y N-27). |
| P-111 | Tipografía y texto. | Diseñar recursos y alternativas de fuentes, atlas, cobertura de caracteres, segmentación UTF-8, estilos, marcado equivalente, sustitución de valores y cálculo de páginas y desbordamientos por idioma y destino (N-10 a N-15). |
| P-112 | Avance y temporización. | Especificar escritura por tiempo, pausas, entrada manual, fragmentos protegidos, combinación de condiciones por página, avance rápido, ocultamiento de interfaz y sincronización con voz, señales y animaciones. Coordinar con P-98 y P-99 sin temporizar elecciones (N-15 a N-18, N-24 y N-25). |
| P-113 | Audio narrativo. | Investigar formatos, almacenamiento, acceso, canales, memoria y coexistencia de voces, música y efectos. Resolver voz por intervención o página, sincronización, avance anticipado y reproducción desde el historial (N-07, N-15, N-18 y N-23). |
| P-114 | Elecciones y conversaciones. | Precisar destinos, disponibilidad y retorno entre ramas y temas, consulta de inventario, objetos presentados y registro de decisiones. Aplicar los contratos de P-89, P-91 y P-96 a los efectos y actualizaciones directas (N-19, N-21 y N-22). |
| P-115 | Persistencia narrativa. | Resolver historial de presentación, lectura por partida o perfil, versiones retenidas y sus dependencias, guardado y restauración de la conversación, animaciones y audio. Coordinar puntos seguros y efectos ya aplicados con P-90, P-99 y P-100 y medir costo en VMU (N-23 a N-26, N-39 y N-40). |
| P-116 | Cámaras y efectos. | Integrar cámara 2D, interfaz fija, parallax, transiciones, curvas y restauración con cámaras de juego y secuencias de P-103. Evaluar capacidades y costo en cada destino (N-27 a N-29). |
| P-117 | Ilustraciones y galería. | Definir composición y sincronización de CG, desbloqueos, persistencia opcional por perfil y aislamiento de la reproducción respecto de partidas reales (N-30 y N-31). |
| P-118 | Video. | Evaluar formatos, pantalla completa, regiones, fondos, superposición, subtítulos, acceso al medio y ciclo de vida de texturas. Precisar sincronización, acciones de final y omisión, memoria y rendimiento junto con P-103 y P-113 (N-32). |
| P-119 | Localización. | Especificar variantes de texto, fuentes, imágenes y voces, reglas de resolución e idioma predeterminado, diagnóstico de faltantes y formatos de exportación sin duplicar la lógica. Coordinar con P-111 y P-113 (N-33). |
| P-120 | Herramientas de autoría. | Precisar sincronización entre grafo, composición, scripts y línea de tiempo, separación de metadatos y actualización de instancias de plantillas con versiones y personalizaciones. Coordinar con P-77, P-86, P-95, P-103 y P-105 (N-34 a N-36). |
| P-121 | Pruebas y depuración. | Extender P-93 y P-105 con estados iniciales de conversación, análisis de accesibilidad y ciclos, comprobación de sincronización, cobertura de caminos y regresiones por versión (N-37 y N-41). |
| P-122 | Exportación narrativa y Dreamcast. | Establecer capacidades por destino, dependencias, representación ejecutable, conversiones y diagnósticos. Contrastar estimaciones con mediciones de RAM, VRAM, texturas, acceso al medio y tiempo por fotograma en escenas mixtas. Coordinar con P-08, P-12, P-13, P-20, P-58 a P-60 y P-107 (N-41). |
| P-123 | Modelo y catálogo de interfaces (UI-01, UI-03, UI-10, UI-18, UI-24). | Precisar esquemas extensibles, subrecursos, referencias por función, identidad contextual de instancias, historial y compatibilidad de versiones. Aplicar P-01, P-02, P-05 y P-44 a P-48 a la duplicación, el remapeo de vínculos internos, el retiro y el análisis de dependencias. |
| P-124 | Distribución y resolución (UI-04, UI-05, UI-20, UI-21). | Resolver unidades, medidas de contenido, orden de cálculo de anclajes y paneles anidados, escalas, márgenes seguros y recortes. Contrastar variantes de idioma, pantalla y preferencias con P-03, P-110 y P-111. |
| P-125 | Capas, foco y controles (UI-02, UI-08, UI-11, UI-13, UI-17). | Determinar destinatarios y consumo de entradas, empates de prioridad, pulsación mantenida, navegación y recuperación del foco. Coordinar bloqueo, pausa y liberación de restricciones con habilidades en curso y eventos concurrentes (P-79, P-98, P-99 y P-112). |
| P-126 | Ciclo de vida y retorno (UI-01, UI-11, UI-13, UI-15). | Precisar transiciones, orden de eventos, historial, contratos de resultados, cancelación, errores y continuidad al cambiar de escena o perder el contexto del invocador. Integrar P-95 a P-100, P-114 y P-115 sin imponer almacenamiento ni una estrategia de ejecución. |
| P-127 | Vinculaciones y colecciones (UI-07, UI-08, UI-14, UI-15, UI-17). | Definir tipos, validación y actualización de consultas permitidas, tratamiento de valores ausentes, selección tras cambios y listas vacías. Evaluar la reutilización de componentes visibles y la revalidación de acciones con P-72, P-73, P-78, P-83, P-91, P-94 y P-96. |
| P-128 | Estilos, plantillas y variantes (UI-06, UI-10, UI-18, UI-19, UI-24). | Resolver herencia, precedencia de personalizaciones, propagación selectiva, conflictos entre versiones y desempates entre variantes, incluida la ausencia de una asignación aplicable. Contrastar P-77, P-86, P-108 y P-110. |
| P-129 | HUD y vistas de modelos (UI-03, UI-05, UI-09, UI-19). | Investigar transformación, proyección, cámara, profundidad, oclusión y referencias fuera de vista o sin instancia disponible. Evaluar por separado el costo de integrar una vista 3D en un panel. Coordinar P-03, P-08, P-12, P-24 a P-26, P-28, P-29, P-103 y P-116. |
| P-130 | Animaciones y avisos (UI-06, UI-12, UI-16). | Especificar sincronización de pistas, sonidos, valores y eventos, relojes durante la pausa, prioridades, colas y agrupación de avisos. Reutilizar P-94, P-99, P-103, P-112, P-113 y P-116 respetando N-20. |
| P-131 | Texto, indicaciones y preferencias (UI-05, UI-06, UI-17, UI-20, UI-21). | Aplicar P-111 y P-119 a fuentes, glifos, formatos y disposición localizada. Precisar la actualización de iconos al reasignar controles, los límites configurables y la persistencia de preferencias del jugador, separada de los metadatos de edición de P-06. |
| P-132 | Autoría y pruebas de interfaces (UI-01, UI-04, UI-12, UI-22, UI-23, UI-24). | Integrar las herramientas con P-61 a P-69 para edición recuperable. Extender P-93, P-105, P-120 y P-121 con simulación aislada de datos y dispositivos, inspección del foco y de capas, diagnóstico, repetición y cobertura de recorridos. |
| P-133 | Validación y exportación de interfaces (UI-03, UI-05, UI-09, UI-12, UI-14, UI-16, UI-18, UI-21, UI-25). | Integrar P-12, P-13, P-20, P-45, P-49 a P-60, P-107 y P-122. Definir comprobaciones de asignaciones, interacción y capacidades por destino. Documentar conversiones y pérdidas sujetas a autorización. Contrastar estimaciones con mediciones de RAM, VRAM, recursos acumulados y rendimiento según la [etapa 6](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast). |
| P-134 | Modelo lógico de acciones, contextos, perfiles e identidades ([IN-01](PROJECT_FORMAT.md#in-01-sistema-centralizado-de-acciones-lógicas), [IN-02](PROJECT_FORMAT.md#in-02-contextos-de-entrada), [IN-07](PROJECT_FORMAT.md#in-07-perfiles-de-controles-y-reasignación-de-acciones), [IN-15](PROJECT_FORMAT.md#in-15-identidad-versionado-y-dependencias)). | Precisar representación, relaciones, referencias calificadas y granularidad del historial de contenido en el catálogo general. Coordinar duplicación, retiro y dependencias con P-01, P-02 y P-05. |
| P-135 | Prioridades, consumo, conflictos y bloqueos ([IN-02](PROJECT_FORMAT.md#in-02-contextos-de-entrada), [IN-03](PROJECT_FORMAT.md#in-03-prioridades-y-consumo-de-entradas), [IN-08](PROJECT_FORMAT.md#in-08-bloqueo-temporal-de-controles)). | Especificar el orden de evaluación, el desempate determinista, la interacción entre contextos simultáneos y la liberación independiente de bloqueos. Coordinar con P-79, P-98, P-99 y P-125. |
| P-136 | Activaciones, temporizaciones, combinaciones y entradas heredadas ([IN-04](PROJECT_FORMAT.md#in-04-tipos-de-activación-de-acciones), [IN-05](PROJECT_FORMAT.md#in-05-prevención-de-entradas-heredadas-entre-contextos)). | Resolver el reconocimiento de modalidades, los relojes independientes de los fotogramas y los reinicios al cambiar de contexto, liberar bloqueos o reconectar. Contrastar pausa, avance narrativo y retorno a menús con P-99, P-112, P-118 y P-125. |
| P-137 | Procesamiento analógico e interpretación direccional ([IN-06](PROJECT_FORMAT.md#in-06-procesamiento-de-controles-analógicos), [IN-09](PROJECT_FORMAT.md#in-09-interpretación-direccional-del-movimiento)). | Evaluar curvas, zonas muertas, saturación, diagonales y umbrales. Precisar el tratamiento de direcciones continuas y discretas al girar la cámara en coordinación con P-03, P-103 y P-104. |
| P-138 | Dispositivos y adaptadores de plataforma ([IN-10](PROJECT_FORMAT.md#in-10-detección-desconexión-y-reconexión-de-dispositivos), [IN-11](PROJECT_FORMAT.md#in-11-compatibilidad-entre-dispositivos-y-plataformas)). | Investigar bibliotecas de Windows, simulación de capacidades y detección mediante Maple y KallistiOS. Verificar conexión, desconexión, neutralización y reconexión con recuperación de asignaciones. |
| P-139 | Perfiles, reasignaciones y preferencias persistentes ([IN-07](PROJECT_FORMAT.md#in-07-perfiles-de-controles-y-reasignación-de-acciones), [IN-11](PROJECT_FORMAT.md#in-11-compatibilidad-entre-dispositivos-y-plataformas), [IN-15](PROJECT_FORMAT.md#in-15-identidad-versionado-y-dependencias)). | Precisar protección, detección de conflictos, restablecimiento y tratamiento de incompatibilidades tras actualizaciones. Estudiar persistencia independiente de las partidas, viabilidad en VMU y formatos con P-131. |
| P-140 | Scripting, interfaces e indicadores gráficos ([IN-01](PROJECT_FORMAT.md#in-01-sistema-centralizado-de-acciones-lógicas), [IN-03](PROJECT_FORMAT.md#in-03-prioridades-y-consumo-de-entradas), [IN-12](PROJECT_FORMAT.md#in-12-consulta-de-entradas-mediante-eventos-y-scripting)). | Especificar consultas, esperas, cambios de contexto y acceso a bloqueos en la API común. Coordinar foco, consumo y actualización de indicadores según el dispositivo y la asignación con P-95, P-96, P-99, P-125 y P-131. |
| P-141 | Autoría, monitorización y pruebas reproducibles ([IN-13](PROJECT_FORMAT.md#in-13-editor-visual-de-controles), [IN-14](PROJECT_FORMAT.md#in-14-simulación-pruebas-y-depuración)). | Diseñar captura, inspectores y registro de secuencias. Precisar aislamiento, reproducción paso a paso y comparación de resultados con P-93, P-105, P-121 y P-132. |
| P-142 | Validación, exportación y verificación técnica en Dreamcast ([IN-11](PROJECT_FORMAT.md#in-11-compatibilidad-entre-dispositivos-y-plataformas), [IN-16](PROJECT_FORMAT.md#in-16-validación-y-exportación)). | Delimitar análisis estático y pruebas dinámicas por destino, comprobar dependencias y accesibilidad y contrastar costos y capacidades con mediciones en la [etapa 6](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast). Coordinar con P-20, P-58 a P-60, P-107, P-122, P-133 y P-138. |
| P-143 | Contrato neutral y catálogo ([AU-01](PROJECT_FORMAT.md#au-01-sistema-centralizado-de-audio-y-recursos-reutilizables), [AU-18](PROJECT_FORMAT.md#au-18-identidad-versionado-y-dependencias)). | Precisar identidad de recursos y de instancias, relación entre original, derivados por plataforma y emisores, dependencias tipadas y vigencia de marcas tras cambiar la fuente. Coordinar versiones, remapeo, retiro y recuperación con P-01, P-02, P-05, P-17, P-41, P-44 a P-48 y P-61 a P-69. |
| P-144 | Mezcla y transiciones ([AU-02](PROJECT_FORMAT.md#au-02-categorías-y-mezclador), [AU-04](PROJECT_FORMAT.md#au-04-fundidos-y-transiciones), [AU-11](PROJECT_FORMAT.md#au-11-voces-y-audio-de-diálogos), [AU-15](PROJECT_FORMAT.md#au-15-ciclo-de-vida)). | Determinar composición de ganancias en la jerarquía, silenciamiento, curvas concurrentes, reducción temporal por voz y prevención de saturación de amplitud. Integrar preferencias y avisos con P-113, P-116, P-130, P-131 y P-139. Medir cruces simultáneos. |
| P-145 | Transporte y continuidad ([AU-03](PROJECT_FORMAT.md#au-03-propiedades-operaciones-y-estados-de-instancia), [AU-04](PROJECT_FORMAT.md#au-04-fundidos-y-transiciones), [AU-10](PROJECT_FORMAT.md#au-10-sincronización-con-animaciones), [AU-12](PROJECT_FORMAT.md#au-12-video-y-cinemáticas), [AU-15](PROJECT_FORMAT.md#au-15-ciclo-de-vida)). | Contrastar posición del lector y salida audible, inicio, pausa, velocidad, repetición regional, fin y eventos. Precisar resultados de esperas, cancelación y desplazamiento, responsables de pausas, relojes y estado a restaurar o reconstruir. Coordinar guardado y VMU con P-90, P-96 a P-100, P-103, P-115, P-126, P-135, P-136 y P-138. |
| P-146 | Música contextual y ambientes ([AU-05](PROJECT_FORMAT.md#au-05-música-dinámica-según-contexto), [AU-06](PROJECT_FORMAT.md#au-06-ambientes-y-capas)). | Definir evaluación de condiciones, prioridades y recuperación en contextos anidados, continuidad de la misma pista, programación de capas, intervalos y aleatoriedad reproducible. Coordinar con P-98, P-99, P-101, P-113 y P-151. |
| P-147 | Espacio y acústica ([AU-07](PROJECT_FORMAT.md#au-07-emisores-espaciales-y-no-espaciales), [AU-08](PROJECT_FORMAT.md#au-08-oclusión-y-zonas-acústicas)). | Resolver [emisores, receptor y zonas](SCENE_MODEL.md#audio-en-la-escena), orientación y prioridades de volúmenes superpuestos con P-03, P-25, P-28, P-29, P-102, P-103 y P-137. Evaluar atenuación, panorama estéreo, oclusión, filtros, eco, reverberación, DSP y costo por destino. |
| P-148 | Superficies y marcadores ([AU-09](PROJECT_FORMAT.md#au-09-perfiles-sonoros-de-superficies-y-materiales), [AU-10](PROJECT_FORMAT.md#au-10-sincronización-con-animaciones)). | Resolver el contacto efectivo por acción, altura y modo de movimiento. Especificar marcas 2D y 3D, ciclos, transiciones, saltos y correspondencias con clips de Blender. Coordinar con P-09, P-15, P-22, P-26, P-79, P-104, P-109 y P-130. |
| P-149 | Voces y sincronización audiovisual ([AU-11](PROJECT_FORMAT.md#au-11-voces-y-audio-de-diálogos), [AU-12](PROJECT_FORMAT.md#au-12-video-y-cinemáticas)). | Resolver idioma y variantes, historial, voz por página o intervención, sincronización de texto, animación, imágenes y video, reloj de referencia, desfase, omisión y liberación bajo carga. Mantener P-103, P-112, P-113, P-115 a P-119 y P-130. Comparar pistas integradas y externas. |
| P-150 | Arbitraje de reproducciones ([AU-13](PROJECT_FORMAT.md#au-13-prioridades-y-simultaneidad), [AU-03](PROJECT_FORMAT.md#au-03-propiedades-operaciones-y-estados-de-instancia)). | Definir reservas, límites lógicos y físicos, protección y desempate, comunicación de resultados al script, pares estéreo, concurrencia y validez de cada generación de identificadores temporales. Coordinar con P-96, P-98, P-99 y P-145. Verificar que una orden tardía no afecte a quien reutiliza el canal. |
| P-151 | Carga y propiedad de recursos ([AU-14](PROJECT_FORMAT.md#au-14-carga-precarga-streaming-caché-y-liberación), [AU-13](PROJECT_FORMAT.md#au-13-prioridades-y-simultaneidad), [AU-15](PROJECT_FORMAT.md#au-15-ciclo-de-vida)). | Comparar SFX de KOS con libwav y SFX con lector propio sobre `snd_stream` bajo el mismo contrato. Medir caudal, búferes, memoria real, fragmentación y errores. Resolver precarga, caché, referencias, liberación, control común de canales y apagado con P-107, P-113, P-118 y P-150. |
| P-152 | Autoría, monitorización y pruebas ([AU-16](PROJECT_FORMAT.md#au-16-herramientas-de-edición), [AU-17](PROJECT_FORMAT.md#au-17-simulación-monitorización-y-depuración)). | Diseñar la visualización de formas de onda y la edición de regiones sin modificar originales, preescucha, inspectores, aislamiento, registro y repetición de pruebas con variaciones. Integrar P-45, P-53, P-93, P-105, P-120, P-121, P-132 y P-141. Medir el costo del diagnóstico con P-107. |
| P-153 | Conversión y evidencia por destino ([AU-19](PROJECT_FORMAT.md#au-19-validación-conversión-y-exportación)). | Validar formatos, codificación, regiones, marcadores, sincronía y derivados. Revisar licencias, pérdidas, perfiles, diagnóstico y paquete con P-13, P-20, P-45, P-49 a P-60, P-107, P-122, P-133 y P-142. Contrastar estimaciones y [pruebas de destino](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast). |
| P-154 | Serialización JSON (PE-01, PE-02 y PE-08). | Evaluar biblioteca C++, detección de claves duplicadas, orden determinista, precisión, ausencias, nulos y valores predeterminados. Probar conservación de datos desconocidos con P-05 y P-46. |
| P-155 | Conservación de originales y dependencias (PE-03). | Precisar cómo comprobar copias y cambios de origen, distinguir la fuente externa de la copia conservada y evaluar vínculos directos sin copia con P-09, P-18 y P-41. |
| P-156 | Reconstrucción de derivados (PE-03 y PE-08). | Definir evidencia de reconstrucción sin pérdidas, versiones, separación por destino e invalidación segura ante cambios del importador o ediciones no reproducibles. |
| P-157 | Traslado de catálogos (PE-04). | Especificar actualización de localizadores, conflictos, proyectos compartidos y recuperación de traslados entre raíces con P-38 a P-42 y P-65. |
| P-158 | Catálogo básico y generadores (PE-05). | Definir distribución, parámetros, disponibilidad y compatibilidad de versiones sin alterar recursos previos. Estudiar variantes independientes. |
| P-159 | Exclusividad y cambios externos (PE-09). | Evaluar mecanismos para verificar al escritor, detectar cambios, revalidar precondiciones y recuperar acceso tras interrupciones con P-19, P-42 y P-57. |
| P-160 | Guardado y continuidad de sesión (PE-10). | Precisar garantías de durabilidad, respaldo y verificación del guardado manual junto con P-61 a P-69. Diseñar por separado el autoguardado configurable y la recuperación de trabajo sin guardar. |
| P-161 | Identidad de superficies. Parcialmente abierto tras A-140. | 7C comprueba UUID entre escenas y referencias auxiliares y permite resolver la eliminación de la entidad asociada. Quedan las dependencias entre sistemas futuros, división, unión y otros casos de pérdida de anclaje. Coordinar P-02 sin extender P-28. Con H02 falta diseñar y probar evidencia de continuidad para referencias afectadas, incluida la reapertura. |
| P-162 | Transformaciones. Parcialmente abierto tras A-141. | 7C prueba cambios de marco, escalas no uniformes y degeneraciones. Queda ampliar la evaluación de precisión y representabilidad para coordenadas grandes, transformaciones mal condicionadas y geometrías más complejas. Coordinar P-03, P-04 y P-25. Con 7D-07 medir por separado la pérdida previa en matrices y el error del cálculo de casillas. La pérdida de 0,25 m en A-144 exige comparar composición jerárquica de mayor precisión y origen local o regional. Determinar límites espaciales y efectos en renderizado, persistencia y exportación con P-03 y P-163. CB02 exige tratar la pérdida de representabilidad al trasladar centros y normalizar giros negativos habituales antes de habilitar generación productiva en 7D.3c. Coordinar con P-164. |
| P-163 | Persistencia espacial. Parcialmente abierto tras A-142. | Se verificaron coexistencia v1/v2, actualización autorizada, recuperación y rechazo de una copia v2 por el lector 6E. Quedan la evolución del esquema, la política de conservación de respaldos y la ampliación de las pruebas de compatibilidad. Coordinar P-05, P-46, P-154, P-156, P-159 y P-160. Con 7D-10 y H04 faltan lectores y escritores de proyecto v2 y escena v3, pruebas con lectores anteriores, coordinación recuperable de varias revisiones e historial conjunto de proyecto y escena (H13, sin decisión sobre la unidad de reversión). |
| P-164 | Casillas derivadas y cobertura. Parcialmente definido por [A-143](#a-143--cuadrícula-táctica-multinivel). | Implementar y comprobar modos, revisión canónica, centro obligatorio, bordes, componentes, cambios de cobertura, exclusiones y excepciones huérfanas. Justificar algoritmos y tolerancias, ampliar el validador de regiones y verificar invalidación, cancelación y escalabilidad. Separar adyacencia de identidad. Coordinar P-161 a P-163 y P-171. Con A-144, distinguir tolerancias de representación, predicados, construcciones y comparación de áreas. Investigar detección de incertidumbre, reconstrucción robusta (A09, A12, A20), rutas híbridas, preparación por superficie, caché e invalidación. Coordinar P-45 y P-173. Antes de habilitar generación productiva en 7D.3c, tratar con P-162 los rechazos excesivos de CB02 y contrastar centros, índices y ángulos con las sondas aceptadas sin perder las protecciones de la revisión. |
| P-165 | Huella y ocupación compatible. | Precisar ancla, patrones desconectados, desniveles, giro y espacio barrido, dimensiones, cambios de tamaño, paso y ocupación especial. Determinar unidades de movimiento, costo del giro y reglas de esquinas sin modificar 7B-14. |
| P-166 | Accesos y continuidad entre apoyos. | Especificar continuidad, extremos y sentidos identificables, correspondencia de destinos, tolerancias y pruebas de volumen y trayectoria. Tratar excepciones e invalidación de rutas con P-104 y P-14. |
| P-167 | Transporte y reservas concurrentes. | Coordinar pasajeros, soportes múltiples, acciones admisibles, obstrucciones, reservas, prioridades, esperas, interbloqueos y retorno a centros válidos. Respetar P-79, P-99 y P-104. |
| P-168 | Preparación y límites del encuentro. | Definir ajuste, desempate, consumo de activaciones únicas, contingencias, cambios de límites, iniciativa, bajas, reingreso, actividad externa y cierre único. Delimitar estados espaciales restaurables con P-99 y P-100. |
| P-169 | Plantillas y operaciones espaciales colectivas. | Resolver procedencia y versiones por instancia, personalización, actualización y desvinculación, enlaces internos y operaciones sobre niveles sin confundir revisión de contenido con esquema. |
| P-170 | Simulación y continuidad espacial. | Determinar aislamiento, perfiles de prueba, observación por pasos y equivalencia de consultas. Precisar qué estado espacial deben reconstruir los puntos seguros de P-100, incluidos pasajeros, transitorios y reservas, sin convertir la prueba en partida. |
| P-171 | Equivalencia y medición espacial por destino. | Determinar trazabilidad de identificadores compactos, precálculos y actualizaciones, precisión, mediciones de picos e instrumentación de escenarios reproducibles. Aplicar P-13, P-20 y P-58 a P-60 al caso espacial. Para A-143 medir generación, consultas, visualización, memoria estable y picos temporales. Comprobar equivalencia de cualquier representación optimizada futura para Dreamcast. Contrastar A-144 con otros compiladores y medir clasificación central nativa y memoria por operación. Definir presupuestos por destino con mediciones propias. |
| P-172 | [Edición futura de superficies completas](#edición-futura-de-superficies-completas). | Cambiar posición y altura tras la creación. Pendiente de definición y autorización. Coordinar P-161, P-162 y P-169. |
| P-173 | Selección del backend geométrico y licencias. | Comparar fidelidad, costo, mantenimiento y estrategias híbridas con P-164 y P-171. Antes de elegir dependencias productivas, evaluar por versión y paquete la integración en el editor y por separado la redistribución, transitivas, avisos, enlace estático o dinámico y posibilidad de reenlace. No imponer una biblioteca común a todos los destinos. |
| P-174 | Timeout intermitente de `import_model` (CF02). | Abierto, causa indeterminada. Conservar registros y ejecutar en futuras regresiones con el timeout oficial de 45 s. Si reaparece, registrar ventanas, diálogos modales, tiempos por fase y condiciones de carga durante la reproducción. |

La aprobación de A-102–A-131 fija el comportamiento funcional descrito, pero no define esquemas de datos, fórmulas de evaluación, serialización, políticas temporales detalladas ni algoritmos de actualización de plantillas. Esos aspectos permanecen abiertos en P-70–P-88; no autorizan inferencias ni implementación por sí solos. A-132 aprueba el diseño funcional de misiones; los detalles técnicos permanecen abiertos en P-89–P-94 y tampoco autorizan inferencias de esquema o implementación.

La aprobación de A-97–A-101 no cierra las políticas de conversión y pérdidas de exportación (P-58/P-59), las políticas de conversión o importación parcial aún no definidas para importación (P-09/P-15), la actualización o reemplazo de recursos (P-40/P-41), el tratamiento final de elementos desconocidos, los algoritmos de correspondencias ni las estrategias técnicas de importación. Para la composición visual de escenarios 3D siguen abiertos el esquema de instancias y el diseño definitivo de las herramientas de selección, ajuste, edición masiva e integración con el renderer. Desde 6D, el prototipo puede guardar y reabrir composiciones en un proyecto.

### Propuestas previas a 7C

Se conserva este enlace para el informe original de 7B. Las propuestas fueron resueltas por los [acuerdos aprobados](#contratos-técnicos-aprobados-para-7c). Quedaron descartadas la unicidad limitada a la escena y la ampliación de v1 como alternativa a una versión explícita. El [plan de implementación](../PLAN_ETAPA7C.md) fue autorizado dentro del alcance de 7C.

## Investigación o pruebas requeridas

| ID | Tema | Evidencia necesaria |
|---|---|---|
| I-01 | DMS y animación esquelética | Revisar código/documentación del conversor, crear malla con rig/pesos/clips de muestra, convertir y comprobar datos resultantes y reproducción Dreamcast. No inferir soporte por importación estática de mallas. |
| I-02 | Capacidades reales KGL/PVR | Inventario de formatos, límites de textura/memoria, profundidad/transparencia, paletas, animación y restricciones del hardware objetivo. |
| I-03 | Paridad renderer OpenGL vs Dreamcast | Casos de escena representativos, catálogo de capacidades y política para degradaciones/errores. |
| I-04 | Pipeline Blender | Probar transformaciones, pivotes, unidades, normales, materiales, jerarquías, esqueletos, pesos y clips con assets controlados. |
| I-05 | Recursos y referencias | Probar mover/renombrar, duplicar, borrar, recursos externos, referencias rotas y detección de duplicados/no utilizados. |
| I-06 | Escena mixta 2D/3D | Probar orden, profundidad, cámaras, sprites en mundo y UI en ambos backends. |
| I-07 | Persistencia/migración | Probar round trip, versiones antiguas, campos desconocidos, archivos truncados y mensajes de error útiles. |

## Ambigüedades y cuestiones abiertas

1. **Identificador, ubicación y contenido:** UUID identifica al recurso; la ubicación corresponde a sus archivos asociados; SHA-256 puede describir cada archivo y no es identidad. Falta especificar detalles operativos del catálogo y resolución cuando cambia la ubicación. Las reparaciones por hash requieren confirmación.
2. **Metadatos:** su separación semántica está aprobada; ubicación física pendiente.
3. **Transform y componentes:** Transform es obligatorio y no eliminable desde el editor; la jerarquía completa de nodos es fuente de verdad para transformaciones (A-41). Representación matemática, composición, reparentado y catálogo/dependencias de componentes siguen pendientes.
4. **Escena común y renderizado:** el modelo común está aprobado; composición visual y límites de cada renderer siguen pendientes.
5. **Componentes desconocidos:** preservación y advertencia están aprobadas; formato de autoría/migraciones deben especificar cómo preservar esos datos.
6. **Compatibilidad por plataforma:** la validación está aprobada; capacidades exactas OpenGL/KGL/PVR y formato de exportación siguen pendientes.
7. **Subrecursos:** A-28/A-37 aprueban las doce reglas del contrato lógico y de correspondencias. La evidencia experimental acotada de Blender 3.0.0/4.3.1 está en los dos informes enlazados en README; no garantiza otras versiones/herramientas. Siguen abiertos namespace de `extras`, continuidad semántica, automatización/umbrales, lista de subrecursos visibles, formato físico, retención del linaje y versiones soportadas. No hay unicidad global de `subresourceUuid`.
8. **Almacenamiento del catálogo.** PE-02 aprueba JSON modular y PE-09 delimita el acceso. Siguen abiertos el esquema, los índices auxiliares, los mecanismos de exclusividad y sus costos.
9. **Estados, capacidades y validación:** A-73–A-76 separan dimensiones; A-77–A-86 y A-88–A-92 establecen diagnósticos, impactos, estados, validadores componibles, compatibilidad contextual, exportación integral, dependencias, reutilización demostrable, perfiles y consistencia temporal. Permanecen pendientes P-45, P-47, P-49–P-60.
10. **Preservación y operaciones:** las escrituras que pierdan datos desconocidos se bloquean; las operaciones multiarchivo usan journal/staging y no se publican parcialmente.
11. **Nodos, mallas, skins y animación:** A-41–A-55 son decisiones aprobadas. La implementación, cobertura de herramientas, correspondencias de compatibilidad y validación matemática/rendimiento continúan pendientes; consultar P-03, P-09–P-13 y P-21–P-27. Blending, retargeting, looping y múltiples reproductores no están definidos.

12. **Ámbitos, identidades y validación pendientes:** A-60–A-68 fijan ámbitos de identidad y referencias; A-69–A-86 y A-88–A-92 precisan resolución, dimensiones independientes, integridad parcial, diagnósticos, composición de validadores, compatibilidad contextual, exportación integral, dependencias, reutilización, perfiles y consistencia temporal. Siguen pendientes P-28–P-31 y P-36–P-60. A-87 no es una decisión independiente: su contenido queda absorbido por A-80 y A-92.
13. **Operaciones:** A-93–A-96 establecen ciclo de vida, identidad/plan, consistencia y recuperación conceptuales, en complemento de A-39/A-80 y P-41. Permanecen abiertos P-61–P-69; PE-10 exige un journal previo y recuperación desde 6C. Su formato, las estrategias por operación, la confirmación y el mecanismo de publicación siguen abiertos.
14. **Importación:** A-97–A-101 requieren alcance explícito, inspección de lectura, tratamiento clasificado de elementos, separación entre reconocimiento y modificación, y evaluación de dependencias antes de publicar. Los detalles de implementación y políticas enumerados arriba siguen abiertos.
15. **Vulnerabilidades, conocimiento e investigación:** A-102–A-118 aprueban propiedades defensivas independientes y extensibles, criterios de explotación, aturdimiento/acciones adicionales, descubrimiento, alcance/intercambio/persistencia del conocimiento, visibilidad/precisión, transformaciones dinámicas y sus duraciones/prioridades, resultados de investigación y plantillas versionadas independientes. Especificación técnica y representación permanecen abiertas en P-70–P-77.
16. **Habilidades y comportamiento de IA:** A-119–A-131 fijan recursos de habilidad reutilizables y aprendizaje/progreso por instancia, reglas globales con excepciones, dominio opcional, olvido/tienda, restricciones sin borrar aprendizaje, contextos, ejecución no interrumpible, acciones adicionales centralizadas, automatismos y plantillas/coordinación de IA sin memoria individual. El modelo mantiene separados conocimiento, elegibilidad para aprender, registro en tienda, bloqueo temporal, habilitación contextual y ejecución automática. Los contratos técnicos permanecen abiertos en P-78–P-88.
17. **Misiones:** A-132 aprueba definiciones independientes de eventos, instancias por partida, objetivos compartidos evaluados por misión, disponibilidad/estados, relaciones y rutas, progreso desde eventos y narrativa, resultados/decisiones/recompensas, plazos, historial, diario, generación de autoría, validación y simulación/depuración aisladas. Las reglas funcionales están centralizadas en [Formato de proyecto](PROJECT_FORMAT.md#sistema-de-misiones-a-132); contratos técnicos de datos/evaluación, guardado, integración, herramientas e interfaz siguen pendientes en P-89–P-94.
18. **Eventos y scripting.** A-133 distingue las ocurrencias que actualizan misiones de las definiciones ejecutables, sus vinculaciones y cada ejecución. La integración con A-132 sigue abierta en P-89, P-91 y P-96. El [antecedente de Motor_rpg_3d](ARCHITECTURE.md#9-antecedentes-del-prototipo) aporta casos para investigar sin adoptar su arquitectura. P-95 a P-107 no presuponen lenguaje, formato, algoritmo ni implementación.
19. **Novela visual y diálogos.** A-134 distingue la presentación de las operaciones que afectan al juego. Falta precisar, entre otros aspectos, cómo coordinar la paginación localizada con la voz, restaurar una conversación con su versión y validar el costo de composición en Dreamcast. Los contratos de P-108 a P-122 complementan los de misiones y eventos.
20. **Interfaces, menús y HUD.** A-135 separa presentación, entrada y avance del juego. La navegación entre interfaces conserva contexto de presentación y consulta datos vigentes. Los contratos y pruebas de P-123 a P-133 siguen abiertos.
21. **Controles y dispositivos de entrada.** A-136 establece cómo puede responder cada contexto a una entrada. El procedimiento para resolverla y coordinarla con el foco de las interfaces sigue abierto en P-125 y P-135. Los nueve grupos P-134 a P-142 organizan cuestiones técnicas pendientes sin añadir decisiones funcionales.
22. **Audio.** El fin del lector, el estado lógico de una instancia y el último sonido emitido pueden diferir. Los [antecedentes y la investigación local](ARCHITECTURE.md#13-antecedentes-e-investigación-de-audio) orientan la comparación de transportes y la [investigación de la etapa 1](ROADMAP.md#etapa-1--investigación-de-formatos-catálogo-y-capacidades). Los once grupos P-143 a P-153 amplían los pendientes existentes sin aprobar una arquitectura, un formato ni un presupuesto.

## Riesgos técnicos prioritarios

- Diseñar primero para OpenGL y descubrir tarde que los assets o efectos exceden PVR/Dreamcast.
- Elegir un formato intermedio que pierda jerarquía, rig, animaciones o referencias.
- Confundir identidad con ubicación puede romper referencias al mover recursos; el catálogo debe resolver ubicaciones cambiantes mediante UUID.
- Permitir estados arbitrarios de componentes que el runtime no sabe validar ni ejecutar.
- Duplicar semánticas entre Transform, cámara de edición/juego y datos de escena.
- Crear formatos de autoría difíciles de migrar antes de estabilizar el esquema.

## Próximos trabajos de definición antes de implementar

1. Precisar los esquemas JSON por tipo, las migraciones y la preservación de datos desconocidos.
2. Especificar la interfaz del catálogo, referencias y adaptador JSON modular con versiones independientes para proyecto y catálogo.
3. Diseñar validación/resolución de referencias, política de hashes y recursos externos, importación con colisiones, journal/staging y recuperación.
4. Definir catálogo y dependencias de componentes, y ubicación física de metadatos.
5. Ampliar pruebas Blender/GLTF/GLB de identidad y reconciliación; investigar DMS, OpenGL, KGL/PVR, animación y composición 2D/3D.
6. Definir física y colisiones, y el formato/pipeline de exportación Dreamcast con base en capacidades verificadas.

### Decisiones adicionales aprobadas de 7C

Se mantiene la numeración funcional del autor. El [contrato completo](PROJECT_FORMAT.md#decisiones-de-autoría-7c) y el [informe](../INFORME_ETAPA7C.md) distinguen alcance, pruebas y técnicas provisionales.

| Decisión | Alcance | Contratos y pendientes |
|---|---|---|
| 7C-01 | Geometrías planas, huecos y exclusiones | A-139, A-141 · P-162 |
| 7C-02 | Generación híbrida confirmada y reversible | A-139 a A-141 · P-161, P-162, P-169 |
| 7C-03 | UUID auxiliares y referencias tipadas | A-140 · P-161, P-169 |
| 7C-04 | Resolución de dependencias al eliminar | A-140, A-141 · P-161, P-162 |
| 7C-05 | Escenas nuevas v2 y actualización voluntaria | A-138, A-142 · P-163 |
| 7C-06 | Representabilidad y tolerancias por operación | A-141 · P-162, P-171 |

El [informe de cierre](../INFORME_CIERRE_ETAPA7C.md) registra la aceptación funcional de 7C y 7C.1 por el autor y separa las 14 pruebas manuales satisfactorias de 7C.1 de las verificaciones automatizadas de Windows.

P-161 a P-163 siguen abiertos para dependencias futuras, precisión y evolución del esquema y los respaldos. Al cierre de 7C se diferían P-164 a P-168 y P-170. A-143 precisa P-164 sin cerrarlo. Las operaciones básicas de nivel y las mediciones locales dejan abiertos P-169 y P-171.

### Edición futura de superficies completas

**P-172 · Solicitud pendiente.** El autor solicita poder modificar la posición de una superficie ya agregada al visor, especialmente su altura, como una unidad. La edición actual permite arrastrar vértices en el plano de apoyo.

Se propone evaluar manipuladores de posición, rotación y escala, edición numérica de la superficie completa, selección múltiple, duplicación, ajuste a cuadrícula y transformación coherente de huecos, exclusiones y otros elementos dependientes. Estas opciones siguen pendientes de definición y aprobación. El cierre no autoriza su implementación.

Cualquier propuesta deberá preservar las identidades al editar, las asociaciones y referencias, las validaciones geométricas y el historial de deshacer y rehacer. Si se define la duplicación, se aplicarán las reglas vigentes de creación de UUID y remapeo de referencias internas.

## A-148 · Construcción visual

El autor aprobó los 54 bloques A01–F06 y la secuencia CON-1–CON-10 según la [consolidación por intervalos](DECISIONES_SISTEMA_CONSTRUCCION.md). No se cotejaron incisos originales ausentes. C05 y C06 simplificadas sustituyen las versiones extensas para CON-4. Se cerraron CON-1 y CON-1.1 con [implementación parcial de A-148](CIERRE_CON1.md). A-147 y A-148 siguen abiertas.

Decisiones provisionales de CON-1 en Windows. Eje central de pared, trazo horizontal y dimensiones de 0,01 a 100 m por dimensión, dos grupos de caras opacas, repetición uniforme dividida por escala y giro alrededor del centro. La biblioteca ofrece copias de imágenes de catálogo y de la escena. No se edita el original compartido. No se fija formato de Dreamcast.

## A-149 · Posiciones construidas por figura

El autor aprueba la alternativa A de [Fix6](PROPUESTA_CON1_FIX6.md) para CON-1. La escena v4 admite una posición construida opcional con pivote local. Cada figura guarda valores independientes. El anclaje copia la construcción geométrica del punto de destino y conserva las transformaciones propias. No genera padres ni relaciones vivas. Se preservan las jerarquías anteriores, incluso los pivotes de procedencia incierta. Se mantienen las advertencias de pérdida de contactos de Fix5. Rigen el contrato de [formato](PROJECT_FORMAT.md), A-143 y A-148. A-149 implementada en Fix6 y validada en el [cierre posterior](CIERRE_CON1.md).

### [Cierre de CON-3](CIERRE_CON3.md)

A-148 sigue parcial. B01–B07 y B11 se aceptan en el alcance documentado, con B06 y B11 progresivos. B12 orienta el diagnóstico preliminar. No se fija exportación Dreamcast. B08–B10 se reservan para CON-8. La apariencia por instancia conserva identidad y fuente, con compatibilidad independiente por propiedad.

## Espacio multivista del editor · Cierre integrado

El [cierre de UI-01 y UI-01.1](CIERRE_UI01.md) acredita el espacio de trabajo del editor, U07 y la barra de superficies. La denominación de la etapa no implica completar la decisión homónima de interfaces de juego de A-135 ni todo A-148.
