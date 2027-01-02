# Enlace Nocturno · Informe de etapa 7C

**Entrega Release para revisión. La aceptación definitiva corresponde al autor después de verificar el prototipo.** 7D sigue sin iniciar.

El editor permite definir apoyos planos independientes o asociados, superpuestos y con regiones internas. Se pueden crear desde el visor o el inspector, editar por vértices, previsualizar, confirmar y recuperar con el historial. Las escenas nuevas usan v2. La actualización de cada v1 requiere consentimiento cuando se incorporan datos espaciales.

- [Guía manual](PROTOTIPO.md#verificación-manual-de-7c) · [ZIP portable con ejemplo](build/EnlaceNocturnoEditor-etapa7C.zip) · [Ejecutable con dependencias contiguas](build/portable-etapa7C/EnlaceNocturnoEditor.exe)
- [Proyecto Puente y calle](build/portable-etapa7C/Ejemplo7C/project.json) · [Cambios aislados](cambios_etapa7C.diff) · [Huellas SHA-256](resultados7C/SHA256.txt)
- [Resultados de CTest](resultados7C/ctest.txt) · [Registro detallado](resultados7C/LastTest.log) · [Recuperación y mediciones](resultados7C/recuperacion.txt) · [Lector 6E](resultados7C/lector6E.txt)

## Base de trabajo y alcance

Rama `Interfaz_grafica`, HEAD `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. Índice inicialmente limpio. Ya había cambios locales en los seis documentos oficiales y archivos sin seguimiento de auditoría, Combate_7B en HTML y Markdown, informes 7B y cierre, plan 7C y ambos diffs de 7B. Se preservaron. El parche compara contra la copia de trabajo inicial de 7C, incluidos sus cambios documentales previos. Contiene documentación oficial, guía, compilación, fuentes y pruebas. Este informe, las evidencias y los binarios se entregan por separado. Sin commit ni push.

La revisión abarcó README, los cinco documentos de docs, informes 6C, 6D, 6E, investigación 7A, informe y cierre 7B, su diff, [plan](PLAN_ETAPA7C.md) y código de escena, edición, importación, historial y persistencia. Se mantuvieron A-138 a A-142 y las 40 decisiones de A-139. No se identificó una contradicción sustancial que exigiera redefinirlos. Los [seis acuerdos de 7C](docs/PROJECT_FORMAT.md#decisiones-de-autoría-7c) mantienen sus identificadores.

## Trazabilidad

| Acuerdo | Contratos | Realización | Comprobación Release y alcance |
|---|---|---|---|
| 7C-01 | A-139, A-141 | 7C.1 y 7C.4. Anillos XYZ, planos inclinados, huecos y exclusiones | spatial valida concavidad, superposición con cotas negativas, cruces y regiones. space_store reabre la rampa y las capas |
| 7C-02 | A-139 a A-141 | 7C.4. Cara comprobada o caja explícita, procedencia, marca de edición, confirmación y desactivación | surface_ui prueba cubo, plano, caja, rechazo de esfera como cara, cancelación, regeneración e historial. Revisar manualmente las advertencias y desactivación |
| 7C-03 | A-140 | 7C.1 a 7C.3. UUID por clase y contexto de proyecto, escena y propietario | spatial resuelve tipos y rechaza contexto incorrecto. space_store duplica, reabre y rechaza colisión entre escenas. Volúmenes diferidos |
| 7C-04 | A-140, A-141 | 7C.2. Análisis de rama, regiones y niveles. Elección conjunta y publicación por historial | surface_ui duplica, elimina con desvinculación y deshace. spatial verifica reasociación. Revisar las demás opciones del diálogo |
| 7C-05 | A-138, A-142 | 7C.3. Escenas mixtas, respaldo y autorización por escena | scene_store, space_store, process_integrity, evidence e integrity. Se ensayó el lector 6E sobre copia v2 |
| 7C-06 | A-141 | 7C.1 y 7C.2. Comprobaciones diferenciadas y rechazo sin reparar | spatial prueba ambos lados de los umbrales, escalas no positivas y conversión de marcos. surface_ui prueba el desplazamiento de instancia |

## Archivos de implementación

- `CMakeLists.txt`, `src/scene/Scene.h`, `Spatial.h` y `Spatial.cpp` incorporan el modelo independiente de Qt y OpenGL, validación y evaluación.
- En `src/editor/` cambian `Entities.cpp`, `Hierarchy.cpp`, `MainWindow.h/.cpp`, `Scenes.cpp`, `Viewport.h/.cpp` y se agrega `Surfaces.cpp`. Los comandos guardan instantáneas de escena y selección. Se mantienen los mecanismos existentes de historial de sesión.
- En `src/store/` cambian `Project.h`, `Store.h` y `SceneCodec.cpp`. El almacén conserva staging, journal, comprobaciones de integridad, exclusividad y publicación de A-138.
- En `tests/` se agregan `SpatialTest.cpp`, `SpaceStoreTest.cpp`, `SurfaceUiTest.cpp` y se adapta `SceneStoreTest.cpp`. Se actualizan `README.md`, `PROTOTIPO.md` y los documentos ARCHITECTURE, PROJECT_FORMAT, SCENE_MODEL, TECHNICAL_DECISIONS y ROADMAP.

## Resultados y recuperación

En Windows x64 con Qt 6.12.1, MinGW 15.1 y Ninja, **16 de 16 suites Release pasaron en 212,23 s**. Incluyen las trece de 6E y spatial, space_store y surface_ui. Se ejercitaron manipulación, jerarquías, editor, catálogo, importación glTF, persistencia y procesos. En la primera corrida scene_store esperaba que asignar versión 2 a la escena nueva produjera un documento inválido. Se conservó esa prueba sobre un original v1 sin bloque espacial y se agregó una versión 3 desconocida. Se recompiló y repitió el conjunto completo.

El ensayo de actualización preparó una escena v1 con padre, hijo, transformación y marcas de visibilidad y bloqueo junto a una v2. Se rechazó el cambio de versión sin autorización. Un proceso hijo interrumpió cada conversión autorizada y dos aperturas sucesivas comprobaron versión, relaciones, atributos, respaldo idéntico al manifiesto inicial y archivo vecino sin cambios.

| Interrupción | Primera y segunda apertura |
|---|---|
| prepared | v1, sin apoyo nuevo |
| replacing | v1, sin apoyo nuevo |
| published | v2, un apoyo nuevo |
| verifying | v2, un apoyo nuevo |

La prueba de otro proceso creó el ejemplo y un segundo proceso comprobó v2 con cuatro apoyos. Un programa de comprobación enlazado con las bibliotecas originales de stage6E y sus cabeceras previas llamó a MainWindow::switchProject sobre otra copia. Rechazó la escena incompatible, mantuvo la escena original y los hashes de los archivos coincidieron. No se automatizó el menú del ejecutable 6E distribuido.

El respaldo de actualización copia el manifiesto anterior, que remite a revisiones inmutables. Para conservarlo se necesita la carpeta completa. No se purgan versiones. Los ensayos de interrupción de proceso y escritura externa no acreditan resistencia a cortes de energía.

## Mediciones reproducibles

Ejecutar `build/stage7C/space_store_test.exe` con el entorno de la guía. El caso duplica la escena, conserva la original y aumenta el número de apoyos en la copia. Se midió una ejecución por tamaño durante CTest. El tiempo de apertura corresponde a un lector del proyecto. El tamaño acumulado suma los scene.json de ambas escenas, incluidas las revisiones retenidas.

| Apoyos en copia | Guardar ms | Abrir ms | Documento B | Revisiones | Acumulado B | Memoria residente B |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 240,243 | 9,2768 | 11 252 | 3 | 23 577 | 28 024 832 |
| 100 | 303,760 | 14,1043 | 88 022 | 4 | 111 599 | 28 340 224 |
| 1000 | 570,645 | 65,3198 | 859 322 | 5 | 970 921 | 30 183 424 |

WorkingSetSize mide el proceso de prueba en ese instante. Incluye escritor y lector. No representa un pico ni memoria exclusiva de los apoyos. Cada publicación incorporó una revisión. Estas muestras locales no establecen límites de rendimiento del visor o de Dreamcast.

## Decisiones técnicas provisionales y precisión

Las siguientes elecciones sirven al prototipo y requieren revisión antes de generalizarse. No se asignaron nuevas decisiones arquitectónicas.

| Operación | Criterio usado | Justificación y prueba |
|---|---|---|
| Longitud | arista mayor que 10⁻⁶ m | evita lados casi puntuales. Se probaron 0,5 y 2 veces el umbral |
| Área | mayor que 10⁻¹⁰ m² | producto vectorial acumulado respecto del primer vértice. Se aislaron triángulos a ambos lados del límite |
| Coplanaridad | distancia absoluta al plano ≤ 10⁻⁷ m | permite residuo numérico inferior a la longitud mínima. Se perturbó una esquina |
| Ángulo | valor absoluto de la componente Y de la normal unitaria mayor que 10⁻⁶ | separa apoyos casi verticales mediante un coseno adimensional. Se probaron dos inclinaciones próximas a la vertical. No determina movimiento |
| Intersección | banda de contacto de 10⁻⁸ m | compara distancia lateral y extremos. Se acercó un vértice a un lado no adyacente a 0,5 y 2 veces la banda |
| Equivalencia | error euclídeo de retorno ≤ 10⁻⁷ m por vértice | se probaron desplazamientos de 0,5 y 2 veces el umbral, además de asociación, reasociación y retorno bajo escala no uniforme |
| Inversión | determinante positivo mayor que 10⁻¹² por el producto de las longitudes de columnas | protege la división cerca de la dependencia lineal. Se rechazaron escalas cero y negativas. Falta caracterizar exhaustivamente el condicionamiento |

Se mantienen matrices float y convenciones de transformación existentes. Los vértices y cálculos de contornos usan double y la edición textual muestra hasta 17 cifras significativas. El test de ida y vuelta mide respecto de las matrices disponibles. No recupera precisión perdida en coordenadas grandes. Los umbrales son absolutos salvo ángulo e inversión. No se ajustan vértices automáticamente.

- Para el alcance plano se eligieron anillos, normal por productos vectoriales, comparación de pares de segmentos y suma de ángulos para contención. Se rechazan regiones fuera del apoyo, en contacto, cruzadas o anidadas. La comprobación de pares tiene costo cuadrático en vértices.
- El método real comprueba dos triángulos con diagonal común sobre las esquinas exactas de la cara superior rectangular alineada con los ejes de la geometría disponible antes del desplazamiento de instancia. Caras subdivididas o arbitrariamente orientadas dentro de una malla pueden requerir edición manual. La caja local es una aproximación optativa. La regeneración exige seleccionar el mismo apoyo, entidad y método y confirmar la correspondencia. Se validan sus regiones.
- La selección usa proyección de contornos y menú con UUID. No recorta polígonos que cruzan detrás de la cámara. La edición precisa se hace en el panel por coordenadas. El filtro de nivel actúa sobre los contornos. La resolución al borrar se aplica en conjunto a los apoyos de la rama.
- El esquema JSON v2, la marca de edición y procedencia, las instantáneas para deshacer, los colores, atajos y la forma del respaldo son elecciones de implementación. La escritura v1 se limita a representaciones canónicas compatibles. Las extensiones no reconocidas impiden escrituras inseguras.

## Pendientes de revisión

La revisión automática de permisos agotó su cuota y no autorizó ejecutar un ensayo adicional del diálogo de cancelación y actualización sobre el ejemplo distribuido de 6E. Esa comprobación queda en la guía manual. Tampoco se verificó el ZIP en una segunda máquina sin Qt instalado. Se comprobó su integridad, con 27 archivos y 17 182 391 bytes, y la igualdad del ejecutable con el generado en Release.

P-161, P-162 y P-163 permanecen parcialmente abiertos para dependencias adicionales, validación numérica más amplia y evolución del formato y los respaldos. P-164 a P-171 siguen abiertos. Se excluyen volúmenes 3D, plantillas avanzadas, cuadrícula táctica, navegación, conexiones, movimiento, ocupación, reservas, plataformas en ejecución, combate, IA, despliegue, físicas, partidas y exportación espacial.

**7C queda pendiente de la revisión del informe y la verificación manual del autor. No se inició 7D.**
