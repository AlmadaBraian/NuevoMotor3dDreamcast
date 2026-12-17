# Arquitectura general

## 1. Propósito

Definir límites y responsabilidades para que el editor Windows, la validación de proyectos y los runtimes de destino puedan evolucionar sin acoplar el modelo de autoría a una API gráfica o al sistema operativo.

## 2. Principios

1. **Modelo neutral:** los datos de proyecto, escena, entidades y componentes no dependen de Qt, OpenGL, KallistiOS, KGL, PVR ni del hardware.
2. **Núcleo sin ventana:** lectura, modificación, validación y persistencia del modelo deben poder realizarse sin iniciar una ventana o renderer.
3. **Responsabilidades separadas:** modelo, persistencia, importación de recursos, herramientas de editor, sistemas de juego, validación de plataforma y renderers tienen límites explícitos.
4. **Autoría distinta de ejecución:** preferencias, selección y cámaras del editor no se serializan como datos de runtime por defecto.
5. **Compatibilidad declarada:** cada destino declara capacidades y restricciones; validación/exportación informa incompatibilidades, conversiones y pérdidas.
6. **Extensión controlada:** tipos de componentes y recursos deben poder ampliarse sin convertir cada sistema consumidor en una lista cerrada de casos.

Los diez principios aprobados y el registro de los aspectos que siguen pendientes se mantienen en [Decisiones técnicas](TECHNICAL_DECISIONS.md). En particular, las capacidades reales por plataforma aún requieren investigación.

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
| Interfaz lógica del catálogo | Buscar recursos por UUID/tipo, resolver referencias, consultar archivos, dependencias, subrecursos y sus correspondencias, disponibilidad, integridad y validación; registrar recursos y preparar operaciones | Exponer decisiones del almacenamiento físico a escenas o componentes |
| Adaptador de almacenamiento del catálogo | Leer/escribir datos autoritativos según el mecanismo que se decida; preservar datos desconocidos o impedir una escritura insegura | Definir identidad o semántica de recursos |
| Resolución y validación | Resolver ubicaciones y referencias, comprobar archivos, integridad, dependencias y compatibilidad por destino | Reparar o reasignar automáticamente por nombre o hash |
| Importadores/operaciones físicas | Incorporar, vincular, convertir y mover archivos; usar staging, journal y recuperación en operaciones multiarchivo | Publicar cambios parciales como operaciones completadas |
| Importadores y adaptadores de recursos | Importar jerarquías completas, conservar o registrar identidad y correspondencias, y reportar pérdidas o conversiones de animación según evidencia | Equiparar uno a uno Object/Mesh/Armature/Bone/Action con conceptos neutrales o tratar nombres/índices como identidad |
| Sistemas neutrales de animación y deformación | Evaluar clips con identidad persistente de targets de definición y resolverlos en la instancia importada concreta; mantener reproducción, pose y deformación mutable por instancia; consumir recursos compartidos sin modificarlos | Inferir compatibilidad de targets por nombre/índice; reasignar targets perdidos/ambiguos; fijar blending, looping, retargeting, algoritmos matemáticos o límites de plataforma aún no aprobados |
| Validador/exportador de destino | Calcular dependencias transitivas, resolver externos y comparar requisitos con capacidades declaradas | Producir paquete válido con dependencias obligatorias ausentes o dar por soportado algo solo porque funciona en Windows |
| Renderer Windows | Mostrar contenido mediante backend de Windows | Definir el modelo neutral |
| Runtime Dreamcast | Ejecutar contenido convertido/compatible en hardware objetivo | Depender de Qt u OpenGL |

Estas responsabilidades son objetivos de diseño; sus APIs y asignación a módulos están pendientes.

La evaluación neutral usa la jerarquía completa de nodos como fuente de transformaciones; no deriva la jerarquía de la lista de joints ni convierte cada nodo en entidad de escena. Una `Entity` puede contener una `ImportedHierarchyInstance` conceptualmente distinta de la entidad, del recurso de definición y de sus `NodeDefinition`; si requiere identidad persistente y su ámbito siguen pendientes (P-28), una definición se puede compartir entre instancias, con estado mutable propio por instancia. `NodeInstance` es la resolución contextual de un nodo dentro de una instancia. Las contribuciones de transformación de entidad y raíz importada se conservan separadas y ambas participan en la evaluación final; orden y fórmula siguen pendientes. Los canales conservan identidad de target de definición y se resuelven por instancia. Identidad no implica compatibilidad con otra definición: se exige asociación explícita verificable y evidencia, con diagnósticos ante pérdida, duplicación o ambigüedad. `SkinDefinition` contextualiza roles joint con identidad conceptual `(SkinDefinitionIdentity, NodeDefinitionIdentity)`; siguen pendientes la identidad persistente de `SkinDefinition`/`SkinBinding` y cuándo `NodeDefinition` requiere identidad persistente (P-29–P-31); `SkeletonResource` y `SkinBinding` siguen siendo conceptos separados, y las inverse-bind matrices pertenecen al binding concreto. Las reglas matemáticas, formatos y su implementación siguen pendientes. Proyectos y catálogos tienen identidades persistentes independientes, cada una con ámbito de unicidad por clase (A-64/A-65). Un proyecto puede vincular varios catálogos y cada catálogo puede usarse desde varios proyectos; no existe catálogo principal obligatorio (A-66). Las referencias califican el recurso por tipo, catálogo responsable y UUID, agregando identidad compuesta y contexto del padre para subrecursos (A-67). Copia semántica, restauración, clonación, vinculación e importación conservan las semánticas distintas aprobadas en A-68. Los mecanismos operativos siguen abiertos en P-36–P-43.

## 5. Catálogo lógico de recursos

El catálogo es una interfaz lógica autoritativa del editor, separada del mecanismo físico de almacenamiento. JSON, SQLite y cualquier alternativa siguen abiertos; escenas, entidades y componentes dependen del contrato de la interfaz, no del formato elegido. La interfaz debe permitir buscar recursos por UUID y tipo dentro del catálogo responsable, resolver referencias calificadas con contexto explícito (A-62/A-67), consultar ubicación/disponibilidad, dependencias directas y transitivas, subrecursos, integridad, validación y compatibilidad con Dreamcast; también registrar/actualizar recursos, gestionar vínculos externos, registrar derivados con procedencia y preparar, validar y confirmar eliminaciones.

Cada entrada representa la identidad de un recurso, no necesariamente un archivo. Los archivos asociados que lo componen tienen roles y pueden verificarse individualmente (existencia, tamaño y SHA-256 cuando corresponda). Las dependencias directas declaradas son autoritativas; las transitivas se calculan. Las referencias desde escenas/componentes y las relaciones informativas o de procedencia son relaciones distintas. Resultados calculados/cacheados se distinguen de datos autoritativos y señalan cuando no pudieron verificarse. Consultar no modifica datos autoritativos.

La identidad lógica de un subrecurso se compone de `(parentResourceUuid, subresourceUuid)` y el catálogo es su autoridad (A-28/A-37). Los UUID se validan por clase y ámbito (A-60): escenas y entidades son únicas dentro del proyecto (A-27/A-61), y los recursos dentro del catálogo que los administra (A-62). No se exige unicidad global de `subresourceUuid`. Blender, GLTF y GLB son representaciones técnicas, nunca autoridades de identidad. El registro de correspondencias entre identidades lógicas y representaciones forma parte del mecanismo normal del catálogo, con relaciones de cardinalidad flexible: una identidad puede tener varias representaciones, una representación puede derivar de varias identidades y puede no haber contraparte directa. Este contrato lógico no depende del backend físico del catálogo.

Los índices GLTF, nombres, rutas y referencias internas pueden localizar elementos solo dentro de la representación concreta inspeccionada; no son identidad persistente. Los objetos consumidores (por ejemplo, entidades que usan una Action, Image o Material) mantienen identidad separada del recurso y no alteran su identidad al cambiar la asignación. UUID coincidentes entre clases o ámbitos independientes no son por sí solos colisión; la autoridad que valida no amplía el ámbito (A-60). Los catálogos se seleccionan mediante vínculos explícitos del proyecto, sin búsqueda implícita entre ellos. La identidad del catálogo no es su localizador físico (A-65/A-66).

Custom Properties de Blender y `extras` GLTF/GLB pueden transportar UUID, pero se validan en formato, ámbito, unicidad y procedencia. La ausencia de UUID transportado no autoriza a inventar correspondencias. Las colisiones se determinan dentro de clase y ámbito, se diagnostican y no se resuelven automáticamente por heurísticas. Copias, importaciones e integraciones usan correspondencias explícitas tipadas y contextualizadas de origen/destino; solo se actualizan referencias dirigidas al objeto afectado. Evidencia insuficiente o ambigua deja el conflicto sin resolver con diagnóstico (A-63). Se distinguen estados como identidad embebida y verificada, recuperada por correspondencia, asignada localmente, confirmada por el usuario, duplicada, ambigua y perdida/no verificable; no se fija aquí un enum.

Las correspondencias deben poder conservar evidencia de procedencia, herramienta y versión, representación inspeccionada, localizadores contextualizados, huellas, fundamento de asociación y conflictos. Un hash identifica una representación o archivo concreto, pero no demuestra equivalencia semántica. El registro debe poder expresar linaje ante copias, divisiones, fusiones, reemplazos y transformaciones estructurales; conservar un UUID no prueba continuidad semántica. La decisión de continuidad queda abierta. Solo los elementos cuya utilidad de autoría, edición, reutilización o runtime lo justifique serán subrecursos visibles; nodos, samplers, canales, primitives y accessors no se exponen automáticamente.

La arquitectura distingue almacenamiento (interno/externo vinculado), disponibilidad (disponible/ausente/inaccesible), integridad (verificada/modificada/desconocida/pendiente), validación (válida/inválida/pendiente), compatibilidad por destino y operación recuperable activa. La naturaleza derivada y su procedencia son información aparte. Referencias rotas, dependencias ausentes, ciclos relevantes, recursos compartidos y posibles recursos sin uso se expresan como diagnósticos del grafo cuando corresponda. Los ciclos se evalúan según la semántica del tipo de dependencia.

La resolución, migración, validación y operaciones físicas son responsabilidades conceptualmente separadas. Un SHA-256 puede registrarse por archivo; un manifiesto determinista opcional puede resumir archivos y roles de un recurso compuesto, sin sustituir sus hashes individuales. La política y frecuencia de verificación siguen pendientes. No hay reparación ni remapeo automático por nombre, ruta, índice, hash, contenido, similitud o localizador técnico (A-34/A-63). Las posibles vinculaciones o reparaciones se presentan al usuario para confirmación.

### Operaciones recuperables

Toda operación que afecte varios archivos o el catálogo usa staging y un journal persistente con tipo e ID, recursos, ubicaciones anterior/nueva, archivos, tamaños y hashes esperados, etapas, estado de publicación y diagnósticos/decisiones pendientes. Antes de publicar se verifican archivos, referencias y dependencias afectadas. La operación solo se completa cuando archivos y catálogo son consistentes. Para reemplazos se mantiene snapshot recuperable de lo anterior hasta verificar el resultado. La recuperación tras interrupciones (incluidos permisos, disco lleno, bloqueos o cambios inesperados de origen) es automática únicamente si el resultado no es ambiguo; de lo contrario requiere intervención. Antes de eliminar se evalúan referencias directas e indirectas y se bloquea o exige resolver explícitamente el impacto.

## 6. Flujo conceptual

1. Abrir manifiesto y comprobar versión/identidad.
2. Resolver referencias calificadas conservando tipo, catálogo responsable, UUID y, para subrecursos, `(parentResourceUuid, subresourceUuid)` con contexto del catálogo padre (A-60/A-62/A-67). El catálogo se determina por vínculos explícitos, no por búsqueda entre catálogos. Identidad y localizador físico son datos separados.
3. Validar estructura, tipos, jerarquía y recursos ausentes.
4. Presentar/editar mediante servicios neutrales y herramientas del editor.
5. Para previsualizar o exportar, consultar capacidades del destino y reportar problemas. La exportación identifica recursos raíz usados, resuelve UUID y cierre transitivo, resuelve o incorpora externos, comprueba existencia/integridad/formato y capacidades Dreamcast, ejecuta conversiones, genera un manifiesto de runtime y verifica el paquete final. Dependencias obligatorias ausentes o conversiones fallidas invalidan el paquete.
6. Convertir recursos mediante importadores/adaptadores explícitos. Todo remapeo por copia, importación o integración usa correspondencias explícitas/contextuales; conflictos ambiguos permanecen sin resolver y se diagnostican (A-63). Recursos externos conservan UUID propio y pueden permanecer vinculados o incorporarse como internos; su ubicación no es su identidad. Reparaciones por hash y fusiones por contenido requieren confirmación.

## 7. Límites técnicos que requieren diseño

- Esquema de componentes extensible, validación de propiedades desconocidas y compatibilidad entre versiones.
- Mecanismo físico y esquema del catálogo, manifiestos auxiliares, frecuencia de hashes, rendimiento en catálogos grandes y conflictos Git/concurrencia; identidad propia del catálogo y relación/organización entre proyectos y catálogos siguen abiertas.
- Identidad/ámbito de `ImportedHierarchyInstance`, condiciones de identidad de `NodeDefinition`, identidad de `SkinDefinition`/`SkinBinding` siguen pendientes (P-28–P-31); los mecanismos operativos de proyecto y catálogo quedan abiertos en P-36–P-43.
- La investigación experimental inicial y complementaria de identidad Blender/GLTF/GLB está documentada; faltan pruebas adicionales de operaciones estructurales, terceros y versiones. El diseño físico del registro de correspondencias y su integración con el catálogo siguen pendientes.
- Detalles de staging/journal/recuperación y su interacción con edición concurrente.
- Convenciones de unidades, matrices, orden de composición, handedness y conversiones de backend.
- Modelo de capacidades del destino y severidad de diagnósticos; la validación por plataforma está aprobada, el catálogo concreto de capacidades sigue pendiente.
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

