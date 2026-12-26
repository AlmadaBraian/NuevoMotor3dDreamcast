# Enlace Nocturno · Informe 6E

## 1. Resumen ejecutivo

Se auditó el bloque de persistencia del prototipo Windows sobre el contrato A-138. El alcance es un equipo, una sesión para el arbitraje por UUID, disco fijo local, carpetas de confianza, escritores cooperantes y guardado manual. Se comprobaron los diez grupos PE. Se mantuvieron las decisiones oficiales y los formatos provisionales de 6C y 6D. La aprobación manual de 15/15 comunicada por el usuario corresponde a 6D.

Se revisaron los seis documentos oficiales, los dos estudios sobre Blender y glTF, PROTOTIPO y los informes 3, 4, 5, 6B, 6C y 6D. No se encontró un informe independiente de 6A en el workspace. Se inspeccionaron los módulos de escena, editor, almacenamiento e importación, sus pruebas y objetivos CMake.

## 2. Inventario de escrituras y verificaciones

| Operación | Entrada, precondiciones y publicación | Ensayo |
|---|---|---|
| Crear proyecto o catálogo | Store::create exige raíz local nueva y nombre válido. Una carpeta hermana .new- recibe creation.json, writer y el manifiesto. La creación de la carpeta vacía precede al registro. Se verifica el conjunto y se renombra sin reemplazar. Se vuelve a cotejar antes de retirar el registro. | project, catalog |
| Vincular o localizar | Store::link carga el catálogo, comprueba UUID y vínculo previo y publica solo el manifiesto del proyecto. Se vuelve a leer la instantánea del catálogo antes y después de sustituir el manifiesto. | link, locate |
| Importar | Store::publish valida acceso de catálogo y originales, prepara copias, recurso y correspondencias, reconstruye el modelo y mueve la carpeta completa antes de publicar catalog.json. Se comprueban los recursos anteriores y el nuevo. | import |
| Guardar proyecto | Store::save transmite el nombre y mantiene vínculos y escenas. Si los bytes son iguales se comprueba la precondición y se omite la escritura. | manifest |
| Crear, guardar, renombrar o duplicar una escena | Store::changeScenes valida el candidato neutral, pertenencia, relaciones e identidades del conjunto. Escribe una revisión independiente y publica el manifiesto al final. | create, save, rename, duplicate |
| Eliminar | Se comprueban acceso, esquema conocido y existencia. La ventana requiere confirmación. Retirada lógica del índice sin borrar recursos ni eliminar físicamente las versiones antiguas. | delete, scene_ui |
| Guardar todo | Solo la escena tiene edición diferida. Se usa saveActive y la misma publicación de escena y manifiesto. Nombre, vínculos y catálogo se confirman al ejecutarse. No hay una transacción general entre autoridades. | scene_ui, project_ui |
| Recuperación | loadAuthority valida manifiesto y acceso. Se validan las escenas o recursos antes de decidir sobre el journal. Se verifica la evidencia, se deja el estado publicado válido y se retira el journal solo con exclusividad. | recover, evidence |

La inspección no encontró otra ruta de escritura de documentos autoritativos en la interfaz. QSettings guarda preferencias locales. Los informes, las capturas, los generadores y las alteraciones intencionales de fixtures son externos a las operaciones del editor. Crear un catálogo y vincularlo siguen siendo dos operaciones. Un fallo de vinculación puede dejar un catálogo independiente intacto.

El camino común Store::commit coteja el acceso y la instantánea. El plan persistente contiene versión, operación, autoridad, huellas anterior y prevista, carpeta y suma de control. La fase se infiere por los archivos existentes. Se preparan .next.old, .next y, si corresponde, stage-UUID. Se valida el conjunto, se publica la carpeta nueva, se sustituye el manifiesto, se verifica el resultado y se retiran el journal y la copia temporal. Las comprobaciones de referencia se complementan con la validación global de escenas. El plan no registra una etiqueta semántica para distinguir, por ejemplo, un cambio de nombre de otra edición de escena.

## 3. Matriz de interrupciones

[Resultados por operación y barrera](resultados6E/process.csv). El padre crea una raíz temporal por caso. El hijo abre su propia autoridad y avisa por salida estándar al llegar al punto elegido. El padre observa el conjunto desde otro lector cuando ya existía una autoridad, termina únicamente el hijo controlado con QProcess::kill, espera su salida anormal y reabre dos veces las autoridades existentes. Las terminaciones son reales. Los puntos de observación son fronteras explícitas en el código.

| Fase solicitada | Barrera | Qué se interrumpe |
|---|---|---|
| 1 | before | Antes de crear el registro |
| 2 | registered | Registro escrito |
| 3 | preparing | Entre archivos de preparación |
| 4 | prepared | Archivos y contenido preparado |
| 5 | validating | Entrada en la validación |
| 6 | publish | Antes de la publicación del manifiesto o raíz |
| 7 | moving, replacing | Inmediatamente antes del movimiento de la carpeta cuando existe y de la sustitución final |
| 8 | published | Inmediatamente después del cambio de nombre definitivo |
| 9 | verifying | Entrada en la verificación posterior |
| 10 | finalizing | Antes de finalizar el conjunto verificado |
| 11 | cleanup | Antes de retirar creation.json o entre la retirada del journal y la copia temporal |

La carpeta del recurso o de la revisión se publica con un solo movimiento. Los originales individuales se preparan dentro de ella. No se interceptó el interior de una llamada al kernel. Se probaron 11 barreras para cada una de seis operaciones sin movimiento separado y 12 para cada una de cinco con carpeta. En los 126 casos se observaron 82 estados anteriores (incluida ausencia del destino nuevo), 36 nuevos y 8 creaciones ya publicadas pero bloqueadas por registro pendiente. No se declaró editable una creación interrumpida con evidencia pendiente. Los lectores de las autoridades existentes comprobaron la versión lógica esperada en cada frontera.

## 4. Recuperación y fallos del sistema de archivos

Se interrumpió un guardado de escena a ambos lados de la sustitución y luego se terminaron consecutivamente tres procesos de recuperación por lado en recover-read, recover-verify y recover-final. El journal permaneció idéntico entre interrupciones. La siguiente apertura exclusiva recuperó la versión esperada en ambos casos. Se verifican identidad de autoridad, UUID de operación, versión, forma del registro, suma, huellas, manifiesto vigente y copia anterior cuando existe. El resultado de recuperación se comunica en el diagnóstico de la autoridad con UUID de operación cuando se resuelve. El estado durable final es el manifiesto verificado y la retirada del registro. No hay bitácora histórica de resultados.

| Caso | Método | Resultado |
|---|---|---|
| Espacio insuficiente | Escritura parcial de prueba y excepción no_space_on_device | Se conserva el estado anterior. No se llenó el disco. |
| Permisos de escritura | Excepción permission_denied después de registrar | Conjunto anterior y acceso recuperable. No se modificaron ACL. |
| Sustitución y lectura denegadas | Hijo Win32 mantiene un handle sin compartir eliminación o sin compartir lectura | Sustitución rechazada, lectura fallida o catálogo indisponible según el archivo. Tras liberar, se lee el original. |
| Directorio inaccesible | Error de acceso inyectado y bloqueo real del manifiesto contenido | Se cubre la imposibilidad de acceder al contenido. Falta una denegación ACL real de directorio. |
| .next ausente o dañado | Borrado o truncamiento en la copia temporal | Validación fallida. Se reconoce la versión anterior íntegra. |
| .next.old alterado o journal truncado | Cambio real de bytes | Se conserva evidencia y se bloquea la escritura. |
| Fallo al recuperar | Excepción antes de retirar el registro | Primer intento bloqueado y segundo correcto si la evidencia sigue válida. |
| Interferencia en recuperación | Cambio externo del journal durante el intento | Bloqueo persistente sin retirar los bytes ajenos. |
| Cambio de manifiesto, revisión o recurso | Alteraciones en pruebas desechables antes o durante la operación | Se rechaza una publicación insegura. Una sustitución ya efectuada puede requerir reapertura y verificación. |

Si el documento autoritativo no admite interpretación segura, abrir puede fallar antes de la recuperación. Si se puede leer pero la decisión resulta ambigua, se conserva el registro. Nunca se elige por fecha o por el nombre de la carpeta.

## 5. Concurrencia

Se mantuvieron vivos un escritor y dos lectores independientes mientras se intentaron segundas escrituras de proyecto y de catálogo. Se comprobó la ruta literal, su variante en mayúsculas y una ruta con C/.., dos proyectos con catálogo compartido y una copia del catálogo en otra ubicación con el mismo UUID. Los otros proyectos pudieron guardar su propio manifiesto. El catálogo compartido y su copia no admitieron un segundo escritor. Al terminar al propietario se recuperó la escritura y se publicó un recurso mientras seguían vivos ambos lectores. Los lectores conservan su instantánea. No se implementó refresco automático.

El handle de writer aporta exclusividad física y el evento Local por tipo y UUID arbitra copias dentro de la sesión. La ejecución aislada devolvió 1314 al intentar crear el enlace simbólico. En el entorno de CTest con acceso al escritorio se pudo crear el enlace temporal y se verificó el rechazo al abrirlo. El CSV adjunto corresponde a CTest. Quedan sin verificar otras variantes de enlaces y combinaciones de alias. No se extrapolan garantías a otras sesiones, redes, nube o equipos.

## 6. Compatibilidad

Se abrieron documentos de 6C sin índice de escenas y se cotejaron sus bytes sin escritura. Solo existe una versión 1 soportada. Las versiones 0 y 2 sintéticas se rechazaron. No se probaron migraciones. Se alteraron los documentos de prueba para comprobar tipo, versión y sintaxis, claves equivalentes mediante escapes, UUID, valores ausentes o nulos, duplicados entre escenas, referencias inválidas, padres posteriores, inexistentes y cíclicos y escalas cero, negativas, extremadamente pequeñas y grandes. Para aislar la semántica se recalcularon las huellas de las escenas adulteradas exclusivamente en las carpetas temporales.

Una propiedad desconocida dentro de local, una propiedad adicional de entidad y un componente adicional con huella válida dejaron el proyecto en modo de lectura. La copia y la eliminación se rechazaron y los documentos quedaron intactos. Esta política conservadora puede bloquear diferencias inocuas de formato. No se garantiza interpretar componentes futuros ni reescribir extensiones arbitrarias sin pérdidas.

## 7. Identidades y referencias

Se importaron Faro.gltf, Faro.glb y de nuevo Faro.gltf. Se compararon todas las entradas de nodos, mallas, materiales, material generado de índice cero e imágenes con su identidad compuesta, tanto contra las previsualizaciones reabiertas como contra una reconstrucción explícita. Se verificaron proyecto, catálogo, escenas, entidades, instancias, recursos, huellas y dependencias después de la duplicación interrumpida una vez publicado el manifiesto, de la recuperación y de aperturas posteriores. La nueva importación de la misma fuente obtuvo identidades distintas. Estas conclusiones aplican a static-1 y a los modelos ensayados.

Los ensayos desplazaron el catálogo, retiraron su manifiesto, bloquearon su lectura, sustituyeron su identidad, retiraron una entrada de recurso y su documento en ensayos separados, alteraron una imagen, retiraron glTF, BIN y PNG por separado, quitaron una correspondencia de nodo e introdujeron un perfil incompatible. Se verificaron entidades y referencias persistentes al guardar sin disponibilidad y al restaurar los bytes originales. La indisponibilidad de una carpeta eliminada se representa mediante la retirada del catálogo de la ruta vinculada o de su manifiesto. No hubo reconciliación de fuentes modificadas.

## 8 y 9. Defectos y correcciones

| Gravedad | Comportamiento observado y causa | Corrección y regresión |
|---|---|---|
| Alta | Un journal reemplazado después de publicar podía eliminarse al finalizar sin cotejo adicional. | Store.cpp verifica registro y manifiesto antes de retirar evidencia. integrity/journal falló antes y pasó después. evidence/interference cubre el cambio durante la propia recuperación. |
| Alta | Una copia .next.old cambiada por otra escritura también se eliminaba sin cotejarla. | Se compara con la instantánea antes de sustituir y finalizar, con nueva comprobación al limpiar. En recuperación se valida su huella si existe. integrity/old y evidence/old conservan evidencia. |
| Alta | Un cambio del catálogo tras preparar un vínculo no impedía publicar la referencia. | Store.cpp y Store.h conservan la instantánea de la autoridad enlazada hasta la verificación final. integrity/link reproduce el cambio y exige que el proyecto anterior siga intacto si ocurrió antes de publicar. |
| Media | Tras un fallo, el archivo quedaba bloqueado y el modelo neutral mantenía writable activo. | Store.cpp propaga el bloqueo solo a la autoridad afectada. integrity/permission-state y evidence comprueban proyecto y catálogo por separado. |
| Media | La ausencia de parent podía leerse como null y mostrar una raíz no declarada. El acceso mutable al objeto JSON creaba el valor. | SceneCodec.cpp exige presencia antes de interpretar null. evidence reproduce el caso y exige rechazo. |

Los casos anteriores se reprodujeron antes de corregirlos. Los puntos de inyección de creación y recuperación amplían el ensayo de 6C. El punto de verificación del modelo preparado se sitúa después de la última barrera previa a sustitución. Se ensayó un original modificado allí y se exigió que el índice del catálogo quedara intacto. La campaña no convierte comprobaciones sucesivas en un bloqueo de todo el sistema de archivos.

## 10. Mediciones de rendimiento

Se utilizó Windows 10 Pro 22H2, compilación 19045, NTFS local, AMD Ryzen 5 1600X de seis núcleos, doce procesadores lógicos y 16.332 MiB de memoria física visible. Qt 6.12.1, GCC MinGW 15.1.0, Ninja y CMake en Release. QElapsedTimer mide tiempo transcurrido. La memoria es el conjunto de trabajo del proceso muestreado mediante GetProcessMemoryInfo. No equivale al máximo instantáneo ni a memoria de GPU.

[Datos crudos del almacén](resultados6E/bench.csv) y [medición de la interfaz](resultados6E/interface.csv). Los tiempos son milisegundos. Se informa la mediana de tres repeticiones salvo las generaciones, el primer guardado y la serie acumulada. Para dos repeticiones se conservan ambas cifras. La primera lectura se distingue de las posteriores en el CSV. Los archivos se acababan de crear y no se purgó la caché del sistema. No hay un arranque físicamente frío controlado. Las mediciones son orientativas. Durante parte de la serie larga hubo otras pruebas y compilaciones concurrentes.

### Índice JSON de catálogo

| Entradas | Bytes | Generar y codificar | Escribir y vaciar | Decodificar y comparar | Abrir y validar índice | Buscar última entrada | Mayor muestra KiB |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 16.945 | 0,72 | 62,89 | 0,69 | 3,91 | 0,075 | 43.736 |
| 1.000 | 168.145 | 7,84 | 50,79 | 5,54 | 12,21 | 0,67 | 45.320 |
| 10.000 | 1.680.145 | 60,59 | 47,59 | 53,72 | 98,63 | 7,85 | 56.952 |
| 50.000 | 8.400.145 | 316,06 | 132,35 | 263,01 | 507,97 | 41,35 | 106.084 |

El generador crea entradas con UUID y huella sintéticos, usa el lector de autoridad del producto y mide una búsqueda lineal en JSON promediando diez recorridos por repetición. Solo mide el índice. La escritura crea un archivo de prueba nuevo y fuerza el vaciado. No es el coste de guardar 50.000 modelos ni de una importación transaccional. La primera lectura de 50.000 entradas tardó 57,41 ms, las dos posteriores 4,45 y 4,56 ms. Hay más tiempo en análisis, controles y recodificación que en lectura caliente del manifiesto.

### Escenas neutrales

| Entidades | Bytes | Generar entidades | Crear y publicar | Guardados siguientes | Abrir | Revalidar revisiones | Buscar todas por UUID | Resolver todas sin catálogo |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 154.198 | 0,16 | 318,88 | 301,55 / 319,30 | 18,64 | 16,29 | 0,023 | 0,053 |
| 1.000 | 1.540.288 | 1,07 | 1.549,28 | 495,40 / 497,94 | 126,61 | 123,38 | 0,193 | 0,258 |
| 10.000 | 15.401.188 | 10,38 | 2.445,29 | 2.545,76 / 2.545,59 | 1.210,85 | 1.216,38 | 2,122 | 2,803 |

Cadenas de cinco niveles con referencia compartida, instancias de UUID independiente y catálogo ausente. Se compararon todas las identidades de instancia. La muestra de memoria al abrir 10.000 alcanzó 58.520 KiB. Abrir y revalidar son ensayos separados sobre datos semejantes, no tiempos sumables. Los 15.401.188 bytes representan el 91,8 % del límite de 16 MiB. Unas pocas propiedades adicionales o nombres más largos pueden agotar el margen. Si lo supera, el formato actual rechaza la operación antes de publicar.

### Modelos reales y recuperación

El generador de la primera serie publicó veinte importaciones nuevas de Faro.glb por el camino normal. Cada publicación sin contar la inspección inicial tardó entre 304,45 y 581,40 ms. Las aperturas posteriores del catálogo completo tardaron 406,64 y 496,85 ms. La reconstrucción explícita de todos los modelos tardó 313,75 ms de mediana. Diez mil consultas resueltas contra el último recurso cargado tardaron 3,08 ms. La apertura con recuperación de manifiesto y carga de los veinte modelos tardó 455,70 ms. La recuperación del manifiesto simple con reapertura incluida tardó 18,48 ms de mediana. Estas medidas no aíslan el coste interno del journal.

[Medición con archivos GLB completos](resultados6E/modelos.csv). En una raíz temporal se publicó un Faro.glb de 4.228 bytes con el importador y se generaron copias físicas de prueba con manifiestos, huellas y UUID de recurso y partes independientes. Se reutilizó el mismo contenido gráfico. Las copias sintéticas permiten medir la lectura de numerosos archivos. No representan 1.000 importaciones sucesivas por el journal.

| Recursos | Generación adicional de fixture | Apertura y reconstrucción | Registro de geometría y miniaturas | Mayor muestra KiB |
|---:|---:|---:|---:|---:|
| 100 | 12.164,00 | 3.090,38 / 2.323,03 / 2.228,00 | 57,80 / 57,57 / 60,66 | 78.708 |
| 1.000 | 7.512,04 | 22.532,90 / 22.529,20 | 661,81 / 610,40 | 206.780 |

La segunda ampliación agregó 900 modelos. La variación de tiempos de preparación impide inferir un coste unitario estable. Se abrieron todas las definiciones, se exigió imagen decodificada y una miniatura por recurso. El ensayo usó Qt offscreen tras fallar la revisión automática de acceso adicional al escritorio por cuota. Mide la ruta de CPU del registro y QPainter, sin dibujar una escena de mil modelos. La serie de interfaz con ventana sí se ejecutó con escritorio. Para 10.000 y 50.000 entradas se limitó el ensayo a metadatos. La apertura completa de 1.000 ya costaba más de 22 s y el conjunto de trabajo llegó a unos 202 MiB. No hay medidas de apertura integral en las escalas superiores.

Los controles preventivos del banco neutral son 600 s, 768 MiB de conjunto de trabajo y más de 4 GiB de espacio disponible. La interfaz comprueba 180 s y 768 MiB entre repeticiones. El modo de modelos comprueba 300 s, 768 MiB y espacio libre. Son verificaciones entre operaciones, no cuotas duras del sistema. El banco neutral se ejecutó durante la campaña antes de los últimos ajustes de diagnóstico, comprobación de parent y barrera de importación. El binario se volvió a enlazar al final. CTest corresponde al código corregido. La serie larga no se repitió sobre ese último enlace.

### Interfaz del editor

| Cubos | Apertura síncrona | Primer evento desde el inicio | Dibujo y lectura del framebuffer | Mostrar biblioteca básica | Mayor muestra KiB |
|---:|---:|---:|---:|---:|---:|
| 100 | 109,64 | 157,28 | 3,30 | 113,78 | 179.348 |
| 1.000 | 300,37 | 334,78 | 13,68 | 128,36 | 187.900 |
| 10.000 | 1.632,75 | 1.686,56 | 19,16 | 152,43 | 382.060 |

Ventana solicitada de 1.280 × 760, tres ventanas nuevas en el mismo proceso por escala, cuatro primitivas en la biblioteca, jerarquías de cinco niveles. Un temporizador de cero milisegundos antes del cambio de proyecto mide la espera hasta procesar el evento. Incluye apertura. La primera muestra a 10.000 fue 1.838,78 ms. grabFramebuffer incluye sincronización y transferencia de imagen. No mide FPS sostenidos ni tiempo exclusivo de GPU. Los documentos de cubos difieren de los de instancias importadas. No se deben restar ambas series para atribuir tiempos a Qt o al renderizado.

## 11. Almacenamiento

| Guardados acumulados | Carpetas de revisión | Bytes de scene.json | Tiempo acumulado de guardado |
|---:|---:|---:|---:|
| 10 | 10 | 10.491 | 2,857 s |
| 100 | 100 | 104.992 | 30,058 s |
| 1.000 | 1.000 | 1.050.893 | 477,894 s |

Una única escena descartable con un cubo, cambiando X en cada guardado. Los tres cortes pertenecen a una única serie. Se enumeraron los documentos y se sumaron sus tamaños. GetCompressedFileSizeW coincidió con los bytes lógicos en esta prueba. No incluye el coste completo de directorios, asignación por clústeres, MFT ni el manifiesto común. El crecimiento observado es prácticamente lineal en el número de versiones. El mayor tiempo medio de los últimos guardados coincidió con carga concurrente y no basta para inferir degradación por antigüedad.

## 12. Revisiones anteriores

Cada cambio de escena publicado deja una nueva carpeta UUID con scene.json completo. El manifiesto conserva solo la referencia vigente. La carpeta anterior sigue siendo necesaria para un lector de la versión previa, y el manifiesto previo y el candidato pueden referir conjuntos distintos mientras hay un journal. Una reversión lógica puede dejar .next, .next.old, stage-UUID o una carpeta movida pero no publicada. También pueden quedar creaciones .new-. No se elimina ninguna por edad.

Una copia temporal exactamente coincidente con la instantánea, identificada por la operación propia y después de verificar la publicación, es candidata a limpieza normal. Fuera de ese caso, la ausencia de una revisión en el manifiesto actual no prueba que sea descartable. Habría que excluir lectores, planes pendientes, revisiones activas y evidencia necesaria para revisión humana. No se ejecutó recolección histórica.

| Alternativa | Ventaja | Coste o condición |
|---|---|---|
| Todas | Sencilla, mantiene lecturas previas | Crecimiento sin cota. No da por sí sola un historial navegable. |
| Cantidad configurable | Presupuesto predecible por número de revisiones | El tamaño de cada escena varía. Debe respetar lectores y operaciones pendientes. |
| Período configurable | Ventana temporal comprensible | Ráfagas de guardado, cambios del reloj y antigüedad insuficiente como prueba. |
| Solo recuperación | Menor volumen duradero | Requiere identificar el conjunto vivo y renuncia a versiones históricas. |
| Recuperación y respaldos separados | Distingue coherencia de publicación y restauración histórica | Requiere políticas independientes, verificación de copias y pruebas de restauración. |

Se recomienda evaluar cómo separar recuperación y respaldo, medir primero el conjunto vivo y simular una limpieza sin borrar. Decidir después si conviene cantidad o período configurable. No se adoptó una política de retención.

## 13. Evaluación y prioridades

1. **Prioridad alta.** Medir una apertura inicial que valide metadatos sin reconstruir toda la geometría. Con 1.000 entradas el índice aislado tarda unos 12 ms y los GLB completos más de 22 s. Separar primero lectura, decodificación de imágenes e importación con perfiles adicionales. Evaluar carga diferida, caché regenerable versionada y trabajo cancelable en segundo plano manteniendo las identidades y el bloqueo de publicaciones inconsistentes.
2. **Prioridad alta.** Evaluar la validación incremental con evidencias verificables y una comprobación completa de respaldo. El coste de revalidar una escena de 10.000 entidades se aproxima al de abrirla. Un cambio externo debe seguir invalidando la evidencia. La mera fecha de modificación es insuficiente.
3. **Prioridad media.** Comparar un índice regenerable por UUID frente a los recorridos lineales para consultas repetidas en catálogos grandes. La búsqueda de una última entrada de 50.000 costó 41 ms en JSON. Las búsquedas en la escena ya indexada fueron mucho más rápidas. No se midió una base de datos ni se justifica sustituir JSON con estos datos.
4. **Prioridad media.** Separar la construcción de jerarquía y la carga de escena del trabajo que debe ocurrir en el hilo gráfico. Antes de optimizar el renderizado, medir cuadros sostenidos y GPU. Las miniaturas de mil modelos consumieron menos de un segundo frente a más de veinte de apertura.
5. **Seguimiento.** Examinar tiempos de vaciado, número de archivos por recurso, compactación de JSON y coste de revisiones con discos y cargas diversos. El volumen lógico y el límite por documento justifican esa investigación. No se alteraron el esquema físico ni las garantías de journal por rendimiento.

## 14. Garantías demostradas en las muestras y trazabilidad

| Requisito | Ensayos | Evidencia y alcance |
|---|---|---|
| PE-01, PE-02 | project_ui, scene_store, persistence | Apertura de proyectos, catálogos y documentos independientes. |
| PE-03 | import_model, evidence, persistence | Copias de fuentes y dependencias, detección de alteraciones, reconstrucción de modelos estáticos. |
| PE-04 | process_integrity, persistence, scene_store | Rutas, vínculos, localización, ausencia y conflicto de UUID. Traslados administrados fuera del alcance. |
| PE-05 | assets, project_ui, persistence | Primitivas integradas y biblioteca básica de solo lectura. |
| PE-06 y A-51 | scene_store, evidence | Identidades compuestas, definiciones compartidas, instancias y remapeo al duplicar. |
| PE-07 | scene_ui, entities, editor | Metadatos, preferencias, selección, deshacer y estado pendiente. |
| PE-08 | scene_store, persistence, evidence | Versiones, extensiones, claves repetidas, padres y números, preservación conservadora. |
| PE-09 | process_integrity, integrity | Exclusión local, lectores, catálogo compartido, conflictos y liberación tras terminar el propietario. |
| PE-10 y A-93 a A-96 | process_integrity, evidence, integrity, scene_ui | Plan previo, preparación, publicación, verificación y recuperación en las fronteras instrumentadas. |

## 15. Garantías no demostradas

No se cortó la alimentación física. No se modificaron cuotas reales de disco ni ACL del equipo. La supervivencia al terminar un proceso no demuestra persistencia del dispositivo ante pérdida de energía. No se controlaron cachés de hardware, arranques en frío ni ejecución en otra computadora sin Qt. No se probaron colaboración distribuida, caídas de red ni sincronización en nube. No hubo una nueva sesión manual interactiva de 6E.

## 16. Limitaciones y riesgos pendientes

- **Alto para gran escala.** La carga síncrona y el límite de 16 MiB restringen proyectos grandes. El resultado de 50.000 entradas corresponde al índice y no garantiza una biblioteca completa de ese tamaño.
- **Alto fuera del entorno admitido.** Un tercero que ignore el protocolo puede cambiar bytes entre comprobación y sustitución. No hay comparación y reemplazo atómicos multiarchivo. Las huellas detectan cambios y no autentican a un escritor hostil.
- **Medio.** Revisiones y carpetas aisladas pueden acumularse. Tras una creación interrumpida publicada se requiere revisión humana. La evidencia dañada puede bloquear la apertura o la edición.
- **Medio.** La cobertura usa escenas de profundidad acotada, dos modelos Faro y copias de la misma geometría. No representa todas las jerarquías profundas, mezclas de texturas ni perfiles de glTF.
- **Observación.** No se identificó un defecto crítico pendiente reproducido que exija cambiar el contrato aprobado. Los riesgos anteriores delimitan el uso del prototipo.

## 17. Pendientes técnicos

P-154 permanece abierto para biblioteca, precisión y representación. P-155 y P-156 requieren políticas de origen y evidencia de regeneración más allá de static-1. P-157 sigue pendiente para traslados. P-158 permanece abierto para compatibilidad de generadores. P-159 y P-160 requieren consolidar concurrencia, durabilidad, respaldos y continuidad. También continúan abiertos los pendientes anteriores sobre compatibilidad y autoridad, entre ellos P-05, P-16, P-19, P-24, P-28, P-29, P-37, P-42 y P-61 a P-69. No se modificó su estado oficial.

## 18. Regresión completa

[Registro de CTest](resultados6E/ctest.txt). Release, 13/13 aprobadas, 192,62 s reales. Los diez ensayos anteriores se conservaron.

| Suite | s | Resultado |
|---|---:|---|
| scene | 0,02 | Pasó |
| manipulation | 0,04 | Pasó |
| editor | 1,50 | Pasó |
| entities | 6,53 | Pasó |
| assets | 1,11 | Pasó |
| project_ui | 5,06 | Pasó |
| scene_ui | 7,43 | Pasó |
| scene_store | 8,04 | Pasó |
| process_integrity | 131,52 | Pasó |
| evidence | 15,80 | Pasó |
| integrity | 3,23 | Pasó |
| persistence | 10,40 | Pasó |
| import_model | 1,90 | Pasó |

Se ejercitaron viewport, selección, manipuladores, jerarquía, inspector, biblioteca, glTF y GLB, administradores, preferencias, deshacer y rehacer. Los controles de interfaz verificaron Guardar, Descartar y Cancelar, la continuidad tras fallo y que guardar no abre administradores. [Resultados de evidencia y regresiones](resultados6E/evidence.csv). Los dos bancos de medición son ejecutables independientes de CTest.

## 19. Archivos de la intervención

- Respecto del árbol recibido al iniciar 6E, se actualizaron CMakeLists.txt, PROTOTIPO.md, src/store/Store.h, src/store/Store.cpp, src/store/SceneCodec.h y src/store/SceneCodec.cpp.
- Se crearon tests/IntegrityTest.cpp, tests/ProcessTest.cpp, tests/EvidenceTest.cpp, tests/PersistenceBench.cpp, tests/UiBench.cpp, INFORME_ETAPA6E.md y los seis archivos de resultados6E enlazados en este informe.
- Los archivos de 6D que ya estaban sin seguimiento siguen en ese estado. En particular, SceneCodec.h y SceneCodec.cpp existían localmente y se ampliaron. No se modificaron decisiones oficiales, prototipos históricos, distribuciones anteriores ni el kit.

## 20. Distribución y reproducción

[Guía y comandos](PROTOTIPO.md), [portable](build/portable-etapa6E/EnlaceNocturnoEditor.exe), [ZIP](build/EnlaceNocturnoEditor-etapa6E.zip) y [ejemplo limpio](build/portable-etapa6E/Ejemplo6E/project.json). Compilación en build/stage6E. ZIP SHA-256 `04908EFA9789BE8A96C3F774E4FBFE2AA4D18A12633239025FAFECB1A84F80F5`.

Coincidieron los 37 archivos del ZIP extraído y del portable antes de copiar el arnés y Qt6Test solo a la carpeta de verificación. Con PATH limitado a Windows y sin QT_PLUGIN_PATH el ejecutable cargó las cinco DLL de Qt observadas desde la distribución. El lanzamiento individual fue oculto. El arnés gráfico abrió las tres escenas del ejemplo extraído dos veces en procesos sucesivos y ambos devolvieron 0. Las capturas se encuentran en build/etapa6E. Se conserva pendiente la prueba en un equipo limpio.

## 21. Git y evaluación para aprobación

Rama Interfaz_grafica, HEAD e53cf1dce6cd04ced8bd68736e637a3881d8f919. El trabajo previo de 6D ya estaba presente al iniciar. No había entradas preparadas. Sin cambios del índice, con SHA-256 DC711E657BDB9A4E2A94A5A376B4BE5CB33ADA93E60549662BFAF4207C4E5F5A. El trabajo de 6E queda local sin preparar. Sin commits ni push. git diff --check sin errores.

**Recomiendo aprobar el bloque para el alcance del prototipo local y proyectos de escala moderada.** La conservación de identidades, la repetición de recuperaciones, el rechazo de estados ambiguos y la regresión gráfica respaldan esa recomendación. La certificación de durabilidad física y el uso masivo requieren evidencia adicional. La retención, las optimizaciones y cualquier etapa posterior quedan sujetas a revisión y autorización.
