# CON-3.2 · Taller de materiales por instancia

Entrega local para validación manual. Rama Interfaz_grafica sobre f1d94df5ac9601dd80a04eb04615276fb03a9750. El autor aprobó 34/34 comprobaciones del portable CON-3.1. La presente entrega integra la persistencia glTF y las mejoras U01 y U02, pendientes de validación conjunta. CON-3 permanece abierta.

## Inicio

Extraer el ZIP completo en una ubicación con escritura. Iniciar EnlaceNocturnoEditor.exe. Desde Archivo abrir Taller/project.json y la escena Galería de materiales. El catálogo Modelos está dentro de Taller. Para conservar un punto de partida limpio se puede trabajar sobre otra extracción. Las capturas reales están en Capturas y los registros en Pruebas.

## Seis instancias de Vigía

Elegir el objeto en la jerarquía y abrir Materiales y UV desde el inspector o con Ctrl+U. En cada ejemplo empezar por la primera región. La última opción del selector de regiones corresponde a la instancia completa.

| Instancia | Qué comprobar |
| --- | --- |
| Vigía · glTF | Modelo de referencia sin sustituciones. |
| Vigía · Material | La primera región utiliza Señal. Cambiarla desde Biblioteca solo en esta instancia. |
| Vigía · Repetición | Material original con repetición U 3 y V 2. Desactivar Transformación particular para heredar. |
| Vigía · UV editadas | Coordenadas por esquina con U duplicada y V desplazada 0,15. Seleccionar, arrastrar o transformar y comprobar el visor. |
| Vigía · Arcilla compartida | Material de los muros. Probar Color particular y deshacer. Después usar Editar color compartido, confirmar y comprobar los muros. |
| Vigía · UV en pausa | El árbol muestra un aviso. Se mantienen Arcilla y el desplazamiento U 0,25. Guardar y reabrir sin resolver. El aviso y los datos deben conservarse. Restablecer UV elimina solo la personalización UV al confirmar. |

Los cinco ejemplos modificados están alineados en Z = 4. El original está en Z = 1,5. Todos referencian el mismo recurso. La incompatibilidad se reproduce calculando el estado anterior sobre una copia en memoria de la primera primitiva con U de la primera esquina desplazada 0,125 en el vértice de origen. El modelo actualizado es el GLB intacto del catálogo. No es necesario reemplazar archivos para probarla.

## Comprobaciones manuales de integración

1. En la caja, abrir Asignar materiales por cara. Elegir dos caras con Ctrl, seleccionar otro material y pulsar Aplicar. Elegir otra cara sin cerrar y repetir. La mera selección no debe añadir un comando.
2. Probar una proyección en una figura y una transformación en Vigía. En Editar UV encuadrar, acercar con la rueda y desplazar con botón derecho. Mover esquinas y aplicar. Revisar cámara, pestaña, selección y encuadre.
3. Cambiar otro valor y cancelar. Las aplicaciones confirmadas deben mantenerse. Aceptar confirma lo pendiente y cierra.
4. Deshacer y rehacer las aplicaciones desde el editor. En Vigía probar Heredar región y Original completo. Aplicar y deshacer. El historial UV del borrador se reinicia al aplicar.
5. Configurar una carpeta adicional en Preferencias → Biblioteca de texturas. Abrir Biblioteca desde piso, pared, figura y administrador. Buscar por archivo o carpeta.
6. Incorporar una imagen PNG, JPEG o BMP de hasta 2048 × 2048 y actualizar. Revisar el índice principal y los selectores. Las importaciones explícitas fuera de las carpetas configuradas se incluyen durante la sesión.
7. Activar Baldosa antes de dibujar un piso. Elegir Arcilla en una aplicación particular. Comprobar que el siguiente dibujo conserva Baldosa como textura activa.
8. Quitar la carpeta adicional y actualizar. Comprobar que la apariencia guardada permanece y que el archivo externo sigue intacto.
9. Guardar, cerrar y reabrir. Probar RUN GAME con exploración libre y movimiento táctico en pisos y rampa. Las UV y el canal alfa no modifican colisiones, apoyos o restricciones.

## Persistencia y límites

La escena v5 combina appearance 1 para construcción y appearance 2 para instancias. Solo las sustituciones necesitan datos adicionales. Las imágenes y materiales de escena usan las tablas de recursos comunes. La resolución independiente sigue el orden región, instancia y origen. La transformación se aplica tras resolver las UV. El mapa muestra las UV antes de la transformación.

Para un proyecto anterior, cancelar la primera solicitud de copia debe conservar el original. Al aceptar se continúa en una copia v5. Los proyectos nuevos pueden usar directamente la ampliación. No abrir el taller con lectores anteriores para editarlo. El formato de proyecto y los esquemas de catálogo y figuras se conservan.

La edición se limita a modelos estáticos compatibles y TEXCOORD_0. Las primitivas con iguales UUID de nodo, malla y material original admiten material y transformación conjuntos. Se bloquean las UV si no hay una única correspondencia. Un cambio de posición, orden, topología o UV de origen puede suspender conservadoramente las UV editadas. No se transfieren automáticamente a otra topología. Las regiones ausentes conservan sus datos. La resolución explícita disponible consiste en restablecer la propiedad o región y editar de nuevo, o recuperar una fuente compatible.

Las copias locales de materiales importados se limitan a propiedades compatibles, imagen de hasta 2048 px por lado y el mismo modo de borde en ambos ejes. El material original permanece disponible al heredar. El tamaño máximo de escena sigue siendo 16 MiB. Los cambios compartidos se limitan a la escena abierta. Continúan pendientes triplanar, PBR adicional, versionado avanzado, compatibilidad y rendimiento Dreamcast y los pendientes de CON-2, incluidos recenter y autointersecciones generales.

## Reproducción técnica

Compilar Release con EN_BUILD_EDITOR activado y desactivado. Ejecutar ctest --test-dir DIRECTORIO -C Release --output-on-failure en ambos. Ejecutar geometry_ui_test.exe con el Taller de CON-2.1 Fix1. La prueba materials incluye U01 y U02, lectura y copia v5, compatibilidad, comparación de píxeles, sustituciones, historial, persistencia, integridad de la fuente y RUN GAME.

Para regenerar el taller de demostración se usa tests/Con31Fixture.py con la Baldosa generada en CON-3.1 y un destino nuevo Vigia.glb. Se añade UV y textura a una copia del recurso de demostración. Ejecutar material_test.exe desde Capturas con la carpeta absoluta de preparación como único argumento. El GLB derivado se publica en Taller/Modelos. El archivo Vigia.glb junto al editor distribuido es el original del motor. El generador de pruebas no forma parte del ZIP.

## Resultados automatizados de la entrega

| Prueba | Resultado final |
| --- | --- |
| Release con editor | 56/56 en 405,12 s |
| Release sin editor | 14/14 en 2,99 s |
| Recorridos automatizados de CON-2.1 Fix1 | 9/9 |
| Lectura del taller con el código del lector anterior | Formato 1 aceptado y formato 2 rechazado antes de cargar, siete archivos del proyecto intactos |
| Escena demostrativa v5 | Seis instancias distintas, un mismo recurso, dos mapas de 3648 esquinas, uno de ellos suspendido |

La primera ejecución con editor dio 55/56. La prueba construction detectó que la biblioteca de U02 había sustituido el acceso directo Importar en el diálogo de pared. Se restauró ese botón junto a Biblioteca y se incorporó el archivo importado al índice común. La prueba original pasó individualmente y luego en la suite completa. La ejecución sin editor no depende de estos controles de Qt. Se preservan los registros en Pruebas.

Se compiló una comprobación de lectura con SceneCodec.cpp y AppearanceCodec.h conservados antes de la ampliación. Se compararon las huellas de los archivos antes y después del intento. Se ensayó el bloqueo de escritura directa y la copia v5 con un proyecto anterior y se comprobó que el original no recibió las sustituciones.

El despliegue de Qt avisó de la ausencia de dxcompiler.dll y dxil.dll para Direct3D 12. Este editor usa OpenGL. Validación realizada en el equipo Windows de desarrollo. Falta la validación manual del autor, incluida la continuidad de cámara, zoom y encuadre al aplicar.

## Portable local verificado

build/EnlaceNocturno-CON3.2-Windows-x64.zip · 20 582 441 bytes. SHA-256 440810d7a9679657064f71c2a2c90bc8305ebd538ea7d1d44afc9d37aa657318. El CRC y el SHA-256 contra el directorio de preparación coincidieron para 48/48 archivos. El editor extraído completó --verificar-persistencia-v4 con código 0 y original intacto, con PATH limitado a Windows y System32 y sin variables de complementos de Qt.


### [CON-3.3](CON3_3.md) · Bibliotecas y edición

El autor confirmó 31/31 comprobaciones manuales satisfactorias. Se aceptan funcionalmente la persistencia glTF y U01 y U02. CON-3 permanece abierta para la entrega conjunta de U03 a U06.
