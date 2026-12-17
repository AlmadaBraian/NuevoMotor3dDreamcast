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

## Aspectos pendientes

Los siguientes puntos no están aprobados ni se deben inferir de los principios anteriores:

| ID | Tema pendiente | Qué falta definir |
|---|---|---|
| P-01 | Reglas operativas del catálogo y referencias. | Especificar formato/esquema, reconstrucción y consistencia del catálogo, y comportamiento al mover/renombrar recursos; las políticas de identidad y confirmación aprobadas no se reabren. |
| P-02 | Procedimiento de remapeo contextual al copiar, importar e integrar. | A-60–A-63 fijan correspondencias tipadas/contextuales, referencias afectadas y diagnóstico sin resolución automática ante ambigüedad. Siguen pendientes el procedimiento operativo, alcance transaccional y experiencia de resolución explícita. |
| P-03 | Representación matemática definitiva de Transform y matrices. | Definir espacios, convenciones, pivotes, escalas y orden de composición. A-41 fija la fuente jerárquica, no estas convenciones. |
| P-04 | Reglas completas de reparentado. | Definir preservación de transformaciones y manejo de cambios de padre. |
| P-05 | Formato de autoría definitivo y migraciones. | Seleccionar formato, versionado y estrategia de evolución. |
| P-06 | Ubicación física definitiva de los metadatos. | Definir almacenamiento por proyecto, escena o usuario. |
| P-07 | Catálogo inicial y dependencias de componentes. | Definir alcance y restricciones de primera versión. |
| P-08 | Composición y renderizado 2D/3D en PVR. | Investigar y definir comportamiento del destino. |
| P-09 | Formato de intercambio e importación desde Blender/glTF/GLB. | Validar cobertura del pipeline, jerarquías, identidad/correspondencias, bindings, targets y conversiones; A-41–A-55 fijan contratos semánticos sin afirmar soporte de herramientas. |
| P-10 | Compatibilidad real de DMS con esqueletos y animaciones. | Requiere evidencia técnica y pruebas en destino. |
| P-11 | Skinning en tiempo real frente a animación precalculada. | Evaluar capacidades y presupuesto Dreamcast; no fijar estrategia sin fixtures y mediciones. |
| P-12 | Capacidades exactas de OpenGL y KGL/PVR. | Inventariar capacidades por plataforma. |
| P-13 | Formato binario de exportación Dreamcast. | Definir junto con runtime y requisitos de destino. |
| P-14 | Sistema de física y resolución de colisiones. | Definir comportamiento y alcance. |
| P-15 | Cobertura y reconciliación de identidad en importación. | El contrato lógico y la necesidad de correspondencias están aprobados. Ampliar pruebas con operaciones estructurales, terceros y versiones adicionales; definir cómo validar y reconciliar sin automatismos no aprobados. |
| P-16 | Mecanismo físico del catálogo. | Evaluar JSON único, JSON por categorías, SQLite o alternativa híbrida; ninguna opción está aprobada. |
| P-17 | Esquema físico de correspondencias/auxiliares y manifiesto de recursos compuestos. | Persistir correspondencias y evidencia es requisito conceptual; definir su estructura solo tras validar necesidades. El manifiesto determinista es opcional y su formato sigue abierto. |
| P-18 | Política de integridad. | Determinar frecuencia/costo de verificación de SHA-256 y rendimiento en catálogos grandes. |
| P-19 | Concurrencia y colaboración Git. | Evaluar conflictos y estrategia para cambios simultáneos. |
| P-20 | Pipeline completo de exportación Dreamcast. | Determinar importadores, conversiones, manifiesto final y validación contra runtime; DMS no se presume suficiente. |
| P-21 | Evaluación matemática de transformaciones y skinning. | Validar espacios, convenciones y fórmulas candidatas con fixtures. La fórmula `D_j(t) = inverse(G_m(t)) * G_j(t) * IBM_j` es una hipótesis de investigación, no un contrato aprobado. |
| P-22 | Cobertura de curvas y modos de interpolación en importadores/exportadores. | Verificar preservación de tiempos, valores y tangentes para `STEP`, `LINEAR` y `CUBICSPLINE`, y que toda conversión se informe. |
| P-23 | Capacidad y costo Dreamcast de deformación. | Medir joints, influencias, vértices, memoria, normales/tangentes y rendimiento SH-4; no hay límites aprobados. |
| P-24 | Representación física de instancias de jerarquía importada y posible selección de subárboles. | Definir almacenamiento y validar si se admiten subárboles parciales, sin alterar la identidad independiente establecida por A-51. |
| P-25 | Evaluación matemática de las contribuciones de transformación de entidad y raíz importada. | Definir fórmula, orden, espacios, escalas/rotaciones y casos de reparentado con pruebas; A-52 exige conservar ambas contribuciones sin fijar esas reglas. |
| P-26 | Resolución de targets y compatibilidad entre clips y definiciones distintas. | Validar correspondencias explícitas con procedencia/evidencia y diagnósticos de targets perdidos, duplicados o ambiguos; no inferir por nombre/índice ni fijar algoritmo universal. |
| P-27 | Pipeline de `SkinDefinition`, roles de joint y `SkinBinding`. | Validar correspondencias de roles y datos del binding; definir formatos y algoritmos solo tras pruebas. Las inverse-bind matrices pertenecen al binding concreto. |
| P-28 | Identidad y ámbito de `ImportedHierarchyInstance`. | Determinar si requiere identidad persistente y, solo si corresponde, su ámbito; A-51 establece independencia conceptual, no UUID ni ámbito. |
| P-29 | Condiciones de identidad persistente de `NodeDefinition`. | Determinar cuándo requiere identidad persistente y su relación con subrecursos; no asignar UUID ni ámbito por analogía. |
| P-30 | Identidad de `SkinDefinition`. | Determinar si tiene identidad persistente y ámbito; la identidad conceptual del rol joint de A-55 no resuelve esta cuestión. |
| P-31 | Identidad de `SkinBinding`. | Determinar si tiene identidad persistente y ámbito; A-43/A-48 definen función y datos, no UUID propio. |
| P-36 | Política operativa para UUID de proyecto. | Definir generación y detección de duplicados, alcance de la comprobación y tratamiento de carpetas duplicadas abiertas simultáneamente; A-64 fija clase/ámbito y prohíbe reasignación automática sin resolver la intención. Integra el ámbito antes registrado en P-35. |
| P-37 | Política operativa para UUID de catálogo. | Definir generación, detección y resolución de conflictos entre autoridades, incluida restauración, clonación y réplicas; A-65 fija identidad/clase y semántica base, pero no estos mecanismos. Integra P-32. |
| P-38 | Persistencia y localización de vínculos proyecto-catálogo. | Especificar persistencia de bindings explícitos múltiples, roles opcionales y localizadores separados de identidad; A-66 aprueba multiplicidad sin catálogo principal obligatorio. Integra P-33 y los aspectos de organización/compartición física de P-34 que siguen abiertos. |
| P-39 | Diagnóstico y recuperación de catálogos ausentes, inaccesibles o con identidad duplicada. | Definir recuperación de localizadores y diagnóstico sin alterar identidad ni resolver por heurísticas; no implica recuperación automática aprobada. |
| P-40 | Actualización frente a fork al reemplazar un catálogo por una versión más reciente. | Definir cómo distinguir continuidad de autoridad y clonación independiente sin inferirla por ubicación, nombre o contenido. |
| P-41 | Transacción e historial de importaciones y actualización de referencias. | Especificar límites transaccionales, historial y recuperación al importar recursos/proyectos y actualizar solo referencias afectadas conforme a A-63/A-68. |
| P-42 | Concurrencia, autoridad de escritura y sincronización de catálogos editables múltiples. | Definir si se admiten copias editables, cómo se establece autoridad y si/cuándo existe sincronización o replicación; A-65/A-66 no fijan estas políticas. |
| P-43 | Migración de referencias UUID-only al modelo calificado. | Definir migración concreta para referencias actuales que solo contienen UUID de recurso, recuperando contexto de catálogo sin búsquedas implícitas ni reasignación silenciosa, conforme a A-67. |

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
8. **Almacenamiento del catálogo:** la interfaz y semántica lógica están aprobadas; el medio físico, esquema, auxiliares, concurrencia y costos siguen abiertos.
9. **Estados:** disponibilidad, integridad, validación, compatibilidad y operación son dimensiones diferentes; diagnósticos de referencias/dependencias pertenecen al grafo. No condensarlos en un estado único.
10. **Preservación y operaciones:** las escrituras que pierdan datos desconocidos se bloquean; las operaciones multiarchivo usan journal/staging y no se publican parcialmente.
11. **Nodos, mallas, skins y animación:** A-41–A-55 son decisiones aprobadas. La implementación, cobertura de herramientas, correspondencias de compatibilidad y validación matemática/rendimiento continúan pendientes; consultar P-03, P-09–P-13 y P-21–P-27. Blending, retargeting, looping y múltiples reproductores no están definidos.

12. **Ámbitos e identidades pendientes:** A-60–A-68 fijan ámbitos de escena, entidad, recurso, proyecto y catálogo, vínculos múltiples y contexto de referencias. Siguen pendientes las identidades aún sin contrato persistente (P-28–P-31) y los mecanismos operativos de generación, detección, localización, concurrencia, importación y migración (P-36–P-43).

## Riesgos técnicos prioritarios

- Diseñar primero para OpenGL y descubrir tarde que los assets o efectos exceden PVR/Dreamcast.
- Elegir un formato intermedio que pierda jerarquía, rig, animaciones o referencias.
- Confundir identidad con ubicación puede romper referencias al mover recursos; el catálogo debe resolver ubicaciones cambiantes mediante UUID.
- Permitir estados arbitrarios de componentes que el runtime no sabe validar ni ejecutar.
- Duplicar semánticas entre Transform, cámara de edición/juego y datos de escena.
- Crear formatos de autoría difíciles de migrar antes de estabilizar el esquema.

## Próximos trabajos de definición antes de implementar

1. Resolver el formato de autoría y migraciones, junto con el tratamiento de datos desconocidos.
2. Especificar interfaz lógica del catálogo, referencias, esquema y adaptador de almacenamiento tras investigar opciones; mantener independientes formato de proyecto y esquema de catálogo.
3. Diseñar validación/resolución de referencias, política de hashes y recursos externos, importación con colisiones, journal/staging y recuperación.
4. Definir catálogo y dependencias de componentes, y ubicación física de metadatos.
5. Ampliar pruebas Blender/GLTF/GLB de identidad y reconciliación; investigar DMS, OpenGL, KGL/PVR, animación y composición 2D/3D.
6. Definir física y colisiones, y el formato/pipeline de exportación Dreamcast con base en capacidades verificadas.

