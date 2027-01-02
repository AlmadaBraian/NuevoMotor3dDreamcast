# CON-3 · Guía del taller de materiales

Entrega de trabajo local en Interfaz_grafica desde f1d94df5ac9601dd80a04eb04615276fb03a9750. El autor debe validar el incremento antes del cierre. Se mantienen los pendientes de CON-2 y el alcance parcial de A-148.

## Inicio rápido

1. Extraer el ZIP en una carpeta con escritura. Iniciar EnlaceNocturnoEditor.exe y abrir Taller/project.json desde Archivo. El escenario Galería de materiales incluye dos pisos, dos muros, rampa, caja editable, columna, esfera, celosía, cristal y un modelo glTF del proyecto. Las cuatro imágenes de demostración se generan en la prueba, sin utilizar la carpeta de texturas particular del autor.
2. Abrir Construcción → Texturas (Ctrl+Mayús+T). Un clic activa una imagen y el doble clic la amplía. El deslizador ajusta las miniaturas. Probar el filtro de carpeta, búsqueda, estrella y recientes. Añadir una carpeta de prueba con + Carpeta. El botón − solo elimina la ubicación del índice.
3. Seleccionar una textura antes de dibujar. Probar un piso, una pared y una figura. Para una superficie manual nueva compatible, como una rampa, se ofrece crear una cara visual adicional de formato 2. Es independiente del apoyo. Moverla o cambiar el contorno manual después no sincroniza ambos.
4. Con la biblioteca visible, Aplicar asigna a la selección individual. Pintar permite repetir sobre caras. El gotero recoge la apariencia de la cara. Arrastrar una miniatura al visor para pintar la cara bajo el cursor. Quitar desactiva la textura para nuevos dibujos. Las asignaciones más específicas se conservan al cambiar la general.
5. Seleccionar la caja y abrir Construcción → Materiales y UV (Ctrl+U). Elegir primero el destino y el material. Seleccionar la cara 2 para inspeccionar una edición manual. Probar la pestaña Editar UV, arrastrar una esquina, sumar con Ctrl, deshacer y rehacer. Al aplicar se incorpora una operación al historial de escena. Volver a la proyección descarta las UV particulares en el borrador.
6. En el piso, seleccionar la aplicación general y probar una variante particular. Deshacer y elegir Editar compartido en esta escena para modificar ambos pisos y las demás aplicaciones del mismo UUID. Revisar la confirmación. Quitar asignación y heredar recupera el nivel inferior. Guardar y reabrir.
7. Probar los dos muros y pisos con Caja o Planar, referencia global, mismo origen y tamaño de un metro. Comprobar la continuidad en la unión. Probar la columna cilíndrica y la esfera. En la celosía cambiar el umbral de máscara, en el cristal la opacidad y en la caja el modo sin iluminación. La emisión solo aclara la superficie.
8. Ejecutar juego (F5). Probar exploración libre y movimiento táctico entre pisos y hacia la rampa, cerca de Z 0,5 y avanzando en X positivo. Los objetos de exhibición son visuales. La apariencia no crea obstáculos, aberturas, contactos certificados ni conexiones.
9. Copiar una imagen propia a una subcarpeta de textures junto al ejecutable. Actualizar, usarla, guardar y mover solo esa copia externa. El proyecto debe conservar su PNG al reabrir. Abrir permite crear la carpeta si no existe. Para comprobar la protección sobre proyectos anteriores, cancelar la primera copia propuesta y verificar que sigue intacto el original. Al aceptar, comprobar que se continúa en la carpeta hermana v5.

## Configuración global

En Configuración → Biblioteca de texturas, Agregar y Reemplazar abren el explorador de carpetas. Escribir ruta permite indicar una ubicación relativa al ejecutable o una ruta absoluta. Un doble clic edita la ruta. Quitar solo la excluye del índice. Aplicar confirma y Cancelar descarta el borrador. Restablecer en esta categoría recupera ./textures, 64 px, subcarpetas, carga inicial y detección de cambios. La raíz predeterminada también se puede quitar.

La búsqueda al iniciar y la exploración de subcarpetas son opcionales. Con carga inicial desactivada, abrir el panel inicia la consulta. La detección automática funciona mientras el panel está visible. Actualizar ahora recorre las ubicaciones ya guardadas. El indicador informa carpetas no disponibles. Al reconectar la unidad, actualizar o esperar la siguiente consulta. Las rutas solapadas se unifican por ruta canónica. No se siguen enlaces simbólicos ni se modifican los originales. Las preferencias de ubicación son privadas del usuario y quedan fuera de la exportación de parámetros de proyecto.

## Comportamiento implementado

**Biblioteca.** Se recuperó la selección de miniatura y vista ampliada de Toolkit.py, función build_texture_browser de Motor_rpg_3d. El prototipo fijaba dos columnas y 64 px. El panel de Qt admite miniaturas de 40 a 144 px. Por defecto indexa al iniciar, al mostrar el panel, cada cinco segundos mientras está visible y al actualizar. Explora subcarpetas sin seguir enlaces. Compara fecha y tamaño. La caché de miniaturas dura la sesión. Las carpetas, el tamaño de miniatura, favoritas y últimos 30 archivos son preferencias locales. Una imagen modificada se vuelve a leer al seleccionarla. No se sobrescribe el original.

**Recursos.** Se admiten PNG, JPEG y BMP de hasta 2048 × 2048. El selector visual muestra problemas de lectura. Materiales y UV permite importar archivos, lotes, carpetas y soltar imágenes en la lista. La ventana reúne también los acabados existentes y las imágenes compatibles de modelos del catálogo. Una fuente local, una textura con muestreo y un material tienen identidades distintas. Al aplicar se guarda una instantánea PNG en la escena. El nombre del archivo no es el identificador. Las aplicaciones referencian materiales por UUID. El modelo glTF mantiene materiales y UV de origen. El catálogo se conserva sin cambios de esquema.

**Proyecciones.** Se toma la UV original o una proyección sobre la posición local o mundial menos el origen. Planar descarta el eje elegido. Caja elige el eje dominante de cada cara. Cilindro usa ángulo y altura. Esfera usa longitud y latitud. Las proyecciones angulares ajustan la discontinuidad de longitud por cara. Las coordenadas explícitas de aplicación sustituyen la proyección. Después se resta el pivote, se multiplica cada eje por repetición dividida por tamaño, se refleja, se gira, se suma el pivote y se aplica el desplazamiento. El modo global mide las dimensiones transformadas en unidades de escena. Una pared XY de 6 × 3 m, con normal Z, tamaño 1 × 1 y repetición 1 × 1 cubre 6 × 3 baldosas. Estirar normaliza los ejes lineales a los límites de la figura. Usar valores y marco mundial comunes para compartir una proyección sin fusionar entidades.

**UV.** La vista 2D muestra la imagen, aristas, esquinas y valores UV. La vista 3D resalta la cara elegida. Las islas se recorren por aristas de autoría compartidas con UV coincidentes en ambos extremos. Las esquinas pueden separarse moviéndolas. La selección permite desplazamiento, giro, escala, reflejo, alineación por valor, cuadrícula y píxeles. El mapa de la aplicación se guarda por esquina sin alterar figure 1 o 2. Una operación incompatible con los bucles asignados queda bloqueada. Revisar y retirar explícitamente la asignación afectada antes de cambiar la topología.

## Límites de esta entrega

- El alcance de edición cubre figuras, pisos, paredes y cubos compatibles. Los modelos importados conservan la representación disponible de glTF. No se reescriben sus primitivas ni sus UV. El gotero del acabado antiguo recupera los datos compatibles. Una textura activa no transfiere automáticamente las UV manuales de otra topología.
- La biblioteca de archivos y los recursos del proyecto son conjuntos distintos. Los favoritos siguen rutas locales. Las imágenes del proyecto se recuperan desde aplicaciones guardadas. La identidad de una nueva importación no se deduce de una coincidencia visual. No hay repositorio global de materiales entre escenas.
- Se implementan uso compartido por escena, variantes, personalización y desvinculación por copia. El contrato común de plantillas actual está especializado en cámaras. Quedan pendientes las series de versiones de material y actualización selectiva entre catálogos. No se creó otro sistema de plantillas.
- Se dispone de sombreado clásico, sin iluminación, emisión visual, doble cara, máscara y mezcla alfa, filtro, repetición, espejo, límite y mipmaps. La mezcla ordena por entidad, con limitaciones en transparencias cruzadas. No hay iluminación por emisión, PBR nuevo, triplanar ni edición avanzada de normales, rugosidad, metalicidad u oclusión.
- El editor UV trabaja sobre un destino por confirmación. El lienzo muestra coordenadas previas a las transformaciones de la aplicación. Quedan pendientes el desplegado automático, empaquetado, atlas, control de densidad de texel y herramientas especializadas de costuras. La continuidad angular en polos y tapas puede requerir ajustes por cara.
- El diagnóstico de memoria es RGBA sin mipmaps. No se ha comprobado equivalencia, rendimiento ni consumo en Dreamcast. No se eligieron formatos finales, compresión, paletas ni exportador. Quedan fuera B08–B10, CON-4 y animaciones.

## Pruebas y reproducción

Se utilizó CMake en Release con Ninja, MinGW 15.1, Qt 6.12.1 y las dependencias ya presentes. Los directorios de compilación conservan sus nombres de CON-2. Para reproducir en ambos, configurar EN_BUILD_EDITOR en ON para build/con2new y OFF para build/con2off. Ejecutar `cmake --build DIRECTORIO -j2` y `ctest --test-dir DIRECTORIO -C Release --output-on-failure`.

| Prueba | Evidencia |
| --- | --- |
| mapping | Pared 6 × 3, repetición métrica, estiramiento, continuidad mundial, UV originales, rotación y reflejo con pivote, coordenadas cilíndricas y esféricas. |
| materials | Proyecto v5, UUID compartidos, materiales por cara, conflicto de definiciones, rechazo de topología incompatible, preservación de UV por esquina, píxeles de máscara y mezcla en OpenGL, importado con catálogo y apertura de RUN GAME. |
| materials · biblioteca | 205 imágenes de prueba adicionales, cuatro texturas del taller, una imagen dañada, ubicaciones solapadas y ausentes, cambio de recursividad, búsqueda, arrastre de archivo indexado sobre una cara y comprobación del material activo tras retirar la fuente externa. |
| materials · historial | Edición UV con historial local y de escena, edición compartida confirmada, cancelación y aceptación de la primera copia de un proyecto v5 sin apariencia. El original conserva la pared y su acabado previo. |
| preferences | Escritura, lectura en otro proceso, cambio de proyecto, tres rutas de ejemplo, desactivación de carga inicial, seguimiento y subcarpetas, tamaño 84 px y vuelta a valores de fábrica. |
| geometry_ui | Reapertura y validación de los nueve recorridos de CON-2.1 Fix1 con el lector actual. |

Para generar el taller y las capturas en una ubicación nueva, copiar material_test.exe y Vigia.glb a un directorio de prueba vacío con Qt disponible por PATH. Ejecutar `material_test.exe RUTA_ABSOLUTA_DEL_DIRECTORIO` desde una carpeta donde guardar las capturas. Se comprueba la detección de las cuatro texturas junto al ejecutable antes de abrir el selector. El generador de pruebas queda fuera del ZIP. Para la regresión se ejecutó geometry_ui_test.exe con la ruta al Taller extraído de CON-2.1 Fix1.

Durante el desarrollo se corrigió el lector de escenas sin tabla de recursos y se adaptó la automatización para reconocer la confirmación de copia realizada además de la solicitud inicial. Se mantuvieron las comprobaciones de cancelación, integridad del original y reapertura. La validación automática de arrastre usa el evento de archivo local indexado. El gesto con el ratón desde la miniatura y los diálogos nativos se incluyen en la validación manual. No se ensayó una unidad física desconectada ni se midió el rendimiento en Dreamcast.

## Resultados del 01/01/2027

| Verificación | Base publicada | CON-3 |
| --- | --- | --- |
| Release con editor | 54/54 | 56/56 en 384,81 s |
| Release sin editor | 13/13 | 14/14 en 1,89 s |
| Recorridos de CON-2.1 Fix1 | 9/9 | 9/9 |

La primera ejecución completa con editor pasó 56/56 en 435,15 s. Se repitió después de ajustar la presentación del selector y el encuadre. La prueba recenter pasó sin que esto resuelva su intermitencia histórica. El taller se generó y reabrió desde el directorio de preparación, con detección automática de cuatro archivos bajo ./textures. Las capturas reales están en Capturas y los registros en Pruebas. El ejecutable usa OpenGL. La herramienta de despliegue advirtió que no encontró dxcompiler.dll y dxil.dll para Direct3D 12. La entrega se valida en el equipo Windows de desarrollo.

## Portable local

`build/EnlaceNocturno-CON3-Windows-x64.zip` · 20 067 057 bytes. SHA-256 `091c7a65f8646a7281c7427b706be023bb6cf2c51da882479bf82a2c74591bc0`. Se verificaron el CRC y el SHA-256 de los 43 archivos extraídos contra el contenido preparado. El editor extraído completó `--verificar-persistencia-v4` con PATH limitado a Windows y System32 y sin variables de complementos de Qt. Devolvió código 0, con guardado, copia y reapertura y original intacto. No se ensayó otra instalación de Windows.


### [CON-3.1](CON3_1.md) · Integración local

Primera validación manual del autor con 43/45 comprobaciones satisfactorias. La ampliación sustituye las indicaciones anteriores sobre selección vacía, controles de acabado y herramientas de islas.
