# Enlace Nocturno — Dictamen de auditoría independiente de 7D.3c-II

## 1. Identificación

- Fecha del dictamen: 26/12/2026.
- Auditor: ChatGPT.
- Repositorio: AlmadaBraian/NuevoMotor3dDreamcast.
- Rama auditada: `revision/7D3c-II`.
- Commit auditado: `0bb60de260817185a949c7eb6bec7ff70e3e2f9b`.
- Commit base: `4d21e561a0afe1ed9e93b3cd624a78a44a0e7632`.
- Alcance normativo: C01–C02 de A-146.
- Dictamen: favorable con limitaciones documentadas.
- Decisión posterior del autor: aceptación expresa de la entrega técnica y su auditoría independiente.

## 2. Verificaciones independientes realizadas por ChatGPT

### 2.1. Publicación e integridad

Mediante consulta directa a GitHub se verificó la correspondencia entre la rama de revisión y el SHA informado, la preservación de Interfaz_grafica, un único commit adicional sin divergencia, 73 archivos publicados (61 nuevos y 12 modificados), la concentración de cambios productivos en src/grid, CMake y pruebas, y 72 entradas en el inventario.

Se recalculó independientemente el SHA-256 del inventario publicado:

`87c7d99d2288671372fec75765028a1cb92cc8f8d40e5c3fe24f90bbc999351e`

Coincide con el informado por Codex. Se recalcularon las huellas de estos nueve archivos:

| Archivo | Resultado |
|---|---|
| src/grid/Precision.cpp | Coincidente |
| src/grid/Preparation.cpp | Coincidente |
| src/grid/Grid.cpp | Coincidente |
| src/grid/Enclosure.h | Coincidente |
| tests/GridPrecisionTest.cpp | Coincidente |
| tests/run_precision.py | Coincidente |
| INFORME_ETAPA7D3C_II.md | Coincidente |
| MATRIZ_TRAZABILIDAD_7D3C_II.md | Coincidente |
| resultados7D3C_II_final/neutral_ctest.log | Coincidente |

Resultado independiente: 9/9. No se recalcularon las restantes 63 huellas.

### 2.2. Revisión de código

Se inspeccionaron las nuevas rutas de precisión numérica, representación nominal, resolución angular, determinación de índices, evaluación jerárquica y preparación geométrica neutral.

Aspectos favorables:

- Conservación del índice entero y del medio paso matemático mediante representación nominal compuesta.
- Determinación cardinal de índices mediante aritmética sobre magnitudes binarias.
- Evaluación jerárquica desde los valores locales autoritativos, evitando matrices float intermedias en la nueva ruta.
- Conservación de superficies independientes, huecos, exclusiones y procedencia.
- Separación entre preparación geométrica y generación posterior.
- Conservación de rutas históricas y formatos persistentes.
- Ausencia de selección definitiva o incorporación productiva de un backend geométrico.

No se identificó un defecto demostrado que obligara a rechazar II. Esto no constituye una demostración exhaustiva de corrección para todos los dominios posibles.

### 2.3. Contraste de evidencias numéricas

| Evidencia | Resultado contrastado |
|---|---|
| Centros nominales | 120 registros |
| Normalización angular | 12 registros |
| Escenarios jerárquicos | 9 registros |
| Jerarquías con referencia analítica | 8 verificadas según evidencia |
| Jerarquía restante | Indeterminada |
| Comparaciones de índices | 2.000 registros |
| Coincidencias esperado/observado | 2.000/2.000 |
| Casos fuera de rango coincidentes | 1.065 |
| Baseline reproducido | 188 registros presentes |
| Incisos C01–C02 | 25 registrados individualmente |

Se comprobó la separación metodológica entre el algoritmo C++ de índices y el oráculo Python basado en Fraction. La coincidencia de las 2.000 filas se comprobó mediante lectura y comparación de resultados publicados, sin volver a ejecutar el algoritmo ni el oráculo.

### 2.4. Regresiones

Se inspeccionaron los registros CTest publicados: primer intento 4/6, fallos en grid_foundations y grid_precision, conservación de dichos registros, entrega final 6/6 sin editor y 6/6 con editor. Las sondas H01–H07 se preservaron según evidencia y el timeout oficial de import_model permanece en 45 segundos.

No se realizó una recompilación independiente ni se ejecutaron nuevamente las suites Windows desde ChatGPT.

## 3. Verificaciones ejecutadas por Codex

| Verificación | Resultado informado |
|---|---|
| Centros nominales verificables | 120/120 |
| Normalización angular | 12/12 |
| Jerarquías con referencia analítica | 8/8 |
| Sondas H01–H07 | 7/7 |
| Comparaciones independientes de índices | 2.000/2.000 |
| Baseline reproducido | 188/188 filas coincidentes |
| CTest Release sin editor | 6/6, 0,46 s |
| CTest Release con editor | 6/6, 0,13 s |
| Inventario original | 72/72 huellas verificadas |
| Archivos publicados | 73/73 contrastados byte por byte |
| git diff --check | Aprobado |

Estos resultados corresponden a Codex. No deben atribuirse a ChatGPT ejecuciones o verificaciones binarias completas que no realizó.

## 4. Limitaciones aceptadas L01–L05

### L01 — Los 120 centros no equivalen a 120 coordenadas mundiales exactas

El resultado demuestra la conservación de la representación nominal compuesta en los casos ensayados. La integración de esa representación en operaciones posteriores todavía debe verificarse.

### L02 — Las jerarquías 8/8 acreditan los escenarios con referencia analítica

No constituyen una demostración general de exactitud tridimensional; las rotaciones no cardinales pueden conservar incertidumbre.

### L03 — Las cotas trigonométricas dependen del entorno aritmético

El código presupone características de IEEE, redondeo y comportamiento de long double. Antes de utilizar esas garantías en otro compilador o plataforma habrá que volver a calificarlas.

### L04 — La validación espacial histórica sigue usando double y sus tolerancias de autoría

Es correcto que la nueva preparación no haya reemplazado silenciosamente sus reglas. El corredor de una ULP permanece como caso de investigación, no como éxito.

### L05 — La preparación no certifica todavía cobertura, componentes, publicación ni comportamiento de un backend geométrico

Eso respeta las fronteras entre II, III y IV.

## 5. Otras limitaciones y pendientes

- La novena jerarquía permanece sin referencia analítica exacta.
- Determinadas fronteras oblicuas y transformaciones no cardinales pueden producir resultados indeterminados.
- El corredor de anchura 2⁻¹⁶ m conservó su área según las pruebas publicadas.
- El corredor de una ULP quedó bloqueado por el validador vigente de autoría.
- Las rutas históricas basadas en un único double mantienen sus limitaciones.
- La resolución de los casos ordinarios de CB02 no implica el cierre general de P-162 ni P-164.
- Las 17 regresiones integrales continúan pendientes para V.

Permanecen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13.

## 6. Evaluación normativa

| Control | Dictamen |
|---|---|
| C01 — Precisión numérica | Favorable dentro del alcance implementado |
| C02 — Preparación geométrica | Favorable dentro del alcance implementado |
| CB02 — Casos ordinarios | Resueltos según evidencia |
| Sondas H01–H07 | Preservadas |
| Identidades y formatos persistentes | Sin cambios detectados |
| Backend productivo | No incorporado |
| Trazabilidad | 25 incisos registrados |
| Alcance de II | Respetado según revisión |
| Cierre de pendientes generales | No realizado |

## 7. Dictamen final

La auditoría independiente de código y evidencias es favorable, con las limitaciones L01–L05 expresamente documentadas. Se recomienda aceptar II, conservar el commit auditado como referencia inmutable e integrarlo mediante autorización independiente del autor.

La auditoría no incluye una recompilación independiente Windows ni la comprobación independiente de todas las huellas. No se recomienda modificar el código únicamente para resolver límites que A-146 permite mantener abiertos. ChatGPT no realizó escrituras, commits, merges ni modificaciones en GitHub.

## 8. Decisión posterior del autor

El autor expresó su aceptación de la entrega técnica y de la auditoría independiente, incluidas L01–L05. La integración y el cierre formal se tramitan mediante autorización posterior e independiente. La aceptación no implica cierre de pendientes generales, selección definitiva del backend ni autorización de III, IV o V.

## 9. Referencias

- [Commit auditado](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/0bb60de260817185a949c7eb6bec7ff70e3e2f9b).
- INFORME_ETAPA7D3C_II.md.
- MATRIZ_TRAZABILIDAD_7D3C_II.md.
- PRUEBAS_7D3C_II.md.
- INVENTARIO_7D3C_II.sha256.
- resultados7D3C_II_final/.
- resultados7D3C_II_1/.
- resultados7D3C_II_pre/.

## 10. Procedencia documental

Este archivo consolida el dictamen emitido por ChatGPT en la conversación de Enlace Nocturno. Reproduce las cinco limitaciones originales y reorganiza las verificaciones para su incorporación al repositorio. No constituye una nueva ejecución de la auditoría ni amplía sus garantías. Es un documento posterior al commit técnico auditado y no debe incorporarse retroactivamente a su inventario histórico.
