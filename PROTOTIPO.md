# Enlace Nocturno Editor para Windows

## Etapa 2 · Manipulación visual de entidades

Abrí `build\portable\EnlaceNocturnoEditor.exe` o extraé el contenido completo
de `build\EnlaceNocturnoEditor-etapa2.zip` y ejecutá el mismo archivo.
Conservá las DLL y las subcarpetas junto al ejecutable. La escena y el
historial viven en memoria. Al cerrar se pierden las ediciones y al iniciar
se recupera la muestra original. La captura está en `build\etapa2.png`.

### Controles

| Acción | Control |
|---|---|
| Seleccionar | Clic izquierdo sobre la geometría o en la jerarquía |
| Deseleccionar | Clic izquierdo en el fondo del viewport |
| Trasladar, rotar o escalar | Elegí **Mover**, **Rotar** o **Escalar** y arrastrá una flecha, un aro o un extremo cuadrado con el botón izquierdo |
| Cambiar proyección | Desplegable **Vista 3D** o menú **Vista** |
| Orbitar | Alt + arrastre izquierdo |
| Desplazar la cámara | Arrastre derecho o central |
| Acercar y alejar | Rueda del ratón |
| Encuadrar la selección | F, doble clic en la jerarquía o **Encuadrar** |
| Restablecer la cámara | Ctrl+0 o **Vista inicial** |
| Mostrar u ocultar cuadrícula y ejes | Menú **Vista** o barra de herramientas |
| Alternar el ajuste de traslación | **Ajuste** o Ctrl+G, incluso durante el arrastre |
| Configurar el intervalo | Campo en metros situado junto a **Ajuste** |
| Confirmar un número | Intro, cambio de foco o flechas del control |
| Deshacer o rehacer una transformación | Ctrl+Z o Ctrl+Y, también en el menú **Edición** |

### Recorrido de prueba

1. Hacé clic en **Esfera**. El contorno, la fila y los nueve campos locales
   identifican la misma instancia. Un clic en el fondo quita la selección y
   desactiva los campos. El manipulador tiene prioridad sobre la malla.
2. Seleccioná **Cubo**, elegí **Mover** y arrastrá la flecha roja. El eje X
   es rojo, Y es verde y Z es azul. El eje activo se resalta en amarillo.
   Probá **Ajuste** a 0,50 m y alterná Ctrl+G sin soltar el botón.
3. Soltá y probá Ctrl+Z seguido de Ctrl+Y. Todo el recorrido ocupa una
   entrada. Cada valor confirmado del inspector también se puede deshacer.
   Cambiar de selección conserva el historial. Una nueva edición tras
   deshacer descarta la rama de rehacer.
4. Cambiá el giro y la escala de **Pedestal**. **Cubo superior** hereda ambos
   cambios y conserva sus campos locales. Mové después **Cubo superior**.
   El desplazamiento sigue la cuadrícula global y el inspector muestra la
   conversión al espacio del padre. **Cubo** y **Cubo superior** comparten
   malla y mantienen transformaciones independientes.
5. Probá **Superior**, **Frontal** y **Lateral**. Son vistas ortográficas
   desde +Y, +Z y +X. Un botón circular con una letra representa un eje
   visto de punta o superpuesto a otro. Arrastralo verticalmente. Para
   un aro visto de canto, arrastrá a lo largo de la línea. En una vista
   ortográfica el desplazamiento en profundidad se aprecia mejor cambiando
   de vista. Orbitar vuelve a **Perspectiva** desde la orientación actual.

La cámara de edición es independiente de la escena. El botón que inicia
un gesto mantiene el control hasta soltarlo. La rueda y los atajos de
encuadre y restablecimiento quedan inactivos durante el arrastre.
Al perder la captura del ratón se finaliza el gesto con el último valor.

## Compilación en PowerShell

Se usaron C++17, Qt Base 6.8.3 para MinGW x64, MinGW 13.1, CMake 4.0.3 y
Ninja 1.13.0. El proyecto pide CMake 3.21 o superior y Qt 6.4 o superior con
Widgets, OpenGL, OpenGLWidgets y, para la prueba gráfica, Test.
El viewport solicita OpenGL de escritorio 3.3 Core, profundidad de 24 bits
y cuatro muestras si el controlador las admite.

Desde la raíz del repositorio, con CMake y Ninja disponibles, adaptá las dos
rutas al kit de Qt y su compilador. Este ejemplo usa el kit temporal de la
verificación local. Las asignaciones de entorno afectan solo a la sesión.

```powershell
$qt = Join-Path $env:TEMP 'EnlaceQt683'
$mingw = Join-Path $qt 'Tools\mingw1310_64\bin'
$env:Path = "$mingw;$qt\bin;C:\DreamSDK\mingw64\bin;$env:Path"
cmake -S . -B build/windows -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/windows --parallel 4
ctest --test-dir build/windows --output-on-failure
& .\build\windows\editor_test.exe build\etapa2.png
& .\build\windows\EnlaceNocturnoEditor.exe
```

En este equipo se usaron únicamente CMake y Ninja de `C:\DreamSDK\mingw64\bin`.
Podés reemplazar esa ruta por las de instalaciones independientes.
El contenido de `%TEMP%` puede desaparecer. La carpeta portable incluye sus
bibliotecas y se ejecuta sin el kit de desarrollo.

Estos comandos vuelven a generar la carpeta local de ejecución con el kit probado.

```powershell
New-Item -ItemType Directory -Path build\portable -Force
Copy-Item build\windows\EnlaceNocturnoEditor.exe build\portable\
windeployqt --release --compiler-runtime --no-translations --no-opengl-sw --no-system-d3d-compiler --no-system-dxc-compiler build\portable\EnlaceNocturnoEditor.exe
Compress-Archive -Path build\portable\* -DestinationPath build\EnlaceNocturnoEditor-etapa2.zip -Force
```

Para compilar **solo el modelo**, basta un compilador C++17, CMake y Ninja.
Esta configuración omite la búsqueda de Qt, la ventana y el renderer.

```powershell
cmake -S . -B build/scene -G Ninja -DEN_BUILD_EDITOR=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build/scene
ctest --test-dir build/scene --output-on-failure
```

## Separación de responsabilidades

- `en_scene` contiene la escena, entidades, referencias tipadas de malla y
  transformaciones obligatorias. Usa solo la biblioteca estándar. Cada malla
  se identifica por el UUID del catálogo de prueba y el UUID del recurso.
  Los UUID de la muestra son constantes. El nombre, la fila y la posición
  en el buffer no identifican recursos ni entidades.
- `en_editor` contiene la ventana Qt Widgets, la selección por UUID, la
  cámara de edición, la cuadrícula y el historial. `MainWindow` aplica
  los cambios a la escena, sincroniza los controles con las señales
  bloqueadas y registra la transformación local anterior y posterior
  en `QUndoStack`. Los avances de un arrastre actualizan la escena en vivo.
  Solo se registra el resultado final si hubo un cambio.
- `Viewport` lee la escena y emite solicitudes de selección, avances y fin
  de gesto. Es dueño del contexto, los shaders y los buffers. `Geometry`
  conserva los triángulos de las primitivas que se suben a OpenGL. Para
  seleccionar, transforma el segmento entre los planos de recorte al
  espacio de cada instancia y compara el primer impacto frontal. Las guías
  y el contorno quedan fuera de esa prueba.
- `Manipulator` proyecta los ejes y aros en píxeles lógicos y comparte los
  mismos trazos entre el dibujo y la detección del ratón. Al pulsar fija
  la referencia de arrastre. La longitud nominal de flechas y tiradores
  es de 94 píxeles y el radio de referencia de los aros es de 78 píxeles.

## Verificación en Windows

Se verificó una compilación Release limpia en Windows x64 con OpenGL 3.3
en una NVIDIA GeForce RTX 3060 Ti y controlador 566.36. Pasaron las tres
pruebas de CTest. También pasó la prueba gráfica con
`QT_SCALE_FACTOR=1.25` y la prueba de escena compilada sin editor.

| Prueba | Cobertura comprobada |
|---|---|
| `scene_test` | Identidad, ámbito de catálogo, instancias, jerarquía y matrices heredadas |
| `manipulation_test` | Profundidad de las superficies en ambos órdenes, siluetas, recorte, transformaciones con padre, nueve ejes, solapamiento, ajuste positivo y negativo, proyección y zoom |
| `editor_test` | Ventana, ratón y teclado, contorno, selección y deselección, inspector en vivo, vistas, herramientas, cámara, ajuste durante el gesto, historial por UUID y comparación de fotogramas |

La prueba gráfica requiere un escritorio con OpenGL. Para obtener la
captura, toma los paneles de la ventana y el fotograma del propio viewport
con sus guías superpuestas. Se extrajo el ZIP, se cotejaron sus 19 archivos
con la carpeta portable y se verificó el arranque de la escena con el kit
fuera del PATH. Las DLL de Qt y MinGW se cargaron desde la copia extraída.
La ventana respondió al cierre normal y el proceso terminó con código 0.
La comprobación se realizó en el mismo equipo de desarrollo.

### Archivos de la etapa

| Archivos | Cambio |
|---|---|
| `CMakeLists.txt` | Incorporación de `Manipulator`, procesamiento de señales Qt en `en_editor` y registro de la nueva prueba |
| `src/editor/EditorCamera.h` y `.cpp` | Vistas ortográficas, perspectiva y transición al orbitar |
| `src/editor/Geometry.h` y `.cpp` | Datos compartidos por dibujo y selección por profundidad |
| `src/editor/Manipulator.h` y `.cpp` | Archivos nuevos con proyección, detección de ejes y cálculos de transformación |
| `src/editor/Viewport.h` y `.cpp` | Gestos, guías, visualización y comunicación con la ventana |
| `src/editor/MainWindow.h` y `.cpp` | Controles, selección, inspector e historial |
| `tests/EditorTest.cpp` | Adaptación de la órbita a Alt, ampliación de las pruebas de ventana y captura |
| `tests/ManipulationTest.cpp` | Nueva prueba de geometría, cámara y manipuladores |
| `PROTOTIPO.md` | Uso, compilación, verificación y decisiones de esta etapa |

Los archivos de `src/scene` y `tests/SceneTest.cpp` se conservaron sin cambios.

## Alcance de las decisiones

Se usa la convención de A-16, con X a la derecha, Y hacia arriba, Z de
profundidad, metros y sistema diestro. La cuadrícula de edición está en XZ
en perspectiva y superior, en XY en frontal y en YZ en lateral. Al iniciar,
la celda mide un metro y el ajuste está desactivado. Al activarlo, la celda
adopta el intervalo configurado entre 0,01 y 100 m. Ocultar la guía conserva
el ajuste. La cuadrícula es finita y se atenúa hacia los bordes. Su intervalo
y estado pertenecen al editor y carecen de significado táctico.

Para este ensayo se usa un origen local fijo, ángulos Euler en grados,
vectores columna y matrices por filas. El cálculo local es
`T × Rz × Ry × Rx × S`. El global es `globalPadre × local`.
La jerarquía es fija y exige que el padre aparezca antes del hijo.
**Mover** opera en ejes globales. El ajuste redondea la coordenada mundial
del pivote en el eje arrastrado al múltiplo más próximo y convierte el
desplazamiento con la inversa del padre. **Rotar** cambia un campo Euler
local por aro y **Escalar** actúa en los ejes locales de la entidad.
El ajuste afecta solo a la traslación con el manipulador. El inspector
muestra dos decimales y el modelo conserva valores de coma flotante.
Posiciones y ángulos se acotan a ±9999 y la escala positiva a 0,01–100.

Son convenciones provisionales del ensayo. Separar visualmente los aros
cerca de ±90° de rotación Y permite elegir los campos X y Z, pero se
mantienen las singularidades de Euler. La selección recorre los triángulos
de la escena de muestra en CPU, sin índice espacial. La jerarquía sigue
fija. Quedan pendientes P-03, el reparentado y las capacidades gráficas por
destino.

El prototipo no define persistencia, importación, catálogo, ECS ni runtime.
La previsualización en Windows no demuestra compatibilidad con Dreamcast.
Los editores especializados y la biblioteca de recursos quedan fuera de
esta ventana y de este ensayo. Los documentos oficiales conservan su estado.
