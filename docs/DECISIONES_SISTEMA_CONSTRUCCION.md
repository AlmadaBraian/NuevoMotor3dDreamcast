# Enlace Nocturno — Decisiones del sistema de construcción visual de escenarios

**Fecha:** 29/12/2026<br>
**Autor del proyecto:** Braian Almada<br>
**Estado:** alcance funcional aprobado; consolidación temática de las 54 decisiones A01–F06 y hoja de ruta CON-1–CON-10.<br>
**Registro global propuesto:** A-148 (verificar disponibilidad en los documentos oficiales antes de asignarlo).<br>
**Plataforma de autoría inicial:** editor Windows; Dreamcast como plataforma objetivo, con validación técnica diferenciada.

## 1. Alcance y naturaleza de esta consolidación

El autor decidió priorizar la construcción visual de escenarios después de completar CAM-8, antes de abordar las animaciones. El editor debe permitir construir, texturizar, modificar y probar escenarios propios sin depender de un modelador externo para sus elementos arquitectónicos habituales. Los modelos complejos se podrán seguir creando fuera del editor e importando mediante el catálogo existente.

Las 54 decisiones temáticas fueron aprobadas expresamente en la conversación de diseño. El plan CON-1–CON-10 también fue aprobado por el autor. Este documento reúne los 54 temas, el sentido funcional recuperado y el registro de los intervalos de aprobación. **No es una transcripción literal de los 2.092 incisos numerados vigentes**: no se dispone del texto individual íntegro de todos ellos para cotejarlo. La redacción de cada bloque es una síntesis editorial, no una nueva serie de subreglas ni una sustitución normativa de las redacciones aprobadas. Los títulos se normalizaron para facilitar la navegación. La recuperación de las formulaciones originales completas queda como pendiente documental, no como un requisito para retrasar las capacidades inequívocas de CON-1. Si surge una discrepancia sustancial, prevalecen las decisiones originales del autor; no se debe resolver mediante una suposición ni registrar como aprobada una nueva regla.

**Excepción importante:** la revisión explícita de C05 (puertas) y C06 (ventanas) suprime el alcance excesivo de las propuestas detalladas originales. Debe mantenerse la versión simplificada, sin recuperar los requisitos descartados ni volver a repetir sistemas comunes. El autor pidió expresamente aplicar ese criterio de simplicidad a las decisiones siguientes.

No se autoriza por este documento una arquitectura técnica definitiva, una dependencia nueva, una migración irreversible, la publicación en GitHub ni el inicio de animaciones. La aprobación del diseño no equivale a afirmar que sus funciones ya estén implementadas o verificadas en Dreamcast.

## 2. Principios transversales

- **Herramienta de creación de juegos, no sustituto de Blender.** Priorizar operaciones útiles para construir escenarios, con herramientas sencillas y resultados visibles. Mantener importación de modelos externos para casos complejos.
- **Construcción híbrida.** Dibujar libremente, utilizar medidas exactas, activar voluntariamente ajustes de cuadrícula y anclajes y reutilizar módulos. No forzar todo el escenario a una cuadrícula.
- **Separación de responsabilidades.** Entidades, geometría visible, imagen, textura, material, UV, superficie transitable, restricciones, conexiones y tratamiento de cámara son conceptos distintos; pueden asociarse expresamente sin confundirlos.
- **Reutilización.** Usar catálogo, identificadores, jerarquía, transformaciones, referencias, historial, plantillas, persistencia, diagnóstico, renderizado, navegación y cámaras existentes. Compartir las herramientas de edición entre tipos de elementos; no crear versiones duplicadas para cada categoría.
- **Edición no destructiva cuando corresponda.** Mantener los parámetros y relaciones de autoría necesarios, separar datos autoritativos de resultados derivados, conservar un estado válido ante fallos y validar las modificaciones antes de su confirmación.
- **Experiencia visual.** Dibujo con ratón, previsualización, edición numérica, ajuste, anclaje, confirmación, cancelación y deshacer/rehacer siguiendo los mecanismos existentes. Organizar controles con claridad, con opciones avanzadas cuando sean necesarias y sin duplicar paneles.
- **Integración funcional.** El mismo escenario sirve para exploración libre, movimiento táctico y Playtest. Cambios visuales, de movimiento y de cámara se coordinan mediante asociaciones explícitas e invalidación de derivados.
- **Compatibilidad.** Conservar escenas, funciones y recursos anteriores. Si un formato cambia, aplicar los mecanismos de compatibilidad, preservación, diagnóstico, respaldo y autorización vigentes.
- **Desarrollo incremental.** Mantener una versión utilizable en cada entrega. Separar disponibilidad en Windows, compatibilidad estimada para Dreamcast y comprobación real de la plataforma.

## 3. Bloque A — Figuras y construcción geométrica (12 decisiones)

### A01 — Modelo de construcción híbrido

**Aprobación:** alternativa D, sin modificaciones.

Combinar construcción libre, ajuste opcional a cuadrícula y construcción modular. Permitir la colocación y creación mediante coordenadas o interacción directa, sin condicionar toda la geometría a casillas tácticas o a un tamaño de módulo. La cuadrícula de edición es una ayuda de autoría; la cuadrícula táctica sigue siendo independiente. Los elementos paramétricos y los importados pueden coexistir en una misma escena.

### A02 — Figuras planas

**Aprobación:** A02.01–A02.14.

Construir rectángulos, cuadrados, triángulos, círculos, elipses, polígonos regulares, polígonos libres, trapecios y semicírculos. Admitir dibujo visual y valores numéricos, dimensiones y segmentación de las curvas cuando corresponda. La construcción puede realizarse sobre planos horizontales, verticales, inclinados o caras de referencia. Conservar la posibilidad de definir la orientación y posición de la figura, previsualizarla y corregirla sin obligar a introducir todos sus vértices manualmente.

### A03 — Figuras tridimensionales

**Aprobación:** A03.01–A03.18.

Incluir primitivas geométricas útiles: cubos, prismas rectangulares, cilindros, conos, pirámides, esferas, prismas triangulares y poligonales, semiesferas y sus variantes truncadas o elipsoidales cuando correspondan. Configurar dimensiones, orientación, posición y número de segmentos aplicables. Las caras o regiones diferenciables podrán recibir materiales independientes. Las figuras generadas se integran con selección, transformaciones, catálogo cuando proceda y edición del escenario; no se exige reproducir todas las herramientas de un modelador.

### A04 — Extrusión y espesores

**Aprobación:** A04.01–A04.22.

Generar volúmenes a partir de perfiles planos mediante extrusión recta o direccional, variación de escala y recorridos cuando corresponda. Definir espesor, dirección, referencia de crecimiento (desde una cara, al otro lado o centrado), extremos abiertos o cerrados y variantes huecas compatibles. Mantener las referencias, el perfil de origen y los parámetros de la operación mientras se requiera editar paramétricamente. Diferenciar caras resultantes para la asignación de materiales; permitir consolidar la geometría explícitamente cuando sea necesario.

### A05 — Edición geométrica

**Aprobación:** A05.01–A05.30.

Seleccionar y editar elementos completos, vértices, bordes y caras de la geometría que admita dicha edición. Reutilizar transformaciones y ayudas comunes; contemplar operaciones como mover, insertar, eliminar, fusionar, alinear, biselar, redondear y crear contornos interiores según el tipo de geometría. Diferenciar topología de autoría y triangulación interna de renderizado. Preservar materiales y UV en la medida en que sean compatibles; diagnosticar la pérdida o incompatibilidad en lugar de ocultarla. Las operaciones deben conservar un estado geométrico válido o rechazar su confirmación de forma comprensible.

### A06 — Transformaciones, medidas y pivotes

**Aprobación:** A06.01–A06.32.

Diferenciar dimensiones geométricas de las transformaciones de entidad. Admitir posición, rotación, escala y reflejo, mediante controles gráficos y numéricos. Trabajar con referencias de mundo, locales, de vista o personalizadas cuando corresponda. Configurar pivotes y referencias de transformación; usar medidas exactas y expresiones numéricas compatibles con la interfaz. Diferenciar modificación de cada elemento y transformación de una selección múltiple como conjunto. Ofrecer aplicación o restablecimiento de transformaciones según el modelo existente, sin perder referencias o alterar entidades involuntariamente.

### A07 — Combinación y operaciones geométricas

**Aprobación:** A07.01–A07.35.

Contemplar unión, diferencia, intersección y diferencia simétrica para geometrías 2D o 3D compatibles. Distinguir agrupación, combinación de representaciones y unión geométrica efectiva: agrupar no elimina identidades ni implica fusionar topología. Permitir dividir, separar o extraer partes cuando corresponda. Conservar parámetros y referencias en operaciones no destructivas, y permitir consolidación explícita. Mantener o resolver materiales de las regiones resultantes y diagnosticar geometrías degeneradas, incompatibilidades y resultados vacíos o indeterminados. No ampliar tolerancias geométricas silenciosamente.

### A08 — Huecos y recortes

**Aprobación:** A08.01–A08.37.

Utilizar perfiles de recorte sobre elementos compatibles y permitir recortes completos, parciales, abiertos hacia un borde o internos; controlar posición, orientación y profundidad. Conservar relación con el elemento anfitrión y los parámetros del recorte cuando sea editable. Contemplar recortes múltiples, contornos y marcos o terminaciones cuando se soliciten. Resolver superposiciones mediante operaciones geométricas comunes; no exigir al autor reconstruir manualmente todo el objeto para abrir un hueco. La abertura visual, el tratamiento de material y el eventual efecto sobre navegación son independientes.

### A09 — Ajuste, anclaje y referencias espaciales

**Aprobación:** A09.01–A09.40.

Ofrecer ajuste voluntario a cuadrícula y referencias como vértices, bordes, puntos medios, centros de caras, intersecciones y pivotes compatibles. Diferenciar ajuste momentáneo, alineación puntual y vínculo persistente. Admitir planos y ejes de referencia, selección explícita del objetivo, prioridad entre candidatos y diagnóstico de anclajes incompatibles. Conservar vínculos válidos al editar; detectar dependencias y evitar ciclos. Mantener el encaje espacial exacto que ya se necesita para conectar superficies, sin tratar una aproximación visual como coincidencia certificada.

### A10 — Subdivisión y segmentación

**Aprobación:** A10.01–A10.40.

Subdividir figuras o regiones mediante divisiones horizontales, verticales, cuadrículas, diagonales y contornos irregulares compatibles. Distinguir regiones destinadas a edición/materiales de una subdivisión geométrica efectiva; una división visual no implica por sí misma cortar el objeto ni modificar su comportamiento. Conservar parámetros, dimensiones, referencias y asignaciones de material y UV cuando sea posible. Utilizar la misma base de segmentación en los elementos arquitectónicos.

### A11 — Autoría paramétrica e historial de operaciones

**Aprobación:** A11.01–A11.42.

Diferenciar el historial de construcción de un elemento (perfiles, operaciones, parámetros y dependencias) del historial general de deshacer/rehacer. Permitir editar valores autoritativos y regenerar resultados derivados; compartir parámetros en los ámbitos compatibles y admitir expresiones numéricas sin ejecutar código arbitrario. Detectar dependencias inválidas o ciclos; conservar el último estado válido e identificar resultados desactualizados cuando la regeneración no pueda completarse. Permitir convertir explícitamente a geometría consolidada. La exportación puede usar representaciones derivadas o consolidadas, sin eliminar accidentalmente la autoría del proyecto.

### A12 — Organización y selección de geometría

**Aprobación:** A12.01–A12.42.

Integrar elementos con identidades, jerarquía, grupos y capas de organización; permitir visibilidad, bloqueo, aislamiento y uso como referencia en la edición. Seleccionar mediante jerarquía o viewport, con filtros y alternativas ante elementos superpuestos. Diferenciar agrupaciones, instancias y duplicados independientes; preservar o remapear referencias según las reglas existentes. Las capas editoriales son ayudas de organización, no determinan automáticamente el renderizado de juego ni la transitabilidad. Respetar los vínculos y dependencias al modificar o eliminar elementos.

## 4. Bloque B — Materiales y texturas (12 decisiones)

### B01 — Modelo común de imágenes, texturas y materiales

**Aprobación:** B01.01–B01.30.

Diferenciar el recurso de imagen, su utilización como textura, el material que define su apariencia y su aplicación sobre geometría o regiones. Admitir imágenes reutilizables y materiales separados o compartidos; permitir configuraciones particulares donde corresponda. Preservar identidad, procedencia y referencias del catálogo, sin sustituir indiscriminadamente recursos que coincidan visualmente. Reutilizar las capacidades existentes de glTF y representar los materiales importados sin perder silenciosamente sus propiedades.

### B02 — Biblioteca e importación de texturas

**Aprobación:** B02.01–B02.48.

Incorporar imágenes a la biblioteca mediante selección de archivos, lotes y carpetas o arrastre cuando el flujo lo admita. Mostrar miniaturas, dimensiones, procedencia y disponibilidad; facilitar organización, filtros, búsqueda y previsualización. Gestionar duplicados, formatos y errores mediante el catálogo y validadores existentes. Los formatos de entrada y las conversiones deben verificarse según los importadores y plataformas; no confundir un formato candidato con uno efectivamente implementado. Permitir reutilizar una textura en varios objetos sin copias innecesarias del recurso.

### B03 — Asignación y edición de materiales sobre geometría

**Aprobación:** B03.01–B03.50.

Asignar materiales a objetos completos, componentes, caras o regiones compatibles. Resolver de forma explícita las asignaciones particulares respecto de una asignación general (prevalencia de la más específica donde corresponda). Proporcionar selección visual, aplicación, reemplazo, recogida del material de otra superficie y aplicación repetida mediante herramientas comunes. Permitir modificar las propiedades de una aplicación sin alterar todas las demás salvo que se esté editando conscientemente el recurso compartido. Admitir geometría generada e importada, preservar sus referencias y ofrecer una vista previa inmediata.

### B04 — Proyección y mapeado de texturas

**Aprobación:** B04.01–B04.52.

Usar mapeado planar, por caja, cilíndrico, esférico y UV explícitas según la geometría; contemplar proyecciones adicionales como triplanar donde sean técnicamente viables. Admitir estiramiento, repetición por cantidad o medida física y referencias de proyección locales, globales o compartidas. Permitir continuidad visual entre elementos compatibles sin imponer una única escala a todo el proyecto. Conservar conjuntos UV de geometría importada y no reemplazarlos sin una acción explícita. Diferenciar coordenadas derivadas por proyección y coordenadas editadas directamente.

### B05 — Transformaciones de textura

**Aprobación:** B05.01–B05.56.

Editar escala, número de repeticiones, rotación, desplazamiento, reflejo y pivote del mapeado. Diferenciar transformación de la textura y transformación geométrica. Configurar los modos de repetición o borde compatibles y mantener las proporciones cuando se elija. Permitir valores independientes por aplicación y configuraciones compartidas, con orden de transformaciones coherente y previsualización sobre la figura. Mantener la relación de estas operaciones con proyección y UV sin modificar por error el archivo de imagen original.

### B06 — Edición de coordenadas UV

**Aprobación:** B06.01–B06.64.

Ofrecer un editor UV adecuado a las necesidades del motor: selección de puntos, bordes, caras e islas; desplazamiento, giro, escala, alineación y ajuste. Contemplar costuras, desplegado, separación y empaquetado de islas, densidad de texel, ajuste a píxeles y bloqueos. Admitir preparación de atlas y diagnóstico de UV incompatibles o pérdidas. Preservar UV importadas y diferenciar la edición de coordenadas de las transformaciones no destructivas de aplicación. El alcance avanzado se implementará de forma progresiva; no es requisito íntegro para la primera aplicación de texturas.

### B07 — Apariencia, sombreado y transparencia

**Aprobación:** B07.01–B07.76.

Contemplar materiales sin iluminación, modelos de sombreado clásicos y materiales PBR en la medida en que estén admitidos por los renderizadores y perfiles. Incluir color, mapas de textura compatibles, color por vértice donde proceda, emisión, caras dobles, filtros y niveles de detalle de textura. Diferenciar opaco, máscara alfa y mezcla/transparencia, con sus limitaciones de ordenación y visualización. No confundir emisión visual con iluminación real del escenario. Diagnosticar propiedades no representables en una plataforma y evitar prometer equivalencia entre Windows y Dreamcast.

### B08 — Capas y composición de materiales

**Aprobación:** B08.01–B08.84.

Permitir construir apariencias mediante capas ordenadas, con sus texturas, máscaras, mezclas, grupos y parámetros. Contemplar máscaras pintadas o derivadas cuando correspondan y diferencias entre composición estática y dinámica. Conservar las fuentes de autoría, realizar precomposición o consolidación cuando sea necesario y validar el efecto sobre la calidad y los límites del destino. Las capas de material no equivalen a capas editoriales de entidades ni a obstáculos físicos. No obligar a reproducir todas las capas de forma dinámica si un resultado estático aprobado es suficiente.

### B09 — Texturización automática y patrones

**Aprobación:** B09.01–B09.88.

Definir reglas reutilizables para aplicación automática de texturas, variantes, patrones y transiciones, tanto en geometría alineada a cuadrícula como en geometría libre cuando el contexto lo permita. Permitir condiciones, prioridades y variaciones reproducibles; ofrecer previsualización y alternativas manuales. Distinguir automatización visual de modificación geométrica. Mantener las reglas y fuentes editables y permitir consolidar resultados para una plataforma. No aplicar cambios a superficies excluidas o asignaciones manuales sin la política correspondiente.

### B10 — Calcomanías (decals) y detalles superficiales

**Aprobación:** B10.01–B10.94.

Permitir detalles visuales mediante plano texturizado, proyección sobre geometría o composición consolidada, según el caso. Configurar posición, orientación, dimensiones, receptor compatible, profundidad y orden de representación; admitir anclaje, distribución y control de solapamientos donde corresponda. Diferenciar calcomanía de modificación de geometría o material base. Prever variantes estáticas y dinámicas con límites explícitos según plataforma; usar mecanismos existentes de selección y edición. Una calcomanía no crea por sí misma colisión, abertura o evento.

### B11 — Plantillas y reutilización de materiales

**Aprobación:** B11.01–B11.106.

Crear materiales y configuraciones reutilizables en el catálogo, con plantillas versionadas, instancias, variantes y personalizaciones. Mantener una relación directa de herencia definida, evitar dependencias cíclicas y distinguir valores heredados de propios. Permitir actualizar todas las instancias o las seleccionadas, recuperar valores heredados, cambiar versión y desvincular conservando la configuración. Reutilizar el mecanismo común de plantillas y referencias entre catálogos. Considerar la deduplicación de representaciones de ejecución sin fusionar las identidades de autoría.

### B12 — Preparación y compatibilidad de materiales por plataforma

**Aprobación:** B12.01–B12.156.

Definir perfiles de destino y transformar las representaciones de textura/material según las capacidades verificadas. Considerar formatos y recursos de Dreamcast como RGB565, ARGB1555, ARGB4444, paletas PAL4/PAL8 y compresión VQ como opciones a evaluar, no como selección definitiva o garantía de soporte. Contemplar dimensiones, cuantización, paletas, niveles de detalle, atlas, precomposición, memoria, residencia y presupuesto de recursos. Diferenciar recursos fuente, derivaciones y artefactos exportados. Informar conversiones, pérdidas, incompatibilidades y alternativas; aplicar los mecanismos de autorización y validación de exportación existentes. Verificar resultados del hardware o emulador por separado de la previsualización de Windows.

## 5. Bloque C — Construcción arquitectónica (12 decisiones)

### C01 — Pisos

**Aprobación:** C01.01–C01.84.

Construir pisos mediante figuras, dibujo libre, cuadrícula opcional o módulos. Admitir representación plana y volumétrica con espesor; utilizar la cara superior como referencia habitual de altura, de forma que el espesor pueda crecer sin desplazar involuntariamente la superficie superior. Contemplar pavimentos compuestos, capas o regiones, huecos y materiales por caras. Permitir anclar el contorno a referencias arquitectónicas y editarlo mediante las herramientas geométricas comunes. Generar una superficie de apoyo de jugabilidad solamente cuando se indique, manteniendo identidad y asociación explícitas. Un piso puramente visual sigue siendo posible.

### C02 — Paredes

**Aprobación:** C02.01–C02.128.

Crear paredes libres, alineadas a cuadrícula, rectas, por tramos o recorridos, curvas y modulares según corresponda. Admitir paredes planas o con espesor y controlar base, altura, longitud, orientación, perfil y referencias de nivel. Considerar el eje central como referencia habitual de espesor, con alternativas de alineación. Materiales independientes por lado y por caras de cierre; posibilidad de elementos compuestos, parámetros editables y aberturas compatibles. Reutilizar anclajes y segmentación. Una pared visible solo se convierte en restricción espacial o de cámara mediante la configuración correspondiente.

### C03 — Segmentos y regiones de paredes

**Aprobación:** C03.01–C03.120.

Dividir paredes en regiones horizontales, verticales, por cuadrícula, diagonales, curvas o contornos libres compatibles. Distinguir cambio visual de material, subdivisión editable y separación física de elementos. Poder configurar regiones por lado, sus materiales y parámetros, la continuidad entre paredes compatibles y la relación con aberturas. Usar las herramientas comunes de edición paramétrica y plantillas, no un sistema independiente que replique A10 o B03. Permitir componer zócalos, franjas y distintos acabados sin fragmentar innecesariamente toda la pared.

### C04 — Aberturas arquitectónicas

**Aprobación:** C04.01–C04.147.

Crear aberturas en paredes y elementos compatibles mediante las operaciones comunes de recorte, perfiles y espesor (A07–A08). Contemplar aberturas atravesantes o parciales y elementos compuestos, posición, medidas, orientación, perfiles y terminaciones opcionales. Posibilidad de duplicar o distribuir aberturas y mantener relaciones paramétricas con el anfitrión. Diferenciar el hueco geométrico, su acabado visual y los elementos colocados en él. No crear automáticamente tránsito o interactividad; esos vínculos se establecen con el bloque F. C04 permanece aprobada: la simplificación posterior se dirige a las herramientas específicas de puertas y ventanas (C05–C06), no revoca las operaciones generales de recorte.

### C05 — Puertas (versión simplificada vigente)

**Aprobación:** simplificación de C05 y C06, expresamente aprobada por el autor; sustituye la formulación detallada anterior de C05.01–C05.208.

Una puerta debe poder resolverse con una representación sencilla: modelo generado mediante dimensiones y materiales básicos o un modelo importado. Una puerta decorativa puede ser solo una textura cuando no necesite interacción. Para abrir y cerrar, la representación móvil debe ser independiente de la pared; si se necesita un paso real, se crea o vincula explícitamente una abertura compatible.

Configurar el pivote, orientación, dirección y recorrido de apertura cuando corresponda; utilizar una rotación, traslación o animación importada si el sistema disponible lo permite. Establecer la pose inicial, visualizar el resultado y reutilizar configuraciones mediante los mecanismos comunes. La interacción, los estados, el movimiento y las restricciones se asocian explícitamente con el sistema de eventos y de jugabilidad; su implementación completa depende de dichos sistemas.

**Fuera del alcance específico:** editor de cerraduras, pomos, bisagras o mecanismos especializados; simulación física de puertas; sistemas de componentes arquitectónicos innecesarios. Los detalles artísticos se pueden integrar en la textura o el modelo, y una puerta compleja se puede importar.

### C06 — Ventanas (versión simplificada vigente)

**Aprobación:** simplificación expresa conjunta de C05 y C06. No se incorpora el borrador extenso de C06 que no fue aprobado.

Tres formas de solución, con elección según el escenario:

- **Textura con transparencia:** colocar sobre una pared plana una textura que tenga transparentes las zonas de cristal, permitiendo ver a través de ellas si la representación y el material no quedan ocultos por superficies opacas.
- **Abertura y plano texturizado:** cuando la pared tenga espesor, otras caras o geometría que impidan ver a través, usar el recorte común de C04/A08 y, si se desea, un plano con textura de marco y cristal. La transparencia visual no perfora automáticamente un volumen sólido.
- **Modelo 3D importado:** para una ventana móvil o de mayor complejidad, utilizar un modelo independiente e integrar los materiales y las operaciones comunes disponibles. Si se necesita apertura/cierre, utilizar los mecanismos simples de movimiento y estados compartidos con C05.

Se permiten generación sencilla, reutilización, materiales y asociaciones explícitas de paso, visibilidad o eventos donde proceda. No se exige editor especializado de cristales, marcos, hojas, bisagras, cierres o mecanismos, ni simulaciones físicas. El ejemplo central indicado por el autor es una textura de ventana cuya zona de cristal sea transparente.

### C07 — Columnas, pilares y vigas

**Aprobación:** C07.01–C07.12.

Construir elementos de soporte visual con perfiles y dimensiones sencillos, posición y altura o definición por dos puntos cuando corresponda. Utilizar primitivas, extrusiones, ajuste/anclaje, materiales e importación existentes. Permitir asignar restricciones de movimiento o cámara por separado. No crear un sistema de cálculo estructural.

### C08 — Habitaciones y pasillos

**Aprobación:** C08.01–C08.13.

Crear habitaciones rectangulares o mediante contornos libres y pasillos mediante recorridos y ancho. Ofrecer generación opcional de piso, paredes y techo, mediante las herramientas ya disponibles. Los elementos generados se pueden editar individualmente y conservar sus referencias. Permitir conectar o ampliar espacios, sin obligar a construir cada tramo manualmente ni crear un subsistema de geometría diferente.

### C09 — Uniones de paredes y elementos

**Aprobación:** C09.01–C09.15.

Resolver encuentros compatibles, incluyendo esquinas L, uniones T, cruces X y ángulos libres. Permitir unión automática, manual o desactivada según la intención del autor. Conservar identidades y referencias, niveles y continuidad de acabado visual cuando proceda. No fusionar sin autorización elementos que deben permanecer independientes ni convertir una unión aparente en conexión de movimiento certificada.

### C10 — Zócalos, molduras y terminaciones

**Aprobación:** C10.01–C10.14.

Representar terminaciones simples mediante regiones texturizadas o geometría generada por perfil y recorrido, usando bordes y herramientas comunes. Configurar medidas, posición, materiales y continuidad. Permitir interrupciones ante aberturas cuando corresponda, y vínculos opcionales con el elemento anfitrión. Los acabados complejos pueden importarse.

### C11 — Cielorrasos y techos interiores

**Aprobación:** C11.01–C11.12.

Crear superficies superiores interiores aplicando las herramientas ya previstas de pisos, planos, volúmenes y materiales. Permitir altura, contorno, aberturas y edición. Facilitar el acceso al interior en el editor mediante ocultación, aislamiento o representación translúcida, sin confundir esa visibilidad de autoría con la de juego. Reutilizar la configuración de cámara para el comportamiento efectivo durante Playtest.

### C12 — Flujo común de herramientas de construcción

**Aprobación:** C12.01–C12.15.

Organizar la construcción mediante un conjunto común de herramientas accesibles, agrupadas por finalidad. Reutilizar selección, previsualización, inspector, edición numérica, medidas, ajuste, anclaje, confirmación, cancelación e historial. Mantener una interfaz legible en español, con contraste, ayuda y acceso intuitivo; evitar que funciones afines queden dispersas en paneles redundantes. La misma operación debe comportarse coherentemente en pisos, paredes, figuras y demás elementos compatibles.

## 6. Bloque D — Construcción vertical y multinivel (6 decisiones)

### D01 — Rampas

**Aprobación:** D01.01–D01.14.

Reutilizar y ampliar la rampa existente y Rampa por borde para generar representaciones planas o con espesor. Configurar bordes o puntos, dimensiones, alturas, pendiente, dirección y materiales. Mantener el encaje y la edición exacta. Permitir una asociación opcional con la superficie de apoyo y regeneración de navegación; conservar herramientas anteriores y no asumir que toda rampa visual es utilizable.

### D02 — Escaleras

**Aprobación:** D02.01–D02.15.

Generar escaleras rectas mediante dimensiones de tramo, ancho, alturas y cantidad o medidas de peldaños, usando geometría común. Composiciones por tramos y soluciones complejas pueden construirse o importarse. Contemplar definir un apoyo funcional sencillo (por ejemplo, una superficie inclinada no visible) cuando sea adecuado para el movimiento existente, distinguiéndolo de la geometría visible; no imponer saltos entre peldaños ni introducir físicas. Las transiciones especiales y animaciones se integrarán cuando existan.

### D03 — Plataformas elevadas

**Aprobación:** D03.01–D03.15.

Reutilizar pisos y figuras para construir plataformas a diferentes alturas, con espesor, materiales, huecos, soportes visuales opcionales y anclajes. Permitir relacionarlas con niveles sin eliminar su independencia. Las superficies de apoyo, restricciones y conexiones se configuran y comprueban expresamente. Conservar escenarios con varios pisos superpuestos.

### D04 — Cubiertas y techos exteriores

**Aprobación:** D04.01–D04.14.

Construir cubiertas sencillas planas, a un agua, a dos aguas y a cuatro aguas, mediante perfiles, pendientes, dimensiones y materiales. Reutilizar extrusión, unión y recortes, y permitir importación de cubiertas complejas. Facilitar la edición bajo el techo con los mecanismos de C11, y separar la apariencia de las asociaciones opcionales de apoyo y restricciones.

### D05 — Puentes y pasarelas

**Aprobación:** D05.01–D05.13.

Crear pasarelas y puentes rectos, horizontales o inclinados, mediante puntos, bordes y medidas. Reutilizar pisos, rampas y materiales; permitir elementos complementarios sencillos o importados. Mantener su identidad independiente de las superficies de llegada. Configurar opcionalmente la superficie de apoyo y verificar las conexiones mediante el motor existente. Las variantes móviles o especiales requieren integración futura con estados y eventos.

### D06 — Gestión de niveles

**Aprobación:** D06.01–D06.16.

Organizar escenarios mediante niveles de referencia y alturas, facilitando filtrado, visibilidad, aislamiento y edición. Un elemento puede no pertenecer a un nivel o relacionarse con varios cuando proceda. El nivel no obliga a una única altura ni impide geometría inclinada o continua. Modificar o eliminar un nivel no debe destruir automáticamente los elementos asociados. Separar organización editorial, renderizado y la topología efectiva de las superficies transitables.

## 7. Bloque E — Composición modular (6 decisiones)

### E01 — Creación de módulos reutilizables

**Aprobación:** E01.01–E01.14.

Crear un módulo a partir de elementos seleccionados, preservando los originales y almacenando las referencias, propiedades, transformaciones relativas y dependencias necesarias. Poder incluir geometría, materiales y otros elementos de autoría, e incluir asociaciones de jugabilidad de manera explícita. Mantener identidad y soporte de módulos anidados sin ciclos. Reutilizar el catálogo y el sistema de plantillas/instancias.

### E02 — Biblioteca de módulos

**Aprobación:** E02.01–E02.14.

Organizar módulos en una biblioteca con categorías, búsqueda, previsualización, medidas y referencias útiles. Permitir seleccionar un módulo y reutilizarlo en la escena mediante las herramientas de colocación. Mostrar disponibilidad y dependencias; no introducir un catálogo incompatible con el existente.

### E03 — Colocación y conectores de módulos

**Aprobación:** E03.01–E03.15.

Colocar módulos mediante arrastre o interacción en el viewport, de forma libre, sobre cuadrícula o anclada. Admitir puntos de conexión opcionales con posición, orientación y nombre. Permitir ajuste y alineación de conectores compatibles, sin forzar el uso de una malla de módulos ni inferir por ello conexiones de movimiento. Mantener la posibilidad de editar la posición numéricamente.

### E04 — Distribución de elementos

**Aprobación:** E04.01–E04.16.

Distribuir elementos mediante arreglos lineales, matriciales, radiales o siguiendo recorridos. Configurar cantidad, separación, orientación y variaciones compatibles, de forma reproducible cuando corresponda. Conservar las distribuciones paramétricas si se desea editarlas como conjunto, o permitir obtener elementos independientes de manera expresa. Reutilizar instancias y transformaciones.

### E05 — Kits y conjuntos de construcción

**Aprobación:** E05.01–E05.14.

Organizar colecciones de módulos y recursos relacionados para construir un tipo de escenario o estilo. Un kit es una agrupación reutilizable de referencias, no una nueva geometría autoritativa que duplique todos sus recursos. Facilitar localización y aplicación de combinaciones compatibles. Permitir utilizar piezas de distintos kits y conservar la identidad de los recursos.

### E06 — Actualización de módulos e instancias

**Aprobación:** E06.01–E06.15.

Reutilizar el mecanismo común de plantillas versionadas para módulos: actualización selectiva o global, preservación de personalizaciones compatibles, diagnóstico de referencias y dependencias, recuperación y desvinculación. Mantener identidades independientes de instancia y distinguir los parámetros heredados de los particulares. No propagar modificaciones destructivas sin el comportamiento autorizado.

## 8. Bloque F — Integración entre escenario y jugabilidad (6 decisiones)

### F01 — Geometría visual y superficies transitables

**Aprobación:** F01.01–F01.16.

Permitir crear en una misma operación geometría de representación y una superficie funcional asociada si el autor lo selecciona. Debe seguir siendo posible crear, modificar, vincular y desvincular ambas por separado. Actualizar derivados ante modificaciones de una relación activa y diagnosticar incompatibilidades. Reutilizar el sistema de superficies, cuadrícula y movimiento vigente; no derivar tránsito de la apariencia por defecto ni duplicar el motor geométrico.

### F02 — Obstáculos, exclusiones y restricciones

**Aprobación:** F02.01–F02.18.

Permitir generar o asociar restricciones espaciales simplificadas a elementos visuales cuando el autor lo indique, manteniendo alcance horizontal y vertical, referencias y estado. Compartirlas entre exploración libre y movimiento táctico según sus contratos. Los elementos pueden ser visuales, estáticos o dinámicos según sus asociaciones; no asumir que textura, transparencia, volumen visual o material implican por sí mismos bloqueo. Reutilizar diagnósticos, exclusiones e invalidación del sistema existente.

### F03 — Conexiones y transiciones

**Aprobación:** F03.01–F03.18.

Diferenciar continuidad geométrica comprobada entre apoyos compatibles (ya disponible) de transiciones especiales declaradas, como escalera, salto, caída, escalada o ascensor según los sistemas previstos. Reutilizar las reglas vigentes de movimiento, perfiles, apoyos y conexiones. El escenario puede definir referencias espaciales para esas transiciones; su ejecución mediante estados, eventos y animaciones será integrada cuando los sistemas correspondientes estén disponibles. No inferir conexiones por mera superposición o cercanía visual.

### F04 — Estados y elementos dinámicos

**Aprobación:** F04.01–F04.16.

Permitir asociar representaciones y restricciones a estados de elementos del escenario, como puerta abierta/cerrada o elemento destruido, mediante relaciones explícitas. Integrar animaciones, eventos, transiciones y actualización de navegación cuando existan; preparar referencias sin construir un sistema duplicado de eventos o animación. Admitir cambios visuales y variantes sin exigir simulación física. Distinguir estado de autoría y estado temporal de juego.

### F05 — Integración con cámaras

**Aprobación:** F05.01–F05.15.

Reutilizar A-147 para vincular los elementos del escenario con colisiones de cámara, oclusión, transparencia, ocultación, silueta, recorte, grupos y exclusiones compatibles. Separar las restricciones de cámara de las del personaje y las opciones de visibilidad del editor. Niveles, pisos y habitaciones no deben imponer comportamientos de cámara involuntarios. Respetar los modos de movimiento, permisos y configuraciones de cámara existentes.

### F06 — Validación, diagnóstico y Playtest del escenario

**Aprobación:** F06.01–F06.18.

Reutilizar validadores y diagnósticos del proyecto para detectar geometría inválida, recursos ausentes, dependencias, conflictos de vínculos y discrepancias entre representación y reglas de movimiento. Facilitar inspección visual, superposición de información relevante y comprobaciones en Playtest. Probar los cambios editados, incluso sin guardar, en un estado aislado que no modifica el proyecto original; mantener el funcionamiento de exploración, modo táctico y cámaras. Separar diagnósticos de autoría, compatibilidad por plataforma y verificación efectiva del exportado. No exigir que todos los elementos visuales sean transitables o interactivos.

## 9. Hoja de ruta aprobada CON-1–CON-10

La siguiente división es incremental, no una nueva especificación de todos los incisos. Cada entrega debe ser utilizable en el editor. Las capacidades transversales (selección, guardado, deshacer, diagnóstico y relaciones funcionales) se incorporan en cuanto sean necesarias para la entrega, sin esperar a CON-9 o CON-10. No comenzar una etapa siguiente hasta la evaluación del incremento actual, salvo autorización expresa del autor.

| Incremento | Objetivo funcional | Resultado visible |
|---|---|---|
| CON-1 | Pisos, paredes, materiales y texturas básicas. | Dibujar pisos y paredes, aplicar imágenes, ajustar dimensiones y texturas, guardar/reabrir y recorrer una escena por F5, con relaciones tácticas/obstáculos explícitas. |
| CON-2 | Figuras 2D/3D, extrusión y edición geométrica. | Crear primitivas, extruir perfiles y editar la geometría con selección y transformaciones comunes. |
| CON-3 | Materiales y mapeado avanzados; transformaciones y UV. | Mayor control sobre la apariencia, proyecciones, repetición, UV y materiales reutilizables. |
| CON-4 | Segmentación, operaciones geométricas, aberturas, puertas y ventanas. | Construir divisiones y huecos, puertas sencillas y ventanas transparentes o importadas, respetando C05/C06 simplificadas. |
| CON-5 | Habitaciones, pasillos, columnas, vigas, cielorrasos y terminaciones. | Componer interiores completos y uniones mediante herramientas comunes. |
| CON-6 | Rampas, escaleras, plataformas, cubiertas, puentes y niveles. | Construir escenarios verticales y multinivel con apoyos vinculados cuando se soliciten. |
| CON-7 | Módulos, biblioteca, kits y distribución. | Reutilizar piezas y conjuntos, anclarlos, distribuirlos y actualizarlos. |
| CON-8 | Composiciones de material, texturización automática y calcomanías. | Crear acabados complejos y detalles visuales con automatización opcional. |
| CON-9 | Integración de construcción con jugabilidad y cámaras. | Refinar relaciones con navegación, restricciones, estados, conexiones y cámaras usando los sistemas existentes. |
| CON-10 | Optimización, validación integral y preparación de exportación. | Evaluar escenarios representativos, rendimiento, compatibilidad de recursos y preparación por plataforma; registrar lo que todavía requiera Dreamcast o subsistemas futuros. |

La distribución técnica precisa de cada inciso se realizará cuando su etapa lo requiera. Las dependencias todavía no implementadas no convierten automáticamente una simulación de editor en capacidad del juego final. Las animaciones no son el siguiente incremento y se mantienen fuera de este plan de construcción visual salvo interfaces o dependencias ya aprobadas.

## 10. Primera entrega funcional: CON-1

El objetivo inmediato es poder construir un escenario texturizado sencillo desde cero, visualizarlo y recorrerlo. No se necesita finalizar el catálogo de primitivas, las operaciones booleanas generales, el editor UV avanzado, las aberturas ni todo el sistema de materiales para conseguirlo.

### Alcance mínimo de la entrega

1. Herramientas de dibujo visual de piso y pared, con previsualización, ajuste/anclaje y edición numérica.
2. Pisos rectangulares y paredes rectas; dimensiones, elevación, altura de pared y espesores aplicables. Reutilizar las figuras y herramientas existentes.
3. Geometría visible con material y textura básica; importación o selección desde la biblioteca existente. Aplicación sobre los elementos y sus caras compatibles, con repetición, escala y orientación.
4. Asociaciones explícitas y opcionales de piso con superficie de apoyo y pared con restricción; conservar la separación de los conceptos y utilizar la navegación existente.
5. Selección, edición, duplicación cuando corresponda, cancelación y deshacer/rehacer.
6. Guardado y reapertura del escenario con geometría, materiales, texturas y relaciones. Playtest mediante F5, con independencia del estado editable.
7. Demostración portable que permita construir o modificar un piso y paredes texturizados, caminar por el piso, generar la cuadrícula táctica y comprobar que las paredes configuradas como obstáculos impiden el paso.

La lista anterior delimita una primera porción funcional de los bloques A–F. No supone una implementación íntegra de ninguno de sus conjuntos extensos de incisos.

### Criterios de comprobación funcional inicial

- Poder crear una escena nueva con un patio o habitación sencilla sin dibujar todos sus vértices manualmente.
- Poder aplicar diferentes acabados al piso y las paredes, ajustar repetición/escala/orientación y ver inmediatamente el resultado.
- Poder modificar dimensiones, cancelar una operación y deshacer/rehacer manteniendo una geometría válida y las referencias aplicables.
- Guardar y reabrir conservando el resultado; probarlo con F5, también usando cambios sin guardar.
- Distinguir un elemento decorativo de una superficie de apoyo o restricción configurada; verificar en exploración libre y movimiento táctico los efectos de las asociaciones habilitadas.
- Conservar herramienta de rampas, navegación, Playtest, cámaras, catálogo, modelos importados y escenarios anteriores.
- La demo y una escena propia han de ser verificables por el autor sin depender de una sucesión extensa de pasos administrativos.

## 11. Registro de aprobaciones y control de alcance

Las declaraciones explícitas de aprobación cubren las siguientes 54 decisiones. Los intervalos son los identificadores originales, no identificadores añadidos a esta síntesis.

| Bloque | Decisiones | Incisos aprobados vigentes registrados |
|---|---:|---|
| A | 12 | A01 alternativa D; A02.01–14; A03.01–18; A04.01–22; A05.01–30; A06.01–32; A07.01–35; A08.01–37; A09.01–40; A10.01–40; A11.01–42; A12.01–42. |
| B | 12 | B01.01–30; B02.01–48; B03.01–50; B04.01–52; B05.01–56; B06.01–64; B07.01–76; B08.01–84; B09.01–88; B10.01–94; B11.01–106; B12.01–156. |
| C | 12 | C01.01–84; C02.01–128; C03.01–120; C04.01–147; C05 y C06 simplificadas; C07.01–12; C08.01–13; C09.01–15; C10.01–14; C11.01–12; C12.01–15. |
| D | 6 | D01.01–14; D02.01–15; D03.01–15; D04.01–14; D05.01–13; D06.01–16. |
| E | 6 | E01.01–14; E02.01–14; E03.01–15; E04.01–16; E05.01–14; E06.01–15. |
| F | 6 | F01.01–16; F02.01–18; F03.01–18; F04.01–16; F05.01–15; F06.01–18. |
| **Total** | **54** | **51 decisiones con 2.092 incisos numerados; A01, C05 y C06 aprobadas sin una serie numerada vigente.** |

Conservación documental: el bloque C05.01–C05.208 fue aprobado inicialmente, pero luego se sustituyó expresamente por el criterio simplificado. Se preserva como antecedente histórico si se dispone de su texto, no como alcance vigente. El desarrollo detallado anterior de C06 no fue aprobado y no forma parte de este registro. No se exige recuperar ni implementar los incisos descartados.

El recuento proviene de los intervalos de aprobación y no acredita haber cotejado las redacciones individuales. No convertir los resúmenes en 2.092 incisos nuevos ni inventar correspondencias individuales. Registrar la especificación original cuando esté disponible, dejando rastreable su procedencia.

## 12. Continuidad con el proyecto existente

- Usar la rama de desarrollo `Interfaz_grafica` del repositorio actual `AlmadaBraian/NuevoMotor3dDreamcast`, corroborando su estado real en el entorno de Codex.
- Incorporar esta consolidación referenciada en los documentos oficiales, sin replicar el mismo contenido en cada archivo. La decisión global A-148 solo podrá identificarse así si no está ocupada; si existe conflicto, registrarlo y confirmar la alternativa. Mantener los registros de tareas, autorizaciones y pendientes consistentes.
- A-147 continúa abierta respecto a sus pendientes técnicos y dependencias; no reabrir la etapa de cámaras en Windows por asuntos ajenos a la construcción.
- La navegación se basa en las superficies y contratos existentes, incluidos A-143 y las decisiones de movimiento. Respetar las certificaciones y resultados indeterminados. No reemplazar reglas de geometría por tolerancias arbitrarias para que una demo funcione.
- El nuevo sistema debe convivir con glTF, catálogos, recursos, transformaciones, persistencia y edición existentes. Mantener los archivos y trabajos locales preexistentes del autor.
- Deben conservarse las decisiones técnicas y pendientes previos no revocados. Documentar nuevas limitaciones, decisiones técnicas provisionales y pruebas específicas sin generar nuevas baterías administrativas que no contribuyan al incremento.
- Windows es el objetivo inmediato de autoría y evaluación. No dar por certificada la ejecución en Dreamcast por haber construido un escenario en Windows.
- Cada incremento se prueba en una versión executable, se entrega para validación manual y queda local hasta autorización de publicación. La aceptación de CON-1 no implica aceptación de CON-2–CON-10.

**Siguiente acción:** consolidación documental de alcance y ejecución de CON-1, conforme a la instrucción adjunta. Los pendientes de precisión textual se resolverán con las fuentes originales cuando se disponga de ellas, sin inventarlos y sin frenar el trabajo funcional inequívocamente aprobado.
