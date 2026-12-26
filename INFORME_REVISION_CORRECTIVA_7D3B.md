# Enlace Nocturno · Revisión correctiva de 7D.3b

**Entrega para nueva revisión del autor. 7D.3b permanece abierta.** Se corrigieron los siete casos reproducidos y se completaron representaciones aisladas de contratos. Las etiquetas H01–H07 de este informe identifican las sondas del pedido correctivo. No renumeran ni modifican las resoluciones de A-143.

## Comparación reproducible

Se registraron la rama Interfaz_grafica, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, el índice, [estado](resultados_revision_7D3B/inicial.txt) y [267 archivos iniciales](resultados_revision_7D3B/base.csv). Se comprobaron las 45 entradas del manifiesto de la entrega original. Se agregó grid_review a CTest y se ejecutó contra el núcleo todavía sin corregir. Las dos suites originales pasaron y las siete sondas fallaron. Se conservaron el [test anterior](resultados_revision_7D3B/GridReviewTest_antes.cpp.txt), su [salida](resultados_revision_7D3B/antes_ctest.log) y el [detalle](resultados_revision_7D3B/antes_detalle.log). El [test actual](tests/GridReviewTest.cpp) conserva las siete comprobaciones y añade controles complementarios.

| Sonda | Resultado anterior | Resultado corregido |
|---|---|---|
| H01 | Con X = 1 y origen 2⁻⁵⁴, la resta redondeó a 1 y el piso dio 1 en vez de 0. | La proyección devuelve ausencia de valor. No se publica un índice erróneo. Con origen 2⁻⁵³ se conserva el vecino representable inferior a 1. |
| H02 | El desplazamiento 0,375 m se convirtió en 0,5 m al sumar 2⁵¹. | Centro no representable. Se conserva el control positivo con lado 1 m y desplazamiento 0,5 m. |
| H03 | −1° y su vecino hacia cero compartían 359°. | −1° sigue equivaliendo a 359°. El vecino pierde información al normalizar y produce Unevaluable sin contexto. |
| H04 | Se aceptaba apoyo completo con centro dentro del hueco. | Invalid por contradicción entre propiedades determinadas. |
| H05 | Se aceptaba centro interior con apoyo nulo. | Invalid y sin posición apoyada. |
| H06 | Dos componentes de 0,25 y 0,50 m² con centro interior y área central omitida daban Valid. | Incomplete. Aportar 0,25 m² coherentes satisface la comprobación. La incertidumbre numérica permanece identificable en la propiedad. |
| H07 | Una respuesta Location a Area se retenía como dato conocido al cancelar. | Sin valor conocido ni evidencia parcial. Se conservan el diagnóstico inicial, el error interno de contrato y la cancelación. La ejecución queda cancelada con validación inválida. |

## Criterio técnico y límites

[Grid.cpp](src/grid/Grid.cpp) recupera el residuo de suma o resta mediante TwoSum y comprueba el residuo de la división en límites enteros mediante fma. No desplaza coordenadas. El cálculo del centro comprueba la traslación y exige recuperar el medio paso en ejes cardinales. La normalización negativa comprueba el retorno exacto al resto firmado. La ausencia de coordenadas en las interfaces opcionales significa cálculo no evaluable, sin diagnóstico específico de la operación aritmética.

Son comprobaciones conservadoras bajo redondeo al más próximo, sin reasociación agresiva. Pueden rechazar casos cercanos aunque un cálculo más preciso pudiera resolverlos. No detectan toda pérdida previa, de productos, proyecciones oblicuas o trigonometría. No se introducen tolerancias de identidad ni un epsilon universal.

[Model.cpp](src/grid/Model.cpp) contrasta datos sintéticos conocidos. Una contradicción demostrada es inválida. La falta de un dato necesario deja el control incompleto. Una propiedad indeterminada por causa numérica conserva su causa. No se han calculado áreas mediante booleanas ni se certifica la exactitud de la entrada.

[Contratos](src/grid/Contracts.h) y [modelo](src/grid/Model.h) distinguen ejecución en curso y cuatro estados sin valor. La consulta vertical representa dirección, referencia, selección única, empate, ausencia o incertidumbre. La regional expresa si admite contactos sin área y distingue borde de punto. No hay selección funcional ni reglas nuevas de desempate. El [despacho](src/grid/Contracts.cpp) comprueba la respuesta antes de conservar datos al cancelar. Una cancelación con valor del tipo correcto sigue permitiendo conservar evidencia parcial según la prueba original.

La inspección estructural solo alcanza los registros presentes y sus marcas. Una vista vacía coherente no acredita que se examinaron todas las candidatas. El alcance se mantiene sin verificar. El modo de prueba puede ejercitar el control estructural, pero no se habilita publicación productiva. No se ha implementado certificación de alcance.

## Verificación Release

| Grupo | Resultado | Registro |
|---|---|---|
| Neutral previo | 2/3 en 0,06 s, siete fallos en grid_review | [Antes](resultados_revision_7D3B/antes_ctest.log) |
| Neutral corregido | 3/3 en 0,06 s | [Sin editor](resultados_revision_7D3B/neutral_ctest.log) |
| Corregido con editor | 3/3 en 0,14 s | [Con editor](resultados_revision_7D3B/editor_ctest.log) |
| Regresiones anteriores al pedido | 17/17 en 158,10 s, import_model en 2,08 s | [Entrega original](resultados7D3B/regression_final.log) |
| Regresiones de la revisión | 17/17 en 152,81 s, import_model en 1,93 s | [Salida](resultados_revision_7D3B/regresiones.log) y [detalle](resultados_revision_7D3B/regresiones_detalle.log) |

Se conserva el [límite de 45 s](resultados_revision_7D3B/registro_ctest.txt) y P-174 sigue abierto. Véanse las [instrucciones de reproducción](PRUEBAS_7D3B.md) y la [matriz de trazabilidad](MATRIZ_TRAZABILIDAD_7D3B.md). Las mediciones de estructuras de la primera entrega son históricas. No se repitieron ni se extrapolan al modelo revisado.

## Integridad y alcance

La [decisión A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) recoge la revisión por bloques. Las secciones completas de A-143 y A-144 permanecen idénticas, incluidas las 217 reglas. Las dos pruebas anteriores y sus expectativas se preservan. El [inventario](INVENTARIO_7D3B.md) separa las dos entregas. El [parche correctivo](cambios_revision_correctiva_7D3B.diff) parte del estado local inicial. Se conserva el [parche original](cambios_7D3B.diff). Las [copias completas](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/) y el [manifiesto](resultados_revision_7D3B/SHA256SUMS.txt) permiten comprobar los archivos.

No se requirió otra decisión arquitectónica. Siguen abiertos el backend, la precisión definitiva, P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Sin cambios en Transform, persistencia, interfaz o navegación. No se inició 7D.3c ni otra etapa posterior. Sin commit ni push.
