# Enlace Nocturno · 7D.3c-I para revisión del autor

26 de diciembre de 2026 · **Diseño A-146 documentado. Generación geométrica pendiente. 7D.3c permanece abierta.**

El autor autorizó exclusivamente la consolidación de diseño, la auditoría de solo lectura, la reproducción basal y el plan técnico de I. Los resultados conservan los rechazos de CB02 y reproducen la pérdida jerárquica. Las tres suites focales pasan en ambas configuraciones. Esto acredita la reproducción de las protecciones anteriores. No acredita la precisión exigida al generador futuro.

## Base y procedencia

Se comprobó el repositorio C:/DreamSDK2025/DreamSDK/home/54117/Interfaz_grafica_windows, rama Interfaz_grafica, upstream origin/Interfaz_grafica, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`. El índice no tenía cambios preparados. Se empleó safe.directory solo en cada invocación de Git. El [registro inicial](resultados7D3C_I/inicio.txt) conserva fecha, ruta y huellas de entradas, índice, estado y diferencias.

El [inventario basal](resultados7D3C_I/base.csv) incluye 303 archivos. Respecto de los 300 al cierre anterior se observaron tres rutas locales adicionales, AUDITORIA_NORMATIVA_7D3C.md, DECISIONES_FUNCIONALES_7B.md y RESOLUCIONES_COMPLEMENTARIAS_7D2.md. Se preservaron junto con las modificaciones anteriores de CMake y los documentos. La auditoría de raíz coincide con el adjunto. Se incluyó una copia normativa independiente en docs/7D3c para permitir reconstruir la entrega sin depender de ese archivo local. No se detectaron cambios inesperados de A-143 a A-145 ni colisión de A-146.

Se leyeron los seis documentos, las entregas de 7D.2, la investigación y ampliación de 7D.3a, los informes, matrices, inventarios y parches de implementación, corrección y cierre de 7D.3b. Se inspeccionaron el banco, src/grid, los consumidores, las pruebas, la jerarquía y CMake. Las seis huellas iniciales coincidieron con la [auditoría](docs/7D3c/AUDITORIA_NORMATIVA_7D3C.md) y el [cierre anterior](INFORME_CIERRE_7D3B.md). No se localizaron instrucciones AGENTS.md ni presets CMake en la raíz. No faltaron fuentes requeridas para las sondas.

## Documentación y límites normativos

[A-146](docs/TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) incorpora por referencia local [los 84 incisos íntegros](docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md), el texto aprobado de AN09, AC01–AC07 y las cinco puertas. El autor ratificó las 67 reconstrucciones C01–C05. C06 conserva 17 decisiones previamente aprobadas. Los estados históricos de los adjuntos no se reescribieron. Se preservan los bloques de A-145 sin restituir redacciones B inexistentes. La matriz normativa AN04 identifica 75 compatibilidades y nueve condiciones. La [matriz de código](MATRIZ_TRAZABILIDAD_7D3C_I.md) evalúa por separado qué respalda la implementación.

README y ROADMAP distinguen la autorización actual del estado histórico de CB04. ARCHITECTURE separa preparación, precisión y calificación de dependencias. PROJECT_FORMAT conserva la autoridad y el esquema. SCENE_MODEL precisa la pertenencia completa de Q, las fronteras, la altura y la continuidad. No hay cambios de versión, persistencia ni autorización de backend.

## Auditoría técnica

### Coordenadas y autoridad

[Grid.cpp](src/grid/Grid.cpp) resuelve el modo completo sin herencia por campo. Context compara por valores canónicos y versión, sin tolerancia. Index ordena i y j lexicográficamente. CellKey distingue propietario, índice y contexto, sin orden total propio ni verificación externa de UUID. El orden de vectores comprobado presupone contexto común. Los ejes cardinales son exactos, mientras que los demás usan seno y coseno. La igualdad angular no puede depender del resultado trigonométrico. El resto negativo no reversible impide obtener contexto incluso para entradas válidas.

project vigila residuos al llegar a un entero. locate aplica piso con extremo superior 2⁶³ exclusivo. Ninguno prueba todos los pisos ante error acumulado. center exige medio paso representable, suma sin residuo y comprobaciones de retorno. En un eje cardinal, una coordenada mundial requerida por este contrato puede ser irrepresentable aunque la posición matemática esté inequívocamente definida. La ausencia de valor no explica por sí sola la causa.

[Scene.h](src/scene/Scene.h) almacena posición, giro y escala de Transform en float y Point en double. [Scene.cpp](src/scene/Scene.cpp) forma localMatrix y multiplica matrices float desde el hijo hacia sus padres. En +10⁸ m el paso de float es 8 m. El hijo a 0,25 m se pierde en la composición antes de mapear un punto. Convertir esa matriz después no recupera el desplazamiento. La referencia de prueba parte de los mismos valores locales ya almacenados. No reconstruye una intención decimal previa.

Para una eventual preparación autorizada, el punto de partida será la definición confirmada Support con sus Cut y propietario. [Surfaces.cpp](src/editor/Surfaces.cpp) permite procedencias manual, face y bounds. La propuesta visual no confirmada no sustituye esa definición. En [Spatial.cpp](src/scene/Spatial.cpp), evaluated transforma por anchor y conserva ese identificador. Reaplicar evaluated sobre la salida puede duplicar la transformación. Conviene contrastar el marco explícito con la cadena necesaria antes de crear una vista mundial diferenciada. modelMatrix añade el desplazamiento de instancia, por lo que no debe aplicarse automáticamente a todo apoyo. frame comprueba escalas y validateShape evalúa contornos con tolerancias propias de autoría. No fijan criterios para decisiones tácticas.

### Evidencia y servicios

[Model.h](src/grid/Model.h) encapsula Input constante por valor, definición y WorldShape separados, plano, asociaciones, procedencia, revisiones y dependencias. No hay proceso de preparación ni demostración de que se incluyeron todos los apoyos. Property separa valores conocidos de cuatro estados sin valor. [checkEvidence](src/grid/Model.cpp) contrasta datos sintéticos aportados. El fallo de una comprobación general no permite borrar evidencia independiente.

| Hallazgo de lectura | Riesgo | Alternativa que deberá evaluarse y prueba propuesta |
|---|---|---|
| Full usa igualdad de áreas | Una frontera de hueco tangente puede dejar 100 % sin cubrir toda Q. | Separar prueba de pertenencia cerrada y área. Contrastar tangencia por vértice y tramo frente a separación positiva (AC04). |
| centralComponentArea no identifica pertenencias múltiples | Un centro en frontera compartida puede estar apoyado sin componente único. Dos componentes de igual área tampoco se distinguen por su medida. | Comparar representación explícita de multiplicidad con evidencia por componente. Probar contacto puntual en el centro y conservar una casilla (AC05). |
| Suma de componentes, cociente y s² usan igualdad double | Una diferencia de representación puede parecer contradicción. Redondear hasta el umbral puede cambiar la decisión. | Contrastar sumas en órdenes distintos, referencias exactas y cotas por propiedad con valores en el umbral y sus vecinos. |
| Para Valid se exigen área restringida, responsables y clasificación de restricción | Completar esos campos con ceros fingiría una evaluación reservada a d. | Delimitar evidencia necesaria por solicitud y comprobar un apoyo completo con restricciones sin evaluar. |
| Un control parcial no certifica alcance | La estructura puede ser coherente aunque falten candidatas o superficies. | Contrastar enumeración con oráculo independiente, presupuesto insuficiente y cancelación. Mantener publicación en e. |

[Contracts.h](src/grid/Contracts.h) expone nueve operaciones mediante variantes. [dispatch](src/grid/Contracts.cpp) comprueba condiciones declaradas, soporte, tipo de respuesta y cancelación. El tipo por sí solo no demuestra validez de la geometría. La captura de excepciones requiere contextualizar las causas originales antes de decidir el efecto geométrico. byteBudget no implica reserva controlada. inspectPublication deja el alcance sin verificar y bloquea la publicación productiva. Queries solo declara lectura. Los consumidores encontrados de en_grid son las tres pruebas y GridBench. El editor no genera cuadrícula ni aporta un proveedor geométrico.

## Resultados basales y discrepancias

- [Windows Release](PRUEBAS_7D3C_I.md) dio 3/3 en 0,05 s sin editor y 3/3 en 0,05 s con editor configurado. Las 25 comprobaciones de GridReviewTest pasaron en ambas corridas, incluidas H01–H07 locales. Las 17 regresiones generales no se ejecutaron en I.
- [188 filas](RESULTADOS_BASELINE_7D3C_I.csv) distinguen 120 centros, 12 ángulos, 14 observaciones de protecciones, seis de suites y 36 de transformación. De 120 centros, 84 coinciden con la referencia racional y 36 quedan sin evaluar. Se reprodujeron los seis recuentos históricos y los dos rechazos angulares. El vecino hacia cero de −1° también fue rechazado. Los rechazos no se cuentan como resultados geométricos correctos.
- En seis de ocho escenarios con referencia X exacta, Scene contradice la expectativa. El caso principal entrega 100000000 en vez de 100000000,25 m. El punto local añadido tras la matriz sí conserva 0,25. Double desde autoridad, referencia extendida y rebase de prueba coinciden en ocho. El caso de tres niveles rotados y escalados queda sin calificación exacta. No hubo divergencia con el síntoma histórico. La limitación continúa abierta.
- El aviso de WrapVulkanHeaders ausente no impidió configurar Qt ni compilar los destinos focales. No hay resultados de Dreamcast ni medidas nuevas de rendimiento. Los 496 bytes históricos no caracterizan el modelo corregido.

## Plan sujeto a revisión

1. **II, sin iniciar.** Tratar CB02 en P-162/P-164. Contrastar formulaciones locales, compuestas o con precisión ampliada usando la misma base. Exigir equivalencia de claves y orden, pruebas de índices límite, transformaciones ancladas, huecos y superficies independientes. Elevar cualquier migración, cambio semántico o de expectativa al autor.
2. **III, sin iniciar.** Calificar operaciones de Boost.Geometry 1.93.0, candidato principal provisional Windows, con referencias independientes, A09, contactos, fronteras y casos pertinentes H03/H04. Registrar versión, licencias, transitivas y operaciones no fiables. Presentar alternativas o bloqueo y esperar decisión expresa antes de IV.
3. **IV y V, sin iniciar.** Solo con autorizaciones futuras, evaluar generación en memoria, condiciones por política y alcance. V deberá verificar integralmente, medir fases y memoria permanente y temporal y ejecutar las 17 regresiones con timeout de import_model de 45 s. La publicación productiva, restricciones e interfaz corresponden a etapas distintas.

## Integridad y entrega

El [inventario](INVENTARIO_7D3C_I.md) y el [manifiesto](resultados7D3C_I/SHA256SUMS.txt) permiten verificar los documentos, [copias](COPIAS_REFERENCIA_CHATGPT_7D3C_I/), [experimento](experiments/7D3c_I_baseline/README.md), registros y [parche](cambios_7D3C_I.diff). La auditoría conserva las 217 reglas y A-143–A-145, índice, rama, HEAD, fuentes, CMake principal, pruebas y bancos previos. Solo se modificaron seis documentos preexistentes. Sin selección definitiva, dependencia nueva, commit ni push.

P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13 siguen abiertos. **I queda presentado al autor. No se inició II ni ninguna etapa posterior.**
