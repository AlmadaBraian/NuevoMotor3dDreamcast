# Enlace Nocturno · Auditoría formal de consistencia de 7D.2

21 de diciembre de 2026 · Dictamen documental y de inspección estática · Sin implementación

## 1. Resumen ejecutivo

Las doce alternativas coinciden con la autorización del autor. No encontré dos obligaciones aprobadas mutuamente excluyentes. El diseño es viable sobre el núcleo de escena con ampliaciones. **Recomiendo condicionar el cierre documental** a precisar la continuidad tras una desaparición, el significado de la ausencia de configuración, la continuidad lineal y el alcance de las exclusiones superpuestas. Son preguntas de semántica y alcance, no autorizaciones para cambiar las elecciones.

Dos obstáculos concretos impiden trasladar sin más el diseño al editor. El validador 7C no admite intersecciones ni anidación de regiones interiores, y el almacén publica una revisión de escena por operación. Es posible investigar el cálculo neutral con entradas transitorias sin cambiar la autoría. Antes de habilitar cambios permanentes se necesita persistencia verificable. No se certifican corrección experimental, rendimiento ni aceptación.

## 2. Estado inicial

- Directorio efectivo y esperado `C:\DreamSDK2025\DreamSDK\home\54117\Interfaz_grafica_windows`.
- Rama `Interfaz_grafica`, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`. Prevalece este estado sobre el histórico de 7D.1.
- Salida completa de git status --short -uall antes de crear esta entrega, una entrada `?? DECISIONES_TECNICAS_7D2.md`. Ningún cambio rastreado. git diff --cached --stat vacío.
- SHA-256 de .git/index `4570E5292831838D09FD829BEFF3466389BA91181CC25895525CED3244CA4851`. Consultas con bloqueos opcionales desactivados y safe.directory acotado a cada comando y esta ruta. Sin configuración persistente.
- Se comprobó ausencia de AUDITORIA_CONSISTENCIA_7D2.md y se inició inventario de contenido de todos los archivos del árbol, incluidos ignorados y portables, salvo metadatos Git. Método en §20.

## 3. Inventario de lectura

Lectura completa en memoria, UTF-8, con control de longitud de cada salida frente al texto leído antes de transferirlo. Ningún recorte en estas lecturas. Los números indican última línea con contenido, sin contar líneas vacías finales. D designa DECISIONES_TECNICAS_7D2.md, PF PROJECT_FORMAT, TD TECHNICAL_DECISIONS, SM SCENE_MODEL y AR ARCHITECTURE.

|Documento local|Hasta línea|Uso|
|---|---:|---|
|[README.md](README.md)|88|Estado de la entrega|
|[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)|615|Separación del núcleo y antecedentes|
|[docs/PROJECT_FORMAT.md](docs/PROJECT_FORMAT.md)|1712|PE, 7B, A-140–142 y 7C|
|[docs/ROADMAP.md](docs/ROADMAP.md)|315|Alcance propuesto y autorizaciones|
|[docs/SCENE_MODEL.md](docs/SCENE_MODEL.md)|337|Posiciones y autoría|
|[docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md)|519|Acuerdos y pendientes|
|[PROTOTIPO.md](PROTOTIPO.md)|409|Herramientas actuales|
|[INFORME_ETAPA7B.md](INFORME_ETAPA7B.md)|172|Ratificación, fuentes y trazabilidad|
|[INFORME_CIERRE_ETAPA7B.md](INFORME_CIERRE_ETAPA7B.md)|35|Cierre funcional documental|
|[INFORME_ETAPA7C.md](INFORME_ETAPA7C.md)|91|Geometría y persistencia|
|[INFORME_ETAPA7C1.md](INFORME_ETAPA7C1.md)|76|Dibujo y regresión|
|[INFORME_CIERRE_ETAPA7C.md](INFORME_CIERRE_ETAPA7C.md)|63|Aceptación y límites|
|[DECISIONES_TECNICAS_7D2.md](DECISIONES_TECNICAS_7D2.md)|183|Fuente técnica de trabajo|
|[INFORME_ETAPA7D1.md](INFORME_ETAPA7D1.md)|343|Alternativas previas, no vinculantes|
|[AUDITORIA_CONSISTENCIA_7B.md](AUDITORIA_CONSISTENCIA_7B.md)|194|Contraste histórico|
|[PLAN_ETAPA7C.md](PLAN_ETAPA7C.md)|99|Frontera de autoría|
|[INFORME_ETAPA6C.md](INFORME_ETAPA6C.md)|132|Autoridades y publicación|
|[INFORME_ETAPA6D.md](INFORME_ETAPA6D.md)|109|Escenas y recuperación|
|[INFORME_ETAPA6E.md](INFORME_ETAPA6E.md)|248|Interrupciones y compatibilidad|
|[Combate_7B.md](Combate_7B.md)|463|Antecedente espacial de combate|
|C:\Users\54117\Downloads\DECISIONES_FUNCIONALES_7B.md|340|42 415 caracteres. SHA-256 0c6a2bef8b53ec61d551dd25d94255a5ab90386fbb1fd63a973b819dfef75dc1, coincide con INFORME_ETAPA7B.md 33.|

## 4. Límites de la evidencia

D 3 y 182–183 identifica 01–06 como reconstrucción contextual y 07–12 como consolidación de contratos visibles. Se cotejaron letras con la solicitud, sin acceso a conversaciones originales para verificar literalidad. La ratificación documentada de 7B prevalece sobre la advertencia anterior de su copia. INFORME_ETAPA7B.md 26–38, AUDITORIA_CONSISTENCIA_7B.md 22 y AR 574 ss. remiten al informe 7A. No se localizó el original por nombre ni sus alias Pasted text.txt y Texto pegado(4).txt en las ubicaciones revisadas. Impide verificar directamente el antecedente histórico, sin impedir contrastar A-139 ni el prototipo actual. Ningún obligatorio ausente, ilegible o incompleto.

Los resultados citados de 6C–7C.1 corresponden a sus entregas. Se inspeccionaron fuentes y pruebas sin compilar, abrir la aplicación ni ejecutar ensayos. Las fórmulas y contraejemplos son razonamientos, las propuestas de pruebas no indican resultados obtenidos. Las recomendaciones de 7D.1 quedan subordinadas a D.

## 5. Matriz de trazabilidad

Cada fila da la conclusión individual. En §6 se desglosan todas las reglas por línea de D, en su orden. Las referencias C remiten a fuentes y limitaciones de §13, H al registro de §15. Los números de decisión en dependencias corresponden a 7D.

|Decisión y fuente|Requisito operativo|Dependencias y correspondencia|Base, ampliación y riesgo|Prueba necesaria y dictamen|
|---|---|---|---|---|
|01 A · 5–9|Resolver conjunto completo, copiar al personalizar, restablecer, mostrar procedencia e impacto|02,03,10,11 · PF 1339,1353 y SM 156–161|C5–8 carecen de resolución entre ámbitos. H01|Crear, heredar, independizar y volver a heredar en legado y nuevo. Compatible con aclaración|
|02 A · 11–16|Marco común, esquina, piso, valores de alta y límites seguros|01,07,08,09 · 7B-09/10|C1–2 aportan mundo, falta conversión bidireccional. H06,H09|Ejes, negativos, vueltas y desbordamiento. Viable|
|03 A · 18–23|Medir apoyo por política sin confundir centro ni uso|02,04–07 · PF 1310,1353–1365|C2 solo valida anillos. H05,H06|Comparar tres modos, cero y umbral inclusivo. Coherente|
|04 B · 25–28|Clasificar borde por propietario e incertidumbre|03,05–07 · 7B-05/12, 7C-06|C2,C4 no ofrecen predicado táctico. H03,H06|Arista, vértice y perturbaciones en cada clase. Viable|
|05 A · 30–34|Una clave, suma de islas de un apoyo, componente central si inequívoca|03,04,07,08 · 7B-10/11|C2–3 sin salida multicomponente. H03|U, pinzamiento y costura. Condicionado al contacto lineal|
|06 C · 36–41|Unión recortada, centro y procedencia, sin inferir compatibilidad|03–05,07,11 · PF 1310,1395,1455|C2,C6 rechazan solapes. H04,H07|Solape, anidación, borde y exclusión total. Cálculo viable, autoría por delimitar|
|07 D · 43–60|Intersección robusta reproducible, plano mundial, núcleo autónomo|02–06,12 · A-02,A-141,7C-06|C1–3 conservan float aguas arriba. H06,H08|Oráculos independientes, error y escala. Implementable con evidencia pendiente|
|08 A · 62–79|Resolver tupla y guardar referencia aun si falla|01–07,09,10 · A-140,7B-10/35/36|C2,C6 solo conocen objetos persistentes. H02,H05|Copia, pérdida, retorno e historial. Condicionado a continuidad|
|09 D · 81–101|Datos dispersos reproducibles, invalidación y publicación conjunta|01–08,11,12 · 7B-33/38|C4–5 sin revisión de cálculo. H09,H10|Cancelar, cambiar ancestro y restaurar durante cálculo. Viable|
|10 B · 103–125|Versiones independientes y operación recuperable|01,08,09,11 · A-138,A-142,7C-05|C6–8 sin nuevos lectores ni lote. H01,H11,H12|Cruce de versiones, interrupciones y lector previo. Exige ampliación antes de escritura|
|11 C · 127–151|Inspección, filtros, configuración, impacto e historial|01,03–10 · PE-07,7B-35/36|C3–5 sin herramienta táctica ni historial de proyecto. H13|Probar vistas, selección ambigua y cancelación. Integrable por ámbitos|
|12 C · 153–180|Separar entregas, medir y demostrar aceptación|01–11 · 7B-39/40, ROADMAP 57–83|C9 acredita solo antecedentes. H14,H15|Matriz completa, regresión, portable y revisión. Viable con puertas de aceptación|

## 6. Auditoría interna por reglas

La numeración de 01–06 sigue las viñetas de D. En 07–12 los intervalos se refieren directamente a los ordinales aprobados. Se explicitan sus interacciones para evitar interpretar ejemplos como reglas nuevas.

- **01.1–4**. Herencia o copia propia indivisible, alta heredada si existe base, copia inicial y retorno explícito, indicación del origen y comparación previa independiente de la guía, sin alta automática de valores antiguos. Copiar congela valores, incluso si hoy coinciden con la base.
- **02.1–5**. Un cuadrado X/Z por marco común, lado en metros, origen sin Y y giro en grados. Esquina, piso con signo y giro +X hacia +Z fijan base y centro de §8. Para proyectos nuevos 1 m, (0,0), 0°, editables e independientes del personaje. Verificar recursos y representabilidad antes de enumerar. Cualquier cambio geométrico del marco reevalúa enlaces.
- **03.1–5**. Completa, centro o mínimo configurable del 75 % en altas nuevas. Proyección menos huecos, área positiva y umbral inclusivo incluso al 0 %. Existencia, centro obligatorio con Y derivada y compatibilidad son resultados diferentes. Inspeccionar causas de descarte usando 07.
- **04.1–3**. Exterior incluido, hueco sin apoyo y exclusión restrictiva también en vértices. Reintento robusto y, si falla, indeterminación sin uso. No reparar, conectar ni sumar apoyos por coincidencia.
- **05.1–4**. Medir suma por superficie y componentes, incluida área central cuando única. Un punto no une áreas y una diagonal artificial no separa. Una clave y un centro, sin multiplicarlos por isla. Diagnóstico informativo incluso si la casilla existe sin apoyo central.
- **06.1–5**. Unión sin restar soporte ni identidad, distinguir centro interior o en borde de mera afección lateral. Reservar perfil, patrón, capacidades, posición y trayectoria para el futuro. Mantener responsables e indicadores de alcance, sin desplazar centro ni declarar transitable. En 7D solo clasificación y medida.
- **07.1–5**. Intersección con topología y áreas. Especializaciones equivalentes admisibles, triangulación como contraste posible, muestreo sin autoridad y doble precisión o equivalente robusto. **6–10**. Separar seis tolerancias, justificarlas experimentalmente, trabajar localmente sin corrección de entradas y bloquear uso indeterminado. **11–15 y línea 60**. Plano mundial, repetibilidad, independencia de Qt/OpenGL, evaluación previa de dependencias y contraste analítico. Medir error heredado antes de proponer cambios de matriz.
- **08.1–5**. Tupla contextual sin UUID obligatorio, configuración canónica comprobable, versión semántica separada del generador, cuatro dimensiones independientes. **6–10**. Continuidad demostrada y reevaluación ante cada modificación, apoyos independientes, preservar originales y diagnósticos, sin heurísticas. **11–15 y 79**. Copia con mapa autorizado, restauración posible, diferir solo incompatibilidad funcional íntegra, bloquear consumidores exigentes y conservar correspondencia de exportación. Estados en §9.
- **09.1–6**. Vectores dispersos ordenados, directorio inverso según necesidad, cardinalidad variable sin almacenar vacíos y consultas reproducibles. **7–12**. Completa como referencia, localizada solo tras equivalencia, invalidación inmediata, cuatro estados, vista separada y descarte tardío. **13–18 y 101**. Publicación conjunta, reconstrucción en historial, reapertura y recuperación, autoría independiente, sin casillas persistidas inicialmente. Optimización futura medida sin alterar lógica.
- **10.1–5**. Proyecto v2, escena v3 y catálogo v1 con lectores anteriores de datos y coexistencia. **6–11**. Distinguir ausencia, altas nuevas, base y copia completa local, sin duplicar herencia ni migrar por cálculo. **12–16**. Consentimiento, conservación de versión compatible, invalidación, referencias íntegras y recuperación. **17–20 y 125**. Coordinación, preservación de extensiones o bloqueo, sin descenso ni limpieza de respaldos, probar lectores y reconstrucción. Cancelar conserva originales.
- **11.1–6**. Visor principal, dos controles independientes, modo de inspección, capas coincidentes y vistas actuales. **7–13**. Filtros sin consecuencias, centros y estados combinables, símbolos, solo lectura y navegación. **14–19**. Ventana especializada, procedencia, comparación, impacto, historial por ámbito y separación provisional. **20–22 y 151**. Conservar dibujo y composición, contraste y atajos sin conflictos, sin sistemas de juego ni P-172.
- **12.1–7**. Alcance limitado, tres entregas verificadas, independencia gráfica, cumplimiento de 01–11 y persistencia recuperable previa a uso permanente. **8–14**. Ensayos analíticos y automatizados, regresión, tiempo, memoria, diversidad, validación y cancelación sin publicación parcial. **15–20 y 175–180**. Sin máximos arbitrarios, posible optimización posterior, ejemplo y portable, aceptación manual, trazabilidad y exclusiones de alcance. Ver §17.

La política de centro consulta apoyo geométrico, no permiso. La cobertura completa y el porcentaje pueden producir diagnósticos centrales independientes. Un modo heredado puede resolver el mismo contexto que uno propio sin compartir su dependencia futura. Un descarte inspeccionable tampoco exige guardar todos los descartes.

## 7. Compatibilidad arquitectónica

|Autoridad|Resultado del contraste|
|---|---|
|A-02, A-04/05, AR 92 ss.|El cálculo puede residir en en_scene sin ventana ni dependencias gráficas. Compartir escena y jerarquía evita un segundo modelo de transformaciones.|
|A-63/64/68, TD 91–96|Proyecto con identidad propia. Diferenciar duplicación, restauración y copia física. Exigir mapas explícitos y verificables. A-28 se limita a subrecursos, no legitima usar índices temporales como identidad persistente.|
|A-73–86, TD 101–114|Separar integridad, disponibilidad y compatibilidad por operación. Un diagnóstico incluye causa, alcance, dependencia y acción segura. A-80 impide reparar durante la validación. Los estados de generación complementan los de A-84, no los sustituyen.|
|A-93–96 y A-138, PF 171–249|PE-01/02 separan documentos y catálogos, PE-03 preserva autoría, PE-04–06 organización e identidad, PE-07 preferencias locales, PE-08–10 versionado, exclusividad y recuperación. Revalidar el plan autorizado si cambia una entrada.|
|A-139, PF 1282–1618|01–08 proporcionan superficie y contexto, 09–12 fijan retícula y centro. 13–17 sobre adyacencias, costo y ocupación quedan intactas. 18–32 tampoco se ejecutan. 33–36 exigen regeneración, separación de partida, referencias e impacto. 37 distingue simulación. 38–40 exigen correspondencias, medición y aceptación por destino.|
|A-140 y 7C-03/04, PF 1651–1660,1694–1701|La tupla conserva el UUID de la superficie. Resolver vínculos al eliminar ramas, sin convertir la regeneración de casillas en regeneración de geometría confirmada.|
|A-141 y 7C-01/02/06, PF 1661–1667,1684–1693,1706 ss.|Transformar anillos locales y regiones juntos y conservar mundo por defecto al reasociar. No inferir apoyo de la malla visual. Validar representabilidad y aptitud por separado.|
|A-142 y 7C-05, PF 1668–1675,1702–1705|v2 fue evolución explícita de v1 para 7C. v3 amplía esa secuencia con consentimiento, sin reescribir en bloque. Documentar la nueva regla de altas por tipo y la convivencia histórica.|

ROADMAP 59,73,78–83 presenta ocupación y esquinas como salida tentativa. D 153–180 acota la entrega. No se deroga 7B-13–17 ni se arrastra P-165 por el título de aquella propuesta. La aprobación actual de valores de alta sustituye la falta de selección de 7D.1 únicamente para proyectos nuevos.

## 8. Auditoría geométrica y numérica

### Marco y plano

Con O=(Ox,Oz), s positivo finito, ángulo en grados convertido con la unidad correspondiente, u=(cos θ,sin θ) y v=(−sin θ,cos θ), proyectar p−O sobre cada eje y dividir por s. Aplicar piso matemático. A −0,2 le corresponde −1. Con 90° el primer eje apunta a +Z y el segundo a −X. El centro es O+s[(i+½)u+(j+½)v]. Usar la convención de piso al localizar puntos no decide pertenencia al borde de un polígono. Probar vértices de retícula y ambos vecinos representables a cada lado, vueltas completas y orígenes grandes.

Aplicar primero la cadena mundial de C1–2. En un punto P del anillo evaluado y con normal mundial n, Y = Py − (nx·(X−Px)+nz·(Z−Pz))/ny. Una horizontal devuelve su cota, incluso negativa. Con escala no uniforme recomputar la normal a partir de puntos evaluados o contrastar con transformación inversa transpuesta válida. Verificar residuos, estabilidad del divisor, finitud y pertenencia. Una pequeña incertidumbre horizontal se amplifica al acercarse a vertical. Si no existe apoyo central, la prolongación matemática del plano no autoriza mostrar una Y de apoyo. Mostrar X/Z y causa. La exclusión sí conserva la altura geométrica. No escoger por altura frente a varias superficies.

### Medidas e invariantes

Para cada superficie evaluada por separado, S es su exterior proyectado menos la unión de huecos. Para cuadrado Q definir R=Q∩S, A=área(R), f=A/s², E=área(R∩unión de exclusiones). Exigir 0≤E≤A≤s². El denominador es horizontal también en rampa. La unión elimina duplicados de área pero no de procedencia. Conservar responsables centrales aunque su contacto tenga área nula. La medida de área y la clasificación puntual necesitan consultas diferentes.

|Comprobación analítica propuesta|Oráculo y consecuencia|
|---|---|
|Q unitario, dos exclusiones de área 0,4 con solape 0,1 íntegramente apoyadas|E=0,7 y f=1. Probar además coincidencia total, contención y orden invertido. C2 no permite introducir esos solapes hoy.|
|Dos apoyos cubren mitades y comparten el borde central|f=0,5 en cada uno. Ninguno pasa 75 %. Ambos pueden pasar centro por borde exterior incluido. No implica conexión.|
|Contacto solo en línea o punto con Q|A=0 impide existencia bajo las tres políticas, incluso mínimo 0 %. No convertir una banda incierta en área positiva.|
|Hueco central de lado 0,2 en Q unitario|f=0,96. Existe al 75 %, falla centro incluido y completa. Sin centro alternativo. Probar también centro exactamente en borde y vértice de hueco.|
|Exclusión parcial exterior al centro, tangente al centro y total|En las tres se conserva f. La primera no bloquea globalmente. Las otras restringen el centro aplicable, incluso en vértice. Compatibilidad sin evaluar.|
|U conectada fuera de Q y dos islas interiores|Sumar áreas una sola vez. Conservar componentes y área de la central si inequívoca, sin fabricar varias claves. Comparar con contacto en punto y con puente de ancho positivo.|
|Rectángulo cortado por ambas diagonales alternativas|Invariancia de área, componentes y clasificación central. Las aristas internas de triangulación no son fronteras autorales.|
|Fracción exacta 0,75 y fracción inferior que se muestra como 75 %|La igualdad pasa. Una inferior distinguible falla aunque se visualice igual. Una incertidumbre sin resolver no se decide redondeando.|

Completa exige cobertura íntegra en área según criterio numérico demostrado. Centro incluido exige pertenencia geométrica y área positiva. Porcentaje mínimo exige A>0 y comparación inclusiva sin redondear. Verificar que mínimo 100 % y completa no discrepen por operaciones de redondeo. Validar porcentajes expresables entre 0 y 100 y entradas no finitas. Un punto compartido por dos componentes puede pertenecer al apoyo sin identificar una única componente central. Conservar esa distinción. Una línea de contacto entre Q y S no genera área. Otra cuestión es cómo agrupar dos porciones de área positiva unidas solo por un tramo degenerado de la frontera de Q. D no decide explícitamente esta segunda relación.

### Experimentos necesarios en 7D.3

1. Construir oráculos de intervalos para rectángulos y áreas analíticas para convexos, entrantes, huecos y uniones. Contrastar la intersección multicomponente con recorte independiente de triangulación, sin usar sus costuras como islas. Muestreo solo ilustrativo. Comprobar conservación de suma de áreas sobre todos los cuadrados y equivalencia al invertir orientación o cambiar el vértice inicial.
2. Separar el error de worldMatrix float del recorte. Comparar coordenadas mundiales de referencia de cadenas conocidas con las entregadas al generador y luego medir el recorte sobre exactamente esas entradas. Incluir desplazamientos grandes con detalles pequeños, padres rotados, escalas no uniformes, reasociación y rampas cercanas al límite. Trabajar cerca de Q reduce cancelación posterior, sin recuperar bits anteriores.
3. Para posición, ángulo, área, fracción, intersección y altura documentar unidades, escalas, error absoluto y relativo y repetibilidad. Desafiar valores a ambos lados de cada frontera. Refinar predicados o cálculo si la banda de error cruza el umbral. Si persiste, marcar indeterminado y prohibir uso táctico, sin ajustar vértices, centros ni geometría persistente. Distinguir entrada estructuralmente inválida de cálculo inconcluso.
4. Verificar rango de piso antes de convertir a entero, incremento del último índice, cálculo de i+½, área s² y productos de extensión. Centros que pierdan distinción en el marco de trabajo requieren diagnóstico. Evaluar licencia, robustez topológica, determinismo, portabilidad y coste antes de pedir una dependencia. No queda elegida biblioteca, tolerancia ni reescritura de matrices.

## 9. Identidades y referencias

Clave lógica formada por proyecto verificable, escena, superficie, i, j y contexto canónico. Solo omitir el proyecto en representación si el contenedor lo verifica inequívocamente. El contexto contiene lado, origen, giro normalizado, política, umbral activo y versión semántica. Una huella solo acelera el cotejo de la tupla. El generador puede cambiar internamente y obligar a reconstruir sin renombrar claves. Cambiar reglas observables exige evaluar versión semántica e impacto.

Probar equivalencia de 0°, 360° y −360°, −90° y 270°, ceros con signo y formas numéricas equivalentes tras ida y vuelta. Proponer una representación única del cero y del residuo angular en una vuelta, sin congelar serialización. No equiparar ángulos cercanos por tolerancia ni confundir 90° con 0° por simetría del cuadrado. Un desplazamiento de un lado cambia índices. Una configuración propia idéntica a la heredada tiene igual contexto efectivo pero otra dependencia. El umbral inactivo no interviene en identidad. Completa y mínimo 100 % pueden producir igual resultado con distinta política y contexto. Precisar cómo preservar equivalencia numérica entre entrada, normalización y reapertura antes de fijar el códec.

|Cambio|Tratamiento verificable|
|---|---|
|Altura, ancla, contorno, exclusión|Conservar UUID. Reevaluar existencia, Y, centro, restricciones y dependientes. Si hay continuidad y misma clave, un cambio de compatibilidad no cambia identidad.|
|Desaparición o retirada del propietario|Retener tupla anterior y causa. Distinguir casilla inexistente de superficie inexistente. No recrear objetos por mera referencia.|
|Retorno de geometría|Deshacer o rehacer puede restaurar condiciones verificadas. Una edición nueva con igual tupla presenta el caso H02. No decidir automáticamente entre continuidad y revisión.|
|Duplicación|Nuevo UUID de superficie y auxiliares, nuevo contexto de escena al duplicarla. Solo remapear enlaces internos con mapa explícito autorizado y probado. Mantener externos al original. No inferir por orden, nombre, cercanía ni altura.|
|Exportación futura|Ordinal o índice compacto ligado a tabla verificable por versión y contexto. No usar ordinal efímero como referencia de partida.|

Mantener separados identidad, existencia bajo la política, compatibilidad para una operación y vigencia de los datos. Estados de D 79 para referencias: resuelta compatible, resuelta incompatible, casilla inexistente, superficie inexistente, contexto incompatible, pendiente de regeneración e indeterminada. Si falta regeneración, no deducir inexistencia de una búsqueda vacía. Si cambia el contexto, conservar el esperado y el observado. Un perfil ausente deja la aptitud del personaje sin evaluar aunque se resuelva la referencia geométrica. Conservar la evidencia autoral y sus causas, correlacionando diagnósticos regenerados sin convertir identificadores temporales de A-81 en claves. Permitir trabajo funcional pendiente con integridad y bloquear solo operaciones que requieran resolución comprobada.

## 10. Estructuras, coste y regeneración

Vectores dispersos por superficie ordenados de manera estable por índices. Para N registros y S superficies, almacenamiento básico O(N+S), búsqueda por apoyo O(log Nₛ) con directorio de superficie resuelto. Un índice inverso ordenado por H columnas y listas de referencias añade O(H+N) y permite O(log H+k) para k apoyos de la columna. Sin índice se puede consultar cada vector y combinar todas las coincidencias. El orden de desempate debe distinguir superficies incluso a igual cota. No hay techo fijo de apoyos ni obligación de almacenar celdas vacías.

Para cada caja proyectada en ejes de retícula estimar ancho y alto por ceil(máximo)−floor(mínimo), ajustando conservadoramente ante incertidumbre. El producto acota candidatos de esa caja ideal, no aceptadas. Sumar por superficie con aritmética comprobada. Un rectángulo de longitud L y ancho w girado 45° ocupa aproximadamente (L+w)²/(2s²) posiciones de caja frente a Lw/s² de área. Si L≫w la diferencia domina. Las islas lejanas no deben forzar una caja global. Una sola forma cóncava extensa o perforada también puede tener C≫N. Evaluar intervalos por fila frente a la referencia completa después de medir. Regeneración completa significa cubrir todas las entradas pertinentes, sin exigir una matriz densa.

Medir aparte registros y componentes, referencias de exclusión, índice inverso, candidatos procesados y simultáneos, recortes, uniones, clasificación, instantáneas anterior y nueva y memoria de dibujo. El pico puede incluir dos resultados y una vista provisional. Estimar antes de reservar, comprobar sumas, multiplicaciones y capacidad real. Proporcionar cancelación incluso durante recortes costosos. Diagnosticar insuficiencia sin agrandar el lado ni publicar subconjuntos. Los descartes pueden reconstruirse por ventana si se conservan causas reproducibles.

**Dependencias.** Invalidar de inmediato tras confirmar alta, eliminación, copia, contorno, huecos, exclusiones, elevación, ancla, reasociación, padre o cualquier ancestro, configuración efectiva y reglas de generación. Cambiar herencia aunque sea equivalente exige actualizar la relación de dependencia. Nombre, cámara, guía, nivel meramente organizativo y filtros solo refrescan presentación si no alteran entradas. P-172 queda fuera.

**Publicación propuesta.** Identificar sesión, conjunto de entradas y revisión. Mantener estado desactualizado tras invalidar, pendiente mientras se calcula, vigente solo al validar y publicar todo, fallido con causa si no termina. Cancelar una vista provisional conserva lo confirmado. Cancelar después de cambiar autoridad no vuelve vigente el resultado anterior. Ante otra edición descartar salidas tardías incluso si el historial recupera un número anterior. Sustituir registros y directorio en conjunto o dejar el índice opcional explícitamente ausente. Verificar que cada referencia inversa resuelva una fila de igual columna y que ninguna fila falte o se duplique. Reconstruir al deshacer, rehacer, recuperar y reabrir. Comparar cualquier optimización futura contra la referencia completa en claves, medidas, causas y orden. Sin multihilo, binario, límites ni estrategia incremental fijados.

## 11. Persistencia y evolución

### Combinaciones lógicas previstas

Todas mantienen catálogo v1. La tabla describe representabilidad contractual con lector futuro. C6–8 demuestra que el lector actual solo reconoce la primera columna de proyecto para escenas v1/v2. La coexistencia no constituye evidencia de pruebas.

|Escena|Proyecto v1 sin base|Proyecto v2 con base|Proyecto v2 sin base, si se admite|
|---|---|---|---|
|v1|Sin configuración ni superficies|Puede resolver la base, sin generar casillas|Sin resultado|
|v2|Superficies sin configuración efectiva|Heredar y generar sin reescritura|Sin configuración efectiva|
|v3 heredada|Herencia sin resolver, política de creación por precisar|Usa la base sin duplicarla|Herencia sin resolver|
|v3 propia completa|Sí, autónoma, sin obligar a elevar el proyecto|Usa la propia|Usa la propia|

No deducir que proyecto v2 sin base o escena v3 sin declaración sean estados válidos solo porque el lector pueda detectarlos. Modelo conceptual para discusión: separar presencia de base, intención de escena y resultado de resolución. Diferenciar clave ausente por versión, herencia expresamente seleccionada, configuración propia completa, valor nulo y documento incompleto. Un dato inválido no se sustituye por 1 m ni 75 %. Si falta base, la acción de personalizar necesita entrada completa explícita o un paso de creación independiente. Restablecer herencia no debe forzar edición del proyecto. H01 pide precisar qué operaciones ofrecer.

En v1/v2 anteriores, la evaluación heredada con base disponible no obliga a añadir campos. Guardar por otro motivo mantiene versión si se demuestra que representa todo el contenido. Cambiar solo configuración local requiere v3 incluso con Space vacío. Una escena v1 con superficies y configuración exige plan autorizado, verificable y encadenable para cubrir ambas evoluciones, sin asumir publicación de una v2 intermedia. Restablecer herencia en v3 no permite descender a v2. Proponer explicitar el formato de escenas nuevas sin personalización en la futura incorporación documental.

### Lectura, publicación y recuperación

1. **Apertura.** C7 carga autoridad, lee y analiza las escenas enumeradas antes de recover. Por tanto un proyecto v1 que referencia v3 puede seguir siendo un manifiesto v1 válido y aun así impedir abrir todo el proyecto en 7C.1. Proyecto v2 se rechaza por versión antes de leer escenas. Evitar extensiones disfrazadas de versiones antiguas. Verificar también rutas de operaciones ajenas a la escena y ante diario pendiente, sin asumir que el rechazo de una ruta protege todas.
2. **Cambio general.** Enumerar herederas abiertas y cerradas usando manifiesto, contenido y estado en memoria. Comparar claves, referencias y efectos antes de confirmar. Si una dependencia no puede leerse, declarar análisis incompleto y bloquear operaciones que precisen esa evidencia. Cambiar únicamente la base requiere publicar el manifiesto, invalidar activas y exigir comprobación al consultar cerradas. No reescribir cada escena ni perder excepciones. Una propia idéntica a la base no queda vinculada por igualdad.
3. **Referencia incompatible.** Conservar en su autoridad la tupla original y evidencia para identificar causa y dependencia. El diagnóstico puede volver a evaluarse desde entradas preservadas. Evitar escribir causas caducas como verdad o borrar originales al regenerar. Si una resolución expresamente autorizada modifica referencias de otras escenas, preparar todos los documentos afectados. No inventar referencias permanentes para seleccionar una casilla en pantalla.
4. **Preparación.** Comprobar exclusividad, cambios externos, versiones, respaldo recuperable y autorización para cada documento existente. Validar la representación completa, claves duplicadas, ausencias, nulos, extensiones y lectura de retorno. La comparación de bytes canónicos protege de pérdida en múltiples casos, sin demostrar por sí sola que se detecten todas las ambigüedades del JSON. Conservar datos desconocidos íntegros o impedir escritura. Mantener respaldos y revisiones. Cancelación previa conserva originales y edición recuperable.
5. **Coordinación.** El commit actual puede reemplazar un manifiesto y mover una carpeta. Un cambio general aislado o una revisión aislada aprovechan ese patrón tras ampliar versiones. Un cambio combinado de base y una escena podría compartir una publicación del manifiesto, pero no existe operación pública que lo garantice. Para varias revisiones faltan plan de lote, identificación de todas las carpetas y comprobación conjunta. No encadenar guardados independientes fingiendo atomicidad. Antes de implementar informar esta insuficiencia y revisar una ampliación con revisiones inmutables preparadas y verificadas, manifiesto común como punto de publicación, evidencia del conjunto antes/después, revalidación y recuperación verificable. Si no se demuestra, bloquear el lote. No inferir atomicidad física entre autoridades.
6. **Recuperación.** Interrumpir en registro, respaldo, preparación de cada escena, movimiento, reemplazo y verificación. Exigir conjunto anterior o nuevo completo, recuperación repetible, integridad de referencias y bloqueo ante evidencia ambigua. Revisar en especial la lectura previa a recover si un documento falta, es desconocido o está dañado. Verificar que lectores anteriores no muten documentos, diario ni respaldos. Comparar claves y clasificación después de reconstruir sin depender de caché.

## 12. Interfaz gráfica

|Punto de integración|Condición de aceptación futura|
|---|---|
|Viewport::paintGL, showGrid y preferencias de Scenes.cpp|Dos interruptores independientes y cuatro combinaciones de visibilidad. Mantener guía, snap, cámara, composición y herramientas de trazo. Preferencia visual local, lateralidad y paso tácticos no dependen de la guía.|
|Viewport::mousePressEvent, Sketch.cpp y spatialTools|Modo explícito de inspección con selección directa y lista de coincidencias identificadas por superficie, índices y Y si procede. No elegir el primer contorno. Resolver prioridad con Mayús, Ctrl, arrastre, dibujo, manipulador, cámara y cancelación. No fijar atajos aquí.|
|Vista en perspectiva y ortográficas|Recorte y profundidad en perspectiva. En planta distinguir capas coincidentes. En perfil un centro y cota siguen inspeccionables aunque el cuadrado se proyecte en una línea. Filtrar por apoyo, nivel, sin nivel y estado, ocultar o aislar sin cambiar la generación.|
|Estados de superposición|Contorno, trama, símbolo y texto además del color. Combinar aceptación o descarte con fragmentación, exclusión parcial o total, centro válido o ausente, pendiente e indeterminación. Diferenciar hueco. Mostrar descartes bajo demanda. Evaluar contraste sobre fondos claros y oscuros.|
|Inspector de solo lectura|Proyecto, escena, superficie, contexto, índices, centro XYZ o causa de Y ausente, origen de valores, áreas y coberturas total y central si definidas, componentes, restricciones, responsables y causas. Navegar a definición sin editar derivados. Indicar compatibilidad sin evaluar.|
|Ventana especializada|Ámbito de proyecto o escena, valores heredados o propios, copiar y restablecer. Comparar antes y después, altas, bajas, centros y referencias de escenas cerradas incluidas. Separar simulación de cambios, confirmar plan vigente o cancelar.|
|Historial|La pila activa de escena no cubre proyecto ni cambios entre documentos. Definir unidad reversible por ámbito y una operación coordinada para efectos inseparables. Mostrar pendientes de cada autoridad, preservar edición sin guardar, invalidar tras deshacer o rehacer y no deshacer una migración mediante conversión descendente.|

No hay especificación visual definitiva. La prueba debe incluir cambio de escena con vista previa, cancelación de cálculo y retorno a herramientas 7C.1 sin estados retenidos. La edición de superficies completas de P-172 no es un requisito de esta herramienta.

## 13. Inspección estática del prototipo

Rutas relativas al workspace. Los intervalos señalan funciones o bloques pertinentes para repetir la inspección.

|Ref.|Archivos, funciones y líneas|Reutilización, carencia o regresión|
|---|---|---|
|C1|CMakeLists.txt 13–31,56 ss. · src/scene/Scene.h 12,45–65 · src/scene/Scene.cpp 76–85, Scene::worldMatrix|en_scene C++17 está separado de en_import y en_editor. Point usa double, Matrix float. Space contiene Floor, Support y Cut. Reutilizar geometría y jerarquía, sin usar cota de Floor como apoyo. Falta contexto de cuadrícula.|
|C2|src/scene/Spatial.h 4–17 · src/scene/Spatial.cpp 9–78 normal, side, hit, inside, validateShape · 79–97 resolve · 98–155 mapped, frame, evaluated, attached, validate|Referencias tipadas y transformación de todos los anillos. frame valida escalas positivas a lo largo de ancestros. validateShape compara pares, rechaza contactos y regiones anidadas sin excepción entre exclusiones. No expone operación de unión, clasificación central ni componentes. Umbrales actuales de arista, plano, área, contacto y normal solo validan formas.|
|C3|src/editor/Surfaces.cpp 30–72 screenRing y candidate, 73 ss. MainWindow::spatialEditor · src/editor/Sketch.cpp 25–34 ramp, 50 ss. spatialTools, 129–168 projectPoint, 203–259 sketchMove y publishSupport, 325 ss. drawSketch|Reutilizar navegación y ciclo de borrador. Los triángulos de candidate reconocen una cara rectangular de origen, sin resolver el recorte poligonal general. No convertir el dibujo provisional en geometría confirmada.|
|C4|src/editor/Viewport.cpp 175,205–220,320–334 paintGL, 436–438 showGrid, 491 ss., 548–574 mousePressEvent|Guía y contornos evaluados. Mayús usa containsPoint sobre proyección exterior con filtro, Ctrl corta Y=0. No son consultas tácticas. Ampliar selección para recortes, ambigüedad y profundidad.|
|C5|src/editor/MainWindow.h 46–54,85 · src/editor/Entities.cpp 35–74 state, push, restore · src/editor/MainWindow.cpp 232–255,617–633 apply y commit · src/editor/Scenes.cpp 23–59,81–93,111–143,179–195,241–244|State y QUndoStack conservan escena, selección y visibilidad. Separar cambios transitorios de comandos confirmados. saveActive decide v1→v2 por Space no vacío, marca limpio tras guardar. Ampliar condición por contenido y seguimiento del proyecto.|
|C6|src/store/Project.h 20–42 Authority, Catalog, SceneDocument y Project · src/store/SceneCodec.cpp 53–89 encodeSpace y parseSpace, 91–152 serialize y parse, 154–196 validateIds, verified y readScenes|Autoridad v1, documento de escena v2 por defecto. Solo escenas v1/v2. parseSpace llama validate. Digest por revisión y bloqueo por extensión o bytes no canónicos. Sin base ni configuración propia.|
|C7|src/store/Store.cpp 114–155 header y create, 156–189 loadAuthority, 192–219 recover, 319–327 open, 328–406 commit|Versión 1 exigida a autoridades, comprobación de tamaño de objeto y snapshot. Journal v1 con un folder, huellas antes/después, traslado y verificación. recover bloquea ambigüedad. Separar versión de proyecto de catálogo y diario. verifyScenes verifica digests, no toda la compatibilidad semántica futura.|
|C8|src/store/SceneCodec.cpp 202–231 Store::duplicate, 232–244 saveScene, 245–287 changeScenes|Renueva entidades, niveles, apoyos y recortes. El retorno usa versión predeterminada. Revisar copia de configuración, mapa de superficies y referencias. Solo permite cambio explícito v1→v2, respalda manifiesto, prepara una revisión y verifica retorno. El control actual de 16 MiB del documento no fija número de casillas.|
|C9|tests/SpatialTest.cpp 7–63, tests/SketchTest.cpp 48–167, tests/SurfaceUiTest.cpp 46–65, tests/SpaceStoreTest.cpp 31–107 y tests/SceneStoreTest.cpp 121–125,186–195|Existen comprobaciones de geometría y asociación, trazo, generación, historial, copia, reapertura y fallos, extensiones y diario ambiguo. Ampliar sin debilitar esos rechazos. INFORME_CIERRE_ETAPA7C.md 19 ss. y resultadosCierre7C/ctest.txt documentan 17/17 históricos, sin evidencia de 7D.|

## 14. Estado de pendientes

Fuente TD 419–430 y 515 ss. «Verificado» se limita a la evidencia histórica de la parte indicada. Ninguna fila cierra un pendiente.

|Pendiente|Estado y relación real|
|---|---|
|P-161|Parcial. Identidades y eliminación de ancla implementadas con pruebas 7C. 08 añade contrato de referencia derivada. Siguen división, unión y dependencias futuras.|
|P-162|Parcial. Marcos y escalas probados en 7C. Faltan precisión a gran escala, condicionamiento y formas más complejas. 07 prescribe ensayos.|
|P-163|Parcial. v1/v2, respaldo y recuperación implementados y probados en alcance anterior. 10 define evolución pendiente. Conservación a largo plazo y nuevos lectores abiertos.|
|P-164|Parcial. Políticas, bordes, fragmentos, revisión y centro tienen contrato. Faltan definición residual de continuidad, excepciones huérfanas, valores experimentales, implementación y verificación.|
|P-165|Sin resolver. Huellas, desniveles, barrido, paso, giro, esquinas y unidades de movimiento no entran en la entrega.|
|P-166|Sin resolver. Accesos, continuidad entre apoyos, extremos, direcciones, trayectoria e invalidación de rutas no se deducen de columnas compartidas.|
|P-167|Sin resolver. Transporte, obstrucciones, reservas concurrentes, prioridades y retorno a centros permanecen externos.|
|P-168|Sin resolver. Despliegue, desempates, límites, actividad externa y restauración del encuentro no son estados de generación.|
|P-169|Sin resolver en 7D. Procedencia, versiones de plantilla, desvinculación y operaciones colectivas difieren de copiar una configuración.|
|P-170|Sin resolver. Previsualizar no implementa ensayo espacial aislado, equivalencia ni restauración de pasajeros o transitorios.|
|P-171|Parcial en definición. 08,09,12 exigen correspondencias y medición. Faltan instrumentación, precálculos, precisión y picos por destino.|
|P-172|Sin resolver y excluido. Mover una superficie completa, sobre todo en altura, afectaría evaluación e invalidación. No se programa ni asigna etapa.|

## 15. Hallazgos clasificados

Una fila por hallazgo, sin volver a contar sus manifestaciones en otras secciones. Severidad alta implica que una elección distinta altera el resultado o amenaza integridad. Media exige especificación o control antes de aceptar la función. Baja es informativa. La puerta indica qué queda condicionado, no autoriza el trabajo.

|ID|Naturaleza|Severidad y puerta|Evidencia|Consecuencia y acción propuesta|
|---|---|---|---|---|
|H01|Ambigüedad contractual|Alta · cierre y 7D.3 resolución|D 6–9,109–113,125|Sin base no hay objeto para copiar. Definir ausencia, alta, retorno a herencia y estados admitidos en §16.|
|H02|Ambigüedad contractual|Alta · cierre y 7D.3 referencias|D 68–76,79 y PF 1345–1351|La igualdad de tupla tras desaparición no prueba por sí sola continuidad. Fijar regla para retorno fuera del historial.|
|H03|Ambigüedad contractual|Media · cierre y 7D.3 componentes|D 20–22,31–34|Un puente solo lineal puede cambiar recuento y área central. Definir continuidad sin cambiar suma, borde ni existencia.|
|H04|Ambigüedad contractual|Alta · cierre y alcance de 7D.3|D 37–41,178, PF 1683 ss. y C2|Se exige unión, sin precisar ampliación de autoría. Delimitar entradas sintéticas y formas admitidas en escena.|
|H05|Decisión de implementación pendiente|Media · 7D.3|D 13–16,65–67,79|Representaciones incongruentes romperían igualdad y reapertura. Documentar normalización exacta, parámetros activos y pruebas de retorno antes del uso compartido.|
|H06|Decisión de implementación pendiente|Alta · aceptación de 7D.3|D 43–60 y C2|Sin evidencia de predicados y tolerancias puede cambiar la aceptación. Comparar métodos y justificar por magnitud, con salida indeterminada.|
|H07|Limitación del código actual|Alta · entrada real de solapes|Spatial.cpp 57–76 y SceneCodec.cpp 89|Un solape no pasa validación. Mantener el rechazo actual hasta autorización expresa de un cambio compatible. Separar ensayo neutral.|
|H08|Riesgo técnico|Alta · evidencia 7D.3|C1–2, D 60|Pérdida previa en float puede dominar el resultado. Separar medición de matriz y recorte antes de rediseñar.|
|H09|Riesgo técnico|Alta · 7D.3|D 81–101,166–175 y §10|Caja rotada, productos y temporales pueden agotar recursos aun con N bajo. Estimar, comprobar rango y cancelar sin publicación parcial.|
|H10|Riesgo técnico|Alta · 7D.3/4|D 90–101 y C5|Historial o cambios rápidos pueden publicar un índice antiguo. Verificar entradas al publicar y contrastar ambas direcciones.|
|H11|Limitación del código actual|Alta · 7D.4 antes de editar|C5–8, D 103–125|El lector no acepta los nuevos esquemas. Ampliar por tipo, autorización, copias, retorno canónico y rechazo seguro de lectores anteriores.|
|H12|Limitación del código actual|Alta · 7D.4 operaciones conjuntas|Store.cpp 192–219,328–406 y SceneCodec.cpp 245–287|Un folder no identifica varias revisiones. Revisar protocolo de lote antes de implementarlo o bloquear esa publicación.|
|H13|Requisito omitido|Media · diseño de 7D.4|D 141–149 y C5|Se exige historial por ámbito sin precisar unidad de reversión entre autoridades y edición sucia. Especificar orden, conflictos y cancelación antes de habilitarlo.|
|H14|Observación no bloqueante|Baja · actualización futura|ROADMAP 59,78–83 frente a D 153–180|Salida anterior más amplia y tentativa. Alinear texto futuro y conservar P-165 sin modificar 7B.|
|H15|Observación no bloqueante|Baja · evidencia|D 3,183 y §4|No hay transcripción original ni informe 7A directo localizado. Mantener advertencia de procedencia, sin presentar ejemplos como norma.|

**Recuento** de 15 hallazgos. Contradicción confirmada 0, ambigüedad contractual 4, requisito omitido 1, limitación del código actual 3, riesgo técnico 3, decisión de implementación pendiente 2 y observación no bloqueante 2.

H01–H04 condicionan el cierre recomendado. Para iniciar una implementación fiel de las partes correspondientes de 7D.3 faltan esas definiciones y la autorización expresa. H05 se especifica al diseñar el núcleo. H06, H08–H10 deben verificarse durante esa subetapa, sin exigir los resultados antes de investigar. H07 bloquea introducir solapes reales con el modelo vigente, no el cálculo independiente de unión. H11–H13 bloquean las respectivas operaciones permanentes, sin impedir ensayos neutrales.

## 16. Preguntas para resolución del autor

1. **H01. ¿Qué debe ocurrir cuando no existe configuración general?** Una opción es representar herencia sin resolver, sin casillas, y permitir introducir manualmente una propia completa incluso en proyecto v1. Otra es distinguir «sin configurar» de una intención explícita de heredar, con selección diferenciada al restablecer y mayor información de estado. En ambas, conservar la evaluación heredada de escenas antiguas cuando exista base y permitir v3 propia sin elevar el proyecto. Precisar si v2 de proyecto puede omitir base y si una v3 sin declaración es válida o incompleta.
2. **H02. ¿Puede reactivarse una referencia tras desaparecer la casilla y volver por edición ordinaria?** Aceptar tras prueba explícita de continuidad del mismo apoyo, clave y requisitos permitiría recuperar automáticamente solo casos demostrables. Exigir confirmación tras cualquier interrupción fuera de restauración o historial evita atribuir continuidad accidental, con más revisiones y necesidad de conservar el antecedente. Ninguna opción reasigna a otra clave.
3. **H03. ¿Cómo se cuentan regiones de área positiva ligadas únicamente por un tramo sin anchura?** Conectividad del interior las separa cuando solo hay un puente degenerado. Admitir enlace lineal de longitud positiva las agrupa y cambia el área de componente central. En ambos casos descartar contactos aislados sin área, separar contactos solo puntuales y disolver costuras artificiales. No deducir movimiento.
4. **H04. ¿Se exige crear y guardar exclusiones superpuestas en esta entrega o únicamente demostrar su unión en el cálculo neutral?** Mantener autoría 7C permite probar la unión con entradas controladas independientes. Admitir nuevas superposiciones reales exige autorizar cambios en validación, editor y compatibilidad de formato, especificando cruces, contactos y anidaciones entre exclusiones sin relajar reglas de huecos. No se presume ese permiso.
5. **H13, antes del editor. ¿Cómo debe deshacerse una operación con efectos inseparables en proyecto y escena?** Un comando coordinado revierte todo el plan validado y exige historial compatible entre ámbitos. Otra opción es impedir ediciones conjuntas hasta disponer de coordinación, dejando solo operaciones realmente independientes. No admitir reversión parcial inconsistente.

## 17. Plan posterior propuesto

### Frontera obligatoria

En 7D.3 definir tipos, invariantes y funciones sobre valores suministrados en memoria por pruebas o instantáneas de solo lectura. Poder expresar una configuración como entrada no equivale a incorporarla como campo editable de un proyecto real. No activar cambios autoritativos, comandos permanentes, escritura, migraciones o nuevos valores de alta en producción antes del soporte completo de lectura y guardado. Si un tipo pasa a formar parte utilizable de SceneDocument o Project desde 7D.3, adelantar el bloque mínimo de persistencia recuperable y sus pruebas en el mismo incremento previa aprobación de la secuencia, o mantenerlo aislado hasta 7D.4. Nunca permitir que guardar con el códec anterior pierda cambios.

### 7D.3 · Modelo neutral y generación

|Orden|Trabajo propuesto|Evidencia de salida|
|---|---|---|
|1|Resolver H01–04 para los módulos afectados. Definir tipos neutrales, procedencia, configuración efectiva, tupla, estados y clasificación de error.|Pruebas sin Qt/OpenGL de legado y altas, copia, restablecimiento, equivalencia, negativos, ángulos y límites.|
|2|Evaluar mundo, marco de retícula y centro. Medir precisión de entrada y establecer referencias analíticas.|Horizontales, alturas negativas, rampas, ancestros, escalas, degeneraciones y coordenadas grandes.|
|3|Intersección y componentes, políticas y bordes, unión de restricciones con procedencia. Contrastar algoritmos antes de solicitar cualquier dependencia.|Todos los oráculos de §8 y casos 01–17 de 7D.1, incluidas costuras, solapes, descartes y salida indeterminada.|
|4|Generación completa, vectores e inspección multinivel. Resolver referencias, invalidar, estimar recursos, cancelar y publicar coherentemente.|Casos 18–22 y 24 de 7D.1 en memoria, restauración, copia, desaparición, concurrencia lógica de resultados y comparación reproducible.|
|5|Revisión de resultados, rangos y limitaciones. Identificar qué contrato de datos debe preservar el escritor.|Informe verificable de unitarias y regresión neutral. No aceptar con pérdida silenciosa, uso obsoleto o criterios numéricos sin evidencia.|

### 7D.4 · Editor visual y persistencia

1. Antes de ofrecer edición permanente, especificar combinaciones válidas, campos, preservación de información desconocida, lectores y escritura determinista. Verificar proyecto v1/v2, catálogo v1 y escenas v1/v2/v3 de §11, con y sin configuración, sin reescritura al abrir.
2. Aprobar coordinación necesaria, respaldo y recuperación. Probar migraciones autorizadas y canceladas, conflictos externos, intervención de lector anterior y fallos antes y después de publicación. Comprobar caso 23 de 7D.1, reconstrucción y referencias huérfanas.
3. Integrar primero superposición e inspección de solo lectura. Probar elección entre apoyos de igual y distinta altura, sin nivel, filtros, vistas, navegación, contraste y coexistencia de controles.
4. Integrar ventana, vista previa, auditoría de impacto y edición reversible según H13 solo con guardado operativo. Verificar herederas cerradas, cambios de ancestros, cancelación y cambios sin guardar. Comprobar equivalencia entre vista aceptada y resultado reabierto.
5. Salida condicionada a integración trazable, ausencia de pérdida de datos, coherencia tras historial y regresión 6C–7C.1.

### 7D.5 · Integración y validación

- Repetir matriz D 177–180 y casos 01–24 de la investigación con versiones, entradas y oráculos registrados. Ensayar proyectos nuevos y previos, datos desconocidos, respaldo, recuperación repetida, rechazo de lectores antiguos y apertura sin mutación. Incluir regresiones de importación, escenas, jerarquías, manipulación y dibujo.
- Objetivos de ensayo de 100, 1.000, 10.000 y 100.000 casillas, sin garantía de capacidad. Variar dispersión, inclinación, complejidad, fragmentación y apoyos por columna. Registrar hardware, compilación, configuración, repeticiones, método y datos brutos. Separar candidatas, generadas y descartadas, generación y regeneración, latencia de consulta, visualización, apertura y guardado, memoria estable y pico por fase. Registrar cancelaciones y fallos sin ajustar la configuración.
- Preparar proyecto de ejemplo y distribución portable solo con autorización futura. Verificar en entorno limpio integridad y apertura. Manualmente recorrer herencia y copia, lado, origen, giro, rectángulo y cóncavo, tres políticas, hueco central, restricciones, islas, rampa, superposición y filtros. Probar guía independiente, entidad asociada, edición, historial, cancelación, guardado y herramientas previas.
- D 175 consigna 16 MiB principales, 8 de video y 2 de audio para Dreamcast como referencias físicas separadas, sin medición propia ni presupuesto asignado. Conservar posibilidad de correspondencia y precálculo posterior. Ningún límite universal, selección binaria, objetivo de FPS o exportador.
- Entregar trazabilidad de cada regla a evidencia, defectos, resultados, límites y pendientes para aceptación expresa. Sin movimiento, rutas, conexiones funcionales, ocupación dinámica, reservas, combate, plataformas en juego, físicas, exportación definitiva, optimización específica prematura ni P-172.

## 18. Propuesta de actualización documental

**A-143 — Cuadrícula táctica multinivel** resulta viable como candidato. Búsqueda de A-143 en README y docs sin ocurrencias y registro TD 165–169 hasta A-142. Revalidar disponibilidad al incorporar. No se asigna identificador ni se actualiza documento.

|Documento y ubicación|Propuesta y enlaces cruzados|
|---|---|
|README.md 7–15|Distinguir autoría aceptada de cuadrícula aprobada aún no implementada. Enlazar TD y ROADMAP.|
|docs/ARCHITECTURE.md 92 ss.,574 y 609 ss.|Dependencias del núcleo, evaluación mundial, vigencia, publicación, medición y separación entre editor y destino. Enlazar PF y SM.|
|docs/PROJECT_FORMAT.md 171–249,1339–1366,1530 ss.,1651–1712|Alojar reglas individuales tras contratos de 7C, matriz de versiones, ausencia, configuración, referencias y recuperación. Conservar historia de v2 y obligaciones PE. Remitir a TD para estado y preguntas abiertas.|
|docs/SCENE_MODEL.md 156 ss.,331 ss.|Marco y centros, apoyo, políticas, componentes, exclusiones, posición libre y estado derivado. Vincular reglas de PF sin duplicar formato.|
|docs/TECHNICAL_DECISIONS.md 165–169,200–255,419–430|Registrar bloque candidato y alternativas con enlaces a PF, alcance de evidencia y relación con A-138–142. Mantener pendientes y procedencia documental.|
|docs/ROADMAP.md 57–83|Actualizar estado de investigación y decisiones solo tras autorización. Separar 7D.3–5, criterios de salida, frontera de persistencia y alcance aplazado de P-165.|

Posibles cuestiones para seguimiento sin numeración nueva: continuidad y equivalencia en P-161/164, error y topología en P-162/164, coordinación de lote e historial en P-163 y pendientes PE, y mediciones en P-171. Crear otro pendiente solo si su alcance no queda cubierto, tras decisión del autor.

## 19. Dictamen de cierre

La aprobación de las doce alternativas es compatible con mantener precisiones pendientes. Recomiendo resolver H01–H04 y dejar registrada su interpretación antes de declarar cerrado el contrato técnico. H13 puede resolverse antes del diseño transaccional de 7D.4. El prototipo ofrece una base viable, con limitaciones concretas de validación y guardado. No hay demostración experimental de 7D, cierre automático de pendientes ni autorización implícita para actualizar documentación o comenzar 7D.3.

## 20. Verificación de integridad

Inventario inicial de 1.821 archivos fuera de .git, incluidos ignorados y 330 archivos con «portable» en la ruta. SHA-256 individual en hexadecimal mayúsculo, espacio y ruta relativa de Windows, filas ordenadas por FullName en PowerShell y unidas por LF sin terminador. SHA-256 del conjunto en UTF-8 `655F4CAF4E94DD2D680B5FC608D64AE0299394197D5737B52259279D67757362`. Dos lecturas iniciales independientes dieron la misma huella. Para la comparación final se excluye únicamente esta entrega además de .git, cuyo índice, rama y HEAD se controlan por separado.

El cotejo posterior a la creación reprodujo exactamente la huella agregada, los recuentos, la rama, HEAD y la huella del índice de §2. Sin diferencias preparadas ni cambios en archivos preexistentes, incluidos código, pruebas, documentos oficiales, decisiones locales y distribuciones portables. Git muestra las dos entradas sin seguimiento DECISIONES_TECNICAS_7D2.md y AUDITORIA_CONSISTENCIA_7D2.md. Solo la segunda es nueva. No hubo compilación, ejecución de pruebas, migración, commit ni push.

Alcance de búsqueda de antecedentes: se revisó el workspace y se localizó la copia de 7B en Descargas. La búsqueda recursiva complementaria en carpetas personales no se completó. La falta de 7A en lo revisado no acredita su ausencia en todo el equipo.
