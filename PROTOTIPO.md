# Enlace Nocturno Editor para Windows

## Etapa 7C.1 · Edición visual de superficies

**7C y 7C.1 aceptadas funcionalmente por el autor.** El autor confirmó 14/14 pruebas manuales satisfactorias de 7C.1. El [informe de cierre](INFORME_CIERRE_ETAPA7C.md) documenta también el resultado de [CTest en Release](resultadosCierre7C/ctest.txt). Pasaron las 17 suites en una sola ejecución de 170,26 s, sin exclusiones.

Para ajustar una forma existente, arrastrá sus vértices sobre el plano de apoyo. Mover la superficie completa, en especial para cambiar su altura, queda como [mejora futura P-172](docs/TECHNICAL_DECISIONS.md#edición-futura-de-superficies-completas). 7D sigue sin iniciar.

Extraé el [ZIP portable](build/EnlaceNocturnoEditor-etapa7C1.zip) en una carpeta nueva de Windows x64 con permiso de escritura. Iniciá [EnlaceNocturnoEditor.exe](build/portable-etapa7C1/EnlaceNocturnoEditor.exe) con sus DLL contiguas. Requiere OpenGL 3.3. Desde **Archivo → Abrir proyecto** elegí `Ejemplo7C1/project.json`. Trabajá sobre una copia. La escena **Dos plataformas** incluye un cubo con apoyo generado, un hueco, una exclusión y una rampa entre las plataformas.

### Guía de verificación manual de 7C.1

1. **Elegir el plano.** Usá la vista Superior. En la segunda barra superior abrí **Cota**. Elegí una altura en metros, un nivel o el plano de una superficie. El menú **Fin** controla el segundo extremo de la rampa. Los planos se prolongan para permitir dibujar más allá del borde. Verificá la alineación en perspectiva.
2. **Dibujar una superficie.** Agregá vértices con clic izquierdo. El ratón previsualiza el segmento y una línea discontinua anticipa el cierre. Retroceso retira el último punto. Enter cierra el contorno. También podés hacer doble clic en el último vértice. No repitas el primero. Probá una forma en L y luego una cruzada. La segunda debe mostrar un error y permitir corregirla o cancelar con Esc.
3. **Seleccionar y editar.** Pulsá **Seleccionar superficies** y hacé clic dentro del contorno. Si hay varias capas, elegí por nombre y UUID. Arrastrá un vértice marcado y pulsá Esc antes de soltar para cancelar. Repetí con **Ajuste** (Ctrl+G) y soltá. Comprobá que una sola acción de deshacer restaure la forma y que rehacer conserve el UUID. Para precisión adicional usá **Superficies y niveles…** en el inspector.
4. **Dibujar regiones.** Seleccioná la rampa y elegí **Dibujar hueco** o **Dibujar exclusión**. Dibujá una región pequeña interior que no toque otra. Verificá desde una vista oblicua que los puntos sigan la inclinación. Probá arrastrar un vértice fuera del apoyo. El conflicto debe verse en rojo y la forma confirmada debe mantenerse al soltar.
5. **Construir una rampa.** En **Cota** y **Fin** elegí dos alturas diferentes o dos apoyos. Pulsá **Dibujar rampa**. Marcá los centros de los bordes inicial y final. Alejá el puntero lateralmente del eje para definir el semiancho y hacé el tercer clic. Revisá los extremos XYZ y el ancho total en metros. Podés editar esos valores antes de aceptar o cancelar. Se crea un único polígono inclinado.
6. **Alternar herramientas.** Durante el dibujo probá Alt + izquierdo para orbitar, botón central o derecho para desplazar y rueda para zoom. Volvé a **Entidades** o elegí Mover, Rotar o Escalar para usar los manipuladores. Cambiar de herramienta descarta el trazado provisional. La edición numérica y la administración de niveles se realizan por separado del dibujo.
7. **Contraste y guardado.** Comprobá texto, listas desplegables, selección, foco y controles deshabilitados. Guardá con Ctrl+S y volvé a abrir la escena. Usá una copia de 6E para probar la actualización v1 voluntaria según la guía de 7C. No hay cambio de formato en 7C.1.

Consultá el [informe de 7C.1](INFORME_ETAPA7C1.md) para ver pruebas, capturas y limitaciones. Las guías siguientes corresponden a entregas anteriores.

## Verificación manual de 7C

Extraé el [ZIP completo de 7C](build/EnlaceNocturnoEditor-etapa7C.zip) en una carpeta local nueva con permiso de escritura. Abrí [EnlaceNocturnoEditor.exe](build/portable-etapa7C/EnlaceNocturnoEditor.exe). Requiere Windows x64 y OpenGL 3.3. Usá copias de los proyectos para las pruebas. El ensayo sin proyecto es temporal.

### Explorar el ejemplo

1. En **Archivo → Abrir proyecto** elegí `Ejemplo7C/project.json`. Con Ctrl+O buscá **Puente y calle**, v2. La escena contiene exclusivamente definiciones espaciales. Deben verse tres apoyos a −2, 1 y 4 m y una rampa.
2. Desde arriba, usá **Shift+clic** sobre el cruce. Elegí por nombre y UUID. Las superficies se dibujan en turquesa, el hueco en rosa y la exclusión en naranja. El menú considera el contorno exterior para permitir editar incluso desde el hueco.
3. En **Superficies y niveles…** elegí Nivel 2 y **Aislar / todos**. Debe quedar el contorno del puente con su exclusión. Repetí con el mismo nivel para volver. El filtro afecta a los apoyos del visor. Editar la cota del nivel conserva la geometría existente.

### Crear, validar y guardar

1. Con Ctrl+clic en el visor iniciá un rectángulo en Y=0, o elegí **Nueva** desde el inspector. Escribí el nombre y un vértice por línea en metros, con punto decimal. Para probar un contorno cóncavo usá este ejemplo sin repetir el primer punto.

   ```text
   -3 6 -2
   3 6 -2
   3 6 2
   0 6 1
   -3 6 2
   ```

2. Usá **+ Hueco** e ingresá las siguientes tres líneas. Previsualizá en amarillo y confirmá. Para probar una exclusión repetí con **+ Exclusión** en el lado opuesto cambiando el signo de las X.

   ```text
   -2 6 -1
   -1 6 -1
   -1 6 0
   ```

3. Mové un punto fuera del plano o repetí dos vértices. La operación debe mostrar un diagnóstico sin publicar la edición. Cancelá. Verificá deshacer y rehacer, guardá con Ctrl+S, cerrá y reabrí en otra ejecución. Compará UUID y coordenadas.
4. Para crear un nivel elegí **Sin nivel → Nivel + / editar**. Es una operación independiente. Volvé a abrir el panel y asignalo a un apoyo. **Usar cota** solo coloca un contorno nuevo. Eliminar un nivel pide confirmación y conserva entidades y superficies.

### Generación y dependencias

1. En una escena de prueba seleccioná el cubo en el visor. Abrí **Superficies y niveles… → Nueva → Generar cara**. Cancelá y comprobá que no apareció un apoyo. Repetí y confirmá. Mové, girá y escalá la entidad, también bajo un padre. Compará los vértices locales antes y después.
2. Editá una esquina y confirmá. Volvé a elegir el mismo apoyo y método. Revisá la advertencia de regeneración, cancelá y luego repetí confirmando. El UUID debe mantenerse. Probá **Aproximar caja** sobre la esfera. La caja puede incluir espacios vacíos.
3. Asociá también una superficie manual. **Desactivar** debe enumerar solo las generadas de la entidad. Cancelá o deshacé la eliminación. Duplicá la rama y comprobá UUID distintos. Al eliminar la entidad probá por separado cancelar, desvincular, reasociar y eliminar, deshaciendo entre ensayos. Al cambiar de marco deben mantenerse las posiciones globales y el nivel.
4. Confirmá la edición del apoyo antes de cambiar de superficie o administrar niveles. Los cambios sin confirmar pertenecen al borrador. El historial de edición se conserva durante la sesión de escena.

### Compatibilidad y recuperación

En una copia completa de un proyecto 6E abrí una escena v1 y guardá una edición de nombre o transformación. Verificá que siga en v1. Agregá un apoyo e intentá guardar. Cancelar debe conservar tanto v1 en disco como los cambios pendientes en memoria. Autorizá después la actualización. En Ctrl+O comprobá que solo la escena elegida cambió a v2. En otra copia usá **Actualizar a v2** desde Ctrl+O para convertir la revisión guardada. Conservá el archivo `backup-*.json` junto con todas las revisiones. Ante un diagnóstico de recuperación conservá la carpeta entera y seguí las precauciones de 6E.

### Reproducir las pruebas Release

Con Qt 6.12.1 MinGW x64, su compilador, Ninja y CMake en PATH, desde la raíz y en una sesión gráfica con OpenGL ejecutá lo siguiente.

```powershell
cmake -S . -B build/stage7C -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64 -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage7C --parallel 4
ctest --test-dir build/stage7C -C Release --output-on-failure
build/stage7C/space_store_test.exe
```

El [informe original de 7C](INFORME_ETAPA7C.md) conserva los resultados previos a la aceptación del autor. Las secciones que siguen documentan entregas anteriores.

## Etapa 6E · Integridad, recuperación y escalabilidad

Extraé el [ZIP de 6E](build/EnlaceNocturnoEditor-etapa6E.zip) completo en una carpeta local nueva o usá el [portable](build/portable-etapa6E/EnlaceNocturnoEditor.exe). En **Archivo → Abrir proyecto** elegí `Ejemplo6E/project.json`. Ctrl+O muestra las tres escenas de Archipiélago. Los controles de edición y guardado descritos en la sección 6D se mantienen.

Si un guardado falla, mantené abierta la escena con cambios. Antes de reabrir, recordá que los cambios en memoria se pierden al descartarlos. Conservá la raíz afectada y todas sus carpetas, incluidas las revisiones, el journal y los temporales. Al reabrir, el editor comprueba la evidencia. Si sigue en solo lectura por recuperación ambigua, conservá una copia completa y revisá el diagnóstico. No borres el registro ni el archivo writer para forzar acceso. Un catálogo bloqueado puede coexistir con un proyecto editable.

El [informe 6E](INFORME_ETAPA6E.md) distingue resultados, límites y recomendaciones. Están disponibles la [matriz de interrupciones](resultados6E/process.csv), los [ensayos de evidencia](resultados6E/evidence.csv), [CTest](resultados6E/ctest.txt) y las mediciones de [almacenamiento](resultados6E/bench.csv), [interfaz](resultados6E/interface.csv) y [GLB](resultados6E/modelos.csv).

### Reproducir en Windows

Desde la raíz, con el PATH del kit y `$qt` configurados como en la sección de compilación. Ejecutá CTest con escritorio gráfico disponible. Los ensayos generan raíces descartables propias. process_integrity finaliza únicamente sus hijos de prueba. Los bancos de medición son opcionales y se ejecutan fuera de CTest. Reservá al menos 4 GiB libres en la unidad temporal y varios minutos para la serie de 1.000 guardados.

```powershell
cmake -S . -B build/stage6E -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage6E --parallel 3
ctest --test-dir build/stage6E --output-on-failure --output-log build/stage6E/ctest.txt
& build/stage6E/process_test.exe | Set-Content -Encoding ascii build/stage6E/process.csv
& build/stage6E/persistence_bench.exe | Set-Content -Encoding ascii build/stage6E/bench.csv
& build/stage6E/ui_bench.exe | Set-Content -Encoding ascii build/stage6E/interface.csv
& build/stage6E/ui_bench.exe --models -platform offscreen | Set-Content -Encoding ascii build/stage6E/modelos.csv
```

La ejecución separada de process_test repite la campaña de CTest para recoger el CSV. La disponibilidad de enlaces simbólicos depende de los permisos. Las cifras cambian con la caché, la carga del equipo, el disco y el controlador gráfico. El ejemplo de 6E es independiente de los portables anteriores.

## Etapa 6D · Escenas persistentes

Extraé el [ZIP completo](build/EnlaceNocturnoEditor-etapa6D.zip) en una carpeta local. También podés usar el [portable](build/portable-etapa6D/EnlaceNocturnoEditor.exe). En **Archivo → Abrir proyecto** elegí `Ejemplo6D/project.json`. La primera vez se abre **01 · Baliza**. Con **Ctrl+O** elegí **02 · Puerto** para ver glTF y GLB con textura o **03 · Canal** para ver tres instancias del mismo recurso.

| Acción de Archivo | Atajo | Efecto |
|---|---|---|
| Nueva escena | Ctrl+N | Con un proyecto editable, pide nombre y publica una escena vacía. |
| Administrar escenas | Ctrl+O | Abre la ventana para consultar, crear, abrir, renombrar, duplicar o eliminar. Doble clic para abrir. |
| Guardar escena | Ctrl+S | Guarda la composición activa y pide nombre si es un borrador. |
| Guardar proyecto | Ctrl+Alt+S | Permite cambiar el nombre del proyecto. Deja pendientes los cambios de escena. |
| Guardar todo | Ctrl+Mayús+S | Guarda la escena si tiene cambios. El resto de las operaciones ya se confirma al realizarlas. |
| Cerrar escena | Ctrl+W | Deja un borrador vacío dentro del proyecto. |

El asterisco indica cambios pendientes. Al salir, cerrar o cambiar una escena de proyecto podés **Guardar**, **Descartar** o **Cancelar**. Si falla el guardado, la composición queda abierta. Sin proyecto sigue disponible la prueba temporal. Para conservar trabajo empezá por abrir o crear un proyecto.

Las opciones Visible y Bloqueada del inspector se guardan como metadatos de edición. La vista, la selección, la cuadrícula, el ajuste y la última escena son preferencias locales. Al cambiar de escena se limpia el historial. Una escena en modo de solo lectura admite ensayos en memoria y bloquea su publicación.

Un cubo rosa y una advertencia en la jerarquía indican un recurso sin resolver. Consultá el inspector y **Archivo → Administrar catálogos**. Restaurá el original sin modificarlo y reabrí el proyecto, o usá **Localizar** si el catálogo cambió de ubicación. Los marcadores no se guardan. No borres carpetas de revisión, archivos de bloqueo ni registros de recuperación manualmente.

Compilación con el kit de Windows indicado más abajo y su PATH configurado:

```powershell
cmake -S . -B build/stage6D -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage6D --parallel 4
ctest --test-dir build/stage6D --output-on-failure
```

El [informe de 6D](INFORME_ETAPA6D.md) detalla el formato provisional y las pruebas. Las secciones posteriores describen versiones anteriores.

## Etapa 6C · Proyectos y catálogos (histórico)

Extraé `build/EnlaceNocturnoEditor-etapa6C.zip` completo en una carpeta local de Windows. Abrí `EnlaceNocturnoEditor.exe`. El portable sin comprimir está en `build/portable-etapa6C-rev1`.

**La escena sigue en memoria.** Al cerrar o cambiar de proyecto se pierde la composición. Guardar proyecto escribe el manifiesto y permite editar el nombre. No guarda entidades, posiciones ni historial. Los cambios de catálogo se publican al confirmar cada operación. Deshacer una colocación deja intacto el recurso.

Nuevo, Abrir, Recientes y Guardar vuelven al editor. Abrí **Archivo → Administrar catálogos** solo cuando lo necesites. **Cerrar** vuelve al editor sin cerrar el proyecto.

Al guardar, confirmá el nombre. La barra indica «Proyecto guardado correctamente.» tras verificar la escritura o «No hay cambios pendientes.» si el manifiesto sigue igual. «Proyecto de solo lectura.» indica que no tenés acceso de escritura. Si aparece «No se pudo guardar el proyecto.», revisá el detalle antes de reintentar.

1. Desde **Archivo → Abrir proyecto** elegí `Ejemplo6C/project.json`. En **Administrar catálogos** revisá el catálogo Básico y Puerto. Cerrá esa ventana y abrí **Biblioteca** con Ctrl+B. Las dos fichas del faro provienen de un glTF con dependencias y de un GLB. El texto emergente identifica el catálogo.
2. Para empezar de cero elegí **Nuevo proyecto** y escribí un nombre de carpeta que todavía no exista. Desde **Archivo → Administrar catálogos** creá uno interno o externo o vinculá un `catalog.json` existente. El básico integrado es de solo lectura. Los proyectos nuevos lo vinculan para usar las primitivas.
3. Seleccioná una fila editable y pulsá **Usar para importar** o elegí destino al importar. El pie muestra el nombre y el UUID del destino elegido. Al confirmar se copian los originales. Si no hay proyecto abierto, la importación sigue siendo temporal como en la etapa 5.
4. Para recuperar un vínculo roto, seleccioná su fila y usá **Localizar…**. Verificá que sea la copia correcta antes de confirmar. El UUID debe coincidir. La operación actualiza el vínculo sin mover archivos.
5. Cerrá y reabrí desde **Archivo → Recientes**. Verificá los recursos en la biblioteca. Si hay conflictos, conservá el directorio completo y revisá los diagnósticos. No borres el journal ni el archivo `writer` para forzar el acceso.

La [guía de la etapa 5](#etapa-5--importación-de-modelos-estáticos-gltf-20) conserva los controles y límites del importador. Para compilar 6C usá las mismas rutas del kit de [compilación](#compilación-en-powershell) y estos comandos desde la raíz, con el PATH ya configurado.

```powershell
cmake -S . -B build/stage6C -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage6C --parallel 4
ctest --test-dir build/stage6C --output-on-failure
& .\build\stage6C\EnlaceNocturnoEditor.exe
```

El [informe de 6C](INFORME_ETAPA6C.md) describe la recuperación y las limitaciones. Las secciones siguientes documentan la etapa 5 histórica.

## Etapa 5 · Importación de modelos estáticos glTF 2.0

Abrí `build\portable-etapa5\EnlaceNocturnoEditor.exe` o extraé el contenido completo
de `build\EnlaceNocturnoEditor-etapa5.zip` y ejecutá el mismo archivo.
Conservá las DLL y las subcarpetas junto al ejecutable. La escena y el
historial viven en memoria. Al cerrar se pierden las ediciones y al iniciar
se recupera la muestra original. Las capturas están en `build\etapa5`.

### Importar un modelo

1. Abrí **Biblioteca** con **Ctrl+B** y pulsá **Importar modelo…**.
2. Para comenzar, elegí `tests/models/Faro.glb` del repositorio o
   `Modelos/Faro.glb` de la distribución. Es autocontenido. Para probar
   `Faro.gltf`, mantené `Faro.bin` y `Mosaico.png` en la misma carpeta.
3. Al importar se activa el modelo nuevo en **Modelos**. Mové el cursor
   al viewport y hacé clic. Cada faro es una entidad raíz, con el conjunto
   de nodos, mallas y materiales compartido entre sus instancias.
4. Pulsá **Esc** para detener la colocación, **F** para encuadrar la selección
   y **Ctrl+Z** para deshacer un alta. El modelo sigue en la biblioteca
   durante la sesión, incluso al cambiar de escena. Otra importación crea
   un recurso independiente.

Se admiten triángulos estáticos en metros, Y arriba, color base, textura
PNG o JPEG con TEXCOORD_0, opacidad, máscara y mezcla básica. No hay
reproducción, deformaciones, PBR completo ni reconciliación al volver a
importar. Si hay avisos, revisalos antes de aceptar. Una importación
rechazada no agrega una ficha. Los ejemplos negativos están identificados
en [el informe](INFORME_ETAPA5.md). El registro es temporal.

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
cmake -S . -B build/stage5 -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/stage5 --parallel 4
ctest --test-dir build/stage5 --output-on-failure
New-Item -ItemType Directory -Path build\etapa5 -Force
$env:EN_CAPTURE = "$PWD\build\etapa5"
& .\build\stage5\import_test.exe
Remove-Item Env:EN_CAPTURE
& .\build\stage5\editor_test.exe build\etapa5\editor.png
& .\build\stage5\EnlaceNocturnoEditor.exe
```

La carpeta portable incluye las bibliotecas del kit. Estos comandos vuelven a generar la carpeta local de ejecución con el kit probado.

```powershell
New-Item -ItemType Directory -Path build\portable-etapa5 -Force
Copy-Item build\stage5\EnlaceNocturnoEditor.exe build\portable-etapa5\
windeployqt --release --compiler-runtime --no-translations --no-opengl-sw --no-system-d3d-compiler --no-system-dxc-compiler build\portable-etapa5\EnlaceNocturnoEditor.exe
Copy-Item third_party\cgltf\LICENSE.txt build\portable-etapa5\LICENSE-cgltf.txt
New-Item -ItemType Directory -Force build\portable-etapa5\Modelos
Copy-Item tests\models\* build\portable-etapa5\Modelos
Compress-Archive -Path build\portable-etapa5\* -DestinationPath build\EnlaceNocturnoEditor-etapa5.zip -Force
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
- `en_import` inspecciona un recurso con cgltf y Qt Core/Gui. Devuelve datos estándar de `StaticModel` sin objetos Qt ni OpenGL.
- `en_editor` contiene la ventana Qt Widgets, la selección por UUID, la
  cámara de edición, la cuadrícula y el historial. `MainWindow` aplica
  los cambios a la escena, sincroniza los controles con las señales
  bloqueadas y registra la transformación local anterior y posterior
  en `QUndoStack`. Los avances de un arrastre actualizan la escena en vivo.
  Solo se registra el resultado final si hubo un cambio.
- `Viewport` lee la escena y emite solicitudes de selección, avances y fin
  de gesto. Es dueño del contexto, los shaders y los buffers. `Geometry`
  conserva los triángulos de primitivas y modelos que se suben a OpenGL. Para
  seleccionar, transforma el segmento entre los planos de recorte al
  espacio de cada instancia y compara el primer impacto visible, incluyendo materiales de doble cara. Las guías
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
| `import_test` | Archivos, dependencias, identidades, jerarquía interna, alfa, interfaz, instancias, selección e historial |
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

El prototipo no define persistencia, catálogo definitivo, ECS ni runtime.
La previsualización en Windows no demuestra compatibilidad con Dreamcast.
El registro de primitivas y modelos es provisional y vive en memoria. Los documentos oficiales conservan su estado.
