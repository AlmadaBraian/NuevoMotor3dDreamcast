# Enlace Nocturno · Trazabilidad de 7D.3b

[A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) registra 108 decisiones aprobadas. La fuente disponible es la síntesis operativa por bloques. Los enlaces temáticos a [A-143](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) y [A-144](docs/TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) no reconstruyen textos ni asignaciones individuales ausentes.

## Revisión correctiva

Las etiquetas locales de esta tabla no modifican H01–H04 de A-143. [Sondas anteriores](resultados_revision_7D3B/GridReviewTest_antes.cpp.txt), [pruebas actuales](tests/GridReviewTest.cpp), [fallos reproducidos](resultados_revision_7D3B/antes_ctest.log) y [verificación](resultados_revision_7D3B/editor_ctest.log).

| Sonda | Bloque y fundamento | Antes | Corrección verificada |
|---|---|---|---|
| H01 | B02, 7D-02.02 y G03 | U redondeada a 1 | Grid.cpp detecta residuo en el límite y no entrega una coordenada insegura. |
| H02 | B02, 7D-02.03 y R01 | Centro desplazado 0,5 en vez de 0,375 m | Grid.cpp rechaza la pérdida en la traslación. |
| H03 | B03, 7D-08.03 y G03 | Dos ángulos distintos compartían contexto | Grid.cpp rechaza el segundo por pérdida del resto en la normalización. |
| H04 | B05, 7D-03.02 y 7D-04.01 | Válido con cobertura completa y hueco central | Model.cpp detecta contradicción y devuelve Invalid. |
| H05 | B05, 7D-03.03 y R01 | Válido con área cero y centro interior | Model.cpp devuelve Invalid y no ofrece posición apoyada. |
| H06 | B05–B06, 7D-05.01 y R02 | Válido sin área del componente central | Model.cpp devuelve Incomplete y conserva cualquier causa numérica localizada. |
| H07 | B07, G02 y R05 | Location conocida tras cancelar Area | Contracts.cpp retira la propiedad incompatible y conserva los diagnósticos del proveedor, contrato y cancelación. |

**Contrato representado.** B06 incorpora cuatro variantes sin valor conocido y ejecución en curso en Model.h. B09 incorpora dirección vertical, multiplicidad, incertidumbre y contacto regional en Contracts.h. B08 distingue elegibilidad estructural de alcance sin verificar en Contracts.cpp. B10 comprueba estas distinciones en grid_review. La certificación del alcance, el cálculo geométrico y las consultas funcionales siguen diferidos por R06.

## Evidencia por bloque de la entrega inicial

F corresponde a [grid_foundations](tests/GridTest.cpp) y C a [grid_contracts](tests/GridContractsTest.cpp). Véanse [CTest sin editor](resultados7D3B/neutral_final_ctest.log), [CTest con editor](resultados7D3B/release_grid.log) y [reproducción](PRUEBAS_7D3B.md).

| Bloque | A-143 | A-144 y precisiones | Archivos | Estado y evidencia | Diferido |
|---|---|---|---|---|---|
| B01 (5) | 7D-01, 02.04, 03.01, 10.04–10.12, H01 | G01, R06 | [Grid.h](src/grid/Grid.h), [Grid.cpp](src/grid/Grid.cpp), Contracts.cpp | Implementado y verificado. F comprueba seis estados, personalización, proyectos anteriores y versiones. C comprueba impacto de retirar la general. | Escritura recuperable, historial y UI en 7D.4. |
| B02 (7) | 7D-02, 04.01, 07.05–07.10 | G01, G03, R01 | Grid.h y Grid.cpp | Implementado y verificado. F contrasta ejes, índices negativos y límites inmediatos, rotaciones y centros no representables. | Robustez geométrica de 7D.3c y medición de 7D.3f. |
| B03 (8) | 7D-08.01–08.15, H02 | G01, R03 | Grid.cpp y [Model.h](src/grid/Model.h) | Implementado y verificado para clave y comparación. F distingue propietarios y contextos. C conserva referencia ante cambio de evidencia. Contrato representado para continuidad. | Verificación y recuperación en 7D.3e, persistencia posterior. |
| B04 (9) | 7D-03.02, 05, 06, 07.11, H03–H04 | G01, G03–G05, R06 | Model.h y [Contracts.h](src/grid/Contracts.h) | Contrato representado. C verifica instantánea constante independiente de la entrada original y procedencia. | Evaluar geometría y construir P en 7D.3c, U y R en 7D.3d. |
| B05 (10) | 7D-03–06, H03–H04 | G01–G02, G05, R01–R02 | Model.h y [Model.cpp](src/grid/Model.cpp) | Contrato representado. Implementado y verificado el contraste de evidencia suministrada. C comprueba positividad, igualdad del umbral, denominadores, componentes, centro y superposición. | Algoritmos reales en 7D.3c/d. |
| B06 (11) | 7D-04.02, 07.06–07.10, 09.10 | G02–G03, R02, R05 | Model.h, Model.cpp, Contracts.cpp | Implementado y verificado para estados y acceso a valores. C conserva cobertura parcial, causa y rechazo de evidencia inválida. | Detección numérica general y diagnóstico integrado. |
| B07 (13) | 7D-07.01–07.15, 12.04, 12.14 | G02, G04, R05–R06 | Contracts.h y [Contracts.cpp](src/grid/Contracts.cpp) | Contrato representado. C verifica despacho, ocho operaciones sin soporte, excepción, tipo incorrecto, entrada inválida y cancelación antes y durante la solicitud. | Proveedor real, backend, estrategias híbridas y métricas del generador. |
| B08 (14) | 7D-09.07–09.16, 10.14, 12.14, H01–H02 | G01–G02, R03–R05 | Model.h y Contracts.cpp | Contrato representado. C verifica predicados de impacto y publicación, orden, revisión desfasada y origen sintético. | Sistema efectivo de invalidación, regeneración, publicación y caché en 7D.3e. |
| B09 (14) | 7D-04.03, 08.08, 09.01–09.06 | G01, G02, G05, R01–R02, R06 | Contracts.h y Contracts.cpp | Contrato representado. C conserva empate entre niveles, apoyo puntual desconocido y cursor ligado a vista. | Servicio y filtros funcionales en 7D.3e. |
| B10 (17) | 7D-07.12–07.15, 12.03–12.04, 12.08–12.15, 12.19 | G01–G05, R01–R06 | [CMake](CMakeLists.txt), F, C y [GridBench](tests/GridBench.cpp) | Implementado y verificado para este incremento. Dos suites, [regresiones](resultados7D3B/regression.log) y [12 mediciones](resultados7D3B/mediciones.csv). | Rendimiento geométrico integral en 7D.3f e integración final en 7D.5. |

## Precisiones

| ID | Control o límite |
|---|---|
| R01 | Una altura sobre un hueco no produce posición apoyada. C, evidence. |
| R02 | El área conocida se conserva ante componentes indeterminados. C, evidence. |
| R03 | La misma clave conserva continuidad sin verificar. C, evidence. |
| R04 | La regeneración completa será referencia. Equivalencia localizada diferida, sin inferirla del orden de registros. |
| R05 | C, providers y lifecycle impiden presentar como completa una ejecución parcial, cancelada o antigua. |
| R06 | Las interfaces no autorizan proveedores, consultas ni persistencia funcional. Véase [ROADMAP](docs/ROADMAP.md#7d3--modelo-neutral-y-generación). |

**Estados.** Implementado y verificado identifica código ejercitado. Contrato representado identifica tipos o controles parciales sin servicio real. Diferido identifica etapas posteriores. Implementado, pendiente de verificación, Bloqueado y Fallido se reservan para requisitos inmediatos sin verificar, impedidos o con resultado negativo. No aplicable corresponde, por ejemplo, a medir generación real en este incremento. Las siete deficiencias reproducidas se detallan en la revisión correctiva. La aceptación funcional requiere revisión del autor.
