# Enlace Nocturno — Auditoría normativa de 7D.3c y propuesta A-146

**Fecha:** 26/12/2026. **Estado:** diseño ratificado; auditoría documental para aprobación. No constituye incorporación oficial, autorización de ejecución, selección de backend ni cierre.

## 1. Fuente y alcance

El autor ratificó expresamente las 67 redacciones reconstruidas C01.01–C05.15 del archivo `DECISIONES_7D3C_PROPUESTA_RATIFICACION.md` (33.727 bytes, SHA-256 `ac56d89486c7f2b4d62b5b75f6a3a19f6d483a867696b95b4ccbf023cbf732da`). C06.01–C06.17 conserva su aprobación previa. Este conjunto de 84 incisos es la nueva referencia normativa de diseño para 7D.3c tras la ratificación; no acredita una recuperación literal de las 67 redacciones históricas. Se conserva el archivo original de propuesta sin modificar sus bytes: esta auditoría documenta su ratificación.

Se reconstruyó, en directorio temporal independiente y sin alterar el repositorio, la documentación de cierre 7D.3b aplicando los tres parches sucesivos a las seis copias verificadas de cierre 7D.3a. Las seis huellas obtenidas coinciden con el informe de cierre.

| Documento | SHA-256 reconstruido |
|---|---|
| README.md | 37abeb3123802f92015ef174aa2ec74c299ff7ff3602d27e178461162f1c86f4 |
| docs/ARCHITECTURE.md | 3a2bb55ad8e3d9082fa64eb23b689a34f0edcfa520c608e05506bf118cf03ce8 |
| docs/PROJECT_FORMAT.md | dad9c4cd4b2603f00e6aba816ce5945ec73c16a984d1ac1ee979a73f092c0c8e |
| docs/ROADMAP.md | 3ef0095d787dc200de764b5f982b084a3ea264ab34188cb5b47c6eda93d57362 |
| docs/SCENE_MODEL.md | 639d600250f6a98ab751554edbe2d1144c2a3175de49cd321b7ece4ffc9cb6d7 |
| docs/TECHNICAL_DECISIONS.md | 29cb4f42ad270975d168e74fdbfb7db2293d3b5310ec2254bf5e48d3769d0019 |

Comparación contra cierre 7D.3a: las 217 reglas numeradas de A-143 conservan exactamente texto y orden; G01–G05 conservan exactamente texto y orden. Los párrafos introductorios de A-143 y A-144 sí se actualizaron en 7D.3b únicamente para reflejar su estado posterior; por ello no se declara identidad byte a byte de las secciones completas. A-145 contiene los diez bloques (108 decisiones por síntesis, no por transcripción literal) y R01–R06, CB01–CB04. No se extiende el alcance de sus pruebas históricas.

Fuentes normativas: TECHNICAL_DECISIONS.md (A-143, A-144, A-145, pendientes), PROJECT_FORMAT.md (7C-06, persistencia táctica), SCENE_MODEL.md (geometría y marcos), ARCHITECTURE.md (contratos de cálculo y núcleo neutral), ROADMAP.md (subdivisión), README.md y los informes/matrices de cierre 7D.3b. La comparación por inciso comprueba compatibilidad de diseño; no es prueba de implementación ni calificación del backend.

## 2. Matriz individual AN04 (84 decisiones)

C = compatible con los contratos consultados; P = compatible con precisión o condición explícita identificada en la sección 3. Las referencias B se limitan a bloques, pues los incisos originales de A-145 no están disponibles.

| Inciso | Referencias normativas | Contraste | Estado |
|---|---|---|---|
| C01.01 | 7D-07.05–10; G03; P-162 | Evalúa pérdidas heredadas y de cálculo de extremo a extremo. | C |
| C01.02 | 7D-07.09; G03; CB02 | Separa valor recibido de representación y no supone información perdida. | C |
| C01.03 | 7D-07.08; 7D-08.01–04; G03 | Rebase numérico sin alterar contexto autoritativo. | C |
| C01.04 | 7D-02.03, 7D-03.04; B02; CB02 | Mantiene centro único y permite representación alternativa fiable. | P |
| C01.05 | 7D-02.02, .05; B02; CB02 | Piso matemático y rango; no ajuste a límites. | C |
| C01.06 | 7D-02.02; 7D-08.03–04; B03; CB02 | Identidad angular exacta; no tolerancia ni huella como autoridad. | P |
| C01.07 | 7D-07.05, .08; G03; P-162 | Evita pérdida de matrices sin autorizar reescritura general. | C |
| C01.08 | 7D-07.02–05, .14–15; G03–04 | Métodos especializados/robustos con evidencia. | C |
| C01.09 | 7D-07.06–09; G03; H03-09 | Tolerancias distintas, no cambio de topología. | C |
| C01.10 | 7D-03.03; 7D-04.02; G02; R02 | Umbral inclusivo y bloqueo dependiente de incertidumbre. | C |
| C01.11 | G02; B06; CB02 | Diferencia causa, pérdida, invalidez e incertidumbre. | C |
| C01.12 | 7D-07.15; G03; CB01–02; P-162/164 | Reproduce limitaciones y conserva protecciones. | C |
| C02.01 | 7D-09.11; B04; A-141 | Autoridad confirmada; geometría originada en cara/caja es admisible si ya confirmada. | P |
| C02.02 | 7D-07.08, .11; A-141; B04 | Diferencia marco local/mundial; evita doble transformación. | C |
| C02.03 | A-140/141; G03; B04 | Jerarquía y asociaciones pertinentes, no vínculo inferido. | C |
| C02.04 | 7C-01; 7D-07.01; B04 | Dominio plano vigente, sin ampliar formas. | C |
| C02.05 | 7D-07.09, .11; 7D-08.08; A-141 | Plano mundial no alterado por nivel o vista. | C |
| C02.06 | 7C-06; 7D-02.05; G02–03 | Validez, restricciones de escala e incertidumbre diferenciadas. | C |
| C02.07 | 7D-03.02–03; H03-09, .16 | Área horizontal y ausencia de umbral funcional de pendiente. | C |
| C02.08 | 7D-04.01; H04-17–18; B04 | Huecos con semántica vigente; no autoriza solapamientos nuevos. | C |
| C02.09 | 7D-06.01; H04-04–06, .13; R06 | Conserva asociaciones; no calcula unión ni resta apoyo. | C |
| C02.10 | 7D-04.03; 7D-08.08; H03-15 | Superficies y niveles separados. | C |
| C02.11 | 7D-09.15–16; B04; R06 | Instantánea neutral derivada, sin nueva persistencia. | C |
| C02.12 | G02; B06; R05 | Fallo localizado sin desaparición o falsa completitud. | C |
| C02.13 | 7D-07.12, .15; 7D-12.08; G03 | Pruebas de preparación y cambios exclusivamente visuales. | C |
| C03.01 | 7D-07.14–15; G04; P-173 | Corrección, licencias y fiabilidad antes de velocidad. | C |
| C03.02 | G04; P-173; CB04 | Candidato provisional Boost, no contradice ausencia de selección definitiva. | P |
| C03.03 | G04; 7D-07.14; CB04 | Conserva alternativas y exige aprobación de incorporación adicional. | C |
| C03.04 | 7D-07.13; G04; B07 | Adaptación neutral; no tipos de backend en contratos públicos. | C |
| C03.05 | 7D-02/03/07; B07; G02–04 | Núcleo y backend con responsabilidades diferenciadas, verificación por operación. | C |
| C03.06 | 7D-02.05; 7D-07.05–09; G03 | Conversiones controladas sin pérdida oculta. | C |
| C03.07 | 7D-07.09, .12; H03-11; H04-08 | Solo normalizaciones equivalentes; no reparación ni fusión de autoridad. | C |
| C03.08 | 7D-07.02–04, .15; G02, G04 | Alternativa robusta demostrable, no votación entre librerías. | C |
| C03.09 | 7D-07.12, .14; 7D-12.19; P-173 | Fijación/reproducción de dependencias; no selección implícita. | C |
| C03.10 | 7D-07.14; P-173 | Debida revisión de licencia y distribución antes de autorización. | C |
| C03.11 | 7D-08.15; 7D-09.17; 7D-12.16, .20 | Windows independiente del futuro destino. | C |
| C03.12 | G02–05; CB02, CB04; H03/H04; P-173 | Puerta de calificación y aprobación separada; casos H04 solo según alcance. | P |
| C04.01 | 7D-04.03; 7D-05.03; H03-15 | Una superficie independiente por evaluación. | C |
| C04.02 | 7D-02.05; 7D-03.02; 7D-12.13 | Límites conservadores sin omitir positivos. | C |
| C04.03 | 7D-03.05; 7D-08.05; B05–06; R05 | Ausencia no prueba inexistencia. | C |
| C04.04 | 7D-02.01–03; 7D-03.02 | Cuadrado cerrado para geometría, regla de piso para índice. | C |
| C04.05 | 7D-03.02; 7D-04.01; H03-01; H04-13 | Apoyo P con huecos; exclusiones independientes. | C |
| C04.06 | 7D-03.02, .05; 7D-07.06–07; R02 | Área y razón separadas, sin ajuste arbitrario. | C |
| C04.07 | 7D-03.01–02; 7D-04.01; G01; C06.06 | Totalidad de Q exige pertenencia de fronteras; 100 % por área no basta. | P |
| C04.08 | 7D-03.01, .03–04; 7D-04.01; R01 | Área positiva y centro apoyado, sin desplazamiento. | C |
| C04.09 | 7D-03.01, .03 | Umbral inclusivo y área positiva, incluso 0 %. | C |
| C04.10 | 7D-03.03; G02 | Contacto de área nula no genera; incertidumbre distinta. | C |
| C04.11 | 7D-03.04; G02; R01–02 | Un incumplimiento necesario demostrado permite descarte; otras propiedades independientes. | C |
| C04.12 | 7D-06.01; H04-13; R06 | No computar restricciones en c ni implicar ausencia. | C |
| C04.13 | 7D-03.05; 7D-09.01–08; R04 | Referencia completa, orden reproducible; consultas e incremento posterior. | C |
| C04.14 | 7D-02.05; 7D-12.13–15; R05 | Recursos, cancelación y límite de alcance explícitos. | C |
| C04.15 | 7D-07.15; 7D-12.08; H03-18 | Casos analíticos y límites de cobertura. | C |
| C05.01 | 7D-02.03; 7D-03.04; R01 | Centro único, sin puntos sustitutos. | C |
| C05.02 | 7D-04.01–02; G02; B06 | Clasificación geométrica y estados no conocidos separados. | C |
| C05.03 | 7D-04.01; G01 | Frontera exterior incluida; hueco excluido. | C |
| C05.04 | 7D-03.04; 7D-05.04; R02 | Cobertura aceptada no demuestra apoyo central. | C |
| C05.05 | 7D-07.11; 7C-06 | Altura por plano mundial, divisor y representabilidad comprobados. | C |
| C05.06 | 7D-03.04; R01 | Altura matemática no acredita apoyo ni posición apoyada. | C |
| C05.07 | 7D-08.01, .05, .07–10; R03 | Altura fuera de clave; no reasignación por proximidad. | C |
| C05.08 | 7D-05.02; H03-02–11 | Continuidad 2D, no mínimo funcional, incertidumbre conservada. | C |
| C05.09 | H03-06, .11; G05 | Costuras artificiales no crean componentes; reconstrucción verificable. | C |
| C05.10 | 7D-05.01; H03-12; 7D-07.06–07; G03 | Suma sin duplicación y comparación justificada. | C |
| C05.11 | 7D-05.01; H03-13; G02; B05 | Área central solo si inequívoca; ambigüedad geométrica diferenciada. | P |
| C05.12 | 7D-05.03; 7D-08.02; H03-15 | Una clave, sin UUID obligatorio de fragmento ni centros extra. | C |
| C05.13 | 7D-09.05, .15–16; 7D-03.05; B04 | Reconstrucción a partir de la misma instantánea y no caché autoritativa. | C |
| C05.14 | 7D-04.02; 7D-06.05; H03-16; 7D-12.20 | Geometría no equivale a tránsito ni combate. | C |
| C05.15 | 7D-07.15; H03-18; 7D-12.08 | Pruebas de borde, altura, continuidad y evidencia parcial. | C |
| C06.01 | 7D-12.05, .19; G01 | Trazabilidad de diseño/implementación diferenciada. | C |
| C06.02 | 7D-07.03–04, .15; G04–05 | Oráculo independiente, no comparación circular. | C |
| C06.03 | CB02; P-162/164 | Seis orígenes, ángulos negativos y representabilidad alternativa. | C |
| C06.04 | CB01–02; B10; 7D-12.09 | Conserva siete sondas; cambios de expectativas sujetos a aprobación. | C |
| C06.05 | G03; P-162; 7C-06 | Prueba jerárquica de pérdida de 0,25 m y otros marcos. | C |
| C06.06 | 7D-03.01–04; 7D-04.01; C04.07 | Tres políticas y fronteras, umbral inclusivo. | C |
| C06.07 | 7D-03.04; 7D-04.01; 7D-07.11; R01 | Casos centrales y altura separados. | C |
| C06.08 | H03-03–10, .18; G05 | Contactos, costuras y corredores sin mínimo funcional. | C |
| C06.09 | 7D-07.12, .15; G03 | Equivalencia semántica bajo representaciones equivalentes. | C |
| C06.10 | G05; H03-18; R06 | Reutiliza evidencia pertinente, no repite todos los estudios ni cuenta d. | C |
| C06.11 | G02–04; 7D-07.10, .15 | Distingue correcto, incorrecto y demás estados. | C |
| C06.12 | 7D-07.14; G04; P-173; CB04 | Autorización separada tras calificación. | C |
| C06.13 | G02; B06–07; R02, R05 | Evidencia parcial e impedimento de uso dependiente. | C |
| C06.14 | 7D-09.07–13; 7D-12.13–14; R04–06 | Cobertura del alcance, no falsa publicación. | C |
| C06.15 | 7D-12.10–12, .15–16; P-171 | Medir operaciones presentes; separar picos y memoria permanente. | P |
| C06.16 | 7D-07.13; 7D-12.09; CB01, CB04; P-174 | 3 suites neutrales, nuevas, 17 existentes, timeout de 45 s. | C |
| C06.17 | 7D-12.03, .18–19; CB04 | Entregables, revisión manual pertinente y autorización expresa. | P |

## 3. Precisiones y condiciones de aplicación (AN05–AN07)

Las siguientes precisiones son propuestas de interpretación para aprobación, no cambios unilaterales en los incisos ratificados. Las nueve filas P se agrupan en siete controles.

- **AC01 — Representabilidad frente a precisión (C01.04, C01.06).** B02/B03 y la revisión correctiva de A-145 fijan controles conservadores, no la representación definitiva (CB02). La nueva evaluación puede devolver una posición compuesta o regional fiable, sin que una coordenada mundial aproximada se interprete como exacta. Para ángulos, preservar equivalencia matemática módulo 360° y diferencias autoritativas. Demostrar compatibilidad con igualdad, orden y claves existentes; si una representación exige migrar identidades, cambiar versión semántica o formato persistente, detenerse y presentar una decisión separada. Las siete sondas deben conservar su objetivo semántico; cualquier cambio de expectativa requiere autorización expresa (C06.04). No concluir que una limitación resuelta justifica cerrar P-162 o P-164 en su conjunto.
- **AC02 — Autoridad geométrica (C02.01).** Las superficies confirmadas que proceden de una cara o caja siguen siendo fuente válida de apoyo según su definición autoritativa. La exclusión de mallas visuales no elimina esa autoría ni permite reinterpretar el recurso visual como apoyo automáticamente.
- **AC03 — Candidato y puerta de autorización (C03.02, C03.12).** Boost.Geometry 1.93.0 es el candidato provisional de Windows, no dependencia autorizada para producción. II y III deben demostrar precisión suficiente y calificación por operación, registrar casos incorrectos y causas de indeterminación, condiciones de licencia/distribución, versión y huella. Verificar H03 y los aspectos aplicables de H04 (exclusiones no reducen apoyo), sin adelantar unión ni restricciones de d. La evidencia A09 impide aceptar automáticamente una pérdida de corredor. Si una operación necesaria permanece incorrecta o no soportada sin alternativa verificada, no habilitarla. Un resultado indeterminado justificado no se contabiliza como correcto. El autor decide la incorporación y alcance antes de IV.
- **AC04 — Cobertura completa (C04.07).** La precisión explícita de C04.07 y C06.06 no contradice la cobertura por área de 7D-03.02: la política completa tiene una condición de pertenencia de fronteras adicional conforme a 7D-04.01. Conservar por separado evidencia de pertenencia y porcentaje. Demostrar el caso de frontera de hueco tocando Q con área no reducida. Si el contrato actual de 7D.3b no expresa toda la evidencia requerida, ampliarlo de manera neutral sin suponer que el área basta ni alterar expectativas sin autorización.
- **AC05 — Pertenencia central múltiple (C05.11).** Un centro soportado puede pertenecer a las fronteras de varios componentes. No convertir esa ambigüedad en falta de apoyo ni duplicar casillas; conservar evidencia de la clasificación central y declarar componente central/área central no inequívocos. Si el modelo actual confunde ambigüedad con error numérico o con evidencia incompleta, proponer su representación neutral antes de habilitar la propiedad.
- **AC06 — Memoria y comparación (C06.15).** Registrar memoria permanente y picos temporales por separado conforme a 7D-12.11. Documentar hardware, compilación, geometría, metodología y límites. Los 496 bytes por candidato de 7D.3b son históricos, no un presupuesto ni la medida del modelo corregido. Medir operaciones presentes sin declarar cumplidas las mediciones de consultas, regeneración funcional y visualización de etapas posteriores. Las cargas de 100, 1.000, 10.000 y 100.000 son objetivos de ensayo, no máximos funcionales.
- **AC07 — Revisión y cierre (C06.17).** Realizar la comprobación manual pertinente a cada incremento en su dominio, sin anticipar el editor visual o el portable táctico integral. La verificación manual y demás requisitos de A-143 permanecen vigentes para 7D.4/7D.5. Ninguna ejecución exitosa equivale a cierre formal. Mantener el timeout oficial de 45 s y P-174 abierto.

Además, aplicar los diagnósticos A-77–A-84 (G02) a todas las operaciones: conservar causa, alcance, consecuencia y evidencia original/derivada cuando corresponda. La clasificación de un resultado como inválido, indeterminado, no soportado, no evaluado, cancelado o error interno no puede derivarse únicamente de una excepción o de ausencia de registro.

### Límites de la auditoría

No se encontraron incompatibilidades normativas directas en la lectura individual de las 84 decisiones ratificadas. Las nueve condiciones P (AC01–AC07) requieren consideración explícita, y varias exigen evidencia de implementación. La regla de las 217 y G01–G05 se cotejó de forma literal; los 108 incisos B de A-145 solo son contrastables por bloques y R01–R06 por su texto vigente. No se certifica trazabilidad literal B. Tampoco se certifica que el código actual satisfaga el nuevo contrato: la auditoría de código y reproducción son parte del incremento I. No se ejecutaron pruebas nuevas, benchmarks ni instalaciones.

## 4. Puertas de ejecución y aceptación (AN08)

Planificación previamente aprobada. La siguiente tabla concreta entregas y condiciones propuestas, no autoriza comenzar los incrementos.

| Incremento | Alcance permitido tras autorización | Evidencia mínima y condición de avance |
|---|---|---|
| 7D.3c-I | Consolidar documentación de diseño ratificada; auditar código y contratos neutrales actuales; reproducir CB02, siete sondas H01–H07 y escenario de precisión heredada, y establecer estado Git e inventario. | Informe inicial, inventario/hash, matriz y resultados basales con instrucciones de reproducción. Identificar cambios requeridos y cualquier discrepancia sin arreglar código productivo. Autor revisa antes de II. |
| 7D.3c-II | C01–C02: precisión numérica y preparación de geometría, manteniendo neutralidad. | Comparación con baseline, casos ordinarios de CB02 resueltos, sondas anteriores y escenarios jerárquicos, controles locales y estados; nuevas pruebas y regresiones del alcance; documentar decisiones no resueltas. Autor revisa antes de III. |
| 7D.3c-III | C03 y pruebas relevantes de C04–C06, adaptadores y banco experimental aislados. | Calificación verificable por operación, referencias independientes, caso A09 y restantes casos pertinentes, condiciones de licencia y versiones/huellas, rendimiento y límites. No integrar dependencia productiva. Presentar recomendación incluida alternativa o bloqueo; autorización expresa del autor antes de IV. |
| 7D.3c-IV | C04–C05: generación de apoyo, centro, altura y componentes mediante tecnología expresamente autorizada; resultados en memoria. | Pruebas de cobertura y fronteras, componentes, áreas, altura, estados y alcance; cancelación y límites; no habilitar publicación productiva ni consultas; revisión del autor antes de V. |
| 7D.3c-V | C06: comprobación integral del alcance c implementado y documentación de resultados. | Suites neutrales, nuevas pruebas y 17 regresiones Release (timeout 45 s); independencia Qt/OpenGL, medidas por fase, memoria permanente/picos y cancelación, reproducción, trazabilidad e integridad. Entrega para revisión, cierre únicamente por aprobación expresa posterior. |

No invadir 7D.3d, 7D.3e, 7D.3f, 7D.4 ni 7D.5. La capacidad de demostrar alcance completo de una generación en memoria no autoriza publicación productiva: la vigencia y publicación efectivas son de 7D.3e. No introducir persistencia ni reescribir Transform global, no seleccionar formato binario Dreamcast ni efectuar commits/push.

## 5. Resultado de los controles AN01–AN09

| Control | Resultado documental |
|---|---|
| AN01 | 217 reglas de A-143: texto y orden idénticos a cierre 7D.3a. |
| AN02 | G01–G05: texto y orden idénticos; CF01–CF04 preservados. |
| AN03 | A-145: diez bloques y 108 decisiones resumidas, R01–R06, CB01–CB04 conservados en las versiones verificadas. Limitación literal B documentada. |
| AN04 | 84 filas individualizadas: 75 compatibles, 9 compatibles con condición/precisión; ninguna contradicción directa identificada. |
| AN05 | CB02: reproducción y corrección obligatorias antes de generación productiva; conservación de sondas; pendientes abiertos. |
| AN06 | Frontera de subetapas preservada y puertas de autorización explicitadas. |
| AN07 | AC01–AC07 propuestas para revisión; no se detectan omisiones que exijan descartar los bloques ratificados. |
| AN08 | Cinco incrementos con entregables mínimos propuestos, no autorizados por esta auditoría. |
| AN09 | Propuesta A-146 a continuación; pendiente de aprobación expresa. |

## 6. Propuesta de incorporación documental A-146 (AN09)

Identificador propuesto: **A-146 — Diseño de la generación geométrica de la cuadrícula táctica multinivel (7D.3c)**. No se encontró A-146 en la copia reconstruida de TECHNICAL_DECISIONS.md; Codex deberá comprobar nuevamente su disponibilidad frente al repositorio real antes de escribir.

> El autor aprobó C01–C06 (84 decisiones). Ante la pérdida de la redacción histórica completa de C01–C05, ratificó expresamente las nuevas redacciones de sus 67 incisos recogidas en DECISIONES_7D3C_PROPUESTA_RATIFICACION.md, conservando las 17 decisiones textuales de C06 y su aprobación previa. La reconstrucción ratificada constituye la referencia de diseño vigente; no acredita transcripción literal histórica. La matriz normativa establece la relación con A-143, A-144 y A-145, sin sustituirlas ni cerrar pendientes. La generación se limita a preparación y precisión de geometría, enumeración y apoyo horizontal por superficie, tres políticas de cobertura, centro nominal, altura y componentes de área. Se preservan las fronteras y la continuidad 2D, la incertidumbre por propiedad, los diagnósticos y la independencia de Qt/OpenGL y del backend. Las exclusiones no sustraen apoyo; su evaluación funcional, consultas, publicación, persistencia y UI se reservan a sus etapas respectivas. Boost.Geometry 1.93.0 es candidato provisional Windows, condicionado a evaluación y autorización expresas. Se conserva la ejecución controlada I–V y la revisión individual de sus entregas. La aprobación de A-146 es exclusivamente documental y no constituye permiso de ejecución, contratación de dependencias, commit, push ni cierre formal de 7D.3c.

Si el autor aprueba AC01–AC07, la tabla de puertas y esta propuesta, la instrucción para I deberá trasladar el texto completo del documento ratificado y las referencias de esta auditoría, comprobando integridad y estado local antes de modificar los seis documentos oficiales. Los estados deberán distinguir diseño aprobado, implementación pendiente y verificación pendiente. No reconstruir asignaciones individuales B inexistentes ni abreviar los 84 incisos perdiendo sus obligaciones.

**Decisión solicitada:** aprobar AC01–AC07, las condiciones de aceptación por incremento y la propuesta documental A-146; la ejecución del incremento I se autorizará por separado.
