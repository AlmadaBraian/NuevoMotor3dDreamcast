# Proyecto y formato de archivos

## 1. Propósito

Describir cómo se organiza un juego, cómo se identifican sus elementos y cómo se resuelven sus recursos. Los principios arquitectónicos están aprobados; este documento no constituye aún un esquema serializable cerrado.

## 2. Manifiesto

La especificación propone `project.enproject` como archivo raíz. Su extensión requiere aprobación. Conceptualmente contendría:

- `projectFormatVersion`, independiente de la versión del esquema del catálogo;
- UUID del proyecto;
- nombre y versión del juego;
- destinos declarados;
- escena inicial;
- directorios o ubicaciones lógicas de recursos;
- configuración general;
- catálogo/referencias de escenas; el catálogo declara su propio `catalogSchemaVersion`.

La forma física, obligatoriedad de campos, reglas de valores por defecto y mecanismo de almacenamiento del catálogo (JSON único, JSON por categorías, SQLite u opción híbrida) siguen pendientes. La escena inicial debería referenciar identidad estable, no depender solo de un nombre mutable.

## 3. Organización lógica sugerida

```text
EnlaceNocturno/
├── project.enproject
├── Scenes/
├── Assets/
│   ├── Models/       # Blender y formatos importados
│   ├── Textures/
│   ├── Sprites/
│   ├── Materials/
│   ├── Animations/
│   ├── Audio/
│   ├── Video/
│   └── Fonts/
├── Data/             # personajes, objetos, habilidades, enemigos
├── Scripts/
├── Exports/
└── Editor/           # layouts, preferencias, metadatos de autoría
```

La organización es orientativa. El código no deberá depender de rutas rígidas ni exigir que todos los proyectos reproduzcan exactamente estos directorios. La ubicación lógica del contenido debe resolverse desde el manifiesto o reglas de proyecto todavía por especificar.

## 4. Escenas y referencias

La especificación contempla archivos de escena independientes, sin fijar extensión ni formato. Cada escena tendrá identidad, nombre, configuración, entidades, jerarquía, referencias a recursos y configuración de ejecución. Los metadatos exclusivos del editor se separan semánticamente; su ubicación física está pendiente.

El catálogo es la autoridad lógica para resolver recursos internos y externos; toda referencia contiene contexto suficiente para identificar inequívocamente el catálogo responsable (A-62). Cada proyecto y catálogo tiene UUID persistente propio, con unicidad por clase (A-64/A-65). Un proyecto puede vincular uno o varios catálogos y cada catálogo puede usarse desde varios proyectos, sin catálogo principal obligatorio (A-66). La organización física y la serialización de esos vínculos siguen abiertas (P-38). Cada entrada representa un recurso con UUID único dentro del catálogo que lo administra (A-62), independiente del nombre, contenido, ubicación y representación física. La ruta o URI es ubicación, no identidad; no se fija aquí su representación física. Escenas, entidades y componentes mantienen referencias calificadas: tipo de objeto, catálogo responsable y UUID de recurso. Un UUID aislado no basta cuando hay varios catálogos; el contexto de resolución proviene de los vínculos explícitos del proyecto. Las referencias a subrecursos agregan `(parentResourceUuid, subresourceUuid)` y conservan el catálogo responsable del padre (A-67). Los localizadores físicos se mantienen separados de la identidad y no completan referencias por heurística. No se fija serialización concreta. A-68 distingue copia semántica, restauración, copia física, clonación, vinculación e importación; sus detalles operativos se mantienen abiertos en P-36–P-43. Un recurso puede tener uno o varios archivos asociados, con roles identificables y verificación individual de existencia, tamaño y SHA-256 cuando corresponda. Estos archivos son distintos de las dependencias hacia otros recursos, de las referencias desde escenas/componentes y de las relaciones informativas o de procedencia.

Las dependencias directas declaradas son autoritativas; las transitivas se calculan a partir de ellas. Cada dependencia puede indicar rol, obligatoriedad y, cuando aplique, plataforma de destino. Un recurso externo vinculado también tiene UUID propio; su ubicación de origen o actual no le da identidad. Un recurso derivado se describe por su procedencia/naturaleza, no como clase de almacenamiento.

Contrato conceptual (no esquema físico): `recurso(UUID) → tipo y metadatos conocidos + archivos asociados(rol, ubicación, tamaño, SHA-256 opcional) + dependencias directas(rol, obligatoriedad, destino opcional)`. Un manifiesto determinista opcional puede representar el conjunto de archivos asociados y sus roles; su hash no reemplaza los hashes individuales. La política/frecuencia de hashing y el formato definitivo del manifiesto siguen pendientes. No se repara ni reasigna automáticamente por nombre o hash; posibles vinculaciones se presentan al usuario para confirmación.

## 5. Identificadores

Proyecto, escena, entidad, recurso y catálogo tienen UUID estables aprobados (A-10/A-64/A-65). Conforme a A-60–A-65, cada clase tiene ámbito explícito: escena y entidad son únicas dentro del proyecto; recurso es único dentro del catálogo responsable. El UUID del proyecto es único dentro de la clase Proyecto (A-64); su formato y política operativa de generación/detección siguen abiertos (P-36). Un UUID coincidente entre clases distintas o entre proyectos/catálogos independientes no es por sí solo colisión. Copiar un proyecto independiente genera UUID nuevo para el proyecto y conserva inicialmente las identidades internas. Duplicar escena genera UUID nuevos para escena y entidades duplicadas (A-22/A-61); remapea solo referencias dirigidas a objetos duplicados mediante correspondencias explícitas y contextuales (A-63), mantiene recursos compartidos y referencias a entidades externas salvo instrucción contraria. Componentes no tienen UUID propio inicialmente: se identifican por tipo y propiedades dentro de la entidad. No se regeneran indiscriminadamente identidades. Copias, importaciones e integraciones remapean solo mediante correspondencias explícitas entre identidades tipadas, sus ámbitos y contextos de origen/destino (A-60/A-63). No se resuelven asociaciones por nombres, rutas, índices, hashes, contenido, similitud o localizadores técnicos. Evidencia insuficiente o ambigua deja el conflicto sin resolver y lo diagnostica; el procedimiento operativo sigue pendiente (P-02). El formato UUID sigue pendiente.

Los subrecursos se identifican por la identidad lógica compuesta `(parentResourceUuid, subresourceUuid)`; el UUID propio solo requiere unicidad dentro del recurso padre. El catálogo es autoridad y la identidad no depende de la representación técnica Blender, GLTF o GLB. Nombres, índices, rutas y referencias internas pueden ser localizadores contextualizados a una representación concreta, nunca identidad persistente. Escenas y componentes guardan la identidad lógica, no localizadores de Blender o GLTF.

El catálogo contempla un registro de correspondencias como parte normal de la identidad. Una identidad lógica puede tener varias representaciones técnicas, una representación puede derivar de varias identidades y puede no existir contraparte directa. Las correspondencias y la evidencia que las justifica deben poder persistirse. Custom Properties y `extras` son transportes condicionados: UUID recuperados se validan por formato, ámbito, unicidad y procedencia; la ausencia no autoriza a inventar una asociación. Las colisiones se determinan dentro de clase y ámbito; UUID iguales en clases distintas no son por sí mismos colisión (A-60). UUID repetidos dentro del mismo ámbito producen diagnóstico; no se resuelven por localizadores o similitud (A-63). Los estados deben distinguir, como mínimo, identidad embebida y verificada, recuperada por correspondencia, asignada localmente, confirmada por usuario, duplicada, ambigua y perdida/no verificable.

La evidencia puede incluir procedencia, herramienta/versión, representación inspeccionada, localizadores contextualizados, huella, fundamento de asociación y conflictos. Un hash no demuestra equivalencia semántica. El catálogo debe poder registrar linaje de copias, divisiones, fusiones, reemplazos y transformaciones estructurales; retener UUID no demuestra continuidad semántica. La política de continuidad sigue abierta. Consumidores de Actions, Images, Materials u otros recursos no se confunden con la identidad de lo consumido, y un recurso puede tener varios consumidores.

Estas son categorías conceptuales, no un esquema serializable: identidad lógica autoritativa; representaciones técnicas; archivos asociados que componen un recurso; dependencias hacia recursos independientes; metadatos autoritativos; datos derivados/cachés; y evidencia/linaje. No se fijan nombres definitivos de campos ni estructuras JSON/SQLite para identidades, vínculos ni referencias calificadas. La persistencia conceptual de vínculos múltiples está aprobada (A-66); su representación y localizadores siguen abiertos (P-38). La visibilidad de nodos, samplers, canales, primitives, accessors u otros detalles técnicos como subrecursos requiere decisión explícita.

Los recursos externos pueden permanecer vinculados o copiarse dentro del proyecto para convertirse en internos; su UUID permanece independiente de la ubicación. Se recomienda la copia para recursos que forman parte del juego. La disponibilidad no equivale al tipo de almacenamiento.

### Identidad y referencias de nodos, mallas, skins y animación

La identidad de una definición importada se distingue de la identidad de una instancia colocada en una escena. Cuando un nodo de recurso requiera identidad persistente o visibilidad como subrecurso, su identidad lógica se expresa dentro de su recurso padre mediante `(parentResourceUuid, subresourceUuid)`. La identidad de una entidad/instancia de escena sigue las reglas de UUID de entidad del proyecto. Un nodo de definición no se convierte por ello automáticamente en entidad ni en subrecurso visible.

Las relaciones conceptuales conectan instancias de malla con `MeshResource`; un `SkinBinding` con la instancia de malla, el `SkeletonResource` aplicable, los nodos que cumplen roles de joint y las inverse-bind matrices propias de ese binding; y `AnimationClipResource` con targets admitidos. Un personaje puede referenciar múltiples instancias de malla y bindings. El joint es un rol de un nodo en una skin, no un tipo universal de nodo. No se fija una estructura física para estas relaciones.

La jerarquía completa de nodos importada se conserva y sirve de fuente para evaluar transformaciones. Identidades de nodos y targets no dependen de nombres, rutas jerárquicas ni índices de arrays. Los localizadores de Blender/glTF/GLB sólo valen en el contexto de su representación inspeccionada, según el contrato de correspondencias del catálogo. Copias, divisiones, fusiones y reimportaciones conservan las reglas aprobadas de colisión, evidencia y linaje; este documento no decide continuidad semántica automática.

Los recursos importados de malla, esqueleto y animación son compartibles e inmutables; la instancia mantiene su estado mutable de reproducción, pose y deformación. Las curvas conservan `STEP`, `LINEAR` y `CUBICSPLINE` al importar, o se registra explícitamente cualquier conversión. Identidad de recursos/subrecursos y compatibilidad con un importador, exportador o destino son dimensiones separadas.

Una entidad de escena puede contener una referencia conceptual a una `ImportedHierarchyInstance` explícita, independiente de la entidad, del recurso importado y de los `NodeDefinition`. Si requiere identidad persistente y cuál sería su ámbito siguen pendientes (P-28); A-51 no implica UUID. La representación física y sus referencias quedan abiertas; no se deriva una entidad de escena por cada nodo. Una misma definición puede alimentar varias instancias con estado mutable independiente. Se distingue el grafo persistente de `NodeDefinition` del `NodeInstance` resuelto en el contexto de una instancia concreta, sin asignar aquí UUID o esquema adicional a este último. También están pendientes las condiciones de identidad persistente de `NodeDefinition`, y la identidad/ámbito de `SkinDefinition` y `SkinBinding` (P-29–P-31).

La transformación propia de la entidad y la contribución de transformación de la raíz importada se conservan separadas y participan en la evaluación final. No se fija el orden ni la fórmula de composición, espacios intermedios, política de escalas/rotaciones ni comportamiento ante reparentado.

Los canales de `AnimationClipResource` refieren la identidad persistente de los nodos de definición, no una instancia ni un índice de array. La resolución a `NodeInstance` ocurre en el contexto de la `ImportedHierarchyInstance` a la que se aplica el clip; identidad del target, resolución contextual y estado mutable de reproducción/pose son conceptos distintos. Usar el clip con otra definición requiere asociación explícita y verificable, con procedencia y evidencia; nombres, índices, rutas y similitudes superficiales no bastan. Targets perdidos, duplicados o ambiguos generan diagnósticos y no se reasignan automáticamente. Nodos auxiliares también pueden ser targets.

`SkinDefinition` es el contexto que determina los roles joint, distinto de `SkeletonResource`, `SkinBinding` e `ImportedHierarchyInstance`. Cada rol tiene identidad conceptual `(SkinDefinitionIdentity, NodeDefinitionIdentity)` y no UUID propio; un mismo nodo puede tener roles distintos según la definición o ser auxiliar en otro contexto. El `SkinBinding` referencia los roles correspondientes y conserva sus propias inverse-bind matrices. Los índices solo localizan datos en una representación técnica. Ninguna de estas relaciones implica un esquema serializable, formato binario o algoritmo de skinning aprobado.

Este contrato es conceptual: no decide nombres de campos, esquema JSON, serialización de jerarquías, bindings o curvas, ni estructuras binarias. Convenciones de matrices, composición, fórmula de skinning, blending, looping, retargeting, límites de arrays y cobertura de herramientas siguen pendientes conforme a [Decisiones técnicas](TECHNICAL_DECISIONS.md).

## 6. Persistencia y versionado

JSON sigue siendo candidato para manifiestos, escenas, catálogo y configuraciones legibles, no una decisión aprobada. `projectFormatVersion` y `catalogSchemaVersion` evolucionan independientemente. No se agrega por defecto una versión individual por recurso; versiones específicas por familias se incorporarán solo si una necesidad técnica lo justifica. El formato de autoría se distingue del formato intermedio y del paquete de runtime. Los componentes, campos, recursos y datos anidados desconocidos deben preservarse. Si no puede garantizarse la preservación durante escritura, esa escritura se bloquea; un proyecto/catálogo de versión futura que no pueda escribirse con seguridad se abre en solo lectura cuando sea posible.

Las migraciones son explícitas, encadenadas, deterministas y validadas: comprueban origen, resultado e integridad de referencias. Abrir no migra ni guarda automáticamente. El mecanismo de almacenamiento del catálogo permanece sin elegir.

Antes de implementación deben definirse:

- versión de esquema por tipo de documento;
- migraciones compatibles y política para versiones futuras/desconocidas;
- tratamiento de campos desconocidos para preservar datos de extensiones;
- diagnóstico con ubicación/campo y recuperación ante archivos inválidos;
- escritura atómica o recuperación ante interrupción;
- codificación, orden, números, precisión y reglas de valores por defecto.

## 7. Metadatos del editor

Layouts, selección, preferencias, cámaras de viewport y estado de herramientas son autoría y no datos de ejecución. La separación semántica está aprobada; falta decidir si viven en `Editor/`, junto a cada escena en un documento complementario, o en configuración de usuario. Las cámaras de edición y de juego deben tener identidades/roles distinguibles para que no se confundan en carga y exportación.

## 8. Diagnóstico de recursos

El sistema deberá distinguir almacenamiento (interno/externo vinculado), disponibilidad (disponible/ausente/inaccesible), integridad (verificada/modificada/desconocida/pendiente), validación (válida/inválida/pendiente), compatibilidad evaluada por destino y operación recuperable activa. Los recursos derivados se describen por procedencia y naturaleza. Referencias incompletas, dependencias ausentes y posibles recursos sin uso son diagnósticos del grafo cuando corresponda, no estados absolutos del recurso. El sistema detecta referencias rotas, dependencias ausentes, ciclos relevantes, recursos compartidos, posibles recursos sin uso, hashes modificados y formatos incompatibles. Los ciclos se evalúan según semántica de dependencia; no todo ciclo es inválido. Un duplicado de contenido no implica fusión automática; cualquier fusión requiere confirmación e informe.

Para ello siguen pendientes detalles de:

- catálogo/escaneo y regla de inclusión/exclusión;
- reglas para detectar inconsistencias de UUID, ubicación y hash; las fusiones por contenido siempre requieren confirmación;
- alcance de “no utilizado” (escenas habilitadas, referencias indirectas, scripts/eventos);
- política de rutas externas y symlinks;
- estados de importación y caché derivados;
- gravedad de incompatibilidad según el destino.

Las consultas no modifican datos autoritativos; resultados calculados o cacheados se identifican como derivados y señalan cuándo no pudieron verificarse. Antes de exportar a Dreamcast se identifican recursos raíz, se resuelven sus UUID y el cierre transitivo de dependencias, se resuelven o incorporan externos, y se verifican existencia, integridad, formato y capacidades del destino. Después de conversiones se genera un manifiesto para runtime y se comprueba que el paquete esté completo. Dependencias obligatorias ausentes o conversiones fallidas invalidan el paquete. El catálogo es de autoría y no se consume directamente en runtime.

Las operaciones multiarchivo/catálogo requieren staging y journal persistente con operación, recursos, ubicaciones anteriores/nuevas, archivos, tamaños y hashes esperados, etapas, publicación y diagnósticos/decisiones. Se valida antes de publicar, se conserva snapshot recuperable al reemplazar y solo se completa con catálogo/archivos consistentes. La recuperación automática se limita a resultados inequívocos; de otro modo se requiere decisión del usuario. Antes de eliminar se analizan referencias y dependencias directas e indirectas; se bloquea o requiere resolución explícita.

## 9. Compatibilidad de recursos y DMS

Los modelos pueden originarse en Blender, pero formato intermedio y pipeline quedan pendientes. No debe asumirse que el conversor DMS actual soporta esqueletos, skinning, clips, jerarquías de huesos o reproducción en Dreamcast. Esas capacidades requieren inspección técnica y pruebas con archivos de muestra, conversión y validación en el destino. Ver [Decisiones técnicas](TECHNICAL_DECISIONS.md).

