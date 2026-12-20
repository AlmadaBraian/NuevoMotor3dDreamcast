# Enlace Nocturno Editor · Etapa 5

## Resultado y alcance

El editor importa un **modelo estático nuevo** por operación. La biblioteca lo conserva en memoria. Arrastrarlo o colocarlo crea una sola entidad raíz, incluso si la representación de origen contiene varios niveles de nodos. La importación no edita archivos ni reemplaza recursos existentes.

El repositorio estaba limpio al comenzar, en la rama Interfaz_grafica, un commit por delante del remoto. Se consultaron README, ARCHITECTURE, PROJECT_FORMAT, ROADMAP, SCENE_MODEL, TECHNICAL_DECISIONS, PROTOTIPO e INFORME_ETAPA4. Los dos informes en research sobre Blender y glTF informan la política de identidad. En particular, duplicar datos puede copiar identificadores, una imagen puede tener varios consumidores y el viaje de ida y vuelta de propiedades depende de la herramienta y del tipo de elemento.

El alcance sigue A-16, A-28, A-37, A-49, A-67 y A-97 a A-101. El registro es provisional. No se cierra P-09 ni se establece un contrato final para Blender, catálogos, representaciones o reconciliación.

## Elección del lector

| Candidato | Integración, validación y mantenimiento |
|---|---|
| [cgltf v1.15](https://github.com/jkuhlmann/cgltf/releases/tag/v1.15) | MIT. Una cabecera C99 compatible con la compilación C++17. Incluye el análisis GLB/glTF, validación estructural mediante cgltf_validate y lectura de accesores. Permite controlar el suministro de bytes y la liberación. Actualización manual de una versión fijada. |
| [TinyGLTF 2.9.5](https://github.com/syoyo/tinygltf/tree/v2.9.5) | MIT. Cabecera C++11 utilizable con C++17, JSON de nlohmann y, por defecto, bibliotecas stb para imágenes. Ofrece errores y avisos y permite sustituir la carga de imágenes. Requeriría mantener esa configuración y revisar los cambios de API entre ramas. |
| [fastgltf](https://github.com/spnda/fastgltf) | MIT. Lector con validación explícita y simdjson. La rama [0.9.x](https://github.com/spnda/fastgltf/releases/tag/v0.9.1) conserva C++17. Las posteriores requieren C++20. Mantener esa rama o cambiar el estándar supone más trabajo para este ensayo. |

Los tres permiten separar lectura y dibujo sin depender de Qt ni OpenGL en el lector de terceros. Se eligió **cgltf** por la integración pequeña y el control sobre dependencias externas. No se midió rendimiento comparativo. Se incorporó exclusivamente [cgltf.h](https://github.com/jkuhlmann/cgltf/blob/v1.15/cgltf.h), con licencia MIT, copyright de Johannes Kuhlmann y aviso incluido en la distribución. SHA-256 de la cabecera `E378A21C084BF1F288BB799DE827BB26906EFB024255F1ECF1705EA13F11C6EC`.

El adaptador reutiliza Qt Core y Gui existentes para rutas Unicode, comprobaciones JSON del perfil, UUID y decodificación PNG/JPEG. No se añadió otro lector glTF ni una DLL de importación. El generador de ejemplos solo usa la biblioteca estándar de Python. La compilación y ejecución del editor no dependen de Python.

## Flujo de datos

1. **Inspección.** La operación de lectura examina versión, estructura y características. Comprueba las longitudes de vistas y accesores antes de validar los datos. Resuelve dependencias locales, datos base64 y bloques BIN. Los problemas de archivos, referencias y funciones incompatibles generan diagnósticos. El lector conserva los originales y nunca descarga URI remotas.
2. **Conversión neutral.** `en_import` devuelve un `StaticModel` por valor. Las imágenes contienen bytes RGBA, los materiales referencian imágenes y las mallas conservan primitivas con vértices e índices. Los nodos conservan padre, matriz local y enlace a malla. Se usa un sistema diestro en metros con Y arriba. Las matrices glTF se pasan a filas contiguas con vectores columna. La composición es padre por local.
3. **Identidad.** El modelo agregado usa la referencia geométrica tipada MeshRef del editor, con catálogo de prueba y UUID de recurso nuevo. Las mallas, materiales e imágenes internos reciben pares de UUID de padre y subrecurso. Se trata de una asignación local provisional. No se exponen como fichas independientes. Los índices son enlaces dentro del modelo. Los nombres y las rutas sirven para presentar y localizar. Los extras provocan un aviso y no se usan para reconocer ni fusionar identidades. No hay recuperación de correspondencias ni conciliación de colisiones de identificadores externos.
4. **Publicación.** Se construye la representación temporal antes de añadir la ficha. El usuario puede cancelar ante avisos. Geometry prepara los triángulos en memoria temporal, calcula límites, transforma normales por la inversa transpuesta y corrige la orientación reflejada. Una instancia conserva su propia transformación de escena. El modelo publicado se comparte como datos constantes. La creación de entidades sigue el historial de la etapa 4.
5. **Dibujo y herramientas.** El viewport conserva un buffer compartido y una caché de texturas por imagen. La expansión de triángulos se hace por nodo del modelo una vez por recurso. Las instancias de escena reutilizan esos tramos. El contorno de modelos usa stencil y desplazamiento en pantalla. La selección usa triángulos, doble cara y alfa. El encuadre toma el centro y radio de los límites transformados. Las miniaturas proyectan una muestra de triángulos con color de material, sin texturas. La vista previa verde usa la geometría del recurso.

## Perfil admitido y límites

- glTF 2.0 en JSON o GLB, con una escena o raíces sin escena declarada. Triángulos indexados o secuenciales, varias mallas y primitivas, matrices o TRS, mallas compartidas y normales de cara generadas si faltan. UV de base TEXCOORD_0.
- Color base RGBA, PNG/JPEG externos o incorporados, repetición, espejo, límite de borde, doble cara, OPAQUE, MASK, BLEND y KHR_materials_unlit. Sombreado sencillo y color aproximado. No se calcula iluminación PBR ni el efecto de metalicidad o rugosidad. Los canales adicionales de material y filtros de sampler explícitos generan avisos. El recorte en CPU toma un texel y puede diferir del filtrado de la GPU. BLEND ordena secciones por centro, con posibles errores en intersecciones.
- Se rechazan animaciones, skins, morph targets, compresión, atributos de color por vértice, accesores dispersos, topologías distintas de triángulos, escenas múltiples, extensiones declaradas fuera del perfil y texturas base que requieran otro juego UV. El perfil es conservador incluso con extensiones opcionales. No se importan cámaras. La comprobación no sustituye a un validador completo de la especificación.
- Archivos externos dentro de la carpeta del modelo o sus subcarpetas. Sin rutas absolutas ni ascensos. Límite de 128 MiB de archivos leídos, 128 imágenes de hasta 4096 por lado y 32 millones de píxeles en total. Hasta 50 000 nodos, profundidad inferior a 256, cuatro millones de vértices más índices de origen, tres millones de vértices expandidos por modelo y ocho millones en el visor. Importación síncrona y selección por CPU. Modelos grandes pueden demorar la interfaz. La subida a GPU es diferida y depende de la memoria disponible.
- No hay persistencia, backend de catálogo, actualización automática, reproducción, exportación ni simulación. El encuadre mantiene los límites de distancia de la cámara de ensayo.

## Pruebas y ejemplos

Release en Windows x64 con CMake, Ninja, MinGW, Qt 6.12.1 y OpenGL 3.3. La ejecución final de CTest aprobó **6 de 6 en 6,93 s**. Se repitió import_model con capturas y en una copia del ZIP extraído con Qt6Test.dll y el ejecutable de prueba añadidos, sin el kit Qt ni MinGW en PATH. Ambas ejecuciones pasaron. El ensayo con DLL distribuidas leyó los ejemplos desde tests/models. La verificación de interfaz se hizo mediante Qt Test y revisión de capturas, sin sesión manual de usuario.

| Prueba | Resultado |
|---|---|
| scene | Pasó. Identidades y transformaciones |
| manipulation | Pasó. Intersecciones, cámara y manipuladores existentes |
| editor | Pasó. Ventana, herramientas, renderizado e historial |
| entities | Pasó. Edición de jerarquía, acciones y metadatos |
| assets | Pasó. Primitivas, biblioteca y colocación. Se eligió Continua por texto al añadir el nuevo botón |
| import_model | Pasó. Lectura, fallos, selector de archivos, biblioteca intacta ante textura ausente, coincidencia de imágenes, búsqueda, vista previa, instancias, inspector, selección, historial, encuadre, colocación libre, continua ajustada y entrega sobre tejado |

El ensayo del faro usa 13 nodos, seis mallas y un tejado con dos primitivas. Los soportes reutilizan malla. La prueba verifica la altura del tejado, la selección geométrica y el cambio de escala independiente. Los manipuladores se comprueban en la suite anterior. No se ensayó cada eje manualmente sobre un faro ni se probó una colección externa de producción.

| Archivos en tests/models y en Modelos del portable | Uso |
|---|---|
| Cubo.gltf | Malla sencilla indexada con datos incorporados |
| Faro.gltf, Faro.bin y Mosaico.png | Jerarquía, datos y textura externos, vidrio BLEND |
| Faro.glb y FaroDatos.gltf | La misma estructura con BIN e imagen en vista de búfer, o con dos URI base64 |
| Extras.gltf | Advertencia sobre identidad no verificada |
| Mascara.gltf | Material de doble cara totalmente recortado a propósito. No debe ser seleccionable por triángulo |
| Invalido, Referencia, SinBuffer y SinTextura, con extensión .gltf | Rechazos por JSON, índice de malla y dependencias ausentes |
| Animacion, Esqueleto, Morph y Extension, con extensión .gltf | Rechazos por características no admitidas |

Regeneración mediante `python tests/generate_models.py`. Compilación, ejecución y empaquetado en [PROTOTIPO.md](PROTOTIPO.md).

## Archivos

**Creados** · src/import/Gltf.cpp y Gltf.h, src/scene/StaticModel.h, third_party/cgltf/cgltf.h y LICENSE.txt, tests/ImportTest.cpp, tests/generate_models.py, los 16 archivos de tests/models indicados arriba e INFORME_ETAPA5.md.

**Modificados** · CMakeLists.txt, PROTOTIPO.md, src/editor/Assets.cpp, Geometry.cpp, Geometry.h, MainWindow.cpp, Style.h, Viewport.cpp, Viewport.h y tests/AssetsTest.cpp.

**Entregables en build** · portable-etapa5, EnlaceNocturnoEditor-etapa5.zip, Modelos-etapa5.zip, Capturas-etapa5.zip y los PNG biblioteca, previa, instancias y encuadre en etapa5. Los 39 archivos extraídos coincidieron por SHA-256 con la carpeta portable. SHA-256 del ZIP de distribución `C6736832154119BA02E511B2A074DE3DEF7B71F1FAAED6A623C492075ABE309E`.

Los documentos oficiales, los prototipos históricos y DreamSDK permanecen sin cambios. No se realizaron commits ni push.
