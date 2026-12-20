# Enlace Nocturno Editor para Windows

## Etapa 4 · Biblioteca y colocación visual

Abrí `build\portable-etapa4\EnlaceNocturnoEditor.exe` o extraé el contenido completo
de `build\EnlaceNocturnoEditor-etapa4.zip` y ejecutá el mismo archivo.
Conservá las DLL y las subcarpetas junto al ejecutable. La escena y el
historial viven en memoria. Al cerrar se pierden las ediciones y al iniciar
se recupera la muestra original. Las capturas están en `build\etapa4`.

### Colocar recursos

1. Abrí **Biblioteca** desde la barra, el menú **Entidad** o **Ctrl+B**.
   Podés mover la ventana por su barra de título para despejar la jerarquía.
2. Filtrá por categoría o por parte del nombre. Elegí **Individual** para
   volver a seleccionar después de un clic válido, o **Continua** para
   crear una instancia por clic hasta pulsar **Esc**.
3. Elegí **Libre** para intersectar el plano horizontal a la altura Y indicada.
   **Cuadrícula** redondea X y Z al paso elegido (0,01 a 100 m) en ese plano.
   El paso es independiente de **Ajuste** en la barra de herramientas.
   **Superficie** toma el primer triángulo visible bajo el puntero.
4. Hacé clic en una miniatura y mové el cursor sobre el escenario.
   La malla verde y las coordenadas anticipan la posición del pivote.
   Confirmá con el botón izquierdo o cancelá con **Esc**. También podés
   arrastrar una miniatura al escenario y soltarla para crear una sola instancia.
5. Si aparece **Sin posición válida**, cambiá de vista o de destino.
   En vistas frontal y lateral los rayos son paralelos al plano XZ.
   Usá perspectiva o vista superior para los modos Libre y Cuadrícula.

Cada instancia aparece seleccionada en la raíz. **Ctrl+Z** y **Ctrl+Y**
en el editor deshacen y rehacen cada alta. El pivote puede quedar dentro
de otra malla. No hay desplazamiento a la base ni orientación automática.
Las superficies sirven para editar y no determinan transitabilidad.

### Administración en memoria

- **Archivo → Nueva escena** (Ctrl+N) y **Cargar escena de prueba** reemplazan
  la escena y reinician el historial. Si hay cambios se pide confirmación.
  Al salir no hay guardado ni recuperación.
- En **Entidad** o con clic derecho en la jerarquía, elegí **Crear** y
  una entidad vacía, cubo, esfera, cilindro o plano. Nacen en la raíz y en el
  origen con escala uno. Las coincidencias exactas pueden ocultarse entre sí.
- Usá F2 para renombrar, Ctrl+D para duplicar toda una rama, Supr para borrar
  y Ctrl+F para buscar por nombre. El filtro conserva los ancestros de cada
  coincidencia. Las operaciones estructurales se hacen de a una raíz por vez.
  Una copia conserva la posición y recibe UUID nuevos en toda la rama.
  El borrado con descendientes requiere confirmación.
- Arrastrá una fila al centro de otra para cambiar de padre, incluso si es
  una entidad vacía. Soltá sobre el fondo o elegí **Mover a la raíz** para
  separarla. Si la transformación necesaria no es representable, el editor
  explica el rechazo y conserva la escena.
- Ctrl alterna filas y Shift selecciona un rango. El inspector usa **—**
  para diferencias. Confirmar un eje modifica solo ese eje local en toda
  la selección. Los gizmos se habilitan para una sola entidad visible
  y desbloqueada. Las vacías se seleccionan en el árbol.
- **Visible** controla dibujo y selección con el ratón en el viewport.
  **Bloqueada** protege la edición directa. Una selección con bloqueo
  deshabilita los campos comunes. Los indicadores son por entidad, sin
  herencia. Mover al padre sigue afectando la matriz global de los hijos.
  Para borrar una rama hay que desbloquear todos sus miembros.
- Ctrl+Z y Ctrl+Y incluyen operaciones estructurales y ambos indicadores.
  Los cambios estructurales reconstruyen la jerarquía y limpian el filtro.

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
| Deshacer o rehacer una edición | Ctrl+Z o Ctrl+Y, también en el menú **Edición** |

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

Se usaron C++17, Qt 6.12.1 para MinGW x64, GCC 15.1.0, CMake 3.30.5 y
Ninja 1.12.1. El proyecto pide CMake 3.21 o superior y Qt 6.4 o superior con
Widgets, OpenGL, OpenGLWidgets y, para la prueba gráfica, Test.
El viewport solicita OpenGL de escritorio 3.3 Core, profundidad de 24 bits
y cuatro muestras si el controlador las admite.

Desde la raíz del repositorio, con CMake y Ninja disponibles, adaptá las dos
rutas al kit de Qt y su compilador. Este ejemplo usa el kit instalado de la
verificación local. Las asignaciones de entorno afectan solo a la sesión.

```powershell
$qt = 'C:\Qt\6.12.1\mingw_64'
$mingw = 'C:\Qt\Tools\mingw1510_64\bin'
$env:Path = "$mingw;$qt\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;$env:Path"
cmake -S . -B build/stage4 -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage4 --parallel 4
ctest --test-dir build/stage4 --output-on-failure
New-Item -ItemType Directory -Path build\etapa4 -Force
$env:EN_CAPTURE = "$PWD\build\etapa4"
& .\build\stage4\assets_test.exe
Remove-Item Env:EN_CAPTURE
& .\build\stage4\editor_test.exe build\etapa4\editor.png
& .\build\stage4\EnlaceNocturnoEditor.exe
```

La carpeta portable incluye las bibliotecas del kit. Estos comandos vuelven a generar la carpeta local de ejecución con el kit probado.

```powershell
New-Item -ItemType Directory -Path build\portable-etapa4 -Force
Copy-Item build\stage4\EnlaceNocturnoEditor.exe build\portable-etapa4\
windeployqt --release --compiler-runtime --no-translations --no-opengl-sw --no-system-d3d-compiler --no-system-dxc-compiler build\portable-etapa4\EnlaceNocturnoEditor.exe
Compress-Archive -Path build\portable-etapa4\* -DestinationPath build\EnlaceNocturnoEditor-etapa4.zip -Force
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

Resultados y límites en [INFORME_ETAPA3.md](INFORME_ETAPA3.md).

| Prueba | Cobertura comprobada |
|---|---|
| `scene_test` | Identidad, ámbito de catálogo, instancias, jerarquía y matrices heredadas |
| `manipulation_test` | Profundidad de las superficies en ambos órdenes, siluetas, recorte, transformaciones con padre, nueve ejes, solapamiento, ajuste positivo y negativo, proyección y zoom |
| `editor_test` | Ventana, ratón y teclado, contorno, selección y deselección, inspector en vivo, vistas, herramientas, cámara, ajuste durante el gesto, historial por UUID y comparación de fotogramas |
| `entities_test` | Creación, UUID, ramas, reparentado, rechazo de ciclos y cizallamiento, filtrado, selección múltiple, metadatos, confirmaciones e historial |
| `assets_test` | Biblioteca, filtros, colocación, superficies superpuestas, cancelación, arrastre, referencias, inspector e historial |

Las pruebas gráficas requieren un escritorio con OpenGL. La captura de
`editor_test` combina los paneles con el fotograma del viewport.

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
La jerarquía admite cambios y exige que el padre aparezca antes del hijo.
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
de la escena de muestra en CPU, sin índice espacial. Quedan pendientes P-03, P-04 y las capacidades gráficas por
destino.

El prototipo no define persistencia, importación, catálogo definitivo, ECS ni runtime.
La previsualización en Windows no demuestra compatibilidad con Dreamcast.
El registro de primitivas es provisional y vive en memoria. Los documentos oficiales conservan su estado.
