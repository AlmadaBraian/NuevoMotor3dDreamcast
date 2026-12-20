# Enlace Nocturno Editor · Informe técnico de la etapa 3

## Resultado

Se partió de `Interfaz_grafica` en `07dc55c`, sin cambios locales y sin
divergencia indicada respecto de la referencia local `origin/Interfaz_grafica`.
Se revisaron los cinco documentos de `docs/`, la guía y el código de la etapa 2.
Se conservaron los paneles, las herramientas y sus atajos. Se añadió el menú
Entidad, el filtro de la jerarquía y dos controles en el inspector.

| Verificación | Resultado |
|---|---|
| Release x64 en Windows, Qt 6.12.1, GCC 15.1.0, CMake 3.30.5 y Ninja 1.12.1 | Compilación correcta |
| CTest completo en `build/stage3` | 4 de 4, incluidas las tres pruebas originales sin modificaciones |
| Ejecución independiente en `build/stage3-neutral` | 1 de 1 con `EN_BUILD_EDITOR=OFF` y sin Qt en el PATH |
| Captura del editor | `build/etapa3.png`, OpenGL 3.3.0, NVIDIA RTX 3060 Ti, controlador 566.36 |
| ZIP extraído | Los 22 archivos coincidieron por SHA-256 con los de `build/portable-etapa3` |
| Bibliotecas del ZIP con escala de 125 % | Pasaron `editor_test` y `entities_test` con PATH limitado a Windows. Se añadieron los dos binarios de prueba y Qt6Test.dll únicamente a la copia de verificación |

CMake informó que faltaban cabeceras opcionales de Vulkan. El renderer usa
OpenGL y las pruebas del contexto y los shaders pasaron. La validación se
hizo en el equipo de desarrollo. No se probó en otra instalación de Windows.

## Identidad, recursos e historial

- La escena exige identificadores distintos y padres existentes antes de los
  hijos. Los UUID nuevos se generan con QUuid en el editor y pasan como
  cadenas al modelo. El alcance efectivo de validación es la escena en
  memoria. No existe todavía un registro de proyecto.
- Las entidades vacías tienen Transform y ambos campos de MeshRef vacíos.
  Las primitivas usan referencias constantes del catálogo de muestra.
  El plano de un metro se dibuja a dos caras en XZ. El buffer permanece en
  el viewport durante altas, bajas y cambios de escena.
- La duplicación recorre la rama en orden padre-hijo y usa una tabla de
  correspondencias entre UUID originales y nuevos. Conserva el padre externo,
  los valores locales y copias independientes de los indicadores del editor.
- Las transformaciones individuales conservan los comandos de la etapa 2.
  Las operaciones estructurales, propiedades múltiples e indicadores usan
  instantáneas de escena, selección y metadatos, sin copiar buffers gráficos.
  Esto permite restaurar UUID al deshacer o rehacer, con un costo de memoria
  proporcional al tamaño de la escena por operación. Adecuado para muestras
  pequeñas. La búsqueda y el estado de expansión no forman parte del historial.
- Visibilidad y bloqueo son locales a cada entidad y exclusivos de edición.
  Una entidad bloqueada puede seleccionarse e inspeccionarse. La protección
  no congela su transformación global frente a cambios de un ancestro.

## Reparentado provisional

`Hierarchy.cpp` comprueba pertenencia a la rama antes de moverla. Calcula
la local candidata mediante la inversa global del nuevo padre y la global
anterior. Extrae posición, escalas positivas y Euler para el orden provisional
de la etapa 2. Rechaza matrices no invertibles, escalas y posiciones fuera
de rango, y ejes normalizados con producto escalar absoluto superior a
`1e-5`. Reconstruye la escena candidata y comprueba los 16 elementos de cada
matriz global del subárbol. Solo acepta valores finitos con error absoluto
de hasta `1e-5 + 1e-6 × abs(valor original)` por elemento. El error se informa
antes de registrar cambios. Puede variar la representación Euler equivalente.

La reorganización cambia el padre de una rama por vez. No ofrece orden
arbitrario entre hermanos. Quedan abiertos P-03, P-04, pivote y espacio de
gizmos conjuntos, así como los demás pendientes de arquitectura. No se
implementaron persistencia, importación, catálogo, gameplay, físicas ni
exportación.

## Cobertura y comprobación manual restante

`entities_test` comprueba las cinco altas, UUID al rehacer, renombrado,
copia y restauración de ramas, rechazo de ciclos y cizallamiento, agrupación
bajo una vacía, matrices heredadas, separación a raíz y su historial. También
ejercita Ctrl y Shift, edición mixta, filtro, bloqueo, visibilidad, selección
del plano, confirmaciones y reinicio del historial. Durante las pruebas se
corrigió una selección acumulada involuntaria de Qt al cambiar la fila actual
por código.

La herramienta de escritorio agotó el tiempo de espera al enumerar las
aplicaciones, incluso tras reiniciarla. Se verificaron la lógica de cambio
de padre y la acción de mover a raíz. Quedó sin comprobación directa el
arrastre nativo y el arranque del ejecutable distribuido por doble clic.

Para reproducir esa comprobación, extraer `build/EnlaceNocturnoEditor-etapa3.zip`,
abrir el ejecutable, crear una entidad vacía y arrastrar **Pedestal** al
centro de su fila. El pedestal y el cubo superior deben conservar su posición
visual y quedar anidados. Al deshacer y rehacer debe cambiar la jerarquía
sin saltos en pantalla. Arrastrar la vacía sobre el cubo superior debe
impedir el ciclo. Soltar el pedestal en el fondo debe devolverlo a la raíz.
