# CON-2 · Primera entrega validada

Base Interfaz_grafica, f4416e8e892117d9bcaf2f63d031696c524db6c4. Se conservan A-148, A-149 y las exclusiones de [la autorización](AUTHORISATIONS.md). El autor acepta la primera entrega en su alcance implementado con 38/38 comprobaciones manuales satisfactorias, sin observaciones. Esta guía describe la primera entrega. Las ampliaciones aceptadas se registran en el [acta de cierre](CIERRE_CON2.md).

| Grupo | Resultado manual |
| --- | --- |
| Figuras planas | 7/7 |
| Figuras tridimensionales | 6/6 |
| Extrusión y edición | 7/7 |
| Materiales y anclaje | 6/6 |
| Movimiento y RUN GAME | 6/6 |
| Persistencia y compatibilidad | 6/6 |

## Recorrido manual

1. Extraer el ZIP en una carpeta con permiso de escritura. Ejecutar EnlaceNocturnoEditor.exe y abrir Taller/project.json desde Archivo. Seleccionar el patio y examinar la plataforma hexagonal, el cono truncado, la cúpula y el perfil cóncavo.
2. Elegir Construcción → Figuras 2D, 3D y extrusión. Marcar dos puntos en horizontal. Cambiar ancho, fondo y giro. Cancelar y comprobar que la escena siga igual.
3. Repetir con una figura plana y girar en X para colocarla en vertical o inclinada. Probar el perfil libre con un par X Z por línea.
4. Seleccionar la figura y abrir Construcción → Editar pieza y materiales. Cambiar a extrusión, variar dirección, crecimiento, tapas y escala final. Probar un valor nulo de dirección y comprobar el rechazo. Elegir colores o imágenes, repetición y giro.
5. En Edición geométrica probar Vértices o Bordes sobre un perfil libre. Arrastrar y ajustar el desplazamiento local. Insertar un punto medio y deshacer. Para Caras probar una tapa de extrusión. Esc cancela la selección.
6. Crear una figura con apoyo superior explícito. Comprobar que una figura sin apoyo no genere suelo. Acercar bordes con Anclar y distinguir la guía visual del diagnóstico certificado. Revisar contactos antes de confirmar.
7. Probar exploración libre, modo táctico y RUN GAME con el marcador y los apoyos visibles y ocultos. Revisar la exclusión del sector derecho. Volver a edición, guardar y reabrir.
8. Con una escena anterior, cancelar Guardar copia v5 y verificar el original. Aceptar después y comprobar la copia por separado.

## Alcance y límites

- CON-2A incluye nueve perfiles, preajustes volumétricos y edición de parámetros. El dibujo inicial usa dos puntos horizontales. La orientación se modifica en el inspector. El perfil libre se introduce por coordenadas. No hay trazado paramétrico directo sobre cualquier cara.
- CON-2B incluye extrusión recta y direccional, extremos opcionales y escala final. La edición directa de vértices y bordes corresponde al perfil libre. Las tapas de extrusión comparten un parámetro de espesor. Quedan pendientes edición independiente de caras laterales, topología volumétrica libre, recorridos, booleanas y recortes complejos.
- CON-2C incorpora escena v5, dos regiones de acabado, apoyos superiores opcionales y candidatos de ajuste. No hay UV avanzadas ni vínculos permanentes automáticos. El anclaje oblicuo requiere certificación y extremos próximos. No se garantiza toda orientación. El ejemplo se construye por la API del editor en FigureStoreTest. La plataforma y la cúpula son visuales. El suelo es el único apoyo inicial. La exclusión es rectangular y manual. No se actualiza al mover el cono.
- Para probar el anclaje oblicuo, crear dos perfiles libres en el mismo plano con apoyo superior. Usar los puntos de la tabla en el orden indicado. Activar Anclar y acercar el primer perfil al segundo por X hasta hacer coincidir la diagonal. Comprobar el diagnóstico antes de aceptar.

| Perfil | Primer punto X Z | Segundo | Tercero | Posición inicial X Y Z |
| --- | --- | --- | --- | --- |
| A | -1 -1 | 1 -1 | -1 1 | -1 0 0 |
| B | 1 -1 | 1 1 | -1 1 | 0 0 0 |

Para evitar superponer apoyos con el patio, realizar esa prueba en una escena vacía. En el campo de coordenadas usar el signo menos del teclado.


## Reproducción

Configurar con CMake, Ninja, MinGW 15.1 y Qt 6.12.1 en Release. Usar EN_BUILD_EDITOR=ON y OFF en directorios distintos. Compilar con cmake --build y ejecutar ctest --test-dir en cada directorio con -C Release --output-on-failure. FiguresTest cubre geometría, FigureStoreTest comprueba copia y reapertura, FigureUiTest ejercita el inspector y el historial. El ejecutable figure_store_test admite una ruta nueva para generar el proyecto de ejemplo.

## Resultado local del 31/12/2026

Release con editor 52/52 en 603,77 s. Sin editor 12/12 en 6,00 s. La prueba figure_store ampliada con movimiento sobre la escena reabierta volvió a pasar por separado. La comprobación oblicua de figure_ui verifica las coordenadas enteras de ambos triángulos antes de evaluar el contacto. Las primeras ejecuciones detectaron un enlace desactualizado, una sobrecarga ambigua y una comprobación que omitía el contorno de los triángulos. Se corrigieron antes de la entrega.

Portable local build/EnlaceNocturno-CON2-Windows-x64.zip, 19 197 556 bytes. SHA-256 27a5a244d7ebcd406ca5d7e839f3f8dc7b22210e30b4db04d8b140157fe2db06. Los 34 archivos de la extracción coinciden con sus originales. El ejecutable extraído completó --verificar-persistencia-v4 con PATH limitado a Windows y System32. La prueba se hizo en el mismo equipo. No se comprobó otra instalación de Windows ni Dreamcast.
