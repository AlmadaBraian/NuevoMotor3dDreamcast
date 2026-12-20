# Enlace Nocturno · Informe de la etapa 6D

## Resumen ejecutivo

El editor de Windows conserva una escena activa por vez dentro de un proyecto con múltiples documentos. Se verificaron el ciclo de edición, guardado y reapertura, la independencia de instancias, la conservación de referencias y la recuperación básica. El ejemplo Archipiélago incluye tres escenas y un único catálogo editable Puerto con dos recursos. La implementación mantiene el formato de autoría separado de cualquier representación futura de Dreamcast.

La revisión previa incluyó los seis documentos oficiales, las dos investigaciones de identidad glTF, PROTOTIPO y los informes de 3, 4, 5, 6B y 6C. Se mantuvieron A-51, A-93 a A-96 y A-138 como criterios de diseño. Las nueve verificaciones manuales y las cinco adicionales comunicadas por el usuario pertenecen a 6C. Los resultados siguientes corresponden a 6D.

## Arquitectura y formato provisional

El módulo neutral en C++17 contiene Scene, Entity, ImportedHierarchyInstance, SceneDocument y Project. El almacén comprueba y materializa todos los documentos activos del manifiesto sin crear un viewport. El adaptador SceneCodec usa JSON de Qt Core y las primitivas de almacenamiento de 6C. La lectura de imágenes sigue en Qt Gui. No se requiere Widgets ni OpenGL para scene_store. El editor mantiene una copia de trabajo con su propia selección e historial.

| Documento o campo | Contrato de este prototipo |
|---|---|
| project.json | type project, version 1, id, name, links. Se admite scenes opcional. Su ausencia en proyectos de 6C equivale a no tener escenas registradas. Se añade al publicar la primera escena. Sin migración al abrir. |
| scenes[] | id de escena, revision de almacenamiento y digest SHA-256 de los bytes de scene.json. La revisión localiza la carpeta relativa de la versión publicada. |
| `<revision>/scene.json` | type scene, version 1, project, id, name y entities en orden padre antes de hijos. Cada guardado con cambios produce otra carpeta. Renombrar cambia la revisión y mantiene el id. |
| entities[] | id, name, parent (UUID o null explícito en raíces), local, components y editor. Deben existir todas las propiedades conocidas. |
| local y offset | position, rotation y scale como tres vectores de tres números finitos. Se serializan los float del modelo a través de números JSON de Qt. |
| components | Objeto vacío si la entidad no tiene recurso. primitive guarda catalog y resource. instance guarda id, definition con catalog y resource, y offset. El prototipo admite una sola de estas dos formas por entidad. |
| editor | hidden y locked booleanos compartidos. No definen visibilidad o bloqueo del videojuego. |

JSON UTF-8 con salida determinista del kit actual, límite de 16 MiB por documento. UUID en minúsculas con guiones y sin llaves. Se rechazan claves duplicadas, documentos ilegibles, identificadores inválidos, versiones incompatibles, relaciones inválidas, transformaciones fuera de rango y discrepancias de integridad. La construcción de Scene rechaza ciclos y padres ausentes o posteriores. Se valida la unicidad de entidades entre todas las escenas vigentes. También se verifica la unicidad de instancias en el proyecto como medida provisional, sin cerrar P-28.

Una extensión que deja interpretar el núcleo conocido y cuya huella es válida permite inspección de solo lectura. La comparación byte a byte con la proyección conocida bloquea la escritura del proyecto ante componentes, propiedades o codificaciones adicionales. Es conservadora incluso ante diferencias de formato. Datos desconocidos quedan intactos en disco. La edición temporal de una copia de solo lectura no puede publicarse. Si una escena no puede validarse, la apertura completa del proyecto falla antes de reemplazar el trabajo actual.

### Transformaciones, identidades y correspondencias

Sistema diestro, Y arriba, distancias en metros, vectores columna y matrices en filas contiguas. Local = T · Rz · Ry · Rx · S, Euler local XYZ en grados. Global = global del padre · local. Se admiten posiciones y ángulos entre −9999 y 9999 y escalas positivas por eje de 0,01 a 100. Se conservan los valores locales originales. Para visualizar y seleccionar se usa global de entidad · offset local de instancia antes de la jerarquía importada. El offset no altera el espacio de los hijos de la entidad. Estas convenciones del prototipo dejan abiertos P-03 y P-04.

Cada instancia tiene un UUID y una transformación propia. El recurso de la entidad referencia la definición compartida. Los nodos internos se identifican dentro de esa definición mediante las correspondencias de 6C. Su identidad en una instancia resulta de combinar la instancia con la definición de nodo. La previsualización estática comparte geometría y materiales. No se crean entidades por nodo, ni se guardan vértices, imágenes o handles en scene.json. No hay editor de nodos ni de offset independiente.

La limitación de 6C era la comparación parcial de tablas y la dependencia del orden de recorrido de static-1. Se contrastaron todas las entradas de ambas tablas (incluidos materiales generados) y los UUID y padres de los nodos al reabrir glTF y GLB. Se exige la misma representación de origen, huellas y perfil. No se intentan reconciliar originales alterados o cambios de perfil. La reapertura de documentos existentes consume las identidades almacenadas.

### Referencias no resueltas

La ausencia intencional de malla deja components vacío. Si falta un catálogo, se encontró otro UUID, falta el recurso o su definición es incompatible o no reconstruible, se mantiene el par original. La jerarquía muestra una advertencia y el inspector permite consultar los UUID. Un cubo rosa seleccionable marca geometría ausente en el visor y queda fuera del cálculo de superficies de colocación. El marcador no interviene en la serialización. Al restaurar el catálogo y reabrir, o localizarlo explícitamente, se pueden resolver de nuevo los mismos identificadores.

## Administración, edición y preferencias

Archivo → Administrar escenas (Ctrl+O) muestra la escena activa, estado, UUID y número de entidades. Permite crear (también Ctrl+N), abrir, renombrar, duplicar y eliminar previa confirmación. La copia reemplaza las identidades de escena, entidades e instancias, remapea padres y metadatos y conserva las referencias externas. Si la activa tiene cambios, duplicarla requiere guardarlos primero. Renombrar actualiza el documento publicado y mantiene los cambios de composición pendientes. En v1 solo existen enlaces internos a padres y referencias calificadas a recursos. No hay enlaces entre escenas. Los campos desconocidos bloquean también eliminación y duplicación.

Ctrl+S guarda la escena o pide nombre para un borrador. Ctrl+Alt+S confirma el nombre del proyecto y deja pendiente la composición. Ctrl+Mayús+S guarda todo lo pendiente. Actualmente solo la escena tiene cambios diferidos, ya que nombre de proyecto, vínculos e importaciones se publican al confirmarse. Ninguna de esas acciones abre administradores. Ctrl+W cierra la escena y deja un borrador vacío.

QUndoStack identifica el índice limpio tras guardar y lo reconoce al deshacer. El asterisco y el estado de la escena siguen la edición de entidades, jerarquías, transformaciones y metadatos. Guardar, Descartar y Cancelar protegen las transiciones con cambios en el proyecto. Ante fallo se conserva la escena activa. Cambiar de escena reemplaza el historial. El ensayo sin proyecto de las etapas previas continúa siendo temporal.

QSettings local en Scenes6D conserva geometría de ventana, última escena por proyecto, modo y paso de colocación, altura y colocación continua por proyecto. Por par proyecto/escena conserva cámara, vista, selección, cuadrícula, ejes e intervalo y activación del ajuste. Los recientes de 6C siguen disponibles. Las preferencias no ensucian la escena.

## Publicación y recuperación

Se reutilizan la exclusión de escritor por proyecto de 6C y el journal previo con huellas anterior y prevista, identidad de operación, autoridad y carpeta. Se valida el candidato en memoria. Tras registrar el plan se preparan una copia anterior del manifiesto, su reemplazo y, si corresponde, stage-UUID/scene.json. Se verifica la copia y se mueve a una revisión nueva. Solo se publica el índice del proyecto después de comprobar las revisiones anteriores y nuevas y revalidar el manifiesto. Se vuelven a verificar las huellas publicadas antes de finalizar. Cambios externos detectados abortan la operación.

Una eliminación es lógica. Solo se quita la entrada del manifiesto. Las revisiones anteriores se conservan para evitar invalidar lectores. No se eliminan recursos ni se reescriben los otros documentos de escena. Las revisiones crecen en disco y todavía no se recolectan. No constituyen una interfaz de historial o copias de seguridad.

Al reabrir, la verificación de las escenas precede a la resolución del journal. Con evidencia coherente se reconoce el conjunto anterior o el publicado. Ante ambigüedad se conserva evidencia y se bloquea la escritura. Los lectores pueden continuar sobre documentos inmutables. Rigen los límites de Windows local, escritores cooperantes y carpetas de confianza descritos en [6C](INFORME_ETAPA6C.md). No se garantiza durabilidad multiarchivo ante cortes eléctricos ni exclusión frente a cambios hostiles después de la última comprobación.

## Verificación ejecutada

CMake, Ninja, MinGW GCC 15.1.0 y Qt 6.12.1 del entorno. Release en build/stage6D. CTest final de 10/10 en 45,25 segundos. Las ocho suites anteriores no se modificaron. En una primera ejecución manipulation detectó que los marcadores capturaban clics de la prueba de profundidad. Se limitó esa selección al viewport que los dibuja y se volvió a ejecutar la suite completa.

| Suite | Segundos | Resultado |
|---|---:|---|
| scene | 0,01 | Pasó |
| manipulation | 0,02 | Pasó |
| editor | 3,36 | Pasó |
| entities | 8,75 | Pasó |
| assets | 1,08 | Pasó |
| project_ui | 4,14 | Pasó |
| scene_ui | 5,33 | Pasó |
| scene_store | 8,61 | Pasó |
| persistence | 12,22 | Pasó |
| import_model | 1,72 | Pasó |

### Cobertura de los controles solicitados

- 1–14 y 31. scene_store trabaja con QCoreApplication en una carpeta temporal. Crea y reabre un proyecto, escenas vacías y pobladas. Compara datos neutrales por entidad, nombres, UUID, relaciones, TRS locales, matrices globales y de modelo, metadatos y referencias. Verifica las texturas y correspondencias de ambos modelos, estados diferentes en instancias compartidas y dos carpetas de recursos después de varias duplicaciones.
- 15–19. Renombrado y reapertura por el mismo UUID, duplicación con remapeo, eliminación sin perder modelos, rechazo de colisiones entre escenas, padre inexistente y ciclo. scene_ui también ejecuta operaciones desde el administrador.
- 20–24. Ausencia del catálogo, guardado de la referencia pendiente, rechazo de otro catálogo en su ruta y resolución al restaurarlo. Pruebas de sintaxis, duplicados, tipo, versión, pertenencia, escala cero, extensiones y componentes desconocidos con huella válida. Se rechazan cambios con un segundo acceso sin permiso de escritura.
- 25–27, 32 y 33. scene_ui ejercita acciones de la ventana, asterisco, deshacer hasta el estado guardado, rehacer, Guardar, Descartar, Cancelar, guardado separado de proyecto y escena, ocultación y bloqueo, cierre fallido por conflicto externo e historial limpio tras reabrir. Se verifican selección, vista superior, cuadrícula y ajuste sin cambio de manifiesto. Se comprueba que guardar no cree ni muestre administradores.
- 28–30. Alteración externa de la revisión, modificación del manifiesto durante una eliminación e interrupciones inyectadas por excepción tras preparar, tras mover la revisión y después de publicar el manifiesto. La reapertura reconoce respectivamente el nombre anterior, anterior y nuevo. La prueba ambigua conserva el journal y bloquea escrituras. No se cortó la alimentación ni se mató el proceso durante una escritura.

### Distribución y comprobación gráfica

- Compilación en `build/stage6D/EnlaceNocturnoEditor.exe`. [Portable](build/portable-etapa6D/EnlaceNocturnoEditor.exe) y [ZIP](build/EnlaceNocturnoEditor-etapa6D.zip) con runtime del compilador, DLL y plugins de Qt y licencia de cgltf. [Proyecto de ejemplo](build/portable-etapa6D/Ejemplo6D/project.json).
- SHA-256 del ZIP `2E01EE8FC493C05540994F508B86CA3A124BF1BA7EE8E372EDCDBD78D2773AFC`. Coincidieron los 37 archivos extraídos y los del portable. El ejecutable extraído también coincide con la compilación Release. Se añadió el arnés y Qt6Test solo a la copia de verificación tras el cotejo.
- Se inició el ejecutable extraído con PATH limitado a Windows y sin QT_PLUGIN_PATH. Se observaron Qt6Core, Qt6Gui, Qt6Widgets, Qt6OpenGL y Qt6OpenGLWidgets en la carpeta extraída. En esas condiciones, dos ejecuciones consecutivas del arnés gráfico de la ventana real abrieron el ejemplo desde disco y recorrieron las tres escenas. Cada proceso terminó antes de iniciar el siguiente, ambos con código 0 y manifiesto intacto. El cierre normal de la ventana se probó en el arnés. El arranque separado del ejecutable fue oculto.
- Capturas de [Administrar escenas](build/etapa6D/escenas.png), [Baliza](build/etapa6D/escena1.png), [Puerto](build/etapa6D/escena2.png) y [Canal](build/etapa6D/escena3.png). Se revisaron visualmente jerarquía, controles, estados y texturas. Se corrigió una superposición de texto en la barra de estado. No se realizó una sesión manual interactiva ni una prueba física en otro equipo sin Qt. Quedan por revisar distintas escalas de pantalla, diálogos de error y selección visual de marcadores en equipos diferentes.

## Archivos y estado de Git

Creados en 6D:

- src/editor/Scenes.cpp
- src/store/SceneCodec.cpp y SceneCodec.h
- tests/SceneStoreTest.cpp y SceneUiTest.cpp
- INFORME_ETAPA6D.md

Modificados:

- CMakeLists.txt y PROTOTIPO.md
- src/editor/Assets.cpp, EditorCamera.h, Entities.cpp, Geometry.cpp, Geometry.h, MainWindow.cpp, MainWindow.h, Projects.cpp, Viewport.cpp y Viewport.h
- src/scene/Scene.cpp y Scene.h
- src/store/Project.h, Store.cpp y Store.h

Rama Interfaz_grafica. Al inicio figuraban los cambios preparados y locales de las etapas anteriores. Durante la ejecución se observó una actualización externa de HEAD a e53cf1d, con el trabajo previo de 6C en 7c8a386. El árbol de esos dos commits coincide. No se revirtió esa actualización ni se intentó reconstruir el índice anterior. Al comprobar el estado final no había cambios preparados. Los archivos de 6D quedaron locales, incluidos los nuevos sin seguimiento. No ejecuté add, commit ni push. Se cotejaron los documentos previos y se modificó solo PROTOTIPO.md entre los catorce revisados. git diff --check sin errores. Los artefactos de 6D usan carpetas nuevas en build.

## Límites y revisión futura

Se mantiene una sola composición activa. La carga completa y la comprobación de todas las revisiones favorecen la validación de identidades y tienen un costo que crece con el proyecto. Para 6E quedan las mediciones de escalabilidad, la evaluación de limpieza de revisiones, interrupciones reales, disco lleno, permisos, corrupción ampliada y concurrencia entre procesos. No se inició esa campaña. Permanecen provisionales el formato, el uso de Qt JSON (P-154), el ámbito de instancia y las convenciones matemáticas. No hay autoguardado, recuperación de sesiones sin guardar, animación, reimportación avanzada ni exportación.
