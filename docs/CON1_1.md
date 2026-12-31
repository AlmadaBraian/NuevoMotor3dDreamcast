# CON-1.1 · Guía de validación

El autor validó Fix1 a Fix6 dentro de sus alcances y completó las últimas 12 comprobaciones sin observaciones. Estado posterior en el [cierre formal](CIERRE_CON1.md).

## Primer proyecto

1. Extraé el ZIP completo en una ubicación local. Abrí EnlaceNocturnoEditor.exe. Elegí Archivo → Nuevo proyecto y escribí el nombre de una carpeta nueva.
2. Comprobá Escena inicial v4 y Cámara principal en la jerarquía. La cámara está asignada a ambos modos. La escena de inicio no incluye modelos, geometrías ni personajes. Los catálogos adicionales se pueden vincular desde Archivo.
3. Importá un GLB desde la biblioteca. El destino inicial es Recursos. El archivo Vigia.glb del portable sirve para esta comprobación opcional. Guardá, cerrá y reabrí project.json.
4. Para comprobar compatibilidad, trabajá sobre copias de CasosPrevios. EjemploRampas contiene puentes en v4. PruebaOriginal conserva la referencia original de solo lectura. Si una escena anterior requiere una posición construida, elegí Guardar copia v4 y continuá en la carpeta hermana indicada. No abras ambas identidades simultáneamente para escritura.

## Configuración…

- En Editor y RUN GAME ajustá el radio y el estado de Anclar, la visualización y la distribución de paneles. Aplicá y reiniciá. Comprobá también que cambiar el radio desde la barra se conserva automáticamente.
- En Proyectos nuevos cambiá el lado de celda, velocidad, pendiente, cámara o espesor. Atajos… abre el editor de entradas. El largo y ancho dibujados siguen los extremos que marcás. En las paredes se configuran altura y espesor. En los pisos se configura el espesor.
- Usar proyecto actual recoge los controles, la cámara de exploración guardada, el ajuste de construcción y los campos tácticos si abriste su panel. Aplicar los convierte en valores iniciales. No copia entidades ni recursos. Creá otro proyecto y compará ambos tras reabrirlos.
- Exportar… guarda en JSON los valores del diálogo. Importar… carga una propuesta y Aplicar la confirma. Restablecer vuelve a los valores de fábrica al aplicar. No borra recientes, ventanas ni configuraciones de proyectos.
- El portable conserva preferencias por usuario de Windows, normalmente en %APPDATA%\EnlaceNocturno. Para trasladarlas a otro equipo usá Exportar e Importar. Las ubicaciones recientes y la geometría de ventanas se guardan en archivos INI locales. Las preferencias de vista de una escena guardada pueden prevalecer sobre el estado inicial.
- Si Preferencias.json es incompatible se conserva y se usan valores de fábrica. Al aplicar una nueva configuración se crea antes una copia .bak. Los proyectos nuevos guardan sus parámetros iniciales en configuracion-con1.json. Conservá ese archivo al copiar la carpeta. Las modificaciones de prueba del panel táctico no se escriben automáticamente en el proyecto.

## RUN GAME · F5

Abrí un puente de EjemploRampas o un escenario con piso y pared bloqueante de EjemploCON1. Usá Visualización en la barra de F5 sin detener la prueba.

1. Con preferencias de fábrica se ve la geometría sin capas de diagnóstico.
2. Activá Superficies y comprobá rellenos y bordes. Ocultá Geometría y materiales para ver solo los apoyos. Volvé a activar ambas.
3. Alterná Restricciones. Intentá cruzar la pared bloqueante con la representación apagada y encendida. El bloqueo debe mantenerse.
4. Alterná Cuadrícula de diagnóstico. En exploración puede tardar en calcularse. Pasá al modo táctico, apagá la cuadrícula, seleccioná un destino y confirmá el movimiento. Los puntos de destino, la selección y la ruta deben seguir disponibles.
5. Cerrá y volvé a abrir el editor. Comprobá las cuatro preferencias. Límites y Objetivos siguen gestionando la simulación de cámara por separado.

## Alcance

La prueba mantiene los contratos de movimiento y la escena v4. La representación de superficies agrupa relleno y bordes en una sola capa. El anclaje a bordes de orientación arbitraria continúa pendiente. No se modifica la geometría de contactos certificados. El diagnóstico de exploración usa el límite existente de 12 000 candidatos. La opción --verificar-con11 ejecuta el ensayo del portable con proyectos y preferencias temporales. Usala desde una carpeta de trabajo vacía y escribible para los informes y capturas.


## Comprobaciones de Release

Con editor, 47 de 47 pruebas de regresión y 1 de 1 prueba adicional de preferencias, ejecutada por separado en tres procesos. Sin editor, 11 de 11. Ver los registros en Pruebas.

- preferences escribe preferencias, inicia otro proceso, comprueba la visibilidad de paneles, Anclar, su radio y superficies en F5, usa los valores del proyecto actual y restablece. Un tercer proceso comprueba los valores de fábrica y la independencia de los proyectos.
- --verificar-con11 prueba el diálogo, la creación de dos proyectos temporales, asignación de cámara, importación de un GLB en el catálogo propio, reapertura, lectura y escritura del JSON, rechazo de versión desconocida y recuperación sin sobrescribir un archivo dañado. El ensayo usa las funciones de creación e importación directamente, sin automatizar los selectores de archivos.
- playtest compara imágenes del visor al alternar geometría, superficies y restricciones. Recorre ambos modos, cambia las capas durante la prueba y comprueba que se mantiene la posición. Las regresiones de movimiento y construcción verifican obstáculos, contactos y recorridos. Queda para validación manual intentar atravesar una misma pared con cada combinación visual.
- No se cambian la escena ni el contrato geométrico. Los proyectos anteriores conservan su procedimiento de copia explícita. Las preferencias guardan la disposición lateral de paneles y la geometría de ventanas identificadas. No se implementa acoplamiento libre de paneles.
Portable extraído sin Qt externo. Los ensayos --verificar-con11 y --verificar-persistencia-v4 finalizaron con código 0. 121 archivos verificados. SHA-256 150c2a8315b1c339138d91013ac343c5bd956bf3952105ca01066f6970950a54.
