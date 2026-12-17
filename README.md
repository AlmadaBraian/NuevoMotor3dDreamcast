# Enlace Nocturno Editor

Enlace Nocturno Editor es un proyecto en definición para crear videojuegos destinados principalmente a Sega Dreamcast, con herramientas de edición y previsualización en Windows. Esta documentación establece el punto de partida técnico; no implica que el diseño esté cerrado ni que la implementación haya comenzado.

## Objetivos

- Unificar en un proyecto la autoría de escenas 2D, 3D, narrativas y mixtas.
- Contemplar sprites y personajes 2D, modelos creados en Blender, y un futuro sistema de esqueletos y animaciones que pueda validarse para Dreamcast.
- Mantener un modelo de datos de proyecto y escena independiente de Qt, OpenGL, KallistiOS, KGL, PVR y del sistema operativo.
- Permitir que un renderer de Windows y un renderer de Dreamcast consuman los conceptos compartidos mediante adaptadores propios.
- Mantener un catálogo lógico que da identidad UUID estable a cada recurso, independiente de su nombre y ubicación. Escenas y componentes referencian recursos por UUID; el catálogo relaciona esa identidad con archivos asociados, dependencias y diagnósticos.
- Detectar incompatibilidades con cada destino durante validación y exportación.

## Alcance de esta fase

Esta fase define arquitectura, formatos conceptuales, decisiones, riesgos y una hoja de ruta. No implementa código, no selecciona definitivamente tecnologías pendientes y no modifica los proyectos de referencia `VisualNovel_v6` y `Motor_rpg_3d`.

Los repositorios anteriores se conservan únicamente como referencias. Sus estructuras no son contratos para el proyecto nuevo.

## Estado de las decisiones

Las decisiones aprobadas enumeradas en [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) constituyen la base vigente. A-51–A-55 establecen contratos sobre instancias y transformaciones de jerarquía importada, targets de animación y roles de joint; A-60–A-68 fijan ámbitos de identidad por clase, identidad propia de proyectos y catálogos, vínculos múltiples entre ellos, referencias calificadas y semántica explícita de copia, restauración, clonación e importación.

Consulte [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) para el registro detallado y [Hoja de ruta](docs/ROADMAP.md) para las etapas y sus criterios de salida.

## Catálogo de recursos

El catálogo es la autoridad lógica del editor para identificar recursos, resolver referencias y consultar sus archivos asociados, dependencias e integridad. Cada recurso es único dentro del catálogo responsable y las referencias aportan contexto para resolverlo. Cada proyecto y catálogo tiene identidad persistente propia; un proyecto puede vincular varios catálogos y un catálogo puede compartirse entre proyectos. Las referencias califican el recurso por tipo, catálogo y UUID, incluidos subrecursos mediante `(parentResourceUuid, subresourceUuid)`. Los detalles operativos abiertos se registran en P-36–P-43. Un recurso puede comprender varios archivos o estar vinculado externamente; esos archivos se distinguen de otros recursos de los que depende. Las escenas y componentes guardan UUID, nunca rutas físicas, por lo que mover o renombrar un recurso no cambia su identidad. El catálogo es una herramienta de autoría: la exportación resuelve el cierre de dependencias y genera los datos apropiados para el runtime Dreamcast, que no consume directamente el catálogo.

El contrato lógico está definido, pero su almacenamiento físico (por ejemplo, JSON, SQLite u otra opción), el esquema concreto y varias políticas de verificación e importación continúan pendientes de investigación o decisión. La arquitectura también contempla preservación de datos desconocidos y operaciones recuperables para cambios que involucren varios archivos.

Los subrecursos se identifican mediante `(parentResourceUuid, subresourceUuid)`, con autoridad en el catálogo y sin exigir unicidad global del UUID de subrecurso. La unicidad se valida por clase y ámbito: UUID coincidentes entre clases o proyectos/catálogos independientes no son por sí solos colisión. Remapeos por copia/importación/integración requieren correspondencias tipadas y contextuales; la ambigüedad se conserva y diagnostica. El catálogo contempla correspondencias entre identidades lógicas y representaciones Blender/GLTF/GLB, con cardinalidad flexible, evidencia, estados de incertidumbre y linaje. Las propiedades personalizadas y `extras` son transportes condicionados, no autoridad. El contrato no fija todavía backend ni esquema físico.

La evidencia experimental acotada está documentada en [la investigación inicial](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY.md) y [su seguimiento sobre Actions, imágenes, texturas y reconciliación](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY_FOLLOWUP.md).

## Documentación

- [Arquitectura](docs/ARCHITECTURE.md)
- [Formato de proyecto](docs/PROJECT_FORMAT.md)
- [Modelo de escenas](docs/SCENE_MODEL.md)
- [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md)
- [Hoja de ruta](docs/ROADMAP.md)

## Plataformas contempladas

Windows es el entorno previsto para el editor y la previsualización; Dreamcast es el destino principal. Se usarán renderers independientes y se validarán capacidades por plataforma. Las APIs y capacidades exactas, el formato de intercambio y exportación deben investigarse antes de fijar contratos de implementación. La compatibilidad de DMS con esqueletos y animaciones no se considera demostrada.

El modelo neutral conserva la jerarquía completa de nodos como fuente para evaluar transformaciones y distingue entidad, instancia explícita de jerarquía importada, definición de nodo y nodo resuelto por instancia. Las contribuciones de transformación de entidad y raíz se conservan; clips resuelven targets persistentes dentro de cada instancia, sujetos a compatibilidad verificable; los joints son roles contextuales de una definición de skin. Los detalles pendientes están en [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) y [Modelo de escenas](docs/SCENE_MODEL.md). La aprobación de estos contratos no implica que el pipeline o el runtime Dreamcast estén implementados.

