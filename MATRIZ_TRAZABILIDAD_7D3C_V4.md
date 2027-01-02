# A-146 · Matriz consolidada de V.4

[Norma ratificada](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md) · [Informe](INFORME_ETAPA7D3C_V4.md) · [Pruebas](PRUEBAS_7D3C_V4.md) · [Matriz anterior](MATRIZ_TRAZABILIDAD_7D3C_V3.md)

S identifica un requisito satisfecho dentro del dominio comprobado. I indica gestión justificada de incertidumbre, sin computar el resultado indeterminado como acierto. B identifica un bloqueo obligatorio demostrado. D corresponde a funcionalidad diferida, con su frontera de alcance vigente. El estado es una evaluación técnica local.

Las columnas de V.3 se conservan para seguimiento. En la evidencia de origen R remite a regression y after, F al contraste geométrico, T a CTest, M a mediciones e III a la calificación anterior. Los bancos se repiten en [final](resultados7D3C_V4/final/) y [measure](resultados7D3C_V4/measure/). Los antecedentes de V.2 y V.3 conservan su fecha y alcance. La columna V.4 cita evidencia nueva o la verificación que sigue vigente.

| Inciso | Requisito | V.3 | V.4 | Evidencia y límites de V.4 | Banco de origen |
|---|---|---|---|---|---|
| C01.01 | Evaluación extremo a extremo | P | I | V4-01. El control joined separa la pérdida al serializar del cálculo exacto a partir de la entidad. No se recuperan bits anteriores a la entrada. | CG02 R F |
| C01.02 | Autoridad de los valores | V | S | Fraction sobre binary64, sin inventar decimales | CG02 R F |
| C01.03 | Marcos de cálculo | V | S | anchored y regional conservan índices relativos | CG02 R F |
| C01.04 | Centro matemático | V | S | 120 centros compuestos y largeCenter | CG02 R F |
| C01.05 | Índices verificables | V | S | 2000 pisos por modo, H01 y range | CG02 R F |
| C01.06 | Identidad angular | V | S | 12 residuos angulares, H03 y vecinos | CG02 R F |
| C01.07 | Transformaciones antes de la pérdida | P | S | V4-01. Cadena relativa, padre 10⁸ y desplazamiento 1/4. Se usan transformaciones originales, sin invertir una matriz redondeada. | CG02 R F |
| C01.08 | Métodos complementarios | V | S | Fracciones independientes frente a racionales y prueba de certificado | CG02 R F |
| C01.09 | Tolerancias por finalidad | P | S | V4-01/02. Umbrales 1/16, 1/2 y 3/4 con vecinos binarios. El filtro de producto de Spatial condiciona una prueba aritmética, nunca el ancho geométrico. | CG02 R F |
| C01.10 | Incertidumbre localizada | V | S | bands conserva cobertura y altura | CG02 R F |
| C01.11 | Causas diferenciadas | V | S | Diagnósticos de partial, tilted, budget y cancel | CG02 R F |
| C01.12 | Verificación obligatoria | P | S | V4-05. CB02, 120 centros, H01–H07, rotaciones negativas, jerarquía, límites y una ULP. | CG02 R F |
| C02.01 | Fuente autoritativa | V | S | Scene.space.supports y grid_precision | CG03 R F T |
| C02.02 | Marcos de origen | V | S | anchored, regional y stack | CG03 R F T |
| C02.03 | Transformaciones aplicables | P | S | V4-01. La cadena explícita conserva el marco. Escalas 2,1,3 y 2,2,3, dos giros acumulados y pruebas históricas de instancia y nodos. | CG03 R F T |
| C02.04 | Dominio de geometría | V | S | Banco original y rampa de stack | CG03 R F T |
| C02.05 | Plano evaluado | P | I | V4-01. Plano original y cofactores acotados. Un divisor sin signo certificado impide evaluar el plano. | CG03 R F T |
| C02.06 | Validación | P | S | V4-02. AuthoringV4, spatial y grid_general. Se mantienen cruce, contacto real, huecos inválidos, aristas y escalas degeneradas. | CG03 R F T |
| C02.07 | Proyección horizontal | V | S | Rampa y área proyectada frente al oráculo | CG03 R F T |
| C02.08 | Huecos | P | S | V4-02. hole, double_hole, hole boundary y hueco tangente. El validador de corredores solo actúa en el exterior. | CG03 R F T |
| C02.09 | Exclusiones diferidas | V | S | excluded conserva la referencia sin descuento | CG03 R F T |
| C02.10 | Independencia de superficies | V | S | stack mantiene dos claves de superficie | CG03 R F T |
| C02.11 | Representación preparada | V | S | prepare con revisiones y propietario, grid_generation | CG03 R F T |
| C02.12 | Alcance de fallos | V | S | partial conserva la capa inferior | CG03 R F T |
| C02.13 | Verificación de preparación | P | S | V4-05. GridPrecisionTest y GridGeneralTest más las sondas de jerarquía y autoría. | CG03 R F T |
| C03.01 | Criterios de selección | V | S | III y III.1, comparación aceptada por operación | CG02 III R |
| C03.02 | Candidato principal provisional | V | S | III.1 y adaptación de IV | CG02 III R |
| C03.03 | Alternativas conservadas | V | S | Matriz de III conservada, sin recalificación | CG02 III R |
| C03.04 | Independencia de contratos | V | S | Compilación OFF, imports y enlace directo | CG02 III R |
| C03.05 | Responsabilidades | V | S | Contratos neutrales y generación con contexto comprobado | CG02 III R |
| C03.06 | Conversiones explícitas | P | I | V4-03. La pérdida en la proyección mundial no se toma por dato exacto. Se prueba el marco relativo o se retiene el diagnóstico. | CG02 III R |
| C03.07 | Normalizaciones admisibles | V | S | replay y casos equivalentes de III.1 | CG02 III R |
| C03.08 | Rutas robustas | P | S | V4-01/03. Factorización exacta y determinante con testigo certificado. La partición vertical controla la salida de Boost. | CG02 III R |
| C03.09 | Reproducibilidad | V | S | Configuración Release y huellas de IV | CG02 III R |
| C03.10 | Licencias y distribución | P | S | V4-03. Revisión de avisos BSL, objeto generado y runtimes de Windows en el informe. Queda fuera la distribución efectiva de un paquete. | CG02 III R |
| C03.11 | Dreamcast independiente | D | D | Ninguna dependencia ni prueba de runtime | CG02 III R |
| C03.12 | Calificación y autorización | V | S | Se conserva la habilitación condicionada de IV. Ver calificación por operación de V4-03. | CG02 III R |
| C04.01 | Unidad de generación | V | S | Claves de stack e identidad validada por la sonda | CG01–02 F R |
| C04.02 | Enumeración conservadora | P | I | V4-01. Halo racional en las dos representaciones y 51 comparaciones con halo. Límites no acreditados abortan la capa. | CG01–02 F R |
| C04.03 | Candidatos y estados | V | S | inspect, budget y partial | CG01–02 F R |
| C04.04 | Casilla nominal | P | S | V4-01. Se conservan s² y la clave. El marco relativo usa cuartos de vuelta exactos, las demás rotaciones usan cajas. | CG01–02 F R |
| C04.05 | Apoyo | V | S | Oráculo Q con huecos y sin exclusiones | CG01–02 F R |
| C04.06 | Medidas | P | I | V4-01. Fracción separada del área. Determinante corregido para recinto contenido y cotas de desplazamiento para recortes generales. | CG01–02 F R |
| C04.07 | Cobertura completa | V | S | hole0_edge y hole0_vertex con fracción uno | CG01–02 F R |
| C04.08 | Política de centro | V | S | threshold1 y hole1 | CG01–02 F R |
| C04.09 | Política mínima | P | I | V4-01. Igualdades y vecinos con mínimo inclusivo. Si dos decisiones caben en el intervalo, queda indeterminada. | CG01–02 F R |
| C04.10 | Contactos sin área | V | S | zeroMinimum y contactos del banco | CG01–02 F R |
| C04.11 | Evidencia local | V | S | bands y partial | CG01–02 F R |
| C04.12 | Restricciones no evaluadas | V | S | excluded, restricción sin evaluar | CG01–02 F R |
| C04.13 | Alcance de referencia | V | S | Recuento y orden de todas las claves aceptadas de capas completas | CG01–02 F R |
| C04.14 | Recursos y cancelación | V | S | budget, range, cancel y mediciones | CG04 M T |
| C04.15 | Verificación | P | S | V4-05. Bancos relativos, contactos, casos de V.2 y replay. Cancelación y recursos medidos. | CG01–02 F R |
| C05.01 | Centro obligatorio | V | S | largeCenter, CB02 y centro nominal en replay | CG01–02 F R |
| C05.02 | Clasificación central | V | S | Clases del banco y de hole | CG01–02 F R |
| C05.03 | Semántica de fronteras | V | S | Bordes y vértices contra oráculo y grid_generation | CG01–02 F R |
| C05.04 | Independencia de cobertura y centro | V | S | hole2_inside y hole2_boundary | CG01–02 F R |
| C05.05 | Altura del plano | P | I | V4-01. Altura constante exacta en jerarquía horizontal. Rampas y divisor evaluados por intervalos. | CG01–02 F R |
| C05.06 | Altura y posición apoyada | V | S | Coordenadas apoyadas ausentes en huecos | CG01–02 F R |
| C05.07 | Identidad independiente de altura | V | S | Claves de stack y contratos de identidad | CG01–02 F R |
| C05.08 | Continuidad de área | P | S | V4-02. two y joined contrastan dos regiones de área 3/8 con una unión por corredor de una ULP. A09 y seam conservados. | CG01–02 F R |
| C05.09 | Costuras artificiales | V | S | A20 y fragmentaciones de replay | CG01–02 F R |
| C05.10 | Áreas por componente | P | I | V4-01. Partes racionales comparadas como multiconjunto, suma en Certificate. Presupuesto de bandas agotado conserva la medida. | CG01–02 F R |
| C05.11 | Componente central | P | S | V4-01. pinch prueba dos propietarios sin área única. ReconstructV4 verifica la unión puntual de dos cuartos en un marco a −27°. | CG01–02 F R |
| C05.12 | Una casilla por clave | V | S | Sin claves duplicadas en capas comparadas | CG01–02 F R |
| C05.13 | Geometría recuperable | P | I | V4-01. ReconstructV4 reconstruye tres recortes y contrasta vértices, áreas y componentes con la inspección. Para el modo acotado se conserva el alcance del certificado. | CG01–02 F R |
| C05.14 | Sin compatibilidad funcional | D | D | Sin semántica de movimiento en esta etapa | CG01–02 F R |
| C05.15 | Verificación | P | S | V4-05. GridGenerationTest, GridGeneralTest, bancos de contactos, continuidad, huecos, stack y agotamiento de bandas. | CG01–02 F R |
| C06.01 | Trazabilidad normativa | V | S | Esta matriz y antecedentes versionados | CG05 R F T |
| C06.02 | Oráculos independientes | V | S | Fraction, descomposición del oráculo de ampliación y casos analíticos | CG05 R F T |
| C06.03 | Resolución obligatoria de las limitaciones de 7D.3b | V | S | 120 centros CB02, ángulos negativos y generación de sq en las tres políticas | CG05 R F T |
| C06.04 | Preservación de las correcciones anteriores | V | S | grid_review H01–H07 y grid_precision | CG05 R F T |
| C06.05 | Precisión de las transformaciones espaciales | P | S | V4-05. aligned frente a escala directa y traslación 100000000,25. hierarchy y tilted cubren otros orígenes. | CG05 R F T |
| C06.06 | Cobertura y políticas de aceptación | P | S | V4-05. Cobertura completa, centro y mínimo, umbrales vecinos y contacto excluido aun con fracción uno. | CG05 R F T |
| C06.07 | Centro y altura | P | S | V4-05. Clases contrastadas con oráculo, rampas, planos superpuestos, huecos y alturas independientes. | CG05 R F T |
| C06.08 | Componentes conexos y continuidad | P | S | V4-05. Pruebas de continuidad y autoría más A09, A12, A20, pinch y seam. | CG05 R F T |
| C06.09 | Independencia de las representaciones | P | S | V4-05. reverse, cycle, escala directa y jerarquía. Se distingue pérdida previa en joined. Triangulación en replay. | CG05 R F T |
| C06.10 | Reutilización del banco experimental | V | S | Bancos de 151 y 100, exclusiones identificadas aparte | CG05 R F T |
| C06.11 | Criterios de calificación | V | S | CSV por recorrido y clasificación en pruebas | CG05 R F T |
| C06.12 | Autorización independiente del backend | V | S | Autorización histórica de IV, sin ampliar dominio | CG05 R F T |
| C06.13 | Resultados parciales e incertidumbre | V | S | V4-05. Bandas a cero conservan cobertura y decisión. Cancelación, agotamiento y errores de certificado se ensayan aparte. | CG05 R F T |
| C06.14 | Integridad del alcance generado | P | I | V4-05. Halo, conteos, rango, límites de índice y cancelación sin certificar capas incompletas. | CG05 R F T |
| C06.15 | Mediciones de rendimiento | P | S | V4-04. Mediciones OFF, cuatro tamaños, tres series, memoria antes, con resultado, tras liberarlo y máximo del proceso. | CG04 M T |
| C06.16 | Regresiones y reproducibilidad | V | S | Véanse los dos registros finales de CTest y las incidencias del informe. P-174 y sketch abiertos | CG05 R F T |
| C06.17 | Evidencias obligatorias y cierre controlado | P | S | V4-05. Entregables V4, trazabilidad, inventario y parche. No se ha autorizado publicar ni cerrar. | CG05 R F T |
