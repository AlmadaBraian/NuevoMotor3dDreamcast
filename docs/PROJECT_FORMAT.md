# Proyecto y formato de archivos

## 1. Propósito

Describir cómo se organiza un juego, cómo se identifican sus elementos y cómo se resuelven sus recursos. Los principios arquitectónicos están aprobados; este documento no constituye aún un esquema serializable cerrado.

## 2. Manifiesto

El proyecto tendrá un manifiesto JSON versionado (PE-01). `project.enproject` es un nombre ilustrativo. El siguiente inventario orienta el diseño del manifiesto.

- `projectFormatVersion`, independiente de la versión del esquema del catálogo;
- UUID del proyecto;
- nombre y versión del juego;
- destinos declarados;
- escena inicial;
- directorios o ubicaciones lógicas de recursos;
- configuración general;
- referencias a escenas y vínculos explícitos a catálogos, cada uno con su propio `catalogSchemaVersion`.

El [contrato de persistencia](#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) establece la división en documentos. Quedan abiertos los nombres y extensiones, los campos concretos, su obligatoriedad y las reglas de valores predeterminados. La escena inicial debería referenciar una identidad estable.

El modelo lógico contempla recursos reutilizables de habilidad, configuraciones globales de proyecto y estado de aprendizaje/progreso por instancia de personaje (A-119–A-131). El formato no está cerrado: debe distinguir definición compartida de estado propio, configuración global vinculada de excepciones, así como habilidades conocidas, elegibles para aprender, registradas en la tienda, temporalmente bloqueadas, habilitadas por contexto y automáticas. Esta distinción no prescribe campos ni serialización; véanse P-78–P-88.

## 3. Organización lógica sugerida

El ejemplo ilustra un proyecto con un catálogo interno y otro externo. Cada raíz delimita una autoridad. Los rótulos describen funciones y las flechas indican vínculos lógicos. La distribución de carpetas y los nombres quedan abiertos.

```text
Raíz del proyecto
├── Manifiesto del proyecto ──► catálogos vinculados por UUID
├── Documentos de escena
└── Raíz de un catálogo interno
    ├── Manifiesto de catálogo
    ├── Documentos de recurso
    └── Originales y dependencias

Raíz de un catálogo externo
├── Manifiesto de catálogo
├── Documentos de recurso
└── Originales y dependencias
```

También se admiten configuraciones solo internas o solo externas. La [organización física de PE-04](#pe-04-organización-física) separa los datos autoritativos de las cachés, los temporales y las exportaciones.

## 4. Escenas y referencias

Cada escena tendrá un documento JSON versionado con identidad, nombre, configuración, entidades, jerarquía, referencias a recursos y configuración de ejecución. La ubicación de los metadatos exclusivos de edición sigue abierta. Ver [persistencia de escenas](SCENE_MODEL.md#persistencia-de-escenas).

El vínculo al catálogo persiste incluso sin localizadores. La resolución verifica el UUID declarado en cada ubicación candidata. Una identidad ilegible deja el resultado indeterminado. Los estados de resolución son independientes de la integridad, compatibilidad y disponibilidad operativa (A-69 a A-76). La representación concreta y el tratamiento de múltiples candidatos siguen pendientes en P-38 y P-39.

El catálogo es la autoridad lógica para resolver recursos internos y externos; toda referencia contiene contexto suficiente para identificar inequívocamente el catálogo responsable (A-62). Cada proyecto y catálogo tiene UUID persistente propio, con unicidad por clase (A-64/A-65). Un proyecto puede vincular uno o varios catálogos y cada catálogo puede usarse desde varios proyectos, sin catálogo principal obligatorio (A-66). Cada entrada representa un recurso con UUID único dentro del catálogo que lo administra (A-62), independiente del nombre, contenido, ubicación y representación física. La ruta o URI es ubicación, no identidad; no se fija aquí su representación física. Escenas, entidades y componentes mantienen referencias calificadas: tipo de objeto, catálogo responsable y UUID de recurso. Un UUID aislado no basta cuando hay varios catálogos; el contexto de resolución proviene de los vínculos explícitos del proyecto. Las referencias a subrecursos agregan `(parentResourceUuid, subresourceUuid)` y conservan el catálogo responsable del padre (A-67). Los localizadores físicos se mantienen separados de la identidad y no completan referencias por heurística. No se fija serialización concreta. A-68 distingue copia semántica, restauración, copia física, clonación, vinculación e importación; sus detalles operativos se mantienen abiertos en P-36–P-43. Un recurso puede tener uno o varios archivos asociados, con roles identificables y verificación individual de existencia, tamaño y SHA-256 cuando corresponda. Estos archivos son distintos de las dependencias hacia otros recursos, de las referencias desde escenas/componentes y de las relaciones informativas o de procedencia.

Las dependencias directas declaradas son autoritativas; las transitivas se calculan a partir de ellas. Cada dependencia puede indicar rol, obligatoriedad y, cuando aplique, plataforma de destino. Un recurso externo vinculado también tiene UUID propio; su ubicación de origen o actual no le da identidad. Un recurso derivado se describe por su procedencia/naturaleza, no como clase de almacenamiento.

Contrato conceptual (no esquema físico): `recurso(UUID) → tipo y metadatos conocidos + archivos asociados(rol, ubicación, tamaño, SHA-256 opcional) + dependencias directas(rol, obligatoriedad, destino opcional)`. Un manifiesto determinista opcional puede representar el conjunto de archivos asociados y sus roles; su hash no reemplaza los hashes individuales. La política/frecuencia de hashing y el formato definitivo del manifiesto siguen pendientes. No se repara ni reasigna automáticamente por nombre o hash; posibles vinculaciones se presentan al usuario para confirmación.

## 5. Identificadores

Proyecto, escena, entidad, recurso y catálogo tienen UUID estables aprobados (A-10/A-64/A-65). Conforme a A-60–A-65, cada clase tiene ámbito explícito: escena y entidad son únicas dentro del proyecto; recurso es único dentro del catálogo responsable. El UUID del proyecto es único dentro de la clase Proyecto (A-64); su formato y política operativa de generación/detección siguen abiertos (P-36). Un UUID coincidente entre clases distintas o entre proyectos/catálogos independientes no es por sí solo colisión. Copiar un proyecto independiente genera UUID nuevo para el proyecto y conserva inicialmente las identidades internas. Duplicar escena genera UUID nuevos para escena y entidades duplicadas (A-22/A-61); remapea solo referencias dirigidas a objetos duplicados mediante correspondencias explícitas y contextuales (A-63), mantiene recursos compartidos y referencias a entidades externas salvo instrucción contraria. Componentes no tienen UUID propio inicialmente: se identifican por tipo y propiedades dentro de la entidad. No se regeneran indiscriminadamente identidades. Copias, importaciones e integraciones remapean solo mediante correspondencias explícitas entre identidades tipadas, sus ámbitos y contextos de origen/destino (A-60/A-63). No se resuelven asociaciones por nombres, rutas, índices, hashes, contenido, similitud o localizadores técnicos. Evidencia insuficiente o ambigua deja el conflicto sin resolver y lo diagnostica; el procedimiento operativo sigue pendiente (P-02). El formato UUID sigue pendiente.

Los subrecursos se identifican por la identidad lógica compuesta `(parentResourceUuid, subresourceUuid)`; el UUID propio solo requiere unicidad dentro del recurso padre. El catálogo es autoridad y la identidad no depende de la representación técnica Blender, GLTF o GLB. Nombres, índices, rutas y referencias internas pueden ser localizadores contextualizados a una representación concreta, nunca identidad persistente. Escenas y componentes guardan la identidad lógica, no localizadores de Blender o GLTF.

El catálogo contempla un registro de correspondencias como parte normal de la identidad. Una identidad lógica puede tener varias representaciones técnicas, una representación puede derivar de varias identidades y puede no existir contraparte directa. Las tablas de correspondencias y la evidencia que las justifica se conservarán permanentemente (PE-06). Custom Properties y `extras` son transportes condicionados: UUID recuperados se validan por formato, ámbito, unicidad y procedencia; la ausencia no autoriza a inventar una asociación. Las colisiones se determinan dentro de clase y ámbito; UUID iguales en clases distintas no son por sí mismos colisión (A-60). UUID repetidos dentro del mismo ámbito producen diagnóstico; no se resuelven por localizadores o similitud (A-63). Los estados deben distinguir, como mínimo, identidad embebida y verificada, recuperada por correspondencia, asignada localmente, confirmada por usuario, duplicada, ambigua y perdida/no verificable.

La evidencia puede incluir procedencia, herramienta/versión, representación inspeccionada, localizadores contextualizados, huella, fundamento de asociación y conflictos. Un hash no demuestra equivalencia semántica. El catálogo debe poder registrar linaje de copias, divisiones, fusiones, reemplazos y transformaciones estructurales; retener UUID no demuestra continuidad semántica. La política de continuidad sigue abierta. Consumidores de Actions, Images, Materials u otros recursos no se confunden con la identidad de lo consumido, y un recurso puede tener varios consumidores.

Estas categorías lógicas no fijan campos ni estructuras JSON. La visibilidad de nodos, samplers, canales, primitives, accessors u otros detalles técnicos como subrecursos requiere decisión explícita.

A-24 contempla recursos vinculados y copiados. PE-03 delimita la importación inicial con copia en el catálogo. Vincular un catálogo externo y vincular directamente archivos de origen son operaciones distintas.

### Identidad y referencias de nodos, mallas, skins y animación

Cada `NodeDefinition` de un modelo importado tendrá identidad persistente (PE-06). Para los nodos de recurso rige la identidad lógica compuesta `(parentResourceUuid, subresourceUuid)` con contexto de catálogo. La identidad del nodo es independiente de la entidad que usa el modelo y de la instancia de la jerarquía. Su persistencia no exige mostrar una ficha por nodo.

Las relaciones conceptuales conectan instancias de malla con `MeshResource`; un `SkinBinding` con la instancia de malla, el `SkeletonResource` aplicable, los nodos que cumplen roles de joint y las inverse-bind matrices propias de ese binding; y `AnimationClipResource` con targets admitidos. Un personaje puede referenciar múltiples instancias de malla y bindings. El joint es un rol de un nodo en una skin, no un tipo universal de nodo. No se fija una estructura física para estas relaciones.

La jerarquía completa de nodos importada se conserva y sirve de fuente para evaluar transformaciones. Identidades de nodos y targets no dependen de nombres, rutas jerárquicas ni índices de arrays. Los localizadores de Blender/glTF/GLB sólo valen en el contexto de su representación inspeccionada, según el contrato de correspondencias del catálogo. Copias, divisiones, fusiones y reimportaciones conservan las reglas aprobadas de colisión, evidencia y linaje; este documento no decide continuidad semántica automática.

Los recursos importados de malla, esqueleto y animación son compartibles e inmutables; la instancia mantiene su estado mutable de reproducción, pose y deformación. Las curvas conservan `STEP`, `LINEAR` y `CUBICSPLINE` al importar, o se registra explícitamente cualquier conversión. Identidad de recursos/subrecursos y compatibilidad con un importador, exportador o destino son dimensiones separadas.

Una entidad de escena puede contener una referencia conceptual a una `ImportedHierarchyInstance` explícita, independiente de la entidad, del recurso importado y de los `NodeDefinition`. Si requiere identidad persistente y cuál sería su ámbito siguen pendientes (P-28); A-51 no implica UUID. La representación física y sus referencias quedan abiertas; no se deriva una entidad de escena por cada nodo. Una misma definición puede alimentar varias instancias con estado mutable independiente. Se distingue el grafo persistente de `NodeDefinition` del `NodeInstance` resuelto en el contexto de una instancia concreta, sin asignar aquí UUID o esquema adicional a este último. P-29 conserva los detalles de representación y correspondencia de nodos. La identidad y el ámbito de `SkinDefinition` y `SkinBinding` siguen en P-30 y P-31.

La transformación propia de la entidad y la contribución de transformación de la raíz importada se conservan separadas y participan en la evaluación final. No se fija el orden ni la fórmula de composición, espacios intermedios, política de escalas/rotaciones ni comportamiento ante reparentado.

Los canales de `AnimationClipResource` refieren la identidad persistente de los nodos de definición, no una instancia ni un índice de array. La resolución a `NodeInstance` ocurre en el contexto de la `ImportedHierarchyInstance` a la que se aplica el clip; identidad del target, resolución contextual y estado mutable de reproducción/pose son conceptos distintos. Usar el clip con otra definición requiere asociación explícita y verificable, con procedencia y evidencia; nombres, índices, rutas y similitudes superficiales no bastan. Targets perdidos, duplicados o ambiguos generan diagnósticos y no se reasignan automáticamente. Nodos auxiliares también pueden ser targets.

`SkinDefinition` es el contexto que determina los roles joint, distinto de `SkeletonResource`, `SkinBinding` e `ImportedHierarchyInstance`. Cada rol tiene identidad conceptual `(SkinDefinitionIdentity, NodeDefinitionIdentity)` y no UUID propio; un mismo nodo puede tener roles distintos según la definición o ser auxiliar en otro contexto. El `SkinBinding` referencia los roles correspondientes y conserva sus propias inverse-bind matrices. Los índices solo localizan datos en una representación técnica. Ninguna de estas relaciones implica un esquema serializable, formato binario o algoritmo de skinning aprobado.

Este contrato es conceptual: no decide nombres de campos, esquema JSON, serialización de jerarquías, bindings o curvas, ni estructuras binarias. Convenciones de matrices, composición, fórmula de skinning, blending, looping, retargeting, límites de arrays y cobertura de herramientas siguen pendientes conforme a [Decisiones técnicas](TECHNICAL_DECISIONS.md).

## 6. Persistencia y versionado

El [contrato de A-138](#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) se aplica a la autoría de proyectos, escenas, catálogos y recursos. `projectFormatVersion` y `catalogSchemaVersion` evolucionan independientemente (A-35). Cada documento de recurso indica la versión del formato de su **tipo de documento**. Esto no atribuye un esquema individual a cada recurso. Una versión específica de familia requiere justificación técnica.

La versión del formato permite interpretar la estructura. La versión del editor identifica la herramienta. La revisión del contenido distingue estados de los datos. Los historiales de contenido previstos para los sistemas de juego y el guardado de partidas conservan sus propios contratos.

## 7. Metadatos del editor

La [clasificación de PE-07](#pe-07-estado-del-editor) determina qué cambios se comparten y qué documentos se marcan como modificados. Las cámaras de juego y las de edición conservan roles distinguibles en carga y exportación. La ubicación física de los metadatos sigue pendiente en P-06.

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

### Importación y composición de escenas

La operación de importación declara su alcance: recurso individual, conjunto de recursos o escena completa. Antes de modificar proyecto o catálogo se inspecciona el origen en lectura y se clasifican sus elementos, relaciones, identidades recuperables, limitaciones y dependencias. En Blender/GLTF/GLB se consideran según corresponda escenas, nodos, mallas, materiales, imágenes, skins, animaciones y extensiones. Inspeccionar no obliga a registrar cada elemento como recurso independiente. Reconocer un recurso existente no autoriza actualizarlo ni reemplazarlo; dependencias relevantes se evalúan antes de publicar (A-97–A-101). La política de conversiones, importación parcial, actualización de recursos y tratamiento definitivo de elementos desconocidos permanece abierta.

La composición visual de escenarios 3D es una capacidad de autoría: una biblioteca de recursos reutilizables alimenta instancias colocadas en escenas, con transformaciones y organización propias por instancia. La composición pertenece a los datos de autoría de escena y debe poder reabrirse para edición. PE-01 establece el documento de escena y P-24 mantiene abierto el esquema de las instancias. Importar un recurso al catálogo, crear una instancia, colocarla y editar la composición son operaciones diferentes.


## Integridad, compatibilidad y escritura

### Diagnósticos y resultados de validación (A-77–A-84)

El formato conceptual permite diagnósticos localizados para catálogos, proyectos, escenas, entidades, componentes, recursos, subrecursos, importadores y exportadores. Un diagnóstico describe su objetivo y alcance sin modificarlo ni poseer sus datos. Puede comunicar identidad de ocurrencia, código, severidad, origen, descripción, causa técnica, consecuencia, contexto y acciones seguras disponibles. Severidad e impacto operativo se mantienen separados: el impacto depende de operaciones y dependencias afectadas, y se informa qué operaciones siguen disponibles (A-76–A-79).

La validación ordinaria no escribe archivos ni altera datos inspeccionados, y no realiza reparaciones, migraciones ni normalizaciones implícitas o silenciosas. Toda corrección se inicia como operación explícita y separada tras comprobar precondiciones; cambios multiarchivo requieren validación y recuperación conforme a las operaciones aprobadas. Se bloquea la corrección si no puede garantizarse seguridad o preservación de datos desconocidos (A-80). Cada ocurrencia tiene identidad temporal; la correlación estable entre ejecuciones es opcional. No es un UUID de recurso y no crea por sí sola un recurso persistente (A-81). Las relaciones causales, de dependencia, agrupación e impacto conservan identidades individuales. Un diagnóstico derivado identifica una o varias causas, se reevalúa ante cambios y no desaparece mientras persista otra causa (A-82/A-83).

Los estados son Válido, Inválido, Incompleto, No evaluable y No aplicable. Los resultados incompletos nunca se muestran como exitosos; mantienen diagnósticos verificados e informan qué no se pudo comprobar y por qué. La falta de evidencia no prueba un problema (A-84). Esto es un contrato conceptual: el esquema serializable, taxonomía/códigos, correlación e historiales, relaciones causales, presentación, cálculo detallado de impacto y política de correcciones siguen pendientes en P-45, P-47–P-53 y P-48.

### Composición, contexto y exportación (A-85, A-86, A-88)

Cada validador corresponde a una responsabilidad de comprobación identificable, declara entradas, alcance, dependencias y resultados, y puede ejecutarse individualmente o integrarse en una ejecución mayor. No duplica comprobaciones de otros validadores ni modifica los datos inspeccionados. La composición conserva resultados y diagnósticos individuales; los resúmenes globales no ocultan procedencia ni resultados particulares (A-85, A-89).

La compatibilidad se evalúa en el contexto de una plataforma y operación concretas. Un recurso puede ser válido para edición y no exportable a Dreamcast; las restricciones del destino no se aplican a la edición general. Se distinguen capacidades requeridas y disponibles. La información ausente se refleja como no evaluable o incompleta según corresponda, no como incompatibilidad automática. Los diagnósticos identifican plataforma, operación y elemento afectado cuando corresponda. El perfil de exportación usa el contexto del destino (A-86, A-91).

La validación de exportación considera el conjunto completo de recursos y dependencias requerido por el resultado solicitado, identifica requisitos obligatorios, evalúa compatibilidad con el destino y las capacidades runtime, y detecta conversiones, pérdidas y características no soportadas. Cada conversión o pérdida tiene diagnóstico trazable al elemento y operación. La falta de un requisito obligatorio impide declarar válida la exportación; el resultado indica alcance evaluado y exclusiones. Validar no equivale a generar ni verificar el paquete: son operaciones distintas (A-88). La política de aprobación de conversiones, configuración de pérdidas y verificación técnica del paquete siguen abiertas en P-58–P-60.

### Ejecución y consistencia de validaciones (A-89–A-92)

La especificación conceptual de validación expresa dependencias entre comprobaciones y sus entradas requeridas, no un orden lineal obligatorio. Cada comprobación puede evaluarse al disponer de sus insumos; las faltas de información o resultados requeridos se informan como incompletas o no evaluables. La agregación global conserva los resultados individuales.

Los resultados pueden reutilizarse solo si se demuestra que siguen válidos respecto de los objetos inspeccionados, dependencias, reglas, versión del validador y configuración. Los cambios invalidan o reevalúan lo afectado; ante incertidumbre no se reutiliza el resultado. Se preserva la procedencia de una ejecución anterior. Nombre, ruta o fecha de modificación no bastan para demostrar equivalencia.

Los perfiles rápida, completa y exportación configuran una ejecución del mismo sistema. El reporte declara comprobaciones realizadas, omitidas o no realizadas; una ejecución rápida no se representa como completa y los requisitos obligatorios de exportación no se omiten silenciosamente. Las personalizaciones conservan trazabilidad.

Cada ejecución se asocia a un estado identificable de proyecto y catálogos, con contexto relevante de revisiones o huellas, versiones de validadores, configuración, plataforma y tiempo. Los cambios durante la validación afectan los resultados pertinentes. Una mezcla de estados incompatibles no se reporta como completa y consistente; resultados que no representan el estado actual se marcan desactualizados. Se conservan parciales de objetos sin cambios solo cuando su validez sigue demostrada. La validación no modifica datos ni impone bloqueos innecesarios. Este contrato no determina estructuras de datos ni mecanismos concretos, que siguen pendientes en P-54–P-57.

La identidad, disponibilidad, integridad, compatibilidad y capacidad operativa del catálogo son dimensiones independientes (A-73–A-76). La identidad coincidente permite considerar el catálogo para resolver referencias, pero no demuestra que sus datos estén íntegros o sean compatibles. Los problemas pueden localizarse en catálogo, recurso o subestructura; el recurso afectado mantiene su identidad y referencias, y no se descarta ni repara silenciosamente. Pueden usarse otros recursos íntegros solo cuando su independencia y seguridad sean verificables.

La apertura y las operaciones se autorizan por separado. Un catálogo sin permisos de escritura puede abrirse en solo lectura. Una versión futura puede leerse si la lectura es segura; las escrituras que no garanticen preservar estructuras desconocidas se bloquean. No hay migración automática al abrir. Dependencias faltantes se conservan y diagnostican, y bloquean únicamente operaciones que las necesiten. Los requisitos de cada operación consideran identidad, acceso, integridad, compatibilidad, dependencias y preservación. La granularidad de validación, representación de estados parciales, criterios técnicos de lectura segura y matriz de capacidades siguen pendientes en P-44-P-47; la reparación explícita recuperable en P-48.

### Operaciones y consistencia (A-93–A-96)

El formato conceptual contempla que las operaciones complejas tengan identidad propia y un registro lógico del tipo, alcance, entradas, precondiciones, dependencias, efectos previstos, estado/progreso, resultado y evidencia pertinente, según corresponda. Esa identidad no es la de proyectos, catálogos, recursos o entidades afectadas. El ciclo puede distinguir solicitud, preparación, evaluación de conflictos, autorización, aplicación, publicación y resultado final; no todas las operaciones requieren las mismas etapas. Preparar no ejecuta y confirmar autoriza un plan concreto, no acredita su éxito. Se vuelven a comprobar las precondiciones antes de aplicar cambios; un cambio relevante de plan requiere reevaluación y nueva autorización cuando corresponda (A-93/A-94).

Las modificaciones relacionadas coordinan el estado lógico de los elementos afectados y evalúan por separado el almacenamiento/publicación física. Las operaciones multiarchivo requieren preparación, staging y publicación controlada, sin presuponer atomicidad física universal (A-95). Para fallos e interrupciones se conserva evidencia suficiente para identificar etapas y cambios aplicados/publicados, pendientes y acciones seguras. Rollback y roll-forward son estrategias posibles según el caso; un estado incierto sigue identificado hasta resolución verificable, sin descarte automático (A-96). Registro y journal concretos, reglas de confirmación, coordinación entre catálogos, publicación y recuperación por tipo permanecen pendientes en P-61–P-69.

## Sistema de persistencia de proyectos y catálogos (A-138)

Las diez decisiones de la etapa 6B del prototipo fijan el contrato inicial de autoría. El [registro de decisiones](TECHNICAL_DECISIONS.md#a-138--sistema-de-persistencia-de-proyectos-y-catálogos) distingue requisitos y pendientes. La [hoja de ruta](ROADMAP.md#persistencia-del-prototipo-de-windows) distingue el alcance comprobado en 6C–6E de las garantías aún pendientes.

### PE-01. Formato de proyectos y escenas

La unidad de entrada será el [manifiesto del proyecto](#2-manifiesto). Cada escena se guardará en un documento independiente. Ambos usarán JSON versionado. Los archivos binarios de recursos se almacenarán por separado. Se excluye concentrar el proyecto entero en un único JSON. La exportación y la ejecución en Dreamcast tendrán formatos independientes de la autoría (A-25 y A-40).

### PE-02. Persistencia de catálogos

Cada catálogo mantendrá un manifiesto propio y un documento independiente por recurso, en JSON modular y versionado. El catálogo conserva la autoridad sobre sus identidades, incluso cuando varios proyectos lo comparten. No hay catálogo principal obligatorio.

SQLite queda fuera del almacenamiento autoritativo inicial. Su posible uso futuro como índice regenerable, o el uso de otra solución, requerirá evaluación explícita. La elección de JSON para los documentos no determina el almacenamiento del registro de operaciones (P-62).

### PE-03. Originales y representaciones derivadas

Al importar se copiarán al catálogo los archivos originales y las dependencias necesarias. Se conservarán permanentemente y sin modificaciones. También serán permanentes las identidades, los metadatos, las correspondencias y cualquier edición que no se pueda reconstruir. Se detectarán y diagnosticarán ausencias o cambios de los originales. Un cambio de origen nunca actualizará automáticamente el recurso. Queda pendiente admitir archivos de origen externos vinculados sin copia.

Una representación procesada solo podrá tratarse como caché regenerable y versionada si es posible reconstruirla correctamente a partir de los datos permanentes, sin perder información ni alterar identidades. Si se desconoce si la reconstrucción es segura, se conservará la representación. La previsualización de Windows y la preparación para Dreamcast tendrán representaciones separadas.

### PE-04. Organización física

El proyecto y cada catálogo tendrán raíces físicas diferenciadas, incluso cuando la raíz de un catálogo esté dentro del proyecto. Se podrán vincular varios catálogos internos, externos o de ambos tipos. La ubicación es independiente de la identidad. Cada vínculo admite cero o más localizadores, incluidos relativos a una raíz identificable, absolutos y alternativos. Cada uno conserva su contexto de interpretación. Una preferencia solo orienta la búsqueda. La ausencia del catálogo deja intactos el vínculo y las referencias.

Trasladar un catálogo de interno a externo o a la inversa exige una operación explícita que verifique conflictos y preserve identidades (A-65 y A-68). Se separarán datos autoritativos, temporales, cachés y exportaciones. El [ejemplo](#3-organización-lógica-sugerida) es orientativo. No se fijan nombres de archivos, directorios ni extensiones.

### PE-05. Primitivas geométricas

El editor distribuirá un catálogo básico integrado de solo lectura, con UUID propio y UUID estables para cubo, esfera, cilindro y plano. El proyecto que lo utilice lo vinculará explícitamente. Cada recurso conservará la definición de su generador procedural versionado y sus parámetros geométricos. Cada entidad mantendrá su transformación independiente. La geometría generada podrá guardarse en caché bajo las condiciones de PE-03.

Actualizar un generador nunca cambiará silenciosamente recursos existentes. Si falta o es incompatible, se conservarán las referencias y se diagnosticará la limitación. Para el futuro se contemplan variantes personalizadas con identidades independientes en catálogos editables. Las herramientas avanzadas de modelado procedural quedan fuera del alcance inicial.

### PE-06. Identidades y correspondencias

Se persistirán las [identidades y sus ámbitos](#5-identificadores) de proyectos, catálogos, escenas, entidades, recursos y subrecursos. Las referencias calificadas conservarán el tipo, el catálogo y el UUID correspondiente, incluida la identidad compuesta para subrecursos. Los nodos de modelos importados y los subrecursos generados por el importador, incluidos los materiales predeterminados, tendrán identidad persistente. El catálogo conservará permanentemente las tablas de correspondencias, incluso para elementos sin contraparte directa.

| Operación | Tratamiento de la identidad |
|---|---|
| Importación nueva | Inspeccionar y clasificar antes de incorporar. Asignar las identidades nuevas que correspondan y registrar las asociaciones con su evidencia (A-97 a A-101). |
| Reapertura | Leer las identidades y correspondencias guardadas. Reabrir nunca asigna UUID nuevos ni equivale a importar otra vez. |
| Regeneración de caché | Reconstruir la representación con las identidades existentes. Nunca generar UUID ni sustituir correspondencias perdidas. |
| Actualización de un recurso existente | Exigir reconciliación explícita antes de modificarlo. Reconocer el recurso no autoriza reemplazarlo. |

Nombres, rutas, índices, hashes, propiedades de Blender y `extras` de glTF no acreditan por sí solos la identidad. Se conservarán referencias sin resolver y se diagnosticarán colisiones sin corregirlas automáticamente. La [instancia explícita de A-51](SCENE_MODEL.md#persistencia-de-escenas) mantiene separados el árbol de entidades y la jerarquía interna del modelo. Las definiciones son compartidas y cada instancia conserva estado independiente. Se excluyen inicialmente la reconciliación avanzada, la animación esquelética y la reimportación de modelos modificados.

### PE-07. Estado del editor

| Categoría | Tratamiento |
|---|---|
| Datos autoritativos del videojuego | Las definiciones, entidades, transformaciones y referencias forman parte del contenido de autoría sujeto a validación y exportación por destino. |
| Metadatos compartidos de edición | La ocultación y el bloqueo de entidades en el editor persisten. Cambiarlos marca el documento correspondiente como modificado, sin cambiar el comportamiento del juego. |
| Preferencias personales locales | Cámara de edición, selección, ventanas, tema, filtros, atajos, cuadrícula de edición y proyectos recientes se gestionan en el ámbito local correspondiente. Cambiarlos no marca el proyecto como modificado. |
| Estado temporal de trabajo | Los gestos en curso y las previsualizaciones provisionales pertenecen a la sesión. |

Los datos exclusivos del editor quedan fuera de la exportación. El historial de deshacer y rehacer será inicialmente de sesión. Se distingue tanto del trabajo temporal como del registro persistente que permite recuperar una escritura interrumpida (PE-10).

### PE-08. Versionado y compatibilidad

Cada documento identificará explícitamente su tipo y versión de formato. El versionado será independiente por tipo, separado de la versión del editor y de la revisión del contenido según el [contrato de versionado](#6-persistencia-y-versionado). Se usará JSON UTF-8 con escritura determinista y precisión numérica suficiente para conservar los valores al reabrir. Se detectarán claves duplicadas y se distinguirán propiedades ausentes, valores nulos y valores predeterminados. La biblioteca C++ de serialización queda pendiente.

Se preservarán campos, componentes, recursos y estructuras desconocidos cuando pueda garantizarse su integridad. Se bloquearán las escrituras y demás operaciones que puedan perderlos. Se permitirá la apertura en solo lectura cuando resulte técnicamente segura. Abrir no migrará ni guardará automáticamente.

Las migraciones requerirán autorización explícita, respaldo, preparación, validación y posibilidad de recuperación. Se comprobarán origen, resultado y referencias en pasos deterministas y encadenables (A-36). Solo se invalidarán cachés incompatibles si su reconstrucción es segura. Se conservan inicialmente las [convenciones provisionales del prototipo](SCENE_MODEL.md#6-transformaciones). TRS, escalas, composición y reparentado definitivos siguen abiertos.

### PE-09. Acceso y concurrencia

Cada proyecto y cada catálogo admitirán un solo escritor y múltiples lectores. Los permisos y la exclusividad se evaluarán por autoridad. Una escena editable podrá usar recursos de un catálogo de solo lectura sin escribir en él. Se comprobará el UUID del catálogo localizado. Dos ubicaciones con igual UUID pueden contener estados divergentes.

Se detectarán conflictos y modificaciones externas. Antes de publicar se volverán a verificar las precondiciones. No se sobrescribirán ni fusionarán automáticamente los cambios externos. Un archivo de bloqueo por sí solo no garantiza exclusividad. La antigüedad de un bloqueo no autoriza a eliminarlo. Antes de recuperar la escritura se comprobará el estado de las operaciones interrumpidas. Siguen pendientes la sincronización distribuida, la colaboración en tiempo real y la escritura sobre sistemas de archivos de red.

### PE-10. Integridad y recuperación

El mecanismo inicial de guardado es el **guardado manual seguro**. Desde la primera operación persistente de 6C se aplica el siguiente ciclo, en coordinación con [A-39 y A-93 a A-96](#operaciones-y-consistencia-a-93a-96).

1. **Planificación.** Identificar la operación, alcance, autoridades afectadas, entradas, precondiciones, conflictos, modificaciones y resultados previstos. Obtener las autorizaciones aplicables al plan.
2. **Registro persistente previo.** Dejar en el *journal* evidencia suficiente del plan y del estado de partida antes de aplicar cambios. Registrar el progreso para poder distinguir lo pendiente de lo publicado.
3. **Preparación.** Preparar los cambios en un espacio provisional (*staging*) y conservar el estado anterior recuperable ante reemplazos.
4. **Validación.** Comprobar documentos, archivos, identidades, referencias, dependencias y preservación de información para el alcance previsto.
5. **Publicación coordinada.** Revalidar acceso y precondiciones antes de publicar. Un conflicto obliga a detener el cambio inseguro y reevaluar el plan.
6. **Verificación posterior.** Contrastar el estado publicado con el resultado previsto en todas las autoridades afectadas.
7. **Finalización y limpieza segura.** Registrar el resultado y retirar únicamente los elementos que ya no se necesiten para verificar o recuperar.

Si intervienen varias autoridades se exige coordinación explícita. Si no se puede garantizar una recuperación consistente del conjunto, se rechazará la operación **antes de modificar datos autoritativos**. La sustitución atómica de un archivo individual no garantiza la consistencia lógica del conjunto, su durabilidad ante fallos ni una transacción de varios archivos.

Tras una interrupción se podrá completar o revertir la operación si la evidencia acredita un resultado seguro. Solo en esas condiciones se permite la recuperación automática. Ante ambigüedad se conservarán los datos y la evidencia disponibles y se bloquearán las escrituras afectadas hasta una resolución segura.

El guardado publica contenido. El *journal* permite determinar qué ocurrió durante una operación. Las copias de seguridad conservan estados recuperables. El historial de edición permite deshacer y rehacer. Git proporciona control de versiones opcional y la caché conserva derivados reconstruibles. La protección de datos es independiente de Git. El guardado automático configurable y la recuperación de sesiones sin guardar son mecanismos futuros independientes entre sí y del guardado manual.

## Datos de juego: propiedades defensivas e investigación (A-102–A-118)

El formato conceptual de gameplay deberá poder representar vulnerabilidades extensibles, resistencias e inmunidades independientes, configuración de explotación por acción/efecto, propiedades de aturdimiento y acciones adicionales, y conocimiento descubierto por vulnerabilidad. El proyecto configura alcance, intercambio, persistencia, visibilidad y precisión del conocimiento. Habilidades pueden transformar propiedades defensivas de forma completa/parcial con duración y prioridad configurables; los cambios invalidan conocimiento que ya no refleja el valor vigente.

Las investigaciones pueden declarar probabilidades/condiciones, consecuencias de fallo combinables y recompensas de éxito configurables. Las plantillas reutilizables e independientes pueden asignarse a personajes o entidades; sus instancias heredan configuración, admiten personalizaciones, modos explícitos de actualización/desvinculación e historial versionado. No se prescriben aquí nombres de campos, tipos serializados, esquema, fórmulas ni mecanismo de migración/versionado; las cuestiones técnicas permanecen en P-70–P-77. Ver [Modelo de escenas](SCENE_MODEL.md) y [Decisiones técnicas](TECHNICAL_DECISIONS.md).

## Sistema de misiones (A-132)

Esta sección es la fuente funcional de referencia para misiones, objetivos, decisiones, recompensas, progreso, diario y herramientas de autoría. Las misiones son recursos independientes de los eventos que actualizan su progreso. Aquí se consideran las ocurrencias que cuentan para las misiones. Las definiciones ejecutables y sus invocaciones se describen en [A-133](#eventos-y-scripting-a-133). Un evento puede afectar varias misiones y una misión puede avanzar mediante distintos eventos. Una definición se separa de cada instancia de ejecución: cada partida y cada ejecución repetible conserva progreso, estado, decisiones, resultados e historial propios. Un objetivo puede pertenecer a varias misiones, que evalúan sus condiciones y actualizan sus progresos independientemente.

### Definiciones, disponibilidad y relaciones

Cada definición configura si la misión es única o repetible, cuándo y bajo qué condiciones se reinicia, si admite instancias simultáneas y, cuando aplique, el límite de repeticiones. La definición se conserva entre ejecuciones; no hay variaciones automáticas de enemigos, objetivos, condiciones ni recompensas. Las categorías son configurables por proyecto y sirven para ordenar, filtrar y presentar; no asignan reglas, recompensas ni importancia automáticamente. No se incorporan ámbitos de propiedad o responsabilidad como propiedades o clasificaciones propias de las misiones. La dificultad no afecta la ejecución y, si se muestra, solo es un indicador informativo de 1 a 5. La misión no tiene propiedades propias de duración estimada ni ubicación.

Una misión puede estar disponible desde el inicio o desbloquearse por misiones, capítulos o hitos, diálogos o decisiones, eventos, condiciones de mundo/personaje o descubrimientos en exploración, documentos, conversaciones y otros acontecimientos. Puede permanecer oculta hasta descubrirse; mientras esté oculta no se ofrece como disponible. Las relaciones admiten requisitos únicos o múltiples, caminos alternativos, desbloqueos, modificaciones o cancelaciones de disponibilidad y cadenas ramificadas por decisiones, resultados o acontecimientos. Un fracaso puede registrarse y, según configuración, generar eventos, bloquear misiones, desbloquear alternativas o modificar mundo, personajes o facciones.

Los estados son oculta, disponible, activa, suspendida, completada, fallida y abandonada. Varias misiones pueden estar activas a la vez; no hay límite global obligatorio, aunque el proyecto puede configurarlo. Las condiciones o los eventos configurados pueden suspender una misión activa. La suspensión la pausa temporalmente sin abandonarla ni hacerla fallar y permite reanudarla. Abandonar registra una decisión del jugador, no un fracaso; la reanudación depende de la definición. Una instancia fallida ya no puede completarse bajo sus condiciones actuales, pero la definición puede habilitar una nueva disponibilidad por evento o condición especial. El historial fallido se conserva y una nueva ejecución empieza con progreso propio. La misión abandonada o fallida no se equipara a completada. El sistema se diseña para un jugador; multijugador queda fuera de alcance.

### Objetivos y actualización

Una misión admite objetivos obligatorios, opcionales, ocultos, secundarios, dependientes y alternativos, con resolución por caminos distintos. El cumplimiento puede ser libre, secuencial, condicional o combinar estos órdenes. Los objetivos pueden medir cantidades, acciones concretas, condiciones, eventos o combinaciones; ser acciones puntuales o condiciones permanentes, temporales o acumulativas. Cada objetivo define cuándo se cumple y cuándo se incumple, y puede mostrar progreso parcial, por ejemplo `3/5`.

La visibilidad se configura como visible desde el comienzo, visible al descubrir, oculta, o descripción general sin cantidades/condiciones exactas; el progreso numérico también es configurable. Un objetivo puede volverse imposible. Según su regla, esto puede fallar la misión, quitar una recompensa opcional, habilitar una alternativa o permitir recuperación por otra ruta/evento. Objetivos incompatibles por decisión o caminos alternativos pueden descartarse mutuamente sin hacer fallar necesariamente la misión. Los objetivos opcionales pueden seguir disponibles después de completar la misión principal; su avance, información histórica y recompensa propia no reabren la misión ni cambian su resultado original.

Cada misión y objetivo configura si acepta solo eventos posteriores a su activación o también eventos anteriores que satisfagan sus condiciones. Para eventos repetidos, cada objetivo cuenta todas las ocurrencias, solo la primera o registra el evento sin acumular cantidades, según configuración. El motor procesa eventos simultáneos en un orden interno determinista y estable, no configurable por misión. Diálogos y escenas de novela visual pueden actualizar directamente misiones y objetivos sin eventos intermedios creados manualmente; respuestas, revelaciones, fin de conversación, decisiones y acontecimientos narrativos son fuentes válidas de actualización.

### Activación, cierre, resultados y decisiones

Las misiones pueden iniciarse manualmente por el jugador o automáticamente por eventos/condiciones, y progresar sin intervención manual. La finalización se configura independientemente en una de estas modalidades: automática al satisfacerse las condiciones; acción del jugador (por ejemplo, hablar con quien la encargó); o evento específico. El estado general (por ejemplo, completada) se mantiene separado del resultado narrativo, que puede ser total o parcial. Una definición puede ofrecer varios resultados finales con condiciones, recompensas, consecuencias, eventos, misiones desbloqueadas y cambios narrativos o del mundo. No se incorporan reglas especiales para las misiones pendientes al finalizar la historia principal. Su comportamiento se determina mediante los eventos y condiciones normales del proyecto.

Decisiones explícitas (opciones de diálogo, menú o evento) e implícitas (acciones registradas sin elección formal) pueden cambiar objetivos, rutas, recompensas, resultados y acontecimientos posteriores. Sus consecuencias pueden ser inmediatas o diferidas. Un registro puede abarcar uno o varios ámbitos: partida global, misión, personaje, grupo/facción o mundo/escenario; una decisión puede afectar varios. Se mantiene un registro simple y no se añaden capas de reversibilidad ni registros artificialmente separados de antecedentes y consecuencias.

### Recompensas y plazos

Las recompensas abarcan dinero/recursos, objetos/equipo, experiencia/puntos, habilidades/desbloqueos, atributos/estados, relaciones, cambios del mundo/acceso a zonas y eventos, diálogos o misiones nuevas. Pueden depender de objetivos opcionales, rutas, decisiones y consecuencias positivas o negativas. Cada recompensa configura entrega automática, manual o diferida por evento/condición; modalidades distintas pueden coexistir en una misión. Objetivos opcionales que continúen después del cierre pueden entregar sus propias recompensas.

Misiones y objetivos pueden tener plazos medidos en tiempo real del juego, turnos, días del juego o por un evento que determina el vencimiento. El vencimiento puede fallar la misión, incumplir el objetivo, quitar una recompensa o activar una ruta alternativa, conforme a su configuración. El proyecto configura si hay avisos, cuándo aparecen y cómo se presentan. El plazo sigue avanzando durante suspensión y mientras se realizan otras misiones; solo se detiene cuando el juego está pausado.

### Instancias, historial y guardado

Cada instancia terminada conserva estado final (completada, fallida o abandonada), resultado narrativo, decisiones importantes, recompensas y consecuencias relevantes. Esto se conserva por separado para cada ejecución repetible. Eventos posteriores pueden añadir información al historial de una misión completada sin reabrirla ni alterar el resultado original. El jugador puede consultar un diario/registro de misiones completadas, fallidas y abandonadas; el proyecto configura presentación y detalle.

El progreso de instancias forma parte del guardado de cada partida, incluyendo estado, progreso de objetivos, decisiones, resultados, recompensas pendientes y versión de definición utilizada. Al cargar se restaura ese progreso. Partidas diferentes no comparten progreso. Las instancias existentes conservan la versión con que comenzaron y las nuevas usan la definición vigente; cambios de autoría no modifican partidas en curso. El versionado permite consultar/comparar versiones, recuperar una anterior e identificar la versión de cada instancia.

Duplicar una misión crea identidad propia e independiente y copia estructura, objetivos, condiciones y recompensas; referencias a recursos externos permanecen salvo edición. Cambiar una definición no afecta su duplicado. Si hay referencias, no se elimina definitivamente inadvertidamente: se puede retirar del catálogo para impedir nuevas instancias conservando las existentes; la eliminación definitiva solo se permite cuando ya no hay referencias.

### Diario e interfaz del jugador

El diario permite ordenar/filtrar por categoría, estado, prioridad, fecha de activación/finalización y buscar por nombre, descripción, personajes relacionados u otros textos asociados. El jugador puede marcar favoritas o prioritarias; proyecto configura su destaque en diario e interfaz. Reglas de proyecto pueden seleccionar automáticamente el seguimiento ante activación, desbloqueo o cambio de estado; el jugador puede cambiarlo manualmente. Solo hay un objetivo de seguimiento activo a la vez. No se incorporan seguimiento simultáneo de varios objetivos, brújula, rutas visuales ni navegación hacia objetivos.

Objetivos pueden mostrar marcadores sobre personajes, objetos, puertas o lugares relevantes de la escena 3D; visibilidad y apariencia dependen de configuración y estado. Notificaciones configurables pueden informar descubrimiento, desbloqueo, activación, suspensión, reanudación, finalización, fallo o abandono de misión, y avance, cumplimiento, fallo o cambio de estado de objetivo.

### Herramientas de autoría, validación y simulación

No se generan misiones dinámicamente durante la ejecución. El editor ofrecerá generación automática a partir de una descripción de intención/objetivo. El generador consulta recursos existentes y relaciones de misiones, produce borradores editables y puede proponer alternativas comparables, seleccionables y editables, o recibir una nueva solicitud. Puede consultar/usar recursos existentes, pero no crear ni modificar automáticamente personajes, objetos, escenarios, eventos, habilidades u otros recursos externos; faltantes se informan como requisitos pendientes.

Las propuestas se validan automáticamente por estructura, referencias, dependencias entre misiones/objetivos, condiciones incompatibles o imposibles y coherencia de resultados/recompensas. Los errores se presentan para corrección manual y la validación no altera otros recursos. Se pueden guardar misiones como plantillas. Al usarlas, el autor indica qué conservar, adaptar, agregar o quitar, por ejemplo estructura de objetivos, personajes/escenarios, condiciones/recompensas u objetivos. El historial propio de la herramienta registra descripción, plantillas, alternativas, recursos consultados y propuesta seleccionada; no es historial de instancias de juego.

Antes de exportar, el editor permite simulación aislada, reiniciable y repetible, sin modificar guardados reales ni recursos/progreso real de personajes, objetos o escenarios. Puede empezar desde partida nueva, misiones completas, decisiones previas, objetivos parciales y personajes, objetos o condiciones elegidos. Permite probar eventos/acciones (recoger, derrotar, hablar, activar mecanismo, cumplir o perder objetivo) y observar misiones/objetivos afectados, cambios de estado, recompensas y consecuencias. Tiene ejecución automática o paso a paso, pausa, reanudación y reinicio; durante ella pueden alterarse temporalmente condiciones iniciales, estados de misiones/objetivos, inventario, personajes y decisiones.

Los informes registran orden/eventos, objetivos avanzados/completados/fallidos, estados, recompensas/consecuencias, errores, referencias inválidas, condiciones imposibles y resultado final; pueden conservarse y compararse. Configuraciones de prueba reutilizables guardan condiciones iniciales, secuencia de eventos y parámetros. Se pueden ejecutar conjuntos organizados por misión o grupo de misiones y obtener un informe general con pruebas exitosas/fallidas y detalle. Las pruebas son independientes por defecto, pero pueden secuenciarse si una necesita el resultado/estado de otra. La cobertura identifica objetivos, rutas, resultados, recompensas, condiciones de fracaso y eventos probados/no probados; no se exige 100 %. Cada prueba identifica tanto la versión de la misión para la que fue creada como la versión sobre la que fue ejecutada. Los cambios en la misión pueden marcar pruebas anteriores como desactualizadas. Estas pruebas pueden volver a ejecutarse.

Las reglas funcionales anteriores están aprobadas. Esquema persistente, estructura de referencias de misión/objetivo/evento, semántica exacta de evaluación y precedencia, integración con el runtime, formatos de diario/notificación/seguimiento, modelo de plantillas y generación, aislamiento/mecanismo de simulación, formato de informes/cobertura, migraciones y políticas de compatibilidad requieren diseño técnico posterior (P-89–P-94). Deben respetar neutralidad de Qt/backend, identidad estable y referencias explícitas, preservación de datos desconocidos, ausencia de migraciones automáticas destructivas, compatibilidad/solo lectura y separación entre datos de autoría y el subconjunto requerido por Dreamcast. Generación, simulación y depuración son herramientas del editor, no dependencias del juego final; no se presume que todo sistema de autoría exista en runtime.

## Eventos y scripting (A-133)

Esta sección reúne las 54 decisiones funcionales de A-133 para un juego de un jugador. Los identificadores D-01 a D-54 permiten rastrear cada requisito dentro del bloque. La aprobación no implica implementación. Los [pendientes P-95 a P-107](TECHNICAL_DECISIONS.md#aspectos-pendientes) separan estas reglas de las decisiones de tecnología, formato y ejecución. Los [antecedentes del prototipo](ARCHITECTURE.md#9-antecedentes-del-prototipo) documentan únicamente lo observado en la revisión citada.

### Definición y flujo (D-01 a D-06)

**D-01** Cada evento ejecutable es un recurso independiente y reutilizable con UUID estable en el catálogo que lo administra. Personajes, objetos, escenarios, misiones, diálogos, escenas narrativas, combate, habilidades y otros eventos pueden invocar la misma definición en distintos contextos. Se aplican las [referencias calificadas del proyecto](#4-escenas-y-referencias).

En [A-132](#sistema-de-misiones-a-132), una **ocurrencia** es un acontecimiento que puede contar para una misión u objetivo, por ejemplo, la entrega de un objeto. Se distingue de la **definición** del evento que podría producirlo, de su **vinculación** a una instancia y de cada **ejecución** concreta. Una respuesta de diálogo puede actualizar objetivos directamente. No se exige crear un evento ejecutable por acontecimiento ni se presupone una correspondencia uno a uno. La relación técnica sigue abierta en P-89, P-91 y P-96.

**D-02** Los disparadores determinan cuándo se intenta activar el evento, las condiciones opcionales determinan si puede ejecutarse y las acciones definen qué hace.

**D-03** Puede haber varios disparadores independientes. Cualquiera puede iniciar un intento sujeto a las condiciones y restricciones correspondientes.

**D-04** El diseñador puede combinar condiciones visualmente con `AND`, `OR` y `NOT`, agruparlas y anidar grupos.

**D-05** Cada acción de la secuencia tiene parámetros propios. El diseñador puede agregar, eliminar, editar y reordenar acciones.

**D-06** Las acciones condicionales admiten caminos alternativos y condiciones anidadas. Las ramas pueden volver a una secuencia común de acciones posteriores.

### Parámetros y estado (D-07 a D-11)

**D-07** Cada parámetro de entrada puede especificar tipo de dato, valor predeterminado y obligatoriedad. Una misma definición puede recibir distintas entidades o recursos.

**D-08** El proyecto permite definir variables con tipo y valor inicial configurables. Los cuatro ámbitos también se aplican a los interruptores.

| Ámbito | A quién pertenece el valor |
|---|---|
| Local | A una ejecución concreta del evento. |
| Entidad | A una instancia de personaje, objeto u otra entidad. |
| Escena | A un escenario determinado. |
| Global | A la partida actual, sin compartirlo con otras partidas. |

**D-09** Los interruptores, inspirados en RPG Maker XP/VX, son booleanos con una sección de administración propia en el editor. Se pueden consultar en condiciones y modificar mediante scripts. El almacenamiento, acceso y persistencia por ámbito siguen abiertos.

**D-10** La modalidad de activación regula las repeticiones del evento.

| Modalidad | Cuándo puede ejecutarse |
|---|---|
| Única | Una sola vez. |
| Repetible | Cada vez que vuelvan a cumplirse sus condiciones. |
| Limitada | Hasta alcanzar el máximo configurado de ejecuciones. |
| Con intervalo | Tras esperar el tiempo requerido entre ejecuciones. |
| Con reactivación | Tras una nueva habilitación por condición o evento. |

**D-11** Por defecto cada vinculación o instancia conserva su propio estado de activación, que puede incluir cantidad de ejecuciones, disponibilidad, tiempo restante para reactivarse, variables e interruptores propios. Compartir estado requiere configuración explícita. Diez puertas pueden usar una definición y activarse por separado. Varias terminales pueden compartir la activación de una alarma. En ambos casos, cada ejecución tiene su propio estado temporal, como parámetros, punto de continuación y esperas. Esta separación no fija estructuras persistentes ni agrega ámbitos de variables.

### Invocaciones y esperas (D-12 a D-15)

**D-12** Un evento puede invocar otro con parámetros. En modalidad síncrona espera su finalización antes de continuar. En modalidad asíncrona inicia otra ejecución y sigue con las acciones propias, sin requerir múltiples hilos.

**D-13** Los resultados son configurables. Pueden indicar éxito, fracaso o un resultado personalizado y devolver valores tipados como números, booleanos, textos o referencias a recursos o entidades. Cuando estén disponibles, el invocador puede usarlos en condiciones y acciones posteriores.

**D-14** Una ejecución puede suspenderse hasta que se cumpla una condición y entonces continuar desde el punto correspondiente. Puede esperar, por ejemplo, a que transcurra un tiempo, termine una animación, un diálogo, un desplazamiento u otro evento, actúe el jugador o cambie una variable.

**D-15** Cada espera admite un plazo máximo opcional. Al vencer puede continuar con la siguiente acción, ejecutar una rama alternativa, finalizar con fracaso o invocar otro evento. El diseñador también puede configurar explícitamente una espera indefinida.

### Scripting centralizado (D-16 a D-20)

**D-16** El sistema central de scripting amplía los conceptos de edición y ejecución de `Motor_rpg_3d`. El editor visual, inspirado en los comandos de eventos de RPG Maker XP/VX, y el textual comparten un motor de ejecución. Cada script solo puede solicitar operaciones autorizadas por el sistema responsable, con sus requisitos, costos y restricciones.

| Sistema | Operaciones representativas |
|---|---|
| Personajes | Consultar o modificar atributos, estados, capacidades, habilidades y comportamiento. |
| Escenarios | Actuar sobre entidades, transformaciones, iluminación y entorno. |
| Combate | Gestionar encuentros, efectos y condiciones. |
| Inventario | Agregar, quitar, usar o transferir objetos. |
| Misiones | Activar misiones, actualizar objetivos y gestionar resultados y recompensas. |
| Novela visual | Coordinar diálogos, retratos, elecciones y transiciones. |
| Multimedia | Controlar música, sonidos, videos y animaciones. |
| Variables | Consultar y modificar variables e interruptores. |
| Eventos | Invocar, evaluar condiciones, esperar y utilizar resultados. |
| Escenas | Cargar escenas y gestionar transiciones. |
| Cámara | Controlar cámaras y programar movimientos. |

La integración debe contemplar el sistema de novela visual basado en JSON cuyo funcionamiento en Dreamcast comunicó el usuario. Conservar sus capacidades narrativas respeta la [restricción de A-134 sobre escenas antiguas](#propuestas-rechazadas-de-a-134) y deja abierto el formato de los scripts. Quedan por decidir lenguaje, sintaxis, semántica técnica, representación interna e interpretación o compilación.

**D-17** Ambas vistas editan el mismo script. Los cambios visuales se reflejan en el texto y los cambios textuales válidos se reflejan visualmente, conservando toda la lógica y funcionalidad en ambas direcciones. El editor textual ofrece autocompletado, validación de sintaxis y resaltado de errores. Esta equivalencia condiciona el diseño del lenguaje.

**D-18** Las dos vistas admiten condiciones y alternativas (`IF / ELSE`), selección entre casos (`SWITCH / CASE`), repetición determinada (`FOR`) o condicional (`WHILE`), recorrido de colecciones (`FOR EACH`), salida de un bucle (`BREAK`), avance a la siguiente iteración (`CONTINUE`) y finalización con resultado (`RETURN`). Los nombres ilustran comportamientos sin aprobar una sintaxis.

**D-19** El motor debe proteger el juego frente a bucles infinitos, cadenas de invocaciones excesivas, bloqueos y exceso de trabajo por fotograma. Puede repartir bucles prolongados entre fotogramas. Las ejecuciones anómalas deben poder detenerse y producir diagnósticos que permitan localizar el problema. Los límites se determinarán mediante pruebas, especialmente en Dreamcast.

**D-20** Ambas vistas permiten crear y usar funciones reutilizables con parámetros, variables locales y valores de retorno. Se pueden agrupar en bibliotecas accesibles desde distintos scripts del proyecto.

### Concurrencia y cancelación (D-21 a D-23)

**D-21** Los eventos pueden ejecutarse simultáneamente si sus acciones son compatibles. Ante un conflicto sobre una entidad o recurso el diseñador puede elegir entre esperar, rechazar la nueva acción, reemplazar la anterior si es interrumpible o resolver el conflicto mediante prioridades. El orden interno de los acontecimientos simultáneos debe seguir siendo estable y determinista, sin configuración por misión (A-132). La prioridad de una acción en conflicto no cambia esa regla.

El sistema afectado conserva sus restricciones. Se mantienen las interrupciones permitidas para las transiciones de movimiento en exploración libre. Una habilidad iniciada se resuelve íntegramente tanto en combate táctico como en exploración libre (A-120). Ninguna prioridad, cancelación, omisión o transición de página puede interrumpirla. Se conservan los contextos, costos y límites de activación de A-127 y A-128.

**D-22** Una condición, otro evento o una acción del jugador pueden cancelar un evento si su configuración lo permite. Se definen los puntos de cancelación, las acciones posteriores, el resultado de cancelación y qué ocurre con los eventos invocados. Los efectos aplicados permanecen salvo instrucciones explícitas para revertirlos. La recuperación de operaciones de autoría de A-93 a A-96 no impone transacciones generales ni reversión automática en el juego.

**D-23** Cada script puede restringir temporalmente movimiento, cámara, inventario, interacciones, menús y habilidades por separado. Al terminar o cancelarse, el evento libera las restricciones que aplicó y conserva las de otros eventos activos.

### Cámara y cinemáticas (D-24 a D-26)

**D-24** Los scripts pueden cambiar posición, orientación y campo de visión de la cámara de juego, enfocar entidades o lugares, seguir entidades, realizar desplazamientos y transiciones suaves, alternar entre cámaras predefinidas y recuperar el control normal. La cámara de edición queda separada.

**D-25** Las secuencias cinematográficas son recursos reutilizables invocables desde eventos. El editor visual de línea de tiempo permite sincronizar acciones, ajustar tiempos y previsualizar secuencias. Admite pistas independientes para cámaras, movimientos de personajes y objetos, animaciones, diálogos, música y efectos de sonido, iluminación, efectos visuales, eventos y scripts. Quedan abiertos el formato de pistas, las curvas, la interpolación y la representación de exportación.

**D-26** Cada secuencia configura si el jugador puede omitirla. La omisión debe poder establecer posiciones finales y el estado final del escenario y de la cámara, aplicar consecuencias narrativas, actualizar misiones, variables e interruptores y devolver el control conforme a D-23. Debe preservar la coherencia de la partida sin repetir efectos ya aplicados. Por ejemplo, si el jugador ya recibió una recompensa antes de omitir el resto de la secuencia, no vuelve a recibirla. El procedimiento técnico sigue abierto.

### Errores y continuidad de la partida (D-27 a D-30)

**D-27** Ante un error o resultado fallido, cada acción puede configurar si se continúa, se ejecuta una rama alternativa, se reintenta dentro de límites de seguridad, se finaliza con error o se invoca otro evento. Los problemas pueden registrarse mediante diagnósticos.

**D-28** El guardado independiente de cada partida debe poder conservar eventos activos, puntos de ejecución, parámetros, variables locales, esperas y tiempos restantes, invocaciones aún activas, resultados pendientes y restricciones aplicadas al jugador. Al cargar se restaura la ejecución con su versión correspondiente (D-44), sin repetir acciones completadas como consumir objetos, entregar recompensas o aplicar otros efectos acumulativos. Siguen abiertos la serialización y los puntos seguros de guardado.

**D-29** Al abandonar el escenario, la ejecución **local** finaliza, la **suspendida** se pausa hasta el regreso y la **persistente** continúa. La persistencia no garantiza disponibilidad de entidades ni recursos de escenas descargadas. La modalidad de ejecución es independiente del ámbito de las variables.

**D-30** Al pausar el juego se suspenden los eventos vinculados al gameplay junto con sus esperas, temporizadores, movimientos y animaciones. Al reanudar continúan desde el estado conservado. Los scripts del menú de pausa y de su interfaz pueden seguir ejecutándose. Los [plazos de misiones y objetivos](#recompensas-y-plazos) se detienen solo al pausar el juego. Suspender una misión o una ejecución por cambio de escenario no equivale a pausar el juego.

### Zonas de activación 3D (D-31 y D-32)

**D-31** El editor permite colocar y visualizar volúmenes tridimensionales, configurar posición, forma, dimensiones, altura y entidades autorizadas, y distinguir pisos aunque coincidan horizontalmente. Los disparadores detectan entrada, salida, permanencia durante un tiempo determinado e interacción del jugador dentro de la zona. **También durante la ejecución del juego se podrán mostrar u ocultar las zonas para depuración**, sin cambiar su funcionamiento.

**D-32** Los scripts pueden habilitar y deshabilitar zonas, cambiar posición, orientación y dimensiones, vincularlas a entidades móviles y crear o eliminar instancias. Habilitar la detección es independiente de mostrar el volumen. No se requiere un motor de físicas.

### Páginas de eventos (D-33 a D-38)

**D-33** Una entidad puede tener varias páginas, inspiradas en RPG Maker XP/VX, con condiciones, disparadores, acciones y prioridad configurable. Entre las que cumplen sus condiciones se selecciona la página según su prioridad.

**D-34** La página puede configurar modelo 3D o sprite 2D, animaciones, visibilidad, colisiones, interacción, comportamiento, sonidos y efectos. Al cambiar de página se conservan la identidad de la entidad y su estado independiente.

**D-35** Las condiciones se reevalúan automáticamente cuando cambia información relevante, como variables, interruptores, inventario, misiones o estados de personajes. Se investigará cómo evitar comprobar innecesariamente todas las páginas en cada fotograma.

**D-36** Si hay una ejecución en curso, el cambio **inmediato** cancela la anterior cuando está permitido, el **diferido** espera a que termine el evento actual y el **independiente** cambia la página mientras la ejecución anterior continúa. Rigen D-21 a D-23, incluso si la acción actual no admite interrupción.

**D-37** Cada página admite scripts opcionales de entrada y salida, al activarse y desactivarse, independientes de sus eventos de interacción.

**D-38** La ejecución automática al cumplirse las condiciones puede restringir controles del jugador. Los procesos paralelos permiten que continúe el juego normal. Ambos modos respetan las reglas de concurrencia, protección y rendimiento.

### Depuración y pruebas (D-39 y D-40)

**D-39** El depurador integrado sirve a las dos vistas. Incluye puntos de interrupción, ejecución paso a paso, inspección y modificación temporal de variables, pila de llamadas, monitor de eventos activos, suspendidos o en espera y registro de instrucciones, resultados y errores. Las simulaciones se aíslan de los guardados y recursos reales del proyecto.

**D-40** Las pruebas automatizadas de eventos y scripts amplían el [modelo de simulación y pruebas de A-132](#herramientas-de-autoría-validación-y-simulación). Permiten fijar condiciones iniciales, parámetros, eventos simulados, resultados esperados, valores esperados de variables e interruptores y cambios esperados en entidades y otros sistemas. Se pueden guardar y ejecutar en conjunto, con informes comparables para detectar regresiones. Se reutilizan el aislamiento y, cuando corresponda, la asociación de cada prueba con las versiones de creación y ejecución y la identificación de pruebas desactualizadas.

### Codex, edición externa y API (D-41 a D-43)

**D-41** Se rechazó expresamente por su complejidad el generador de scripts con IA integrado en el editor. Se aprobó preparar en el futuro un **asistente externo especializado para Codex**, sin integrar IA en el editor ni añadir dependencias de IA al runtime Dreamcast. La generación de borradores de misiones de A-132 mantiene su alcance y sus restricciones sobre otros recursos.

1. El diseñador describe a Codex el evento o comportamiento deseado.
2. Codex consulta la documentación del lenguaje, el catálogo de instrucciones, las reglas funcionales, los límites del motor, los formatos y recursos del proyecto, los scripts existentes y los ejemplos pertinentes para desarrollar el script.
3. Codex valida el script y ejecuta las pruebas disponibles con las herramientas del proyecto.
4. El diseñador abre el resultado en cualquiera de las dos vistas para revisarlo, modificarlo y probarlo.

La preparación del asistente queda pendiente hasta definir el lenguaje y su API. No se crea el agente ni se elige cómo configurarlo en esta fase.

**D-42** El editor debe detectar y validar cambios externos en los archivos de scripts, procedan o no de Codex. Se comprueban sintaxis, instrucciones, tipos y parámetros, referencias, compatibilidad visual y por destino y problemas detectables mediante análisis estático. Ante errores se conserva el contenido original y se presentan diagnósticos localizados para corregirlo. La validación no sobrescribe el archivo externo ni descarta ediciones locales.

Si cambia el contenido inspeccionado se revisa la vigencia de los resultados. Rigen las reglas de [integridad, compatibilidad y escritura](#integridad-compatibilidad-y-escritura), con preservación de datos desconocidos, lectura segura en modo de solo lectura cuando corresponda, bloqueo de escrituras que puedan causar pérdidas y correcciones explícitas y recuperables. Abrir o detectar un cambio no autoriza migraciones automáticas.

**D-43** La API requiere un catálogo central documentado de instrucciones. Cada entrada debe poder describir nombre, función, parámetros y tipos, valores predeterminados, resultados, condiciones, restricciones, compatibilidad por destino y ejemplos. Será la referencia común de los dos editores, autocompletado, formularios de parámetros, ayuda contextual, validación y documentación para Codex. Su estructura técnica queda abierta.

### Versiones y ciclo de vida (D-44 y D-45)

**D-44** El historial de eventos y scripts permite consultar y comparar versiones, recuperar anteriores e identificar la versión de cada ejecución. Se conservan las versiones correspondientes a ejecuciones pendientes en partidas guardadas y se valida la compatibilidad ante cambios de API. Editar la definición no cambia automáticamente la lógica de una ejecución iniciada. El historial del contenido se distingue de las versiones de esquema de proyecto y catálogo (A-35 y A-36).

**D-45** Duplicar un evento crea una definición independiente con identidad propia. Las referencias externas se conservan salvo modificación explícita. Antes de eliminarlo, el editor identifica los recursos dependientes y comprueba las referencias directas e indirectas, incluidas las necesarias para ejecuciones conservadas. Retirarlo impide nuevas ejecuciones y mantiene las existentes. La eliminación definitiva exige que no queden referencias dependientes. Se aplican las reglas de identidad, correspondencia explícita y operaciones recuperables del catálogo.

### Rutas de movimiento programadas (D-46 a D-51)

**D-46** El editor permite crear rutas reutilizables para personajes y objetos, invocables desde scripts. Cada ruta puede definir destinos en el espacio 3D, velocidad, tipo de desplazamiento, orientación, animaciones, esperas, acciones y eventos en puntos específicos y repetición. Sirven para patrullas, NPC, plataformas móviles y cinemáticas. Los personajes deben respetar superficies transitables, capacidades de movimiento y transiciones verticales permitidas. Exploración libre y combate táctico comparten escenarios y conservan sus propias reglas. No se requiere un motor de físicas.

**D-47** Ante un obstáculo se puede esperar, recalcular el camino, cancelar, invocar un evento alternativo o reintentar una cantidad limitada de veces.

**D-48** La repetición de la ruta se configura por separado de la activación del evento.

| Modalidad | Recorrido |
|---|---|
| Una vez | Termina en el último punto. |
| Cíclica | Se desplaza hasta el primer punto y repite el recorrido. |
| Ida y vuelta | Recorre los puntos en ambos sentidos. |
| Limitada | Repite la cantidad de veces indicada. |
| Condicional | Repite mientras se cumpla una condición. |

**D-49** Las rutas pueden interrumpirse o suspenderse conforme a D-21 y A-120. Se puede regresar al punto de interrupción, continuar hacia el siguiente punto, incorporarse en el punto más cercano, reiniciar el recorrido o abandonarlo definitivamente.

**D-50** Las posiciones pueden ser absolutas en el escenario, relativas a la posición y orientación iniciales de la entidad o relativas a otra entidad cuya transformación se sigue. Se respeta la [convención espacial vigente](SCENE_MODEL.md#6-transformaciones) sin añadir convenciones de ejes ni fijar fórmulas de composición pendientes.

**D-51** El editor permite ver puntos, conexiones y dirección en el escenario 3D, agregar, mover, eliminar y reordenar puntos, identificar segmentos inaccesibles y previsualizar velocidades, animaciones y esperas. Durante las pruebas del juego se pueden mostrar u ocultar las rutas como diagnóstico. Esta visualización no incorpora brújula, orientación ni navegación hacia objetivos de misión (A-132).

### Catálogo, diagnóstico y exportación (D-52 a D-54)

**D-52** Una sección especializada del catálogo de recursos administra eventos, scripts, funciones y rutas. Permite organizar por carpetas, categorías y etiquetas, buscar y filtrar, consultar dependencias y referencias, editar, duplicar, retirar, consultar el historial, ejecutar pruebas asociadas y revisar diagnósticos. Usa las identidades y la autoridad del catálogo existente. La referencia de instrucciones de D-43 describe la API y no asigna identidades de recursos.

**D-53** En compilaciones de prueba de Dreamcast se contempla un modo de diagnóstico que pueda mostrar eventos y scripts activos, errores, variables e interruptores seleccionados, zonas de activación, rutas programadas, cantidad de instrucciones ejecutadas, tiempo de procesamiento por fotograma y memoria consumida por el sistema de eventos. Los instrumentos podrán activarse selectivamente y excluirse de las compilaciones finales. El alcance viable y su costo deberán comprobarse en Dreamcast, incluida la consola real.

**D-54** Antes de exportar se validan sintaxis y tipos, instrucciones incompatibles, referencias inexistentes, dependencias inválidas, problemas de flujo detectables, uso de funciones exclusivas de autoría y limitaciones conocidas del runtime de destino. Se comprueba el cierre de dependencias requerido sin suponer que Dreamcast ofrece todas las capacidades del editor.

Se aplican los diagnósticos estructurados y las reglas de A-77 a A-86 y A-88 a A-92. Se distingue severidad de impacto por operación. La falta de evidencia se informa como evaluación incompleta o no evaluable según corresponda. Un requisito obligatorio ausente impide declarar válida la exportación. Validar, generar y verificar el paquete son operaciones distintas.

## Sistema de novela visual y diálogos (A-134)

Esta sección es la referencia funcional del bloque. Se aprueban **39 decisiones** (N-01 a N-19, N-21 a N-37 y N-39 a N-41). Las [dos propuestas rechazadas](#propuestas-rechazadas-de-a-134) delimitan el alcance. Los [antecedentes de los prototipos](ARCHITECTURE.md#10-antecedentes-narrativos) y los [pendientes P-108 a P-122](TECHNICAL_DECISIONS.md#aspectos-pendientes) se registran por separado. La aprobación no acredita implementación ni disponibilidad en Dreamcast.

### Presentación e identidad

#### N-01. Modalidades de presentación

Las tres modalidades pueden coexistir en un proyecto. Comparten el [modelo de escena 2D, 3D y mixta](SCENE_MODEL.md#presentación-narrativa-en-la-escena) y el [motor central de scripting de A-133](#eventos-y-scripting-a-133).

| Modalidad | Presentación |
|---|---|
| Novela visual completa | Escena independiente con fondos, personajes 2D, diálogos, música y animaciones. Puede ejecutarse sin cargar un escenario 3D. |
| Diálogo sobre escenario 3D | Durante la exploración se mantiene visible el escenario y se superponen cuadros de diálogo, nombres y retratos. |
| Escena narrativa mixta | Personajes y escenarios 3D se combinan con elementos 2D, ilustraciones, retratos, animaciones y movimientos cinematográficos de cámara. |

#### N-02. Diálogos reutilizables

El diálogo es un recurso independiente con UUID estable en su catálogo. Escenas de novela visual, personajes y NPC, interacciones con objetos, eventos, scripts, misiones, combates y secuencias cinematográficas pueden usar la misma definición mediante [referencias calificadas](#4-escenas-y-referencias). Cada vinculación indica en qué contexto se usa. Cada ejecución conserva su propio estado, incluido el punto de lectura, sin duplicar la definición ni compartir progreso por el hecho de usarla.

#### N-03. Intervenciones

Una conversación se organiza en secuencias de intervenciones. Cada una puede indicar hablante o narrador, nombre visible, texto de una o varias páginas, retrato, expresión facial, animaciones, archivo de voz, velocidad de escritura, condiciones de aparición, acciones, eventos y avance manual o automático. Son datos opcionales según el caso, lo que permite representar también pensamientos, monólogos, narraciones y voces de personajes desconocidos. Una página de texto es una unidad de lectura distinta de las [páginas de eventos](#páginas-de-eventos-d-33-a-d-38).

#### N-04. Identidad y presentación del interlocutor

La identidad estable del personaje se conserva aunque cambien su nombre visible, retrato o representación según las condiciones narrativas. La misma persona puede aparecer como `???`, «Policía» y luego «Carlos». Una comunicación anónima puede mostrar «Voz desconocida» y un pensamiento puede omitir el nombre. El retrato puede cambiar, ocultarse o sustituirse por una silueta.

### Personajes y puesta en escena

#### N-05. Expresiones faciales y poses

Cada personaje puede tener una biblioteca reutilizable de poses y expresiones personalizadas, por ejemplo neutral, alegre, triste, enojado, sorprendido, asustado o herido. Una intervención solicita una expresión que puede corresponder a un retrato, un sprite de cuerpo completo, una animación 2D o una pose o animación 3D según la modalidad activa. La resolución de estas correspondencias queda abierta en P-109.

#### N-06. Composición de personajes 2D

Se admiten imágenes completas y capas independientes que se pueden modificar y animar por separado. Cuerpo, vestimenta, cabello, ojos, cejas, boca, accesorios, heridas y otros detalles pueden combinarse con expresiones sin exigir una imagen por combinación. La composición, optimización, forma de almacenamiento y exportación a Dreamcast requieren investigación.

#### N-07. Animaciones automáticas

Cada personaje puede configurar animaciones opcionales de reposo (respirar o parpadear), habla (mover la boca o gesticular), escucha (cambiar postura o mirada), reacción (sorpresa, miedo o enojo) y pensamiento (desviar la mirada o cerrar los ojos). La boca puede seguir la aparición progresiva del texto, la duración del audio o secuencias manuales. No se exige análisis fonético automático.

#### N-08. Posicionamiento

El diseñador puede colocar visualmente personajes 2D en posiciones predefinidas o coordenadas personalizadas, ajustar escala, orientación, inversión horizontal, orden de superposición y transparencia, y animar desplazamientos. Puede guardar distribuciones para dos, tres o más personajes. Las coordenadas deberán integrarse con las [transformaciones de escena](SCENE_MODEL.md#6-transformaciones) de A-16 sin anticipar la relación técnica entre pantalla y mundo.

#### N-09. Enfoque del interlocutor

El sistema puede destacar automáticamente a quien habla. Para ello permite oscurecer a los demás, ampliar al interlocutor activo, cambiar la iluminación o el orden de superposición y aplicar animaciones de énfasis. Los efectos se pueden combinar, personalizar o deshabilitar por intervención. Al finalizar se restaura la apariencia correspondiente a cada instancia.

### Cuadros de diálogo y texto

#### N-10. Estilos reutilizables

El proyecto tiene un estilo predeterminado y cada intervención puede elegir uno particular. Un estilo define posición, dimensiones, imagen de fondo, bordes, transparencia, fuente, tamaño y color del texto, márgenes, espaciado, ubicación del nombre y del retrato, indicador de continuación y animaciones de aparición y desaparición. Se pueden diferenciar conversaciones, pensamientos, narraciones, llamadas telefónicas, mensajes de texto y radio.

#### N-11. Fuentes tipográficas

El proyecto permite importar y administrar varias fuentes como recursos independientes. Se pueden configurar los caracteres disponibles y las fuentes alternativas para los que falten. El repertorio de cada recurso se distingue de los ajustes visuales que los estilos y usos específicos pueden aplicar al texto, como tamaño, escala, espaciado entre caracteres y líneas, color, sombra y contorno. Debe garantizarse la representación de `á é í ó ú ü ñ`, `Á É Í Ó Ú Ü Ñ` y `¿ ¡`. La representación interna y la generación de atlas para Dreamcast quedan en P-111.

#### N-12. Formato enriquecido

Los fragmentos de texto admiten colores, negrita, cursiva, cambios de tamaño y fuente, subrayado, sombras, contornos y efectos animados como vibración o aparición gradual. La edición visual y las instrucciones textuales deben conservar la misma funcionalidad. Quedan abiertas la sintaxis de marcado y su implementación.

#### N-13. Texto dinámico

El texto puede incorporar nombres y atributos de personajes, dinero y otros recursos, nombres de objetos, progreso de misiones, variables y fecha y hora del mundo. Los valores se resuelven durante la ejecución narrativa. El editor permite previsualizarlos con datos de prueba. Por ejemplo, un saludo puede incluir el nombre del jugador y una indicación de cuántos documentos le faltan para la misión. El ejemplo no prescribe una sintaxis.

#### N-14. Paginación

| Modalidad | Distribución del texto |
|---|---|
| Automática | Aprovecha el espacio disponible en cada página. |
| Manual | Respeta la distribución y los saltos del diseñador. |
| Mixta | Conserva los saltos manuales y agrega páginas cuando haga falta. |

El cálculo contempla dimensiones del cuadro, fuente, tamaño, márgenes, espaciado, formato enriquecido y valores dinámicos resueltos. El editor detecta desbordamientos y limitaciones del destino. Nunca se descarta texto silenciosamente. El límite histórico de 16 entradas por instrucción no se adopta. Los límites reales de memoria y presentación requieren evidencia, diagnósticos y políticas de exportación.

#### N-15. Escritura progresiva

La velocidad se configura en caracteres por segundo y es independiente de los fotogramas por segundo. Se admiten pausas automáticas después de signos de puntuación, pausas manuales, cambios de velocidad dentro de una intervención, aparición instantánea y sonidos de escritura por personaje. El procesamiento respeta UTF-8 sin mostrar caracteres multibyte parciales o incorrectos. La segmentación y la representación técnica siguen abiertas.

### Avance y voz

#### N-16. Avance manual

Se recupera el comportamiento de lectura de `Motor_rpg_3d`. Cada pulsación actúa según el estado actual.

| Estado | Efecto del botón de avance |
|---|---|
| Texto apareciendo | Completa al instante la página actual, respetando los fragmentos que el diseñador haya protegido para conservar efectos o sincronizaciones. |
| Página completa con otra a continuación | Pasa a la página siguiente. |
| Última página completa | Finaliza la intervención. |
| Elección pendiente | Espera la selección del jugador. |

#### N-17. Avance automático

Cada página se procesa por separado y se conserva todo su contenido. El diseñador puede elegir uno o combinar varios criterios de avance. Puede fijar un tiempo tras completar la página, calcularlo según la longitud del texto, esperar a que termine la voz o aguardar una señal de otro evento o script. El avance se detiene ante una elección hasta que el jugador decida.

#### N-18. Reproducción de voces

Se admite una grabación para toda la intervención o grabaciones por página, con volumen, retraso inicial y sincronización con el texto y las animaciones faciales. Ante un avance manual anticipado se puede detener la voz, aplicar un fundido de salida o dejar que continúe mientras avanza el diálogo. Formatos, almacenamiento, reproducción simultánea, canales y memoria en Dreamcast quedan pendientes en P-113.

### Conversaciones y decisiones

#### N-19. Elecciones narrativas

Cada opción puede definir texto, condiciones de disponibilidad que consulten otros sistemas, intervención o diálogo de destino, acciones, scripts, consecuencias y registro de la decisión. Las opciones cuyos requisitos no se cumplan pueden ocultarse o mostrarse deshabilitadas. La elección requiere una selección del jugador y se integra con A-132 y A-133.

Respuestas, descubrimientos, decisiones, información revelada, finales de conversación y otros acontecimientos de diálogos o escenas pueden [actualizar directamente misiones y objetivos](#objetivos-y-actualización) sin exigir al diseñador eventos intermedios. Se conservan el [registro de decisiones explícitas e implícitas](#activación-cierre-resultados-y-decisiones), el orden interno estable y determinista de acontecimientos simultáneos y las reglas de cómputo de cada misión y objetivo.

#### N-21. Conversaciones por temas

El jugador puede elegir un tema y volver al listado tras la respuesta, por ejemplo para preguntar por una víctima, investigar un lugar, consultar sobre un sospechoso, mostrar una fotografía o terminar la conversación. Los temas pueden desbloquearse por descubrimientos y depender de objetos, misiones, diálogos y decisiones anteriores. Según la configuración, el sistema puede marcarlos como consultados, permitir su repetición o retirarlos del listado.

#### N-22. Presentación de objetos

En las conversaciones que lo permitan, el jugador puede abrir el inventario y elegir un objeto para mostrarlo al interlocutor. La respuesta puede depender del objeto, las decisiones anteriores, el conocimiento adquirido, las misiones y la relación con ese personaje. El diseñador puede definir respuestas específicas, desbloquear temas, activar eventos y definir respuestas predeterminadas para objetos irrelevantes. Mostrar un objeto no implica consumirlo ni transferirlo. Tales operaciones respetan las reglas de objetos e inventario.

### Historial, controles y continuidad

#### N-23. Historial de diálogos

Cada entrada del historial o *backlog* puede conservar el texto tal como se mostró, los valores dinámicos ya resueltos, el nombre visible, el retrato utilizado, las elecciones realizadas y la voz asociada. Se puede volver a escuchar la voz cuando corresponda. Si después se revela la identidad de «Policía», su intervención anterior sigue mostrando «Policía». La consulta no vuelve a ejecutar eventos, decisiones, recompensas ni consecuencias. El proyecto configura cuántas entradas conservar y si se incluyen en la partida guardada.

#### N-24. Avance rápido

El avance rápido o *skip* puede limitarse a intervenciones ya leídas, abarcar también contenido nuevo o estar deshabilitado. El registro de lectura puede conservarse por partida o compartirse entre partidas del mismo perfil. El avance rápido se detiene ante una elección. Durante el recorrido se ejecutan las acciones y consecuencias necesarias para conservar la coherencia de la partida sin omitir efectos ni duplicar recompensas.

#### N-25. Ocultamiento de la interfaz

El jugador puede ocultar temporalmente cuadros, nombres, indicadores de continuación, botones y controles narrativos. Los personajes, fondos e ilustraciones permanecen visibles. Al recuperar la interfaz se conserva el punto de lectura. La función puede deshabilitarse en determinadas escenas.

#### N-26. Guardado durante conversaciones

Cuando el proyecto lo permita, el guardado debe conservar el diálogo y su versión, intervención, página, progreso de escritura, personajes visibles, expresiones, posiciones, fondos, demás elementos visuales, elecciones pendientes y estado de ejecución de los scripts asociados. Se contempla restaurar el progreso de animaciones y audio cuando sea técnicamente viable.

La carga recupera la continuidad sin repetir decisiones, recompensas, consumos ni eventos ya ejecutados. Se aplican [D-28](#errores-y-continuidad-de-la-partida-d-27-a-d-30) y [D-44](#versiones-y-ciclo-de-vida-d-44-y-d-45). Los puntos seguros, las esperas, el formato de guardado, la restauración y el costo de almacenamiento en VMU siguen abiertos en P-99, P-100 y P-115.

### Fondos, cámaras y transiciones

#### N-27. Fondos multicapa

Una escena puede usar una imagen estática o varias capas independientes. Cielo, edificios lejanos y cercanos, vegetación, primer plano, lluvia, niebla, nieve y otros efectos ambientales pueden tener posición, escala, transparencia, orden de dibujo, animación y velocidad de desplazamiento propios. El desplazamiento relativo de las capas permite simular profundidad mediante *parallax*.

#### N-28. Cámara virtual 2D

La cámara narrativa admite desplazamientos horizontales y verticales, acercamientos y alejamientos, enfoque sobre personajes o detalles del fondo, movimientos suaves, vibraciones y restauración de posición y escala. La interfaz narrativa puede permanecer fija en pantalla. Puede controlarse mediante scripts y [secuencias cinematográficas de A-133](#cámara-y-cinemáticas-d-24-a-d-26). Se distingue de la cámara de juego 3D y de la cámara de edición.

#### N-29. Transiciones y efectos visuales

Se pueden aplicar a fondos, personajes, ilustraciones o escenas completas. Se admiten fundidos de entrada y salida, fundido cruzado entre imágenes, barrido direccional, destello momentáneo, oscurecimiento progresivo, entrada o salida por deslizamiento y corte directo. Duración, dirección y curvas de progresión son configurables cuando correspondan. La representación, disponibilidad y rendimiento de cada efecto en Dreamcast requieren verificación.

### Ilustraciones, galería y video

#### N-30. Ilustraciones especiales

Las ilustraciones especiales o CG son recursos reutilizables invocables desde scripts. Pueden ocupar toda la pantalla o una región, sustituir temporalmente fondos y personajes y mantener visibles los diálogos. Admiten capas animadas, movimientos de cámara, transiciones y sincronización con música, voces, sonidos y eventos. El jugador puede consultarlas en la galería una vez desbloqueadas.

#### N-31. Galería de contenido desbloqueable

El proyecto puede ofrecer desde el menú principal una galería de CG, videos, cinemáticas, escenas narrativas ya vistas, música, pistas de sonido, ilustraciones de personajes y retratos. El contenido puede desbloquearse por acontecimientos narrativos, misiones, decisiones o condiciones específicas. El progreso de la galería puede conservarse entre partidas de un mismo perfil. La reproducción se aísla del progreso real y deja intactos los guardados, misiones, inventarios, decisiones y consecuencias del mundo de cada partida.

#### N-32. Reproducción de video

El diseño amplía el [antecedente de video MPEG con audio en Dreamcast](ARCHITECTURE.md#prototipo-de-dreamcast). Contempla video a pantalla completa, en una región o como fondo animado, con diálogos superpuestos, subtítulos y eventos sincronizados con momentos de la reproducción. El diseñador puede permitir la omisión y configurar acciones diferenciadas para el final y la omisión, respetando D-26 cuando forme parte de una cinemática. Cada modalidad, sus formatos, sincronización, memoria y rendimiento requieren comprobación en destino.

### Localización

#### N-33. Variantes por idioma

El editor permite gestionar en el mismo proyecto un idioma predeterminado y otros adicionales. Pueden variar por idioma diálogos, narraciones, nombres de personajes, opciones de respuesta, subtítulos, imágenes con texto, voces y fuentes. Se conservan las identidades y referencias sin exigir copias de escenas ni scripts por idioma. Si falta una traducción se puede recurrir al idioma predeterminado y generar un diagnóstico. El modelo de recursos localizados, las reglas de resolución, los formatos y la exportación por destino quedan en P-119.

### Herramientas de autoría narrativa

#### N-34. Editor gráfico de diálogos ramificados

El grafo representa intervenciones, elecciones, condiciones, acciones, eventos, consultas de temas, saltos a otros diálogos y finales de conversación mediante nodos y conexiones. Permite ver caminos, reorganizar nodos, editar conexiones, detectar enlaces incompletos y ramas inaccesibles e integrar operaciones de A-133. Los nodos narrativos son distintos de los nodos de una jerarquía 3D. La disposición visual y los metadatos de edición no determinan el formato de ejecución en Dreamcast.

#### N-35. Editor de composición narrativa

El diseñador puede arrastrar y colocar personajes, ubicar fondos e ilustraciones, ajustar escala y transparencia, ordenar capas, cambiar expresiones y poses, editar cuadros de diálogo y configurar movimientos de cámara. Puede previsualizar animaciones y transiciones y reproducir desde una intervención seleccionada. La vista se sincroniza con el grafo de diálogos, los scripts y la línea de tiempo cinematográfica. Las herramientas comparten la información funcional y conservan la equivalencia de las operaciones disponibles entre vistas.

#### N-36. Plantillas narrativas

El editor permite crear plantillas reutilizables para conversaciones de dos o más personajes, interrogatorios, monólogos, llamadas o recuerdos. Pueden conservar distribución de personajes, estilos, fondos, animaciones, transiciones y cámara. Al usarlas se pueden reemplazar recursos y personalizar la escena. Se aplican los principios de las plantillas existentes (A-117 y A-130). El diseñador puede consultar, comparar y recuperar versiones, identificar la que usa cada instancia y detectar cuáles están desactualizadas. Puede actualizar todas las instancias vinculadas o solo las seleccionadas sin perder sus personalizaciones. También puede desvincular instancias.

#### N-37. Simulación y depuración narrativa

Se amplían las [pruebas de misiones](#herramientas-de-autoría-validación-y-simulación) y la [depuración de eventos y scripts](#depuración-y-pruebas-d-39-y-d-40) de A-132 y A-133 en coordinación con P-93, P-105 y P-121. Las simulaciones se mantienen aisladas de partidas, guardados y recursos reales.

- Iniciar una conversación en distintas intervenciones, simular decisiones anteriores, modificar variables temporalmente y preparar inventarios y estados de misiones.
- Recorrer ramas paso a paso, comprobar opciones ocultas o bloqueadas y detectar diálogos inaccesibles, referencias inválidas y ciclos problemáticos. Volver al listado de temas puede ser un ciclo legítimo.
- Comprobar la sincronización entre texto, voces y animaciones, guardar y repetir configuraciones de prueba y consultar la cobertura de caminos narrativos.

### Versiones y dependencias narrativas

#### N-39. Versionado de contenido

Diálogos y escenas narrativas tienen historial de contenido. El editor permite consultar, comparar y recuperar versiones, identificar la utilizada por una conversación en curso y detectar incompatibilidades tras modificar recursos relacionados. Se conserva la versión correspondiente a cada conversación guardada. Los cambios de autoría no modifican automáticamente las conversaciones ya iniciadas. Se distinguen la identidad estable, la versión del contenido y las [versiones de esquema](#6-persistencia-y-versionado) (A-35 y A-36).

#### N-40. Duplicación, retiro y eliminación

Duplicar un diálogo o escena crea una identidad independiente. Se aplican las [reglas de identidad y remapeo](#5-identificadores) a los elementos duplicados, incluidas las entidades de una escena. Solo se remapean referencias internas que correspondan a las copias. Las externas a personajes, imágenes, sonidos y otros recursos se conservan salvo cambio explícito.

El editor identifica las dependencias antes de eliminar, incluidas las referencias necesarias para conversaciones guardadas. Retirar impide usos nuevos y conserva las instancias existentes. La eliminación definitiva exige que no queden referencias dependientes. Rigen las [operaciones recuperables del catálogo](#integridad-compatibilidad-y-escritura) y los principios de D-44 y D-45.

### Validación narrativa previa a la exportación

#### N-41. Comprobaciones por destino

El editor comprueba el contenido y sus dependencias para el alcance de exportación solicitado.

| Área | Comprobaciones |
|---|---|
| Flujo y referencias | Diálogos y ramificaciones inaccesibles, conexiones incompletas, referencias inválidas, personajes y recursos inexistentes. |
| Texto e idiomas | Traducciones faltantes, caracteres sin cobertura en las fuentes disponibles, desbordamientos y problemas de paginación con formato y valores dinámicos. |
| Presentación y medios | Incompatibilidades de audio y video, animaciones y efectos sin soporte en el destino. |
| Memoria | Posibles excesos de RAM y VRAM cuando puedan estimarse, con indicación de la evidencia y sus límites. |

Se aplican [D-53 y D-54](#catálogo-diagnóstico-y-exportación-d-52-a-d-54) y las [reglas de validación y exportación](#integridad-compatibilidad-y-escritura). Los diagnósticos estructurados distinguen severidad, impacto por operación, compatibilidad, evidencia disponible y resultado de validación. No se descarta contenido silenciosamente. Una estimación o una previsualización de Windows no acredita soporte en Dreamcast. Si falta evidencia se informa un resultado incompleto o no evaluable según corresponda. La ausencia de un requisito obligatorio impide declarar válida la exportación. Validar el contenido, generar el paquete y verificarlo son operaciones distintas.

### Propuestas rechazadas de A-134

Estas dos propuestas delimitan el alcance. No forman parte del trabajo pendiente.

#### N-20. Elecciones con límite de tiempo — Propuesta rechazada

El jugador dispone del tiempo que necesite para elegir. No hay temporizador de respuesta, selección automática al vencer un plazo, respuesta predeterminada por inacción, interpretación automática del silencio ni ruta activada por agotamiento del tiempo de respuesta. Los [plazos de misiones y objetivos](#recompensas-y-plazos) y los [vencimientos de esperas de scripts](#invocaciones-y-esperas-d-12-a-d-15) mantienen sus propias reglas. Un vencimiento no puede decidir por el jugador.

#### N-38. Importador de escenas de VisualNovel_v6 — Propuesta rechazada

Se descarta el importador automático de escenas JSON de `VisualNovel_v6`. No se exige convertir scripts antiguos ni admitir directamente todos los JSON históricos. Tampoco se incorporan migraciones específicas desde ese prototipo. A-08 permite estudiar sus algoritmos y recuperar conceptos de autoría, ejecución y comportamientos que ya funcionaban en Dreamcast. JSON sigue siendo un candidato sin que el formato histórico sea obligatorio. La representación futura sigue abierta conforme a A-133 y P-95.

## Interfaces de usuario, menús y HUD (A-135)

Esta sección reúne las **25 decisiones funcionales** para un juego de un jugador. El HUD presenta información durante el juego. Puede combinar elementos fijos, indicadores del mundo y controles interactivos. Las capacidades se diseñan para el futuro. Los [antecedentes de los menús](ARCHITECTURE.md#11-antecedentes-de-interfaces-menús-y-hud) ilustran casos concretos. Los [pendientes P-123 a P-133](TECHNICAL_DECISIONS.md#aspectos-pendientes) mantienen abiertos los contratos técnicos y las pruebas por destino.

### Composición y presentación

#### UI-01. Editor visual de interfaces reutilizables

En la aplicación de Windows, el autor podrá componer menús y HUD gráficamente, registrar cada definición en el catálogo y reutilizarla en distintas escenas. Podrá asociarla a estados del juego y abrirla o controlarla mediante [eventos de A-133](#eventos-y-scripting-a-133). Los scripts podrán cambiar contenido, visibilidad y comportamiento. La definición será independiente de Qt y del renderizador de destino.

#### UI-02. Interfaces superpuestas y composición por capas

Podrán coexistir varias interfaces. El autor determinará por separado el orden de dibujo, si una interfaz permanece visible al abrir otra, si bloquea los controles del personaje, si impide interactuar con otras interfaces y si pausa el juego. Una capa encima de otra puede dejar pasar las acciones. Por ejemplo, un inventario puede pausar el mundo y una notificación puede superponerse sin interrumpir la exploración.

Se mantienen [D-23](#concurrencia-y-cancelación-d-21-a-d-23) y [D-30](#errores-y-continuidad-de-la-partida-d-27-a-d-30). Al pausar el juego se suspenden los eventos de juego, sus esperas, temporizadores, movimientos y animaciones. Los scripts del menú de pausa y de su interfaz pueden continuar. Los [plazos de misiones y objetivos](#recompensas-y-plazos) solo se detienen al pausar el juego. Siguen corriendo durante la suspensión de una misión, un evento o una interfaz si el juego sigue activo.

#### UI-03. Biblioteca extensible de componentes

La biblioteca incluirá imagen, texto estático o dinámico, botón, panel, lista, cuadrícula, barra de progreso, deslizador, casilla de verificación, selector, pestañas, cursor, indicador numérico y vista de modelo 3D. El autor podrá personalizar apariencia, dimensiones, posición, visibilidad y comportamiento. Se admitirán nuevos tipos. La viabilidad de representar un modelo 3D dentro de una región de la interfaz en Dreamcast requiere una investigación propia, independiente de la proyección de indicadores de UI-09.

#### UI-04. Posicionamiento y distribución

En una misma interfaz se podrán combinar coordenadas absolutas, posiciones proporcionales a la pantalla o al contenedor y anclajes a esquinas, bordes o centro. Los paneles podrán anidarse y distribuir elementos en vertical, horizontal o cuadrícula, con márgenes, separación, alineación y dimensiones fijas o proporcionales. El lienzo permitirá arrastrar y soltar, usar guías visuales y ajustar a una cuadrícula.

#### UI-05. Resolución de referencia y adaptación

Cada proyecto podrá elegir una resolución de diseño y previsualizar otras resoluciones y relaciones de aspecto. Se ofrecerán escalado proporcional, adaptación por anclajes, espacio de diseño fijo, distribuciones alternativas y márgenes de seguridad para el recorte de los bordes de pantalla (*overscan*). Los 640 × 480 en 4:3 del prototipo sirven como referencia inicial. Se validará la salida real de cada destino sin presuponer HD ni pantalla panorámica en Dreamcast.

#### UI-06. Estilos y temas visuales

Un estilo reutilizable podrá definir colores, transparencias, texturas, fondos, bordes, marcos, fuentes, tamaños, iconos, cursores, animaciones y sonidos de navegación, confirmación y cancelación. Contemplará los estados normal, seleccionado, presionado y deshabilitado. Los temas agruparán estilos. El proyecto podrá elegir un tema predeterminado, ofrecer alternativas y admitir personalizaciones por interfaz o componente.

Los cambios compartidos se propagarán a los usos vinculados respetando sus personalizaciones. Por ejemplo, cambiar el marco común podrá actualizar todos los botones vinculados y conservar el tamaño particular de uno de ellos. Se compartirán los recursos de [estilos, fuentes y texto de A-134](#cuadros-de-diálogo-y-texto).

### Datos, controles y contexto espacial

#### UI-07. Vinculación dinámica con datos del juego

Se podrán vincular propiedades de componentes a recursos, estadísticas, inventarios, habilidades, retratos, munición, misiones y disponibilidad de acciones. Los cambios de datos actualizarán la presentación automáticamente, sin escribir un script para cada actualización. Las condiciones podrán modificar apariencia, visibilidad y disponibilidad.

Las vinculaciones consultan los datos que el sistema permite presentar. Para modificar el juego se solicitará una acción autorizada o se usará un script que invoque las reglas del sistema responsable. La interfaz carece de acceso de escritura directo al estado interno. Por ejemplo, habilitar el botón de uso de un objeto no garantiza que siga disponible al confirmar.

#### UI-08. Navegación mediante controles

Toda interfaz interactiva podrá operarse con mando sin depender del ratón. La navegación automática según la distribución podrá combinarse con conexiones manuales por dirección. Se configurarán selección inicial, recorrido circular, memoria de selección y posibilidad de enfocar elementos deshabilitados para consultar su ayuda sin ejecutarlos.

La interfaz utilizará acciones lógicas de confirmación, cancelación, cambio de pestaña y acciones personalizadas. El sistema de controles resolverá las asignaciones físicas por dispositivo. Al liberar una restricción se respetarán las demás restricciones activas de A-133. La gestión del foco o de los controles no podrá interrumpir una habilidad iniciada en combate táctico o exploración libre (A-120).

#### UI-09. HUD fijo y elementos vinculados al mundo 3D

Será posible [combinar elementos de pantalla 2D, referencias 3D proyectadas a pantalla y elementos integrados en el espacio 3D](SCENE_MODEL.md#interfaces-y-hud-en-la-escena). Se podrá indicar una entidad, nodo o posición de referencia, desplazamiento relativo, orientación fija o hacia la cámara, tamaño constante en pantalla o dependiente de la distancia, distancia máxima, ocultamiento por obstáculos o dibujo superpuesto. Eventos y estados podrán condicionar la visibilidad. Los nodos se resolverán en la instancia importada correspondiente. Se evaluará el costo por destino.

El [diario de A-132](#diario-e-interfaz-del-jugador), los avisos y los indicadores respetarán la visibilidad de los objetivos y el seguimiento de un solo objetivo a la vez. Un marcador sobre una puerta no añade brújula, rutas ni navegación hacia objetivos. La dificultad, si se muestra, sigue siendo informativa.

### Reutilización y flujo de interacción

#### UI-10. Plantillas y componentes compuestos

Un estilo configura la presentación y un tema agrupa estilos. Una plantilla reutiliza una composición, desde una casilla hasta un menú completo, con jerarquía, distribución, estilos, animaciones, vinculaciones, acciones, condiciones, scripts y navegación. Cada instancia podrá recibir parámetros y mantendrá su propio estado.

El autor podrá consultar el historial, comparar y recuperar versiones, identificar la versión usada y localizar usos desactualizados. Podrá actualizar todas las instancias vinculadas o solo las seleccionadas, conservar las personalizaciones y desvincular una instancia para que deje de recibir cambios de la plantilla (UI-24).

#### UI-11. Ciclo de vida y eventos

| Estado | Efecto sobre la instancia |
|---|---|
| Cerrada | Finaliza la instancia. |
| Abierta | Está disponible según las reglas de visibilidad e interacción. |
| Oculta | Conserva su estado sin representación visible. |
| Suspendida | Conserva su estado sin aceptar interacción. Puede seguir visible. |

Mediante A-133 se podrán configurar acciones de apertura, cierre, aparición, ocultamiento, selección, pérdida de selección, confirmación, cancelación, cambio de valor, habilitación y deshabilitación. Por ejemplo, una ventana de confirmación suspende el inventario, que permanece visible detrás de ella. Al cancelar, el inventario recupera el control con la selección anterior. Si la colección cambió, se aplica la regla de selección de UI-14.

Suspender la interfaz afecta a su interacción. La suspensión de eventos y la de misiones se rigen por sus propios contratos. La pausa del juego se configura aparte en UI-02. El modelo técnico de transiciones sigue abierto.

#### UI-12. Animaciones y transiciones

Se podrán animar interfaces completas y componentes. Las propiedades incluyen posición, escala, rotación, transparencia, color, dimensiones, fotogramas de sprites y representación de valores en barras e indicadores. El autor controlará duración, interpolación, retraso, repetición, reproducción inversa, combinación y sincronización con sonidos o eventos.

Se reutilizarán los sistemas comunes de animación y línea de tiempo para previsualizar las secuencias. Una barra de vida podrá animarse después de que combate resuelva el daño. El final de la animación no vuelve a aplicarlo. Los efectos deberán validarse en destino.

#### UI-13. Historial de navegación

Cada interfaz podrá participar o quedar fuera del recorrido, como puede ocurrir con el HUD, las notificaciones y los indicadores. Se podrá abrir otra interfaz, regresar, reemplazar la actual, retroceder hasta una específica y cerrar el recorrido completo. Se conservarán la selección, la pestaña, el desplazamiento de las listas y el contexto pertinente.

Al regresar se presentarán los datos actuales. Si se consumió un objeto, volver al inventario reflejará ese consumo. Este historial es independiente del guardado de partida y del [historial de diálogos](#n-23-historial-de-diálogos). No revierte operaciones del juego ni prescribe una estructura de almacenamiento.

#### UI-14. Generación dinámica de componentes

Se podrán representar colecciones de inventario, comercios, habilidades, equipo, misiones, enciclopedia, partidas y miembros del grupo mediante plantillas. Se configurarán origen, filtros, orden, espacios vacíos, cantidad visible, desplazamiento, paginación y respuesta de la selección a altas o bajas. Filtrar u ordenar la vista preservará la colección original y las reglas de inventario. Se evaluarán las listas vacías, la reutilización de componentes visibles y sus costos en Dreamcast sin fijar una estrategia.

#### UI-15. Confirmaciones y resultados tipados

Las ventanas serán reutilizables y personalizables. Podrán devolver confirmación, cancelación, selección individual o múltiple, cantidad, texto o un resultado personalizado. El sistema o script invocador podrá esperar y continuar según el resultado. Se compartirán las [esperas y resultados](#invocaciones-y-esperas-d-12-a-d-15), la cancelación y el tratamiento de errores de A-133.

Incluso con confirmación, el sistema responsable validará la operación con los datos vigentes antes de ejecutarla. Por ejemplo, al recibir una cantidad de compra, comercio comprobará las existencias y los recursos disponibles. Volver al menú tras un fallo no convierte el intento en una compra.

### Información y configuración del proyecto

#### UI-16. Notificaciones y mensajes temporales

Los sistemas del motor, eventos y scripts podrán emitir avisos. Se configurarán plantilla, posición, sonidos, animaciones, duración fija o permanencia hasta confirmación, prioridad, máximo simultáneo, presentación concurrente o en cola, agrupación de mensajes repetidos y condiciones de aparición y ocultamiento. Mostrar o agrupar avisos no repetirá el acontecimiento ni otorgará de nuevo una recompensa.

La duración de un aviso o el plazo de una espera de A-133 no habilita elecciones narrativas temporizadas ni respuestas por inacción. Siguen vigentes las [exclusiones N-20 y N-38](#propuestas-rechazadas-de-a-134), incluido el rechazo del importador de escenas de `VisualNovel_v6`.

#### UI-17. Ayudas contextuales e indicadores de controles

El autor podrá mostrar descripciones, requisitos, restricciones, motivos de deshabilitación, acciones disponibles y ayuda para exploración, combate y tutoriales. Los iconos se actualizarán según el dispositivo y la asignación de acciones lógicas. Las ayudas e indicaciones admitirán personalización y desactivación dentro de los límites de UI-20.

Se respetarán las reglas de conocimiento, precisión y visibilidad (A-106 a A-111). Por ejemplo, si el jugador solo conoce un indicio de vulnerabilidad, ni la ayuda ni un indicador de combate revelarán su valor exacto. Tampoco presentarán como actual un valor invalidado por una transformación.

#### UI-18. Interfaces predeterminadas del proyecto

El proyecto dispondrá de plantillas funcionales iniciales, opcionales, modificables y reemplazables. Cada función se podrá asignar a una interfaz mediante una referencia estable de catálogo. La previsión de una plantilla no acredita que su subsistema esté implementado.

| Área | Interfaces previstas |
|---|---|
| Acceso y partida | Inicio, nueva partida, selección de partida, pausa, guardado y carga de partidas. |
| Personajes y progreso | Inventario, equipo, habilidades, estadísticas, desarrollo, experiencia y niveles. |
| Consulta y exploración | Misiones, enciclopedia, historial de diálogos, HUD de exploración, interacción y recursos. |
| Combate | Comandos tácticos, objetivos de combate, orden de turnos y combatientes. |
| Comercio | Comercio y elección de cantidades. |
| Configuración | Audio, controles, pantalla e idioma. |
| Conversaciones | Diálogos, elecciones y temas de conversación según A-134. |
| Resultados y transiciones | Victoria, derrota, Game Over, pantalla de carga y espera. |
| Galerías | Imágenes, videos y música. |

#### UI-19. Interfaces según el contexto

Una función podrá utilizar la misma interfaz en todos los contextos o tener variantes por modo de juego, escena, ubicación, personaje, vehículo, transformación o estado. Podrán intervenir condiciones, variables, interruptores, eventos y scripts. Las condiciones y prioridades determinarán la variante aplicable. Si ninguna corresponde, se usará la predeterminada cuando exista.

Las variantes compartirán los datos del juego y respetarán las reglas del contexto. Por ejemplo, cambiar del HUD de exploración al táctico mantiene el estado del personaje y las restricciones de uso de sus habilidades (A-127). Los ejemplos de contexto no aprueban mecánicas nuevas.

#### UI-20. Personalización por el jugador

El autor elegirá qué propiedades exponer al jugador, sus límites y valores predeterminados. Podrá ofrecer escala y opacidad del HUD, visibilidad de indicadores, tamaño del texto, temas alternativos, intensidad o desactivación de animaciones decorativas, colores, contraste y posición de elementos autorizados. Podrá proteger indicaciones indispensables. Las preferencias se integrarán con la futura configuración y persistencia del juego. Quedan abiertos el soporte y el formato.

#### UI-21. Localización de interfaces

Se compartirá la [localización de A-134](#localización) para textos, botones, títulos, descripciones, imágenes y texturas con texto, fuentes, caracteres, formatos de números, fechas y cantidades, sonidos y voces. Se podrán ajustar las distribuciones por idioma sin duplicar menús. El editor permitirá previsualizar las variantes y detectar desbordamientos, traducciones ausentes y glifos faltantes. Cambiar de idioma conservará identidades, referencias, acciones y scripts.

### Autoría, integridad y destino

#### UI-22. Herramientas del editor visual

La aplicación principal de Windows integrará lienzo, árbol jerárquico, inspector de propiedades, biblioteca de componentes y plantillas, explorador de recursos, editores de vinculaciones, navegación y eventos, línea de tiempo y previsualización. Compartirá el catálogo y las herramientas existentes de autoría. Los bocetos previos son ilustrativos.

Se admitirán selección múltiple, copiar, pegar, duplicar, alinear, distribuir, guías, zoom, bloqueo de edición, deshacer y rehacer. Las modificaciones se regirán por las [operaciones recuperables de A-93 a A-96](#operaciones-y-consistencia-a-93a-96). El bloqueo de edición es una herramienta del autor, independiente de la disponibilidad del componente durante la partida.

#### UI-23. Simulación y depuración

Desde el editor se podrán simular personajes, inventarios, habilidades, misiones y variables sin iniciar una partida completa ni compilar o exportar por cada cambio. Se probarán teclado y mando, apertura, cierre, suspensión y superposición de capas. El autor podrá inspeccionar límites, anclajes, jerarquía, orden de dibujo, foco, vinculaciones, condiciones y valores resueltos, y consultar un registro de eventos, acciones y scripts.

Los escenarios de prueba podrán guardarse, repetirse, pausarse y recorrerse paso a paso. Se reutilizarán la [simulación de misiones](#herramientas-de-autoría-validación-y-simulación), la [depuración de eventos](#depuración-y-pruebas-d-39-y-d-40) y las [pruebas narrativas](#n-37-simulación-y-depuración-narrativa). La ejecución estará aislada del contenido original y de las partidas reales. La previsualización en Windows no acredita el comportamiento en consola.

#### UI-24. Identidad, versiones y dependencias

Interfaces, plantillas, estilos y temas tendrán cada uno UUID propio en el catálogo responsable. Las referencias conservarán tipo, catálogo y UUID. Los componentes de interfaz serán subrecursos de su definición, identificados por `(parentResourceUuid, subresourceUuid)` conforme al [contrato de identidad](#5-identificadores). Esto mantiene A-26 para los componentes de entidades de escena. Cada instancia de interfaz o plantilla tendrá identidad contextual y estado independiente. Renombrar o reordenar conservará las referencias.

El editor permitirá consultar, comparar y recuperar versiones. El historial de contenido se distinguirá de las versiones de esquema de proyecto y catálogo de A-35. Al duplicar se crearán identidades nuevas y se remapearán las referencias internas dentro de la copia, incluidas las conexiones de navegación. Se conservarán las externas según el contrato general de remapeo tipado y contextual.

Se rastrearán dependencias y usos. Retirar un recurso impedirá nuevos usos y preservará los existentes. Antes de eliminarlo se comprobarán las referencias. Se diagnosticarán conflictos, incompatibilidades y referencias rotas. Se conservarán los datos desconocidos y se bloquearán las escrituras que no permitan preservarlos.

#### UI-25. Validación y exportación a Dreamcast

Se aplicarán los [diagnósticos y reglas generales de validación y exportación](#integridad-compatibilidad-y-escritura) a las interfaces requeridas y al cierre de sus dependencias. El informe distinguirá el alcance evaluado y lo que no pudo comprobarse.

| Área | Comprobaciones |
|---|---|
| Estructura y datos | Referencias, ciclos jerárquicos, orígenes y tipos de vinculaciones, eventos y funciones que requieren una interfaz asignada. |
| Interacción | Navegación con mando, acceso a las acciones, prioridades y recepción de controles entre capas y sistemas. Un recorrido circular configurado es válido. |
| Presentación | Recortes involuntarios según resolución, márgenes y visibilidad intencional. Verificar localización, fuentes, glifos y espacio con los valores resueltos. |
| Recursos y compatibilidad | Cuando sea posible, estimar RAM y VRAM, analizar texturas y atlas, fuentes, componentes simultáneos, animaciones, transparencia, efectos, vistas de modelos 3D y compatibilidad del renderizador. Investigar acumulación de recursos al abrir y cerrar repetidamente. |

Cada diagnóstico indicará el elemento afectado, causa, consecuencias, impacto sobre la operación y acciones seguras. Se explicitará toda conversión o pérdida prevista según las políticas generales (P-58 a P-60). Se prohíben las degradaciones silenciosas. Una dependencia obligatoria sin resolver impide declarar válida la exportación. Validar, generar el paquete y verificarlo son operaciones distintas.

Se separarán estimaciones, capacidades desconocidas y resultados medidos, sin fijar presupuestos por interfaz ni prometer compatibilidad. La [hoja de ruta](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast) prevé contrastar el entorno local de KallistiOS, situado aproximadamente en noviembre de 2025, con pruebas en Flycast y en Dreamcast real. En cada prueba se verificarán las revisiones efectivas del entorno y del contenido.

## Sistema de controles y dispositivos de entrada (A-136)

El usuario aprobó las **16 decisiones funcionales IN-01 a IN-16**, sin rechazos dentro del bloque. Esta sección es la referencia para un juego de un solo jugador. El [flujo de entrada](ARCHITECTURE.md#controles-y-sistemas-de-juego) separa el estado físico, la intención del jugador y la ejecución de la acción de juego. Los [antecedentes de los prototipos](ARCHITECTURE.md#12-antecedentes-de-controles-y-dispositivos-de-entrada) aportan casos de prueba. El diseño técnico y la verificación por destino siguen abiertos en [P-134 a P-142](TECHNICAL_DECISIONS.md#aspectos-pendientes).

### Acciones y contextos

#### IN-01. Sistema centralizado de acciones lógicas

El sistema de entrada resolverá acciones lógicas independientes del dispositivo. Cada proyecto podrá ampliar el conjunto de acciones y definir las suyas. Windows y Dreamcast compartirán las definiciones. Varios controles físicos podrán activar una misma acción y un mismo control podrá representar acciones distintas según el contexto.

Los sistemas de juego, las interfaces, los eventos y los scripts utilizarán esas acciones sin depender de teclas o botones concretos. Los [indicadores de UI-17](#ui-17-ayudas-contextuales-e-indicadores-de-controles) reflejarán las asignaciones vigentes. Quedan abiertas las asignaciones físicas.

#### IN-02. Contextos de entrada

Cada contexto determinará qué acciones están disponibles y cómo se asignan los controles. El proyecto podrá crear contextos propios. Exploración libre, combate táctico, menús, diálogos, reproducción de video y cinemáticas son ejemplos. Los sistemas, eventos y scripts podrán activarlos y desactivarlos durante la ejecución. Podrán coexistir varios contextos activos y procesar acciones compatibles de distintos contextos.

#### IN-03. Prioridades y consumo de entradas

Cada contexto tendrá prioridad configurable. Los eventos y scripts podrán modificar temporalmente las prioridades. El sistema resolverá los empates de forma explícita y determinista. La regla de procesamiento se configurará por contexto y acción.

| Regla | Efecto en el contexto actual | Efecto sobre la misma entrada en otros contextos |
|---|---|---|
| Consumir | Procesa la entrada. | Impide que la procesen los de menor prioridad. |
| Compartir | Procesa la entrada. | Permite que otros también la procesen. |
| Ignorar | Deja pasar la entrada sin procesarla. | Permite que continúe hacia otros contextos. |
| Bloquear | Impide que la entrada produzca acciones. | También impide que produzca acciones en los de menor prioridad. |

Consumir conserva el estado físico del dispositivo. Las reglas se coordinan con la [superposición de capas](#ui-02-interfaces-superpuestas-y-composición-por-capas), la [navegación y el foco](#ui-08-navegación-mediante-controles) y el [estado de interacción](#ui-11-ciclo-de-vida-y-eventos) de A-135. El orden de dibujo por sí solo no reparte las entradas. Ninguna prioridad permite eludir restricciones de habilidades, combate, eventos u otros sistemas.

### Activación y tratamiento de los controles

#### IN-04. Tipos de activación de acciones

El autor podrá configurar ocho modalidades. Las temporizaciones serán independientes de la frecuencia de fotogramas.

| Modalidad | Qué se reconoce o configura |
|---|---|
| Pulsación | El instante en que se presiona el control. |
| Liberación | El momento en que se suelta el control. |
| Mantenida | El estado mientras el control sigue activo. |
| Repetición | El retraso inicial y el intervalo entre repeticiones. |
| Pulsación prolongada | La duración mínima de la pulsación. |
| Pulsación múltiple | La cantidad de pulsaciones y el tiempo máximo entre ellas. |
| Combinación de controles | Los controles que forman la combinación. |
| Analógica | La intensidad o dirección y los umbrales aplicables. |

La activación expresa una intención. Por ejemplo, si se repite una solicitud de habilidad, el sistema de habilidades sigue comprobando sus costos, límites y tiempos de reutilización. No se fijan valores predeterminados.

#### IN-05. Prevención de entradas heredadas entre contextos

Al cambiar de contexto, el tratamiento de un control que siga activo se podrá configurar por contexto, acción y transición. En todos los casos se conservará el estado físico real del dispositivo.

| Modalidad | Cuándo podrá utilizarse la entrada en el contexto de destino |
|---|---|
| Esperar liberación y nueva pulsación | Después de soltar el control y volver a pulsarlo. |
| Conservar estado | El control mantenido podrá seguir actuando según las reglas del destino. |
| Esperar retorno a posición neutra | El control deberá volver a la posición neutra antes de admitir una nueva activación. |

Cuando la transición lo requiera, se impedirán las activaciones heredadas y se reiniciarán las temporizaciones de repetición o pulsación prolongada. Por ejemplo, al pasar de video a menú, se puede exigir una nueva pulsación para que el control usado para omitir el video no confirme también una opción. La prevención de confirmaciones accidentales no dependerá de retrasos artificiales. También se contemplan los cambios entre menú, diálogo, exploración y combate.

#### IN-06. Procesamiento de controles analógicos

La configuración será independiente del dispositivo. Para los *sticks* se podrán ajustar zona muerta radial o por eje, sensibilidad, curva de respuesta, inversión de ejes, umbral de saturación y normalización de direcciones diagonales. Según el contexto se podrá interpretar el movimiento de forma continua o convertirlo en direcciones discretas. La conversión digital tendrá umbrales configurables de activación y liberación para evitar oscilaciones.

Los gatillos analógicos podrán expresar intensidad variable o actuar como controles digitales. La intensidad por sí sola no determina la velocidad del personaje ni permite superar sus capacidades o restricciones. Quedan abiertos los algoritmos, las curvas matemáticas, los valores predeterminados y el tratamiento concreto en KallistiOS.

### Perfiles, restricciones y movimiento

#### IN-07. Perfiles de controles y reasignación de acciones

Los perfiles reutilizables reunirán asignaciones y ajustes de entrada. Podrá haber varios perfiles por dispositivo y un perfil predeterminado. El autor podrá duplicar y modificar perfiles, asignar controles por contexto y asociar varios controles a una acción. Podrá autorizar la reasignación por el jugador y proteger asignaciones. Se podrá restablecer la configuración original.

El sistema detectará conflictos teniendo en cuenta los contextos y las reglas de procesamiento. No eliminará ni sustituirá asignaciones automáticamente. Los indicadores reflejarán los cambios vigentes. Las preferencias del jugador persistirán con independencia de las partidas guardadas. El uso de la VMU y los formatos quedan pendientes.

#### IN-08. Bloqueo temporal de controles

Los sistemas, eventos y scripts podrán aplicar bloqueos selectivos, temporales, acumulables e independientes. Cada bloqueo identificará las acciones o grupos de acciones afectados, los contextos a los que se aplica, la duración o condición de finalización, el responsable y las condiciones de liberación.

Varios responsables podrán bloquear la misma acción a la vez. Liberar un bloqueo conservará los demás y aplicará IN-05. Esto respeta las [restricciones de D-23](#concurrencia-y-cancelación-d-21-a-d-23). La regla «Bloquear» de IN-03 se refiere al paso de una entrada entre contextos. Aquí se controla la disponibilidad de acciones mientras duren los bloqueos.

El bloqueo de controles se distingue de la pausa del juego, la visibilidad de las interfaces, las restricciones funcionales, el movimiento programado y la ejecución de scripts. Por ejemplo, bloquear el desplazamiento manual puede dejar que un evento guíe al personaje por una ruta permitida.

#### IN-09. Interpretación direccional del movimiento

La dirección se podrá interpretar respecto del **escenario**, de la **cámara** o del **personaje**. La modalidad se configurará por proyecto, contexto o acción y podrá cambiarse mediante eventos y scripts. Se aplicará al desplazamiento continuo y, cuando corresponda, al cursor táctico discreto. El cursor relativo a la cámara conserva el antecedente de `Motor_rpg_3d`.

Si la cámara cambia de orientación mientras se mantiene una dirección, se podrá recalcular la dirección inmediatamente o conservar la anterior hasta que el jugador suelte el control o vuelva a la posición neutra. La interpretación respetará las [reglas de movimiento de la escena](SCENE_MODEL.md#controles-y-entidades-en-la-escena). Se mantienen las superficies transitables, conexiones entre alturas, capacidades, transiciones y restricciones de cada modo.

### Dispositivos y plataformas

#### IN-10. Detección, desconexión y reconexión de dispositivos

El sistema gestionará de forma centralizada la disponibilidad de dispositivos. Al desconectarse uno, neutralizará sus entradas y cancelará sus temporizaciones pendientes. Evitará tanto los estados mantenidos indefinidamente como las acciones de liberación involuntarias.

El proyecto podrá configurar y combinar las respuestas ante una desconexión. Podrá pausar la partida o mantener la ejecución, mostrar una advertencia, permitir otro dispositivo compatible y ejecutar eventos o scripts. Al reconectar se recuperarán las asignaciones correspondientes y se aplicará IN-05.

Una desconexión no cancela una habilidad iniciada. Se mantienen la resolución íntegra de A-120 y las [reglas de pausa de D-30](#errores-y-continuidad-de-la-partida-d-27-a-d-30). Cambiar de dispositivo sigue siendo una operación de un único jugador. La detección concreta mediante Maple y KallistiOS requiere investigación y pruebas.

#### IN-11. Compatibilidad entre dispositivos y plataformas

Las mismas acciones lógicas se usarán con teclado y mandos compatibles en Windows y con el mando original de Dreamcast como referencia del destino. Windows permitirá simular las capacidades y limitaciones de los dispositivos de Dreamcast.

Se detectarán acciones indispensables sin asignación compatible, controles físicos inexistentes, combinaciones imposibles, entradas analógicas sin alternativa compatible cuando se necesite e interfaces inaccesibles con los controles disponibles. Se informarán las incompatibilidades sin reasignar automáticamente ni eliminar funciones en silencio. Quedan abiertas las bibliotecas de entrada de Windows. No se exige soporte de periféricos adicionales de Dreamcast.

### Eventos y herramientas de autoría

#### IN-12. Consulta de entradas mediante eventos y scripting

Desde el [motor común de A-133](#scripting-centralizado-d-16-a-d-20), los eventos y scripts podrán consultar la activación, liberación, estado mantenido y duración de una acción, su intensidad y dirección analógicas, su disponibilidad y bloqueo, la inactividad del jugador y las asignaciones vigentes. Podrán esperar acciones, reaccionar ante ellas, activar o desactivar contextos y solicitar o liberar bloqueos.

Los eventos y scripts respetarán las prioridades, el consumo, los bloqueos y las restricciones en todas estas operaciones. Un script no podrá recuperar una entrada consumida para provocar una acción involuntaria. Consultar la inactividad no permite decidir una [elección narrativa por el jugador](#propuestas-rechazadas-de-a-134). Se conservan las instrucciones propias de movimiento programado, uso de habilidades y manipulación de interfaces. El lenguaje, la sintaxis y la API siguen abiertos.

#### IN-13. Editor visual de controles

La aplicación principal de Windows incluirá una sección de controles con las siguientes herramientas.

- Catálogo de acciones con búsqueda y filtrado, editor de contextos y editor de perfiles con opción de duplicarlos.
- Captura directa de entradas físicas para asignarlas, detección de conflictos y biblioteca de indicadores gráficos de controles.
- Inspectores de tipos de activación y de transiciones, configuración analógica, deshacer y rehacer.

Los editores de eventos, scripting e interfaces utilizarán las mismas definiciones de acciones. El diseño de ventanas, widgets y clases Qt queda abierto.

#### IN-14. Simulación, pruebas y depuración

El editor permitirá probar entradas de forma aislada sin iniciar una partida completa, compilar ni exportar. Reutilizará la [infraestructura común de simulación y depuración](#ui-23-simulación-y-depuración).

| Monitor | Información observable |
|---|---|
| Dispositivos | Estado físico, conexiones y desconexiones, valores analógicos originales y procesados. |
| Acciones | Activaciones, contextos activos, prioridades y temporizaciones. |
| Procesamiento | Entradas consumidas, compartidas, ignoradas y bloqueadas, con los responsables de los bloqueos. |

Se podrán registrar secuencias de entradas y acontecimientos, guardar las pruebas, reproducirlas, ejecutarlas paso a paso y comparar los resultados esperados con los obtenidos. Las pruebas dejarán intactos los datos originales del proyecto y las partidas reales. Probar en Windows no sustituye las pruebas en Flycast y en Dreamcast real.

### Identidad y validación por destino

#### IN-15. Identidad, versionado y dependencias

Las acciones, los contextos y los perfiles tendrán identidades persistentes independientes de sus nombres visibles. El autor podrá consultar las dependencias y el historial de cada definición, comparar y recuperar versiones, duplicar con identidad nueva y retirar la definición conservando los usos existentes. La eliminación definitiva solo será posible si las dependencias lo permiten. Se detectarán referencias inexistentes o incompatibles.

| Ámbito | Contenido y límites |
|---|---|
| Definiciones del proyecto | Acciones, contextos y perfiles reutilizables sujetos a las [reglas de identidad del catálogo](#5-identificadores). |
| Preferencias persistentes del jugador | Ajustes y reasignaciones autorizados, independientes de las partidas. Mantienen intactas las definiciones originales. |
| Estado mutable de ejecución | Pulsaciones, valores analógicos, temporizaciones, contextos activos y bloqueos vigentes. Una pulsación física no se convierte en preferencia permanente. |

Tras una actualización se detectarán las preferencias incompatibles sin sustituirlas silenciosamente. El catálogo general y el historial de versiones serán los mismos que para el resto del proyecto, sin mecanismos paralelos. El historial de contenido se distingue de las [versiones de esquema](#6-persistencia-y-versionado) de A-35. La granularidad de versionado, el tratamiento de incompatibilidades y los formatos quedan pendientes.

#### IN-16. Validación y exportación

Se aplicarán los [diagnósticos y la validación general](#integridad-compatibilidad-y-escritura) al contenido y las dependencias del alcance solicitado, en coordinación con [UI-25](#ui-25-validación-y-exportación-a-dreamcast). Las comprobaciones distinguirán errores demostrables por análisis estático y riesgos dinámicos que requieran simulación o pruebas.

| Área | Qué comprobar |
|---|---|
| Definiciones y dispositivos | Referencias, asignaciones indispensables y compatibilidad física según IN-11. |
| Contextos | Prioridades, conflictos, consumo incompatible y bloqueos que puedan impedir continuar. |
| Activación y transiciones | Temporizaciones y combinaciones inválidas, configuraciones analógicas incoherentes y entradas heredadas problemáticas. |
| Interacción | Acceso a las interfaces con los controles disponibles y reasignaciones que dejen acciones indispensables inaccesibles. |

Por ejemplo, una referencia inexistente puede detectarse sin ejecutar el juego. Para comprobar si un menú pierde toda vía de salida al coincidir dos bloqueos de scripts puede hacer falta reproducir la secuencia. Se informará qué pudo verificarse. Un requisito obligatorio ausente impide declarar válida la exportación. La exportación no hará reasignaciones automáticas. Tampoco eliminará ni modificará funcionalidades de forma silenciosa.

En Dreamcast se evaluarán las capacidades físicas de los dispositivos admitidos, la frecuencia y el costo de procesamiento, el uso de memoria, las combinaciones y temporizaciones, la detección mediante Maple y la compatibilidad con KallistiOS. La [verificación en destino](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast) complementará las pruebas de Windows con Flycast y hardware real. Las estimaciones no certifican compatibilidad. No se fijarán presupuestos de memoria o procesamiento sin evidencia experimental.

## Sistema de audio (A-137)

Esta sección reúne las **19 decisiones funcionales aprobadas por el usuario** para un juego de un jugador. El sistema está pendiente de implementación. Se mantiene el motor único de A-133 y la exclusión del generador integrado de scripts con IA de [D-41](#codex-edición-externa-y-api-d-41-a-d-43). Los [antecedentes y resultados del laboratorio](ARCHITECTURE.md#13-antecedentes-e-investigación-de-audio) orientan las pruebas. Los [pendientes P-143 a P-153](TECHNICAL_DECISIONS.md#aspectos-pendientes) mantienen abiertos el esquema físico, las bibliotecas, el transporte y las capacidades de cada destino.

### Recursos, mezcla y reproducción

#### AU-01. Sistema centralizado de audio y recursos reutilizables

Exploración, combate táctico, novela visual, interfaces, eventos y cinemáticas compartirán un sistema de audio. El [catálogo general](#4-escenas-y-referencias) registrará cada recurso reutilizable. El modelo neutral distinguirá estos conceptos con independencia de las bibliotecas de reproducción.

| Concepto | Ejemplo de uso |
|---|---|
| Recurso original | Una grabación de pasos conservada en el catálogo. |
| Representación derivada | Los datos preparados a partir de esa fuente para una plataforma. |
| Emisor | El punto de la escena desde el que se oye un paso. |
| Instancia de reproducción | Cada ejecución del sonido, con estado y operaciones propios. |
| Recursos físicos temporales | Canales, memoria, búferes y lectores asignados mientras se necesiten. |

Dos personajes podrán usar la misma fuente a la vez. Detener el paso de uno conservará la fuente y permitirá que continúe el del otro. Las operaciones colectivas podrán afectar a varias instancias según su alcance explícito.

#### AU-02. Categorías y mezclador

El autor podrá organizar categorías y subcategorías personalizadas en una jerarquía acíclica, asignarlas a recursos y reproducciones y configurar valores predeterminados. Música, efectos, ambiente, voces, interfaz y video son ejemplos. Habrá volumen general, volumen por categoría y silenciamiento. Los eventos podrán modificarlos y la interfaz expondrá al jugador los controles de volumen que autorice el diseñador.

La ganancia de cada reproducción combinará su volumen individual, el de su categoría y el de cada antecesora con el volumen general. Una reducción temporal conservará las preferencias persistentes del jugador. Quedan por determinar la distribución física de la mezcla y la prevención de saturación de amplitud.

#### AU-03. Propiedades, operaciones y estados de instancia

Cada reproducción admitirá volumen, panoramización, velocidad, posición de inicio, retraso y categoría. Podrá sonar una vez, un número determinado de veces o indefinidamente. El autor podrá delimitar visualmente una región para la repetición.

Se podrá iniciar, pausar, reanudar, detener, reiniciar, cambiar la posición y modificar propiedades. El invocador podrá consultar el estado y la posición temporal y esperar la finalización efectiva. Se distinguirán los estados **pendiente**, **reproduciendo**, **pausada**, **finalizada naturalmente**, **detenida explícitamente** y **fallida**.

El único motor de [eventos y scripting de A-133](#eventos-y-scripting-a-133) distinguirá el fin real, la detención, la cancelación, el fallo, la respuesta ante saturación o desplazamiento de AU-13 y el vencimiento del [temporizador de espera](#invocaciones-y-esperas-d-12-a-d-15). El tiempo previsto o la última lectura del archivo no prueban que haya terminado de sonar. La precisión audible de pausa, posición, cambios de frecuencia y repetición regional se verificará por destino tanto en muestras residentes como en *streams*.

#### AU-04. Fundidos y transiciones

Se admitirán fundidos de entrada y salida y fundidos cruzados. Cuando el destino lo permita se podrán variar gradualmente volumen, panoramización y velocidad. Se aplicarán a instancias, categorías o volumen general según la propiedad, manteniendo independientes los ajustes del jugador.

Para cada transición se configurarán duración, retraso, valores inicial y objetivo, interpolación, respuesta a otras transiciones concurrentes sobre la misma propiedad y acción al finalizar. Se podrá continuar, detener, pausar o invocar un evento. Se reutilizarán relojes, interpolaciones y [líneas de tiempo comunes](#cámara-y-cinemáticas-d-24-a-d-26) con tiempos independientes de la frecuencia de fotogramas. Se verificará en destino la reproducción simultánea durante el cruce. Si resulta inviable se informará sin sustituirla silenciosamente por otra transición.

### Música, ambientes y espacio

#### AU-05. Música dinámica según contexto

El autor podrá activar contextos musicales según escenario, zona, combate, enemigo, jefe, situación narrativa, estado, variables, horario del juego u otras condiciones. Definirá recursos, condiciones de inicio y fin, prioridad, volumen, repetición, transiciones y recuperación. Al reutilizar la misma música podrá conservar la reproducción en curso. Los scripts podrán solicitar cambios explícitos. La clasificación será independiente del nombre y la ruta del archivo.

Al terminar un contexto, incluso dentro de otros, se reevaluarán las condiciones y prioridades vigentes. Solo podrá recuperarse un contexto válido. Se podrá reanudar desde la posición anterior, reiniciar, continuar virtualmente desde la posición que habría alcanzado o prescindir de la recuperación. Por ejemplo, si durante el combate se hizo de noche, la música diurna anterior puede haber dejado de corresponder. La precisión de posición y recuperación requiere pruebas.

#### AU-06. Ambientes y capas

Se podrán asociar ambientes reutilizables a escenas, zonas, condiciones y eventos. Varias instancias parametrizables podrán coexistir, cada una con capas independientes y transiciones de AU-04. Una capa podrá ser continua, periódica, aleatoria, condicional, secuencial o activada por eventos.

Cada capa admitirá recursos alternativos con probabilidades, intervalos mínimos y máximos, variaciones aleatorias de volumen y velocidad, reglas de superposición y prevención de repeticiones inmediatas del mismo recurso. Se evaluarán la programación de estas reproducciones, la memoria y la lectura simultánea de varias capas por *streaming*.

#### AU-07. Emisores espaciales y no espaciales

Se admitirán sonidos sin localización y [emisores de escena](SCENE_MODEL.md#audio-en-la-escena) asociados a una posición, entidad, nodo de una instancia de jerarquía 3D, objeto móvil o zona. Se configurarán referencia, desplazamiento, distancias mínima y máxima, curva de atenuación, panoramización espacial y activación.

El receptor podrá ubicarse en el personaje, la cámara u otra entidad o posición y cambiar por eventos. Se tendrá en cuenta su orientación, incluso al usar la cámara táctica. En Dreamcast se investigarán primero la atenuación y la panoramización estéreo, coordinadas con AU-08. No se exige simulación acústica física.

#### AU-08. Oclusión y zonas acústicas

Cada elemento podrá configurarse desde la transmisión sonora completa hasta la barrera completa, independientemente de su aspecto y de las restricciones de movimiento. Las zonas acústicas 3D admitirán superposición, prioridades y propiedades sonoras propias para interiores, exteriores y distintos pisos. Eventos y scripts podrán introducir cambios inmediatos o graduales.

Se investigará la reducción de volumen para la oclusión básica. Los filtros de frecuencia, el eco y la reverberación dependerán de capacidades comprobadas. Quedan abiertos algoritmos, porcentajes y uso del DSP. No se requiere simulación de ondas.

### Contacto, animación y narrativa

#### AU-09. Perfiles sonoros de superficies y materiales

Los perfiles reutilizables serán independientes de las texturas visuales. El autor podrá definir acciones como caminar, correr, aterrizar, arrastrar o impactar y asociarles sonidos, variaciones, probabilidades, volumen y velocidad. Podrá asignar perfiles a superficies transitables, plataformas, zonas, objetos y geometría.

Se resolverá la superficie efectiva de contacto, considerando alturas y pisos tanto en exploración continua como en combate por casillas. La selección tendrá en cuenta al personaje, calzado, equipamiento, transformación y objetos en contacto. Se coordinará con AU-10 sin exigir un motor de físicas.

#### AU-10. Sincronización con animaciones

Las animaciones 2D y 3D admitirán marcadores temporales opcionales con sonido directo o acontecimiento asociado, instante, condiciones, volumen, variaciones, emisor y políticas para repeticiones y transiciones. Los marcadores seguirán la velocidad de la animación sin cambiar automáticamente la del sonido. Se evitarán omisiones y duplicados al saltar fotogramas, repetir ciclos o mezclar animaciones. Los sonidos de contacto usarán la superficie de AU-09.

Los marcadores reflejarán los resultados que resuelva el juego. Por sí solos no determinan impacto, daño ni éxito. Ni el audio ni los eventos asociados podrán interrumpir una habilidad iniciada, eludir contextos, requisitos, costos o límites, ni cambiar las reglas de activación automática (A-120, A-127 y A-128). Se respetarán las [rutas programadas](#rutas-de-movimiento-programadas-d-46-a-d-51) y las restricciones del jugador. Se reutilizará A-133. La representación de los marcadores y su correspondencia con clips importados desde Blender quedan abiertas.

#### AU-11. Voces y audio de diálogos

Se integrarán en [A-134](#sistema-de-novela-visual-y-diálogos-a-134) intervenciones completas, expresiones breves, reacciones, voces contextuales y de combate, narración y sonidos de escritura. Los perfiles de voz reutilizables admitirán variantes por acontecimiento, personaje, transformación, estado y equipamiento. El juego deberá funcionar sin grabaciones.

Se podrán asociar voces por intervención o página, configurar volumen y retraso y coordinar texto, animación facial y [avance manual y automático](#avance-y-voz). Ante el avance anticipado se podrá detener la voz, aplicar un fundido o dejarla continuar. Se respetarán las condiciones de omisión y el [historial de diálogos](#n-23-historial-de-diálogos). Volver a escuchar una voz no repetirá consecuencias. Ni el fin de la voz ni el vencimiento de una espera elegirán por el jugador.

Se compartirá la [localización](#n-33-variantes-por-idioma) con narrativa e interfaces. Si el autor lo permite, el jugador podrá elegir para las voces un idioma independiente del texto. Durante la voz se podrá reducir temporalmente la música y el ambiente (*ducking*) conservando las preferencias. Se investigará la reproducción simultánea de las tres fuentes junto con [P-113 sobre audio narrativo y P-119 sobre localización](TECHNICAL_DECISIONS.md#aspectos-pendientes).

#### AU-12. Video y cinemáticas

El video admitirá audio integrado cuando sea compatible, audio externo mediante uno o varios recursos o reproducción sin audio. La exportación podrá separar audio y video del original. El antecedente de MPEG con WAV externo queda como referencia. La línea de tiempo común combinará pistas de video, música, efectos, voces, diálogos, cámara, animaciones y eventos.

Se coordinarán pausa, reanudación, reinicio, cambio de posición cuando se admita, omisión, finalización y liberación de recursos conforme a [D-25 y D-26](#cámara-y-cinemáticas-d-24-a-d-26) y [N-32](#n-32-reproducción-de-video). Se distinguirán final y omisión, preservando el estado y las consecuencias necesarias sin duplicarlas. Los sonidos independientes podrán continuar según su ámbito. Se mantienen los [rechazos N-20 y N-38](#propuestas-rechazadas-de-a-134), sin elecciones temporizadas ni importación automática de escenas antiguas.

Se investigarán el reloj de referencia y la corrección de desfases bajo carga junto con [P-103, P-116 y P-118 sobre secuencias, efectos y video](TECHNICAL_DECISIONS.md#aspectos-pendientes). Habrá que contemplar caídas de fotogramas, retrasos de lectura, diferencias en el avance de las pistas y fallos para evitar que se acumule el desfase.

### Simultaneidad y ciclo de vida

#### AU-13. Prioridades y simultaneidad

Se configurarán prioridades por categoría y reproducción, límites por categoría, recurso, emisor, entidad, grupo y plataforma, protección frente al reemplazo y reservas para categorías. Se distinguirán límites lógicos y recursos físicos. Los empates se resolverán de manera explícita y determinista según los criterios configurados, como antigüedad, distancia o volumen efectivo.

Al alcanzar un límite se podrá reemplazar una reproducción de menor prioridad, rechazar la nueva o aplazarla. Los scripts conocerán la aceptación, el rechazo o el aplazamiento de la solicitud y, si corresponde, el desplazamiento de la instancia anterior. Desplazarla no equivale a su fin natural. El arbitraje respetará las restricciones de los demás sistemas. No se garantiza una polifonía concreta sin mediciones.

#### AU-14. Carga, precarga, streaming, caché y liberación

El autor podrá elegir políticas permanentes, de precarga, bajo demanda, de caché temporal, de *streaming* o automáticas según reglas y restricciones. Se distinguirá cuándo cargar y conservar los datos de cómo representarlos y leerlos. Su combinación técnica queda abierta. Las estrategias podrán variar por recurso y plataforma conservando la identidad.

Se podrán definir grupos reutilizables para escenas, combates, cinemáticas, personajes o eventos. Se evitarán duplicaciones compartiendo los datos cuando sea viable. Se protegerán los usos activos y se liberarán los recursos según sus referencias y políticas. Que termine una instancia no obliga a descargar la fuente. Se gestionarán caché, presupuesto y errores de lectura, carga y memoria. Falta medir memoria disponible y evaluar búferes y políticas de liberación.

#### AU-15. Ciclo de vida

El autor configurará qué se detiene, mantiene, pausa, atenúa, reemplaza o recupera al cambiar de escena, pausar, entrar o salir de combate o diálogo, destruir una entidad, cargar una partida o regresar al menú. Los ámbitos de duración serán extensibles e independientes de la mezcla y la ubicación espacial. Podrán abarcar el juego, una partida, escenario, entidad, evento, diálogo, interfaz o cinemática.

| Situación | Efecto y coordinación |
|---|---|
| Silenciar | Suprime la salida correspondiente sin imponer una pausa lógica. |
| Pausar una reproducción | Suspende su avance lógico. Si coinciden varios responsables de pausas o restricciones, cada uno libera únicamente las suyas. |
| Pausar el juego | [D-30](#errores-y-continuidad-de-la-partida-d-27-a-d-30) suspende eventos de juego, esperas, temporizadores, movimientos y animaciones. Los scripts del menú de pausa y su interfaz pueden continuar. Cada audio sigue la política configurada. |
| Bloquear controles o desconectar el mando | Rigen [IN-08](#in-08-bloqueo-temporal-de-controles) e [IN-10](#in-10-detección-desconexión-y-reconexión-de-dispositivos). La respuesta al evento y las políticas de audio son configurables. La desconexión no cancela una habilidad iniciada. |

La navegación, las transiciones y los avisos de [A-135](#interfaces-de-usuario-menús-y-hud-a-135) usarán el mismo sistema y las preferencias autorizadas de volumen y voz, en coordinación con [P-130 y P-131](TECHNICAL_DECISIONS.md#aspectos-pendientes). Reproducir, agrupar o silenciar avisos no altera recompensas, plazos ni el seguimiento de un único objetivo de A-132. Los [plazos de misión](#recompensas-y-plazos) solo se detienen cuando el juego está pausado.

Al cargar, el autor podrá determinar qué audio necesita restaurar su estado y cuál se reconstruye según el contexto. Se conservará la continuidad de las esperas y de la narrativa sin repetir efectos del juego. No se exige guardar la posición de cada efecto sonoro. Quedan abiertos el almacenamiento, la precisión recuperable y la viabilidad en VMU, en coordinación con [P-99, P-100, P-115 y P-139](TECHNICAL_DECISIONS.md#aspectos-pendientes).

### Autoría, identidad y destino

#### AU-16. Herramientas de edición

La aplicación de Windows integrará las herramientas de audio con escenas 3D, personajes, habilidades, animaciones, narrativa, interfaces y eventos. Se compartirán las operaciones de selección, duplicación, deshacer y rehacer.

| Tarea | Herramientas previstas |
|---|---|
| Organizar e inspeccionar | Exploración, importación, búsqueda, clasificación e inspector de dependencias y propiedades técnicas. |
| Escuchar y ajustar | Reproducción, pausa, parada, repetición, forma de onda y edición visual de posiciones y regiones. |
| Componer | Mezclador jerárquico, ambientes y capas, emisores y alcance, fundidos y curvas, perfiles sonoros y de voz y grupos de precarga. |

La edición será no destructiva. Se conservarán los archivos originales y se producirán representaciones derivadas para el destino. Quedan fuera un editor general de ondas y la elección definitiva de diseños de Qt.

#### AU-17. Simulación, monitorización y depuración

El monitor mostrará reproducciones activas, estados, origen, prioridad, modo de carga, canales, caché, memoria y *streams*. Permitirá desglosar el volumen efectivo en ganancia general, jerarquía de categorías, instancia, distancia, transmisión, transiciones y reducciones aplicables. El autor podrá aislar categorías o instancias, visualizar en 3D emisores, receptores, alcance y zonas acústicas y detectar duplicados o estados inesperados.

Se registrarán instante, acontecimiento, origen y resultado. Se podrá observar la sincronización con animación y video, simular restricciones del destino y guardar y repetir pruebas, incluidas las variaciones aleatorias. Se reutilizarán las [pruebas aisladas](#ui-23-simulación-y-depuración). Los cambios simulados dejarán intactos el proyecto y las partidas reales. Los informes distinguirán estimaciones de Windows, pruebas en emulador y mediciones en consola.

#### AU-18. Identidad, versionado y dependencias

El catálogo general admitirá como recursos independientes fuentes sonoras, ambientes, perfiles de superficie, de voz y acústicos, contextos musicales, grupos de precarga y plantillas de emisor y transición. La [identidad estable](#5-identificadores) será independiente del nombre, la ruta y el contenido. Se conservarán tipo, catálogo y UUID, y el contexto del padre para los subrecursos que correspondan. Los identificadores físicos temporales (*handles*) nunca se usarán como identidad persistente.

Se podrán consultar usos, versiones, dependencias tipadas, cambios de fuente y derivados desactualizados. Cada representación conservará su procedencia por plataforma. Se distinguirán las versiones de contenido de las [versiones de esquema](#6-persistencia-y-versionado), las definiciones del estado mutable de cada instancia y las preferencias persistentes del jugador de ambos. Las plantillas admitirán actualización preservando personalizaciones y desvinculación.

Al duplicar recursos se asignarán identidades nuevas a las copias y solo se remapearán las referencias afectadas mediante correspondencias tipadas y contextuales. Se mantendrán los vínculos externos salvo cambio explícito. Retirar impedirá nuevos usos y preservará los existentes. Antes de eliminar se comprobarán las dependencias directas e indirectas, incluidas las necesarias para partidas conservadas. Se diagnosticarán incompatibilidades, como una nueva duración que deje marcadores fuera de la fuente, sin corregirlas en silencio. Rigen las [operaciones recuperables](#operaciones-y-consistencia-a-93a-96) y la preservación de datos desconocidos. Se bloqueará toda escritura que pueda perder información desconocida.

#### AU-19. Validación, conversión y exportación

Se admitirán perfiles reutilizables por categoría o recurso y plataforma para formato y codificación, frecuencia, bits, mono o estéreo, compresión, carga, calidad y tamaño, conservación de regiones y sincronización. Se aplicarán las [reglas comunes de validación y exportación](#integridad-compatibilidad-y-escritura) al alcance solicitado y al cierre de sus dependencias, en coordinación con [P-107, P-122, P-133 y P-142](TECHNICAL_DECISIONS.md#aspectos-pendientes).

| Comprobación | Alcance |
|---|---|
| Fuentes y relaciones | Integridad, referencias, ciclos según su semántica, disponibilidad de grabaciones por idioma, regiones y marcadores válidos para la versión actual. |
| Reproducción | Memoria, simultaneidad, *streaming*, audio espacial y sincronización con voces, animaciones, eventos y video. |
| Conversión y entrega | Procedencia, vigencia y validez de derivados, regiones y tiempos conservados, archivos generados y paquete de destino. Abrir un WAV no garantiza que se decodifique correctamente al reproducirlo. |

Los diagnósticos distinguirán estimaciones, capacidades verificadas y desconocidas. La falta de evidencia dará un resultado incompleto o no evaluable según corresponda. Se planificarán las conversiones, se aplicarán las políticas generales de aprobación y pérdidas pendientes en P-58 a P-60, se generarán y comprobarán los archivos y se verificará el paquete por separado. Un requisito obligatorio ausente o una conversión necesaria fallida impedirá declarar válido el resultado. Se informará cada conversión o pérdida. Se prohíbe degradar la calidad, quitar capas o efectos o sustituir sonidos silenciosamente.

La [evaluación de Dreamcast](ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast) abarcará AICA, KallistiOS activo, formatos y conversores, memoria, canales, *streams* concurrentes, carga de E/S, posición, regiones, fundidos, filtros, reverberación y sincronización en Flycast y hardware real. El [entorno identificado en diciembre de 2026](ARCHITECTURE.md#entorno-y-fuentes-del-laboratorio) precisa la referencia histórica aproximada de UI-25. Cada prueba verificará su instalación efectiva. Siguen abiertos formatos, presupuestos y algoritmos.

## Sistema espacial, transitabilidad y movimiento (A-139)

Esta sección es la referencia funcional de las **40 decisiones aprobadas**. El [registro de A-139](TECHNICAL_DECISIONS.md#a-139--sistema-espacial-transitabilidad-y-movimiento) enlaza cada una con sus pendientes. El [modelo de escenas](SCENE_MODEL.md#espacio-transitable-de-la-escena) describe las relaciones y la [arquitectura](ARCHITECTURE.md#sistema-espacial-en-el-modelo-neutral) distribuye responsabilidades. La [hoja de ruta](ROADMAP.md#sistema-espacial-del-prototipo-de-windows) distingue el diseño de su futura comprobación.

El texto principal y las precisiones fijan el contrato. Los ejemplos ilustran casos. El **alcance inicial sugerido** orienta la planificación y requiere autorización. **Por precisar** identifica cuestiones que deja cada decisión a las siguientes o al diseño técnico. Cuando otra decisión de este bloque resuelve una cuestión funcional, sigue abierta solo la parte restante. Las alternativas descartadas quedan excluidas.

### Autoridad y ciclo de vida de los datos

| Clase | Qué se conserva y quién lo usa |
|---|---|
| Definiciones autoritativas | Proyecto, escena y recursos aportan reglas, referencias y geometría editable. Confirmar una generación crea autoría con identidad, igual que dibujar a mano. Las excepciones y personalizaciones siguen siendo permanentes aunque se reconstruya todo lo derivado. |
| Derivados y cachés | A partir de geometría, reglas y configuración verificables se obtienen casillas, alturas, contigüidad, conexiones ordinarias e índices. Una triangulación de consulta puede ser derivada aunque los triángulos que definan una superficie compleja sean autoritativos. Rigen [PE-03](#pe-03-originales-y-representaciones-derivadas) y 7B-33. |
| Estado mutable de ejecución | El apoyo actual, las transformaciones en curso, los permisos vigentes, las ocupaciones, reservas y fases del encuentro pertenecen a las instancias en ejecución. Un cambio de estado conserva la identidad de la definición. |
| Herramientas y preferencias de autoría | Inspector, edición gráfica, filtros, guías, selección, previsualización y simulación operan sobre el modelo. [PE-07](#pe-07-estado-del-editor) separa metadatos compartidos, preferencias personales y trabajo provisional. Una previsualización no publica contenido. |
| Partida | Se conserva el estado lógico necesario para continuar en un punto admitido, incluidas las versiones y consecuencias aplicadas. Ni el historial de edición ni el registro de recuperación del proyecto cumplen esa función. |
| Exportación | Se prepara una representación por destino, con correspondencias, precálculos y actualización dinámica. El paquete excluye herramientas y preferencias del editor. La validación previa, la generación y la verificación del paquete son operaciones distintas. |

### Lectura por bloques

- [I. Fundamentos espaciales](#i-fundamentos-espaciales) · 7B-01 a 7B-08
- [II. Cuadrícula táctica](#ii-cuadrícula-táctica) · 7B-09 a 7B-17
- [III. Movimiento y conexiones](#iii-movimiento-y-conexiones) · 7B-18 a 7B-25
- [IV. Modos de juego y ocupación](#iv-modos-de-juego-y-ocupación) · 7B-26 a 7B-32
- [V. Persistencia, validación y destino](#v-persistencia-validación-y-destino) · 7B-33 a 7B-40

### I. Fundamentos espaciales

#### 7B-01 — Superficies explícitas

La unidad fundamental de transitabilidad es una superficie explícita, identificable e independiente de la geometría visual. Pueden coexistir superficies a distintas alturas y con proyecciones horizontales superpuestas. Exploración libre y combate táctico utilizan las mismas definiciones espaciales. La cuadrícula es derivada. La geometría visual por sí sola no implica transitabilidad ni bloqueo.

- **Por precisar** — Representación geométrica, consultas y relaciones espaciales, desarrolladas en decisiones posteriores.

#### 7B-02 — Identidad y asociación

Las superficies pertenecen a la escena y tienen identidad persistente propia, independiente de las entidades. Pueden asociarse explícitamente a una entidad para evaluar posición y orientación según sus transformaciones. Una entidad puede tener varias superficies. La asociación no fusiona identidades. Modificar la geometría visual no modifica automáticamente la definición espacial.

- **Por precisar** — Ámbito exacto de unicidad, referencias, composición matemática de transformaciones, eliminación de entidades asociadas y tratamiento de conexiones y ocupaciones móviles.

#### 7B-03 — Geometría extensible

La representación híbrida y extensible admite rectángulos, polígonos planos, inclinaciones y superficies tridimensionales complejas. La representación de autoría puede diferir de las derivadas para consultas, movimiento, validación y exportación. Cambiar la forma no implica automáticamente cambiar identidad. Las extensiones no deben invalidar innecesariamente las definiciones existentes.

- **Alcance inicial sugerido** — Rectángulos horizontales, polígonos planos convexos y cóncavos, planos inclinados. Posteriormente superficies trianguladas de altura variable y terrenos.
- **Por precisar** — Triangulación, tolerancias, límites, regiones compuestas y tratamiento de referencias afectadas.

#### 7B-04 — Generación desde objetos

El usuario puede seleccionar un objeto en el viewport y activar una casilla de verificación o control equivalente del inspector para generar automáticamente una superficie, por ejemplo sobre la cara superior de un cubo. Se admiten caras superiores, caras seleccionadas y detección de regiones candidatas. Un modelo complejo puede originar varias superficies independientes. La horizontalidad de una cara por sí sola no la hace transitable.

Cada superficie generada tiene identidad persistente, asociación explícita y edición manual independiente. Sigue las transformaciones de la entidad con validación de rotaciones y escalas. Cambiar el modelo visual no la sustituye. Regenerar requiere una operación explícita con análisis de referencias. Desactivar el control solicita eliminar las superficies generadas correspondientes, previa comprobación de dependencias. Se integran deshacer y rehacer y se conserva la creación manual.

- **Alcance inicial sugerido** — Cubos, planos y plataformas rectangulares. Ampliar luego a rampas, selección de caras y glTF complejo.
- **Por precisar** — Detección, agrupación, tolerancia de pendiente y reconciliación al regenerar.

#### 7B-05 — Huecos y exclusiones

Un hueco elimina el apoyo. Una región de exclusión restringe su uso sin eliminarlo. Ambos se asocian explícitamente a superficies o entidades con contexto espacial y vertical. Se pueden editar manualmente o generar desde objetos seleccionados mediante controles diferenciados del inspector. Exploración y combate comparten estas definiciones. Un hueco no provoca una caída física automática. Las reglas de transición determinan si se produce una caída. Un escritorio puede excluir parte del suelo y ofrecer apoyo superior sin bloquear otros pisos.

- **Alcance inicial sugerido** — Huecos poligonales, exclusiones rectangulares/poligonales, generación simple y visualización diferenciada.
- **Por precisar** — Cobertura parcial, restricciones dinámicas, ocupación y algoritmos.

#### 7B-06 — Niveles organizativos

Los niveles son opcionales y tienen identidad persistente, nombre, altura de referencia y metadatos organizativos como orden y color. Entidades y superficies pueden pertenecer a un nivel o quedar sin asignar. La pertenencia no determina altura real, conectividad, transitabilidad ni ocupación. El editor permite seleccionar, mostrar, ocultar y aislar niveles y usar su altura como referencia de colocación. Cambiar esa referencia no desplaza automáticamente a sus miembros. Ocultar un nivel solo afecta a la vista editorial.

- **Por precisar** — Operaciones colectivas de traslado, duplicación y eliminación.

#### 7B-07 — Posición contextual

Una posición apoyada identifica explícitamente la superficie y las coordenadas relativas a ella. La posición global se calcula a partir de la geometría y las transformaciones y conserva el contexto del apoyo. Se distinguen apoyo, transición, ausencia temporal de apoyo y ubicación inválida. La coincidencia horizontal por sí sola no implica conflicto de ocupación. Una referencia inválida se diagnostica sin reasignación automática. Un pasajero puede conservar su posición local mientras se mueve su plataforma.

- **Alcance inicial sugerido** — Apoyos estáticos horizontales e inclinados. Móviles posteriormente.
- **Por precisar** — Coordenadas exactas, ocupación y transferencia de apoyo.

#### 7B-08 — Plantillas espaciales

Los recursos de biblioteca pueden tener plantillas espaciales explícitas y reutilizables que incluyan superficies, huecos, restricciones, conexiones internas y puntos de conexión. Al colocar un recurso se pueden instanciar estas definiciones con identidad propia y procedencia explícita. Cada instancia admite personalizaciones independientes. Se permiten versiones, actualización explícita de todas las instancias o de una selección y desvinculación. Se preservan las personalizaciones y las referencias compatibles. También siguen disponibles la creación manual y la generación automática.

- **Alcance inicial sugerido** — Plantillas simples de superficies, huecos y restricciones. Versionado avanzado y propagación de conexiones después.
- **Por precisar** — Almacenamiento y reconciliación de versiones.

### II. Cuadrícula táctica

Las decisiones funcionales siguientes se conservan. [A-143](#persistencia-táctica-de-a-143) precisa la configuración, la identidad y la cobertura de 7B-09 a 7B-12. Las reglas de movimiento y ocupación siguientes permanecen fuera de la implementación de 7D.

#### 7B-09 — Cuadrícula común

La escena comparte una cuadrícula cuadrada horizontal X/Z. El proyecto determina su configuración predeterminada y cada escena puede establecer una excepción. Todas las superficies comparten origen, orientación y tamaño horizontal de casilla. Las casillas superpuestas se distinguen por su apoyo. Su altura se evalúa desde la geometría, sin exigir separación vertical uniforme. La cuadrícula de colocación del editor es independiente.

- **Precisado en A-143** — Tamaño inicial, cambios de configuración, cobertura e identidad. La configuración general es opcional y una escena puede quedar expresamente sin configuración.

#### 7B-10 — Identidad contextual

Una casilla derivada se identifica por el contexto de escena, la superficie, los índices horizontales enteros y la configuración verificable de cuadrícula. No se exige un UUID persistente por casilla. Altura efectiva, disponibilidad, ocupación y restricciones temporales quedan fuera de su identidad.

Cambiar el nombre o la altura conservando el contexto horizontal puede preservar la identidad. Ampliar o reducir la superficie o crear huecos puede añadir o eliminar casillas. Duplicar crea un contexto nuevo. Cambiar la cuadrícula exige revisar las referencias. Los cambios que las invaliden se detectan y diagnostican sin remapeos ambiguos. La exportación puede usar una representación optimizada.

- **Estado** — A-143 precisa componentes y versión semántica del contexto. Siguen abiertas la aplicación a superficies móviles y la representación de destino.

#### 7B-11 — Cobertura geométrica

El proyecto determina una política predeterminada de cobertura completa, inclusión del centro o porcentaje mínimo. Cada escena puede establecer una excepción. Se evalúan por separado existencia geométrica de la casilla, compatibilidad espacial del personaje y disponibilidad dinámica. Una casilla utilizable requiere apoyo válido y 7B-12 fija el centro como único punto táctico. Cambiar de política exige reevaluar referencias.

- **Alcance inicial sugerido** — Superficies planas horizontales/inclinadas, huecos, visualización de casillas aceptadas/rechazadas y diagnósticos.
- **Estado** — A-143 fija el porcentaje inicial y H03 precisa componentes. Tolerancias concretas y dimensiones de personajes siguen pendientes.

#### 7B-12 — Centro obligatorio (alternativa A elegida)

El personaje táctico se posiciona obligatoriamente en el centro horizontal de la casilla. La altura se evalúa sobre la superficie en ese punto. Si el centro carece de apoyo válido o resulta incompatible con las restricciones espaciales del personaje, la casilla no se puede utilizar aunque se cumpla la cobertura de 7B-11. Se excluyen los puntos alternativos y el posicionamiento manual dentro de la casilla. La exploración libre conserva la posición continua.

- **Alternativa descartada** — Combinación de centros automáticos y puntos alternativos/manuales dentro de una casilla.
- **Por precisar** — Dimensiones, ocupación múltiple y cambio de modalidad, precisados posteriormente.

#### 7B-13 — Direcciones y adyacencia

El proyecto configura el movimiento ortogonal de cuatro direcciones o el de ocho con diagonales, el costo diagonal y la regla de paso por esquinas. Se puede exigir que estén libres ambos vecinos ortogonales, exigir al menos uno o prescindir de una condición adicional sobre los vecinos. En todos los casos la trayectoria debe respetar las restricciones espaciales. El movimiento táctico ordinario va de centro a centro y considera superficies, capacidades y conexiones. La adyacencia horizontal por sí sola no acredita un movimiento válido ni forma parte de la identidad.

- **Alcance inicial sugerido** — Adyacencias dentro de una superficie.
- **Por precisar** — Valores predeterminados, algoritmos de búsqueda y conexión entre superficies.

#### 7B-14 — Costo uniforme (alternativa A elegida)

El costo base del movimiento táctico ordinario es uniforme, configurable por proyecto e independiente del terreno. Se excluyen modificadores contextuales de ese costo por equipamiento, estados, pasivas u otros factores y se descarta un editor de costos por terreno. Se conservan el costo diagonal de 7B-13 y los costos propios de las transiciones especiales. Capacidades y restricciones determinan si se permite el movimiento. Equipamiento, estados y habilidades pueden modificar la capacidad o la cantidad de movimiento disponible sin cambiar el costo base normal.

- **Alternativa descartada** — Costos normales dependientes del terreno o modificadores contextuales.
- **Por precisar** — Valor numérico, presupuesto de movimiento y unidades.

#### 7B-15 — Patrones de ocupación

Por defecto se ocupa una casilla. Las excepciones se configuran por definición de personaje, incluidos aliados y enemigos. El editor gráfico admite patrones rectangulares y personalizados. El patrón incluye una casilla ancla ocupada explícita cuyo centro fija la posición lógica. Para dimensiones pares se admite un desplazamiento visual opcional. Dimensión visual, dimensión espacial y patrón táctico son independientes. Todas las casillas pertenecen a una sola instancia. Se validan el patrón completo y la trayectoria. La cantidad de casillas no multiplica el costo normal de movimiento.

- **Alcance inicial sugerido** — Representación por desplazamientos relativos. Considerar selección desde casillas ocupadas, evitar impactos múltiples automáticos por área, validar cambios de tamaño y liberar ocupación según reglas de derrota. Resolución detallada de combate pendiente.
- **Por precisar** — Patrones desconectados, cambios de tamaño, orientación y ocupación multisuperficie.

#### 7B-16 — Rotación de patrones

Cada personaje puede tener un patrón fijo o giratorio. Las rotaciones lógicas se realizan en incrementos de 90 grados alrededor del centro del ancla. La orientación visual es independiente. El editor permite previsualizar el giro. Se validan el espacio necesario para rotar, las casillas resultantes y sus restricciones. Si el giro es inválido, se conserva la orientación anterior. La identidad y el patrón original se mantienen.

- **Alcance inicial sugerido** — Orientación fija predeterminada (propuesta, no valor técnico cerrado).
- **Por precisar** — Costo/acción de rotación, rotación automática durante movimiento y validación del volumen barrido.

#### 7B-17 — Ocupación multisuperficie

Se puede autorizar por personaje la ocupación de varias superficies. Se configura la diferencia máxima de altura entre casillas ocupadas, incluso sobre una misma superficie inclinada. Se exige conectividad verificable y compatibilidad espacial entre apoyos. Cada casilla conserva la identidad de su superficie. La coincidencia horizontal es insuficiente. El ancla mantiene la posición lógica principal. Tanto el movimiento como el giro exigen validar el patrón completo sin requerir simulación física.

- **Alcance inicial sugerido** — Una superficie como comportamiento predeterminado. Sin adaptación visual avanzada/IK inicial.
- **Por precisar** — Puntos de apoyo, adaptación visual, transiciones especiales y superficies móviles.

### III. Movimiento y conexiones

#### 7B-18 — Conectividad híbrida

Las conexiones ordinarias se derivan automáticamente de la continuidad geométrica y las restricciones. El autor puede habilitar o deshabilitar la derivación por superficie y excluir conexiones individuales. Las transiciones especiales que requieran capacidades, acciones, animaciones o condiciones se definen explícitamente. La proximidad es insuficiente y no se infieren saltos, escaladas ni caídas. Ambos modos comparten la base espacial con reglas propias. El recálculo conserva conexiones explícitas y exclusiones del autor.

- **Alcance inicial sugerido** — Uniones horizontales compatibles y suelo/rampa, conexiones manuales, exclusiones y visualización.
- **Por precisar** — Tolerancias, identidad, direcciones y regiones de acceso.

#### 7B-19 — Direcciones independientes

Las conexiones pueden ser unidireccionales o bidireccionales. Cada dirección puede tener disponibilidad, tipo, requisitos, costos, animaciones y condiciones independientes. La ida válida no garantiza la vuelta. Solo se deriva una conexión ordinaria bidireccional si ambos sentidos son válidos. Se pueden excluir sentidos automáticos individuales. La búsqueda de recorridos respeta la dirección en ambos modos.

- **Por precisar** — Identidad de conexiones y direcciones, accesos y condiciones dinámicas.

#### 7B-20 — Accesos y destinos

La entrada y la salida se definen por puntos, segmentos o regiones poligonales asociados a sus respectivas superficies, independientemente por dirección. Se admiten destino fijo, correspondencia espacial relativa y destinos alternativos explícitos, con selección automática o por el jugador conforme a las reglas anteriores. La exploración usa posiciones continuas. En táctica se derivan casillas compatibles con centro obligatorio. Se validan disponibilidad, dimensiones y patrón completo en entrada y destino. El editor visual permite previsualizar las casillas compatibles.

- **Por precisar** — Tolerancias de punto/segmento frente a centros, correspondencia, destinos ocupados e identidad persistente de accesos.

#### 7B-21 — Disponibilidad dinámica

La disponibilidad se configura por dirección y alternativa mediante eventos, estados y condiciones globales o individuales del sistema general, incluidas combinaciones AND/OR. Se evalúa al planificar y al ejecutar sin cambiar la identidad de la conexión. Si la conexión no está disponible antes de empezar, se impide su uso. Si cambia durante la exploración, se aplican los tipos, puntos de interrupción y resultados definidos. La acción táctica se resuelve íntegramente según las reglas aprobadas. Una vez completada se impiden nuevos usos cuando corresponda. El cambio no provoca caídas, teletransportes ni reasignaciones automáticas.

- **Alcance inicial sugerido** — Estado inicial, condiciones/eventos, visualización y actualización de recorridos afectados.
- **Por precisar** — Persistencia, invalidación de rutas, prioridad de condiciones/eventos y conexiones móviles.

#### 7B-22 — Superficies móviles

Las superficies pueden ser estáticas o moverse mediante eventos, animaciones o trayectorias definidas. Se configura el transporte de los personajes apoyados y si pueden desplazarse durante el viaje. El pasajero transportado conserva su asociación y posición local salvo acción o evento explícito. La transformación actual determina su posición global. La disponibilidad de conexiones depende de la posición y del movimiento. Se mantiene la identidad y se aplican reglas e interrupciones explícitas sin exigir físicas.

- **Alcance inicial sugerido** — Traslación horizontal/vertical, paradas, varios pasajeros, eventos, actualización de conexiones y previsualización. Rotación/inclinación después.
- **Por precisar** — Orientación de pasajeros, criaturas multisuperficie y conflictos.

#### 7B-23 — Transporte táctico

Las superficies móviles pueden desplazarse durante el combate según configuración, manteniendo la cuadrícula global. Si un pasajero pierde compatibilidad con ella, entra en transporte espacial y conserva apoyo y posición local sin reasignación arbitraria de casilla. Pueden definirse paradas compatibles. La ocupación táctica solo se restaura al validar alineación con los centros, apoyo, patrón completo, restricciones y disponibilidad. Si conserva la compatibilidad, como puede ocurrir en un ascensor vertical, puede mantener la ocupación.

Se configura si el pasajero puede atacar, recibir ataques, usar objetos o habilidades e interactuar durante el transporte. El desplazamiento táctico exige posiciones válidas y la salida requiere una transición válida. Se admite terminar el turno. Los conflictos se resuelven explícitamente sin exigir físicas ni cambiar la identidad.

- **Alcance inicial sugerido** — Plataformas verticales/horizontales con paradas. Rotación/inclinación después.
- **Por precisar** — Sincronización con turnos, reservas, alcance de objetivos y conflictos.

#### 7B-24 — Trayectorias especiales

Se admiten trayectorias parametrizadas de línea, arco o segmentos, trayectorias personalizadas y cambios directos de posición o teletransportes. Las plantillas reutilizables admiten parámetros particulares. La trayectoria espacial se define independientemente de la animación visual. Duración, orientación, eventos, interrupciones y costo se configuran por separado. Las fases pueden sincronizar animación, audio, eventos y puntos de interrupción.

Se aplican reglas explícitas sin exigir físicas. Se validan el resultado final y el apoyo. En táctica se mantienen la ejecución íntegra y el centro final obligatorio. El viewport permite configurar y previsualizar la transición.

- **Alcance inicial sugerido** — Líneas, arcos, segmentos, cambio directo y plantillas. Curvas complejas después.
- **Por precisar** — Obstáculos en trayectoria, sincronización exacta, representación matemática, superficies móviles y optimización.

#### 7B-25 — Validación espacial y excepciones

Se validan las restricciones a lo largo de toda trayectoria normal o especial según las dimensiones espaciales del personaje, independientes del aspecto visual y del patrón táctico. Las excepciones deben ser explícitas y estar controladas por la transición especial. En un teletransporte o cambio directo se validan origen y destino sin evaluar recorrido intermedio.

Los volúmenes 3D de restricción independientes complementan las exclusiones de superficie. La malla visual no bloquea automáticamente. Los volúmenes se crean manualmente o se generan desde la entidad seleccionada mediante el inspector. Tienen identidad y configuración propias y se editan independientemente. Ambos modos comparten las restricciones. No se requieren masa, gravedad, fuerzas ni respuesta física.

- **Alcance inicial sugerido** — Volúmenes rectangulares, edición gráfica, generación, validación de recorridos, excepciones y visualización de conflictos. Cilindros/cápsulas son candidatos, no selección definitiva.
- **Por precisar** — Intersecciones, tolerancias, volúmenes complejos, obstáculos dinámicos y rendimiento Dreamcast.

### IV. Modos de juego y ocupación

#### 7B-26 — Cambio de modalidad

Exploración y combate comparten entidades, superficies y definiciones. Cada encuentro define participantes y políticas por bando y participante. Se pueden combinar la conservación de la posición actual con ajuste controlado, las posiciones predefinidas y el despliegue en regiones autorizadas.

Antes del primer turno se resuelven las acciones previas incompatibles y se validan conjuntamente posiciones, apoyos, restricciones y patrones completos. Los desplazamientos necesarios respetan conexiones, trayectorias y capacidades. Ante imposibilidad se aplica una respuesta definida sin dejar la escena parcialmente modificada. Se conservan las identidades. Los turnos y la IA táctica esperan a que termine la preparación de 7B-27.

Al finalizar, se aplican los resultados y consecuencias una sola vez y se comunican al sistema de eventos. El regreso a exploración conserva las posiciones finales de quienes permanezcan salvo cambio explícito. Solo se liberan las restricciones de control propias del encuentro.

- **Por precisar** — Máximo ajuste, prioridad de asignación, coordinación exacta de fases. No imponer máquina de estados técnica particular.

#### 7B-27 — Despliegue interactivo

El despliegue puede ser manual, automático, predefinido o combinado. Se configura por encuentro, bando y participante. Se admiten una o varias regiones fijas o relativas a entidades, con diferentes alturas y superficies y formas que pueden ir más allá del rectángulo.

Se configuran participantes obligatorios y opcionales, mínimo y máximo, permiso de reposicionar y retirar provisionalmente, rotación lógica según el personaje, confirmación manual o automática, visibilidad de los enemigos y autocompletado. En el despliegue manual el jugador elige integrante y ubicación entre las opciones habilitadas y puede revisar la formación según esa configuración.

Se respetan centros, apoyos, huecos, restricciones, patrones y alturas. Antes de confirmar se validan conjuntamente todos los obligatorios y la ausencia de conflictos. Durante la preparación no se permiten acciones de combate, turnos ni IA táctica. Si no existe formación válida se informa y se aplica la respuesta configurada, sin bloqueos indefinidos ni omisiones silenciosas de integrantes obligatorios.

- **Por precisar** — Cancelación, persistencia durante despliegue, refuerzos, cambios dinámicos y algoritmos.

#### 7B-28 — Ocupación y paso

Ocupar, atravesar y finalizar un movimiento son permisos distintos. Cada proyecto configura reglas dinámicas independientes por modo según relaciones entre aliados, enemigos y neutrales, estados, capacidades, habilidades y condiciones. El movimiento táctico ordinario no puede terminar en una ocupación incompatible de otro personaje. Durante el recorrido se validan dimensiones, patrón completo, superficie y restricciones. Permitir el paso mantiene las restricciones espaciales y el costo base uniforme. La ocupación conserva la identidad de superficie y casilla. Un cuerpo derrotado puede bloquear según la configuración.

- **Por precisar** — Prioridad de reglas contradictorias, reservas simultáneas y ocupación compartida especial. Sin matriz de paso predeterminada fijada.

#### 7B-29 — Reservas

La reserva temporal se distingue de la ocupación efectiva. Se reservan el destino y las regiones necesarias, se actualizan las reservas progresivamente y se liberan cuando dejan de ser necesarias. Al coordinar movimientos simultáneos se detectan incompatibilidades con ocupaciones, restricciones y otras reservas considerando superficies, dimensiones y patrones completos. Una reserva puede permitir el paso conforme a 7B-28.

Los conflictos pueden resolverse mediante espera, recálculo, destino alternativo autorizado, cancelación o evento explícito. Se excluyen desplazamientos arbitrarios, solapamientos incompatibles e interrupciones contrarias a las reglas previas. Las reservas no alteran la identidad persistente ni deben quedar obsoletas sin liberar.

- **Alcance inicial sugerido** — Reserva de destino/patrón, coordinación, conflictos, espera/cancelación, liberación y visualización de depuración. Reservas espaciotemporales complejas después.
- **Por precisar** — Prioridades, interbloqueos, espera máxima, representación continua y optimización.

#### 7B-30 — Regiones de combate

El encuentro puede abarcar toda la escena o regiones explícitas con múltiples alturas y superficies, independientes del despliegue y de la selección de participantes. En el límite se puede bloquear el paso, solicitar retirada, activar un evento explícito, ampliar la región o usar una transición especial autorizada. Cruzar el límite no implica retirada automática ni se requieren muros físicos.

Las regiones se editan visualmente y pueden cambiar por eventos o condiciones. Al modificarlas se validan posiciones, ocupaciones y reservas existentes, sin desplazamientos arbitrarios ni estados incompatibles. Estar dentro no implica participar.

- **Alcance inicial sugerido** — Escena completa, rectángulos/polígonos, alturas múltiples, restricción de movimiento, habilitación por eventos y validación.
- **Por precisar** — Ataques a través de límites, reducción con personajes dentro, retirada individual/grupal y actividad externa.

#### 7B-31 — Participación dinámica

La selección inicial puede usar referencias, grupos, regiones mediante regla explícita, condiciones o creación de instancias. La participación es independiente de la existencia y la ubicación. Los eventos y condiciones pueden provocar refuerzos, retirada, suspensión temporal, reincorporación o cambio de bando. Toda incorporación respeta regiones autorizadas, apoyo, restricciones, ocupaciones y reservas. Si falta espacio se espera, se utiliza una alternativa o se cancela según las reglas.

El orden de turnos es configurable, por ejemplo por iniciativa, en la siguiente ronda, al final de la ronda o en un momento explícito. Se respeta la acción táctica en curso. Se actualizan relaciones, objetivos, ocupación, IA y condiciones de victoria o derrota sin cambiar la identidad. Retirarse no implica eliminar la entidad de la escena. Se pueden distinguir los estados de no participante, pendiente, activo, temporalmente inactivo, retirado y derrotado sin exigir una enumeración única.

- **Alcance inicial sugerido** — Selección explícita, refuerzos por evento existentes/nuevos, retirada, cambio de bando, validación y orden de turnos.
- **Por precisar** — Recuperación de derrotados, prioridades, iniciativa, persistencia y victoria/derrota.

#### 7B-32 — Actividad ajena al encuentro

Se configura por entidad y sistema si la actividad se suspende, continúa en tiempo real, se sincroniza con turnos o rondas o queda bajo control de eventos. La actividad no implica participación automática. La presentación es independiente de la lógica. Por ejemplo, un comerciante suspendido puede mantener su animación de reposo. Se admiten política general y excepciones por contexto, con prioridad exacta pendiente.

Las consecuencias espaciales respetan superficies, conexiones, restricciones, ocupaciones y reservas. Los cambios incompatibles esperan una resolución válida sin interrumpir arbitrariamente la acción táctica. Suspender conserva la identidad y el estado sin borrar, ocultar, reiniciar ni descargar la entidad de memoria. Al reanudar se conserva el estado sin ejecutar automáticamente todas las acciones acumuladas.

- **Alcance inicial sugerido** — Suspensión/reanudación, separación visual/lógica, actividad continua, sincronización por turnos/rondas, eventos, conflictos y editor.
- **Por precisar** — Prioridad de políticas, relojes lógicos, sincronización, persistencia y rendimiento Dreamcast.

### V. Persistencia, validación y destino

#### 7B-33 — Definiciones persistentes y caché

Son autoritativas las definiciones creadas o modificadas por el autor. Se conservan superficies, geometría, asociaciones, huecos, restricciones, volúmenes, niveles, conexiones explícitas, exclusiones de conexiones automáticas, configuración de cuadrícula y regiones. Las casillas, conexiones automáticas, adyacencias e índices son derivados regenerables. Solo se descarta una caché si se acredita que puede reconstruirse sin pérdidas (PE-03).

Se comprueban dependencias y configuración de generación. Si cambian, se invalidan y regeneran los derivados afectados antes de usarlos. Se preservan modificaciones autoritativas e identidades y se reevalúan las referencias con diagnósticos y sin remapeo ambiguo. La regeneración puede ser total o parcial. Se amplía su alcance ante dependencias inciertas. Se separan proyecto, caché editorial, partidas y exportación.

- **Alcance inicial sugerido** — Persistencia, generación reproducible, exclusiones explícitas, detección de obsolescencia, regeneración total, referencias y guardado recuperable de etapa 6. Incremental después.
- **Por precisar** — Formato de caché, versiones de generador, dependencias, invalidación y representación Dreamcast.

#### 7B-34 — Estado espacial de partida

La partida guarda lo necesario para reconstruir posiciones y apoyos, cambios, creaciones y eliminaciones, disponibilidad, identidades de instancia, transformaciones móviles, transporte y posiciones locales de pasajeros. Incluye conexiones, restricciones, regiones y participantes de combate, actividades suspendidas y estado de eventos necesario para evitar repeticiones. Se restaura sin volver a ejecutar eventos ni modificar las definiciones originales. Se permite regenerar derivados si se conserva el estado lógico.

Las políticas de persistencia pueden abarcar toda la partida, un encuentro o un período temporal, o depender de la duración y existencia del elemento. El contrato debe representar estados estables y transitorios, entre ellos salto, escalada, ascensor en movimiento, habilidad y despliegue. Los puntos de guardado admitidos se definen por separado. Si se permite guardar durante una acción, la restauración evita duplicar costos, efectos, recompensas o eventos.

- **Alcance inicial sugerido** — Posiciones/apoyos estables, cambios dinámicos, entidades creadas/eliminadas, plataformas en estados estables, regeneración y validación, separación proyecto/partida. Acciones parciales posteriormente según política de guardado.
- **Por precisar** — Formato, compatibilidad entre versiones, restauración transitoria, reservas, compresión y VMU.

#### 7B-35 — Impacto y referencias

Antes de modificar, eliminar, dividir, unir o regenerar se analizan las dependencias directas e indirectas y se reevalúa la compatibilidad. Se conservan las identidades y referencias válidas. Las incompatibles mantienen información suficiente para identificarlas y diagnosticarlas, sin reasignación ambigua. El editor muestra impacto, dependencias y sugerencias. La resolución explícita y verificable permite conservar, reasignar, aplicar una correspondencia, eliminar cuando sea admisible, diferir o cancelar.

Se admiten problemas funcionales pendientes durante la edición si se mantiene la integridad estructural. Los cambios relacionados se coordinan de forma coherente y recuperable con deshacer y rehacer. La regeneración respeta las decisiones de autoría. Una división puede conservar una identidad y crear otras. Una unión puede conservar una o crear otra explícitamente. El tamaño o la proximidad nunca deciden automáticamente esa continuidad. Los cambios simples compatibles no requieren un diálogo obligatorio.

- **Alcance inicial sugerido** — Referencias afectadas, diagnósticos, localización, reasignación manual, confirmación destructiva, deshacer/rehacer y regeneración. División/unión y operaciones masivas avanzadas después.
- **Por precisar** — Dependencias, correspondencias geométricas, identidad en división/unión, clasificación y rendimiento.

#### 7B-36 — Validación contextual

La validación progresiva integra los diagnósticos generales. Incluye comprobación rápida de lo afectado al editar, confirmación de operaciones, integridad estructural al guardar, validación completa explícita y controles previos a la simulación y a la exportación. También se valida en ejecución cuando corresponda.

Se distinguen integridad estructural, compatibilidad funcional y compatibilidad de destino. Se identifican elementos, causas, consecuencias y acciones seguras considerando superficies, conexiones, restricciones, posiciones, ocupaciones, capacidades, regiones y condiciones. La información dinámica o no disponible se distingue de una incompatibilidad confirmada. Una región aislada intencionalmente puede ser válida. Se permiten pendientes funcionales durante la edición si se preserva la integridad. Se bloquean las operaciones cuyos requisitos obligatorios no se cumplan. El editor ofrece superposiciones visuales, navegación a los elementos afectados y sugerencias sin cambios automáticos.

- **Alcance inicial sugerido** — Geometría/referencias, falta de apoyo, conexiones, ocupación, despliegue, diagnósticos, localización y preexportación. Accesibilidad avanzada multiestado después.
- **Por precisar** — Algoritmos, tolerancias, validación incremental, severidades y límites comprobados del destino.

#### 7B-37 — Simulación espacial

La prueba espacial se distingue de la edición y de la ejecución completa del juego. Se pueden usar personajes existentes o perfiles temporales configurables sin exigir un recurso persistente. Los perfiles definen dimensiones, capacidades, patrón, orientación y ocupación multisuperficie. Se prueban ambos modos, conexiones, restricciones, ocupaciones y transiciones. La prueba admite una escena coherente sin guardar. Su estado mutable permanece aislado de las definiciones editables y persistentes y de la partida real, sin transferencia automática.

Se permite iniciar, pausar, avanzar por pasos, reiniciar y detener. Se visualizan superficies, cuadrícula, restricciones, conexiones, rutas, ocupaciones, reservas, despliegue, límites de combate y diagnósticos. El contrato funcional debe ser equivalente en Windows y Dreamcast sin exigir el mismo código ni los mismos algoritmos. El éxito en Windows no garantiza el rendimiento en Dreamcast.

- **Alcance inicial sugerido** — Personaje temporal, ambos modos, inicio desde viewport, validación de movimiento, rutas, inspección, reinicio y detención. Juego completo después.
- **Por precisar** — Aislamiento técnico, sincronización, reutilización de código, controles y verificación de equivalencia.

#### 7B-38 — Representación y exportación

El modelo autoritativo es independiente de la plataforma. Se exportan representaciones híbridas optimizadas que combinan estructuras estáticas precalculadas cuando sea posible (superficies, casillas, alturas, adyacencias, índices, restricciones y trayectorias) con actualizaciones dinámicas de disponibilidad, posiciones, ocupación y configuración.

Los identificadores compactos de ejecución mantienen una correspondencia verificable con la identidad original cuando sea necesaria. Las partidas no dependen de índices temporales sin correspondencia compatible. Se excluyen alteraciones silenciosas del comportamiento. La reducción de precisión se somete a la política de pérdidas. Se integran diagnósticos, validación y verificación del paquete.

Se mantiene abierta la incorporación futura de sectorización, carga parcial y actualizaciones localizadas sin imponerlas inicialmente ni alterar la organización lógica. Los sectores técnicos son independientes de niveles, superficies y regiones de combate. Los límites se determinan mediante investigación y mediciones específicas del destino.

- **Alcance inicial sugerido** — Separación modelo editable/ejecución, precálculo, correspondencias, ocupación/disponibilidad dinámica, validación, medición de memoria y equivalencia funcional. Compresión, sectorización e incremental después.
- **Por precisar** — Binario, precisión, tamaños, compresión, navegación, memoria y rendimiento real.

#### 7B-39 — Presupuestos y límites por plataforma

El sistema permitirá establecer perfiles de capacidades, límites técnicos y presupuestos de recursos específicos para cada destino de ejecución.

El modelo espacial autoritativo no estará restringido universalmente por las capacidades particulares de una plataforma.

El editor podrá proporcionar estimaciones de consumo de memoria, almacenamiento, procesamiento y complejidad espacial durante la construcción de escenarios.

Se distinguirá entre límites físicos, límites técnicos comprobados y presupuestos recomendados.

Las estimaciones deberán diferenciarse de las mediciones efectivas obtenidas durante la exportación, la ejecución emulada y la ejecución en hardware real.

La evaluación podrá considerar tanto el tamaño total de los recursos como su utilización simultánea, sus dependencias y los picos de consumo.

Los límites técnicos y presupuestos deberán fundamentarse mediante investigaciones, pruebas y mediciones reproducibles.

El sistema podrá ofrecer diagnósticos y propuestas de optimización, sin alterar automáticamente las definiciones originales ni las reglas funcionales del escenario.

La exportación deberá impedirse cuando no puedan satisfacerse los requisitos obligatorios del destino seleccionado.

- **Precisiones** — RAM, VRAM, memoria de sonido, procesamiento, renderizado, almacenamiento y carga son presupuestos diferenciados. Superar una recomendación puede generar una advertencia. Incumplir un requisito obligatorio bloquea la exportación si no hay representación compatible. No eliminar pisos, superficies o personajes ni aumentar tamaño de casilla automáticamente. Carga parcial opcional futura. Perfiles Windows/Dreamcast independientes del modelo lógico. No implica desarrollar otros destinos ahora.
- **Alcance inicial sugerido** — Perfil Dreamcast, contadores espaciales, estimaciones de memoria, medición de estructuras exportadas, diagnósticos, escenarios reproducibles, comparación estimación/medición y validación previa. Monitor avanzado y optimización asistida después.
- **Por precisar** — Instrumentación, mediciones en consola, presupuestos por subsistema, picos, tiempos y criterios de rendimiento. No fijar máximos ni FPS obligatorios.

#### 7B-40 — Verificación y aceptación

El desarrollo del modelo espacial deberá incorporar mecanismos de verificación funcional, integración, persistencia, regresión, exportación y rendimiento.

Las funcionalidades implementadas deberán mantener trazabilidad con las decisiones aprobadas y sus criterios de aceptación.

Se utilizarán escenarios reproducibles que permitan comprobar comportamientos normales, situaciones excepcionales, modificaciones dinámicas y recuperación de estados.

La verificación combinará pruebas automatizadas, comprobaciones manuales y pruebas específicas para los destinos de ejecución correspondientes.

Los resultados deberán distinguir entre funcionalidades aprobadas, documentadas, implementadas y verificadas, incluyendo implementaciones parciales y limitaciones conocidas.

Las pruebas deberán contemplar la conservación de las funcionalidades existentes y detectar regresiones introducidas por nuevas implementaciones.

Los resultados obtenidos en Windows, emuladores y hardware real deberán identificarse independientemente.

La aprobación de una etapa no implicará considerar implementadas o verificadas aquellas funcionalidades que permanezcan fuera de su alcance.

Los resultados, incidencias y limitaciones deberán documentarse mediante evidencia verificable.

- **Precisiones** — Suites unitarias, integración, persistencia, regresión, manuales, exportación, rendimiento y hardware real, agrupables por costo/alcance. Los escenarios reproducibles incluyen edificio multinivel, circuito vertical, criaturas grandes, plataformas móviles, despliegue, escenario dinámico persistente. Registrar versiones, herramientas, entorno, escenarios y resultados. Emulador no prueba rendimiento real. No exigir implementar las 40 decisiones durante etapa 7.
- **Alcance inicial sugerido** — Matriz de 40 decisiones, criterios de aceptación, escenarios, CTest, persistencia/recuperación, regresión, guías manuales, informes y pruebas Dreamcast cuando exista implementación correspondiente.
- **Por precisar** — Suites definitivas, tolerancias, instrumentación, automatización gráfica y métricas cuantitativas.

### Aplicación conjunta de las decisiones

| Caso | Resultado exigido |
|---|---|
| Dos instancias de una pasarela (7B-01 a 7B-08, 7B-35) | Cambiar el contorno generado de una deja intactos el modelo y la otra instancia. Ocultar su nivel solo cambia la vista. Desactivar la generación requiere analizar el impacto y conserva las superficies manuales ajenas a la operación. |
| Centro sobre un hueco (7B-09 a 7B-14) | Aunque la cobertura alcance el porcentaje requerido, no se puede ocupar el centro ni desplazarlo hacia un borde. Dos fragmentos desconectados que compartan índices no adquieren continuidad por compartir una casilla. |
| Criatura en L (7B-15 a 7B-20, 7B-28) | Se valida cada apoyo y el trayecto de la huella. Un teletransporte entre plantas no demuestra compatibilidad para apoyarse simultáneamente en ellas. La huella pertenece a una instancia. Por sí sola no multiplica efectos, críticos ni acciones adicionales. A-105 y A-121 permiten como máximo una acción adicional por ejecución de ataque. |
| Se cierra una puerta o se mueve un ascensor (7B-21 a 7B-25, 7B-29) | Reexaminar los recorridos afectados en los puntos admitidos. El pasajero sin casilla compatible conserva presencia y volumen. Un cambio directo comprueba sus extremos. En un recorrido se comprueban también ancho, altura y restricciones intermedias, con las excepciones autorizadas. |
| Solicitud de combate durante otra acción (7B-26 a 7B-32) | El evento solicita el encuentro. Una propuesta de colocación provisional no equivale a traslado efectivo ni a turno. Se resuelven incompatibilidades, se proponen y reservan lugares y se revalida el conjunto al confirmar. Una obstrucción o transporte incompatible exige la contingencia definida. No se elige otro piso por proximidad. |
| Guardado y prueba de una escena (7B-33 a 7B-40) | Una referencia funcional pendiente puede conservarse si la escritura es segura. Una operación que dependa de resolverla seguirá bloqueada. La simulación puede usar un estado coherente sin guardar. Una exportación exige evidencia vigente para el destino. |

**Interrupciones y tiempo.** A-120 exige completar toda habilidad iniciada tanto en exploración como en combate. Una acción táctica iniciada se resuelve íntegramente. El movimiento libre respeta únicamente los tipos, puntos y resultados de interrupción aprobados. Los [conflictos entre eventos](#concurrencia-y-cancelación-d-21-a-d-23) y las [rutas programadas](#rutas-de-movimiento-programadas-d-46-a-d-51) conservan sus propias reglas. Reanudar una ruta por un punto permitido no autoriza reasignar el apoyo por cercanía. Suspender un sistema externo no pausa el juego ni detiene los [plazos de misión](#recompensas-y-plazos) de A-132. Rigen D-28 a D-30 para la [continuidad de la partida](#errores-y-continuidad-de-la-partida-d-27-a-d-30).

## Contratos espaciales de escena

Los [acuerdos A-140 a A-142](TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c) precisan A-139. El prototipo 7C implementa escena v2. El prototipo 6E solo implementa v1.

### A-140 — Identidad persistente de superficies

Cada superficie, manual o generada y confirmada, tiene un UUID persistente propio, único entre superficies del proyecto, y pertenece a una escena. La referencia conserva tipo, proyecto, escena y UUID de superficie. La entidad asociada es opcional y se refiere por separado. La generación, el historial y la persistencia respetan el mismo contrato.

| Operación | Identidad y referencias |
|---|---|
| Renombrar, cambiar dimensiones, transformar o modificar la asociación | Conservar el UUID previa validación. |
| Duplicar una superficie o una escena | Asignar nuevas identidades a las copias y remapear los vínculos internos correspondientes. Preservar las referencias externas válidas. |
| Eliminar o modificar de forma incompatible | Analizar dependencias y exigir resolución explícita. Conservar la evidencia de referencias pendientes sin reasignación ambigua ni reparación silenciosa. |
| Guardar, recuperar, reabrir o recorrer el historial | Conservar las identidades del estado correspondiente, sin volver a generarlas. |

### A-141 — Geometría persistente y evaluada

Guardar la geometría independiente en coordenadas de escena y la asociada en coordenadas locales de entidad. La [evaluación jerárquica](SCENE_MODEL.md#identidad-y-cambios-de-espacio) evita aplicar dos veces entidad, instancia o nodos importados. Las transformaciones de la entidad modifican el resultado global sin exigir reescritura local. Asociar, desvincular o reasociar preserva por defecto la geometría mundial. Ante conversión no representable, rechazar o solicitar resolución explícita sin aproximación silenciosa.

Reevaluar la compatibilidad tras cambios relevantes. Diagnosticar incompatibilidades sin borrar, regenerar o reasignar automáticamente. Un cambio visual tampoco provoca regeneración. Historial, persistencia y recuperación conservan el espacio de definición y la asociación. Siguen vigentes las convenciones provisionales de PE-08.

### A-142 — Versión explícita v2 del documento de escena

1. **Lectura.** Mantener la lectura de v1 sin modificarla, migrarla ni generar superficies al abrir. Se admite la coexistencia de escenas v1 y v2 en el mismo proyecto con administración coherente de versiones, identidades y referencias. La versión corresponde al documento de escena.
2. **Autorización.** Actualizar a v2 requiere autorización explícita. Se preservan UUID, jerarquías, transformaciones, configuraciones y referencias existentes. La actualización mantiene la escena original y su identidad. No es una duplicación.
3. **Contenido.** Persistir en v2 las definiciones espaciales confirmadas, incluidas las generadas automáticamente. Separar las representaciones derivadas y regenerables según 7B-33 y PE-03. Ante versiones o información desconocidas, preservar los datos o impedir escrituras inseguras. Solo admitir lectura segura.
4. **Publicación.** Aplicar validación, respaldo, preparación, guardado recuperable y recuperación de A-138 según [PE-08](#pe-08-versionado-y-compatibilidad) y [PE-10](#pe-10-integridad-y-recuperación). Verificar el resultado y no resolver evidencia ambigua automáticamente.
5. **Comprobación por versión.** Probar compatibilidad, persistencia, recuperación y ausencia de regresiones. Comprobar con el editor anterior que rechaza los documentos incompatibles sin dañarlos. El rechazo de una versión sintética en 6E no acredita la prueba de una escena v2 real.

La aprobación no fija el esquema JSON definitivo ni la política de conservación de respaldos.

## Decisiones de autoría 7C

El [cierre funcional de 7C y 7C.1](../INFORME_CIERRE_ETAPA7C.md) corresponde al editor de Windows. La edición visual reutiliza la escena v2 y conserva la actualización autorizada de v1. Una rampa confirmada se guarda como un polígono plano inclinado. El trazado provisional y los controles del visor quedan fuera del documento. La mejora futura P-172 sigue sin especificación de formato.

El autor aprobó estas seis decisiones para el editor de superficies. Se conservan A-138, A-139 con sus cuarenta decisiones y A-140 a A-142. La verificación de este incremento se limita a la autoría en Windows.

### 7C-01 — Geometrías admitidas

Rectángulos horizontales, polígonos planos convexos o cóncavos y planos inclinados admiten edición con identidad persistente. También los huecos poligonales y las exclusiones rectangulares o poligonales. Validar degeneraciones, cruces propios e incompatibilidades entre contornos. Separar definición confirmada, geometría evaluada y representaciones derivadas. Quedan diferidos los terrenos complejos, las superficies no planas y la detección avanzada en mallas arbitrarias.

### 7C-02 — Generación híbrida y extensible

El inspector ofrece generación desde la selección del viewport y creación manual. Priorizar la cara real comprobable de cubos, planos y plataformas rectangulares. Una aproximación requiere elección y advertencia de limitaciones. Mostrar previsualización y permitir cancelar o confirmar. Cada resultado confirmado tiene UUID propio, asociación explícita y geometría editable. Cambiar la transformación actualiza la evaluación sin sobrescribir la definición local. Sustituir el modelo visual tampoco la regenera.

Regenerar exige acción explícita, análisis de ediciones manuales y referencias, y correspondencia verificable para retener UUID. Ante ambigüedad detener la operación. Desactivar requiere solicitar la eliminación de los resultados correspondientes y conservar las superficies manuales. Las operaciones confirmadas admiten deshacer y rehacer. Se difieren caras circulares automáticas y reconocimiento avanzado en glTF complejos.

### 7C-03 — Identidades auxiliares

Huecos, exclusiones, volúmenes de restricción y niveles tienen UUID persistente único por clase en el proyecto. El contrato de identidad de volúmenes queda definido para futuro uso. Su implementación tridimensional está excluida. Separar propiedad, asociación, geometría, ubicación y orden de la identidad. Usar referencias tipadas con contexto verificable. Editar conserva UUID. Duplicar crea UUID y remapea enlaces internos. Eliminar o introducir incompatibilidades exige revisar dependencias y resolver explícitamente. Los derivados regenerables pueden carecer de UUID.

### 7C-04 — Eliminación de entidades asociadas

Antes de eliminar revisar toda la rama y las referencias de los sistemas implementados. Ofrecer eliminación, desvinculación o reasociación válida. Para las dos últimas opciones conservar por defecto geometría global e identidad. Tratar los dependientes conforme a la elección y mantener el nivel organizativo. Rechazar cascadas silenciosas, destinos ambiguos o cambios parciales. Integrar diagnóstico, historial, guardado y recuperación.

### 7C-05 — Versiones de escenas

Las nuevas usan v2. Abrir conserva la versión y los datos sin escritura, migración ni generación de contenido. Solo se admite reescritura v1 compatible cuando su conservación esté probada. El contenido incompatible exige autorización explícita desde el administrador o al guardar. Cancelar conserva el original y la edición en memoria. Actualizar una escena mantiene sus referencias e identidad, valida, respalda y publica de forma recuperable según A-138 y A-142. No migra otros documentos, escenas o catálogos. Se excluyen conversiones descendentes y limpieza automática de revisiones o respaldos.

### 7C-06 — Representabilidad y tolerancias

Admitir resultados fielmente representables aunque cambie la forma evaluada. Mantener identidad, definición original y convenciones matemáticas. Diagnosticar y rechazar incompatibilidades o exigir resolución expresa. Mantener la restricción de escalas negativas, rechazar escala cero y bloquear inversiones imposibles. Diferenciar validez matemática, aptitud espacial y capacidad de movimiento. Probar por separado posición, ángulo, coplanaridad, área mínima, intersección y equivalencia. Ningún umbral autoriza corregir silenciosamente vértices.

### Representación provisional del prototipo

El objeto de escena v2 agrega `space`. Sus listas `levels` y `surfaces` contienen UUID y nombres. El nivel registra cota de referencia y entidades miembros. El apoyo indica entidad opcional, nivel opcional, procedencia manual, cara o caja, marca de edición, vértices XYZ y regiones con identidad, distinción de hueco y vértices. Proyecto y escena aportan el contexto de las referencias locales. Los contornos omiten el vértice de cierre repetido. Las coordenadas se guardan en metros en el marco de A-141. Se excluyen proyecciones, filtros de vista, borradores, historial y evaluaciones globales. El [informe](../INFORME_ETAPA7C.md) detalla precisión, umbrales y límites experimentales. Este esquema del prototipo puede evolucionar.

## Persistencia táctica de A-143

Este es el contrato lógico de [7D-10](TECHNICAL_DECISIONS.md#7d-10) y [H01](TECHNICAL_DECISIONS.md#h01). El prototipo 7C.1 conserva su esquema efectivo de proyecto v1 y escenas v1/v2. La evolución y la compatibilidad descritas aquí están aprobadas, pendientes de implementación y pruebas. No se fijan nombres JSON ni representación binaria.

### Documentos y resolución del modo

Proyecto v2 admite configuración general completa o ausencia explícita. Los proyectos nuevos reciben inicialmente lado 1 m, origen X/Z (0,0), giro 0° y política de mínimo 75 %. Proyecto v1 permanece legible sin base táctica almacenada. Catálogo v1 continúa sin cambios. Las versiones de proyecto y escena evolucionan de manera independiente. Un mismo proyecto puede contener escenas de versiones diferentes.

|Documento de escena|Proyecto sin base, v1 o v2|Proyecto v2 con base|
|---|---|---|
|v1 o v2, herencia implícita|Herencia sin resolver|Usa la base sin reescribir la escena. v1 carece de superficies y no genera casillas por la configuración sola.|
|v3 sin configuración|Sin generación|Sin generación aunque exista base|
|v3 heredada|Herencia sin resolver, sin generar|Usa la base sin duplicar sus datos|
|v3 propia|Usa su configuración completa, incluso con proyecto v1|Usa su configuración completa con independencia de la base|

Las nuevas escenas comienzan heredando. En v3 es obligatorio declarar uno de los tres modos. Omitirlo deja la escena incompleta. Distinguir ausencia admitida, dato inválido, nulo y valor predeterminado. No suplir errores silenciosamente. Personalizar copia la base si existe o permite introducir el conjunto completo manualmente. No hay herencia por campo. Restablecer herencia no crea una base. Ausencia de configuración efectiva, cero casillas calculadas, fallo de generación y ocultación visual son estados distintos. Conservar siempre las definiciones espaciales.

### Referencias y regiones

Persistir las referencias de autoría con su identidad contextual y la evidencia necesaria para [recuperar continuidad](TECHNICAL_DECISIONS.md#h02) después de guardar, cerrar y reabrir. El contexto comprende proyecto inequívoco y verificado, escena, superficie, índices horizontales, lado, origen, giro normalizado, política, umbral activo cuando corresponda y versión semántica. La altura y la revisión interna del generador no lo identifican. Mantener referencia original, causa y diagnóstico si desaparece el apoyo o cambia la compatibilidad. Exigir evidencia antes de recuperar automáticamente la misma identidad. Preservar las confirmaciones expresas reversibles. El formato de evidencia está pendiente. No se guardan inicialmente casillas ni índices derivados, ni se impone un registro permanente de cada generación.

[H04](TECHNICAL_DECISIONS.md#h04) amplía la autoría prevista. Cada exclusión conserva UUID, contorno y asociaciones propios aunque toque, solape, contenga o coincida con otra o coincida parcial o totalmente con un hueco. Mantener su selección, edición, eliminación y duplicación individual. Conservar la validez de cada anillo y las restricciones de huecos entre sí y de regiones exteriores. Solo se deriva la unión para [medir la restricción](SCENE_MODEL.md#geometría-táctica-de-a-143). Nunca sustituir originales por la unión. El validador de 7C.1 todavía rechaza cruces, contactos y anidaciones de regiones interiores.

### Evolución y recuperación

- Abrir proyectos anteriores no añade configuraciones, migra ni escribe. Generar derivados no cambia versiones. Mantener versión si la escritura resulta verificablemente compatible. Para nuevos datos autoritativos usar proyecto v2 o escena v3 según corresponda. Una personalización local no obliga a actualizar el proyecto.
- Analizar antes de confirmar cambios de modo, edición o eliminación de la base y cambios de regiones. Incluir escenas dependientes cerradas, referencias y edición pendiente. Hacer explícitos, diagnosticables y reversibles los cambios. Invalidar derivados afectados sin reescribir automáticamente las escenas heredadas.
- Aplicar PE-08 a PE-10 y A-93 a A-96. Actualizar cada documento existente solo con autorización previa, respaldo, preparación, validación de dependencias, publicación coordinada y recuperación verificable. Cancelar conserva originales. Preservar extensiones desconocidas o impedir escrituras inseguras. Sin conversiones descendentes ni limpieza automática de respaldos.
- Proteger frente a escritores anteriores incluso si la versión de proyecto sigue siendo v1. Probar rechazo o lectura segura, interrupciones, coexistencia, recuperación y reconstrucción equivalente. El diario actual prevé una carpeta de revisión por operación. No se presume que garantice una publicación conjunta de varias revisiones. Si resulta insuficiente, informar antes de implementar y no publicar estados incoherentes. La coordinación y la unidad de historial de proyecto y escena (H13) siguen abiertas en P-163.

### Alcance contractual de 7D.3a

[A-144](TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) preserva A-143 y H01–H04. La precisión de las fuentes condiciona los derivados. Una conversión del backend, una costura reconstruida o una unión temporal no altera la geometría de autoría ni fusiona identidades. Una propiedad indeterminada no acredita desaparición ni continuidad de una referencia. Conservar la fuente y bloquear los usos que dependan de comprobaciones pendientes.

G01–G05 y la ampliación aceptada no amplían la autoría de 7C. No se incorporan campos, estados serializados, versiones, migraciones ni persistencia táctica. Siguen abiertos la representación numérica y sus efectos sobre lectura, escritura y exportación, junto con P-163 y H13.

### Declaraciones en memoria de 7D.3b

[A-145](TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) representa H01 en [Grid.h](../src/grid/Grid.h). Solo la construcción explícita de un proyecto nuevo aporta valores iniciales. Las escenas v1/v2 heredan de manera implícita. En la representación lógica v3, omitir el modo produce configuración incompleta. La escena propia puede aportar todos los valores sin base de proyecto. Personalizar copia el conjunto general disponible y restablecer herencia no crea una base. No se rellenan campos ausentes.

El [cierre formal de 7D.3b](TECHNICAL_DECISIONS.md#cierre-formal-de-7d3b) acepta los fundamentos en memoria. Si una declaración válida queda sin evaluar por su representación numérica, se conserva sin corregir ni redondear sus valores. La aceptación provisional de CB02 no fija una codificación angular o numérica persistente ni habilita la generación real o las etapas posteriores.

La resolución distingue configuración efectiva, ausencia deliberada, herencia sin resolver, entrada incompleta, inválida o no evaluable. La vista previa de retirada enumera dependencias y referencias heredadas suministradas, también de escenas cerradas. No modifica definiciones. Las [pruebas](../PRUEBAS_7D3B.md) usan objetos en memoria, sin abrir ni escribir documentos para resolverlos.

No cambian versiones, campos JSON, lectores ni escritores. Los identificadores de ejecución y publicación y los registros derivados no adquieren autoridad persistente. La revisión correctiva conserva en memoria las causas de incertidumbre y los estados por propiedad. Una normalización angular no representable no sustituye la declaración original ni produce una clave efectiva. P-163 y H13 siguen abiertos. El historial y las modificaciones permanentes requieren coordinación recuperable posterior.

### Autoridad y derivados en el diseño de 7D.3c

[A-146](TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) mantiene los esquemas, lectores y escritores existentes. La geometría confirmada, sus marcos y las identidades conservan autoridad. Planos, rebases, límites, proyecciones, componentes y evidencia de generación serán derivados en memoria. La conversión para cálculo o presentación no sustituye el valor almacenado. Una representación angular que exija migrar claves, versiones semánticas o datos persistentes requiere decisión independiente antes de adoptarse. Ni I ni la [preparación de II](../INFORME_ETAPA7D3C_II.md) introducen campos, escrituras ni migraciones. El resto angular firmado y los desplazamientos locales se mantienen en memoria. P-163 y H13 siguen abiertos.

## Cámaras de escena en CAM-1

Las reglas de identidad, recursos, estado y preferencias se conservan en [C01](../DECISIONES_SISTEMA_CAMARAS.md#c01--cámaras-como-entidades-del-escenario), [C16](../DECISIONES_SISTEMA_CAMARAS.md#c16--plantillas-reutilizables-de-cámaras), [C17](../DECISIONES_SISTEMA_CAMARAS.md#c17--persistencia-del-sistema-de-cámaras), [C18](../DECISIONES_SISTEMA_CAMARAS.md#c18--edición-visual-y-previsualización-de-cámaras). La codificación local descrita aquí es una decisión de implementación de CAM-1.

La escena conserva entidades, nombres, transformaciones, comportamiento, proyección, distancia, altura, orientación, inclinación, campo vertical, tamaño ortográfico, recortes, objetivos y selección por modo. Sin asignación explícita se conserva el comportamiento anterior. La vista del editor y los cambios temporales de F5 quedan fuera del documento. Se respetan las reglas de actualización con respaldo y la declaración táctica de v3. La primera implementación solo escribe herencia explícita al trasladar la herencia implícita anterior. Otras declaraciones no implementadas se rechazan sin reescritura. C16 y C17 reservan versiones de recursos y recuperación avanzada. No se establece formato binario ni solución de exportación.

## Entradas del diseñador en CAM-2
La implementación local para Windows conserva en el manifiesto una extensión opcional `designerInputs`, con versión interna, referencia de movimiento y política de giro. Distingue los mapas y ajustes de exploración y táctica. Aceptar un cambio de entradas usa la transacción común del proyecto. La ausencia de extensión permite abrir proyectos anteriores sin reescribirlos. Las preferencias futuras del jugador, la cámara del editor y los cambios de F5 no se almacenan en esta extensión.

Cada entidad de cámara de escena v3 puede definir permisos en `cameraAccess` para ambos modos. Sin personalización se usan los permisos del comportamiento. El guardado de escena conserva asignaciones y permisos independientemente de las entradas de proyecto. Mantener la versión actual del editor para editar documentos con estas extensiones. Son decisiones de implementación Windows dentro de A-147, C15 y C21. No definen formato de exportación.

## Seguimiento opcional de cámaras en CAM-3

En escenas v3, el componente opcional `tracking` acompaña a `camera`. Su ausencia conserva el comportamiento anterior. Las opciones y rangos del editor Windows se definen en `TrackingFields.h`. El grupo ordenado contiene UUID de entidad con desplazamiento XYZ o UUID vacío con punto mundial, peso positivo, radio, prioridad y obligatoriedad. El sustituto se identifica por UUID. Las referencias adicionales sin resolver se diagnostican y no se reasignan por nombre. La duplicación remapea referencias internas. La simulación, posiciones recordadas, velocidades, muestras temporales y ajustes de sesión quedan fuera del archivo. El formato local no implica aprobación de una representación binaria de destino.

## Activación y transiciones en CAM-4

La escena v3 admite entidades con componente opcional `cameraZone`. Tienen identidad y transformación normales. La geometría local X/Z se filtra por altura Y y opcionalmente por UUID de apoyo. No se incorpora al modelo de navegación. La asociación principal y la alternativa apuntan a UUID de cámara. En cámaras, `cameraPolicy` guarda prioridad adicional, respaldo, entrada opcional y excepciones por UUID de origen. Al duplicar se remapean las referencias internas. Las referencias ausentes no se sustituyen por nombre.

El manifiesto puede guardar los valores comunes en `designerInputs.director` con la transacción de controles. La ausencia conserva los valores iniciales, con corte predeterminado. Precedencia de transición en orden descendente — par dirigido, entrada del destino, proyecto. No se guardan las solicitudes, bloqueos activos, modificaciones temporales ni progreso de F5. Implementación Windows, sin formato binario de destino aprobado.

## Restricciones de cámara · CAM-5 local

En escena v3 cada cámara puede incluir `cameraLimits` con dos configuraciones ordenadas, exploración y táctica. Contienen límites activables, referencia, volumen protector, categorías, estrategias, grupos y excepciones por UUID. Se remapean enlaces internos al duplicar. La ausencia del componente conserva el comportamiento anterior. La sesión no guarda los resultados efectivos, ausencias simuladas, opacidades temporales ni estados de recuperación. No cambia el catálogo ni el manifiesto de movimiento.

El controlador resuelve la solicitud de CAM-4 y construye la vista deseada, incluido el seguimiento y la transición. Se buscan vistas que satisfagan simultáneamente los límites activos y el volumen libre. No se da prioridad a una restricción para omitir otra. La estrategia del diseñador determina las alternativas que se intentan. Si no se puede validar ninguna, se suspende la imagen y se informa la incidencia. Los tratamientos visuales se calculan desde la vista efectiva y no afectan las colisiones. Son decisiones técnicas locales de Windows.

### CAM-6 · presentaciones locales de escena v3

La clave opcional `presentations` reúne recorridos (`paths`), secuencias (`contexts`), efectos (`effects`) y sus reglas de mezcla. La entidad de cámara utiliza el componente opcional `travel` para referenciar una trayectoria e indicar cómo recorrerla. Los tiempos se expresan en segundos, las posiciones en metros y los ángulos en grados. Los recorridos, secuencias y efectos tienen UUID de escena y nombres editables. Duplicar una cámara conserva el vínculo compartido. Duplicar la escena genera nuevas identidades y reasigna sus referencias. Los vínculos no resueltos se diagnostican sin reconstruirlos por nombre.

Las acciones de avance, retroceso y pausa se añaden al final de las acciones de cámara sin cambiar los índices previos. Las asignaciones se conservan en las entradas de proyecto. Los controles temporales de presentación, la reducción de efectos y los participantes simulados no se guardan. Para editar escenas con estas extensiones debe usarse una versión compatible del editor. Esta representación de Windows no establece un formato de exportación ni la herencia de plantillas de CAM-7.

### CAM-7 · extensión local de catálogo, escena y proyecto

Cada revisión de plantilla ocupa un recurso inmutable de tipo `camera-template` versión 1. El catálogo identifica la serie y sus revisiones. La configuración y el recorrido incluido se leen mediante los mismos validadores que en la escena. Para compartir entre proyectos se vincula el catálogo existente. La copia explícita genera una serie independiente. Las referencias locales requieren identidades compatibles o reasignación explícita.

En escenas v3 el componente opcional `template` de formato 1 conserva catálogo, serie, UUID de revisión y número de versión. Se guardan los valores efectivos. Las diferencias frente a esa revisión definen las personalizaciones, con colecciones como unidad. Un valor igual a su base vuelve a ser heredado. La identidad, transformación y asignación por modo son de la instancia. No hay actualización automática ni sustitución por nombre. Las escenas sin vínculo mantienen su interpretación. La revisión ausente se diagnostica. Una actualización de otras escenas requiere confirmación y usa el registro recuperable del proyecto. El documento abierto se guarda por separado.

La política de diseño opcional `cameraSave` versión 1 forma parte de las entradas del proyecto. Su ausencia selecciona recuperación contextual. La simulación de cámara v2 existe solo en memoria de Playtest y admite capturas v1 de ajustes manuales. Revalida identidad, modo y solicitudes. No guarda al personaje ni escribe partidas. Las preferencias simuladas se descartan al reiniciar o salir y quedan separadas de las del editor. Quedan pendientes el sistema general de partidas, los perfiles reales del jugador, los eventos y el cambio de escena en juego. No se establece formato VMU ni compatibilidad con Dreamcast.

### CAM-8 · perfiles de presentación

El objeto opcional `designerInputs.displays` versión 1 contiene `active` (índice inicial de F5, −1 para ventana) y `profiles`. Cada registro ordena nombre, plataforma, resolución horizontal y vertical, proporción de pantalla, política (vertical, horizontal, referencia completa, bandas, recorte), proporción de referencia y dos grupos de cuatro márgenes porcentuales (izquierdo, superior, derecho, inferior) para acción e interfaz. La proporción del píxel es la de pantalla dividida por la de resolución. Sin datos se usa la ventana y se ofrecen los perfiles de referencia. La selección temporal de F5, las guías y la comparación no se guardan.

## CON-1 · Construcción visual

Extensión Windows de escena v3 con gridMode inherited. components.construction de formato 1 acompaña a primitive cubo. Guarda wall, exclusion (UUID o vacío) y faces (principal y resto), cada una con tint, label, png en base64, repeat, scale y degrees. Copia PNG hasta 2048 × 2048 por aplicación, con el límite existente de 16 MiB por escena. No depende de la ruta fuente. Para v1/v2 se mantiene la actualización explícita con respaldo. Usar editor compatible para conservar componentes nuevos.

### Escena v4 · A-149

Se conservan los componentes de v3 y gridMode inherited. En local se admite exactamente una de position convencional o constructedPosition. Esta última requiere format 1, base y pivotLocal de tres coordenadas y terms de 0 a 64 elementos. Cada término contiene vector no nulo y turns con 1 a 8 pares axis (X, Y o Z) y degrees no nulos entre −180 y 180. No hay recursión ni ejes consecutivos iguales. Las secuencias se ordenan estrictamente por giros, sin repetir. Para un solo giro la componente axial del vector se suma a base y se almacena a cero. Los escalares construidos son cadenas decimales canónicas del valor binario64 exacto, sin exponente, hasta 256 caracteres y magnitud 10⁹. El centro evaluado debe caber en ±9999 m por eje.

El punto local q se transforma en base + suma de vectores girados en orden + rotación local de escala por (q − pivotLocal). Se aplica después la jerarquía. El centro evaluado en q=0 es una caché derivada. No se persiste por separado. No se guardan referencias al destino. Operaciones fuera de dominio o equivalencias no demostrables no autorizan pasos. Se conservan los límites de documento.

El lector admite v1–v4 y rechaza versiones desconocidas y representaciones simultáneas. Las escenas anteriores conservan su versión al guardar sin nuevas necesidades. Para guardar una posición construida desde una versión anterior el editor ofrece una copia hermana -v4-XXXXXX, con las revisiones activas y recursos internos. Se conservan los identificadores y las referencias a catálogos externos. Se valida antes de cambiar de proyecto. Cancelar deja el original intacto. Abrir v4 con una versión compatible del editor.

#### Creación y actualización explícita de escenas

El contenedor project.json sigue en versión 1. El editor crea escenas nuevas en v4, incluso vacías. Una figura convencional conserva position. Las escenas existentes de versiones anteriores mantienen su versión hasta una actualización explícita. Si una escena anterior necesita una posición construida, Guardar copia v4 pide confirmación para esa escena. La copia conserva el UUID del proyecto, de la escena y de los catálogos. No se pueden editar simultáneamente dos ubicaciones con la misma identidad.

Se valida la copia en lectura antes de liberar las reservas del origen. Se obtiene la escritura exclusiva en la carpeta hermana, se guarda y se verifican las revisiones activas antes de cambiar el proyecto del editor. Si falla, se intenta recuperar el original comprobando la instantánea y la reserva. Si otra instancia tomó la identidad o cambió el índice, no se habilita escritura insegura. La escena pendiente continúa en memoria. Cancelar no crea carpetas ni modifica la escena original. Los proyectos sin archivo writer siguen protegidos.

### CON-1.1 · Parámetros de creación

El proyecto continúa con project.json v1 y sus entradas designerInputs existentes. La escena inicial v4 emplea A-149 sin conversión adicional. El proyecto nuevo incluye el catálogo local Recursos y una cámara principal de seguimiento asignada a ambos modos. No se agregan objetos de demostración. La creación se prepara en un directorio temporal hermano y se publica mediante renombrado al terminar.

El archivo auxiliar configuracion-con1.json v1 contiene version, project (UUID) y values. Es la copia independiente al crear el proyecto de los parámetros de cuadrícula, exploración, perfil de movimiento, costes y diagonales, cámara inicial, referencia del movimiento y construcción. No contiene rutas personales, geometría ni vínculos de anclaje. Al editar las cámaras y los controles rigen las fuentes actuales de escena y proyecto. El auxiliar conserva los valores iniciales. La actualización explícita por copia conserva el archivo. No se agrega a carpetas anteriores. Si falta se mantienen los valores de fábrica. Si está dañado se avisa y se conserva el archivo. No se cambian los contratos de lectura, escritura exclusiva y recuperación de escenas.

Preferencias.json versión 1, bajo EnlaceNocturno en la ubicación de QSettings de usuario, contiene editor, defaults, inputs y version. Importar requiere versión y claves admitidas, tipos y rangos válidos y controles reconocibles por el codec existente. La escritura usa QSaveFile. Un archivo personal ilegible inhibe el autoguardado hasta aplicar explícitamente una configuración. Se crea una copia .bak antes de reemplazarlo. Los archivos INI del perfil conservan geometría de ventanas, vistas, rutas y recientes. Son locales a Windows y quedan fuera de la exportación JSON.

### CON-1.1 Fix1 · Cuadrícula de sesión

Los valores de cuadrícula elegidos en el panel táctico que difieren de los iniciales se recuerdan en la configuración de vista local Scenes6D, bajo el UUID del proyecto y el de la escena. Cubren lado, origen X/Z, ángulo, política y porcentaje. Al recuperar la vista se validan los rangos y se respetan los parámetros del proyecto para los campos sin ajuste local. Una copia explícita v4 con las mismas identidades comparte esta preferencia del usuario. No se escribe en escenas, manifiestos ni configuracion-con1.json. En otro perfil Windows puede ser necesario volver a elegir el origen.

### Escena v5 · Figuras de CON-2

El contenedor project.json mantiene su versión 1. Las escenas v1–v4 se leen con sus reglas anteriores. Una definición de figura requiere v5. Guardar en una escena anterior requiere aceptar una copia hermana -v5-XXXXXX. El original conserva su revisión y versión. Cancelar conserva la sesión en el original. Una escena nueva sin figuras sigue usando v4.

La entidad incluye components.figure opcional con format 1, construction de formato 1 sin pared ni exclusión y la referencia de primitiva de cubo del catálogo integrado. La geometría de figure prevalece sobre la primitiva. local mantiene la alternativa de A-149. El orden de los dos acabados de construction corresponde a tapas o plano y superficie lateral o curva.

- kind toma 0 plano, 1 extrusión, 2 elipsoide o 3 semielipsoide.
- shape toma 0 rectángulo, 1 cuadrado, 2 triángulo, 3 círculo, 4 elipse, 5 polígono regular, 6 libre, 7 trapecio u 8 semicírculo.
- width, depth y upperWidth son dimensiones locales. segments controla los lados o divisiones y bands las franjas. outline es una lista de ternas XYZ en el plano local Y igual a cero. Su orden define la conectividad del perfil libre.
- direction es una terna local. length mide el desplazamiento en esa dirección normalizada o el diámetro vertical del elipsoide completo. endScale escala el extremo respecto del origen local. growth toma 0 directo, 1 opuesto o 2 centrado. startCap y endCap son booleanos.
- Los triángulos, las coordenadas UV evaluadas y los índices de dibujo son derivados. No se escriben ediciones UV por vértice ni topología volumétrica arbitraria en esta implementación.

### Escena v5 · figure.format 2 de CON-2.1

Se mantiene la versión de escena y de project.json. Cada componente figure puede usar el formato 1 paramétrico o el formato 2 editable. Un documento puede contener ambos. El formato 2 conserva los campos de origen del formato 1 y añade dos listas obligatorias.

- vertices contiene ternas XYZ locales finitas. El dominio de edición admite de 3 a 65536 puntos distintos.
- faces contiene de 1 a 65536 caras. Cada objeto guarda loop, una secuencia orientada de 3 a 1024 índices de base cero sin cierre repetido, region (0 inicio, 1 extremo, 2 lateral) y uv, una pareja por esquina en el orden de loop. Las dos tapas comparten el primer acabado y los laterales el segundo.

Los bucles y sus coordenadas son la geometría autoritativa. Los parámetros de origen no se vuelven a evaluar para regenerar una edición. Se validan contornos, orientación y vecindades antes de escribir y al abrir. Se admiten superficies abiertas. No se almacena triangulación. El editor solicita copia explícita al guardar por primera vez geometría directa en un proyecto sin ella. Rechazar la copia deja los cambios sin guardar. El lector anterior de CON-2 compara la definición de formato 1 completa, por lo que rechaza el componente ampliado. Conservar el original para trabajar con ese lector.

### Escena v5 · appearance.format = 1 (CON-3)

El componente opcional `components.appearance` solo se admite con `construction` en v5. Los lectores v5 de CON-2 comprueban la cantidad exacta de componentes al leer construction y rechazan la entidad ampliada. Se mantienen las versiones de project.json, catálogos y figure. No se regeneran UV ni geometría de figuras editadas al abrir.

La tabla de escena `appearanceResources` contiene tres diccionarios con claves UUID canónicas. Solo se escribe el cierre de dependencias de las asignaciones utilizadas. Dos definiciones diferentes bajo la misma clave son inválidas.

- `images` guarda name, png en base64 (máximo 2048 × 2048) y catalog, resource, part. Las tres últimas cadenas están vacías para una fuente local. Para una imagen de catálogo identifican el catálogo, el modelo y su parte. Si falta el recurso externo se diagnostica la ausencia y se conserva la imagen PNG local.
- `textures` referencia image y describe wrap (0 repetición, 1 espejo, 2 límite), smooth y mips.
- `materials` guarda name, color, texture (vacío para color uniforme), alpha (0 opaco, 1 máscara, 2 mezcla), opacity y threshold entre 0 y 1, unlit, twoSided y emission de 0 a 10.

Cada `binding` de la lista `bindings` identifica material y target. Los destinos son −3 para entidad, −2 para principal o tapas, −1 para resto o laterales y desde 0 para el índice de cara de autoría. Se resuelve cara, región, entidad y acabado previo, en ese orden. Un destino ausente hereda sin borrar el componente anterior. Los índices se verifican contra la figura evaluada o las seis caras del cubo en orden −X, +X, −Y, +Y, −Z, +Z.

La aplicación guarda mode (0 original, 1 planar, 2 caja, 3 cilindro, 4 esfera), axis (0 X, 1 Y, 2 Z), world, stretch, origin XYZ, size, repeat, offset y pivot en pares UV, mirrorU, mirrorV y degrees. La lista manual vacía indica UV derivadas. Si tiene contenido hay una fila por cara y un par por esquina. Las UV manuales preceden al modo de proyección y reciben la transformación de aplicación. La lista loops del componente conserva los índices de autoría para asignaciones de cara o UV explícitas. Se rechazan topologías incompatibles y dependencias inválidas antes de publicar la revisión.

El editor solicita una copia hermana v5 antes de introducir la primera apariencia en un proyecto existente con escenas. Cancelar conserva el original sin escribir. El proyecto recién creado en la sesión admite la ampliación directa. El lector anterior no debe usarse para editar la copia.

Las preferencias globales de Biblioteca de texturas se conservan con QSettings de usuario, grupo de aplicación EnlaceNocturno/Textures3, independiente de la escena y de la configuración de proyecto. roots contiene rutas de búsqueda, size el tamaño de miniatura y recursive, automatic y monitor controlan subcarpetas, carga inicial y seguimiento. favorites y recent son rutas locales. Las ubicaciones se excluyen del archivo intercambiable de preferencias de creación.


### Escena v5 · appearance de formato 2

Se admite el componente opcional components.appearance con format 2 exclusivamente junto a instance, nunca con construction. Su ausencia conserva íntegro el aspecto importado. El formato 1 continúa reservado a construction. Los materiales locales comparten appearanceResources con las figuras. La identidad de entidad, instance.id y su definition de catálogo y recurso conservan el contrato anterior. No se modifican project.json, catálogos, figure ni el modelo fuente.

Cada entrada de bindings tiene target. El objeto vacío representa la instancia. Una región utiliza node, mesh y material, UUID locales al mismo recurso padre, correspondientes al nodo, malla y material **originales**. Se agrupan todas las primitivas de esa combinación. El ordinal de sección solo existe en memoria. El orden de escritura es lexicográfico por esa terna de UUID, con la instancia primero. No se admiten duplicados, entradas sin propiedades, ni bindings vacíos.

Cada entrada admite independientemente material (UUID de appearanceResources.materials), transform (size, repeat, offset, pivot, degrees, mirrorU y mirrorV según el orden de CON-3) y, solo en región, uv con channel 0 y corners, pares U/V en orden de esquina de triángulo. Las UV requieren compatibility con version 1, topologyHash y sourceUVHash. Ambos son SHA-256 en hexadecimal minúsculo con prefijo sha256:. Se conserva el límite de 16 MiB por escena. Los campos desconocidos, referencias locales inválidas y versiones incompatibles se rechazan. El lector anterior exige construction para appearance y rechaza la escena ampliada.

#### Huellas de compatibilidad 1

La entrada es la primitiva estática normalizada por el importador, antes de aplicar matrices de nodo, cambios de orientación del renderizador o modificaciones particulares. Los prefijos son bytes ASCII sin terminador. Todos los enteros son uint32 little endian. Los escalares se convierten a IEEE 754 binary32 little endian, con ambos ceros representados como +0. Se usan los datos finitos aceptados por el importador.

- Topología. Prefijo EN-TOPO-1, cantidad de vértices, cantidad de índices, posiciones XYZ de todos los vértices en orden de almacenamiento y secuencia completa de índices de triángulos.
- UV. Prefijo EN-UV0-1, las mismas dos cantidades y pares UV del canal 0 recorridos por índice, conservando repeticiones y costuras. Cuando falta el canal se usa el valor normalizado por el importador.

Las huellas no identifican subrecursos. Cualquier diferencia de posición u orden se trata de forma conservadora. La resolución exige una única primitiva, la misma cantidad de esquinas y coincidencia de ambas huellas. Si falla, se conservan las UV persistidas, se muestran las de origen y se mantienen las otras propiedades compatibles. Una región ausente se conserva inactiva. Sin reasignación por semejanza ni por orden.

Un proyecto anterior requiere copia explícita para la primera escritura de formato 2, incluso si ya contiene formato 1. Los proyectos nuevos del editor admiten directamente esta representación. Las revisiones y mecanismos de recuperación permanecen vigentes.

### [Cierre de CON-3](CIERRE_CON3.md)

Quedan aceptados los dos formatos de apariencia descritos arriba. CON-3.3 conserva escena v5, figuras, proyecto y catálogos. Las preferencias de biblioteca y la disposición no forman parte del proyecto.

## Espacio multivista del editor · Cierre integrado

El [espacio multivista del editor](CIERRE_UI01.md) guarda paneles, barra, vistas y pestaña de materiales en preferencias globales. Se mantienen escena v5 y los formatos de proyecto, catálogo, figuras y apariencia.
