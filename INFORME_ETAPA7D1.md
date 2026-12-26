# Enlace Nocturno · Investigación 7D.1
21 de diciembre de 2026 · Solo lectura · Para revisión del autor

## Dictamen

El editor ya entrega anillos planos identificados en coordenadas de mundo. Falta una consulta neutral que, dada una superficie y un cuadrado horizontal, distinga cuánto apoyo existe, dónde está su centro y qué restringe su uso. La selección en pantalla no responde esas preguntas. Recomiendo evaluar en X/Z, conservar el detalle de fragmentos, calcular Y en el plano mundial y empezar con regeneración completa reproducible y registros ordenados por superficie. Un índice inverso puede recuperar todos los apoyos sin elegir piso por altura.

Hay dos decisiones especialmente sensibles. Una casilla con mucha superficie útil puede tener el centro sobre un hueco. Nunca se debe desplazar el punto táctico. Además, agregar claves al JSON actual impediría seguir escribiendo con el lector previo. Propongo evolución explícita para las nuevas definiciones. Ni esa evolución ni los criterios numéricos, de fragmentación o de interfaz quedan aprobados aquí.

## Base y método

Directorio efectivo `C:\DreamSDK2025\DreamSDK\home\54117\Interfaz_grafica_windows`. Rama esperada y observada `Interfaz_grafica`, HEAD `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. La fuente auditada es el árbol de trabajo, que incluye la implementación aún sin seguimiento. Git objetó la propiedad del directorio. Se indicó safe.directory solo para esta ruta en cada invocación, sin alterar configuración, y se desactivaron bloqueos opcionales.

Índice sin cambios preparados frente a HEAD, SHA-256 de .git/index `715CAA1EAC79BCF921A2410B11F05D8C53B41E3060476416D966B8907CA95B9D`. Inventario inicial completo de git status --short -uall, 21 modificados y 42 sin seguimiento.

```text
 M CMakeLists.txt
 M PROTOTIPO.md
 M README.md
 M docs/ARCHITECTURE.md
 M docs/PROJECT_FORMAT.md
 M docs/ROADMAP.md
 M docs/SCENE_MODEL.md
 M docs/TECHNICAL_DECISIONS.md
 M src/editor/Entities.cpp
 M src/editor/Hierarchy.cpp
 M src/editor/MainWindow.cpp
 M src/editor/MainWindow.h
 M src/editor/Scenes.cpp
 M src/editor/Style.h
 M src/editor/Viewport.cpp
 M src/editor/Viewport.h
 M src/scene/Scene.h
 M src/store/Project.h
 M src/store/SceneCodec.cpp
 M src/store/Store.h
 M tests/SceneStoreTest.cpp
?? AUDITORIA_CONSISTENCIA_7B.md
?? Combate_7B.html
?? Combate_7B.md
?? INFORME_CIERRE_ETAPA7B.md
?? INFORME_CIERRE_ETAPA7C.md
?? INFORME_ETAPA7B.md
?? INFORME_ETAPA7C.md
?? INFORME_ETAPA7C1.md
?? PLAN_ETAPA7C.md
?? cambios_cierre_etapa7B.diff
?? cambios_cierre_etapa7C.diff
?? cambios_etapa7B.diff
?? cambios_etapa7C.diff
?? cambios_etapa7C1.diff
?? resultados7C/LastTest.log
?? resultados7C/SHA256.txt
?? resultados7C/ctest.txt
?? resultados7C/lector6E.txt
?? resultados7C/recuperacion.txt
?? resultados7C1/01-rampa-visor.png
?? resultados7C1/01-rampa.png
?? resultados7C1/02-escenario-visor.png
?? resultados7C1/02-escenario.png
?? resultados7C1/03-inspector.png
?? resultados7C1/04-lista.png
?? resultados7C1/05-conflicto-visor.png
?? resultados7C1/05-conflicto.png
?? resultados7C1/SHA256.txt
?? resultados7C1/compatibilidad.txt
?? resultados7C1/ctest.txt
?? resultados7C1/ejemplo.txt
?? resultados7C1/validacion.txt
?? resultadosCierre7C/LastTest.log
?? resultadosCierre7C/ctest.txt
?? src/editor/Sketch.cpp
?? src/editor/Surfaces.cpp
?? src/scene/Spatial.cpp
?? src/scene/Spatial.h
?? tests/SketchTest.cpp
?? tests/SpaceStoreTest.cpp
?? tests/SpatialTest.cpp
?? tests/SurfaceUiTest.cpp
```

CMakeLists.txt 1–31 y 56 ss. separa en_scene C++17, en_import con importación y almacén, en_editor con Qt Widgets/OpenGL y pruebas CTest/Qt Test. build/stage7C1/CMakeCache.txt declara Release, Ninja, Qt 6.12.1 mingw_64, EN_BUILD_EDITOR y BUILD_TESTING activos. Es configuración registrada, sin reconfirmar compilador ni binarios. No se arrancó el editor, compiló, ejecutó prueba ni abrió proyecto de ejemplo. Las observaciones son estáticas salvo constancias históricas identificadas.

### Inventario documental

Archivos leídos completos desde el árbol local en UTF-8. Las líneas corresponden al estado inicial. Los documentos oficiales prevalecen sobre planes y propuestas.

|Archivo|Líneas no vacías|Referencia de interés|
|---|---:|---|
|[README.md](README.md)|50|15, antecedentes y alcance|
|[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)|420|92 y 574–616, modelo neutral y límites históricos|
|[docs/PROJECT_FORMAT.md](docs/PROJECT_FORMAT.md)|967|1282–1712, texto normativo, contratos y formato provisional|
|[docs/ROADMAP.md](docs/ROADMAP.md)|230|57–98, salidas propuestas|
|[docs/SCENE_MODEL.md](docs/SCENE_MODEL.md)|197|156–161 y 331 ss., posición y autoría|
|[docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md)|470|165–255, 419 ss. y 515, acuerdos y pendientes|
|[PROTOTIPO.md](PROTOTIPO.md)|324|Inicio y guía operativa del editor|
|[INFORME_ETAPA7B.md](INFORME_ETAPA7B.md)|134|22–38 y 51–97, fuentes y trazabilidad|
|[INFORME_CIERRE_ETAPA7B.md](INFORME_CIERRE_ETAPA7B.md)|23|Cierre documental de A-139|
|[INFORME_ETAPA7C.md](INFORME_ETAPA7C.md)|62|15 y 43–82, pruebas y umbrales|
|[INFORME_ETAPA7C1.md](INFORME_ETAPA7C1.md)|51|Edición visual, validación y límites|
|[INFORME_CIERRE_ETAPA7C.md](INFORME_CIERRE_ETAPA7C.md)|47|7, 19–39 y 50–63, aceptación y pendientes|

**Falta la fuente directa de 7A.** INFORME_ETAPA7B.md 29–38 cita Pasted text.txt y AUDITORIA_CONSISTENCIA_7B.md 22 cita Texto pegado(4).txt con la misma huella. No se localizaron esos nombres ni un informe 7A por nombre en el espacio revisado. Ninguno de los archivos del inventario Git cotejado coincide con SHA-256 `61c7760e0096eb881c11998c8c64c2acb688379785dca6c62a41e1561c947eb8`. ARCHITECTURE 574 ss. es antecedente indirecto. Queda sin verificar el original, sin reconstruir sus conclusiones. Las reservas de aceptación de los informes de entrega 7C y 7C.1 quedaron superadas por el cierre. ROADMAP 80 describe el estado previo a esta autorización exclusiva de investigación.

## Trazabilidad aprobada

TECHNICAL_DECISIONS 165–194 y PROJECT_FORMAT, contratos tras 7B-40. A-138 mantiene PE-01–10 para formatos, catálogos, originales frente a derivados, organización, primitivas, correspondencias, estado personal, versiones, concurrencia y recuperación. A-139 incorpora las cuarenta decisiones. A-140 exige UUID de superficie único por clase en el proyecto y propiedad de escena. A-141 distingue geometría global independiente de local asociada, con conservación mundial predeterminada al reasociar. A-142 introduce v2 explícita, lectura v1 y actualización autorizada recuperable. No concede autorización para otra migración.

PROJECT_FORMAT 1677 ss. fija 7C-01 formas planas y regiones válidas, 02 creación manual o generada confirmada y regeneración explícita de definiciones, 03 identidades auxiliares por clase, 04 eliminación de ramas con resolución de dependientes, 05 conservación de versión al abrir y actualización consentida, 06 representabilidad y tolerancias diferenciadas. Regenerar casillas no habilita volver a generar la superficie desde la malla.

Índice de las cuarenta decisiones. Se reproduce la primera frase de cada apartado local como localizador, sin incorporar sus sugerencias al contrato. La columna de línea remite a docs/PROJECT_FORMAT.md y las implicaciones se desarrollan debajo.

|Decisión|Línea|Inicio del acuerdo|
|---|---:|---|
|7B-01 — Superficies explícitas|1282|La unidad fundamental de transitabilidad es una superficie explícita, identificable e independiente de la geometría visual.|
|7B-02 — Identidad y asociación|1288|Las superficies pertenecen a la escena y tienen identidad persistente propia, independiente de las entidades.|
|7B-03 — Geometría extensible|1294|La representación híbrida y extensible admite rectángulos, polígonos planos, inclinaciones y superficies tridimensionales complejas.|
|7B-04 — Generación desde objetos|1301|El usuario puede seleccionar un objeto en el viewport y activar una casilla de verificación o control equivalente del inspector para generar automáticamente una superficie, por ejemplo sobre la cara superior de un cubo.|
|7B-05 — Huecos y exclusiones|1310|Un hueco elimina el apoyo.|
|7B-06 — Niveles organizativos|1317|Los niveles son opcionales y tienen identidad persistente, nombre, altura de referencia y metadatos organizativos como orden y color.|
|7B-07 — Posición contextual|1323|Una posición apoyada identifica explícitamente la superficie y las coordenadas relativas a ella.|
|7B-08 — Plantillas espaciales|1330|Los recursos de biblioteca pueden tener plantillas espaciales explícitas y reutilizables que incluyan superficies, huecos, restricciones, conexiones internas y puntos de conexión.|
|7B-09 — Cuadrícula común|1339|La escena comparte una cuadrícula cuadrada horizontal X/Z.|
|7B-10 — Identidad contextual|1345|Una casilla derivada se identifica por el contexto de escena, la superficie, los índices horizontales enteros y la configuración verificable de cuadrícula.|
|7B-11 — Cobertura geométrica|1353|El proyecto determina una política predeterminada de cobertura completa, inclusión del centro o porcentaje mínimo.|
|7B-12 — Centro obligatorio (alternativa A elegida)|1360|El personaje táctico se posiciona obligatoriamente en el centro horizontal de la casilla.|
|7B-13 — Direcciones y adyacencia|1367|El proyecto configura el movimiento ortogonal de cuatro direcciones o el de ocho con diagonales, el costo diagonal y la regla de paso por esquinas.|
|7B-14 — Costo uniforme (alternativa A elegida)|1374|El costo base del movimiento táctico ordinario es uniforme, configurable por proyecto e independiente del terreno.|
|7B-15 — Patrones de ocupación|1381|Por defecto se ocupa una casilla.|
|7B-16 — Rotación de patrones|1388|Cada personaje puede tener un patrón fijo o giratorio.|
|7B-17 — Ocupación multisuperficie|1395|Se puede autorizar por personaje la ocupación de varias superficies.|
|7B-18 — Conectividad híbrida|1404|Las conexiones ordinarias se derivan automáticamente de la continuidad geométrica y las restricciones.|
|7B-19 — Direcciones independientes|1411|Las conexiones pueden ser unidireccionales o bidireccionales.|
|7B-20 — Accesos y destinos|1417|La entrada y la salida se definen por puntos, segmentos o regiones poligonales asociados a sus respectivas superficies, independientemente por dirección.|
|7B-21 — Disponibilidad dinámica|1423|La disponibilidad se configura por dirección y alternativa mediante eventos, estados y condiciones globales o individuales del sistema general, incluidas combinaciones AND/OR.|
|7B-22 — Superficies móviles|1430|Las superficies pueden ser estáticas o moverse mediante eventos, animaciones o trayectorias definidas.|
|7B-23 — Transporte táctico|1437|Las superficies móviles pueden desplazarse durante el combate según configuración, manteniendo la cuadrícula global.|
|7B-24 — Trayectorias especiales|1446|Se admiten trayectorias parametrizadas de línea, arco o segmentos, trayectorias personalizadas y cambios directos de posición o teletransportes.|
|7B-25 — Validación espacial y excepciones|1455|Se validan las restricciones a lo largo de toda trayectoria normal o especial según las dimensiones espaciales del personaje, independientes del aspecto visual y del patrón táctico.|
|7B-26 — Cambio de modalidad|1466|Exploración y combate comparten entidades, superficies y definiciones.|
|7B-27 — Despliegue interactivo|1476|El despliegue puede ser manual, automático, predefinido o combinado.|
|7B-28 — Ocupación y paso|1486|Ocupar, atravesar y finalizar un movimiento son permisos distintos.|
|7B-29 — Reservas|1492|La reserva temporal se distingue de la ocupación efectiva.|
|7B-30 — Regiones de combate|1501|El encuentro puede abarcar toda la escena o regiones explícitas con múltiples alturas y superficies, independientes del despliegue y de la selección de participantes.|
|7B-31 — Participación dinámica|1510|La selección inicial puede usar referencias, grupos, regiones mediante regla explícita, condiciones o creación de instancias.|
|7B-32 — Actividad ajena al encuentro|1519|Se configura por entidad y sistema si la actividad se suspende, continúa en tiempo real, se sincroniza con turnos o rondas o queda bajo control de eventos.|
|7B-33 — Definiciones persistentes y caché|1530|Son autoritativas las definiciones creadas o modificadas por el autor.|
|7B-34 — Estado espacial de partida|1539|La partida guarda lo necesario para reconstruir posiciones y apoyos, cambios, creaciones y eliminaciones, disponibilidad, identidades de instancia, transformaciones móviles, transporte y posiciones locales de pasajeros.|
|7B-35 — Impacto y referencias|1548|Antes de modificar, eliminar, dividir, unir o regenerar se analizan las dependencias directas e indirectas y se reevalúa la compatibilidad.|
|7B-36 — Validación contextual|1557|La validación progresiva integra los diagnósticos generales.|
|7B-37 — Simulación espacial|1566|La prueba espacial se distingue de la edición y de la ejecución completa del juego.|
|7B-38 — Representación y exportación|1575|El modelo autoritativo es independiente de la plataforma.|
|7B-39 — Presupuestos y límites por plataforma|1586|El sistema permitirá establecer perfiles de capacidades, límites técnicos y presupuestos de recursos específicos para cada destino de ejecución.|
|7B-40 — Verificación y aceptación|1610|El desarrollo del modelo espacial deberá incorporar mecanismos de verificación funcional, integración, persistencia, regresión, exportación y rendimiento.|

**P-164 abierto** (TECHNICAL_DECISIONS 422) comprende revisión de retícula, bordes, tolerancias, fragmentos desconectados, cambios de cobertura y excepciones huérfanas. P-165 y siguientes no quedan absorbidos. Todo diseño que sigue es propuesta salvo las reglas aprobadas citadas.

## Auditoría estática

|Fuente y líneas|Qué hace hoy|Reutilización y límite|
|---|---|---|
|src/scene/Scene.h 12,45–65 y src/scene/Spatial.h 4–17|Point de tres double, Ring, Cut con id y hole, Support con ancla, nivel, fuente y contorno, Floor con cota y miembros, Space. SupportRef incluye proyecto, escena y superficie. HoleRef y ExclusionRef incluyen propietario.|Usar anillos para rectángulos, convexos, cóncavos e inclinados. El nivel filtra y organiza, su cota no determina Y. Falta referencia de casilla.|
|src/scene/Spatial.cpp 79–97,144–159, src/store/SceneCodec.cpp 154–170|resolve verifica contexto y clase, validate comprueba miembros, niveles, identificadores y formas, validateIds coteja documentos.|Resolver antes de calcular. Ampliar diagnóstico de incompatibilidad de referencias derivadas.|
|src/scene/Scene.cpp 76–85 y Spatial.cpp 98–143|worldMatrix premultiplica ancestros en float. mapped, transformShape y evaluated transforman también regiones. frame examina escalas positivas finitas. attached invierte con determinante relativo superior a 1e-12, verifica ida y vuelta y valida ambos marcos.|Evaluar una vez por definición y revisión. No sumar traslaciones ni aplicar solo la escala local. El double posterior no recupera precisión perdida en la matriz.|
|Spatial.cpp 9–78,97|normal acumula productos vectoriales, side e hit prueban contactos, inside usa ángulos, validateShape contrasta segmentos por pares, coplanaridad y contención. Rechaza anidación, cruces y contactos entre anillos.|Prevalidación O(V²) por forma. Helpers privados, sin clasificador público interior/borde/exterior ni medida de intersección por cuadrado.|
|src/editor/Surfaces.cpp 30–72,73–148,199–215,250–272 y src/editor/Sketch.cpp 25–34,129–168,203–259,283 ss.|screenRing proyecta. candidate reconoce cara rectangular por dos triángulos o aproximación. spatialEditor edita datos. ramp, projectPoint, sketchMove y publishSupport separan trazo y confirmación.|Los dos triángulos prueban una cara fuente. No se encontró triangulador general de apoyos con huecos en src. Un trazo provisional no es entrada confirmada.|
|src/editor/Viewport.cpp 175,205–220,320–334,436–438,491 ss.,548–574 y Sketch.cpp 182|paintGL y showGrid usan guía de colocación, paso, altura, snap y orientación de vista. mousePressEvent ofrece con Mayús un menú por contorno proyectado y nivel. Ctrl intersecta Y=0 para supportAt.|Reutilizar controles visuales, filtro y elección explícita. La prueba en pantalla ignora recortes internos y profundidad real. supportAt no devuelve altura de apoyo.|
|src/editor/Entities.cpp 35–74, MainWindow.cpp 232–255,617–633 y Scenes.cpp 39–59,83–93,117–143,192|state y restore, StateCommand, apply y commit con TransformCommand, QUndoStack, preferencias, isClean y setClean tras guardar.|Invalidar también al restaurar y distinguir preview. La limpieza del historial no certifica vigencia geométrica. Preferencias de guía permanecen personales.|
|src/store/SceneCodec.cpp 40–91,106–116,148–196,202–244,245–287|encodeSpace y parseSpace, serialize, parse, readScenes, duplicate, saveScene y changeScenes. Comprueba versiones, integridad, UUID y representación canónica, prepara revisiones.|Reutilizar validación y publicación. Falta configuración táctica, herencia, revisión y diagnóstico por casilla.|
|src/store/Store.cpp 162–189,192–219,351–406|Comprueba versión, extensión, exclusión de escritura y snapshot. recover verifica diario y conserva bloqueo ante ambigüedad. commit prepara, publica y verifica.|Extender junto con códec y controles de escritura. El diario actual no acredita una migración conjunta futura.|

Los umbrales de Spatial.cpp son arista > 1e-6 m, distancia al plano ≤ 1e-7 m, área > 1e-10 m², banda lateral de contacto 1e-8 m, |nY| > 1e-6 para normal unitaria mundial y equivalencia de puntos ≤ 1e-7 m. Son pruebas de forma y conversión. No definen margen de centro, porcentaje ni transitabilidad. La comparación de segmentos de una forma tampoco resuelve contacto entre casillas de apoyos distintos.

### Qué está verificado

- tests/SpatialTest.cpp 7–63 ejercita resolución por contexto y tipo, formas inválidas, sondas geométricas y asociación. tests/SurfaceUiTest.cpp 46–65 cubre generación, cancelación, duplicación, desvinculación e historial.
- tests/SketchTest.cpp 48–138 y 146–167 examina interacción, deshacer, cara con región, cámara e identidades tras reapertura. tests/SpaceStoreTest.cpp 31–86 y 90–107 usa procesos, versiones, vecinos, respaldo y lectura con duplicación. tests/SceneStoreTest.cpp 121–125,186–195 trata extensiones y diario ambiguo.
- resultadosCierre7C/ctest.txt registra 17/17 en 170,26 s en Windows. INFORME_ETAPA7C.md 43–62 distingue recuperación, lector anterior enlazado y muestras de proceso. Son evidencias previas de autoría. Ninguna acredita cobertura táctica, tiempos de generación, precisión de exportación o ejecución en consola.

## Diseño sometido a revisión

### Retícula e identidad · 7B-09 a 12

Una configuración efectiva por escena. El proyecto aporta lado s finito positivo en metros, origen O en X/Z, giro horizontal, modo de cobertura y umbral si procede. Proponer una excepción completa por escena frente a herencia campo a campo. La primera facilita reconstruir el resultado y evita mezclas imprevistas. La segunda permite heredar ajustes parciales, pero exige registrar procedencia y propagar el impacto por campo. Mostrar siempre origen de los datos y resultado resuelto. Sin valores iniciales elegidos.

Convención candidata para documentar sin ambigüedad el signo del giro θ. En coordenadas (X,Z), u=(cos θ,sin θ), v=(−sin θ,cos θ). O es una esquina. Para p, proyectar p−O sobre u y v y dividir por s. Los índices i,j son los pisos matemáticos, de modo que −0,2 corresponde a −1. El centro mundial horizontal es O+s[(i+½)u+(j+½)v]. Un origen central también sería viable pero desplazaría toda la clasificación media celda. Fijar unidad angular, periodicidad y normalización de cero antes de comparar configuraciones. Girar 90° o mover O un lado puede mantener líneas y cambiar índices.

Usar intervalos semiabiertos para asignar un punto a índices, separados de las reglas de pertenencia al apoyo. Calcular la caja de cada anillo exterior en espacio de retícula. Barrer desde floor(mínimo) hasta ceil(máximo)−1 por eje, con ampliación conservadora si la conversión es incierta. Verificar finitud, resolución distinguible de centros contiguos, rango entero con signo y productos de extensiones antes de reservar. Sin límites lógicos inventados. Para superficies estrechas oblicuas conviene barrer intervalos por fila. Nunca cubrir el vacío entre islas con una única caja de escena.

**Clave propuesta** (proyecto si no está implícito y verificado, escena, superficie, i, j, contexto de retícula). Contexto verificable mediante tupla canónica de configuración efectiva, política activa y versión de sus convenciones. Una huella acelera la comparación si se conserva la tupla para confirmarla. Alternativa de revisión monotónica con tabla persistente de correspondencias, más sencilla de incrementar pero sensible a deshacer y a cambios equivalentes. Separar versión del generador y revisión de entradas para vigencia de caché. Si un algoritmo cambia semántica, revisar contrato y referencias. No crear UUID por casilla.

- Misma X/Z, incluso misma Y, conserva todas las superficies. Nombre, nivel, altura, ocupación y disponibilidad no individualizan. Mover solo Y exige recalcular restricciones y desniveles aunque la clave sobreviva.
- Tras recorte o ampliación conservar solo claves comprobadas. Una casilla aún existente con centro perdido difiere de una eliminada. Al cambiar política o retícula, comparar contexto y suspender enlaces incompatibles aunque coincidan números. Guardar referencia anterior, causa y dependencia, ofrecer localizar, cancelar, diferir si hay integridad o reasignar con validación expresa. Nunca resolver por proximidad.
- Copiar superficie renueva UUID y auxiliares, copiar escena renueva además contexto y remapea solo vínculos internos demostrables. Referencias externas siguen identificando el original. Un ordinal compacto por orden canónico de paquete requiere tabla reversible con versión. Tras reconstruir, el mismo ordinal puede significar otra cosa.

### Intersección, centro y altura

Sea Q un cuadrado y S la proyección exterior menos huecos. Registrar A=área(Q∩S), cobertura f=A/s² y por separado E=área(Q∩S∩exclusiones). 7B-05 elimina apoyo en huecos y mantiene el de las exclusiones. Una exclusión total impide el uso afectado sin borrar geometría. Para una parcial comparar bloqueo por centro, por cualquier intersección significativa o por huella efectiva del usuario. Esta última requiere perfil y trayectoria. Conservar E y clasificación central sin deducir permiso general. Sin perfil o estado dinámico registrar desconocido cuando corresponda.

|Método|Ventajas|Coste y fallo que controlar|
|---|---|---|
|Solape de intervalos por eje|Área exacta ideal por producto para rectángulos alineados. Útil como oráculo.|O(1) por par. Tras un giro o cizalla la caja solo acota.|
|Punto en anillos con borde explícito|O(V) por centro, distingue hueco y exclusión.|No mide fracción ni componentes. Cuatro esquinas dentro tampoco descartan un hueco interior.|
|Recorte por cuatro semiplanos de Q|Sutherland–Hodgman sobre convexo y área orientada, lineal en sus vértices.|Una lista simple puede enlazar partes cóncavas separadas artificialmente. No inferir conectividad de esa salida.|
|Triangular anillos simples por separado y recortar triángulos convexos|Sumar exterior y restar huecos sin solape interior gracias a validación 7C. Medir exclusiones aparte. Recorte acotado por triángulo.|Orejas simples O(V²) con mantenimiento de candidatos, barrido ingenuo O(C·T) para C cuadros y T triángulos. Controlar orientación, colineales, área conservada y diagonales internas. Restar áreas no reconstruye componentes.|
|Intersección poligonal que entregue varios contornos y huecos|Permite medir por componente y localizar la que sostiene el centro. Recomendable como referencia semántica.|Mayor coste de implementación y validación de topología, en particular vértices coincidentes y tramos comunes. Evaluar robustez y licencia antes de elegir biblioteca.|
|Muestreo regular o rasterización|Previsualización aproximada de coste predecible por muestra.|Puede omitir agujeros pequeños, inventar puentes o cambiar el resultado con resolución. Inadecuado para decidir umbrales.|

Recomiendo como referencia intersección con salida multicomponente y contraste independiente por recorte de triángulos. Si se elige solo área total, la suma por anillos simplifica el núcleo, pero aún hace falta detectar fragmentación para diagnosticarla. No se incorporó dependencia. Medir área tras trasladar al entorno local de Q y normalizar por s reduce cancelación. En un plano único el área real del recorte es A/|nY|. Dividirla por s² favorece pendientes y puede superar 100 %. Dividir por el área del cuadrado elevado al mismo plano cancela el factor y equivale a X/Z. Una retícula intrínseca por pendiente rompe alineación global. Recomiendo X/Z para cobertura y guardar inclinación separada. No extrapolar la equivalencia a superficies plegadas.

Secuencia propuesta de resultados independientes para cada candidata.

1. Clasificar intersección positiva, mero contacto de área cero o cálculo indeterminado. No crear apoyo por una arista aislada. Tratar por separado distancia lineal, orientación, error de área y error relativo de porcentaje. Recalcular en mayor precisión cerca de un umbral o marcar indeterminado si no se resuelve. No redondear para decidir ni alterar vértices. Comprobar 0≤E≤A≤s².
2. Registrar existencia según política. Completa exige ausencia de déficit significativo, centro exige pertenencia geométrica y porcentaje compara f con el mínimo configurado. Proponer comparación inclusiva y exigir área positiva incluso con mínimo cero. Un hueco diminuto en el centro invalida su apoyo aunque pase el ensayo de área.
3. Clasificar centro exterior, interior, borde de exterior, hueco o borde de hueco. Proponer mostrar como dudosos y bloquear provisionalmente centros limítrofes hasta definir pertenencia. Alternativa de aceptar borde exterior y rechazar el de hueco con regla explícita. No confundir con borde entre cuadrados.
4. Si hay islas, sumar todas favorece fragmentos alejados, contar solo la componente central evita sumar terreno inaccesible, rechazar toda fragmentación es conservador y pierde casos válidos. Proponer informar ambas áreas y advertir la fragmentación. Decidir por política en 7D.2. Separar conectividad por área de contactos puntuales. Siempre una sola clave por superficie e índices y ningún punto alternativo.
5. Evaluar apoyo del centro de forma independiente incluso en descartadas para explicar el resultado. Después contrastar exclusión, compatibilidad del personaje, ocupación, reserva y estado dinámico sin incorporarlos a la identidad. Ni la existencia ni un centro geométrico válido acreditan destino permitido.

Para altura usar evaluated sobre la escena validada, recomputar normal unitaria mundial n a partir del anillo transformado y tomar un vértice P. Para centro (x,z), **y = Py − [nx(x−Px)+nz(z−Pz)]/ny**. En horizontal da Py incluso negativo. También se puede intersectar una recta vertical infinita con los triángulos, con más coste y riesgo de discrepancia en diagonales. Preferir plano único y verificar residuo y pertenencia. No transformar la normal local como vector bajo escalas no uniformes. Ante ancla ausente, matriz inválida, colapso proyectado, plano casi vertical, error en Y amplificado por 1/|ny|, no coplanaridad o resultados contradictorios en el mismo apoyo, diagnosticar sin elegir máximo, mínimo ni nivel. Una consulta sin superficie devuelve lista de apoyos, no un ganador. Sin física, gravedad o escalonamiento.

### Organización, vigencia y coste

N son registros conservados, B el área en índices de la caja global, S el número de superficies, H las columnas ocupadas y k sus apoyos en una consulta. Todas las alternativas son derivadas. Comparación teórica.

|Organización|Espacio y acceso|Regeneración, comprobación y destino|
|---|---|---|
|Matriz densa por superficie|O(B·S), acceso directo O(1)|Orden simple, reinicio costoso, desperdicia huecos. Plausible en bloques compactos con extensión comprobada.|
|Mapa disperso por clave|O(N) más cubetas, acceso medio O(1), peor O(N)|Actualización local simple. Ordenar antes de comparar o empaquetar. No serializar punteros ni orden hash.|
|Vectores ordenados por superficie|O(N+S), búsqueda O(log Nₛ)|Reemplazar una superficie, controlar claves repetidas y rangos. Recorrido estable y compacto. Buscar columna en todas es caro.|
|Columnas (i,j) con lista de apoyos|O(H+N), O(log H+k) con directorio ordenado|Facilita inspección y cruces. Reordenar listas tras cambios, verificar que no se pierden alturas iguales.|
|Híbrido de vectores y directorio inverso|O(S+H+N) con una referencia adicional por registro|Reconstruir directorio tras reemplazo, validar biyección y rangos. Evita duplicar alturas. Permite exportar solo índices necesarios.|

Empezar por vectores ordenados por UUID e índices y construir directorio si la inspección lo justifica. Conservar rechazos detallados bajo demanda o por ventana para que C no determine almacenamiento permanente. Orden estable de acumulación y desempate por identidad, nunca por orden de llegada. Contrastar conjuntos ordenados tras reabrir. Tiempo adicional típico de ordenar N elementos O(N log N).

|Cambio|Dependencia a revisar|
|---|---|
|Vértices, huecos, región eliminada|Superficie entera, incluidos cuadrados que desaparecen. En incremental considerar unión de extensión anterior y nueva.|
|Exclusiones|Recalcular E, restricciones y usos afectados sin sustraer soporte.|
|Transformación, cambio de padre, asociación o desvinculación|Ancla, ancestros y descendientes dependientes. Reconstruir dependencias aunque conserve forma mundial.|
|Alta, baja, duplicación|Crear bloque nuevo o retirar el anterior, sanear directorio y diagnosticar enlaces. No transferir excepciones por coincidencia.|
|Configuración de proyecto o escena|Revisar todas las escenas que heredan el valor, incluso cerradas. Cambiar solo política permite reutilizar medidas verificadas, nunca decisiones antiguas.|
|Deshacer, rehacer, recarga, recuperación|Recalcular desde el estado restaurado. Descartar trabajos iniciados antes del cambio aunque el índice de historial vuelva a coincidir.|
|Nivel, nombre, guía, cámara|Refrescar etiquetas, filtros o vista. Sin regeneración si no cambia la evaluación.|
|P-172 pendiente|Una futura traslación conjunta debe incluir contorno y regiones. En vertical se podría conservar proyección tras verificarla, recalculando Y y dependientes. En horizontal revisar ambas extensiones. Sin asignarle etapa.|

**Completa** es la referencia más sencilla y segura ante dependencias inciertas. **Localizada** reduce trabajo si hay muchas superficies independientes, pero requiere índice inverso de ancestros, regiones, configuración y referencias. Compararla contra completa antes de adoptarla. **Diferida** agrupa cambios de arrastre y puede combinarse con ambas, con latencia y estado pendiente visible.

Proponer invalidación inmediata, captura inmutable de entradas y número de generación por sesión. Al publicar comparar escena, configuración, versión de cálculo, generación y dependencias, sustituir registros y directorio juntos o desechar el resultado tardío. En fallo dejar estado no disponible con causa. Ningún consumidor usa datos vencidos. Separar previsualización, confirmación y cancelación. Las excepciones autorales sobreviven a la regeneración incluso si quedan huérfanas. No escribir la caché en el documento. Solo desechar datos cuya reconstrucción sin pérdidas esté acreditada según PE-03.

## Editor propuesto

Separar el interruptor «Táctica» de «Guía de colocación», con leyenda y controles independientes. Alternativas de vista sobre el apoyo o plano cenital sincronizado. En perspectiva dibujar trazos ajustados al plano y recortados por cámara, con desplazamiento solo visual para evitar parpadeo. Permitir ocultación normal o transparencia de contexto. En planta usar contornos y lista de apoyos bajo el cursor. En alzado o perfil, donde el cuadrado puede colapsar a segmento, mostrar centros, cotas y selección vinculada a la planta. Filtrar por superficie, nivel o sin nivel y aislar la selección sin modificar generación.

Contorno continuo para aceptadas, discontinuo para descartadas opcionales, punto o cruz para centro válido o inválido, vacío delineado para hueco y trama para exclusión. No depender solo del color. En superposición listar nombre, UUID, altura e índices incluso en empate. Inspector con contexto heredado o local, área total y central, porcentaje, umbral, Y si existe, restricciones, estado pendiente y motivo del descarte. Ofrecer navegación al anillo responsable.

Comparar panel de proyecto con excepción local frente a diálogo unificado de configuración efectiva. Recomiendo el segundo con ámbito visible, restablecer herencia, vista antes/después, recuentos de altas, bajas, cambios de centro y referencias afectadas por escena. Advertir si el análisis está incompleto. Confirmación reversible coordinada, cancelación sin ensuciar. Diferenciar fallo estructural que impide guardar, pendiente funcional que permite editar y requisito de destino que impide exportar. No mostrar una previsualización como dato confirmado.

## Persistencia y compatibilidad

El manifiesto de proyecto es v1 (Store.cpp 115,169–179). El lector comprueba cantidad de claves y bytes canónicos. La escena admite v1 o v2 (SceneCodec.cpp 106–116). v1 requiere Space vacío, v2 añade space con levels y surfaces, vértices, regiones, procedencia y asociación (53–90). readScenes 188–192 compara serialización con los bytes originales y bloquea escritura del proyecto ante extensiones. Un dato desconocido imprescindible o una versión inválida puede impedir incluso la apertura.

|Opción|Consecuencia|
|---|---|
|Claves opcionales en v2 y manifiesto actual|Un lector ampliado podría aceptar ausencia y omitir campos al reescribir. El previo podría interpretar parcialmente y quedar en solo lectura. No hay compatibilidad bidireccional de escritura ni garantía de interpretación táctica.|
|Versión explícita de cada documento afectado|Preferida para semántica nueva. Lectores viejos rechazan versiones fuera de rango. Requiere ampliar comprobaciones, actualización y respaldo de cada autoridad. Numeración futura por aprobar.|
|Documento lateral|Podría evitar reescritura de escenas, pero sin vínculo versionado un editor previo podría alterar dependencias sin conocerlo. Requiere integridad, inclusión en copia, bloqueo y recuperación coordinada.|

Proponer que el proyecto guarde configuración base y la escena solo la excepción explícita. Ausencia de excepción hereda. Ausencia de base en un proyecto anterior queda identificada como sin configurar hasta decidir una política de legado. No fabricar definiciones al abrir. Diferenciar ausencia, valor inválido y versión desconocida. Mantener bytes originales o impedir escritura cuando no se puedan preservar extensiones. No mezclar con preferencias personales ni partidas.

Scenes.cpp 124–131 y 241–244 solo prevé actualizar v1 a v2. Una excepción sin superficies escaparía al disparador basado en Space vacío. Incluir necesidad de representación por contenido y revisar versión de proyecto por separado. No encadenar migraciones implícitas ni convertir escenas hermanas. Para v1 y v2 probar apertura sin escritura, reescritura compatible si está demostrada, actualización autorizada, cancelación con memoria intacta, rechazo por lector previo y reapertura. Para ausencia de ajuste mantener versión compatible.

SceneCodec.cpp 232–243 respalda el manifiesto que apunta a revisiones inmutables, 259–287 valida tamaño y retorno canónico y prepara una revisión. El control actual de 16 MiB por escena no es presupuesto táctico. Para cambios conjuntos preparar todas las revisiones afectadas y comprobar dependencias antes de una publicación coherente, con respaldo verificado y diario compatible. Si no puede garantizarse atomicidad, impedir la operación conjunta. Probar interrupción antes y después de publicar, recuperación a estado completo anterior o nuevo, y bloqueo conservador si hay ambigüedad. Sin limpieza automática. El estado modificado del proyecto necesita seguimiento propio y coordinación con historial de escena. Deshacer autoría no debe degradar el formato ni borrar respaldos. Regenerar después de recuperar.

## Condicionantes posteriores, sin ampliar 7D.1

- 7B-13/14. Conservar offsets enteros para cuatro u ocho vecinos y regla de esquinas configurable (ambos ortogonales, uno o ninguno como requisito adicional). Verificar trayectoria aunque existan centros. Costo ordinario uniforme de proyecto, diagonal configurable y transiciones aparte. Ninguna arista forma parte de la clave.
- 7B-15/17. Ancla ocupada, patrón relativo de una o más casillas, incluso en L, y una instancia. Giro lógico de 90° alrededor del ancla, independiente de orientación visual. Comprobar barrido, destino completo, permiso multisuperficie, conexión y desnivel incluso en una rampa. Mantener giro anterior si falla. Sin multiplicar costo por tamaño.
- 7B-18/25. Conservar geometría para continuidad, excepciones y conexiones explícitas dirigidas con accesos, alternativas y disponibilidad propias. No conectar por coincidencia. En plataforma móvil mantener retícula global y posición local del pasajero. Si pierde alineación, distinguir transporte y recuperar ocupación solo tras revalidar. Una traslación vertical podría mantenerla.
- 7B-26/32. Posición continua libre y ancla táctica comparten apoyo. Separar despliegue por región y participante, límites de combate multinivel, actividad externa y pertenencia al encuentro. Distinguir ocupar, pasar, terminar y reservar temporalmente con liberación progresiva. No almacenar esos permisos en la cobertura.
- 7B-33/37. Guardar definiciones, preservar referencias dañadas identificables y aislar ensayo mutable, escena sin guardar y partida. Reconstruir disponibilidad y posiciones sin repetir efectos. Validar de forma progresiva y explicar dependencias.
- 7B-38/40. Exigir correspondencias, pruebas reproducibles y equivalencia funcional por destino antes de aceptar una optimización.

## Dreamcast

**Medido antes** únicamente en Windows para esta base de autoría, con alcance descrito arriba. No se midieron casillas, exportación ni consola. **Estimación dimensional** para comparar empaquetados hipotéticos, sin fijar anchos ni máximos. Con dos índices de 4 bytes, altura de 4 y banderas de 4, un vector por superficie ocuparía 16N bytes de carga. Un directorio de dos índices, inicio y cantidad de 4 bytes cada uno más una referencia de 4 por apoyo añadiría 16H+4N. Para N=10 000 y H=4 000 serían 264 000 bytes en total antes de cabeceras, UUID, alineación, reservas, adyacencias y temporales. Una matriz hipotética con altura y banderas de 4 bytes cada una consumiría 8BS bytes incluyendo vacíos. Ninguna cifra es consumo observado.

**Hipótesis a contrastar.** Precálculo de alturas, máscaras e intervalos estáticos ahorraría recortes en ejecución a cambio de almacenamiento y lectura. Separar estado mutable y reconstrucción de plataformas. Comparar índices locales por bloque con enteros globales y tablas verificables. Probar desbordamiento, cuantización en bordes y cambios de clasificación de centro o desnivel. Si hay pérdida funcional, exigir alternativa fiel o bloquear, nunca eliminar pisos ni agrandar casillas automáticamente. Medir tamaño en disco, carga, tiempos de consultas frías y repetidas, picos simultáneos de RAM y temporales, renderizado y VRAM por separado del sonido. Contrastar estimación, paquete, emulación y hardware real con los mismos casos, registrando perfil y versión. Sin objetivos de FPS, memoria o capacidad.

## Matriz de investigación

Análisis prospectivo, **ningún caso ejecutado en 7D.1**. Números de decisión sin prefijo corresponden a 7B. Resultados condicionales expresan alternativas de diseño. En ejemplos analíticos Q=[0,1]² es una normalización local sin valor predeterminado de proyecto.

|Caso|Decisiones|Esperado|Riesgo y alternativa|Verificación futura|
|---|---|---|---|---|
|01 Rectángulo alineado|09–12|2×3 lados enteros producen seis interiores completos|Fila adicional por contacto. Usar intervalos|Enumerar seis claves y suma de áreas 6|
|02 Rectángulo desplazado|09–12|Un cuadrado desplazado ¼ en X reparte ¾ y ¼|Confundir centro y fracción. Comparar políticas|Contrastar áreas y un solo centro interior|
|03 Giro horizontal|09,11|Cambia reparto al girar solo el apoyo|Sobreconteo con caja. Recortar contorno|Girar conjuntamente retícula y forma y comparar índices|
|04 Convexo|03,11|Triángulo de catetos unidad cubre ½ de Q|Centro en diagonal. Separar borde|Contrastar área analítica con ambos sentidos de anillo|
|05 Cóncavo|03,11|Respetar entrante en L|Envolvente rellena vacío. Usar componentes|Sumar dos rectángulos sin solape y comparar|
|06 Hueco|05,11,12|Hueco central de lado ⅕ deja 96 % y centro sin apoyo|Aceptar solo por área. Clasificar centro|Comparar con hueco desplazado de igual área|
|07 Exclusión|05,11,28|Apoyo intacto, uso afectado parcial o totalmente|Restar como hueco. Separar E|Probar exclusión lateral, central y mayor que Q dentro de apoyo amplio|
|08 Parcial con centro|11,12|Franja de ancho ¾ desde izquierda contiene centro|Umbral exacto pendiente. Comparar inclusión|Evaluar umbrales inferior, igual y superior|
|09 Parcial sin centro|11,12|Franja de ancho ¼ no utilizable aunque pase porcentaje|Desplazar ancla. Conservar rechazo|Verificar ausencia de punto sustituto|
|10 Fragmentos|10–12,P-164|Una U unida fuera de Q deja dos islas dentro|Suma engañosa. Medir componente central|Mover brazos para incluir o perder centro y cotejar áreas|
|11 Dos alturas|01,09,10|Dos claves por columna|Elegir más alta. Listar ambas|Invertir orden y comparar alturas por UUID|
|12 Misma altura|02,10|Dos superficies distintas siguen separadas|Fusionar por tolerancia. Distinguir UUID|Excluir una y comprobar independencia|
|13 Tres pisos o más|06,09|Todas las capas, incluso sin nivel|Truncar lista. Directorio variable|Cambiar filtro y comprobar conjunto subyacente|
|14 Inclinada|09,12,17|Plano y=x−2 da −1,5 en centro de Q|Error cerca de vertical. Diagnosticar|Comparar ecuación, triángulos y extremos de pendiente|
|15 Anclada|02,A-141,7C-06|Transformar también cortes con ancestros|Escala no uniforme. Usar anillo mundial|Comparar con copia mundial independiente y reasociación|
|16 Negativas|09,10|−0,2 da índice −1 según convención propuesta|Truncar a cero. Usar piso|Sondear ambos lados de cero y −1|
|17 Contacto exacto|11,12,P-164|Borde sin área no aporta cobertura positiva|Confundir centro sobre borde. Clasificar aparte|Perturbar arista y vértice en ambos sentidos|
|18 Cambio de retícula|09–11,33,35|Revisar contexto y dependencias|Índices casualmente iguales. Comparar tuplas|Cambiar lado, origen, ángulo y política por separado, probar herencia|
|19 Baja y copia|02,10,35,A-140|Retirar bloque, copia con identidad nueva|Heredar externos. Remapear solo internos probados|Duplicar también escena y rastrear referencias|
|20 Deshacer y rehacer|33,35|Resultado equivale al estado restaurado|Publicación tardía. Usar generación|Comparar con recálculo completo tras cada paso|
|21 Dispersión|33,38,39|Costo de almacenamiento ligado a registros|Gran caja vacía. Agrupar por apoyo|Alejar islas con N constante y medir pico y candidatas|
|22 Muchos apoyos|09,38,39|Recuperar k distintos sin pérdidas|Índice corto. Verificar rangos|Aumentar k, cotejar cardinalidad y medir consulta|
|23 Guardar y reabrir|33,36,40,A-142|Mismas definiciones y derivados reproducibles|Migración implícita. Versionar|Comparar bytes al abrir, claves al regenerar y recuperación interrumpida|
|24 Referencia incompatible|10,33,35,36|Informar vínculo previo sin reasignación|Elegir piso próximo. Mantener pendiente|Perforar centro, retirar apoyo y restaurar, revisar causas y vínculos|

## Preguntas para revisión futura en 7D.2

1. ¿Qué lado, origen, sentido y unidad angular iniciales se desean? ¿Aceptar esquina, índices por piso y excepción completa o herencia parcial?
2. ¿Qué modo de cobertura y porcentaje inicial usar? ¿Aprobar X/Z, comparación inclusiva y contacto sin área descartado?
3. ¿Qué pertenencia tienen centros sobre bordes exteriores, de huecos y de exclusiones? ¿Qué márgenes y tratamiento de incertidumbre verificar antes de permitir uso?
4. ¿Sumar fragmentos, contar solo la componente central o rechazar fragmentación? ¿Cuándo bloquea una exclusión parcial y qué queda para el perfil?
5. ¿Aceptar contexto canónico con política y revisión semántica, conservando por separado la vigencia geométrica? ¿Qué incompatibilidades pueden diferirse y cuáles bloquean confirmación?
6. ¿Aprobar evolución explícita independiente de proyecto y escena, legado sin configurar y respaldo coordinado? ¿Cómo gestionar cambios de proyecto con escenas cerradas o pendientes?
7. ¿Preferir panel unificado con comparación, filtros y selección múltiple de apoyos coincidentes? ¿Qué vista y diagnósticos se requieren para aceptación manual?
8. ¿Qué parte de P-165 y de la salida tentativa de ROADMAP 78–83 debe incluirse expresamente en 7D? ¿Qué escenarios y mediciones se exigirán antes de optimizar?

## Secuencia sugerida, sin autorización de ejecución

- **7D.3**. Tras resolver contratos, núcleo neutral de configuración, referencia, generación completa, clasificación, altura e invalidación. Criterio propuesto de salida con oráculos de área, claves y reproducibilidad de casos 01–22 y 24.
- **7D.4**. Persistencia autorizada, compatibilidad, historial y recuperación antes de habilitar edición permanente. Integrar visualización, comparación de cambios y diagnóstico. Verificar 18–20 y 23–24 en procesos independientes y revisar manualmente las vistas.
- **7D.5**. Regresión integral, medición de dispersión y superposición, contraste de equivalencia y revisión del autor. Solo si se autoriza P-165, incorporar comprobaciones de adyacencias, esquinas, costo uniforme, huella en L, giro, desniveles y paso frente a destino. De lo contrario registrar esa parte de la hoja de ruta como pendiente. Sin inferir autorización de simulación, exportación o P-172.

Riesgos principales pendientes de evidencia son precisión heredada de matrices float, topología de recortes, propagación entre documentos y coste en escenarios extremos. No se contrastó directamente el antecedente 7A. No hay prueba experimental nueva ni contradicción normativa que habilite cambiar 7B-12. La incompatibilidad de escritura de extensiones es una restricción concreta del prototipo.

## Estado final

Se repitieron las consultas de rama, HEAD, estado completo sin ignorados, diferencias preparadas y SHA-256 del índice. Coinciden con la base tras descontar exclusivamente `?? INFORME_ETAPA7D1.md`. Permanecen los 21 modificados y 42 sin seguimiento iniciales, ahora 43 sin seguimiento contando el informe. Las huellas SHA-256 por ruta de los 134 archivos preexistentes enumerados por `git ls-files --cached --others --exclude-standard` coinciden con las iniciales. El control no abarca el contenido de directorios ignorados. No se modificó configuración Git ni se realizaron operaciones de integración, restauración o limpieza.

Única entrega de 7D.1. Queda pendiente la revisión y autorización expresa del autor antes de iniciar 7D.2.
