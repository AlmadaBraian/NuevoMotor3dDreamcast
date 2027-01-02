# CON-3.1 · Materiales y coordenadas UV

Entrega local para validación manual sobre Interfaz_grafica, referencia f1d94df5ac9601dd80a04eb04615276fb03a9750. CON-3 continúa abierta. No hay cambios de formato en este incremento.

## Recorrido manual

1. Extraer todo el ZIP en una carpeta con escritura. Abrir EnlaceNocturnoEditor.exe y elegir Taller/project.json desde Archivo. La Galería incluye dos pisos, muros, rampa, caja editable, columna, esfera, celosía, cristal y Vigía.
2. Abrir Construcción → Texturas con Ctrl+Mayús+T. Elegir Baldosa. Dibujar un piso y una pared. En Editar pieza y materiales probar repetición 3 y 5, giro, escala y tinte. Comparar con el resumen del inspector y abrir Materiales y UV desde allí. Deshacer y rehacer. El tinte o la sustitución de textura crea una variante cuando ya hay material. Para cambiar todas las aplicaciones del UUID usar Editar compartido y confirmar.
3. Seleccionar la caja y abrir Construcción → Asignar materiales por cara. Elegir caras con Ctrl en la lista o en el visor superior, o todas con el botón. La lista muestra los valores guardados al abrir. Las etiquetas de orientación corresponden a normales locales. Probar Usar textura activa o elegir un material del desplegable. Para cambiar la imagen de un material existente elegir Crear variante particular. Aplicar. Volver a abrir y quitar una asignación para comprobar la herencia. También se puede arrastrar desde la biblioteca al visor principal.
4. En Ctrl+U elegir entidad, región o cara. El destino limita el mapa. Probar la cara 2 de la caja. En Editar UV elegir vértice, borde, cara o isla. Ctrl suma elementos. La vista 3D identifica las caras y esquinas correspondientes. En el visor superior se puede elegir una cara del destino. Para cambiar de destino usar Caras. Rueda para zoom y botón derecho o central para desplazar. Probar Encuadrar selección y Ver mapa. Las copias atenuadas representan otras celdas UV.
5. Arrastrar una esquina y comprobar la vista 3D durante el movimiento. Probar Transformar selección, ajuste a píxeles y Deshacer UV. Seleccionar mapa actúa sobre el destino disponible. Cancelar descarta el borrador completo. Aplicar incorpora una operación al historial de escena. Volver a la proyección elimina las UV manuales del destino en el borrador.
6. En Islas elegir caras completas para desplegar, separar, ajustar densidad o preparar atlas. Para abrir y coser una costura elegir un único borde con vecino opuesto en el mismo mapa. Comparar la selección de isla antes y después. Guardar, reabrir y comprobar las costuras.
7. Seleccionar Vigía y abrir Materiales y UV. Elegir región y material importado, mover esquinas y probar Original. Este ensayo se descarta al cambiar de región o cerrar. Comprobar que el modelo original se mantiene intacto.
8. Ejecutar RUN GAME y recorrer pisos y rampa en exploración libre y movimiento táctico. Verificar que la transparencia no elimina restricciones. Guardar y reabrir la galería. Las escenas anteriores conservan la protección mediante copia explícita cuando corresponde.

## Observaciones y causas

El autor validó 43/45 en CON-3. Biblioteca 9/9, aplicación 8/8, proyecciones 8/8, UV 4/6, apariencia y RUN GAME 7/7 y persistencia 7/7. Referencia del ZIP anterior 091c7a65f8646a7281c7427b706be023bb6cf2c51da882479bf82a2c74591bc0. Las tres capturas citadas por el autor no estaban disponibles en esta sesión.

En la reproducción con textura activa, al solicitar repetición 3 la pieza escribía 3 en el acabado anterior y la aplicación visible seguía en 1. Ahora la prueba del piso y la pared obtiene 3, 5, 3 y 5 al editar, deshacer y rehacer. El acabado anterior conserva 1. Prioridad de cara, región, entidad y acabado anterior. La edición rápida uniforme deriva los valores independientes al administrador cuando no puede representarlos.

En el código anterior, actualizar controles reconstruía el mapa proyectado y su selección. Una selección vacía transformaba todo el mapa y el arrastre notificaba al visor al soltar. Se separaron los controles de operación de los de proyección, se exige selección y se comunica el movimiento durante el arrastre. La selección de islas compara aristas opuestas y coordenadas coincidentes. En solapamientos conviene aislar la cara por número. La previsualización 3D muestra las transformaciones de aplicación posteriores al mapa base.

## Alcance y límites

- El grupo de caras adopta material y transformación comunes de la primera cara por índice salvo cambio explícito. Las UV particulares se conservan al cambiar solo el material. Los cambios de varias caras se confirman juntos.
- Las costuras son discontinuidades UV por esquina. Abrir desplaza un píxel en U, con referencia de 1024 sin imagen. Coser copia el borde vecino y rechaza colapsos o inversiones. Separar desplaza una unidad U. Las operaciones se limitan al mapa activo.
- Desplegado plano por cara. El empaquetado distribuye las islas seleccionadas en celdas con margen. Atlas combina desplegado y empaquetado, sin hornear imágenes ni resolver solapamientos internos. La densidad ajusta el área por cara en espacio mundial antes de la transformación de textura. Puede separar bordes.
- El ensayo glTF sustituye entre materiales originales y edita UV de triángulos en una copia de la malla. Los nodos que reutilizan esa malla dentro del ensayo comparten la vista de prueba. No se guarda ni se usa en RUN GAME. La escena v5 actual exige construction al decodificar appearance. Se propone autorizar appearance.format 2 solo para instancias importadas con identidad de catálogo, recurso, nodo, malla, material, ordinal de primitiva y comprobación de topología, UV por esquina y transformación particular. Primera escritura ampliada por copia explícita del proyecto existente. Los lectores anteriores rechazarían la combinación sin construction. Esta ampliación sigue pendiente.
- Pendientes de CON-3 y CON-2 conservados, incluidos triplanar, PBR adicional, versionado avanzado, compatibilidad y rendimiento Dreamcast, autointersecciones generales y recenter intermitente. A-148 sigue parcial.

## Verificación en Windows x64

| Comprobación | CON-3 | CON-3.1 |
| --- | --- | --- |
| Release con editor | 56/56 | 56/56 en 412,23 s |
| Release sin editor | 14/14 | 14/14 en 1,69 s |
| Recorridos de Fix1 | 9/9 | 9/9 |

Se ampliaron mapping y materials dentro de las suites existentes. Se verificaron corte y unión, densidad, desplegado y empaquetado, rechazo de selección vacía, edición de piso y pared con historial, selección de dos caras y herencia, ensayo de importación, integridad de la fuente, persistencia y RUN GAME. Los registros están en Pruebas y las seis capturas en Capturas. La validación de los gestos completos de ratón, incluida la respuesta visual durante el arrastre, queda a cargo del autor. El paso de recenter en esta ejecución no identifica la causa del fallo histórico.

Para repetir, compilar los árboles Release con y sin editor y ejecutar ctest --test-dir DIRECTORIO -C Release --output-on-failure en ambos. Ejecutar geometry_ui_test.exe con la ruta del Taller de Fix1. Para generar la variante de Vigía usar python tests/Con31Fixture.py RUTA_BALDOSA_PNG DIRECTORIO_NUEVO/Vigia.glb. El GLB de origen contiene únicamente posiciones y materiales. Se añaden UV por proyección y una imagen incrustada solo en la variante. Ejecutar material_test.exe desde Capturas con la ruta absoluta del directorio nuevo como argumento y las dependencias de Qt disponibles junto al ejecutable. El taller del ZIP incorpora la variante en su catálogo. El ejecutable de pruebas queda fuera del portable. El despliegue avisó de dxcompiler.dll y dxil.dll ausentes para Direct3D 12. El editor usa OpenGL.

## Portable verificado

build/EnlaceNocturno-CON3.1-Windows-x64.zip · 20 417 476 bytes · SHA-256 76e26390bc82f060c494e03af119ddbc2f618b1567f3c61fe37da9c8277ace4f. CRC y comparación SHA-256 de los 45 archivos extraídos correctos. El editor extraído completó --verificar-persistencia-v4 con código 0, PATH restringido a Windows y System32, sin rutas Qt externas y con original intacto. Verificado en la máquina de desarrollo.

## Validación del autor y mejoras locales posteriores

El autor confirmó 34/34 comprobaciones satisfactorias del portable de CON-3.1 identificado arriba. Ese resultado corresponde al ZIP original y no a las mejoras siguientes. CON-3 sigue abierta. U01 y U02 se reservan para la próxima entrega integrada con la persistencia de aplicaciones glTF, pendiente de autorización.

### U01 · Confirmaciones sucesivas

En Materiales y UV, Aplicar confirma el borrador y permite continuar en la misma ventana. Aceptar confirma y cierra. Cancelar cierra descartando únicamente lo pendiente. El diálogo conserva el visor, pestaña, encuadre UV y selección compatible. El historial UV del borrador comienza de nuevo al confirmar. Cada cambio efectivo se deshace desde la escena al salir del diálogo. La mera selección de un destino y la repetición de Aplicar sin cambios no crean comandos.

Para verificar, elegir dos caras, asignar un material, aplicar dos veces y revisar las etiquetas. Cambiar de cara, editar UV, encuadrar, aplicar y revisar cámara, zoom y selección. Cambiar una proyección, aplicar y luego cancelar un giro adicional. Deshacer y rehacer las tres operaciones. Guardar y reabrir.

### U02 · Biblioteca común

Los botones Biblioteca de los diálogos de piezas y figuras y Biblioteca de texturas en Materiales y UV abren una vista filtrada del índice del selector. Desde el inspector se accede por Materiales y UV. Los acabados incrustados y los recursos de proyecto permanecen disponibles aunque desaparezca una carpeta. Las rutas importadas expresamente se agregan al índice de la sesión sin cambiar las preferencias de carpetas. Elegir en el diálogo no sustituye la textura activa de dibujo.

Para verificar, configurar una carpeta adicional, abrir Biblioteca en un piso, importar una imagen y comprobar su presencia en el selector y en una figura. Actualizar después de modificar la carpeta. Retirarla de preferencias y comprobar que el material ya guardado permanece al reabrir. La biblioteca carga imágenes completas al elegirlas y comparte las miniaturas del índice.

### Verificación local posterior

Se compiló el editor Release. Pasaron 3/3 pruebas dirigidas en 57,39 s con el comando siguiente.

    ctest --test-dir build/con2new -C Release -R "^(materials|mapping|preferences)$" --output-on-failure

Se ampliaron las comprobaciones de materials con aplicación sucesiva, selección sin cambio, historial, cancelación, reapertura de UV, selector compartido, altas visibles desde un diálogo abierto y elección desde piso y pared sin cambiar la textura activa. Quedan para la entrega integrada la regresión completa y la validación visual del encuadre y del desplazamiento. No se generó otro portable.


### Actualización posterior

El autor autorizó la ampliación contractual y la integración de U01 y U02 en [CON-3.2](CON3_2.md). Las indicaciones de ensayo temporal y autorización pendiente describen el estado anterior.
