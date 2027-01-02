# Enlace Nocturno — 7D.3c: propuesta de ratificación documental

**Fecha:** 26/12/2026  
**Estado:** propuesta para revisión del autor; no incorpora A-146 ni autoriza implementación.

## Procedencia y alcance

El autor aprobó los seis bloques originales (84 decisiones) y la planificación en cinco incrementos. Tras la recuperación del contexto, las redacciones originales completas de C01–C05 no están disponibles. Los 67 incisos siguientes son **nuevas redacciones propuestas**, basadas en las síntesis conservadas de las decisiones aprobadas y en los contratos anteriores. No constituyen una transcripción literal histórica ni se certifica equivalencia textual. Deben ratificarse expresamente antes de adquirir carácter de referencia normativa. El bloque C06 reproduce el texto de las 17 decisiones disponible en la conversación, sin su ilustración gráfica; se conserva su aprobación previa.

A-143 (217 reglas y resoluciones H01–H04), A-144 (G01–G05 y CF01–CF04) y A-145 (108 decisiones por bloques, R01–R06, revisión correctiva local H01–H07 y CB01–CB04) permanecen vigentes. No se cierran P-45, P-162, P-163, P-164, P-171, P-173, P-174 ni H13.

## C01 — Precisión numérica (12 incisos reconstruidos)

**C01.01 — Evaluación extremo a extremo.** Considerar precisión, representabilidad y pérdida de información desde los datos autoritativos y sus transformaciones hasta las coordenadas de cuadrícula, predicados, intersecciones, áreas, clasificaciones y alturas. Verificar por separado pérdidas heredadas y errores introducidos por el cálculo.

**C01.02 — Autoridad de los valores.** Distinguir valores autoritativos almacenados, representaciones de cálculo y valores de presentación. No inferir una intención decimal que se haya perdido en una codificación anterior ni corregir los datos por aproximación. Un valor representado puede tratarse exactamente respecto de su propia representación.

**C01.03 — Marcos de cálculo.** Permitir coordenadas locales y regionales, y rebases numéricos verificables, para evitar cancelación y pérdida de precisión. Estos marcos no modifican geometría autoritativa, configuración de cuadrícula, identidad contextual ni relaciones espaciales.

**C01.04 — Centro matemático.** El centro nominal es único y responde a 7D-02.03. Puede expresarse mediante una representación compuesta o local suficientemente fiable aunque su posición mundial no pueda representarse exactamente en un único double. No desplazarlo ni confundir una aproximación de presentación con la posición usada para decidir. Si el error puede cambiar una propiedad y no puede resolverse, declarar esa propiedad indeterminada.

**C01.05 — Índices verificables.** Determinar índices por piso matemático, incluyendo los negativos, siempre que el resultado pueda demostrarse incluso si la coordenada intermedia no es exactamente representable. En caso contrario ampliar la robustez o conservar la incertidumbre. No ajustar posiciones a bordes por proximidad.

**C01.06 — Identidad angular.** La normalización angular debe representar la equivalencia matemática módulo 360° y preservar distinciones entre valores no equivalentes del dominio autoritativo. Separar representación canónica para identidad y evaluación trigonométrica para cálculos. No usar tolerancias angulares, redondeos o huellas como autoridad de identidad. La codificación concreta permanece pendiente de demostrar.

**C01.07 — Transformaciones antes de la pérdida.** Cuando los datos autoritativos permitan evitar una pérdida introducida por matrices intermedias, evaluar a partir de esos datos con precisión adecuada. No recuperar información inexistente convirtiendo una matriz ya degradada a double. No autorizar por este motivo una reescritura general de Transform ni modificar persistencia.

**C01.08 — Métodos complementarios.** Combinar double, predicados robustos, cotas de error justificadas y, cuando corresponda, mayor precisión o aritmética exacta/racional. Elegir según la operación y sus garantías, no imponer un único tipo numérico ni adjudicar todavía un proveedor definitivo.

**C01.09 — Tolerancias por finalidad.** Separar tolerancias y criterios de representación, predicados, construcción, área, cobertura, altura y presentación. Justificar sus valores mediante pruebas. No usar un epsilon global, ni convertir una tolerancia numérica en una regla geométrica o funcional que altere bordes, contactos, componentes o identidades.

**C01.10 — Incertidumbre localizada.** Evaluar independientemente cada propiedad. Las cotas de error, cuando se usen, deben justificar una decisión inequívoca; ante un umbral inclusivo, no declarar cumplimiento o incumplimiento si el intervalo admisible admite ambos. Preservar resultados fiables y bloquear solo el uso dependiente de lo no verificado.

**C01.11 — Causas diferenciadas.** Distinguir entradas inválidas, resultados no representables, pérdida heredada de información, pérdida durante el cálculo, conversión insegura, incertidumbre no resuelta y resultados demostrablemente incorrectos. No confundir una configuración válida no evaluable con una entrada inválida.

**C01.12 — Verificación obligatoria.** Tratar CB02 y las sondas correctivas de 7D.3b, casos ordinarios con origen decimal y ángulos negativos, índices próximos a límites, jerarquías con grandes traslaciones y corredores estrechos. Demostrar el alcance real de las garantías, sin proclamar exactitud universal.

## C02 — Preparación geométrica (13 incisos reconstruidos)

**C02.01 — Fuente autoritativa.** Preparar geometría a partir de definiciones espaciales confirmadas pertinentes para la cuadrícula, no de la malla visual, cámara, selección ni previsualización del editor.

**C02.02 — Marcos de origen.** Distinguir superficies independientes definidas en el marco de la escena y superficies ancladas a entidades definidas en el marco correspondiente. No volver a transformar una geometría ya evaluada en coordenadas mundiales.

**C02.03 — Transformaciones aplicables.** Evaluar una sola vez la jerarquía pertinente y respetar los marcos explícitos de entidades, instancias y nodos importados cuando correspondan. No incluir transformaciones de recursos únicamente visuales ni deducir vínculos espaciales por coincidencia.

**C02.04 — Dominio de geometría.** Mantener las formas admitidas vigentes: superficies planas horizontales o inclinadas, rectángulos y polígonos convexos o cóncavos, con huecos cuando corresponda. No introducir geometrías curvas, físicas o formas nuevas por medio de este incremento.

**C02.05 — Plano evaluado.** Conservar el plano mundial resultante de la geometría y sus transformaciones válidas. No aplanar una superficie para corregirla. Nivel organizativo, cámara, visualización y plano geométrico son conceptos distintos.

**C02.06 — Validación.** Verificar finitud, coplanaridad, validez de contornos, degeneración y transformaciones según el modelo vigente, incluyendo restricciones de escala negativa y nula. No reparar automáticamente geometría. Distinguir transformación imposible o inválida de resultado numéricamente indeterminado.

**C02.07 — Proyección horizontal.** Evaluar el área de apoyo mediante la proyección X/Z y no mediante el área inclinada del plano. Distinguir área proyectada nula, geometría inválida e indeterminación. No imponer un máximo funcional de pendiente en esta etapa.

**C02.08 — Huecos.** Preservar su identidad, marco y relación con la superficie responsable; aplicar las condiciones de validez y fronteras vigentes. No introducir autorización implícita de solapamientos o contactos entre huecos no admitidos por el modelo.

**C02.09 — Exclusiones diferidas.** Conservar sus referencias y metadatos pertinentes, sin descontarlas del apoyo ni incorporar todavía su unión o evaluación efectiva. La generación de restricciones corresponde a 7D.3d.

**C02.10 — Independencia de superficies.** Preparar y evaluar cada superficie por separado, incluso si coincide o se superpone espacialmente con otra. Los niveles son organizativos; no equivalen a alturas ni fusionan geometrías.

**C02.11 — Representación preparada.** Una instantánea neutral podrá conservar identidad y procedencia, contornos mundiales evaluados, plano, marco de cálculo, geometría proyectada, huecos, límites conservadores, referencias de exclusiones, revisión, dependencias y diagnósticos. Es información derivada en memoria, no un nuevo formato autoritativo persistente.

**C02.12 — Alcance de fallos.** Localizar los errores e incertidumbres de preparación en la superficie y propiedades afectadas. No hacer desaparecer silenciosamente una superficie ni declarar completo un alcance que no pudo evaluarse.

**C02.13 — Verificación de preparación.** Probar transformaciones jerárquicas, escalas admitidas incluidas las no uniformes, geometría independiente/anclada, solapamientos, huecos, defectos y equivalencias ante cambios exclusivamente visuales.

## C03 — Backend geométrico (12 incisos reconstruidos)

**C03.01 — Criterios de selección.** Priorizar corrección semántica, detección o tratamiento de incertidumbre, dominio admitido y condiciones de licencia antes de mantenimiento, velocidad y memoria. El rendimiento no compensa resultados incorrectos.

**C03.02 — Candidato principal provisional.** Evaluar Boost.Geometry 1.93.0 como candidato principal provisional para Windows. Esto no constituye selección definitiva ni autorización de dependencia productiva. Su calificación y condiciones de distribución deben revisarse expresamente.

**C03.03 — Alternativas conservadas.** Mantener Clipper2 como candidato alternativo y conservar CGAL, GEOS y métodos propios como referencias o alternativas conforme al banco experimental. El oráculo racional conserva su papel independiente. No incorporar un segundo backend productivo sin autorización específica.

**C03.04 — Independencia de contratos.** El modelo de escena y los contratos públicos de cuadrícula no dependerán de tipos, convenciones o identidades internas de la biblioteca. Un adaptador neutral delimitará las entradas, salidas y capacidades.

**C03.05 — Responsabilidades.** Mantener bajo control del núcleo las transformaciones, índices, centro nominal y altura; utilizar el backend para las operaciones geométricas que hayan demostrado fiabilidad. La clasificación puntual y reconstrucción de componentes requieren verificación específica. El coordinador preservará estados, evidencia y diagnósticos.

**C03.06 — Conversiones explícitas.** Verificar dominio, finitud, rango, precisión, cuantización y posibles degeneraciones antes y después de transformar datos para el backend. No ocultar pérdidas ni asumir que la salida representa exactamente el objeto autoritativo.

**C03.07 — Normalizaciones admisibles.** Permitir normalización de orientación, cierre de anillos u orden cuando sea semánticamente equivalente y verificable. No reparar, simplificar, fusionar, cerrar huecos, desplazar bordes ni eliminar corredores por comodidad del algoritmo.

**C03.08 — Rutas robustas.** Permitir rutas especializadas o alternativas verificadas cuando el método inicial no sea fiable. No decidir por votación entre bibliotecas, promedio de áreas ni coincidencia entre métodos sin fundamento independiente.

**C03.09 — Reproducibilidad.** Fijar versión, fuente, huella, configuración de compilación, dependencias transitivas, licencias y procedimiento de obtención. Las actualizaciones requieren verificación explícita; no depender de descargas implícitas no controladas en compilaciones ordinarias.

**C03.10 — Licencias y distribución.** Revisar las condiciones concretas para fuentes, binarios, paquetes portables, vinculación y dependencias, y documentar avisos y atribuciones pertinentes. La investigación técnica no constituye dictamen legal definitivo.

**C03.11 — Dreamcast independiente.** No imponer el backend Windows al runtime de Dreamcast. Conservar el modelo neutral para una implementación posterior compatible con sus recursos y herramientas. No extrapolar resultados de Windows a la consola.

**C03.12 — Calificación y autorización.** Antes de incorporar el backend productivo, resolver obligatoriamente las limitaciones CB02, calificar operaciones aplicables con los casos de 7D.3a (incluido A09 y las reglas H03/H04 según alcance), evaluar fiabilidad y licencias, y presentar evidencia al autor. Se requiere su autorización expresa para la incorporación; un resultado incorrecto impide habilitar la operación afectada.

## C04 — Generación y cobertura (15 incisos reconstruidos)

**C04.01 — Unidad de generación.** Evaluar por superficie, contexto de cuadrícula e índices. No sumar apoyo de superficies independientes ni fusionar sus casillas por coincidencia.

**C04.02 — Enumeración conservadora.** Obtener límites en coordenadas de cuadrícula que incluyan todos los candidatos con posible área positiva. Admitir sobreenumeración verificable, nunca omisiones por redondeo o límites inseguros.

**C04.03 — Candidatos y estados.** Diferenciar candidato, casilla existente, descartada, indeterminada y no evaluada. La ausencia de un registro no demuestra inexistencia si el alcance no está evaluado o certificado.

**C04.04 — Casilla nominal.** Q es el cuadrado matemático de lado s en el contexto aprobado, con esquinas calculadas coherentemente y área horizontal s². Distinguir la geometría cerrada de Q de la convención semiabierta de asignación de índices mediante piso matemático.

**C04.05 — Apoyo.** Definir el apoyo P como Q ∩ (S − H), donde S es la proyección de la superficie y H representa sus huecos incluyendo las fronteras sin apoyo. Puede prepararse previamente S − H si se demuestra equivalencia y se conserva la semántica de pertenencia. Las exclusiones no se sustraen de P.

**C04.06 — Medidas.** Conservar área de apoyo y razón de cobertura como propiedades distintas; calcular la segunda respecto de s². No ajustar silenciosamente áreas o porcentajes a cero, uno o un umbral. Diagnosticar incoherencias o incertidumbres con criterios justificados.

**C04.07 — Cobertura completa.** Exigir que toda Q pertenezca al apoyo válido, incluidas sus fronteras. Una cobertura del 100 % por área no basta: una frontera de hueco sin apoyo que toque Q puede impedir la política completa sin reducir su área. Conservar esta evidencia de pertenencia incluso si la operación booleana regularizada descarta rasgos de medida cero.

**C04.08 — Política de centro.** Exigir área de apoyo positiva y que el centro nominal pertenezca al apoyo válido, con las reglas aprobadas para borde exterior y huecos. No desplazar el centro.

**C04.09 — Política mínima.** Exigir área positiva y cobertura mayor o igual al umbral configurado. El umbral es inclusivo. Un mínimo de cero no admite apoyos de área nula; no introducir margen funcional por tolerancia.

**C04.10 — Contactos sin área.** El contacto por punto o línea carece de área positiva y no genera por sí mismo una casilla, incluso bajo mínimo 0 %. Distinguir un contacto de área nula demostrado de una posible área positiva indeterminada.

**C04.11 — Evidencia local.** Separar la decisión de existencia de la casilla de las propiedades de área, centro, altura y componentes. Una prueba fiable de incumplimiento de una condición necesaria puede decidir el descarte aunque otras propiedades no se hayan determinado. No convertir una incertidumbre de componentes en error de área conocida ni afirmar aceptación sin todas las condiciones necesarias.

**C04.12 — Restricciones no evaluadas.** No descontar exclusiones del área de apoyo ni declarar ausencia de restricciones por no haberlas evaluado. Mantener el estado correspondiente hasta 7D.3d.

**C04.13 — Alcance de referencia.** La generación completa del alcance solicitado es la referencia. Usar representación dispersa y orden reproducible por superficie. Conservar evidencia o posibilidad de inspección bajo demanda de candidatos descartados. Optimización incremental e invalidación productiva quedan diferidas a 7D.3e.

**C04.14 — Recursos y cancelación.** Comprobar rangos, índices, cantidades y posibles desbordamientos antes de recorrer o reservar memoria. Estimar recursos y respetar límites explícitos, sin imponer máximos funcionales arbitrarios. Cancelar de forma controlada y no declarar completo un alcance truncado.

**C04.15 — Verificación.** Incluir casos analíticos, rotación, índices negativos y límites, huecos y contacto con sus fronteras, cobertura completa distinta del 100 % por área, umbrales inclusivos, contactos puntuales/lineales, superficies superpuestas, corredores estrechos y cancelación.

## C05 — Centro, altura y componentes (15 incisos reconstruidos)

**C05.01 — Centro obligatorio.** Evaluar el único centro nominal matemático de cada casilla según el contexto de cuadrícula. No sustituirlo por centroide, punto interior alternativo ni posición desplazada.

**C05.02 — Clasificación central.** Distinguir interior del apoyo, frontera exterior, interior de hueco, frontera de hueco, exterior, indeterminado y no evaluado. Preservar los estados de error correspondientes y no reducir la clasificación a un booleano sin evidencia.

**C05.03 — Semántica de fronteras.** Borde y vértices exteriores pertenecen al apoyo; interiores, bordes y vértices de huecos no proporcionan apoyo. Aplicar estas reglas independientemente de la convención de la biblioteca y sin cambiar geométricamente el punto.

**C05.04 — Independencia de cobertura y centro.** Un área positiva o la aceptación por porcentaje no demuestran apoyo central. Clasificación central y cobertura son propiedades independientes; ninguna sustituye la evidencia exigida por la política aplicable.

**C05.05 — Altura del plano.** Calcular la altura del centro mediante el plano mundial evaluado. Para un plano con normal (nx, ny, nz) y punto (x0, y0, z0), usar y = y0 − [nx(x − x0) + nz(z − z0)] / ny cuando ny permita una evaluación válida y fiable. Distinguir divisor nulo, degeneración e incertidumbre; no imponer límite funcional de pendiente.

**C05.06 — Altura y posición apoyada.** Separar altura matemática del plano en el centro de existencia de apoyo y de posición utilizable. El plano puede proporcionar altura en un punto exterior o de hueco sin que exista una posición apoyada allí.

**C05.07 — Identidad independiente de altura.** No incorporar la altura a la identidad de la casilla. Cada superficie mantiene su identidad contextual; una modificación de altura exige las reevaluaciones correspondientes, no reasignación por proximidad.

**C05.08 — Continuidad de área.** Identificar componentes de apoyo según H03 de A-143: contactos exclusivamente por punto o línea no constituyen continuidad de área; una unión por arista que forme región continua sí puede hacerlo. Un corredor de ancho positivo verificable conserva continuidad sin umbral funcional de anchura.

**C05.09 — Costuras artificiales.** Reconstruir componentes de la geometría de apoyo eliminando divisiones artificiales de triangulación o fragmentación equivalente. No identificar directamente la cantidad de polígonos devueltos por un backend con la cantidad semántica de componentes.

**C05.10 — Áreas por componente.** Conservar el área de cada componente y el área total; comprobar su coherencia mediante comparaciones y cotas justificadas. No exigir igualdad estricta de valores redondeados cuando exista una diferencia de representación demostrada, ni ocultar discrepancias semánticas.

**C05.11 — Componente central.** Identificar el componente que contiene el centro solamente si la pertenencia es inequívoca. Si un centro sobre una frontera válida pertenece a varios componentes, representar la ambigüedad geométrica, diferenciándola de ausencia de apoyo, falta de evaluación e incertidumbre numérica. No seleccionar arbitrariamente uno.

**C05.12 — Una casilla por clave.** Mantener una única casilla por superficie, contexto e índices, aunque su apoyo esté fragmentado. Los componentes son evidencia derivada; no requieren UUID individual obligatorio ni originan centros o casillas adicionales.

**C05.13 — Geometría recuperable.** Los contornos de apoyo y sus componentes deben poder inspeccionarse o reconstruirse a partir de la misma instantánea y configuración. No exigir almacenar toda geometría en memoria; una reconstrucción debe corresponder al resultado y alcance originales.

**C05.14 — Sin compatibilidad funcional.** No evaluar transitabilidad de personajes, patrones de ocupación, movimiento, conexiones, rutas ni combate. Los resultados describen exclusivamente geometría de apoyo, no autorizaciones de desplazamiento.

**C05.15 — Verificación.** Probar centro sobre aristas y vértices exteriores y de huecos, rampas, alturas y superficies superpuestas, contactos por punto/línea, uniones por arista continua, corredores verificables, costuras de triangulación, centro con pertenencia ambigua y resultados de área con componentes parcial o totalmente indeterminados.

## C06 — Verificación, robustez y criterios de aceptación (17 incisos previamente aprobados)

El objetivo de este bloque es establecer qué evidencias deberá presentar Codex para demostrar que el generador geométrico funciona correctamente, respeta las decisiones arquitectónicas y no introduce regresiones.

### 1. Estrategia de verificación

### C06.01 — Trazabilidad normativa

Cada implementación deberá poder relacionarse con:

- A-143 y sus 217 reglas.
- A-144 y los resultados de investigación geométrica.
- A-145 y los contratos implementados en 7D.3b.
- Las decisiones C01–C06 aplicables.

La matriz de trazabilidad distinguirá los requisitos implementados, verificados, pendientes, bloqueados y diferidos a etapas posteriores.

No se exigirá implementar las 217 reglas en esta etapa, pero ninguna podrá ser contradicha.

### C06.02 — Oráculos independientes

La verificación utilizará, según corresponda:

- Soluciones analíticas conocidas.
- Aritmética racional exacta.
- Predicados geométricos independientes.
- Comparaciones con resultados de referencia previamente verificados.
- Pruebas de propiedades matemáticas.

La biblioteca geométrica evaluada no podrá actuar como su propio oráculo de corrección.

El hecho de que dos bibliotecas coincidan tampoco demostrará, por sí solo, que el resultado sea correcto.

### 2. Precisión numérica

### C06.03 — Resolución obligatoria de las limitaciones de 7D.3b

Deberán reproducirse y tratarse los rechazos excesivamente conservadores documentados en CB02.

Se recuperarán, como mínimo, los siguientes escenarios:

| Origen X | Centros aceptados anteriormente |
|---:|---:|
| 0 | 20/20 |
| 0,1 | 0/20 |
| 0,25 | 20/20 |
| 0,5 | 20/20 |
| 1,1 | 8/20 |
| 10,1 | 16/20 |

También deberán tratarse los rechazos de las rotaciones de −0,1° y −10,1°.

Los casos ordinarios matemáticamente válidos deberán poder procesarse sin exigir una representación mundial exacta en `double` cuando exista una representación alternativa suficientemente fiable.

### C06.04 — Preservación de las correcciones anteriores

La resolución de las limitaciones numéricas no podrá reintroducir los siete problemas detectados durante la revisión correctiva de 7D.3b.

Se conservarán las sondas H01–H07 y sus objetivos semánticos.

Si alguna expectativa dependía de una representación excesivamente restrictiva, solo podrá actualizarse mediante una justificación explícita, trazable y aprobada por el autor.

### C06.05 — Precisión de las transformaciones espaciales

Se verificará la evaluación de geometrías mediante:

- Transformaciones jerárquicas.
- Traslaciones de gran magnitud.
- Rotaciones.
- Escalas admitidas por el modelo.
- Orígenes regionales.
- Transformaciones de superficies ancladas a entidades.

Será obligatorio recuperar el caso experimental del padre ubicado a 100.000.000 m con un hijo desplazado 0,25 m.

No se aceptará la pérdida silenciosa de información que pueda evitarse utilizando los datos autoritativos disponibles.

### 3. Verificación geométrica

### C06.06 — Cobertura y políticas de aceptación

Se verificarán las tres políticas de cobertura aprobadas.

| Política | Condición principal |
|---|---|
| Completa | Toda la casilla pertenece al apoyo válido, incluidas sus fronteras. |
| Centro | El centro pertenece al apoyo válido y existe área positiva. |
| Mínima | La cobertura alcanza el umbral inclusivo y existe área positiva. |

Se incluirán casos exactamente iguales, inmediatamente inferiores e inmediatamente superiores a los umbrales.

También deberá comprobarse que una cobertura del 100 % por área no implique necesariamente cobertura completa según la semántica de fronteras aprobada.

### C06.07 — Centro y altura

Se verificarán:

- Centros interiores y exteriores.
- Centros sobre aristas y vértices exteriores.
- Centros dentro de huecos.
- Centros sobre fronteras de huecos.
- Alturas de superficies horizontales y rampas.
- Superficies superpuestas a diferentes alturas.
- Planos cuya altura pueda calcularse, pero que no proporcionen apoyo en el centro.

No se permitirá desplazar el centro para facilitar su evaluación.

### C06.08 — Componentes conexos y continuidad

La implementación deberá distinguir correctamente los siguientes casos:

[Ilustración original omitida en esta copia textual: contacto puntual, 2 componentes; unión por arista continua, 1 componente; corredor, 1 componente; triangulación, 1 componente.]

Un corredor de ancho positivo verificable conserva la continuidad. Las costuras artificiales de triangulación no dividen el apoyo.

Se incluirán corredores extremadamente estrechos, contactos únicamente lineales y reconstrucciones obtenidas a partir de diferentes triangulaciones.

No podrá establecerse un ancho mínimo funcional de conexión en esta etapa.

### C06.09 — Independencia de las representaciones

Se realizarán pruebas de equivalencia mediante modificaciones que preserven la geometría:

- Cambio del orden de los polígonos.
- Cambio del vértice inicial de un contorno.
- Inversión de orientación cuando sea admisible.
- Triangulaciones alternativas.
- Traslaciones y rotaciones equivalentes del sistema de referencia.
- Cambio del origen numérico de cálculo.

Estas operaciones deberán preservar los resultados geométricos correspondientes, siempre que la representación conserve la información necesaria.

No se exigirá identidad binaria entre representaciones matemáticamente equivalentes.

### 4. Calificación del backend geométrico

### C06.10 — Reutilización del banco experimental

Se reutilizarán los casos pertinentes de la investigación original y su ampliación:

| Evidencia de 7D.3a | Cantidad |
|---|---:|
| Casos originales | 151 |
| Fixtures de ampliación | 50 |
| Evaluaciones de ampliación | 56 |
| Sondas adicionales de estados | 8 |

Se incorporarán casos específicos de las nuevas decisiones C01–C05.

Las funciones correspondientes a restricciones y exclusiones, diferidas a 7D.3d, no se contabilizarán como implementadas.

### C06.11 — Criterios de calificación

La calificación distinguirá:

| Resultado | Interpretación |
|---|---|
| Correcto | Coincide con la referencia semántica verificable. |
| Indeterminado justificado | No puede establecerse un resultado fiable y se documenta la causa. |
| Incorrecto | Contradice un resultado verificable. |
| No soportado | La operación no está disponible. |
| No evaluado | La prueba no fue realizada. |

No será aceptable obtener artificialmente una elevada tasa de éxito declarando indeterminados todos los casos difíciles.

Los resultados incorrectos deberán corregirse o impedir la habilitación de la operación afectada.

### C06.12 — Autorización independiente del backend

Boost.Geometry 1.93.0 conserva su condición de candidato principal provisional para Windows, conforme a C03.

Antes de autorizar su incorporación productiva deberán presentarse:

- Resultados de calificación.
- Limitaciones detectadas.
- Tratamiento de incertidumbre.
- Dependencias.
- Versiones y huellas de integridad.
- Condiciones de licencia y redistribución.
- Alternativas ante operaciones no fiables.

**La aprobación de C06 no constituye la selección definitiva del backend ni autoriza por sí misma su incorporación productiva.**

### 5. Robustez operativa

### C06.13 — Resultados parciales e incertidumbre

Se comprobará la independencia de los estados de cada propiedad geométrica.

Por ejemplo:

| Propiedad | Resultado posible |
|---|---|
| Área de apoyo | Determinada |
| Clasificación del centro | Determinada |
| Altura | Determinada |
| Componentes conexos | Indeterminados |

La incertidumbre de los componentes no deberá invalidar automáticamente el cálculo fiable del área o de la altura.

Sin embargo, ninguna operación dependiente podrá utilizar como confirmado un resultado indeterminado.

También se comprobarán entradas inválidas, cancelaciones, errores internos, operaciones no soportadas y agotamiento de recursos.

### C06.14 — Integridad del alcance generado

Se verificará que:

- La enumeración conservadora no omita candidatos necesarios.
- Los índices y cantidades sean representables.
- No existan desbordamientos silenciosos.
- Los límites de recursos sean explícitos.
- La cancelación no produzca falsos resultados completos.
- Una evaluación incompleta no implique inexistencia de casillas.

La coordinación integral de vigencia, regeneración y publicación continuará reservada a 7D.3e.

### 6. Rendimiento y regresiones

### C06.15 — Mediciones de rendimiento

Se medirán separadamente las operaciones disponibles:

- Preparación de superficies.
- Enumeración de candidatos.
- Intersección y cobertura.
- Clasificación del centro.
- Evaluación de altura.
- Reconstrucción de componentes.
- Memoria utilizada.
- Capacidad de cancelación.

Se procurará reproducir cargas de 100, 1.000, 10.000 y 100.000 candidatos, registrando las características de la geometría y del entorno de ejecución.

Estas cantidades no constituyen límites funcionales ni presupuestos de rendimiento.

Tampoco se extrapolarán los resultados de Windows a Dreamcast.

### C06.16 — Regresiones y reproducibilidad

Se ejecutarán las tres suites neutrales incorporadas en 7D.3b, las nuevas pruebas de 7D.3c y las 17 suites de regresión existentes en Windows Release.

Se verificará nuevamente la independencia del núcleo respecto de Qt y OpenGL.

El timeout oficial de `import_model` permanecerá en 45 segundos. P-174 continuará abierto, salvo que exista evidencia suficiente para resolverlo mediante una revisión independiente.

No se modificarán expectativas ni condiciones de prueba con el objetivo de ocultar regresiones.

### 7. Aceptación y entrega

### C06.17 — Evidencias obligatorias y cierre controlado

La implementación deberá entregar, como mínimo:

| Entregable | Contenido |
|---|---|
| `INFORME_ETAPA7D3C.md` | Implementación, resultados y limitaciones. |
| `MATRIZ_TRAZABILIDAD_7D3C.md` | Correspondencia con las decisiones aprobadas. |
| `PRUEBAS_7D3C.md` | Casos, resultados e instrucciones de reproducción. |
| `BENCHMARK_GEOMETRIA_7D3C.csv` | Mediciones brutas. |
| `INVENTARIO_7D3C.md` | Archivos, tamaños y SHA-256. |
| Diff exclusivo | Cambios atribuibles a la etapa. |
| Registros de ejecución | Evidencia de compilaciones, pruebas y mediciones. |

Se preservarán las decisiones anteriores, los bancos experimentales, los cambios legítimos preexistentes y los antecedentes de regresión.

La ejecución deberá respetar las autorizaciones intermedias, especialmente la calificación del backend antes de su incorporación productiva.

No se realizarán commits, push ni cierre formal sin autorización expresa del autor.

## Planificación ya aprobada (no equivale a autorización de ejecución)

| Incremento | Alcance |
|---|---|
| 7D.3c-I | Consolidación documental, auditoría del código existente y reproducción de limitaciones. |
| 7D.3c-II | Precisión numérica y preparación geométrica. |
| 7D.3c-III | Calificación experimental del backend. |
| 7D.3c-IV | Implementación del generador geométrico, previa autorización expresa del backend. |
| 7D.3c-V | Verificación integral, regresiones y entrega para revisión. |

Obligaciones vigentes no sustituidas por el resumen C06: distinguir memoria permanente y picos temporales (7D-12.11); realizar la verificación manual que corresponda al alcance (7D-12.18). No iniciar 7D.3d (restricciones/exclusiones), 7D.3e (consultas, regeneración, vigencia y publicación), 7D.3f (verificación y optimización integral), 7D.4 (interfaz y persistencia) ni 7D.5 (integración/aceptación final).

## Pronunciamiento solicitado

Ratificar las nuevas redacciones C01.01–C05.15 (67 incisos) para usarlas como referencia normativa, sin afirmar que reproducen literalmente el texto histórico. C06.01–C06.17 conserva su aprobación previa. La ratificación no consolida automáticamente A-146 ni autoriza implementación, selección definitiva del backend, commits o push. Después de ratificar corresponde realizar el contraste individual con las normas vigentes y solicitar la autorización de 7D.3c-I por separado.
