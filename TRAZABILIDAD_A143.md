# A-143 · Trazabilidad individual de 7D.2

[Registro normativo](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) · 136 reglas originales y 81 complementarias. Las 217 filas mantienen el orden de los documentos de origen. D corresponde a DECISIONES_TECNICAS_7D2.md y R a RESOLUCIONES_COMPLEMENTARIAS_7D2.md. El número tras D o R indica la línea del archivo leído. El sufijo de cada regla reproduce su ordinal, asignado por orden de viñeta para 7D-01 a 06. Los textos son los de las consolidaciones, sin certificar literalidad de conversaciones. Las aclaraciones y criterios no enumerados de D 60, 79, 101, 125, 151, 175, 178 y 180 se conservan en TD en la sección respectiva y no aumentan el recuento.

TD designa docs/TECHNICAL_DECISIONS.md. Cada enlace conduce a la sección que contiene la regla con el mismo identificador. La relación remite a una dependencia o control asociado. En la columna de refinamiento, el intervalo H indica el aspecto precisado y «precisa» identifica la familia de origen. Un guion indica que la obligación se conserva sin refinamiento directo. Cuando una regla combina varias obligaciones, la precisión solo rige para la parte afectada.

**Estados.** Registrada significa aprobada e incorporada. Pendiente se refiere al cumplimiento integral de A-143 en el producto, incluida la futura aplicación de restricciones de alcance y pruebas. No desconoce componentes de 7C ya disponibles. «Texto cotejado» acredita correspondencia documental con las fuentes. Ninguna fila acredita verificación funcional de 7D.

## 7D-01 · Configuración y herencia (A)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-01.01 · D 6|Configuración táctica general por proyecto; cada escena hereda el conjunto completo o posee una configuración propia completa. No hay herencia por campo.|[TD §7D-01](docs/TECHNICAL_DECISIONS.md#7d-01)|7D-10.08|H01-01–09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-01.02 · D 7|Las escenas nuevas heredan si existe configuración general. Al personalizar, copiar la configuración general como punto de partida; permitir restablecer la herencia.|[TD §7D-01](docs/TECHNICAL_DECISIONS.md#7d-01)|7D-10.09|H01-10–12|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-01.03 · D 8|Mostrar origen y valores efectivos, previsualizar impacto antes de confirmar. Independencia respecto de la guía de colocación.|[TD §7D-01](docs/TECHNICAL_DECISIONS.md#7d-01)|7D-11.17|H01-13,17–18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-01.04 · D 9|No imponer valores nuevos a proyectos anteriores automáticamente.|[TD §7D-01](docs/TECHNICAL_DECISIONS.md#7d-01)|7D-10.07|H01-15,19|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-02 · Coordenadas e índices (A)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-02.01 · D 12|Cuadrícula cuadrada común a todas las superficies de una escena, en plano horizontal X/Z; lado en metros, origen X/Z y rotación en grados; sin parámetro Y.|[TD §7D-02](docs/TECHNICAL_DECISIONS.md#7d-02)|7D-01.01|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-02.02 · D 13|Origen en esquina, índices enteros con signo mediante piso matemático; índices negativos válidos. Ángulo positivo de +X hacia +Z; normalizar ángulos equivalentes.|[TD §7D-02](docs/TECHNICAL_DECISIONS.md#7d-02)|7D-02.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-02.03 · D 14|Base u=(cos θ,sin θ), v=(-sin θ,cos θ); centro O+s[(i+0.5)u+(j+0.5)v]. Altura derivada de la superficie. La fórmula explicita la convención aprobada.|[TD §7D-02](docs/TECHNICAL_DECISIONS.md#7d-02)|7D-07.11|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-02.04 · D 15|Proyectos nuevos: lado 1 m, origen (0,0), rotación 0°. Modificables; no aplicar automáticamente a anteriores. Tamaño de casilla independiente del tamaño del personaje.|[TD §7D-02](docs/TECHNICAL_DECISIONS.md#7d-02)|7D-03.01|H01-02|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-02.05 · D 16|Verificar finitud, rango, representabilidad y recursos; no fijar extensión arbitraria. Cambios de origen, tamaño o rotación obligan a reevaluar referencias, sin remapeo silencioso.|[TD §7D-02](docs/TECHNICAL_DECISIONS.md#7d-02)|7D-08.07|H02-15|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-03 · Cobertura (A)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-03.01 · D 19|Tres políticas: cobertura completa, centro incluido, porcentaje mínimo. Predeterminada para proyectos nuevos: mínimo 75%, configurable.|[TD §7D-03](docs/TECHNICAL_DECISIONS.md#7d-03)|7D-01.01|H01-02|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-03.02 · D 20|Cobertura horizontal proyectada X/Z: intersección de casilla con superficie menos huecos, dividida por área horizontal de casilla. Exclusiones no restan apoyo.|[TD §7D-03](docs/TECHNICAL_DECISIONS.md#7d-03)|7D-06.01|H03-12,14 y H04-13–15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-03.03 · D 21|Umbral inclusivo; exigir área positiva incluso con mínimo 0%; contacto de área cero no genera casilla.|[TD §7D-03](docs/TECHNICAL_DECISIONS.md#7d-03)|7D-04.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-03.04 · D 22|Separar existencia, validez del centro y compatibilidad de utilización. Centro horizontal obligatorio, sin puntos alternativos; altura evaluada sobre la superficie.|[TD §7D-03](docs/TECHNICAL_DECISIONS.md#7d-03)|7D-05.04|H03-13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-03.05 · D 23|Inspeccionar candidatos descartados y sus causas. Tolerancias según 7D-07.|[TD §7D-03](docs/TECHNICAL_DECISIONS.md#7d-03)|7D-11.10|H03-17|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-04 · Bordes (B)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-04.01 · D 26|Borde exterior y vértices pertenecen al apoyo; borde y vértices de hueco pertenecen al hueco, sin apoyo; borde y vértices de exclusión pertenecen a región restringida.|[TD §7D-04](docs/TECHNICAL_DECISIONS.md#7d-04)|7D-06.02|H04-16|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-04.02 · D 27|Clasificación geométrica no equivale a compatibilidad de personaje. Ante incertidumbre intentar cálculo más robusto; si persiste, resultado indeterminado no utilizable tácticamente.|[TD §7D-04](docs/TECHNICAL_DECISIONS.md#7d-04)|7D-07.10|H03-10–11|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-04.03 · D 28|No corregir geometría ni fusionar o conectar superficies por coincidencia de bordes. Cada superficie se evalúa independientemente: dos apoyos de 50% no suman 100%; bajo política de centro pueden existir ambos si cumplen los requisitos.|[TD §7D-04](docs/TECHNICAL_DECISIONS.md#7d-04)|7D-05.03|H03-15|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-05 · Fragmentos (A)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-05.01 · D 31|Sumar áreas de todos los fragmentos de una misma superficie; conservar información de componentes y área del componente central cuando sea inequívoca.|[TD §7D-05](docs/TECHNICAL_DECISIONS.md#7d-05)|7D-03.02|H03-01–07,12|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-05.02 · D 32|Contacto exclusivamente puntual no constituye continuidad de área; costuras artificiales de triangulación no crean fragmentos.|[TD §7D-05](docs/TECHNICAL_DECISIONS.md#7d-05)|7D-07.01|H03-03–06|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-05.03 · D 33|Una casilla por superficie, índices y contexto; no crear casillas adicionales ni centros alternativos; no sumar superficies diferentes.|[TD §7D-05](docs/TECHNICAL_DECISIONS.md#7d-05)|7D-08.01|H03-15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-05.04 · D 34|Inspeccionar y diagnosticar fragmentación sin tratarla necesariamente como error. Una casilla puede existir por porcentaje y carecer de apoyo central. Compatibilidad de personaje posterior.|[TD §7D-05](docs/TECHNICAL_DECISIONS.md#7d-05)|7D-03.04|H03-13,16–17|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-06 · Exclusiones (C)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-06.01 · D 37|Exclusiones no reducen cobertura de apoyo ni eliminan identidad de casilla. Calcular área de apoyo afectada por la unión de exclusiones, sin doble conteo.|[TD §7D-06](docs/TECHNICAL_DECISIONS.md#7d-06)|7D-03.02|H04-10–15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-06.02 · D 38|Clasificar centro dentro o sobre borde de exclusión; una exclusión parcial que no alcanza el centro no bloquea automáticamente toda la casilla. Una exclusión aplicable que alcanza el centro restringe su uso.|[TD §7D-06](docs/TECHNICAL_DECISIONS.md#7d-06)|7D-04.01|H04-16,20|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-06.03 · D 39|Compatibilidad efectiva futura según dimensiones, patrón de ocupación, capacidades y restricciones del personaje; evaluar posición final y trayectoria.|[TD §7D-06](docs/TECHNICAL_DECISIONS.md#7d-06)|7D-12.20|H03-09,16|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-06.04 · D 40|Conservar referencias a exclusiones responsables; distinguir visualmente apoyo, huecos y restricciones parciales/completas. No desplazar centro.|[TD §7D-06](docs/TECHNICAL_DECISIONS.md#7d-06)|7D-11.13|H04-04–09,20–22|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-06.05 · D 41|En 7D calcular áreas, clasificación central, indicadores parciales y referencias; sin personajes, colisiones dinámicas, físicas ni movimiento. Sin perfil, indicar compatibilidad no evaluada, no transitabilidad universal.|[TD §7D-06](docs/TECHNICAL_DECISIONS.md#7d-06)|7D-11.22|H04-01–03,17–19,23–24|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-07 · Precisión y algoritmos (D)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-07.01 · D 44|Intersecciones poligonales capaces de identificar componentes, huecos y áreas.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-05.01|H03-01–07 y H04-10–15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.02 · D 45|Métodos especializados sencillos permitidos si equivalentes.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-07.15|H03-06|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.03 · D 46|Triangulación y recorte como posibles comprobaciones independientes.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-07.15|H03-06|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.04 · D 47|Muestreo aproximado no autoritativo.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-03.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.05 · D 48|Nuevos cálculos en doble precisión o método robusto equivalente.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-02.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.06 · D 49|Tolerancias diferenciadas posicionales, angulares, área, cobertura, intersección y altura.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-07.07|H03-08–10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.07 · D 50|Valores justificados con pruebas reproducibles.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-12.08|H03-18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.08 · D 51|Coordenadas locales de trabajo para reducir errores sin alterar geometría autoritativa.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-02.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.09 · D 52|No corregir automáticamente vértices, contornos o centros.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-04.02|H03-11|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.10 · D 53|Diagnosticar indeterminación e impedir utilización táctica.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-04.02|H03-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.11 · D 54|Altura central mediante plano mundial evaluado.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-02.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.12 · D 55|Reproducibilidad con entradas/configuraciones equivalentes.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-09.06|H03-12|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.13 · D 56|Independencia de Qt y OpenGL.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-12.04|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.14 · D 57|Evaluar dependencias externas antes de solicitar autorización para incorporarlas.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-12.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-07.15 · D 58|Verificar con casos analíticos, límite y comparaciones independientes.|[TD §7D-07](docs/TECHNICAL_DECISIONS.md#7d-07)|7D-12.08|H03-18 y H04-23|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-08 · Identidad y referencias (A)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-08.01 · D 63|Identidad contextual derivada: proyecto, escena, superficie, índices horizontales y contexto de cuadrícula.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-02.02|H02-02|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.02 · D 64|Sin UUID individual obligatorio.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.16|H02-17|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.03 · D 65|Configuración canónica verificable: lado, origen, rotación normalizada, política, umbral cuando aplica, versión semántica; huella opcional como acelerador, no autoridad.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-03.01|H02-06|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.04 · D 66|Separar versión semántica de versión interna del generador.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.12|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.05 · D 67|Separar identidad, existencia, compatibilidad y vigencia.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.10|H02-05,12–13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.06 · D 68|Conservar identidad cuando continuidad geométrica verificable.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-08.07|H02-06–11|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.07 · D 69|Reevaluar referencias ante cambios de geometría, altura, cobertura, restricciones o configuración.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.09|H02-03,09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.08 · D 70|Independencia de superficies incluso coincidentes espacialmente.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-04.03|H02-14|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.09 · D 71|Conservar referencias originales no resueltas/incompatibles y diagnósticos.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-10.15|H02-01–02,16|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.10 · D 72|Sin reasignación por proximidad, altura, nombre u orden.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-08.11|H02-14–15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.11 · D 73|Remapeo en duplicación solo con correspondencia verificable y autorizada.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-10.15|H02-14|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.12 · D 74|Deshacer/rehacer puede recuperar compatibilidad al restaurar condiciones.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.14|H02-08|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.13 · D 75|Diferir incompatibilidades funcionales durante edición si integridad conservada.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-08.14|H02-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.14 · D 76|Impedir operaciones que exijan referencias válidas no verificadas.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-07.10|H02-12–13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-08.15 · D 77|Futuras identidades compactas Dreamcast con correspondencia verificable, sin sustituir autoridad.|[TD §7D-08](docs/TECHNICAL_DECISIONS.md#7d-08)|7D-09.17|—|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-09 · Estructuras y regeneración (D)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-09.01 · D 82|Representación dispersa.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.02 · D 83|Vectores ordenados por superficie inicialmente.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.06|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.03 · D 84|Índice inverso horizontal para consultas multinivel, incorporación según necesidad.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-11.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.04 · D 85|Sin cantidad fija de apoyos por posición.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-08.08|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.05 · D 86|Evitar almacenar regiones vacías innecesariamente.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-12.11|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.06 · D 87|Orden reproducible de generación y consulta.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-07.12|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.07 · D 88|Regeneración completa inicial como referencia.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.08|H02-03|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.08 · D 89|Localizada posterior previa verificación de equivalencia.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.18|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.09 · D 90|Invalidación inmediata ante cambios confirmados.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-10.14|H04-19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.10 · D 91|Distinguir vigente, pendiente, fallido y desactualizado.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-08.05|H02-05|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.11 · D 92|Separar previsualización y estado confirmado.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-11.19|H02-04|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.12 · D 93|Descartar resultados correspondientes a entradas antiguas.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.09|H02-04–05|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.13 · D 94|Publicar registros e índices conjuntamente, sin incoherencia.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-09.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.14 · D 95|Reconstruir al deshacer, rehacer, reabrir o recuperar.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-08.12|H02-08,16|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.15 · D 96|Conservar definiciones y referencias autorales independientemente.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-10.15|H02-01,18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.16 · D 97|No guardar inicialmente casillas derivadas en documentos autoritativos.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-10.11|H02-17–18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.17 · D 98|Permitir representaciones optimizadas Dreamcast sin alterar contrato.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-08.15|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-09.18 · D 99|Justificar optimizaciones con mediciones reproducibles.|[TD §7D-09](docs/TECHNICAL_DECISIONS.md#7d-09)|7D-12.10|—|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-10 · Persistencia (B)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-10.01 · D 104|Evolución independiente de proyecto y escena.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.05|H01-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.02 · D 105|Proyecto v2 y escena v3 para datos autoritativos nuevos.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.12|H01-03–04|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.03 · D 106|Catálogo v1 sin cambios.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.01|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.04 · D 107|Lectura de proyecto v1 y escenas v1/v2.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.20|H01-08|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.05 · D 108|Coexistencia de versiones de escena.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.01|H01-08–09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.06 · D 109|Ausencia de configuración reconocible explícitamente.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-01.04|H01-06–07,14–16|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.07 · D 110|Valores predeterminados solo para proyectos nuevos, no impuestos a existentes.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-02.04|H01-02,19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.08 · D 111|Configuración general persistente en proyecto.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-01.01|H01-01,03|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.09 · D 112|Configuración propia completa persistente en escena.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-01.02|H01-05,11|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.10 · D 113|No duplicar configuración heredada.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-01.01|H01-08,12|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.11 · D 114|No actualizar documentos solo por generar datos derivados.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-09.16|H01-08,19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.12 · D 115|Autorización previa a actualizar documentos existentes.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.19|H01-18–19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.13 · D 116|Conservar versión anterior si escritura verificablemente compatible.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.18|H04-24|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.14 · D 117|Invalidar derivados de escenas afectadas.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-09.09|H01-13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.15 · D 118|Conservar referencias incompatibles y diagnósticos sin reasignación.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-08.09|H02-16,18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.16 · D 119|Reutilizar persistencia recuperable.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-12.07|H01-18|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.17 · D 120|Coordinar modificaciones relacionadas entre documentos.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-11.18|H02-19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.18 · D 121|Conservar datos desconocidos o bloquear escrituras con riesgo de pérdida.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.13|H04-24|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.19 · D 122|Sin conversiones descendentes ni eliminación automática de respaldos.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-10.12|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-10.20 · D 123|Verificar lectores anteriores, recuperación ante interrupciones y reconstrucción equivalente.|[TD §7D-10](docs/TECHNICAL_DECISIONS.md#7d-10)|7D-12.09|H04-24|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-11 · Herramientas visuales (C)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-11.01 · D 128|Visualización táctica en viewport principal.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.06|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.02 · D 129|Independencia de guía de colocación.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-01.03|H01-17|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.03 · D 130|Activar/ocultar ambas independientemente.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.02|H01-17|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.04 · D 131|Modo selección e inspección.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.12|H04-21|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.05 · D 132|Selección entre apoyos superpuestos.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-09.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.06 · D 133|Conservar vistas perspectiva y ortográficas.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.20|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.07 · D 134|Filtros por superficie, nivel y estado geométrico.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.10|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.08 · D 135|Mostrar/ocultar/aislar niveles sin consecuencias funcionales.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.07|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.09 · D 136|Visualizar centros obligatorios.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-03.04|H03-13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.10 · D 137|Distinguir aceptadas, descartadas, fragmentadas, restringidas, indeterminadas y pendientes.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-05.04|H03-17|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.11 · D 138|Símbolos y patrones además de colores.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.21|H04-21|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.12 · D 139|Propiedades calculadas de solo lectura.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-08.05|H03-17|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.13 · D 140|Navegación hacia definiciones responsables.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-06.04|H04-09,20|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.14 · D 141|Ventana especializada de configuración.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-01.03|H01-11|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.15 · D 142|Identificar herencia o configuración propia.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-01.01|H01-04,14|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.16 · D 143|Previsualizar antes de confirmar.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-09.11|H02-04|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.17 · D 144|Informar impacto sobre escenas y referencias.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-10.14|H01-13|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.18 · D 145|Deshacer/rehacer de modificaciones autoritativas según ámbito.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-10.17|H01-18, H02-19 y H04-22|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.19 · D 146|Separar resultados provisionales y confirmados.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-09.11|H02-04|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.20 · D 147|Conservar composición y dibujo existentes.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.06|H04-21|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.21 · D 148|Contraste adecuado, evitar conflictos de herramientas y atajos.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-11.11|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-11.22 · D 149|Sin movimiento, ocupación ni combate.|[TD §7D-11](docs/TECHNICAL_DECISIONS.md#7d-11)|7D-12.20|—|Registrada|Pendiente|Texto cotejado, función sin verificar|

## 7D-12 · Alcance y aceptación (C)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|7D-12.01 · D 154|Limitar a generación, representación, consulta, inspección y persistencia de cuadrícula multinivel.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.20|H04-01–09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.02 · D 155|Mantener 7D.3 modelo neutral/generación, 7D.4 editor visual/persistencia, 7D.5 integración/validación.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.03 · D 156|Verificar cada subetapa.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.19|H02-20|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.04 · D 157|Geometría independiente de Qt/OpenGL.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-07.13|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.05 · D 158|Implementar once decisiones anteriores sin alteración unilateral.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.01|H01–H04|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.06 · D 159|Persistencia antes de habilitar modificaciones autoritativas permanentes.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-10.12|H02-16,19|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.07 · D 160|Reutilizar recuperación existente.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-10.16|H04-22|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.08 · D 161|Pruebas analíticas y automatizadas.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-07.15|H03-18 y H04-23|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.09 · D 162|Regresiones de etapas anteriores.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-10.20|H04-24|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.10 · D 163|Medir generación, regeneración, consulta y visualización.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-09.18|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.11 · D 164|Medir memoria permanente y picos temporales.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-09.05|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.12 · D 165|Escenarios de distintas cantidades y complejidades.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.10|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.13 · D 166|Detectar configuraciones inválidas o inseguras.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-02.05|H01-14–15|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.14 · D 167|Cancelar operaciones costosas; no publicar resultados parciales como válidos.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-09.13|H02-05|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.15 · D 168|Sin límites definitivos de casillas, memoria o FPS sin evidencia.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-09.18|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.16 · D 169|Mantener posibilidad de representación optimizada Dreamcast.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-09.17|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.17 · D 170|Proyecto de ejemplo y portable.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.18|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.18 · D 171|Verificación manual antes de cierre.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.19|H04-21|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.19 · D 172|Documentar resultados, limitaciones, pendientes y trazabilidad.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-12.03|—|Registrada|Pendiente|Texto cotejado, función sin verificar|
|7D-12.20 · D 173|Sin movimiento, conexiones funcionales, ocupación dinámica, combate ni exportación definitiva Dreamcast.|[TD §7D-12](docs/TECHNICAL_DECISIONS.md#7d-12)|7D-11.22|H03-16|Registrada|Pendiente|Texto cotejado, función sin verificar|

## H01 · Ausencia de configuración general y comportamiento de la herencia (B)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|H01-01 · R 11|La configuración táctica general del proyecto será opcional.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.08|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-02 · R 12|Los proyectos nuevos tendrán inicialmente la configuración predeterminada aprobada en 7D-02 y 7D-03.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-02.04|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-03 · R 13|El formato proyecto v2 admitirá la ausencia explícita de configuración general.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.06|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-04 · R 14|Las escenas v3 podrán declarar tres modos: sin configuración, heredada o propia.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-01.01|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-05 · R 15|La configuración propia deberá contener todos los parámetros necesarios.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.09|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-06 · R 16|Una escena heredada sin configuración general permanecerá en estado de herencia sin resolver y no generará casillas.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.10|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-07 · R 17|Una escena explícitamente sin configuración no generará casillas aunque el proyecto disponga de configuración general.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.06|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-08 · R 18|Las escenas antiguas v1 y v2 se interpretarán como implícitamente heredadas, sin necesidad de modificar sus documentos.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.04|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-09 · R 19|Una escena v3 con configuración propia podrá coexistir con un proyecto v1.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.01|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-10 · R 20|Las escenas nuevas utilizarán inicialmente el modo heredado.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-01.02|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-11 · R 21|Cuando no exista una configuración general que copiar, el usuario podrá introducir manualmente una configuración propia completa.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-01.02|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-12 · R 22|Restablecer la herencia no creará automáticamente una configuración general.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-01.02|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-13 · R 23|Eliminar la configuración general requerirá analizar previamente el impacto sobre las escenas dependientes y sus referencias.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-11.17|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-14 · R 24|Una escena v3 sin declaración de modo se considerará incompleta, no una escena deliberadamente desactivada.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.06|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-15 · R 25|Los datos inválidos o incompletos no serán reemplazados silenciosamente por los valores predeterminados.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-12.13|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-16 · R 26|La ausencia de configuración táctica no eliminará superficies, huecos, exclusiones ni otras definiciones espaciales.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-09.15|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-17 · R 27|La visualización de la cuadrícula seguirá siendo independiente de su configuración.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-11.03|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-18 · R 28|Los cambios de modo deberán ser explícitos, reversibles, diagnosticables y persistidos mediante los mecanismos recuperables aprobados.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-11.18|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H01-19 · R 29|No se introducirán configuraciones, migraciones ni escrituras automáticas al abrir proyectos anteriores.|[TD §H01](docs/TECHNICAL_DECISIONS.md#h01)|7D-10.12|Precisa 7D-01 y 7D-10|Registrada|Pendiente|Texto cotejado, función sin verificar|

## H02 · Continuidad de identidad de casillas que desaparecen y reaparecen (C)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|H02-01 · R 35|La desaparición de una casilla derivada no eliminará automáticamente sus referencias persistentes.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.09|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-02 · R 36|Se conservará la identidad contextual original de cada referencia.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.01|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-03 · R 37|La regeneración no constituirá por sí misma una pérdida de continuidad.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-09.07|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-04 · R 38|Las previsualizaciones y los resultados provisionales no modificarán las referencias autoritativas.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-09.11|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-05 · R 39|Una desaparición confirmada deberá distinguirse de una regeneración pendiente, fallida o indeterminada.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-09.10|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-06 · R 40|La coincidencia de identidad contextual será necesaria, pero no siempre suficiente, para recuperar automáticamente una referencia.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.03|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-07 · R 41|La recuperación automática requerirá evidencia verificable de continuidad.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.06|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-08 · R 42|Deshacer, rehacer y restaurar estados verificables podrán restablecer esa continuidad.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.12|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-09 · R 43|Una edición ordinaria también podrá recuperar referencias automáticamente cuando la continuidad pueda demostrarse.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.07|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-10 · R 44|Cuando la evidencia sea insuficiente, la referencia permanecerá pendiente de revisión.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.13|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-11 · R 45|El usuario podrá confirmar explícitamente la recuperación de una referencia a la misma identidad contextual.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.10|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-12 · R 46|La recuperación de identidad será independiente de la evaluación de compatibilidad funcional.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.05|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-13 · R 47|Una referencia recuperada podrá permanecer funcionalmente incompatible.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.14|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-14 · R 48|Una superficie nueva no heredará las referencias de otra superficie por coincidencia geométrica.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.08|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-15 · R 49|Los cambios de contexto no provocarán reasignaciones silenciosas.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.10|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-16 · R 50|Se conservará la evidencia necesaria para verificar la continuidad después de guardar, cerrar y reabrir el proyecto.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-10.15|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-17 · R 51|No será obligatorio convertir cada casilla derivada en un recurso persistente ni asignarle un UUID individual.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-08.02|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-18 · R 52|No será obligatorio mantener un historial permanente de todas las casillas generadas; deberá conservarse la información necesaria para las referencias autoritativas afectadas.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-09.16|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-19 · R 53|Las confirmaciones explícitas serán reversibles y estarán sujetas a los mecanismos de persistencia y recuperación correspondientes.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-11.18|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H02-20 · R 54|Los mecanismos concretos de representación de evidencia y verificación de continuidad deberán diseñarse y probarse durante las subetapas posteriores.|[TD §H02](docs/TECHNICAL_DECISIONS.md#h02)|7D-10.20|Precisa 7D-08 y 7D-09|Registrada|Pendiente|Texto cotejado, función sin verificar|

## H03 · Componentes conectados mediante contactos lineales (B)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|H03-01 · R 60|Los componentes de apoyo se determinarán a partir de la geometría resultante de la intersección entre la casilla y una superficie, descontando sus huecos.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-03.02|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-02 · R 61|La continuidad de componentes se basará en la continuidad bidimensional del área de apoyo.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-05.01|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-03 · R 62|Los contactos exclusivamente puntuales no fusionarán componentes.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-05.02|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-04 · R 63|Las conexiones exclusivamente lineales y sin anchura tampoco fusionarán componentes.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-05.02|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-05 · R 64|Los bordes compartidos entre regiones cuya unión forme un área continua no constituirán necesariamente una discontinuidad.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.01|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-06 · R 65|Las divisiones artificiales introducidas por triangulación, recorte u otros algoritmos no generarán fragmentos ficticios.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.03|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-07 · R 66|Las conexiones con anchura positiva verificable podrán establecer continuidad geométrica.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-05.01|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-08 · R 67|No se establecerá durante 7D una anchura mínima funcional para considerar conectados dos fragmentos.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-12.20|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-09 · R 68|Las tolerancias numéricas no sustituirán los futuros requisitos de dimensiones, ocupación o movimiento de personajes.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.06|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-10 · R 69|Cuando no pueda determinarse la continuidad de manera fiable, se conservará y diagnosticará la incertidumbre.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.10|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-11 · R 70|No se modificarán automáticamente los contornos para resolver discontinuidades o problemas numéricos.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.09|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-12 · R 71|La cobertura total seguirá calculándose mediante la suma de las áreas de apoyo de los componentes de una misma superficie, sin duplicaciones.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-03.02|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-13 · R 72|La clasificación del centro seguirá siendo independiente de la cantidad de componentes.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-03.04|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-14 · R 73|Las exclusiones no modificarán la fragmentación del apoyo geométrico, aunque puedan dividir posteriormente las regiones utilizables por un personaje.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-06.01|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-15 · R 74|La coincidencia de regiones pertenecientes a superficies diferentes no fusionará sus componentes ni sus casillas.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-04.03|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-16 · R 75|La continuidad geométrica dentro de una casilla no implicará automáticamente transitabilidad ni conectividad funcional.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-06.03|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-17 · R 76|El inspector permitirá identificar la cantidad de componentes y los resultados indeterminados.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-11.12|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H03-18 · R 77|Las pruebas automatizadas deberán incluir contactos puntuales, conexiones lineales, bordes compartidos, costuras artificiales, corredores estrechos y casos numéricamente indeterminados.|[TD §H03](docs/TECHNICAL_DECISIONS.md#h03)|7D-07.15|Precisa 7D-04/05/07|Registrada|Pendiente|Texto cotejado, función sin verificar|

## H04 · Autoría de exclusiones superpuestas (B)

|Origen|Requisito|Destino|Relación|Refinamiento|Documentación|Implementación|Verificación|
|---|---|---|---|---|---|---|---|
|H04-01 · R 83|El editor permitirá crear exclusiones geométricamente superpuestas.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-02 · R 84|Se admitirán contactos puntuales y lineales entre exclusiones.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-04.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-03 · R 85|Se admitirán exclusiones parcialmente superpuestas, anidadas y completamente coincidentes.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-04 · R 86|Cada exclusión conservará su UUID e identidad independiente.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.04|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-05 · R 87|Cada exclusión conservará su geometría autoritativa.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-09.15|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-06 · R 88|Se conservarán sus asociaciones individuales con entidades y superficies.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.04|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-07 · R 89|La coincidencia geométrica no implicará equivalencia de identidad.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-08.08|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-08 · R 90|No se fusionarán automáticamente las definiciones autoritativas.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-09.15|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-09 · R 91|Las exclusiones podrán modificarse, eliminarse, duplicarse y seleccionarse individualmente.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-11.13|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-10 · R 92|El generador calculará la unión geométrica de las exclusiones aplicables.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-11 · R 93|Las áreas superpuestas no se contabilizarán varias veces.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-12 · R 94|La unión geométrica será una representación derivada y regenerable.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-09.16|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-13 · R 95|Las exclusiones no reducirán la cobertura de apoyo utilizada para generar casillas.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-03.02|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-14 · R 96|Se permitirá la coincidencia parcial o completa entre exclusiones y huecos.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-04.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-15 · R 97|El área restringida se calculará únicamente sobre el apoyo geométrico existente.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-16 · R 98|La clasificación de huecos y exclusiones conservará las reglas de bordes aprobadas.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-04.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-17 · R 99|Las restricciones actuales de validez individual de los contornos permanecerán vigentes.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-07.09|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-18 · R 100|No se ampliarán automáticamente las reglas de autoría de huecos superpuestos ni de regiones exteriores a la superficie.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-12.01|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-19 · R 101|Las modificaciones confirmadas invalidarán los resultados derivados correspondientes.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-09.09|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-20 · R 102|Se conservará la información sobre las exclusiones responsables de cada restricción.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-06.04|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-21 · R 103|Las herramientas visuales permitirán distinguir y seleccionar exclusiones coincidentes.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-11.13|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-22 · R 104|Las modificaciones estarán integradas con deshacer, rehacer y persistencia recuperable.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-11.18|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-23 · R 105|Las pruebas verificarán superposiciones dobles y múltiples, contactos, anidamientos, coincidencias completas e interacciones con huecos.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-07.15|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
|H04-24 · R 106|La ampliación del validador deberá preservar la lectura de escenas anteriores y evitar que lectores antiguos puedan escribir configuraciones nuevas de manera insegura.|[TD §H04](docs/TECHNICAL_DECISIONS.md#h04)|7D-10.20|Precisa 7D-06/07|Registrada|Pendiente|Texto cotejado, función sin verificar|
