# Matriz de trazabilidad del cierre de 7D.3a

## Documentos oficiales

| Documento y sección | Resoluciones y decisiones | Contenido incorporado |
|---|---|---|
| [README · Cierre de 7D.3a](README.md#cierre-de-7d3a) | CF01–CF04, G01–G05 vía A-144 | Estado del prototipo, resultados comparados, antecedente Release, P-174 y próxima autorización. |
| [ARCHITECTURE · Contratos del cálculo geométrico](docs/ARCHITECTURE.md#contratos-del-cálculo-geométrico-tras-7d3a) | CF03, G01–G05 | Contrato neutral, cadena de precisión, operaciones dependientes, límites de la adaptación y responsabilidades por plataforma. |
| [PROJECT_FORMAT · Alcance contractual](docs/PROJECT_FORMAT.md#alcance-contractual-de-7d3a) | CF03, G01–G05 | Fuentes, identidad y derivados. Sin cambios de esquema ni versión. P-163 y H13 abiertos. |
| [ROADMAP · 7D.3](docs/ROADMAP.md#7d3--modelo-neutral-y-generación) | CF01–CF04, G05 | Tres componentes aceptados, subdivisión a–f preservada, 7D.3b pendiente de definición y autorización. |
| [SCENE_MODEL · Precisión e incertidumbre](docs/SCENE_MODEL.md#precisión-e-incertidumbre-en-7d3a) | CF03, G01–G05 | Separación por identidad, continuidad, bordes, cobertura, restricciones y evaluación mundial. |
| [TECHNICAL_DECISIONS · A-144](docs/TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) | CF01–CF04, G01–G05 | Decisión general, evidencia, limitaciones, licencias, tiempos, memoria y secuencia de regresión. |
| [TECHNICAL_DECISIONS · Aspectos pendientes](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) | CF02–CF04 | P-45, P-162, P-164 y P-171 ampliados. P-173 y P-174 nuevos. |

## Correspondencias y evidencia

| ID | Evidencia y consecuencia |
|---|---|
| G01 | [A-143](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) íntegra en sus 217 reglas. Se mantienen H01–H04 y 7D-04 incluso frente a resultados discordantes. |
| G02 | [U01–U08](RESULTADOS_AMPLIACION_7D3A.csv) distinguen propiedad y estado. A-77–A-84 rigen el diagnóstico. |
| G03 | [Nueve escenarios](experiments/7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv) muestran pérdida previa al cálculo planar. |
| G04 | [Matriz inicial](MATRIZ_ALGORITMOS_7D3A.md) y [comparación ampliada](RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv) delimitan ventajas y fallos sin seleccionar biblioteca. |
| G05 | [Matriz ampliada](MATRIZ_AMPLIACION_7D3A.md) y [pruebas](PRUEBAS_AMPLIACION_7D3A.md) completan el alcance experimental autorizado. |
| CF01 | Aceptación de los [resultados iniciales](RESULTADOS_GEOMETRIA_7D3A.csv), [ampliación](INFORME_AMPLIACION_7D3A.md) y [regresiones](INFORME_REGRESION_7D3A.md), incluidos resultados desfavorables. |
| CF02 | [Registros](experiments/7D3a_geometry/regression_diagnostics/) preservados. P-174 abierto y no bloqueante, 45 s. |
| CF03 | A-144 y las seis secciones de la tabla anterior incorporan los contratos y sus límites. |
| CF04 | [Cierre documental](INFORME_CIERRE_7D3A.md) limitado a 7D.3a. |

## Seguimiento de los trece temas abiertos

| N.º | Tema | Responsable documental |
|---:|---|---|
| 1 | Selección definitiva del backend | P-173 y P-164 |
| 2 | Transformaciones jerárquicas y representación | P-03 y P-162 |
| 3 | Origen local o regional y límites espaciales | P-162 |
| 4 | Tolerancias diferenciadas | P-162 y P-164 |
| 5 | Detección automática y diagnósticos | P-164 y P-45, en coordinación con P-49 |
| 6 | Reconstrucción robusta de componentes | P-164 |
| 7 | Estrategias híbridas | P-164 y P-173 |
| 8 | Preparación, caché e invalidación | P-164 |
| 9 | Presupuestos de tiempo y memoria | P-171 |
| 10 | Representación optimizada y equivalencia en Dreamcast | P-171, P-13 y P-20 |
| 11 | Verificación con otros compiladores | P-171 |
| 12 | Timeout de import_model | P-174 |
| 13 | Licencias y dependencias productivas | P-173 |
