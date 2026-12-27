# Enlace Nocturno · 7D.3c-V.2

**Recomendación al autor — mantener abiertas 7D.3c y A-146.** La integración cubre casos que antes solo admitían paralelogramos sin recorte. Aún falta certificar algunos contactos oblicuos, completar la equivalencia con autoría y revisar las garantías del nuevo cálculo. La entrega queda local para auditoría sobre Interfaz_grafica, base 592251f9cc7b4ff92f1dec3248de5f2c5bf32bd2.

[Matriz de los 84 incisos](MATRIZ_TRAZABILIDAD_7D3C_V2.md) · [Pruebas](PRUEBAS_7D3C_V2.md) · [Mediciones](BENCHMARK_GEOMETRIA_7D3C_V2.csv) · [Registros](resultados7D3C_V2/) · [Inventario](INVENTARIO_7D3C_V2.md) · [Diff](cambios_7D3C_V2.diff)

## CG01 y CG02 · Generación e inspección

Preparation conserva en prepareCertified cotas de la transformación afín desde la autoridad local. Generation comparte la ruta de detail/Oblique entre generate e inspect para giro no cardinal o transformación incierta admitida. La ruta cardinal exacta sigue usando IV. La preparación antigua y evaluateCell planar conservan su dominio. Para acceder a las nuevas garantías hay que preparar por la vía certificada. No se cambia identidad ni formato.

Se comprueban coplanaridad local y rango de la proyección, se aíslan las traslaciones y se acotan las direcciones con la aritmética de V.1. El testigo cpp_rational aplica una misma transformación a todos los vértices. Puede usar cero dentro de una cota que lo contiene para evitar denominadores extremos. Solo sirve para recortar y verificar mediante IV. El ángulo autoritativo se conserva. Los intervalos de CertifiedBounds distinguen coordenadas nominales, altura de plano, áreas, cobertura, componentes y propietarios de los campos exactos. Tener altura no prueba apoyo. La vigencia se refiere a la instantánea.

Para transportar la topología se exige separación de eventos entre el testigo y la geometría acotada. Se comprueban signos frente a lados y esquinas y casos particulares de extremos fijos. Un interior sin frontera admite clasificación por rayo. En recortes estables la cota de área suma 4d por arista en la celda unidad. Si los extremos se desplazan a lo sumo d por eje, la franja barrida alrededor de la recta del testigo tiene ancho vertical u horizontal de hasta 4d eligiendo el eje de mayor avance. La asignación por componente exige continuidad sin cambio topológico. Esta justificación requiere auditoría, especialmente para incidencias simultáneas. Se bloquean decisiones dependientes si falla la prueba o la cota atraviesa el umbral. Las exclusiones no descuentan apoyo.

## CG03 · Autoría

Spatial comparte la comprobación de corredor entre autoría y preparación certificada. Se admite separación positiva comprobada para paredes paralelas enfrentadas con solapamiento del mismo anillo horizontal. Se conservan contactos reales, controles de cruces y proximidad de vértices aislados. La primera generalización admitía una proximidad prohibida por 7C.1. Se restringió el predicado y pasó spatial sin cambiar su expectativa. El control histórico de prepare sigue reproduciendo el rechazo. L04 continúa para otras separaciones muy pequeñas, pendientes no horizontales y validadores anteriores.

## CG04 · Costes

Windows x64, Release. Una ejecución oblicua por combinación, procesos separados y carga concurrente de pruebas. Las 16 combinaciones de 100, 1.000, 10.000 y 100.000 completaron el recuento. Esta medición no contrasta cada celda grande con un oráculo. A 100.000 candidatos y 10° se observaron los siguientes valores.

| Perfil | Generación ms | Retención estimada B | Pico residente B | Bits observados |
|---|---:|---:|---:|---:|
| Simple | 2300,88 | 148895294 | 155377664 | 408 |
| Cóncavo | 3687 | 134392624 | 111075328 | 508 |
| Con hueco | 7535,94 | 125125800 | 104189952 | 654 |
| Regional | 7365,52 | 124569846 | 103747584 | 517 |

La cancelación interrumpió tras 1.008 candidatos en 31,02 ms. Con presupuesto de 1.000 unidades de trabajo se examinaron 52 en 7,07 ms. Ambos resultados quedaron incompletos. Los bits se observan en puntos de control. La estimación de estructuras y el máximo residente del proceso miden conceptos distintos. Falta una cota de todos los temporales de Boost. El CSV separa preparación, envolvente, recorte, centro, verificación con componentes y plano. El total de generación incluye gestión adicional.

En la serie cardinal simple de 100.000, IV registró 15,09 s, V 14,75–15,26 s, V.1 14,94–15,12 s y V.2 15,29–18,01 s. En la compleja V.2 registró 37,86–39,09 s frente a 36,55–36,76 s de V.1. Las cargas oblicuas usan otras geometrías y una vía rápida sin frontera. No se infiere aceleración ni regresión causal de estas muestras, ni rendimiento de Dreamcast.

## CG05 · Evidencia y límites

Las 51 combinaciones de 17 escenas y tres políticas coincidieron con la referencia por configuración. Se cubrieron giros de −0,1°, −10,1° y 45°, concavidades, huecos, corredor de una ULP, componentes múltiples, rampas y jerarquía con padre a 100.000.000 m. El contraste decimal independiente de 80 dígitos es una referencia finita. Los casos históricos A09, A12 y A20 y la repetición de H01–H07 complementan ese contraste.

**Bloqueo obligatorio reproducido.** En la celda (0,0) girada 45° el apoyo x ≥ 0 corta por la diagonal U = V. La comprobación manual da área 1/2 y centro sobre el borde exterior. El criterio de estabilidad no certifica el paso por las esquinas. En edge_1 se confirma existencia por centro y altura cero. En edge_2 queda indeterminada la decisión al 75 %, aunque analíticamente correspondería descarte. En ambos faltan área y componentes. Se necesita un predicado de incidencia con dependencias angulares exactas para estos contactos, además de certificar umbrales coincidentes y ampliar las pruebas de propietarios múltiples. Los casos fuera de rango, planos sin garantía y agotamiento se mantienen bloqueados localmente según AC03. No se cuentan como aciertos.

AC01 preserva ángulos, claves y centros compuestos de CB02. AC02 mantiene superficies confirmadas como autoridad. AC03 conserva Boost.Geometry 1.93.0 condicionado. AC04 exige distinguir contacto con hueco de cobertura unitaria. AC05 conserva propietarios múltiples sin elegir arbitrariamente. AC06 limita las conclusiones de memoria. AC07 reserva revisión y cierre al autor. Se mantienen A-143 a A-145, H03/H04 y G02.

Persisten L01–L05 sobre conversiones, alcance jerárquico, entorno aritmético, autoría y certificación global. O01 y O02 impiden inferir verificación universal o igualdad de fronteras por áreas. O03 recibe evidencia cóncava limitada. O04 y O05 mantienen los límites de plataforma y medición. O06 reserva publicación y cierre a otro acto. Siguen abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Las restricciones, consultas funcionales, regeneración, publicación productiva, interfaz y persistencia quedan para etapas posteriores. No son la causa de la recomendación de mantener abierta esta etapa.

Se modificaron CMake, Preparation, Generation, Bounded, Spatial y los tres registros de coordinación. Se añadieron Oblique, pruebas, ejecutores y evidencias enumerados en el inventario. Índice sin preparar, sin commit, integración ni publicación. Los dos documentos locales anteriores quedan fuera del diff.
