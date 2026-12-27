# Dictamen independiente — 7D.3c-III

Fecha: 27/12/2026. Proyecto: Enlace Nocturno.

## Referencias y conclusión

- Repositorio: AlmadaBraian/NuevoMotor3dDreamcast.
- Base: `11400d0ca0809cd9b4f48837d6f4b90c0a5f262f`.
- Entrega auditada: `a7fb4541f5b01947d60265f20dd8465c00de717b`, rama `revision/7D3c-III`.
- Dictamen favorable con limitaciones. El autor aceptó la entrega experimental y la auditoría, incluyendo O01–O06 y la continuidad de L01–L05. No se selecciona backend ni se autoriza IV.

## Verificaciones independientes

Se consultaron directamente las referencias y archivos publicados en GitHub. La comparación confirmó un commit por delante sin divergencia, 72 archivos nuevos y tres modificados (PROJECT_STATUS.md, docs/AUTHORISATIONS.md y docs/TASKS.md), sin cambios productivos. Se revisaron informes, matrices, código experimental, CSV y registros.

Se recalculó la huella del manifiesto de 74 entradas: `7431703868d03fe649a9204390f1c07fa14ab57a9d9e651bbb738cb2a02d213b`. Se verificaron independientemente 13/13 huellas seleccionadas; la comprobación completa 74/74 corresponde a Codex.

Se contrastaron 80 casos geométricos, 320 observaciones overlay, 140 consultas puntuales y 2.292 conversiones. Las coincidencias de área reconstruida fueron Boost 75/80, Clipper2 10^6 53/80, 10^9 52/79 y 2^42 58/79. Las dos últimas configuraciones bloquearon un caso por rango. Boost y Clipper2 10^6 coincidieron en 21/35 clasificaciones puntuales. Se recalcularon las medianas de las 42 filas del benchmark.

A09: las trazas muestran unión vacía en Boost y dependencia del orden; Clipper2 pierde el corredor al convertir. Se contrastó la referencia racional de anchura 2^-53. A12: Boost y Clipper2 2^42 conservan dos componentes; las escalas inferiores las fusionan. A20: la reconstrucción racional distingue dos componentes de área 3/8 aunque Clipper2 devuelva un camino. Los casos de contacto con huecos y umbrales confirman que igualdad de área no implica pertenencia completa.

## Matriz de auditoría

| Control | Resultado |
|---|---|
| V01 — C03.01–C03.12 | 12/12 trazados |
| V02 — Integridad y alcance Git | Favorable |
| V03 — Oráculos racionales | Favorable en dominio probado |
| V04 — A09, A12, A20 | Resultados respaldados |
| V05 — Clasificación puntual | Discrepancias confirmadas |
| V06 — Precisión de II | Favorable con límites L01–L04 |
| V07 — Detección general de errores | No demostrada |
| V08 — Rendimiento y memoria | Coherentes, alcance acotado |
| V09 — Dominios geométricos | Alternativas parciales calificadas |
| V10 — Preservación normativa | Favorable |

## Observaciones aceptadas

- O01: no se ha demostrado un verificador general capaz de detectar cualquier salida geométrica incorrecta antes de utilizarla.
- O02: coincidencia de áreas y listas de áreas de componentes no demuestra igualdad íntegra de fronteras o conjuntos de puntos.
- O03: los métodos rectangulares y convexos no cubren por sí solos polígonos cóncavos generales con huecos.
- O04: la calificación depende del entorno aritmético Windows/MinGW documentado; no se extrapola a otras plataformas.
- O05: el benchmark nativo mixto no incluye todos los costos de certificación y rutas híbridas productivas; memoria retenida y pico residente tienen ámbitos distintos.
- O06: los documentos de coordinación del commit técnico describen la presentación local. Registrar publicación, aceptación y cierre mediante acto posterior sin alterar la evidencia histórica.

## Límites y condiciones de avance

Se mantienen L01–L05 del dictamen de II: representación nominal compuesta, alcance limitado de transformaciones jerárquicas, dependencia aritmética del entorno, validación espacial heredada y ausencia de certificación productiva. La aceptación de III no resuelve globalmente estas limitaciones.

Codex registró 6/6 pruebas Release sin editor y 6/6 con editor, H01–H07 preservadas y 74/74 huellas verificadas. ChatGPT inspeccionó los registros, pero no recompiló ni repitió CTest en Windows ni ejecutó nuevamente todos los oráculos. El estado local y las huellas de archivos sin seguimiento se sustentan en el informe de Codex.

A-146 y AC03 permanecen vigentes. Las operaciones necesarias incorrectas o no soportadas sin alternativa verificada no deben habilitarse. La estrategia híbrida sigue siendo una propuesta; Boost.Geometry 1.93.0 continúa como candidato provisional. Permanecen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Timeout de import_model: 45 s. Las 17 regresiones integrales siguen previstas para V.

Se recomienda integrar y cerrar III exclusivamente como investigación experimental, conservar la rama de revisión y resolver la puerta de selección del backend antes de IV. Este dictamen no constituye autorización de ejecución de etapas posteriores.
