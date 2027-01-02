# CON-2.1 · Guía de validación local

La primera entrega CON-2 fue aceptada con 38/38 comprobaciones manuales. El autor validó 25/34 comprobaciones de CON-2.1 y señaló nueve observaciones. Véase [Fix1](CON2_1_FIX1.md). El [cierre con Fix1](CIERRE_CON2.md) mantiene A-148 parcial.

## Inicio

1. Extraer el ZIP completo en una carpeta con escritura. Ejecutar EnlaceNocturnoEditor.exe y elegir Archivo → Abrir proyecto. Abrir Taller/project.json.
2. En el taller hay figuras de formato 1 y una plataforma hexagonal de formato 2. Para cambiar de escenario usar el gestor de escenas de Archivo. Guardar una copia de la carpeta extraída si se quiere repetir el recorrido sin cambios.
3. Las capturas del visor están en Capturas. Para identificar mejor cada contacto, usar la vista superior o lateral y encuadrar la selección. Al superponerse las rampas conviene cambiar el ángulo.

## Construcción sobre caras

Seleccionar el patio, la plataforma o una cara lateral de un prisma. Elegir Construcción → Dibujar sobre cara y hacer clic en una cara plana. Marcar dos esquinas con el ratón, revisar el contorno, elegir el perfil y ajustar las medidas en el inspector. Esc cancela el trazado. La herramienta usa un plano temporal y crea una entidad independiente. Modificar la figura de referencia después no arrastra la nueva.

Con Anclar activo, el puntero ofrece ajustes visuales a vértices, puntos medios y bordes de la cara. La dirección local Y de la figura nueva sigue la normal de la cara. Para extruir más tarde elegir Editar pieza y materiales, tipo Extrusión / prisma. Una dirección local 0, 1, 0 crece sobre esa normal. La posición y orientación resultantes son transformaciones del editor. No certifican por sí solas un contacto exacto.

## Edición independiente

En Construcción → Edición geométrica, probar primero Cancelar y después aceptar Convertir a geometría editable en una figura paramétrica. La conversión mantiene identidad, transformación, jerarquía, acabados, UV compatibles y parámetros de origen. Las modificaciones posteriores usan los bucles editados. Los parámetros de origen quedan como antecedente y no regeneran la forma.

- Vértices y Bordes permiten seleccionar con clic o arrastre. Ctrl+clic suma o quita elementos. Enter abre los ajustes de la selección múltiple. El desplazamiento gráfico se proyecta al plano de la vista. Los desplazamientos numéricos usan ejes locales.
- Rotar y Escalar usan el centro de los vértices seleccionados. Probar una tapa completa para conservar la planitud de las paredes. Usar Alinear sobre una selección compatible. Para dividir un borde insertar su punto medio. Fusionar requiere dos vértices vecinos.
- En Caras, seleccionar la tapa plana de un prisma y elegir Extruir cara con distancia positiva. El contorno propuesto aparece en amarillo. Comprobar deshacer y rehacer. Eliminar cara puede abrir el volumen. Volver a Objeto o pulsar Esc para salir.
- Las caras conservan bucles de autoría independientes de los triángulos de dibujo. Las UV se guardan por esquina y los lados nuevos usan el acabado lateral. La herramienta rechaza, entre otros casos, puntos duplicados, contornos cruzados, caras fuera de plano, aristas mal orientadas y volúmenes cerrados invertidos.
- Probar un prisma con apoyo superior generado. Al cambiar la tapa, revisar el aviso antes de actualizar el apoyo y sus regiones. Se protege el trabajo manual. Si se pierde la tapa y existen restricciones, se rechaza el cambio hasta resolver la asociación.

## Ajuste, anclaje y tránsito

Para probar Construcción → Anclar por puntos, elegir dos figuras raíz sin descendientes. Seleccionar primero el origen y después el destino. Se ofrecen vértices, mitades y cuartos de bordes representables y centros exactos de paralelogramos. El radio en pantalla solo decide qué punto se elige. A-149 comprueba la posición construida del punto antes de aplicar la traslación. La operación advierte del posible cambio de contactos y no traslada al destino.

La coincidencia de un punto no implica contacto de área, enlace permanente ni permiso de tránsito. Para ajustar bordes de apoyos usar Anclar con el manipulador de traslación. El ajuste oblicuo requiere extremos compatibles y certificación del segmento. Para comprobar movilidad abrir la cuadrícula táctica, revisar conexiones, probar los dos modos y ejecutar el juego. Mantener el origen y perfil al comparar las escenas.

## Escenarios de movimiento

En las escenas 01 a 07 probar desde la izquierda hacia la derecha y volver. Las comprobaciones automatizadas usan radio 0,2 m, altura 1,7 m, pendiente máxima 45°, inicio X = -0,875 y Z = 0,5. En el modo táctico comparar las casillas de índices (-1, 0) y (0, 0). En 01 y 02 comprobar también (4, 0) y el regreso. El escenario contiene apoyos manuales explícitos, sin subdividir el suelo.

| Escena | Resultado esperado |
| --- | --- |
| Taller de figuras | Editar la plataforma convertida y usar como referencia las caras compatibles. |
| 01 · Entrada interior | El suelo se prolonga debajo de la rampa. Ascender por el borde interior y alcanzar el descanso. |
| 02 · Salida interior compatible | El extremo superior toca el interior de otra pendiente que queda por debajo de la rampa en el solapamiento. Comprobar los dos sentidos. |
| 03 · Altura insuficiente | El contacto existe. La plataforma horizontal sobresale sobre la rampa y el paso queda bloqueado por altura libre. |
| 04 · Contacto parcial | Dos anchos distintos comparten solo un tramo. Evitar los extremos con la huella. |
| 05 · Tres apoyos | La primera rampa inferior comparte el borde. Se conserva el recorrido entre suelos. |
| 06 · Cuatro apoyos | Se añade una segunda rampa inferior. La continuidad previa se conserva. No se concede acceso automático debajo de otro piso. |
| 07 · Exclusión | La restricción sobre el acceso impide el cruce en la franja central. |

## Diagnóstico y límites

El caso se reconstruyó con medidas conocidas porque no se recibió una captura accesible. La reproducción inicial devolvió cero uniones tácticas y «Espacio vertical sin certificar». La búsqueda anterior solo comparaba perímetros. Además, el filtro de altura podía incluir un suelo inferior como interferencia y la exploración rechazaba un segundo vecino como ambiguo.

El cálculo actual recorta intervalos positivos de un borde contra el contorno y los recortes del otro apoyo. Comprueba alturas afines, extremos, interior, huella barrida, perfil, pendiente y altura libre. Las ramas concurrentes se evalúan por pares. Una rama que cubre por arriba al personaje sigue siendo un obstáculo. Los apoyos conservan sus identidades. El resultado geométrico y las rutas se vuelven a derivar al abrir.

- Los contactos interiores necesitan planos y contornos evaluables con evidencia exacta. Las proyecciones inciertas, las huellas que alcanzan esquinas o restricciones y los casos ambiguos pueden quedar bloqueados. Una rampa bajo una plataforma demasiado baja no obtiene paso por mera coincidencia.
- Se admiten caras poligonales planas de figuras de construcción. Las superficies curvas completas no sirven como plano. En perfiles de revolución se trabaja con las tapas y las facetas planas disponibles. El trazado inicial es rectangular. La selección del perfil definitivo y las medidas se hace en el inspector.
- La selección directa usa proyección en pantalla. En vistas con elementos superpuestos conviene cambiar de ángulo. El inspector general puede mostrar la primitiva base Cubo. La definición geométrica y sus acabados se editan en Construcción.
- Hay validación por cara y de conectividad local. No hay una comprobación general de todas las auto-intersecciones entre caras distantes, operaciones booleanas, recortes complejos, segmentación avanzada ni edición UV avanzada. No se ofrece regeneración paramétrica automática después de convertir.
- Primera conversión en un proyecto sin formato 2. Al guardar, cancelar conserva el original. Aceptar produce una copia hermana v5. El editor de la primera entrega rechaza el componente de formato 2. Usar el original con ese editor. El taller distribuido ya contiene ambos formatos, por lo que se guarda en el propio proyecto.

## Trazabilidad

Base Git f4416e8e892117d9bcaf2f63d031696c524db6c4 en Interfaz_grafica, más el trabajo local de CON-2 aceptado por el autor. Se preserva el portable de referencia con SHA-256 27a5a244d7ebcd406ca5d7e839f3f8dc7b22210e30b4db04d8b140157fe2db06.

Las pruebas figures, figure_store y figure_ui amplían la cobertura anterior. geometry_ui comprueba selección gráfica, planos en cuatro orientaciones, cancelación y copia de formato 2, anclaje y actualización del apoyo con historial. interior cubre contactos interiores, oblicuos, parciales y múltiples, restricciones y recorridos. Las escenas se generaron mediante la API del editor y se verificaron al reabrir el proyecto distribuido.

## Verificación local del 31/12/2026

| Configuración Release | CON-2 aceptada | CON-2.1 |
| --- | --- | --- |
| Windows x64 con editor | 52/52 | 54/54 en 548,53 s |
| Sin editor | 12/12 | 13/13 en 3,33 s |

La primera ejecución con editor detectó que el reconocimiento de bordes interiores suprimía el diagnóstico de superposición coplanar. Se excluyeron las coincidencias de área de esa clasificación. Una ejecución aislada de profile_slope agotó 90 s, otra en el escritorio pasó en 18,17 s y la suite completa corregida pasó esa prueba en 6,50 s. Se conservaron las expectativas y los límites de tiempo.

Reproducir con CMake, Ninja, MinGW 15.1 y Qt 6.12.1. Configurar dos directorios con CMAKE_BUILD_TYPE=Release y EN_BUILD_EDITOR=ON u OFF. Ejecutar cmake --build en cada uno y después ctest --test-dir DIRECTORIO -C Release --output-on-failure. Para verificar las escenas ejecutar geometry_ui_test.exe con la ruta absoluta a la carpeta Taller extraída.

Entrega local build/EnlaceNocturno-CON2.1-Windows-x64.zip de 19 683 939 bytes. SHA-256 eab8c6988995062c226f60b44611b7cf3c3bea64265456da2a062fa6496324d0. Los 45 archivos extraídos se compararon por SHA-256 con sus originales. El ejecutable extraído completó --verificar-persistencia-v4 con PATH limitado a Windows y System32. La prueba gráfica final abrió el taller extraído y verificó los siete escenarios de movimiento. Se usó el mismo equipo de desarrollo. No se verificó otra instalación de Windows ni Dreamcast. Validación manual registrada en Fix1.
