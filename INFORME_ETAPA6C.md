# Enlace Nocturno · Implementación 6C

## Revisión 1 · Apertura y guardado

En src/editor/Projects.cpp se eliminaron las llamadas al administrador al cambiar de proyecto y guardar. Solo Administrar catálogos abre la ventana. Las operaciones internas pueden refrescar una ventana ya visible. Se añadió Cerrar, se dimensionaron las columnas según encabezados y contenido y el destino muestra nombre y UUID. La importación sigue preguntando por un catálogo editable si no se eligió uno.

Guardar mantiene la edición del nombre. En src/store/Store.cpp un manifiesto idéntico evita reescrituras tras verificar acceso, instantánea y ausencia de journal pendiente. Los cambios pasan por la publicación recuperable y su verificación antes de indicar éxito. La barra advierte sobre cambios de escena en memoria. El historial de escena queda intacto.

Se amplió tests/ProjectUiTest.cpp. Acciona Nuevo y Abrir con selectores Qt automatizados, comprueba que no se cree el administrador al crear, abrir o guardar, reabre desde disco y verifica nombre y vínculos mediante un lector independiente. Cubre los cuatro mensajes, incluido un segundo acceso de solo lectura y un nombre en blanco como fallo. Comprueba apertura explícita, anchos, destino y Cerrar. Sin nueva sesión manual con diálogos nativos.

**Release de la revisión 1, 8/8 en 17,41 s.** scene 0,01 s, manipulation 0,02 s, editor 1,60 s, entities 1,44 s, assets 1,04 s, project_ui 4,46 s, persistence 7,15 s e import_model 1,66 s. La prueba gráfica adicional sobre el ZIP extraído con PATH limitado a Windows pasó con el ejemplo nuevo y colocó el faro. Se actualizaron capturas y PROTOTIPO.md.

La carpeta portable anterior contenía proyectos locales y un ejemplo con un vínculo externo. Se regeneró el ZIP en base a una carpeta limpia con un ejemplo independiente. Se preservaron los proyectos originales y el índice de Git.

## Resultado y alcance

El editor de Windows crea, abre y cierra proyectos y guarda el nombre y los vínculos del manifiesto. Cada catálogo de usuario conserva una colección de modelos estáticos. Ctrl+B permite colocar recursos reconstruidos al abrir. El catálogo integrado conserva las cuatro primitivas. Los proyectos recientes usan QSettings local. La ventana de catálogos muestra acceso, rutas, identidad y diagnósticos. El guardado manual excluye la escena. Los cambios de nombre y vínculos se confirman directamente, sin un búfer persistente de edición del proyecto. El historial de escena conserva su propio estado de modificación y se pide confirmación al descartar cambios con proyecto abierto.

Sin proyecto sigue disponible el ensayo temporal de la etapa 5. Los datos de sesión de ese modo no se trasladan al abrir un proyecto. No se implementaron 6D, la campaña ampliada de 6E, autoguardado, reimportación, animación ni exportación.

## Arquitectura y decisiones provisionales

`src/store/Project.h` declara datos estándar de C++17. Project conserva las autoridades vinculadas y Catalog las ubicaciones y los recursos. Resource identifica por MeshRef, conserva archivos, huellas y correspondencias PartId y puede compartir una previsualización inmutable. Las cuatro definiciones de generador v1 identifican las formas existentes con los UUID de SampleScene. Sus dimensiones y teselación siguen implícitas en Geometry. No hay edición de parámetros ni carga de generadores externos.

Store adapta JSON y el sistema de archivos en Windows. El adaptador de glTF usa cgltf y Qt Gui para imágenes y devuelve StaticModel. Ambos se compilan dentro de en_import sin Widgets ni OpenGL. La biblioteca del viewport es una proyección de los recursos disponibles. Los triángulos, texturas y miniaturas se reconstruyen en memoria. No hay caché binaria ni persistencia de objetos GPU. El ensayo de persistencia usa QCoreApplication sin ventana, aunque para configurar estos objetivos se usa el kit gráfico del editor.

### Evaluación de JSON · P-154 abierto

| Criterio | Qt Core, elegido para el ensayo | nlohmann/json, alternativa |
|---|---|---|
| Distribución | Qt Core ya forma parte del kit y de las DLL del editor. Se mantienen las condiciones de licencia del kit Qt, con alternativas comerciales y de software libre según módulo. | [MIT](https://json.nlohmann.me/home/license/), biblioteca de cabeceras sin Qt, integrable como objetivo CMake. Habría que incorporar y mantener la versión y el aviso. |
| Lectura y errores | QJsonDocument valida la sintaxis. Antes de aceptar el objeto se recorre el texto original y se comparan las claves decodificadas por ámbito. Las validaciones lanzan excepciones. El diagnóstico de sintaxis aún es genérico. | [Callbacks de análisis](https://json.nlohmann.me/features/parsing/parser_callbacks/) o SAX para detectar duplicados antes de perderlos en el objeto. Admite excepciones de análisis. |
| Números y orden | [QJsonValue](https://doc.qt.io/qt-6/qjsonvalue.html) y salida JSON de Qt 6.12.1. v1 usa versiones enteras pequeñas y cadenas. Las transformaciones permanecen en el original. Se compara la codificación determinista del kit con los bytes leídos. | [Enteros y doble precisión](https://json.nlohmann.me/features/types/number_handling/), objetos ordenados por clave por defecto. Tampoco garantiza conservar el léxico original. |
| Extensiones | Se evita reescribir documentos no canónicos o con claves adicionales. La versión futura no se interpreta. | Requeriría igualmente una política propia de conservación y bloqueo. |

Se eligió Qt Core por el despliegue existente y el alcance reducido de los documentos. El modelo neutral sigue separado del adaptador. La comparación de alternativas fue documental, sin instalar ni medir otra biblioteca. Una variación de formato inocua puede forzar solo lectura. No se promete canonicalización entre versiones de Qt. No hay valores implícitos para reemplazar campos ausentes o nulos.

## Esquemas provisionales v1

```text
Ejemplo6C/
  project.json
  writer
  Puerto/
    catalog.json
    writer
    <uuid de recurso>/
      resource.json
      original/
        Faro.gltf
        Faro.bin
        Mosaico.png
    <otro uuid>/
      resource.json
      original/Faro.glb
```

- `project.json` contiene type project, version, id, name y links. Cada vínculo guarda id y locations. Se usa builtin para el catálogo básico, rutas relativas para internos y absolutas para externos. La localización manual reemplaza el localizador tras confirmar y verificar identidad. Más de una ubicación existente deja el vínculo en conflicto.
- `catalog.json` contiene type catalog, version, id, name y resources. Cada entrada guarda id y digest SHA-256 del documento de recurso. Solo esas entradas publican recursos. No se elige catálogo principal.
- `resource.json` contiene type static-gltf, version, id, name del archivo, catalog, profile static-1, originals y parts. originals relaciona rutas locales con SHA-256 y conserva las dependencias físicas. El perfil actual no importa dependencias como recursos independientes.
- Las correspondencias usan la clase y el ordinal de la representación de static-1 junto con un UUID propio bajo el recurso padre. material/0 es el material generado. Los nodos mantienen su orden de recorrido y padre. Se verifican perfil, pertenencia, huellas de todos los archivos, cardinalidad y unicidad. El proveedor de identidades de reconstrucción solo consume los UUID guardados. Un cambio futuro del orden del importador requerirá mantener el perfil anterior o declarar incompatibilidad. La evidencia no permite reconciliar otra versión de la fuente.
- Se inspeccionan y capturan los bytes que lee el importador. Al reabrir se comprueba la copia permanente. No se rastrea la ruta externa original después de copiarla. Las rutas de dependencia no admiten ascensos ni URI remotas. Se rechazan puntos de reanálisis en las rutas de almacenamiento. Se conservan los límites del lector. Los documentos tienen un máximo provisional de 16 MiB.

## Exclusividad y recuperación

El alcance es Windows con disco fijo local, carpetas confiables y escritores cooperantes. Un handle de [CreateFileW](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-createfilew) sobre writer admite compartir lectura y excluye otro escritor y la eliminación ordinaria mientras esté abierto. Se reserva además un evento nombrado por tipo y UUID en la sesión de Windows. Se liberan ambos handles al cerrar. No se borra un bloqueo por antigüedad. Una copia con igual UUID en otra sesión o equipo no está coordinada. No se admite escritura distribuida.

Los lectores usan el manifiesto leído y recursos publicados inmutables. Pueden seguir con el estado anterior verificado. Se comprueba la instantánea del manifiesto antes de publicar y las huellas de los recursos existentes al importar. La comprobación no elimina la carrera con programas ajenos que ignoren el protocolo entre la última lectura y la sustitución. Tampoco protege contra sustitución hostil concurrente de directorios. No usar sobre carpetas sincronizadas o de red.

La creación prepara una carpeta hermana nueva con registro creation.json, writer y manifiesto, valida y renombra sin reemplazar un destino existente. Si se interrumpe antes de publicar, puede quedar la carpeta .new- aislada. Una creación publicada con registro pendiente se bloquea para revisión. Crear y vincular son dos operaciones independientes. Si falla el vínculo, el catálogo creado se conserva. No se ejecutan transacciones que modifiquen simultáneamente proyecto y catálogo.

Para guardar o importar se escribe antes journal.json con operación, autoridad, huellas previa y prevista, carpeta afectada y suma de control. El archivo .next.old conserva lo anterior. Se prepara .next y, al importar, stage-UUID con los originales y el documento. Se reconstruye para validar, se mueve la carpeta completa y se publica el manifiesto al final. Se verifica el resultado antes de retirar el journal y la copia temporal. Las fases se infieren de las huellas, sin un contador de pasos. Al reabrir, con acceso exclusivo y evidencia suficiente, se reconoce el manifiesto anterior como reversión lógica o el nuevo como publicación completada. Ante duda se conserva la evidencia y se impide escribir. Una interrupción puede dejar temporales o carpetas huérfanas fuera del manifiesto. No se eliminan automáticamente.

Se usan [FlushFileBuffers](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-flushfilebuffers) y [MoveFileExW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-movefileexw) con escritura directa y reemplazo solo del manifiesto. Estas primitivas no garantizan por sí solas durabilidad de toda la jerarquía ante un corte eléctrico ni transacciones multiarchivo. La estrategia depende del orden de publicación y la verificación de evidencia. No requiere Git. No sustituye copias de seguridad.


## Pruebas ejecutadas

Release con CMake, Ninja, Qt 6.12.1 y MinGW GCC 15.1.0 del entorno. CTest completo en build/stage6C con acceso al escritorio. Resultado anterior a la revisión 1 de 8/8 en 16,20 s. En dos ejecuciones previas agotaron el tiempo editor y entities, luego solo entities. Se repitió sin tareas simultáneas y sin ampliar los tiempos límite. Queda por caracterizar la variabilidad gráfica.

| Suite | Segundos | Resultado |
|---|---:|---|
| scene | 0,01 | Pasó |
| manipulation | 0,02 | Pasó |
| editor | 1,54 | Pasó |
| entities | 2,56 | Pasó |
| assets | 1,03 | Pasó |
| import_model | 1,70 | Pasó |
| persistence | 7,24 | Pasó |
| project_ui | 2,09 | Pasó |

Las seis primeras suites se conservaron. Las dos nuevas usan directorios temporales. Cobertura de los casos solicitados en 6C:

- 1–7 y 25. Apertura sin viewport, cierre y conservación de identidad, vínculos internos y externos, ausencia, identificación incorrecta, localización y catálogo básico.
- 8–15. Faro.gltf, Faro.bin, Mosaico.png y Faro.glb, copias independientes y comparación de originales. Reapertura tras retirar las fuentes externas, comparación de la tabla completa del primer glTF, comprobación de nodo reconstruido y nueva importación independiente. Se validan las huellas al cargar los demás recursos. Falta una comparación individual exhaustiva de todas las tablas de cada variante como prueba independiente. Se ensayaron alteración y ausencia de originales.
- 16–20. Documentos alterados, claves duplicadas con escapes, propiedades desconocidas, segundo acceso de escritura y lectura concurrente desde instancias del mismo proceso, cambio externo antes de publicar.
- 21–24. Fallos simulados por excepciones tras preparar, tras mover la carpeta y tras publicar el manifiesto. Al reabrir se observaron respectivamente 3, 3 y 4 recursos publicados. Se comprobó el bloqueo ante evidencia ambigua. No se simuló un corte eléctrico ni la terminación forzada del escritor.
- project_ui abre el proyecto, comprueba la ventana con dos catálogos, la biblioteca y el viewport. En la ejecución adicional sobre el ejemplo extraído se verificaron seis entradas, se seleccionó y colocó el faro y se comprobó una entidad. La captura muestra el modelo con textura. La versión inicial de la prueba abría mediante switchProject y no recorre todos los diálogos nativos.

## Distribución y comprobación

- Compilación en `build/stage6C/EnlaceNocturnoEditor.exe`. Portable en `build/portable-etapa6C-rev1/EnlaceNocturnoEditor.exe` con dependencias de windeployqt, runtime del compilador y licencia de cgltf.
- [ZIP de distribución](build/EnlaceNocturnoEditor-etapa6C.zip) con [proyecto de ejemplo](build/portable-etapa6C-rev1/Ejemplo6C/project.json) y [catálogo Puerto](build/portable-etapa6C-rev1/Ejemplo6C/Puerto/catalog.json). Extraer en una carpeta local y abrir Ejemplo6C. Para ver el faro, colocarlo desde la biblioteca. La escena empieza vacía.
- SHA-256 del ZIP `C2548A0C49853A014FEF60F91F3B4ED9D6B391FBC98922B6C3D388BDB503220F`. Se cotejaron los 34 archivos extraídos con el portable antes de agregar el arnés de prueba y Qt6Test únicamente a la copia de verificación.
- En la distribución inicial se inició el editor extraído con PATH limitado a Windows y sin QT_PLUGIN_PATH. Las cinco DLL Qt observadas procedían de la carpeta extraída. La prueba gráfica adicional terminó con código 0 en esas condiciones. El arranque oculto no acredita cierre interactivo normal. No se probó en otro equipo sin Qt instalado. Se requiere controlador OpenGL adecuado.
- Capturas de la ejecución automatizada [catálogos](build/etapa6C/catalogos.png), [biblioteca](build/etapa6C/biblioteca.png) y [editor](build/etapa6C/editor.png). En la revisión 1 se verificaron visualmente los seis encabezados completos.

## Archivos y comprobaciones estáticas

Nuevos archivos de 6C en el árbol de trabajo:

- src/store/Project.h, src/store/Store.h y src/store/Store.cpp
- src/editor/Projects.cpp
- tests/StoreTest.cpp y tests/ProjectUiTest.cpp
- INFORME_ETAPA6C.md

Modificados en 6C:

- CMakeLists.txt y PROTOTIPO.md
- src/editor/Assets.cpp, MainWindow.cpp, MainWindow.h, Style.h y Viewport.h
- src/import/Gltf.cpp y Gltf.h
- src/scene/StaticModel.h

Se revisaron los límites del núcleo, la separación de responsabilidades y los documentos previos. De las trece lecturas iniciales solo cambió PROTOTIPO.md. git diff --check sobre los archivos seguidos de 6C no notificó errores de espacios. Git avisó sobre conversión futura de LF a CRLF.

Rama Interfaz_grafica, un commit por delante del remoto localmente registrado. HEAD 6996a9feedabbd87b5f3e470a13eaf557170c005. Se mantienen las 34 entradas preparadas anteriores y los cambios documentales de 6B, incluidos INFORME_ETAPA6B.md y cambios_persistencia.diff sin seguimiento. Índice SHA-256 7FB24BD69C8C96764483FD3CD24B94913AECF59AA126289D9C58878278F1AA7D sin cambios. Los cambios de 6C quedan sin preparar y los artefactos en build fuera del seguimiento. Sin commits ni push.

## Revisión pendiente

No hubo sesión manual interactiva. Conviene comprobar los selectores de carpetas, cancelaciones y avisos de descarte, preferencias y recientes, escala de pantalla, colocación continua y arrastre con varios catálogos y el portable en una máquina limpia.

6D queda pendiente de aprobación para persistir escenas, entidades, transformaciones, instancias, metadatos editoriales y referencias sin resolver, y comprobar equivalencia al reabrir. Para 6E quedan la campaña de interrupciones y corrupción, disco lleno, permisos, concurrencia entre procesos, pruebas ampliadas de compatibilidad y mediciones de rendimiento. Los esquemas y la elección de JSON permanecen provisionales.
