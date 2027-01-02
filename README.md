# Enlace Nocturno Editor

Enlace Nocturno Editor es una herramienta de autoría y previsualización en Windows para crear videojuegos destinados principalmente a Sega Dreamcast.

## Estado del prototipo de Windows

**El autor aceptó funcionalmente 7C y 7C.1 para Windows tras confirmar 14 de 14 pruebas manuales satisfactorias en 7C.1.** El [prototipo](PROTOTIPO.md) permite [editar entidades, jerarquías y transformaciones](INFORME_ETAPA3.md), [colocar cubos, esferas, cilindros y planos](INFORME_ETAPA4.md) e [importar modelos estáticos glTF 2.0 y GLB](INFORME_ETAPA5.md). El ensayo sin proyecto sigue siendo temporal.

**La etapa 6A de investigación concluyó y la 6B consolidó el diseño.** [A-138](docs/TECHNICAL_DECISIONS.md#a-138--sistema-de-persistencia-de-proyectos-y-catálogos) aprueba diez decisiones de persistencia. El [contrato de autoría](docs/PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) establece JSON versionado, documentos separados por escena y recurso, conservación de originales y guardado manual recuperable.

- [6C](INFORME_ETAPA6C.md) incorporó proyectos, catálogos y reconstrucción de modelos estáticos a partir de originales conservados.
- [6D](INFORME_ETAPA6D.md) incorporó varias escenas por proyecto, una activa a la vez, con entidades, relaciones, transformaciones, instancias, metadatos y referencias sin resolver. El historial de edición es de sesión.
- [6E](INFORME_ETAPA6E.md) comprobó integridad, recuperación y concurrencia local y midió rendimiento en Windows. Registró [13/13 suites aprobadas](resultados6E/ctest.txt) y 126 interrupciones de operaciones. El alcance es guardado manual en disco fijo local, carpetas de confianza y escritores cooperantes. No se demostró durabilidad ante pérdida de energía.

La [investigación 7A](docs/ARCHITECTURE.md#14-antecedentes-espaciales-y-de-combate) concluyó y **7B consolidó el diseño de A-139**. La selección geométrica y la guía de colocación del editor no implementan transitabilidad ni movimiento táctico. [7C, editor de superficies transitables](docs/ROADMAP.md#7c--editor-de-superficies-transitables) incorpora autoría, previsualización y persistencia. [7C.1](PROTOTIPO.md#etapa-7c1--edición-visual-de-superficies) añade dibujo en el visor y edición de vértices. En la [ejecución final de CTest](resultadosCierre7C/ctest.txt) pasaron las 17 suites Release en una sola corrida. Ver [informe de cierre](INFORME_CIERRE_ETAPA7C.md). La manipulación de superficies completas queda [pendiente de definición](docs/TECHNICAL_DECISIONS.md#edición-futura-de-superficies-completas). El diseño de [A-143](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) está aprobado y documentado. El autor aprobó el cierre documental de 7D.2. La subdivisión aprobada de 7D.3 comprende los bloques a–f.

### Cierre de 7D.3a

El autor aceptó la investigación original, la ampliación y la verificación complementaria de regresiones. **7D.3a queda formalmente cerrada** por CF01–CF04. [A-144](docs/TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) consolida G01–G05. La generación geométrica sigue pendiente.

En 151 casos se observaron diferencias de topología y precisión. En la ampliación, el oráculo coincidió con las 56 expectativas por superficie. Boost.Geometry obtuvo 55 coincidencias estrictas y Clipper2 pasó de 35 a 36 con reconstrucción racional en ambas escalas. Clipper2 fue más rápido en las cargas directas medidas. Ambos perdieron un corredor de una ULP. El backend y la precisión productiva siguen abiertos.

Al cierre de 7D.3a el antecedente Release era **17/17 en 253,29 s**, incluido `import_model` en 6,05 s. Tras tres timeouts, P-174 sigue abierto por intermitencia de causa indeterminada. Se conserva el límite de 45 s. El cierre documental no repitió las suites.

### Cierre de 7D.3b

El autor aprobó [A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) y cerró formalmente 7D.3b tras aceptar la implementación original y las siete correcciones. La biblioteca C++17 `en_grid` resuelve configuraciones en memoria, proyecta coordenadas y representa identidades y referencias. Los contratos de entrada, resultados, proveedores, vigencia y consultas se comprobaron con datos sintéticos. El editor de 7C.1 conserva su interfaz y sus formatos.

En Windows Release pasaron las tres suites neutrales con y sin editor y las 17 regresiones en 152,81 s. P-174 sigue abierto. El [informe de cierre](INFORME_CIERRE_7D3B.md) distingue estos antecedentes de la revisión independiente en Linux.

La generación geométrica real sigue pendiente. Algunos orígenes y ángulos habituales quedan sin evaluar con los controles aceptados provisionalmente. P-162 y P-164 deben abordar estos rechazos antes de habilitar la generación productiva.

### 7D.3c-I aceptada (estado histórico)

El autor aceptó la entrega y su auditoría independiente. 7D.3c sigue abierta. Consultar [estado actual](PROJECT_STATUS.md) y [metodología](docs/WORKFLOW.md).

El autor aprobó el diseño de [A-146](docs/TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) y autorizó únicamente la documentación, auditoría y reproducción basal de I. El [informe](INFORME_ETAPA7D3C_I.md) separa los resultados observados de los requisitos pendientes. Boost.Geometry 1.93.0 es el candidato principal provisional en Windows. No se incorporó ninguna biblioteca. [II](INFORME_ETAPA7D3C_II.md) se presenta para revisión con precisión y preparación neutrales. III–V y las etapas posteriores permanecen sin iniciar ni autorizar.

### 7D.3c-IV en revisión

Tras aceptar II, III y III.1, el autor aprobó Boost.Geometry 1.93.0 con Multiprecision racional como backend inicial condicionado de Windows. [Generación en memoria y límites de IV](INFORME_ETAPA7D3C_IV.md). V sigue sin autorización.

CMake reutiliza Boost 1.93.0 en `build/III/boost_1_93_0` o en la raíz verificada indicada por `EN_GRID_BOOST_ROOT` (entorno o `-D`). Comprueba versión, cabeceras principales y huella de la licencia BSL 1.0. Si falta el árbol predeterminado, extrae únicamente las cabeceras y la licencia del [ZIP oficial](https://archives.boost.io/release/1.93.0/source/boost_1_93_0.zip) en `build/III/boost_1_93_0.zip` o `-DEN_GRID_BOOST_ARCHIVE=<archivo>`, tras verificar el SHA-256 fijado en [PrepareGridBoost.cmake](cmake/PrepareGridBoost.cmake). No descarga archivos ni reemplaza instalaciones incompletas. Para comprobar una extracción externa completa, cotejar los archivos de `boost/` con ese ZIP verificado.

Para las pruebas de IV, usar una consola de desarrollo con MinGW compatible con Qt 6, CMake, Ninja y Python 3.10 o posterior en PATH. Indicar el prefijo del kit de Qt mediante QTDIR, CMAKE_PREFIX_PATH o `-QtPrefix`. Desde la raíz, con directorios nuevos para una compilación limpia, ejecutar lo siguiente.

```powershell
./tests/run_generation.ps1 -BuildRoot build/iv-clean -out build/iv-logs
```

El ejecutor construye las dos configuraciones Release y el editor, ejecuta las pruebas focales y el contraste, y mide las cargas. La última carga puede devolver 1 si la preparación bloquea el hueco decimal. Consultar los registros CTest, verified.csv y bench.csv por separado.

## Objetivos

- Unificar en un proyecto la autoría de escenas 2D, 3D, narrativas y mixtas.
- Contemplar sprites y personajes 2D, modelos creados en Blender, y un futuro sistema de esqueletos y animaciones que pueda validarse para Dreamcast.
- Mantener un modelo de datos de proyecto y escena independiente de Qt, OpenGL, KallistiOS, KGL, PVR y del sistema operativo.
- Permitir que un renderer de Windows y un renderer de Dreamcast consuman los conceptos compartidos mediante adaptadores propios.
- Vincular catálogos que identifican recursos con UUID estables, independientes del nombre y la ubicación. Las escenas conservan referencias calificadas y cada catálogo relaciona sus recursos con archivos, dependencias y diagnósticos.
- Detectar incompatibilidades con cada destino durante validación y exportación.

## Alcance de esta fase

La etapa 7B es exclusivamente documental. El autor aprobó los [contratos técnicos previos a 7C](docs/TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c). La implementación aceptada de 7C y su mejora visual 7C.1 preservan [7C-01 a 7C-06](docs/PROJECT_FORMAT.md#decisiones-de-autoría-7c). Las [subetapas del prototipo](docs/ROADMAP.md#sistema-espacial-del-prototipo-de-windows) son independientes del plan general, cuya etapa 7 sigue dedicada a animación esquelética.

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

[A-139 — Sistema espacial, transitabilidad y movimiento](docs/TECHNICAL_DECISIONS.md#a-139--sistema-espacial-transitabilidad-y-movimiento) reúne [40 decisiones funcionales](docs/PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139). Exploración libre y combate comparten [superficies explícitas de la escena](docs/SCENE_MODEL.md#espacio-transitable-de-la-escena). La cuadrícula táctica se deriva de ellas y permite distinguir recorridos superpuestos. El [modelo neutral](docs/ARCHITECTURE.md#sistema-espacial-en-el-modelo-neutral) integra conexiones, transporte, ocupación y despliegue. La implementación y las pruebas específicas en Dreamcast siguen pendientes.

**Cuadrícula táctica multinivel · A-143.** La exploración libre y el modo táctico comparten superficies. Una misma [cuadrícula horizontal X/Z](docs/SCENE_MODEL.md#geometría-táctica-de-a-143) permite distinguir una calle de una pasarela por su superficie, incluso si coinciden los índices. El proyecto admite una [configuración general opcional](docs/PROJECT_FORMAT.md#persistencia-táctica-de-a-143). Cada escena v3 declara si carece de configuración, hereda la general o usa una propia completa. Las casillas y los índices de consulta son [datos regenerables](docs/ARCHITECTURE.md#generación-táctica-de-a-143).

El [alcance de 7D](docs/ROADMAP.md#7d--cuadrícula-táctica-multinivel) comprende generación, representación, consulta, inspección y persistencia de las definiciones. La guía de colocación sigue siendo independiente. Las herramientas tácticas todavía no están disponibles y el movimiento y la ocupación quedan fuera de esta entrega.

**A-140, A-141 y A-142** establecen UUID de superficie únicos en el proyecto, geometría de escena o local según la asociación y actualización explícita a [escena v2](docs/PROJECT_FORMAT.md#contratos-espaciales-de-escena). El prototipo 6E sigue usando v1. P-161 a P-163 continúan parcialmente abiertos. El [plan de 7C](PLAN_ETAPA7C.md) se concreta en cuatro incrementos. Consultá el [informe de pruebas](INFORME_ETAPA7C.md) y la [guía manual](PROTOTIPO.md#verificación-manual-de-7c).

La autoría contempla construir y editar visualmente escenarios 3D con una biblioteca de assets reutilizables: colocar múltiples instancias en escenas, organizar y transformar cada instancia, y conservar la composición para volver a editarla. Importar al catálogo, crear instancias, colocarlas y editar la composición son operaciones distintas. El usuario señaló `Motor_rpg_3d` como antecedente de composición. La [revisión estática de eventos y movimiento](docs/ARCHITECTURE.md#9-antecedentes-del-prototipo) identifica comportamientos aprovechables y límites de ese prototipo. El modelo neutral de escena, el renderer OpenGL de Windows y el backend/exportación Dreamcast se relacionan mediante contratos compartidos y capacidades por destino, sin fijar aquí herramientas ni integración definitiva.

Consulte [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md) para el registro detallado y [Hoja de ruta](docs/ROADMAP.md) para las etapas y sus criterios de salida.

## Diagnósticos y validación

A-77–A-84 establecen diagnósticos no propietarios, localizados y relacionados con su alcance; severidad e impacto operativo son independientes y la validación ordinaria no modifica datos ni corrige silenciosamente. A-85 define validadores independientes y componibles; A-86 contextualiza compatibilidad por plataforma y operación, y A-88 exige validar el alcance completo de recursos y dependencias para exportación, separando validación de generación/verificación del paquete. A-89–A-92 definen dependencias, reutilización demostrable, perfiles trazables y consistencia temporal. A-93–A-96 precisan operaciones preparadas, autorización de planes, publicación coherente y recuperación basada en evidencia. Los mecanismos concretos siguen abiertos en P-54–P-69; los detalles de diagnósticos y correcciones permanecen abiertos en P-45, P-47–P-53 y P-48.

## Catálogo de recursos

El catálogo es la autoridad lógica del editor para identificar recursos, resolver referencias y consultar sus archivos asociados, dependencias e integridad. Cada recurso es único dentro del catálogo responsable y las referencias aportan contexto para resolverlo. Cada proyecto y catálogo tiene identidad persistente propia; un proyecto puede vincular varios catálogos y un catálogo puede compartirse entre proyectos. Las referencias califican el recurso por tipo, catálogo y UUID, incluidos subrecursos mediante `(parentResourceUuid, subresourceUuid)`. Los detalles operativos abiertos se registran en P-36–P-43. La importación inicial copiará al catálogo los originales y sus dependencias sin modificarlos. El catálogo podrá ser externo al proyecto. Vincular archivos de origen sin copiarlos sigue pendiente. Las escenas y componentes guardan UUID, nunca rutas físicas, por lo que mover o renombrar un recurso no cambia su identidad. El catálogo es una herramienta de autoría: la exportación resuelve el cierre de dependencias y genera los datos apropiados para el runtime Dreamcast, que no consume directamente el catálogo.

El diseño inicial prevé un manifiesto por catálogo y un documento JSON por recurso. SQLite solo se contempla como posible índice regenerable futuro. Los vínculos admiten cero o varios localizadores y persisten aunque falte el catálogo. La resolución verifica su UUID. Se separan identidad, disponibilidad, integridad, compatibilidad y capacidad por operación. Un catálogo de solo lectura puede alimentar una escena editable. Los problemas locales bloquean únicamente las operaciones que dependan de los datos afectados. Ver A-69 a A-76 y los pendientes P-38, P-39 y P-44 a P-48.

Las importaciones declaran si abarcan un recurso, un conjunto de recursos o una escena completa; comienzan con inspección de lectura, clasificación explícita de elementos y evaluación de dependencias antes de publicar. Reconocer un recurso no autoriza modificarlo. Estos contratos no determinan políticas de conversión, actualización, importación parcial ni tratamiento final de elementos desconocidos (A-97–A-101; ver [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md)).

Los subrecursos se identifican mediante `(parentResourceUuid, subresourceUuid)`, con autoridad en el catálogo y sin exigir unicidad global del UUID de subrecurso. La unicidad se valida por clase y ámbito: UUID coincidentes entre clases o proyectos/catálogos independientes no son por sí solos colisión. Remapeos por copia/importación/integración requieren correspondencias tipadas y contextuales; la ambigüedad se conserva y diagnostica. El catálogo contempla correspondencias entre identidades lógicas y representaciones Blender/GLTF/GLB, con cardinalidad flexible, evidencia, estados de incertidumbre y linaje. Las propiedades personalizadas y `extras` son transportes condicionados, no autoridad. El esquema de las correspondencias sigue abierto.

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


## Cámaras de juego
La prueba F5 conserva una vista de edición independiente. La [ampliación aprobada en A-147](docs/TECHNICAL_DECISIONS.md#a-147--ampliación-del-sistema-de-cámaras), con [las 21 decisiones originales](DECISIONES_SISTEMA_CAMARAS.md), se organiza en [ocho entregas](docs/ROADMAP.md#ampliación-de-cámaras). CAM-1 incorpora autoría y persistencia básica antes de ampliar controles o seguimiento.

### CAM-2 · Controles y navegación
En **Cámara y controles → Entradas** se editan las asignaciones por modo. En **Propiedades y vista previa → Permisos** se autorizan por cámara. El botón **Controles** de F5 consulta las entradas efectivas. La demo 3D utiliza Q/E para giro continuo, Z/X para pasos, IJKL para desplazar y C para recentrar. Las asignaciones son editables. El ejemplo incluye pasos de 45° en exploración y 90° suaves en táctica.

## CON-1 · Construcción visual

CON-1 y CON-1.1 cerradas por el autor. Consultá el [acta de cierre, validación y límites](docs/CIERRE_CON1.md).

En Windows, elegí **Construcción → Piso rectangular** o **Pared recta** y marcá dos puntos. Seleccioná la pieza y usá **Editar pieza y materiales** para cambiar medidas, textura y participación en el recorrido. Probá con F5. El ejemplo Patio se genera con la prueba construction y EN_CON1_SAMPLE apuntando a una carpeta nueva. [Alcance de A-148](docs/DECISIONES_SISTEMA_CONSTRUCCION.md).

### CON-1.1 · Windows

Archivo → Nuevo proyecto crea una escena v4, una cámara principal y el catálogo editable Recursos. Configuración… administra las preferencias personales y los valores iniciales de los proyectos nuevos. En RUN GAME, Visualización controla las capas de dibujo y Límites conserva la simulación de cámara. Consultá [la guía de validación](docs/CON1_1.md).

## Materiales y UV

[CON-3 cerrada hasta CON-3.3](docs/CIERRE_CON3.md). Ctrl+B abre recursos y construcción. Ctrl+Mayús+T abre texturas. Ctrl+U permite editar materiales y UV de figuras y modelos compatibles. La [guía](docs/CON3_3.md) explica cómo aplicar varios cambios juntos y organizar los paneles.

## Espacio multivista del editor · Cierre integrado

[UI-01 y UI-01.1 cerradas](docs/CIERRE_UI01.md). Desde Vista se organizan una, dos o cuatro vistas y los paneles. La [guía de herramientas](docs/UI01_1.md) explica cómo dibujar superficies, huecos y exclusiones.
