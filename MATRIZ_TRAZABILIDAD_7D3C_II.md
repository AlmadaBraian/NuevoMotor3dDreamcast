# 7D.3c-II · Trazabilidad individual

Rigen los [incisos ratificados](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md), [AN04](docs/7D3c/AUDITORIA_NORMATIVA_7D3C.md) y [AC01–AC07](docs/TECHNICAL_DECISIONS.md#precisiones-aprobadas-ac01ac07). La [matriz de I](MATRIZ_TRAZABILIDAD_7D3C_I.md) conserva el contraste inicial. Las filas describen evidencia acotada, sin otorgar aceptación.

Las funciones de prueba pertenecen a [GridPrecisionTest](tests/GridPrecisionTest.cpp). Véanse [registros sin editor](resultados7D3C_II_final/neutral_ctest.log), [con editor](resultados7D3C_II_final/editor_ctest.log), [comparación](resultados7D3C_II_final/comparacion.csv) e [índices](resultados7D3C_II_final/indices.csv).

| Inciso | Implementación y relación | Prueba y evidencia | Estado o límite |
|---|---|---|---|
| C01.01 | Grid, Precision y Preparation desde autoridad, G03 | hierarchy, coordinates y geometry separan pérdidas | Parcial hasta preparación. Operaciones posteriores diferidas |
| C01.02 | Nominal y DisplayPoint, AC01 | coordinates y Fraction usan el binario recibido | Verificado sin reconstrucción decimal |
| C01.03 | Marco local de Nominal y cadena TRS | H02 conserva 3/8 y las cancelaciones conservan 1/4 | Verificado en estos marcos. Sin origen regional definitivo |
| C01.04 | Precision, whole y fraction, 7D-02.03 | coordinates y oráculo de 120 centros | Verificado en representación compuesta. Conversión opcional |
| C01.05 | verifiedIndex, división y cotas por eje | H01, extremos, 2000 cocientes y vecinos a 45° | Cardinal verificado. Frontera oblicua incierta conservada |
| C01.06 | Grid, resolvePrecise y angleBefore, B03 | 12 restos, vecino de −1, extremo finito, subnormal, igualdad de CellKey | Verificado en memoria, sin migración |
| C01.07 | Preparation, chain y apply | hierarchy sobre nueve escenas | Ocho exactas. Una estimación |
| C01.08 | Precision, Enclosure y Arithmetic | pruebas de rango, cancelación, giro y escala | Métodos complementarios. Sin calificación de proveedor |
| C01.09 | Enclosure y validateShape | vecinos, corredor y contacto | Cota de serie solo trigonométrica. Criterios de 7C intactos |
| C01.10 | AxisIndex y Prepared, G02 | coordinates conserva i con j incierto. geometry conserva plano vertical | Verificado parcialmente. Sin decidir cobertura |
| C01.11 | Issue y Diagnostics | NAN, origen degradado, 10³⁰, escala decimal, rango, giro y contradicción H04 | Causas diferenciadas. Sin detector universal |
| C01.12 | GridPrecisionTest y GridReviewTest | CB02, H01–H07, corredor y jerarquías | Ejecutado. A09 no calificado |
| C02.01 | prepare recorre Scene.space.supports, AC02 | geometry con manual, face y bounds | Verificado sobre definiciones confirmadas en memoria |
| C02.02 | Origin y chain, A-141 | escena, entidad y punto World conservado | Verificado. No reinsertar salida mundial como autoría |
| C02.03 | evaluatePoint y ancestros | X de entidad 100000002,25, instancia 100000012,25 y nodo 100000014,25 | Verificado con TRS explícitos. Sin inferir nodos del recurso |
| C02.04 | validateShape y anillos | geometry usa rectángulo, inclinado y cóncavo | Verificado dentro del dominio de autoría |
| C02.05 | normal y enclose | razón de componentes tras escala, giro de 15° con cotas | Plano exacto condicionado. Estimación bloqueada |
| C02.06 | validación local, cadena y mundo | no coplanar, NAN, contactos, escalas 0 y negativa | Verificado bajo reglas vigentes de contorno |
| C02.07 | componente Y del vector de área | 15 y 96 m², vertical con área 0 | Verificado sin recorte de casillas |
| C02.08 | definition.cuts, cuts y projection | hueco h con dueño, contacto entre huecos rechazado | Verificado. Sin booleanas |
| C02.09 | ExclusionRef y definición | exclusión x preservada, 16 menos 1 da 15 | Verificado sin descontar exclusión |
| C02.10 | un Prepared por SupportRef | b y c coinciden físicamente y mantienen identidades | Verificado |
| C02.11 | Prepared conserva definición, revisiones, plano, contornos y dependencias | geometry y comprobación de campos | Derivado en memoria. Sin caché |
| C02.12 | stop, ready y diagnósticos | error de a no invalida b y viceversa | Parcial por superficie. No certifica alcance global |
| C02.13 | geometry y hierarchy | escala 2×1×3, cambios de malla y offset, defectos y solapes | Verificado en ambas configuraciones |

AC03 queda reservado a la calificación posterior. AC04 y AC05 conservan sus contratos sin implementar cobertura o componentes. AC06 queda pendiente para las mediciones de V. AC07 se aborda con la inspección manual descrita en el [informe](INFORME_ETAPA7D3C_II.md).
