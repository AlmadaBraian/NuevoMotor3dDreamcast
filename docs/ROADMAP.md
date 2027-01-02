# Hoja de ruta de definición y desarrollo

## Hitos funcionales del editor

1. Movimiento integrado. Aceptado en `3e978d5`, con representación 3D y selección por malla en `cc57f73`.
2. Playtest. Aceptado tras 16 comprobaciones manuales. **Ejecutar juego** (F5) usa la escena actual sin guardarla, con pausa, reanudación, reinicio y detención. El estado de juego se descarta. El alcance excluye exportación, emulación, partidas, combate, animaciones, físicas y cámaras nuevas.

Se conservan los contratos y pendientes de las etapas técnicas.

## Plan técnico

A-60–A-86, A-88–A-92 y A-93–A-134 fijan identidad, referencias, resolución, capacidades operativas, validación, ciclo de vida/consistencia/recuperación conceptual, contratos de importación y reglas funcionales de gameplay para vulnerabilidades, habilidades, aprendizaje/dominio, tiendas, automatismos, IA, misiones, eventos, scripting, novela visual y diálogos. A-87 no es una decisión independiente; su contenido queda absorbido por A-80 y A-92. Esta hoja ordena el trabajo futuro. No autoriza ni inicia implementación. Las etapas siguientes desarrollan aspectos pendientes sin reabrir decisiones aprobadas.

[A-135](PROJECT_FORMAT.md#interfaces-de-usuario-menús-y-hud-a-135) agrega el diseño funcional de interfaces, menús y HUD. Los [pendientes P-123 a P-133](TECHNICAL_DECISIONS.md#aspectos-pendientes) se distribuyen en las etapas existentes. Los casos que siguen son verificaciones futuras.

[A-136](PROJECT_FORMAT.md#sistema-de-controles-y-dispositivos-de-entrada-a-136) incorpora el diseño funcional de controles y dispositivos de entrada. Los [pendientes P-134 a P-142](TECHNICAL_DECISIONS.md#aspectos-pendientes) se distribuyen entre investigación, contratos, pruebas aisladas, autoría y verificación en destino. Los [antecedentes de entrada](ARCHITECTURE.md#12-antecedentes-de-controles-y-dispositivos-de-entrada) orientan las pruebas futuras.

[A-137](PROJECT_FORMAT.md#sistema-de-audio-a-137) incorpora el diseño funcional del audio. Los [pendientes P-143 a P-153](TECHNICAL_DECISIONS.md#aspectos-pendientes) abarcan contratos, autoría y pruebas. La [investigación de diciembre de 2026](ARCHITECTURE.md#13-antecedentes-e-investigación-de-audio) ya aporta inspección, enlaces y ejecución parcial en emulación. Las pruebas descritas a continuación son trabajo futuro.

La composición visual de escenarios 3D mediante assets reutilizables es un requisito funcional de autoría. El flujo de catálogo/importación, creación de instancias, colocación/organización en escenas y edición de composición debe considerarse en las etapas de contrato y herramientas, según el contrato de A-138 y sin fijar las herramientas definitivas. El antecedente de composición fue informado por el usuario. La [revisión estática de Motor_rpg_3d](ARCHITECTURE.md#9-antecedentes-del-prototipo) acota los hallazgos de eventos y movimiento a la revisión citada.

## Persistencia del prototipo de Windows

**La serie del prototipo y las etapas arquitectónicas 0 a 7 tienen numeraciones independientes.** El [prototipo de Windows](../PROTOTIPO.md) llegó en su etapa 5 a la importación estática en memoria. La investigación 6A concluyó y la etapa 6B consolidó [A-138](TECHNICAL_DECISIONS.md#a-138--sistema-de-persistencia-de-proyectos-y-catálogos). El prototipo ya cuenta con persistencia y pruebas locales hasta 6E. La [etapa 6 general](#etapa-6--runtime-y-exportación-dreamcast) trata el runtime y la exportación a Dreamcast. El avance del prototipo no acredita la salida de ninguna etapa general.

Los criterios originales se conservan para contrastarlos con los resultados de alcance limitado del [contrato de persistencia](PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138).

| Entrega en Windows | Evidencia disponible | Límite |
|---|---|---|
| [6C](../INFORME_ETAPA6C.md) | Proyectos, catálogos, originales y reconstrucción de modelos estáticos. Revisión 1 con 8/8 suites. | El guardado de composición llegó en 6D. |
| [6D](../INFORME_ETAPA6D.md) | Escenas, historial de sesión, referencias y reapertura. 10/10 suites. | Una composición activa. Las revisiones previas se acumulan. |
| [6E](../INFORME_ETAPA6E.md) | 13/13 suites, 126 interrupciones en operaciones, seis adicionales durante recuperación, cinco defectos corregidos y mediciones locales. | Sin corte eléctrico físico, garantía distribuida ni validación en consola. Disco lleno y determinados errores de permisos se simularon. |

### Etapa 6C — Proyectos y catálogos

- Crear y abrir proyectos con un modelo neutral y un catálogo autoritativo independiente del viewport. Crear, vincular y resolver catálogos internos y externos, verificar el UUID esperado y gestionar por separado lectura y exclusividad de escritura (PE-01, PE-02, PE-04 y PE-09).
- Incorporar el catálogo básico de solo lectura y las cuatro primitivas. Persistir los recursos del perfil estático de la etapa 5 con sus originales, dependencias, identidades de nodos y subrecursos, materiales generados y correspondencias. Separar importación nueva, reapertura y regeneración de caché (PE-03, PE-05 y PE-06).
- Desde la primera operación persistente, aplicar compatibilidad y preservación de datos, guardado manual seguro, journal previo, staging, validación, publicación coordinada, verificación y recuperación mínima. Rechazar planes que no permitan recuperar el conjunto (PE-08 a PE-10).

**Criterio de salida propuesto.** Sin iniciar el viewport, reabrir un proyecto con dos catálogos, uno de solo lectura. Verificar las identidades y correspondencias del modelo de prueba `Faro.gltf` con `Faro.bin` y `Mosaico.png`, también al reconstruir una caché prescindible. Comprobar que un segundo escritor no publica, que un lector no modifica los datos y que una interrupción permite completar, revertir o conservar evidencia y bloquear escrituras sin declarar éxito.

### Etapa 6D — Escenas

- Sobre la base recuperable de 6C, crear, guardar y reabrir [escenas independientes](SCENE_MODEL.md#persistencia-de-escenas) con entidades, jerarquías, transformaciones y referencias calificadas (PE-01, PE-06 y PE-08).
- Representar instancias explícitas de jerarquías importadas y conservar referencias no resueltas. Detectar cambios sin guardar por documento y persistir ocultación y bloqueo sin incorporar preferencias personales al contenido compartido (PE-07).

**Criterio de salida propuesto.** Comparar antes y después de reabrir una composición con varias instancias de una definición compartida. Verificar UUID en todo el proyecto, relaciones, valores locales, contribución de raíz, estado independiente y metadatos. Repetir con un catálogo ausente y comprobar que las referencias sobreviven. Mover la cámara de edición no debe marcar cambios. Bloquear una entidad sí debe hacerlo.

### Etapa 6E — Integridad y recuperación

La campaña amplió la recuperación de 6C y 6D. Los criterios de PE-03 a PE-10 se contrastan con las muestras y limitaciones del informe 6E.

| Escenario | Qué comprobar |
|---|---|
| Inyectar fallos durante el registro, preparación, validación, publicación, verificación y limpieza | Al reiniciar, completar o revertir solo con evidencia suficiente. Si el estado es ambiguo, preservar la información, bloquear las escrituras afectadas y evitar un falso éxito. Incluir varias autoridades. |
| Archivos truncados o dañados, disco lleno y permisos insuficientes | Aislar daños, mantener recuperable el estado anterior y diagnosticar qué operaciones siguen disponibles. |
| Lectores concurrentes, dos escritores, bloqueo pendiente y modificación externa antes de publicar | Verificar exclusividad y precondiciones sin sobrescribir ni fusionar cambios externos. |
| Catálogo ausente, UUID inesperado o duplicado, copias divergentes, original alterado y generador incompatible | Conservar vínculos y referencias sin sustituciones automáticas ni actualización silenciosa. |
| Versiones futuras, claves duplicadas e información desconocida anidada | Detectar ambigüedad, preservar lo desconocido o bloquear operaciones con riesgo de pérdida. Verificar lectura segura y ausencia de migración al abrir. |
| Proyectos y catálogos de tamaño creciente | Medir tiempos de apertura, guardado, verificación y recuperación, memoria y espacio temporal. Registrar volumen de datos y condiciones sin fijar umbrales anticipados. |

**Criterio de salida propuesto.** Documentar para cada prueba el estado inicial, fallo, evidencia disponible, resultado verificado y operaciones bloqueadas. Registrar las limitaciones de recuperación y las mediciones de escalabilidad.

## Sistema espacial del prototipo de Windows

La serie 7A–7G desarrolla [A-139](TECHNICAL_DECISIONS.md#a-139--sistema-espacial-transitabilidad-y-movimiento) en el prototipo. La [etapa 7 arquitectónica](#etapa-7--animación-esquelética) continúa dedicada a animación esquelética. [7B-40](PROJECT_FORMAT.md#7b-40--verificación-y-aceptación) exige distinguir aprobación, documentación, implementación y verificación por entorno.

**7A concluida y 7B consolidada documentalmente. 7C y 7C.1 implementadas y aceptadas funcionalmente por el autor en Windows.** A-143 delimita 7D. Las propuestas de 7E a 7G y la ejecución de cada entrega requieren aprobación. No obligan a implementar las 40 decisiones en esta serie ni incluyen por defecto combate completo, IA, animación, físicas o exportación definitiva.

### 7A — Investigación y auditoría histórica

- **Entrada** — Prototipo hasta 6E, contratos vigentes y repositorios históricos disponibles para consulta.
- **Salida** — Identificar la limitación multialtura, contrastar alternativas, inventariar capacidades del editor y registrar riesgos, casos A–L y cuestiones para decisión. El informe 7A concluyó la investigación estática. La [auditoría complementaria](ARCHITECTURE.md#14-antecedentes-espaciales-y-de-combate) añadió después evidencia aislada de despliegue y combate.

### 7B — Definición y consolidación documental

- **Entrada** — Investigación 7A y, para consolidar, formulaciones ratificadas, auditoría de consistencia y contratos anteriores.
- **Salida** — [Especificación de 40 decisiones](PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139), trazabilidad individual en el registro y el informe, integración en los seis documentos y separación de propuestas técnicas. El cierre documental registra A-140 a A-142 tras la aprobación del autor. Esta salida no acredita ejecución.

### 7C — Editor de superficies transitables

- **Entrada** — Los [tres contratos mínimos](TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c) están aprobados. El autor autorizó el [plan](../PLAN_ETAPA7C.md) con [7C-01 a 7C-06](PROJECT_FORMAT.md#decisiones-de-autoría-7c). El plan original numeró sus cuatro incrementos internos del 7C.1 al 7C.4. La entrega posterior denominada 7C.1 corresponde a la mejora de edición visual. Ver [resultados y límites](../INFORME_ETAPA7C.md). La implementación de 7D sigue pendiente. P-161 a P-163 siguen parcialmente abiertos.
- **Criterios de salida de 7C** — Crear, seleccionar y editar apoyos manuales y generados desde el inspector, niveles, huecos y exclusiones. Comprobar tres pisos superpuestos, cotas negativas y positivas, inclinación, escala, padres, independencia entre instancias y rechazo de degeneraciones. Verificar sin viewport y con editor la identidad, copia, historial, reapertura y recuperación sin sobrescribir extensiones. Comprobar UUID únicos entre escenas (A-140), conservación global al reasociar (A-141), coexistencia v1/v2, actualización autorizada recuperable y rechazo seguro por el editor anterior (A-142). Diferir plantillas avanzadas (P-169), análisis complejo de mallas y transporte.
- **Cierre de 7C y 7C.1** — El autor confirmó 14/14 pruebas manuales satisfactorias de la [entrega visual](../INFORME_ETAPA7C1.md) y aceptó ambas entregas. El [informe de cierre](../INFORME_CIERRE_ETAPA7C.md) registra 17/17 suites Release satisfactorias en una sola ejecución.
- **Mejora futura sin etapa asignada** — [P-172](TECHNICAL_DECISIONS.md#edición-futura-de-superficies-completas) recoge la solicitud de cambiar la posición y altura de una superficie completa. Pendiente de definición y autorización.

### 7D — Cuadrícula táctica multinivel

Numeración del prototipo de Windows, independiente de la organización general de esta hoja de ruta. La [investigación 7D.1](../INFORME_ETAPA7D1.md) precedió a las doce decisiones técnicas aprobadas de 7D.2. La auditoría formal de consistencia terminó. H01–H04 resolvieron contractualmente las cuatro ambigüedades y se incorporaron con las decisiones a [A-143](TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel). **El autor aprobó el cierre documental de 7D.2 y A-143 con sus 217 reglas. Implementación funcional pendiente.**

Se parte de la autoría aceptada de 7C y 7C.1. El alcance comprende generación, representación, consulta, inspección y persistencia de la cuadrícula. La propuesta previa incluía diagonales, esquinas, costo, huellas, giros, desniveles y permisos de paso. Se conservan sus decisiones funcionales y P-165 fuera de esta entrega. No incluye movimiento, rutas, conexiones funcionales, ocupación dinámica, reservas, combate, plataformas en ejecución, físicas, P-172 ni exportación definitiva.

#### 7D.3 — Modelo neutral y generación

Se conserva la subdivisión aprobada de 7D.3a a 7D.3f. **7D.3a — Evaluación experimental de algoritmos geométricos queda formalmente cerrada.** El autor aceptó los tres componentes del trabajo (CF01–CF04, [A-144](TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a)).

1. [Investigación original](../INFORME_ETAPA7D3A.md) en banco aislado con 151 casos, métodos propios, cuatro bibliotecas y controles racionales.
2. [Ampliación experimental](../INFORME_AMPLIACION_7D3A.md) completada con 50 fixtures, 56 evaluaciones por superficie, sondas de incertidumbre y nueve escenarios de transformación. G01–G05 conservan los contratos y delimitan la evidencia.
3. [Verificación complementaria](../INFORME_REGRESION_7D3A.md) con antecedente final Release de 17/17 en 253,29 s. P-174 permanece abierto y no bloquea el cierre. Mantener `import_model` en regresiones con 45 s.

**7D.3b — Fundamentos del modelo neutral, formalmente cerrada.** El autor aceptó la implementación y la revisión correctiva mediante [CB01–CB04](TECHNICAL_DECISIONS.md#cierre-formal-de-7d3b). Las pruebas acreditan fundamentos y contratos aislados. La generación real y los servicios completos siguen pendientes. [Trazabilidad del cierre](../MATRIZ_TRAZABILIDAD_CIERRE_7D3B.md).

**7D.3c — Diseño aprobado.** [A-146](TECHNICAL_DECISIONS.md#a-146--diseño-de-la-generación-geométrica-de-la-cuadrícula-táctica-multinivel-7d3c) establece cinco incrementos con [condiciones de aceptación](TECHNICAL_DECISIONS.md#puertas-aprobadas-y-condiciones-de-avance). El autor aceptó I y su auditoría independiente. El autor [autorizó II](AUTHORISATIONS.md). La [entrega de C01–C02](../INFORME_ETAPA7D3C_II.md) está en revisión. III–V siguen sin autorización. Cada avance exige revisión y autorización independientes.

- I consolida el diseño, audita contratos y reproduce CB02, las siete protecciones y la pérdida jerárquica. [Entrega para revisión](../INFORME_ETAPA7D3C_I.md).
- II presenta precisión y preparación de geometría para revisión. La evidencia sobre CB02 no cierra P-162 ni P-164 ni habilita generación productiva.
- III calificará operaciones y alternativas en un banco aislado, con evidencia de fiabilidad, costos y licencias. El autor deberá decidir el alcance de incorporación antes de IV.
- IV queda reservado al generador en memoria con tecnología autorizada, sin publicación ni consultas funcionales.
- V verificará el alcance c, incluidas mediciones y 17 regresiones Release. El cierre requiere aprobación posterior del autor.

7D.3d–7D.3f, 7D.4 y 7D.5 permanecen sin iniciar ni autorizar.

- 7D.3d comprende unión de exclusiones y restricciones.
- 7D.3e comprende consultas funcionales, invalidación, regeneración y continuidad.
- 7D.3f comprende verificación integral y rendimiento geométrico.

El backend, las tolerancias, la precisión productiva y la arquitectura definitiva del generador siguen abiertos.

Alcance previsto del conjunto de 7D.3. Resolver configuración e identidad contextual, altura mundial, cobertura proyectada, componentes, unión de restricciones, consultas multinivel, regeneración e invalidación. Verificar con pruebas unitarias, oráculos analíticos, casos límite y comparaciones independientes, sin Qt ni OpenGL. Medir la precisión heredada y justificar las tolerancias. Probar continuidad de referencias, deshacer y rehacer sobre estados en memoria, cancelación y descarte de resultados obsoletos.

Puede comenzar con entradas y resultados en memoria. Toda estructura de autoría introducida para uso persistente deberá contar con [almacenamiento recuperable](PROJECT_FORMAT.md#persistencia-táctica-de-a-143) desde su incorporación, antes de habilitar modificaciones permanentes. Si se necesita antes de 7D.4, adelantar el soporte correspondiente o mantener la entrada aislada en memoria.

#### 7D.4 — Editor visual y persistencia

Ampliar lectores, escritores y validador de regiones. Verificar evolución autorizada, lectores anteriores, respaldo y recuperación antes de permitir edición permanente. Resolver coordinación entre documentos e historial conjunto H13. Integrar visualización independiente de la guía, selección multinivel, filtros, inspector de solo lectura, configuración, previsualización e impacto sobre referencias y escenas cerradas. Adaptar las herramientas de 7C.1 a exclusiones independientes coincidentes. Comprobar integración, reversibilidad y reapertura.

#### 7D.5 — Integración y validación

Ejecutar la [matriz de aceptación](TECHNICAL_DECISIONS.md#7d-12) y las verificaciones de H03 y H04. Incluir regresiones, compatibilidad, interrupciones y recuperación, escenarios de complejidad y escala variables, mediciones de tiempo y memoria estable y temporal. Documentar hardware, compilación, método, resultados, limitaciones y trazabilidad. Preparar proyecto de ejemplo y distribución portable, comprobar instalación y uso manual y someter el conjunto al autor. Cada subetapa exige verificación propia. Ninguna queda autorizada por este registro.

### 7E — Conexiones y transiciones

- **Entrada** — Apoyos y casillas verificables, extremos y reglas de continuidad delimitados (P-166 y P-104). Recuperar o ratificar los puntos y resultados de interrupción antes de probar transiciones que dependan de ellos (P-79).
- **Salida propuesta** — Contrastar suelo, rampa y escalera con salto, escalada y caída explícitos. Verificar sentidos, accesos, destinos alternativos, puerta dinámica y restricciones de volumen durante el recorrido. Distinguir un traslado directo. Reabrir tras excluir un sentido automático y comprobar que no reaparece. Precisar transporte y reservas con P-167.

### 7F — Prototipo de exploración libre y movimiento táctico

- **Entrada** — Conexiones validadas, perfiles de prueba y reglas aplicables a concurrencia, transporte y preparación delimitadas (P-167, P-168 y P-170).
- **Salida propuesta** — En simulación aislada, cruzar sobre y bajo el mismo puente, cambiar de modalidad conservando entidades y apoyos, coordinar reservas y resolver un bloqueo sin ocupación parcial. Probar transporte con pérdida y recuperación de centro y una formación imposible dentro del alcance autorizado. Contrastar previsión y ejecución. Reiniciar y cerrar sin modificar escena ni partida. El encuentro de producción y su continuidad completa quedan para integración posterior.

### 7G — Integración, validación y rendimiento

- **Entrada** — Subconjuntos implementados identificados por decisión, escenarios reproducibles y base de regresión de 6E. Definir mediciones y correspondencias que puedan comprobarse (P-170 y P-171).
- **Salida propuesta** — Registrar cobertura y faltantes de los casos A–L de 7A, además de criaturas grandes, plataformas, despliegue y estado dinámico persistente. Verificar historial, referencias, apertura en otro proceso, desconocidos, concurrencia, interrupciones, recuperación y regresión de las 13 suites de base. Medir tiempos, memoria, picos y volumen permanente y derivado. Documentar herramientas, versiones, entorno, resultados y límites por caso.
- **Destino** — Cuando haya representación exportable, comparar equivalencia y verificar el paquete. Registrar por separado lo pendiente de la [etapa general 6](#etapa-6--runtime-y-exportación-dreamcast), las pruebas en Flycast y las de consola real. Una medición del editor no demuestra compatibilidad con Dreamcast.

## Plan arquitectónico general

Las etapas 0 a 7 que siguen agrupan objetivos de arquitectura y validación por destino. Por ejemplo, el trabajo de persistencia del prototipo aporta casos para las etapas generales 2, 3 y 4.

## Etapa 0 — Aprobación de fundamentos

**Estado:** aprobada la base arquitectónica. La etapa continúa para especificar los detalles pendientes. Conservar `VisualNovel_v6` y `Motor_rpg_3d` como referencias de solo consulta.

**Trabajo:** cerrar los aspectos pendientes del registro de decisiones técnicas, sin alterar los principios aprobados. A-51–A-55 habilitan especificar instancias explícitas de jerarquías importadas, evaluación de contribuciones de transformación, resolución contextual de targets y roles de joint; A-60–A-68 fijan ámbitos de identidad, vínculos múltiples proyecto-catálogo, referencias calificadas y semánticas diferenciadas de copia/restauración/clonación/importación; no habilitan implementación del núcleo ni del reproductor por sí solas.

**Criterios de salida:**

- Principios aprobados reflejados coherentemente en la documentación.
- Detalles pendientes de formato, referencias, representación matemática de Transform, reparentado y metadatos especificados. La jerarquía completa de nodos como fuente de transformaciones ya está aprobada; estos detalles no reabren esa decisión.
- Catálogo/componentes, escenarios mínimos y destinos de prueba priorizados.

## Etapa 1 — Investigación de formatos, catálogo y capacidades

**Estado de identidad de subrecursos:** ya se realizaron la investigación experimental inicial Blender/GLTF/GLB y la investigación complementaria de Actions/NLA, Images, Textures, Materials y un fixture GLTF de terceros. El contrato lógico de identidad y correspondencias está aprobado. Los resultados son acotados a las versiones y casos descritos en [la investigación inicial](../research/BLENDER_GLTF_SUBRESOURCE_IDENTITY.md) y [su seguimiento](../research/BLENDER_GLTF_SUBRESOURCE_IDENTITY_FOLLOWUP.md). No equivalen a validación completa del pipeline.

**Trabajo:** medir el costo del JSON modular y estudiar índices auxiliares, conflictos Git y concurrencia bajo PE-02 y PE-09. Estudiar pipeline Blender, conversor DMS, KGL/PVR, límites Dreamcast y alternativas de formato intermedio. Preparar fixtures controlados 2D, jerarquía con nodos auxiliares, varias mallas y bindings, rig, targets no joint y clips con `STEP`, `LINEAR` y `CUBICSPLINE`. Verificar transformaciones, identidad/correspondencias, datos de binding, tangentes, conversiones y pérdidas; la preparación no presupone resultados.

**Criterios de salida:**

- Matriz de formatos/capacidades con fuentes y limitaciones.
- Informe explícito de DMS: qué se examinó y qué pruebas faltan; ninguna capacidad no probada se marca como soportada.
- Límites objetivo preliminares para memoria, texturas, geometría y animación.
- Recomendación de pipeline con conversiones y pérdidas conocidas.
- Ampliación de la investigación de identidad con pruebas adicionales de operaciones estructurales, reconciliación con recursos de terceros y herramientas/versiones adicionales; no marcar capacidades no probadas como soportadas.
- Comparación de rendimiento y concurrencia con y sin índices regenerables. Cualquier alternativa futura requiere evaluación explícita.
- Informe de validación por importador/exportador sobre conservación de jerarquía completa, identidad estable de nodos/targets, mallas múltiples, bindings y modos de interpolación; separar lo comprobado de lo no soportado o no probado.
- Perfil preliminar Dreamcast basado en fixtures y mediciones de deformación, memoria y rendimiento; no fijar límites sin evidencia.
- Evaluar alternativas de lenguaje y representación que permitan edición visual y textual equivalente y conserven las capacidades narrativas del prototipo basado en JSON sin exigir su formato ni un importador de escenas antiguas. Contrastar los ejemplos del prototipo con los requisitos de movimiento 3D y definir qué medir en Dreamcast, sin seleccionar tecnologías ni iniciar reutilización de código (P-95, P-96, P-104 y P-107).
- Para [A-134](PROJECT_FORMAT.md#sistema-de-novela-visual-y-diálogos-a-134), identificar el entorno DreamSDK/KallistiOS de referencia. El usuario sitúa la versión histórica de KOS aproximadamente en noviembre de 2025. Registrar la revisión efectiva de cada prueba e investigar cualquier capacidad posterior antes de contar con ella.
- Preparar casos comparables de novela visual independiente, diálogo sobre un escenario 3D y secuencia mixta. Distinguir [antecedentes y ensayos aislados](ARCHITECTURE.md#10-antecedentes-narrativos), estimaciones y mediciones en destino. Investigar capas, transparencias, atlas de fuentes, medios simultáneos y acceso al almacenamiento sin adelantar presupuestos de memoria ni máximos de personajes, capas, voces o texturas (P-109 a P-113, P-116 a P-119 y P-122).
- Para A-135, investigar resolución efectiva, márgenes de seguridad, tipografía, controles, profundidad y mezcla de capas. Comparar un HUD fijo, un indicador proyectado y otro en el mundo. Estudiar por separado una vista de modelo 3D dentro de un panel en Dreamcast (P-124, P-129 y P-131).
- Preparar casos reproducibles a partir de los [menús de ambos prototipos](ARCHITECTURE.md#11-antecedentes-de-interfaces-menús-y-hud). Registrar las revisiones de KallistiOS, compilador y Flycast que se usarán. La referencia local de noviembre de 2025 es aproximada.
- Comparar las capacidades de teclado y mandos en Windows con las del mando original de Dreamcast. Investigar las alternativas de lectura en Windows y la detección de conexión y desconexión por Maple con la versión de KallistiOS del proyecto. La referencia de noviembre de 2025 es aproximada y requiere verificación (P-138 y P-142).
- Tomar como referencia para el audio el [entorno documentado por el laboratorio](ARCHITECTURE.md#entorno-y-fuentes-del-laboratorio) con KallistiOS 2.2.2, revisión `6e42550a` del 19/10/2025. Las menciones a noviembre de 2025 conservan su carácter de aproximación histórica. Registrar en cada nueva prueba la instalación efectiva, sus cambios locales, herramientas, bibliotecas, fuentes, medio y versiones del contenido.
- Reutilizar las señales y los casos de `registro.c` para [comparar las alternativas de transporte](ARCHITECTURE.md#alternativas-de-transporte-en-estudio) con el mismo contrato y carga. Inventariar capacidades de AICA y KOS, formatos, conversores, dependencias y licencias. Separar inspección, enlace, ejecución, captura de salida y medición en hardware. Mantener abiertos criterios cuantitativos hasta disponer de mediciones (P-145, P-150, P-151 y P-153).

## Etapa 2 — Contrato lógico y formatos

**Estado.** A-138 exige conservar permanentemente las identidades y correspondencias en el catálogo JSON modular. El esquema detallado y su implementación siguen pendientes.

**Trabajo:** especificar los contratos restantes para manifiesto, catálogo, referencias, archivos asociados, dependencias, recursos externos/derivados, entidades/componentes, metadatos editor y operaciones. Aplicar A-60–A-86, A-88–A-92 y A-93–A-96: representar identidades, vínculos, referencias, diagnósticos localizados, capacidades por operación, planes autorizados, consistencia y evidencia de recuperación; conservar datos desconocidos; aplicar validadores componibles y validación contextual/integral de exportación; mantener validación no destructiva y correcciones explícitas, sin definir estructuras JSON ni persistencia física. Mantener abiertos P-28–P-31, P-36–P-77; no inferir UUID o ámbitos por analogía ni cerrar detalles técnicos sin evidencia. Precisar la integración de correspondencias en el catálogo de PE-02 y PE-06.

Las reglas funcionales A-102–A-131 sobre gameplay deben reflejarse en contratos conceptuales para habilidades, aprendizaje/dominio, tienda, cambios de clase/forma, contextos, automatismos, IA individual/grupal, conocimiento y plantillas, conservando pendientes P-70–P-88. A-132 añade el contrato funcional de misiones y requiere especificar definición/instancias, eventos, objetivos, integración narrativa, decisiones, guardado, diario, generación, validación, simulación y depuración, conservando P-89–P-94. Esto no selecciona esquema, serialización, fórmulas ni algoritmo de runtime y no marca implementación como completada.

[Eventos y scripting (A-133)](PROJECT_FORMAT.md#eventos-y-scripting-a-133) requiere distinguir la definición, el estado de cada vinculación y la ejecución de cada llamada. Especificar cómo se relacionan con los acontecimientos de A-132 sin perder las actualizaciones directas de la narrativa. Los [pendientes P-95 a P-107](TECHNICAL_DECISIONS.md#aspectos-pendientes) ordenan el diseño posterior.

Para novela visual y diálogos, los [pendientes P-108 a P-122](TECHNICAL_DECISIONS.md#aspectos-pendientes) amplían esos contratos. Especificar cómo se conservan la identidad y las versiones de escenas y diálogos, cómo se resuelven los recursos localizados en cada contexto y qué estado de ejecución requiere el guardado. Delimitar datos de autoría, partida y perfil.

**Criterios de salida:**

- Ejemplos completos de proyecto multiescena, escena jerárquica, personaje 2D, personaje 3D, objeto con collider separado, cámaras de edición/juego y escena mixta.
- Contrato inequívoco de identidad UUID por clase y ámbito conforme a A-60–A-68, incluyendo resolución inequívoca de vínculos y referencias calificadas, frente a ubicación/localizadores físicos, archivos asociados vs dependencias vs referencias y SHA-256 por archivo vs hash opcional de manifiesto. P-28–P-31 y P-36–P-43 permanecen abiertos.
- Reglas para datos desconocidos, migraciones explícitas y validadas, modo de solo lectura ante versiones futuras y bloqueo de escritura no preservadora.
- Separación verificable de autoría y runtime.
- Contrato conceptual de `Entity`, `ImportedHierarchyInstance`, `NodeDefinition` y `NodeInstance`, recursos compartidos, estado mutable por instancia, targets/resolución contextual, compatibilidad verificable, `SkinDefinition`, roles de joint y `SkinBinding`; sin cerrar representación física ni fórmulas pendientes.
- Reglas para errores, campos desconocidos y migraciones.
- Modelo conceptual para diagnósticos específicos por dimensión y alcance, capacidades independientes por operación, lectura segura de esquema futuro, solo lectura por falta de permisos, integridad parcial y dependencias faltantes; los criterios técnicos y la matriz detallada permanecen abiertos en P-44–P-48.
- Aplicación transversal de A-77–A-84 a catálogos, proyectos, escenas, entidades, componentes, recursos, subrecursos, importadores y exportadores. Validar sin modificar, conservar identidad individual de cada ocurrencia, comunicar impacto operativo separado de severidad y distinguir resultados parciales e incompletos; mantener abiertos esquema, taxonomía, correlación/historiales, causalidad/agrupación, reevaluación, interfaz, cálculo de impacto y catálogo/precondiciones de correcciones (P-45, P-47–P-53 y P-48).
- A-85–A-86 y A-88–A-92 se aplican a validaciones de proyecto, escena, catálogo, recursos y exportación: declarar responsabilidades, entradas, alcances, dependencias y resultados; componer sin perder procedencia; evaluar plataforma y operación; validar el cierre de recursos requerido para exportar; reutilizar solo resultados vigentes; declarar perfil y comprobaciones realizadas/omitidas/no realizadas; y asociar resultados al estado inspeccionado. Planificador, invalidación, persistencia, huellas, coordinación externa, consistencia, política de conversiones/pérdidas y verificación del paquete siguen abiertos (P-54–P-60).
- A-93–A-96 aplican a las operaciones explícitas: ciclo flexible, plan e identidad propios, revalidación de precondiciones, consistencia lógica/física y recuperación verificable con evidencia. El registro/journal, estrategias por tipo, coordinación de catálogos, confirmación, publicación y conservación siguen abiertos (P-61–P-69), junto con la especificación relacionada de P-41.
- A-132 requiere que el contrato lógico de misión/objetivo y las instancias guardadas por partida queden especificados junto con referencias a eventos, diálogos, decisiones, recursos del proyecto, resultados y recompensas. El formato distingue datos ejecutables de autoría y mantiene versiones de definición por instancia; los detalles siguen abiertos en P-89–P-91 y no implican una migración automática.
- Contratos de lenguaje, API y datos que permitan seguir una invocación desde ambas vistas hasta sus resultados y su restauración por partida, con la versión correcta y sin duplicar efectos. Especificar orden determinista, gestión de conflictos, cancelación y pausas en coordinación con misiones y habilidades (P-95 a P-100).
- Casos de escena que describan un cambio de página con acciones en curso, dos zonas en pisos superpuestos, una cinemática omitida tras una recompensa y una ruta interrumpida ante un obstáculo. Conservar las restricciones del dominio y las transiciones verticales en cada caso (P-101 a P-104).
- Describir una conversación reutilizada con dos presentaciones, una decisión que actualiza directamente un objetivo y un objeto mostrado sin consumo implícito. Precisar cómo guardar y recuperar una elección pendiente con la versión original sin repetir efectos, junto con P-90, P-91, P-99 y P-100 (P-108, P-114 y P-115).
- Especificar la relación entre texto dinámico localizado, fuentes alternativas, paginación, avance y sincronización de voces, animaciones y video. Distinguir los estados de presentación y las operaciones del dominio durante la omisión o la reproducción en galería (P-109 a P-113 y P-116 a P-119).
- Documentar con P-123 a P-131 una plantilla versionada usada en dos escenas, un cambio de tema con excepciones y variantes por contexto e idioma. Precisar identidad, remapeo, dependencias, distribución, datos permitidos, preferencias y asignaciones por función.
- Describir el foco, la recepción de controles, la pausa y el retorno de resultados entre inventario, confirmación y avisos concurrentes. Cubrir cancelación, errores y cambio de escena durante una espera de A-133.
- Precisar cómo varias asignaciones comparten una acción y cómo un mismo control cambia de función según el contexto. Distinguir definiciones versionadas, preferencias persistentes del jugador y estado de ejecución. Incluir una actualización que deje una preferencia incompatible sin sustituirla automáticamente (P-134 y P-139).
- Describir un empate de prioridades con interfaces superpuestas, una espera de script y bloqueos independientes. Coordinar consumo, foco y retorno del control con P-99 y P-125. Especificar cómo se consultan las acciones y sus indicadores sin duplicar definiciones (P-135, P-136 y P-140).
- Describir el recorrido de una fuente compartida desde el catálogo y sus derivados hasta dos emisores y dos reproducciones independientes. Precisar estados, resultados, propiedad temporal, prioridades, carga y liberación. Incluir una fuente acortada que invalide una región y la actualización de una plantilla con personalizaciones (P-143, P-145, P-150 y P-151).
- Especificar mezcla, preferencias, transiciones, recuperación de música y capas, espacio y contacto, marcadores y sincronización de voces y video (P-144 a P-149). Coordinar pausas, omisión, esperas y restauración con P-99, P-100, P-103, P-113, P-115, P-116, P-118, P-130, P-131 y P-139.

## Etapa 3 — Prototipo sin interfaz ni renderer

**Trabajo futuro:** implementar identidades y vínculos conforme al contrato aprobado, referencias calificadas y su validación; implementar interfaz lógica del catálogo y el almacenamiento JSON modular mediante adaptador separado. Incorporar resolución/validación de referencias, registro de recursos internos y externos, dependencias, integridad SHA-256, staging, journal persistente y recuperación. Sin ventana gráfica.

Los subsistemas de misiones solo pasan a prototipo después de especificar P-89–P-91 y decidir el alcance inicial de runtime. Las funciones de generación, simulación y depuración permanecen como herramientas de autoría de etapas posteriores.

**Criterios de salida:**

- Casos de etapa 2 pueden leerse y guardarse preservando identidad y jerarquía.
- Recursos ausentes y formatos/datos inválidos producen diagnósticos accionables.
- Migración/versionado demostrado sobre fixtures de versiones previas.
- Batería de integridad que cubra archivos ausentes, inaccesibles, modificados, verificados, referencias rotas, dependencias ausentes, ciclos según semántica y recursos compartidos/no utilizados.
- Operaciones multiarchivo interrumpidas en distintas etapas recuperan de forma inequívoca o solicitan intervención, sin publicar estado inconsistente. Las importaciones y actualizaciones de referencias registran transacción e historial conforme a P-41.
- Correspondencias de subrecursos integradas en persistencia del catálogo con evidencia, diagnósticos, linaje y pruebas de recuperación/consistencia; limitaciones documentadas.
- Operaciones comprueban identidad, acceso, integridad, compatibilidad, dependencias y preservación según su alcance; casos de lectura segura sin escritura, problema localizado y dependencia faltante conservan datos y bloquean solo operaciones afectadas. Definir comportamiento transaccional/recuperación conforme a P-41 sin cerrar los detalles pendientes P-44–P-48 por inferencia.
- Fixtures de lectura/guardado conservan jerarquía completa e identidades de nodo/target por correspondencias sin depender de nombres o índices; colisiones y pérdida de evidencia producen diagnósticos.
- Referencias a `MeshResource`, `SkeletonResource`, `SkinBinding` y `AnimationClipResource` validan estructura y permiten múltiples instancias de malla y bindings sin exigir correspondencia uno a uno.
- Para el alcance de A-133 que se defina posteriormente, comprobar sin renderer el aislamiento entre vinculaciones, la compartición explícita de estado y la continuidad de esperas, resultados y restricciones al guardar y cargar. Verificar que cancelar un evento respeta las habilidades en curso.
- Probar el flujo narrativo con varias páginas y un caso equivalente al del prólogo de 17 entradas, sin imponer la estructura de la instrucción histórica. Comprobar texto íntegro, UTF-8, avance manual y automático, detención ante decisiones y retorno válido al listado de temas. Verificar que el historial conserve los valores y nombres originales y que cargar o avanzar rápido no duplique efectos (P-111, P-112, P-114, P-115 y P-121).
- Probar sin dibujar una colección vacía, la baja del elemento seleccionado, una confirmación con datos desactualizados y el regreso sin deshacer consumos. Verificar la independencia de instancias y detectar ciclos de contenedores, referencias rotas y funciones sin interfaz.
- Contrastar un aviso con el juego activo y un menú que lo pausa. Comprobar plazos de A-132, restricciones superpuestas de D-23, continuidad de D-30 y finalización de habilidades iniciadas según A-120.
- Probar las ocho modalidades de activación con distintas frecuencias de fotogramas. Contrastar consumir, compartir, ignorar y bloquear. Reproducir el paso de video a menú con el control mantenido y comparar las tres políticas de transición de IN-05 (P-135 y P-136).
- Simular la desconexión durante una pulsación prolongada y durante una habilidad. Verificar que se cancelen las temporizaciones del dispositivo sin disparar una liberación involuntaria, que la habilidad se complete y que al reconectar se respeten las asignaciones y la transición configurada (P-138).
- Simular dos solicitudes de una fuente, un empate y una reserva protegida. Comprobar aceptación, rechazo, aplazamiento, desplazamiento y liberación por separado del fin natural, fallo, cancelación y vencimiento de espera. Una orden de la instancia anterior no debe actuar sobre el canal reasignado (P-145 y P-150).
- Probar el regreso de combate con el contexto musical anterior ya inválido y una capa aleatoria activa. Superponer dos responsables de pausa, desconectar el mando y restaurar una conversación. Verificar que liberar uno conserve al otro, que continúen los scripts permitidos del menú y que se respeten plazos, habilidades, elecciones y consecuencias ya aplicadas (P-144 a P-146 y P-149).

## Etapa 4 — Herramientas de autoría Windows

**Trabajo futuro:** editor de proyecto/escena, jerarquía, inspector, asset browser y viewport. La tecnología UI/render se decide antes de esta etapa.

**Criterios de salida:**

- Crear/editar/guardar entidades y jerarquías sin perder IDs.
- Inspeccionar recursos y distinguir metadatos de editor.
- Renderer Windows y vista de edición no alteran el modelo persistido inadvertidamente.
- Componer visualmente escenarios 3D con assets del catálogo, colocando y organizando instancias con transformaciones propias, guardando la composición de autoría y reabriéndola para edición; las herramientas y el formato concreto se deciden por separado.
- Diseñar las herramientas de catálogo/edición de misiones, diario de autoría, generación asistida por descripción y plantillas; preservar límites de referencias y de no modificación automática de otros recursos (P-92).
- Diseñar validación de misiones y objetivos, simulación/depuración aisladas, pruebas reutilizables y suites/cobertura asociadas a versiones (P-92–P-93). Estas capacidades son herramientas de autoría y no dependencias del juego final.
- Diseñar las funciones configurables de diario y presentación de jugador, incluyendo un único objetivo en seguimiento y marcadores/notificaciones sin navegación (P-94).
- Diseñar el trabajo en ambas vistas, catálogo y depurador, con pruebas aisladas por versión compartiendo criterios con P-93. Comprobar la equivalencia al alternar entre vistas y la preservación del contenido ante cambios externos inválidos (P-95 y P-105).
- Prever edición y previsualización de páginas, zonas, secuencias y rutas en escenas de prueba. Comprobar que la visualización de diagnóstico durante el juego no afecta a la detección ni al recorrido (P-101 a P-105).
- Preparar el asistente externo para Codex solo una vez definidos el lenguaje y la API. Su configuración queda pendiente en P-106. La generación de borradores de misiones de A-132 mantiene su alcance separado.
- Comprobar que los cambios en el grafo, la composición, los scripts y la línea de tiempo conserven la misma lógica. Previsualizar desde una intervención, probar variantes por idioma con datos de ejemplo y verificar que actualizar plantillas respete las personalizaciones (P-119 y P-120).
- Ampliar las pruebas de misiones y eventos con ramificaciones, opciones ocultas o bloqueadas, ciclos legítimos y problemáticos y sincronización audiovisual. Comparar cobertura y regresiones por versión y comprobar el aislamiento de simulaciones y galería respecto de partidas reales (P-93, P-105, P-117 y P-121).
- Integrar el [editor visual y la simulación de interfaces](PROJECT_FORMAT.md#ui-22-herramientas-del-editor-visual) con catálogo, inspector, eventos y línea de tiempo. Probar duplicación, actualización selectiva de plantillas, deshacer y rehacer conservando vínculos y personalizaciones (P-132).
- Guardar y repetir escenarios aislados con teclado y mando. Inspeccionar paso a paso foco, capas, condiciones, valores y acciones. Probar recorrido circular en ambas direcciones, pulsación mantenida, cancelación sin acción asociada y confirmación sobre un deslizador. Comprobar que una pulsación no active inadvertidamente otra capa y que las partidas y recursos originales permanezcan intactos.
- Integrar el [editor de controles](PROJECT_FORMAT.md#in-13-editor-visual-de-controles) y el monitor en Windows. Capturar y reasignar controles, probar asignaciones protegidas, detectar conflictos y comprobar deshacer, rehacer y restablecimiento sin modificar las definiciones al cambiar preferencias del jugador (P-139 a P-141).
- Simular las limitaciones del mando de destino y guardar secuencias de prueba aisladas. Reproducirlas paso a paso y cotejar entradas físicas, valores procesados, prioridades, consumo, responsables de bloqueos y resultados esperados. Incluir una combinación imposible y una reasignación que deje un menú sin salida (P-138, P-141 y P-142).
- Integrar las [herramientas de audio](PROJECT_FORMAT.md#au-16-herramientas-de-edición) en la autoría de escenas, animaciones, personajes, habilidades, diálogos, interfaces y eventos. Editar regiones sobre la forma de onda, curvas y fundidos, mezcla, ambientes, perfiles y grupos. Probar preescucha, duplicación, deshacer y rehacer conservando originales y dependencias.
- Repetir en aislamiento una secuencia con variaciones aleatorias y comparar instantes, origen, resultados, volumen efectivo y sincronía. Inspeccionar canales, lecturas, caché y memoria, aislar capas e identificar estados inesperados. Mostrar emisores, receptor, alcance y zonas en 3D. Rotular las restricciones simuladas y estimaciones de Windows (P-93, P-105, P-121, P-132, P-141 y P-152).

## Etapa 5 — Importación y render de Windows

**Trabajo futuro:** pipeline de recursos y renderer OpenGL, si la evaluación lo aprueba; soportar primero un subconjunto declarado.

La importación declara alcance (recurso, conjunto o escena), inspecciona antes de modificar, clasifica los elementos y evalúa dependencias antes de publicar (A-97–A-101). La inspección no fuerza la conversión de todo elemento interno a recurso independiente y reconocer recursos existentes no autoriza actualizarlos. Componer escenas con instancias permanece como capacidad separada de importar.

**Criterios de salida:**

- Importación repetible y diagnósticos de conversión.
- Casos de sprite, malla estática y mezcla visual cubiertos según capacidades acordadas.
- No se presenta una característica como compatible con Dreamcast sin validación destino.
- La importación conserva los nodos auxiliares, targets animables no joint y los modos `STEP`, `LINEAR` y `CUBICSPLINE`; toda conversión se informa con su alcance.
- La validación distingue identidad recuperada/asignada/ambigua de compatibilidad con la herramienta y el destino, y reporta referencias de malla/binding no resueltas.
- Previsualizar las [tres composiciones narrativas](SCENE_MODEL.md#presentación-narrativa-en-la-escena) con personajes por capas, poses por instancia, parallax, cámara 2D e interfaz fija. Contrastar desbordamientos por idioma, transparencias, transiciones, CG y video con subtítulos. Identificar los resultados comprobados únicamente en Windows.
- Previsualizar [anclajes y proyección](SCENE_MODEL.md#interfaces-y-hud-en-la-escena) con cambios de cámara, oclusión y referencias ausentes. Comparar resoluciones, márgenes, idiomas y tamaños de texto. Detectar recortes y glifos faltantes. Revisar animaciones, sonido y avisos agrupados sin repetir efectos del juego.
- Previsualizar el movimiento continuo y el cursor táctico con cambios de orientación de cámara y una dirección mantenida. Comparar ambas respuestas de [IN-09](PROJECT_FORMAT.md#in-09-interpretación-direccional-del-movimiento), la conversión analógica a direcciones discretas cerca de los umbrales y los indicadores tras cambiar de perfil (P-137 y P-140).
- Importar fuentes sin destruirlas, producir derivados trazables según el perfil elegido para la prueba y detectar cambios de duración, marcas inválidas y grabaciones ausentes. Integrar la previsualización de diálogos con y sin voz, idiomas independientes, atenuación temporal, navegación de menús, avisos y video con varias pistas (P-113, P-118, P-119, P-130, P-149 y P-153).
- Comparar la escucha desde el personaje y la cámara táctica al pasar del exterior a dos interiores superpuestos. Verificar que el paso dependa de la superficie real en exploración y combate, aun compartiendo textura. Separar obstáculos visuales, sonoros y de movimiento (P-147 y P-148).

## Etapa 6 — Runtime y exportación Dreamcast

**Trabajo futuro:** runtime/backend KGL/PVR, empaquetado y validación en emulador/hardware pertinente.

**Criterios de salida:**

- Escena y recursos de alcance acordado exportan y ejecutan en destino.
- Reporte de capacidades, advertencias, errores y conversiones.
- Referencias ausentes bloquean el paquete; recursos externos se resuelven o copian al paquete y se informan conversiones, limitaciones y pérdidas.
- Memoria y límites medidos frente al perfil objetivo.
- Validación de exportación: recursos raíz resueltos por UUID, cierre transitivo completo, externos resueltos/incorporados, formatos e integridad comprobados, conversiones exitosas, capacidades Dreamcast validadas y manifiesto runtime final verificado. Dependencias obligatorias ausentes/conversiones fallidas bloquean el paquete.
- Determinar mediante P-91/P-94 qué datos y presentación de misiones caben en el runtime Dreamcast y validar sus capacidades; no asumir que generación, diario de autoría, simulación ni depuración se exportan al juego.
- Validar instrucciones, flujo, referencias y dependencias del contenido ejecutable contra el perfil del destino. Medir en consola real memoria, instrucciones y tiempo por fotograma con y sin diagnóstico selectivo, incluidas zonas y rutas. Documentar límites y capacidades comprobadas y verificar que se pueda excluir la instrumentación de la compilación final (P-107).
- Aplicar la [validación narrativa de N-41](PROJECT_FORMAT.md#validación-narrativa-previa-a-la-exportación) al contenido exportable y sus dependencias por idioma. Registrar limitaciones y conversiones sin pérdida silenciosa. Separar validación, generación y verificación del paquete (P-107 y P-122).
- Medir en consola real RAM, VRAM, cantidad y dimensiones de texturas, costo de capas, transparencias y atlas de fuentes, acceso al medio y tiempo por fotograma en las tres modalidades. Probar voces, música y efectos simultáneos, sincronización de video, reinicio de secuencias y liberación de recursos. Contrastar mediciones con estimaciones y resultados de emulación.
- Medir espacio y tiempos de guardado en VMU para conversaciones, historial y datos de perfil según configuración. Comprobar restauración del punto de lectura y las esperas, efectos ya ejecutados y viabilidad de recuperar audio y animaciones (P-99, P-100, P-115 y P-117).
- Aplicar [UI-25](PROJECT_FORMAT.md#ui-25-validación-y-exportación-a-dreamcast) al alcance exportable y documentar incompatibilidades, conversiones y pérdidas según P-58 a P-60 y P-133. Verificar revisiones efectivas de contenido, KallistiOS local y herramientas. Separar resultados de Flycast y de Dreamcast real, estimaciones y capacidades sin evidencia.
- Comprobar en ambos entornos el recorrido con mando, incluida la transición desde la primera opción hacia arriba, y contrastar con el compilador de Dreamcast el caso histórico del `enum`. Probar que las acciones disponibles produzcan un resultado o una salida controlada sin dejar el menú sin entrada.
- Medir tiempos por fotograma, RAM y VRAM con listas, fuentes, texturas y atlas, capas simultáneas, transparencia, efectos, animaciones y vistas 3D. Comparar el consumo antes, durante y después de ciclos repetidos de apertura y cierre. Registrar condiciones y diferencias sin fijar presupuestos por interfaz.
- Aplicar [IN-16](PROJECT_FORMAT.md#in-16-validación-y-exportación) junto con UI-25. Distinguir errores estáticos y riesgos que requieran reproducción. Verificar acceso a acciones indispensables, menús y diálogos sin reasignaciones ni cambios silenciosos durante la exportación (P-133 y P-142).
- Contrastar Windows, Flycast y Dreamcast real. Registrar las revisiones efectivas de KallistiOS y de las herramientas, probar desconexión y reconexión con el mando original en consola y medir frecuencia de lectura, tiempo de procesamiento y memoria con combinaciones y temporizaciones activas. Evaluar por separado la viabilidad de guardar preferencias en VMU (P-138, P-139 y P-142).
- Aplicar [AU-19](PROJECT_FORMAT.md#au-19-validación-conversión-y-exportación) junto con P-58 a P-60, P-107, P-122, P-133, P-142 y P-153. Verificar fuentes, versiones, perfiles, regiones, conversiones autorizadas, derivados y paquete. Comparar con PCM16 de referencia la salida de U8 y Yamaha `0x14` y `0x20`, incluidos signo, disposición y separación de canales estéreo. Una apertura correcta no verifica la señal.

### Pruebas de audio en Flycast y Dreamcast física

Contrastar ambas alternativas con idénticas señales, órdenes de transporte y carga. Registrar por separado resultados de emulación y consola, configuración, trazas y salida capturada. Usar medios de prueba aislados. **Nunca ejecutar `registro.elf` con una VMU personal.** Los umbrales de aceptación deberán justificarse con mediciones.

| Caso futuro | Qué comparar y medir |
|---|---|
| Pausa, recuperación y fin (P-145) | Usar PCM16 corto, largo y de final no alineado. Pausar y reanudar cerca del fin y a ambos lados de los límites de búfer. Comparar contador del lector, estado y salida capturada con una referencia temporal identificable. Localizar saltos, repeticiones, cortes y último sonido real. |
| Residentes y canales (P-145 y P-150) | Medir posición, frecuencia y repetición regional. Probar control individual, volumen y panorama en mono y estéreo, incluidos pares de canales altos, parada, liberación y reutilización con órdenes caducadas. |
| Memoria y fallos (P-150 y P-151) | Registrar asignaciones reales, retornos, propiedad de identificadores, bloques contiguos, fragmentación y liberación en ciclos de carga y descarga. Contrastar con `snd_mem_available`. Revisar el manejo de errores antes de provocar agotamiento de memoria, canales o lectores. Evitar un quinto `wav_create` mientras su ruta de fallo siga en duda. |
| Lecturas y mezcla (P-144, P-146 y P-151) | Mantener música, ambiente y voz con efectos residentes y añadir un cuarto lector durante el cruce. Usar primero romdisk como control y luego el medio de distribución. Medir tiempos de lectura e intervalos de `poll`, caudal, bytes suministrados, subalimentación, latencia, CPU, RAM y memoria de sonido. Comprobar continuidad, saturación y cruce audible. |
| Espacio y sincronización (P-147 a P-149) | Medir el costo de atenuación, panorama, oclusión y posibles filtros, eco y reverberación. Con video bajo carga, comparar marcas comunes de imagen y audio al inicio, medio y fin, con pausa, reanudación, omisión y retrasos. Medir desfase y acumulación para evaluar relojes y correcciones. |
| Continuidad y diagnóstico (P-145 y P-152) | Verificar apagado, reinicio y restauración selectiva, costo y tiempos en VMU, preferencias separadas de la partida y ausencia de efectos duplicados. Comparar carga y temporización con y sin instrumentación. |

## Etapa 7 — Animación esquelética

**Trabajo futuro:** implementar solo con pipeline y límites validados. Resolver skinning en tiempo real o alternativa precalculada según resultados medidos.

Las decisiones semánticas A-41–A-55 están aprobadas. La cobertura experimental, el diseño matemático de las contribuciones de transformación y skinning, la validación de compatibilidad, la implementación y la validación de plataforma siguen siendo trabajos distintos y no se consideran completados por esta aprobación.

**Criterios de salida:**

- Rig Blender representativo conserva jerarquía, bind pose, pesos y clips en conversión.
- Fixtures verifican jerarquía completa y nodos auxiliares, múltiples mallas/bindings, referencias de joints como roles y clips dirigidos también a targets no joint.
- Fixtures distinguen instancias importadas de entidades y definiciones, comprueban targets resueltos dentro de cada instancia, estado independiente al compartir clip/definición y diagnósticos sin reasignación automática ante targets perdidos, duplicados o ambiguos.
- Fixtures prueban asociación explícita y verificable al usar clips sobre otra definición; los roles joint corresponden a `(SkinDefinitionIdentity, NodeDefinitionIdentity)` y las inverse-bind matrices se conservan en cada `SkinBinding`.
- Fixtures con `STEP`, `LINEAR` y `CUBICSPLINE` conservan tiempos, valores y tangentes, o generan un diagnóstico explícito de conversión.
- La reproducción y deformación de dos instancias que comparten recursos mantienen estado independiente.
- Probar una expresión narrativa en dos instancias compatibles con poses y tiempos distintos. Verificar que los cambios afecten solo a la instancia solicitada y que las correspondencias ambiguas se diagnostiquen (P-26 y P-109).
- Seguir un nodo animado en dos instancias del mismo modelo con poses diferentes y comprobar que cada indicador acompaña solo a la instancia elegida, incluidos nodos auxiliares sin rol de joint (P-129).
- Contrastar marcadores de animación 2D y clips de Blender en instancias con velocidades y superficies distintas. Comprobar que no haya omisiones ni duplicados tras saltos, ciclos y transiciones, que el sonido conserve su velocidad y que un impacto dependa del resultado del juego. Diagnosticar marcas sin correspondencia verificable (P-26 y P-148).
- Reproducción correcta y costo medido en Dreamcast objetivo.
- Límites documentados y errores para rigs no compatibles.

## Riesgos y dependencias de secuencia

- La etapa 2 depende de decisiones de etapa 0 e investigación relevante de etapa 1.
- La etapa 5 no puede fijar capacidades Dreamcast por equivalencia visual con OpenGL.
- La etapa 7 depende de resultados DMS/pipeline y presupuesto medido; puede requerir cambiar formato intermedio.
- La aprobación de jerarquía, bindings e interpolación fija contratos semánticos, pero no demuestra compatibilidad del importador, skinning correcto ni rendimiento.
- La transformación de la entidad y la raíz importada debe conservar contribuciones independientes; el orden/fórmula, espacios, reglas de escala/rotación y reparentado continúan pendientes de especificación y pruebas. El almacenamiento de instancias y el soporte de subárboles parciales también siguen abiertos.
- Blending, retargeting, looping y múltiples reproductores no están definidos por A-53 y no se deben asumir durante el diseño del prototipo.
- No se debe definir exportación binaria final antes de conocer requisitos de runtime y capacidades.
- La aprobación funcional A-132 no resuelve contratos de guardado, evaluación ni presentación; cerrar P-89–P-94 antes de implementar los sistemas de misión correspondientes. El orden determinista requerido para eventos simultáneos es un contrato compartido del motor, no una opción de cada misión.
- A-133 aprueba comportamiento funcional. Quedan pendientes los contratos y las mediciones de P-95 a P-107. Ni la revisión del prototipo ni una previsualización en Windows demuestran que el subconjunto previsto funcione en Dreamcast.
- La [traza de Flycast](ARCHITECTURE.md#ejecución-parcial-en-flycast) permite comparar estados lógicos. Las reservas de canales o lectores y los bytes entregados no establecen polifonía, continuidad ni sincronía audible. La decisión de transporte y los presupuestos de audio dependen de las mediciones de la etapa 6.


## Ampliación de cámaras

El autor aprobó expresamente la división en ocho incrementos funcionales. Las decisiones C01–C21 constituyen el alcance global; cada incremento implementa solamente su alcance autorizado y las dependencias imprescindibles. No se exige terminar todas las funciones de diseño en una sola entrega.

| Incremento | Alcance aprobado | Decisiones principales |
|---|---|---|
| CAM-1 | Cámaras como entidades, creación, selección, manipulación visual, proyecciones y persistencia básica de escena. | C01, C03, C17, C18 |
| CAM-2 | Controles configurables, navegación, asignaciones Q/E opcionales, rotación incremental, desplazamiento independiente, zoom y permisos. | C15, C21 |
| CAM-3 | Seguimiento avanzado, suavizado, anticipación, zonas muertas, múltiples objetivos y recuperación. | C11, C12, C13, C20 |
| CAM-4 | Zonas de activación, prioridades, cambios automáticos y transiciones. | C02, C09, C10 |
| CAM-5 | Colisiones, límites espaciales y tratamiento de oclusiones. | C04, C05, C06 |
| CAM-5.1 | Incremento intermedio · administrador unificado de cámaras, búsqueda, ayuda y alcances. | CAM-OBS-02 · UI01–UI09 |
| CAM-6 | Recorridos editables, cámaras contextuales, sacudidas y efectos reutilizables. | C07, C08, C14 |
| CAM-7 | Plantillas, herencia, versiones, actualización de instancias y persistencia avanzada. | C16, C17 |
| CAM-8 | Perfiles de visualización, áreas seguras, previsualización comparativa e integración final con Playtest. | C18, C19 |

C17 y C18 son transversales. Persistencia, autoría visual, diagnóstico y pruebas se incorporan progresivamente. Las funcionalidades que dependan de sistemas aún no implementados (habilidades, animaciones o eventos avanzados) pueden utilizar mecanismos temporales de demostración sin crear sistemas paralelos definitivos.

Véanse el [texto aprobado](../DECISIONES_SISTEMA_CAMARAS.md#3-hoja-de-ruta-de-implementación-aprobada) y el [índice A-147](TECHNICAL_DECISIONS.md#a-147--ampliación-del-sistema-de-cámaras). CAM-1 a CAM-6 aceptados.

**Prioridad posterior a CAM-8.** El autor prioriza la construcción visual de escenarios y posterga las animaciones. Los objetivos generales son aplicar materiales y texturas a figuras, dibujar y construir pisos, rampas, paredes, puertas y ventanas, recuperar y evaluar las herramientas equivalentes de `Motor_rpg_3d` e integrarlas con la composición modular, los assets importados y las superficies transitables existentes. [CON-1 y CON-1.1 cerradas](CIERRE_CON1.md). [CON-2, CON-2.1 y Fix1 cerradas](CIERRE_CON2.md) en el alcance validado. A-148 continúa parcial según la [hoja de ruta CON-1–CON-10](DECISIONES_SISTEMA_CONSTRUCCION.md). La detección general de autointersecciones queda prevista para CON-4. El cierre no inicia CON-3 ni animaciones.

### CON-3 · Materiales y UV

El autor habilitó [CON-3](CON3.md) después del [cierre de CON-2](CIERRE_CON2.md). Se conservan los pendientes de ese cierre. B06 y B11 tienen alcance progresivo. B08–B10 permanecen en CON-8. B12 orienta los diagnósticos y no fija un formato de exportación.


### [CON-3.1](CON3_1.md) · Integración local

Integración del material efectivo, asignación múltiple, selección UV, costuras y atlas básico. La vista aislada glTF no persiste aplicaciones. La persistencia por instancia llegó en CON-3.2.


### [CON-3.2](CON3_2.md) · Entrega integrada

Persistencia glTF por instancia, mejoras U01 y U02 y validación conjunta. El autor aceptó 31/31 comprobaciones. Continúan los límites técnicos documentados para CON-2 y CON-3.


### [CON-3.3](CON3_3.md) · Bibliotecas y edición

Integración de la biblioteca visible, borradores acumulativos, disposición de paneles y figuras nativas. No se adelantan los kits y módulos de CON-7. Construcción incluye piso, pared y las dos herramientas de rampa. Puertas, ventanas, escaleras, columnas y vigas, techos, plataformas y puentes, habitaciones y pasillos, módulos y kits se incorporarán solo al validar cada herramienta en su etapa.

### [Cierre de CON-3](CIERRE_CON3.md)

Biblioteca central de recursos y herramientas ampliable durante CON-4 a CON-7 conforme se validen las herramientas. No se inicia ninguna etapa posterior.

## UI-01 y UI-01.1 · Cierre conjunto del espacio multivista

[Acta de cierre](CIERRE_UI01.md). Validación inicial 41/46 y final 34/34, con C01–C05 corregidos. Release 59/59 con editor y 14/14 sin editor. U07 y la reorganización de herramientas de superficies quedan completadas.

Se completa la etapa intermedia anterior a CON-4. Las uniones automáticas no destructivas corresponden a CON-6. La ampliación adaptativa de apoyos aún requiere aprobación completa. CON-4 y animaciones quedan fuera de esta autorización.
