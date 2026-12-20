# Enlace Nocturno Editor

A-69–A-76: los vínculos al catálogo persisten sin localizadores y admiten cero o varios; la resolución verifica el UUID declarado. Identidad, disponibilidad, integridad, compatibilidad y capacidad operativa son dimensiones independientes. Se permiten lectura segura en solo lectura, integridad parcial aislada y diagnóstico específico por operación; no hay migración automática al abrir. Sus detalles técnicos siguen pendientes en P-38/P-39 y P-44–P-48.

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

Las decisiones aprobadas enumeradas en [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) constituyen la base vigente. A-51–A-55 establecen contratos sobre jerarquías importadas, transformaciones, animación y roles de joint; A-60–A-76 fijan identidad, referencias, estados y capacidades por operación; A-85, A-86 y A-88, junto con A-89–A-92, completan el contrato de validación contextual, composición y exportación; A-93–A-96 precisan el ciclo de vida, identidad/plan, consistencia y recuperación de operaciones; A-97–A-101 establecen contratos de importación; A-102–A-118 aprueban vulnerabilidades, conocimiento, transformaciones defensivas e investigaciones; A-119–A-131 consolidan habilidades, dominio, aprendizaje/tienda, contextos, automatismos y coordinación de IA. A-87 no tiene registro independiente: su contenido queda absorbido por A-80 y A-92.

Las habilidades son recursos reutilizables separados de clases y personajes; el aprendizaje y dominio pertenecen a cada instancia. Habilidades conocidas, disponibles para aprender, registradas en la tienda, temporalmente bloqueadas por forma, habilitadas en contexto y elegibles para activación automática son estados/conceptos distintos. Las reglas funcionales aprobadas no cierran formatos ni algoritmos: consultar P-70–P-88.

A-132 aprueba el diseño funcional de misiones: definiciones independientes de eventos, progreso por instancia/partida, objetivos, decisiones y resultados narrativos, recompensas, plazos, historial y diario; también contempla generación, validación, simulación y depuración como herramientas de autoría. El contrato completo está en [Formato de proyecto](docs/PROJECT_FORMAT.md#sistema-de-misiones-a-132); sus detalles técnicos siguen pendientes en P-89–P-94 y no implican implementación.

[A-133](docs/PROJECT_FORMAT.md#eventos-y-scripting-a-133) reúne las 54 decisiones funcionales de eventos y scripting, con edición visual y textual, páginas, zonas 3D, cinemáticas, rutas programadas y pruebas aisladas. Se aprobó preparar un asistente externo para Codex cuando se definan el lenguaje y la API. Se rechazó el generador de scripts con IA integrado en el editor. El bloque permanece en fase de diseño, con [P-95 a P-107 pendientes](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes).

[A-134](docs/PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134) aprueba 39 decisiones funcionales para novela visual independiente, diálogos sobre escenarios 3D y [escenas narrativas mixtas](docs/SCENE_MODEL.md#presentación-narrativa-en-la-escena). Las tres modalidades reutilizan diálogos y el motor de A-133, con actualización directa de misiones de A-132. El diseño incluye composición, voces, localización, historial, guardado, galería, edición por nodos y pruebas aisladas. Se [rechazaron](docs/PROJECT_FORMAT.md#propuestas-rechazadas-de-a-134) las elecciones con límite de tiempo y el importador de escenas de `VisualNovel_v6`. Los [antecedentes de los prototipos](docs/ARCHITECTURE.md#10-antecedentes-narrativos) se distinguen de las capacidades del nuevo editor, aún en diseño. Los [pendientes P-108 a P-122](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) incluyen la validación futura en Dreamcast.

[A-135](docs/PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) aprueba 25 decisiones funcionales para crear menús y HUD reutilizables en Windows, operarlos con mando y combinar capas de pantalla con indicadores del mundo 3D. Incluye datos dinámicos, temas, localización y simulación aislada. El motor nuevo sigue en diseño. Los [antecedentes de ambos prototipos](docs/ARCHITECTURE.md#11-antecedentes-de-interfaces-menús-y-hud) aportan casos de prueba. Quedan pendientes los [contratos y la validación en Dreamcast](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) de P-123 a P-133.

[A-136](docs/PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136) reúne las 16 decisiones aprobadas sobre controles y dispositivos de entrada para un jugador. Windows y Dreamcast compartirán acciones lógicas configurables por contexto y perfil. La [hoja de ruta](docs/ROADMAP.md) prevé edición y pruebas aisladas en Windows, simulación de las limitaciones del mando de Dreamcast y verificación en Flycast y consola real. Los [pendientes P-134 a P-142](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) separan el diseño funcional de las decisiones técnicas y las mediciones por destino.

[A-137](docs/PROJECT_FORMAT.md#sistema-de-audio-a-137) reúne las 19 decisiones aprobadas sobre audio compartido por exploración, combate táctico, narrativa, interfaces, eventos y cinemáticas. Incluye mezcla por categorías, música contextual, ambientes, [emisores y superficies de contacto](docs/SCENE_MODEL.md#audio-en-la-escena), voces y sincronización audiovisual. El sistema sigue pendiente de implementación. La [investigación de diciembre de 2026](docs/ARCHITECTURE.md#13-antecedentes-e-investigación-de-audio) documenta ejecución parcial en Flycast con el volumen en cero. La [hoja de ruta](docs/ROADMAP.md#etapa-6--runtime-y-exportación-dreamcast) prevé comprobar la salida audible y el rendimiento en consola. Los [pendientes P-143 a P-153](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) mantienen abierta la elección técnica.

La autoría contempla construir y editar visualmente escenarios 3D con una biblioteca de assets reutilizables: colocar múltiples instancias en escenas, organizar y transformar cada instancia, y conservar la composición para volver a editarla. Importar al catálogo, crear instancias, colocarlas y editar la composición son operaciones distintas. El usuario señaló `Motor_rpg_3d` como antecedente de composición. La [revisión estática de eventos y movimiento](docs/ARCHITECTURE.md#9-antecedentes-del-prototipo) identifica comportamientos aprovechables y límites de ese prototipo. El modelo neutral de escena, el renderer OpenGL de Windows y el backend/exportación Dreamcast se relacionan mediante contratos compartidos y capacidades por destino, sin fijar aquí herramientas, formato de persistencia ni integración concreta.

Consulte [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) para el registro detallado y [Hoja de ruta](docs/ROADMAP.md) para las etapas y sus criterios de salida.

## Diagnósticos y validación

A-77–A-84 establecen diagnósticos no propietarios, localizados y relacionados con su alcance; severidad e impacto operativo son independientes y la validación ordinaria no modifica datos ni corrige silenciosamente. A-85 define validadores independientes y componibles; A-86 contextualiza compatibilidad por plataforma y operación, y A-88 exige validar el alcance completo de recursos y dependencias para exportación, separando validación de generación/verificación del paquete. A-89–A-92 definen dependencias, reutilización demostrable, perfiles trazables y consistencia temporal. A-93–A-96 precisan operaciones preparadas, autorización de planes, publicación coherente y recuperación basada en evidencia. Los mecanismos concretos siguen abiertos en P-54–P-69; los detalles de diagnósticos y correcciones permanecen abiertos en P-45, P-47–P-53 y P-48.

## Catálogo de recursos

El catálogo es la autoridad lógica del editor para identificar recursos, resolver referencias y consultar sus archivos asociados, dependencias e integridad. Cada recurso es único dentro del catálogo responsable y las referencias aportan contexto para resolverlo. Cada proyecto y catálogo tiene identidad persistente propia; un proyecto puede vincular varios catálogos y un catálogo puede compartirse entre proyectos. Las referencias califican el recurso por tipo, catálogo y UUID, incluidos subrecursos mediante `(parentResourceUuid, subresourceUuid)`. Los detalles operativos abiertos se registran en P-36–P-43. Un recurso puede comprender varios archivos o estar vinculado externamente; esos archivos se distinguen de otros recursos de los que depende. Las escenas y componentes guardan UUID, nunca rutas físicas, por lo que mover o renombrar un recurso no cambia su identidad. El catálogo es una herramienta de autoría: la exportación resuelve el cierre de dependencias y genera los datos apropiados para el runtime Dreamcast, que no consume directamente el catálogo.

El contrato lógico está definido, pero su almacenamiento físico (por ejemplo, JSON, SQLite u otra opción), el esquema concreto y varias políticas de verificación e importación continúan pendientes de investigación o decisión. La arquitectura contempla preservación de datos desconocidos, bloqueo de escrituras que no puedan preservarlos, lectura segura futura cuando sea posible y operaciones recuperables para cambios que involucren varios archivos. Un catálogo válido sin permisos de escritura puede abrirse en solo lectura; dependencias faltantes y errores localizados se conservan y bloquean únicamente operaciones que los requieran. Ver P-44–P-48 para detalles todavía pendientes.

Las importaciones declaran si abarcan un recurso, un conjunto de recursos o una escena completa; comienzan con inspección de lectura, clasificación explícita de elementos y evaluación de dependencias antes de publicar. Reconocer un recurso no autoriza modificarlo. Estos contratos no determinan políticas de conversión, actualización, importación parcial ni tratamiento final de elementos desconocidos (A-97–A-101; ver [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md)).

Los subrecursos se identifican mediante `(parentResourceUuid, subresourceUuid)`, con autoridad en el catálogo y sin exigir unicidad global del UUID de subrecurso. La unicidad se valida por clase y ámbito: UUID coincidentes entre clases o proyectos/catálogos independientes no son por sí solos colisión. Remapeos por copia/importación/integración requieren correspondencias tipadas y contextuales; la ambigüedad se conserva y diagnostica. El catálogo contempla correspondencias entre identidades lógicas y representaciones Blender/GLTF/GLB, con cardinalidad flexible, evidencia, estados de incertidumbre y linaje. Las propiedades personalizadas y `extras` son transportes condicionados, no autoridad. El contrato no fija todavía backend ni esquema físico.

La evidencia experimental acotada está documentada en [la investigación inicial](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY.md) y [su seguimiento sobre Actions, imágenes, texturas y reconciliación](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY_FOLLOWUP.md).

## Documentación

- [Arquitectura](docs/ARCHITECTURE.md)
- [Formato de proyecto](docs/PROJECT_FORMAT.md)
- [Modelo de escenas](docs/SCENE_MODEL.md)
- [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md)
- [Hoja de ruta](docs/ROADMAP.md)

El sistema de misiones se integra con los eventos, diálogos y escenas narrativas, recursos de personajes/objetos, decisiones y guardados según el modelo neutral. Sus herramientas de generación y simulación pertenecen al editor; el subconjunto de datos disponible en el runtime Dreamcast requiere diseño y validación por destino.

## Plataformas contempladas

Windows es el entorno previsto para el editor y la previsualización; Dreamcast es el destino principal. Se usarán renderers independientes y se validarán capacidades por plataforma. Las APIs y capacidades exactas, el formato de intercambio y exportación deben investigarse antes de fijar contratos de implementación. La compatibilidad de DMS con esqueletos y animaciones no se considera demostrada.

El modelo neutral conserva la jerarquía completa de nodos como fuente para evaluar transformaciones y distingue entidad, instancia explícita de jerarquía importada, definición de nodo y nodo resuelto por instancia. Las contribuciones de transformación de entidad y raíz se conservan; clips resuelven targets persistentes dentro de cada instancia, sujetos a compatibilidad verificable; los joints son roles contextuales de una definición de skin. Los detalles pendientes están en [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) y [Modelo de escenas](docs/SCENE_MODEL.md). La aprobación de estos contratos no implica que el pipeline o el runtime Dreamcast estén implementados.

