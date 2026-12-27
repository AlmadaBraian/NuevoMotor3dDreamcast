# Trazabilidad de 7D.3c · V

[Texto aprobado](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md) · [Pruebas y clave de evidencias](PRUEBAS_7D3C.md) · [Informe](INFORME_ETAPA7D3C.md)

V significa verificado en los casos indicados, P implementado o comprobado parcialmente con aspectos pendientes, B bloqueado en el dominio indicado y D diferido. En C03 se reutilizan decisiones y evidencia histórica. En C06 se evalúa la actividad de verificación. Los estados no implican aceptación.

| Inciso | Requisito | Estado | Comprobación o límite |
|---|---|---|---|
| C01.01 | Evaluación extremo a extremo | P | anchored, tilted y decimal siguen la cadena completa con bloqueos |
| C01.02 | Autoridad de los valores | V | Fraction sobre binary64, sin inventar decimales |
| C01.03 | Marcos de cálculo | V | anchored y regional conservan índices relativos |
| C01.04 | Centro matemático | V | 120 centros compuestos y largeCenter |
| C01.05 | Índices verificables | V | 2000 pisos por modo, H01 y range |
| C01.06 | Identidad angular | V | 12 residuos angulares, H03 y vecinos |
| C01.07 | Transformaciones antes de la pérdida | P | Ocho escenarios exactos, three_level_scaled_rotated incierto |
| C01.08 | Métodos complementarios | V | Fracciones independientes frente a racionales y prueba de certificado |
| C01.09 | Tolerancias por finalidad | P | Vecinos de 0,75 y límites oblicuos. No se certifican todas las plataformas |
| C01.10 | Incertidumbre localizada | V | bands conserva cobertura y altura |
| C01.11 | Causas diferenciadas | V | Diagnósticos de partial, tilted, budget y cancel |
| C01.12 | Verificación obligatoria | P | CB02 reproducido, persiste la limitación angular en generación |
| C02.01 | Fuente autoritativa | V | Scene.space.supports y grid_precision |
| C02.02 | Marcos de origen | V | anchored, regional y stack |
| C02.03 | Transformaciones aplicables | P | Escala 2/2/3, padre e hijo. Marcos importados según II |
| C02.04 | Dominio de geometría | V | Banco original y rampa de stack |
| C02.05 | Plano evaluado | P | Altura analítica en anchored, tilted incierto |
| C02.06 | Validación | P | partial y corridor rechazados. Continúa L04 |
| C02.07 | Proyección horizontal | V | Rampa y área proyectada frente al oráculo |
| C02.08 | Huecos | B | hole0–2 válidos, orig_10 y decimal bloqueados |
| C02.09 | Exclusiones diferidas | V | excluded conserva la referencia sin descuento |
| C02.10 | Independencia de superficies | V | stack mantiene dos claves de superficie |
| C02.11 | Representación preparada | V | prepare con revisiones y propietario, grid_generation |
| C02.12 | Alcance de fallos | V | partial conserva la capa inferior |
| C02.13 | Verificación de preparación | P | grid_precision y serie integral, pérdida en cuatro entradas |
| C03.01 | Criterios de selección | V | III y III.1, comparación aceptada por operación |
| C03.02 | Candidato principal provisional | V | III.1 y adaptación de IV |
| C03.03 | Alternativas conservadas | V | Matriz de III conservada, sin recalificación |
| C03.04 | Independencia de contratos | V | Compilación OFF, imports y enlace directo |
| C03.05 | Responsabilidades | V | Contratos neutrales y generación con contexto comprobado |
| C03.06 | Conversiones explícitas | P | largeCenter y conversión exacta de IV, L01 y L03 |
| C03.07 | Normalizaciones admisibles | V | replay y casos equivalentes de III.1 |
| C03.08 | Rutas robustas | P | Certificación de IV y rechazos AC03 |
| C03.09 | Reproducibilidad | V | Configuración Release y huellas de IV |
| C03.10 | Licencias y distribución | P | BSL 1.0, distribución final pendiente |
| C03.11 | Dreamcast independiente | D | Ninguna dependencia ni prueba de runtime |
| C03.12 | Calificación y autorización | V | Aprobación condicionada de IV posterior a III.1 |
| C04.01 | Unidad de generación | V | Claves de stack e identidad validada por la sonda |
| C04.02 | Enumeración conservadora | P | Halo independiente en las capas completas, range bloqueado |
| C04.03 | Candidatos y estados | V | inspect, budget y partial |
| C04.04 | Casilla nominal | B | Cardinales verificadas, ángulos oblicuos no soportados |
| C04.05 | Apoyo | V | Oráculo Q con huecos y sin exclusiones |
| C04.06 | Medidas | V | Área absoluta y fracción comparadas por separado |
| C04.07 | Cobertura completa | V | hole0_edge y hole0_vertex con fracción uno |
| C04.08 | Política de centro | V | threshold1 y hole1 |
| C04.09 | Política mínima | V | threshold2 y vecinos inmediatos |
| C04.10 | Contactos sin área | V | zeroMinimum y contactos del banco |
| C04.11 | Evidencia local | V | bands y partial |
| C04.12 | Restricciones no evaluadas | V | excluded, restricción sin evaluar |
| C04.13 | Alcance de referencia | V | Recuento y orden de todas las claves aceptadas de capas completas |
| C04.14 | Recursos y cancelación | V | budget, range, cancel y mediciones |
| C04.15 | Verificación | P | Persisten bloqueos de preparación y giro |
| C05.01 | Centro obligatorio | V | largeCenter, CB02 y centro nominal en replay |
| C05.02 | Clasificación central | V | Clases del banco y de hole |
| C05.03 | Semántica de fronteras | V | Bordes y vértices contra oráculo y grid_generation |
| C05.04 | Independencia de cobertura y centro | V | hole2_inside y hole2_boundary |
| C05.05 | Altura del plano | P | Alturas de rampas, tilted incierto |
| C05.06 | Altura y posición apoyada | V | Coordenadas apoyadas ausentes en huecos |
| C05.07 | Identidad independiente de altura | V | Claves de stack y contratos de identidad |
| C05.08 | Continuidad de área | P | A09 planar, corridor rechazado en origen |
| C05.09 | Costuras artificiales | V | A20 y fragmentaciones de replay |
| C05.10 | Áreas por componente | V | Listas ordenadas de áreas frente al oráculo |
| C05.11 | Componente central | V | Área central en replay, ambigüedad en grid_generation |
| C05.12 | Una casilla por clave | V | Sin claves duplicadas en capas comparadas |
| C05.13 | Geometría recuperable | V | Inspección repetible por clave y geometría de IV |
| C05.14 | Sin compatibilidad funcional | D | Sin semántica de movimiento en esta etapa |
| C05.15 | Verificación | P | Banco nominal y rampa, no toda entrada es preparable |
| C06.01 | Trazabilidad normativa | V | Esta matriz y antecedentes versionados |
| C06.02 | Oráculos independientes | V | Fraction, descomposición del oráculo de ampliación y casos analíticos |
| C06.03 | Resolución obligatoria de las limitaciones de 7D.3b | B | 120 centros y dos ángulos resueltos en II, generación oblicua bloqueada |
| C06.04 | Preservación de las correcciones anteriores | V | grid_review H01–H07 y grid_precision |
| C06.05 | Precisión de las transformaciones espaciales | P | Jerarquía y escala, un escenario incierto |
| C06.06 | Cobertura y políticas de aceptación | P | Tres políticas y contactos, dominio cardinal |
| C06.07 | Centro y altura | P | Plano frente a posición, entradas decimales limitadas |
| C06.08 | Componentes conexos y continuidad | P | A09, A12 y A20 con limitación de autoría |
| C06.09 | Independencia de las representaciones | P | Variantes de replay y rebase, sin equivalencia universal |
| C06.10 | Reutilización del banco experimental | V | Bancos de 151 y 100, exclusiones identificadas aparte |
| C06.11 | Criterios de calificación | V | CSV por recorrido y clasificación en pruebas |
| C06.12 | Autorización independiente del backend | V | Autorización histórica de IV, sin ampliar dominio |
| C06.13 | Resultados parciales e incertidumbre | V | bands, partial y control de certificado |
| C06.14 | Integridad del alcance generado | P | Halo, orden, recuentos y cancelación en dominio finito |
| C06.15 | Mediciones de rendimiento | P | CSV, tiempos agrupados y memoria estimada |
| C06.16 | Regresiones y reproducibilidad | V | CTest 8/8 OFF y 23/23 ON. P-174 abierto |
| C06.17 | Evidencias obligatorias y cierre controlado | V | Entrega local inventariada, sin cierre |

## Decisiones transversales

| Fuente | Evidencia y frontera |
|---|---|
| A-143 y H01–H04 | Configuración y políticas en grid_foundations y grid_generation. Fronteras 7D-04 y cobertura 7D-03 en hole. H03 en A09/A12/A20. H04 en excluded, sin resolver restricciones. |
| A-144 G01–G05 | Reutilización del banco de ampliación y diagnósticos por propiedad. El dominio de autorización de IV sigue acotado. |
| A-145 B01–B10 y R01–R06 | grid_foundations, grid_contracts y grid_review. Altura independiente, evidencia parcial, vigencia y límites del incremento. |
| A-146 AC01 y AC02 | precision.csv, H01–H07 y generación desde Scene. No se infiere autoridad de una malla gráfica. |
| AC03 | Calificación previa en III/III.1, incorporación autorizada en IV. Certificado de ausencia, desplazamiento de igual área, duplicación y costura. Se mantienen los bloqueos. |
| AC04 y AC05 | hole0_edge con fracción 1 y pertenencia incompleta. pinch con dos propietarios y sin área central única. |
| AC06 y AC07 | Retención estimada y máximo de proceso en CSV. Revisión manual de filas y regresiones Windows. La revisión visual de 7D.4/7D.5 se difiere. |

Las puertas de I a IV se recuperan del [registro del autor](docs/AUTHORISATIONS.md). V aporta evidencia para decidir sobre A-146. No se acredita cierre.
