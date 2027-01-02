# Cierre formal de CON-3 · 2 de enero de 2027

El autor acepta y cierra CON-3 a CON-3.3 en Interfaz_grafica sobre f1d94df5ac9601dd80a04eb04615276fb03a9750. A-148 continúa parcial. Las guías de entrega describen el estado histórico de cada validación.

| Entrega | Validación manual | Alcance aceptado |
| --- | --- | --- |
| [CON-3](CON3.md) | 43/45 | Biblioteca, preferencias, asignaciones, proyecciones, transformaciones y RUN GAME. Dos observaciones de UV. |
| [CON-3.1](CON3_1.md) | 34/34 | Controles del material efectivo, asignación múltiple por cara, selección y previsualización UV sincronizadas, costuras, desplegado y empaquetado básicos. |
| [CON-3.2](CON3_2.md) | 31/31 | glTF y GLB por instancia. Aplicar conserva la ventana, Aceptar confirma y cierra, Cancelar descarta el borrador. Biblioteca común. |
| [CON-3.3](CON3_3.md) | 39/39 | Biblioteca integrada 5/5, sesión acumulativa 8/8, paneles persistentes 8/8, figuras y construcción 10/10, colocación 4/4, integración 4/4. |

## Evidencia final

Portable validado y conservado sin recompilar, `EnlaceNocturno-CON3.3-Windows-x64.zip`.

SHA-256 `1f1d0290f5a00efa5dd0051cf1bcf9add601a9875f2d4043fcb335096c228079`.

Resultados registrados en la entrega para Windows x64. Release con editor 56/56 y sin editor 14/14. Selección dirigida 4/4 incluida en la suite, recorridos 9/9, extracción 56/56 y arranque independiente satisfactorio. En el cierre se verificó la huella sin repetir las pruebas.

## Contratos y correcciones

[Escena v5](PROJECT_FORMAT.md) mantiene figure 1 y 2, project.json y catálogos. appearance 1 resuelve cara, región, entidad y acabado heredado. Los inspectores editan la aplicación efectiva y distinguen la edición compartida. Las UV explícitas por esquina conservan costuras. La selección vacía ya no transforma todo el mapa.

appearance 2 conserva el modelo fuente. Evalúa material, transformación y UV por separado. Las regiones ambiguas admiten sustitución conjunta de material. Las UV requieren correspondencia única y huellas compatibles. Los datos incompatibles permanecen para resolución explícita. Los proyectos anteriores requieren copia para la primera escritura ampliada, también al pasar de apariencia 1 a 2. Los nuevos admiten uso directo. Los lectores anteriores incompatibles rechazan la ampliación.

Las aplicaciones acumuladas se confirman en una operación de historial. La apariencia no cambia apoyos, restricciones ni movimiento. Se corrigió la clasificación de importaciones temporales como figuras nativas. Las primitivas antiguas mantienen su identidad.

## Límites vigentes

- Una prueba intermedia de colocación sobre una cara superior falló tras cambiar de herramienta. Pasó al separar los recorridos. El autor no reprodujo el fallo en 4/4 comprobaciones. Causa indeterminada.
- B06 y B11 progresivos. Quedan triplanar, PBR adicional, versionado avanzado, edición compartida entre escenas y verificación de Dreamcast. B12 solo aporta diagnóstico preliminar. B08–B10 quedan en CON-8.
- Límites de 16 MiB por escena, UV importadas del canal 0 y restricciones de copia local detalladas en [CON-3.2](CON3_2.md). Cambiar de objeto reencuadra la vista. U07 queda fuera del portable aceptado y pendiente de validación futura.
- Se mantienen los [pendientes de CON-2](CIERRE_CON2.md), incluidas autointersecciones generales, rechazo conservador de sólidos, recenter intermitente, magnetismo de conjuntos y entidades, barra de superficies, huecos y exclusiones, compatibilidad y rendimiento en Dreamcast.

La biblioteca central reúne herramientas de construcción, figuras y modelos. Su ampliación durante CON-4 a CON-7 depende de la autorización y validación de cada herramienta. Este cierre no inicia esas etapas ni animaciones.
