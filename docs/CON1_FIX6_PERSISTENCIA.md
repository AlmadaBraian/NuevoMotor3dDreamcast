# CON-1 Fix6 · Persistencia de escenas v4

El autor validó 16 de 18 comprobaciones de Fix6. El cambio se limita al guardado y sus verificaciones. A-149 sigue vigente.

## Causa y reproducción

En un proyecto editable con una escena v3, un anclaje 3D que necesita una posición construida activa Guardar copia v4 al guardar. Antes de la corrección, la interfaz Qt mostró «No se pudo guardar la escena. Proyecto de solo lectura» tras aceptar. La reproducción inicial se hizo con la ventana real compilada en la regresión gráfica de Release, sin controlar directamente el ZIP anterior por indisponibilidad del servicio de escritorio.

La copia conserva el UUID. El original mantenía abierta la reserva exclusiva por identidad en Windows. El archivo writer nuevo no bastaba para obtenerla. La copia se abría para lectura, fallaba su primera escritura y se descartaba la carpeta temporal antes de sustituir el proyecto activo. El original quedaba activo con los cambios pendientes. La posición construida era compatible. La prueba previa partía de una copia de referencia sin writer, que no reservaba la identidad. Tampoco ejercitaba el segundo guardado desde la ventana.

## Corrección

Se verifica la copia primero en lectura. Después se liberan las reservas del origen, se abre la copia con escritura exclusiva, se guarda y se comprueban las revisiones antes de activarla. La ventana conserva la escena y el historial, actualiza recientes y muestra la ruta. Ante un fallo se intenta recuperar la reserva del original sin descartar cambios. Si no puede recuperarse, permanece la protección. Se conservan las identidades y los catálogos externos siguen compartidos. No editar ambas carpetas a la vez.

El contenedor project.json continúa en v1. Las escenas nuevas empiezan en v4 con posiciones convencionales salvo necesidad de construcción. Las anteriores no se convierten automáticamente. No se modificó geometría, movimiento ni tolerancias.

## Resultados

Release con editor 47/47 y sin editor 11/11. scene_ui comprueba la escena vacía v4. associated_supports prueba el anclaje con reserva real, la cancelación, la escritura interrumpida y recuperación, la actualización, el segundo guardado, la reapertura, ambos órdenes de montaje y los recorridos libre y táctico. scene_store protege contra versiones desconocidas. Ver registros adjuntos. El ensayo integrado del ejecutable utiliza ventanas y proyectos temporales. Instrucciones en LEEME.txt. La creación de la carpeta del proyecto se realiza con Store::create y la selección del proyecto con switchProject. No se automatiza el selector de carpetas.

Para repetir las suites, compilar con CMake en Release con EN_BUILD_EDITOR ON y OFF por separado y ejecutar ctest --test-dir DIRECTORIO --output-on-failure. Se necesita escritorio Windows con OpenGL para las pruebas gráficas. Estado posterior en el [cierre formal](CIERRE_CON1.md).
ZIP extraído verificado con Qt local al portable, 119 archivos idénticos y salida 0 de --verificar-persistencia-v4. SHA-256 18743d257aeb28b2a9192711abf4e8b3da663853c13491fe23db6994bd3cf8db.
