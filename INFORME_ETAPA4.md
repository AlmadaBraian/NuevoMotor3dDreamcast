# Enlace Nocturno Editor · Etapa 4

## Implementación

La ventana **Biblioteca** se abre desde el menú Entidad, la barra o Ctrl+B.
Es una herramienta Qt no modal, reutilizable y vinculada a la ventana principal.
Permite seguir navegando por el viewport. Las miniaturas son ilustraciones
generadas con QPainter. El filtro combina categoría y coincidencia parcial
del nombre sin distinguir mayúsculas.

El registro inmutable de `src/editor/Assets.cpp` reúne las cuatro primitivas
del catálogo de muestra y alimenta también el menú Crear. Cada entrada
contiene nombre, categoría y una referencia tipada `MeshRef`. El arrastre
transporta los dos UUID en un formato MIME de malla. El destino exige
coincidencia de catálogo y recurso. No hay resolución por nombre o ruta.
La identidad de la entidad se genera al confirmar con QUuid.

El viewport calcula el rayo entre los planos de recorte. Libre intersecta
el plano horizontal a la altura indicada. Cuadrícula redondea X y Z al
múltiplo de paso más cercano respecto del origen. Superficie reutiliza
`Geometry::pick`, que devuelve también el punto mundial del impacto visible
más próximo. Se conservan la jerarquía de transformaciones, las exclusiones
por visibilidad y el descarte de caras traseras. Un objeto bloqueado y
visible sigue siendo una superficie válida.

La vista previa reutiliza el rango de vértices de la primitiva. Se dibuja
en verde translúcido sobre la escena, incluso cuando el pivote queda
oculto. La etiqueta muestra coordenadas o una advertencia. El viewport
vuelve a calcular el destino al confirmar. Un clic inválido mantiene la
herramienta y un arrastre sin destino termina sin crear nada. Esc, cerrar
la biblioteca, cambiar de herramienta de transformación o reemplazar la
escena cancelan la colocación.

`MainWindow::instantiate` comparte el alta con el menú de creación.
Cada confirmación agrega una raíz con escala unitaria y rotación nula.
La selección, jerarquía, inspector e historial utilizan el mecanismo de
instantáneas de la etapa 3. Rehacer recupera el UUID original. La
previsualización no ocupa una fila ni añade comandos. El registro, la
interacción y el renderizado pertenecen a `en_editor`. No se cambió
`en_scene` durante esta etapa. El estilo común se extrajo a `Style.h`
para utilizarlo también en la prueba de la biblioteca.

## Verificación del 20 de diciembre de 2026

Compilación limpia Release con Qt 6.12.1, MinGW x64, Ninja y CMake en
`build/stage4`. OpenGL 3.3 en NVIDIA GeForce RTX 3060 Ti. CTest completó
las cinco pruebas en 10,50 segundos. Los comandos están en PROTOTIPO.md.

| Prueba | Resultado y alcance |
|---|---|
| scene | Pasó. Identidad, referencias y transformaciones heredadas |
| manipulation | Pasó. Selección de superficies, cámara y manipuladores |
| editor | Pasó. Interacción, renderizado, inspector e historial |
| entities | Pasó. Operaciones de jerarquía y entidades de la etapa 3 |
| assets | Pasó. Ventanas simultáneas, categorías, búsqueda, selección, vista previa y Esc sin historial, alta individual, modo continuo, paso y altura, edición independiente, selección en árbol e inspector, deshacer y rehacer con UUID estable |
| assets, destinos | Pasó. Eventos de entrada, movimiento y entrega, caída inválida, catálogo ajeno, superficie de cubo a Y=1,50 y dos planos superpuestos a Y=1 e Y=3 con ocultación del superior |

### Comprobación interactiva y visual

En el portable de desarrollo de la etapa 4 abrí la biblioteca desde la
barra y arrastré una esfera al escenario. La previsualización indicó
X=2,29, Y=0,00 y Z=1,28. Al completar la entrega aparecieron el contorno
y el manipulador de la esfera, con esos mismos valores en el inspector.
Tras cerrar la biblioteca, Ctrl+Z redujo el contador de cinco a cuatro
y restauró el cubo en el inspector. Ctrl+Y recuperó la quinta entidad
y la esfera seleccionada. La automatización del ratón requirió un clic
adicional para completar la liberación durante el arrastre.

Revisé las capturas de la biblioteca, los tres modos y la posición
inválida. Los filtros, los clics sucesivos, Esc, la edición independiente
y las plataformas a dos alturas se comprobaron mediante Qt Test.
No se repitió toda la matriz manualmente. La compilación limpia posterior
incluye una corrección preventiva para conservar la miniatura de origen al
cancelar una herramienta antes de arrastrar y una validación de paso positivo.

### Distribución

- Ejecutable local en `build/portable-etapa4/EnlaceNocturnoEditor.exe`.
- Distribución en `build/EnlaceNocturnoEditor-etapa4.zip`. Se verificaron
  los 22 archivos extraídos por SHA-256 contra la carpeta portable.
- SHA-256 del ZIP `0B7011891923FA2CD71E881F926F4A66C399E4B06C2E32D5F965791EAB162EBF`.
- Seis PNG en `build/Capturas-etapa4.zip`. Las ventanas se capturan por
  separado y el viewport se lee directamente de OpenGL.

## Límites provisionales

- Solo cuatro mallas integradas. Registro y escena en memoria. Al cerrar
  se pierden las ediciones. No se incorporaron importadores ni almacenamiento.
- Un arrastre crea como máximo una instancia. Continua se aplica a los clics.
- Se coloca el pivote sin adaptar orientación ni compensar la base.
  Puede haber solapamientos. Una instancia recién creada puede ser la
  siguiente superficie alcanzada en modo continuo.
- Los rayos paralelos al plano, las intersecciones fuera del segmento
  visible y las posiciones fuera de ±9999 se rechazan. La guía es finita.
- Intersección en CPU sin índice espacial e historial por copias de escena.
  Su rendimiento está pensado para ensayos pequeños.
- Superficie es una herramienta de autoría. No define tránsito, navegación,
  física ni reglas tácticas. La validación se limita a Windows con OpenGL.

