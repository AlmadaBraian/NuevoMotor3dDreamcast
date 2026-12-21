# Enlace Nocturno · Etapa 7C.1

**Edición visual de superficies para revisión del autor.** La barra de edición permite seleccionar apoyos, trazar polígonos, construir rampas y editar vértices en la vista 3D. La precisión numérica, las asociaciones y la generación desde entidades siguen disponibles desde el inspector.

[Distribución Release](build/EnlaceNocturnoEditor-etapa7C1.zip) · [Ejecutable junto a sus DLL](build/portable-etapa7C1/EnlaceNocturnoEditor.exe) · [Proyecto de ejemplo](build/portable-etapa7C1/Ejemplo7C1/project.json) · [Guía de verificación manual](PROTOTIPO.md#guía-de-verificación-manual-de-7c1) · [Parche aislado](cambios_etapa7C1.diff) · [SHA-256](resultados7C1/SHA256.txt)

![Escena de ejemplo con la cara del cubo seleccionada](resultados7C1/02-escenario.png)

## Alcance y decisiones de interfaz

| Necesidad | Implementación y comprobación |
|---|---|
| Dibujar sin entrar en un diálogo | Segunda barra superior. Clic para agregar, Retroceso para corregir, Esc para cancelar y Enter o doble clic para cerrar. Qt entrega el primer clic y el evento doble termina el contorno sin agregar otro punto. |
| Resolver capas y pendientes | El menú de coincidencias muestra nombre y UUID. Se calcula el rayo a partir de la vista y proyección inversas. El plano se obtiene del contorno evaluado en la escena, incluso con una entidad asociada. El menú Cota permite elegir altura, nivel o plano existente. |
| Huecos y exclusiones | Se exige un propietario seleccionado. La intersección en coordenadas globales se convierte al sistema local mediante la transformación inversa de 7C. Se conservan los vértices ajenos a la edición y los identificadores del propietario y las regiones existentes. |
| Rampa | Los dos clics iniciales fijan centros de borde usando Cota y Fin. El ancho es el doble de la distancia lateral horizontal al eje. El tercer clic abre una revisión de extremos XYZ y ancho total. Los cambios numéricos actualizan la previsualización. Aceptar publica un único apoyo plano con cuatro vértices. |
| Arrastre y ajuste | Vértices seleccionables a 8 píxeles lógicos. Soltar a menos de 2 píxeles del inicio se considera un clic. Con Ctrl+G se ajustan X y Z al intervalo del editor y se recalcula Y en el plano. Las operaciones inválidas dejan la definición original. Una edición confirmada pasa una vez por el historial. |
| Convivencia con la edición anterior | El modo espacial intercepta el botón izquierdo sin Alt. Conserva órbita, desplazamiento y zoom. Elegir un manipulador o colocar una entidad abandona el dibujo. En modo Entidades el inspector empieza en Nueva para generar desde la selección. En Seleccionar superficies permite editar la seleccionada. |
| Contraste | Se ampliaron las reglas oscuras de los diálogos de Qt para desplegables, editores de texto, listas, selección, etiquetas, foco y estados deshabilitados. Se mantienen los controles de precisión de 7C. |

Son decisiones provisionales de interfaz los radios en píxeles, los valores iniciales de 0 y 2 m, el uso de la altura inicial para el plano del tercer clic y la disposición en dos barras. La administración numérica sigue siendo modal durante su uso. El trazado se realiza directamente en el visor con el administrador cerrado. La confirmación de rampa llega después de los tres clics.

## Contratos y cambios

Se conservaron A-138 a A-142 y 7C-01 a 7C-06. Se reutilizan validación de geometría y representabilidad, evaluación de la jerarquía, identidad de elementos, gestión de dependencias y publicación recuperable. El modelo neutral, sus tolerancias, el almacenamiento v2 y la autorización de actualización v1 permanecen intactos. Ninguna herramienta añade conexiones de juego. No se implementaron navegación, cuadrícula táctica, personajes, ocupación, reservas, física, combate ni exportación.

La rama es `Interfaz_grafica`, con HEAD `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. Se tomó una base de comparación antes de editar. La diferencia contra HEAD incluye trabajo previo de 7B y 7C. El parche entregado compara los once archivos siguientes con su estado inicial local.

- `src/editor/Sketch.cpp` implementa las herramientas, la proyección, el dibujo y las operaciones sobre copias. `Viewport.h` y `Viewport.cpp` integran eventos, cámara y representación.
- `MainWindow.h`, `MainWindow.cpp`, `Entities.cpp` y `Surfaces.cpp` en el mismo directorio integran la barra, el inspector y el historial. `Style.h` extiende el contraste.
- `CMakeLists.txt` registra la fuente y la nueva suite `tests/SketchTest.cpp`. `PROTOTIPO.md` incorpora la guía.

El informe, las capturas, los registros, la distribución y el ejemplo se entregan por separado. Se conservaron las distribuciones anteriores. Se comprobó el parche mediante `git apply --reverse --check` y se ejecutó `git diff --check` sin errores. No se hizo commit ni push.

## Ejemplo y verificación gráfica en Windows

La prueba creó dos rectángulos a 0 y 2 metros de altura. Se verificó en el JSON publicado que los extremos de la rampa coinciden con los bordes X = −1 y X = 1 para Z entre −0,75 y 0,75. La plataforma inferior tiene un hueco. La rampa contiene una exclusión. El cubo usa la primitiva incorporada con un apoyo generado por cara. No se necesitan recursos externos.

| Captura de la aplicación | Revisión visual |
|---|---|
| [Previsualización de rampa](resultados7C1/01-rampa-visor.png) | Contorno amarillo, nodos y ancho provisional de 2 m. En la confirmación numérica se cambió a 1,5 m. |
| [Escena en perspectiva](resultados7C1/02-escenario-visor.png) | Apoyos turquesa, hueco rosa, exclusión naranja y manejadores amarillos sobre el cubo. |
| [Inspector](resultados7C1/03-inspector.png) | Fondo oscuro, selección azul, texto claro y borde de foco. Eliminar nivel y Usar cota aparecen deshabilitados al no haber nivel. |
| [Lista de superficies](resultados7C1/04-lista.png) | Nombres y UUID legibles sobre fondo oscuro con fila activa diferenciada. |
| [Contorno inválido](resultados7C1/05-conflicto-visor.png) | El cruce y el diagnóstico aparecen en rojo. La escena no recibe el polígono. |

Se inspeccionaron visualmente capturas reales obtenidas con Qt en Windows durante una sesión automatizada. Las ventanas se ejercitaron mediante eventos Qt y las imágenes del visor se obtuvieron también del framebuffer. No se realizó una sesión manual independiente con ratón físico ni se probaron todas las escalas de pantalla, temas del sistema o configuraciones de varios monitores.

## Pruebas automatizadas

**17 suites distintas con resultado satisfactorio entre dos ejecuciones Release.** Se usó Qt 6.12.1 MinGW x64, CMake y Ninja, con las pruebas de interfaz sobre el escritorio gráfico de Windows.

1. En la [primera ejecución completa](resultados7C1/ctest.txt) se lanzaron las 16 suites anteriores y sketch. Pasaron 15. La prueba de selección intentó arrastrar una esquina sobre un hueco, operación rechazada correctamente por la validación. Se cambió el vértice usado para aislar la selección entre capas. También se detectó y corrigió la apertura del inspector sobre una superficie anterior al regresar al modo Entidades. La suite entities agotó su plazo de 45 s.
2. La [repetición final](resultados7C1/validacion.txt) usó el archivo de pruebas generado por CMake en una carpeta de resultados independiente. Pasaron 16 de 16 en 160,85 s, incluidas sketch y entities. Esta última tardó 31,65 s sin ampliar su plazo. Solo se excluyó de la repetición process_integrity, ya en curso en la primera ejecución, que pasó en 196,36 s. Su ejecutable no cambió. Los tiempos de ambas corridas se solapan.
3. La [ejecución con capturas](resultados7C1/ejemplo.txt) creó y reabrió el ejemplo. Además se abrió una [copia del ejemplo anterior de 7C](resultados7C1/compatibilidad.txt) y se compararon las huellas SHA-256 antes y después.

La suite sketch automatiza eventos de clic, doble clic, movimiento, teclado, arrastre y selección en menú. Comprueba polígonos convexos, cóncavos y cruzados, retroceso, cancelación, ajuste, arrastre rechazado y válido, identidad tras deshacer y rehacer, hueco, exclusión inclinada, edición de regiones y superposición. Comprueba también el ancho de rampa, vértices locales del cubo, giro de cámara, retorno a Mover, guardado y reapertura. Las suites existentes cubren las transformaciones, selección de entidades, importación, validación, escenas mixtas y recuperación.

Para reproducir en un entorno con el compilador y Qt en PATH, desde la raíz del proyecto ejecutá lo siguiente.

```powershell
cmake -S . -B build/stage7C1 -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64 -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage7C1 --parallel 4
ctest --test-dir build/stage7C1 -C Release --output-on-failure
```

La distribución contiene 27 archivos y ocupa 17 223 481 bytes comprimida. Se verificó la integridad del ZIP y la igualdad del ejecutable portable con el binario Release. Queda pendiente probarlo en otra máquina sin el entorno de desarrollo.

## Límites para la revisión del autor

- Los planos seleccionados como referencia de altura se prolongan fuera del perímetro. La herramienta no garantiza que el extremo se encuentre sobre una zona utilizable. Conviene comprobar la alineación en vista superior y oblicua.
- Una pendiente vista de canto puede resultar difícil de seleccionar. Girá la cámara antes de editar. El ajuste espacial opera en X y Z globales. Una operación incompatible se rechaza sin encajarla por fuerza.
- El modo numérico mantiene la edición de polígonos por vértices después de confirmar. La rampa pierde los parámetros de construcción al publicarse como superficie ordinaria. Para posteriores cambios se editan sus vértices.
- Quedan para la comprobación interactiva el tacto del arrastre, la elección de niveles y superficies de referencia, la legibilidad con la configuración del autor y el flujo de actualización de copias v1 desde los diálogos.

**La aceptación de 7C.1 queda pendiente de la revisión y aprobación expresa del autor. No se inició 7D.**
