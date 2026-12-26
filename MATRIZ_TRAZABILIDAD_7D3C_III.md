# 7D.3c-III · Matriz de trazabilidad

Autoridad de [C03](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md), [auditoría normativa](docs/7D3c/AUDITORIA_NORMATIVA_7D3C.md), [AC01–AC07 y puertas](docs/TECHNICAL_DECISIONS.md#puertas-aprobadas-y-condiciones-de-avance). Se conserva el texto ratificado. Las filas informan evaluación experimental, sin decisión de incorporación.

| Inciso | Bloque y vínculo | Prueba, referencia y resultado | Condición pendiente |
|---|---|---|---|
| C03.01 | 01, 08 · G01, G02, AC03 | [Matriz por operación](MATRIZ_CALIFICACION_BACKENDS_7D3C_III.md). A09 falla en ambos candidatos pese a sus diferencias de costo | Bloquear rutas sin garantía independiente |
| C03.02 | 03–05 · C04.05–10 | [Trazas Boost](resultados7D3C_III/trace.csv). U3 de A09 vacía con datos exactos | Candidato provisional Windows |
| C03.03 | 01, 06 · G04 | [Comparación](resultados7D3C_III/overlay.csv) Clipper2 en tres escalas. [Alternativa convexa](resultados7D3C_III/convex.csv) y [antecedente de CGAL y GEOS](INFORME_ETAPA7D3A.md) | Sin calificación nueva de kernels CGAL ni GEOS |
| C03.04 | 01, 02 · B04, B07 | [Adaptador por proceso](experiments/7D3c_III/common.py). Entradas de anillos, identificación de casos y salidas numéricas. Sin tipos de biblioteca en escena | Diseño de integración pendiente |
| C03.05 | 02, 04, 05 · C01.04–07, C05.01–07 | [Puente de II](resultados7D3C_III/bridge.log), [puntos](resultados7D3C_III/points.csv). Índices y centro conservados en núcleo | Altura no delegada. Sin cálculo productivo de IV |
| C03.06 | 02 · C01.01–12, AC01 | [Conversiones](resultados7D3C_III/conversion.csv) y [45°](resultados7D3C_III/rotation.csv). Oráculo binario racional y prueba algebraica | Extremos, escalas y giros requieren dominio explícito |
| C03.07 | 03, 05 · H03, C05.08–11, C06.08–09 | A13–17 y directU dan 5/8. A09 cambia con el orden. [Reconstrucción](resultados7D3C_III/reference.csv) | No normalizar para disimular pérdidas |
| C03.08 | 06 · G02, C06.02, .13 | [Semiplanos](resultados7D3C_III/predicate_route.csv), [subdivisión](resultados7D3C_III/routing.csv) y [fallos localizados](resultados7D3C_III/diagnostics.csv) | Convexidad o dominio rectangular comprobables, sin ruta universal |
| C03.09 | 01, 07 · C06.10 | [Entorno](resultados7D3C_III/environment.txt), [comandos](resultados7D3C_III/commands.log), [archivos fijados](experiments/7D3a_geometry/dependencies.lock.json) | Recalificar cambios de versión o entorno |
| C03.10 | 07 · AC03 | [Fuentes y licencias](DEPENDENCIAS_7D3C_III.md), [huellas](resultados7D3C_III/licenses.csv) | Revisión de distribución y transitivas del portable real |
| C03.11 | 07 · G04, AC06 | [Mediciones Windows](resultados7D3C_III/bench.csv). Sin mediciones en consola | Runtime y exportación independientes |
| C03.12 | 08 · AC01–07 | [Repetición](resultados7D3C_III/replay.csv), [protocolo](PRUEBAS_7D3C_III.md) y [recomendación](INFORME_ETAPA7D3C_III.md) | Sin habilitación general. Revisión y autorización antes de IV |

## Relaciones y límites de II

| Límite del [dictamen](DICTAMEN_AUDITORIA_7D3C_II.md) | Evidencia actual y alcance residual |
|---|---|
| L01 | 120 desplazamientos X locales ordinarios conservados en las cuatro representaciones. En mundial, 84 exactos para Boost y 60 para cada escala entera. No colapsar términos antes de decidir |
| L02 | La regresión de II reproduce ocho referencias y una estimación. El puente separa cinco traslaciones adicionales de sus desplazamientos, sin probar toda composición 3D |
| L03 | GCC 15.1, 53/64 bits de significando, redondeo al más cercano y subnormal observado. No se extiende la garantía a otro compilador |
| L04 | El corredor de una ULP tropieza con contacto de contornos. El de 2⁻¹⁶ con extremos binarios de 0,4 y 0,6 pasa esa validación y queda bloqueado en aritmética del plano. Es distinto del control de II con extremos enteros |
| L05 | Análisis finito de operaciones y evidencia parcial. No certifica generación, backend ni publicación productiva |

C02.01–13 y AC02 se conservan por regresión de preparación, superficies y cortes. Los casos B de la ampliación se tratan por UUID. AC04 se contrasta con touchHoleEdge, touchHoleVertex y holeBeyond. AC05 se contrasta con A02. AC06 separa cargas de memoria y tiempo. AC07 se cubre mediante inspección de las trazas críticas. C06.14 y la verificación integral C06.16 continúan diferidas. C04 y C05 solo se ejercitan como condiciones de calificación. Las etapas posteriores no están implementadas aquí.
