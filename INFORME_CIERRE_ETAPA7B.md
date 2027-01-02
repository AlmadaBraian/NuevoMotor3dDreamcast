# Informe de cierre documental de 7B

## Resultado

Se registraron las tres alternativas aprobadas por el autor. Se mantiene [A-139 y sus 40 decisiones](docs/PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139). El cierre actualiza el estado de las propuestas del [informe anterior](INFORME_ETAPA7B.md), conservado como registro histórico.

| Decisión | Aprobación | Trabajo pendiente |
|---|---|---|
| [A-140](docs/PROJECT_FORMAT.md#a-140--identidad-persistente-de-superficies) · B | UUID persistente único por proyecto, propiedad de escena, referencias tipadas, continuidad de identidad y copia con remapeo. | P-161 sigue abierto para elementos auxiliares, dependencias cruzadas, división, unión y pérdida de anclaje. |
| [A-141](docs/PROJECT_FORMAT.md#a-141--geometría-persistente-y-evaluada) · C | Coordenadas de escena o locales según asociación. Evaluación jerárquica única, conservación global por defecto al reasociar y rechazo o resolución explícita de conversiones incompatibles. | P-162 sigue abierto para representabilidad, normales, degeneraciones, tolerancias y pruebas numéricas. |
| [A-142](docs/PROJECT_FORMAT.md#a-142--versión-explícita-v2-del-documento-de-escena) · B | Documento v2 explícito, lectura v1 sin migración, coexistencia controlada y actualización autorizada recuperable con A-138. | P-163 sigue abierto para esquema, administración mixta, respaldos, recuperación y pruebas con el editor anterior. |

La unicidad de superficie se limita a su clase. No cambia A-26 ni P-28. A-141 mantiene A-52 y las convenciones matemáticas provisionales. A-142 no convierte la actualización en duplicación ni redefine las partidas o la exportación. Los apartados de A-139 que remitían a precisiones posteriores se leen junto con estos acuerdos. No se identificaron contradicciones sustanciales.

## Fuentes y alcance

Se leyeron las seis versiones oficiales de partida, la fuente ratificada `DECISIONES_FUNCIONALES_7B.md`, [la auditoría](AUDITORIA_CONSISTENCIA_7B.md) y el informe de 7B. La aprobación posterior del autor resuelve las alternativas técnicas. Se consultaron también los componentes del prototipo para preparar el plan.

- [README](README.md#alcance-de-esta-fase) y [hoja de ruta](docs/ROADMAP.md#7c--editor-de-superficies-transitables) distinguen aprobación de contratos y autorización de trabajo.
- [Arquitectura](docs/ARCHITECTURE.md#sistema-espacial-en-el-modelo-neutral) y [modelo de escenas](docs/SCENE_MODEL.md#identidad-y-cambios-de-espacio) distribuyen responsabilidades y explican las conversiones.
- [Formato](docs/PROJECT_FORMAT.md#contratos-espaciales-de-escena) y [registro](docs/TECHNICAL_DECISIONS.md#contratos-técnicos-aprobados-para-7c) documentan acuerdos y cuestiones abiertas.
- El [plan de 7C](PLAN_ETAPA7C.md) propone alcance, secuencia, componentes, riesgos, exclusiones, pruebas manuales y automáticas, regresión contra 6E y comprobación con un lector anterior. Requiere revisión y autorización.

## Git y verificaciones

Rama `Interfaz_grafica`, revisión inicial y final `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. Al comenzar ya estaban modificados los seis documentos y sin seguimiento la auditoría, las dos versiones de Combate_7B, el informe y el parche anteriores. Se preservaron esos archivos y el índice. Solo se añadieron este informe, el plan y el parche de cierre.

El [parche incremental](cambios_cierre_etapa7B.diff) parte del árbol documental de 7B previo al cierre, no de HEAD. Incluye únicamente los seis documentos oficiales, con 69 líneas añadidas y 29 retiradas. El plan y este informe se entregan aparte. Para reproducir la entrega se necesitan la base 7B y los archivos nuevos.

- A-140 a A-142 estaban disponibles. Tras el cierre hay 137 filas A y 167 filas P sin duplicados. Se conservaron los 40 encabezados funcionales y sus referencias individuales.
- Se comprobaron archivos y anclas de enlaces locales. Se conservó el enlace histórico a las propuestas con una nota de resolución.
- `git diff --check` y la comprobación inversa del parche pasaron. Git advirtió de posible conversión de LF a CRLF. En copias temporales, la conversión automática impidió inicialmente la igualdad binaria. Con `core.autocrlf=false` solo para esos comandos, revertir y reaplicar reprodujo las seis huellas SHA-256 anteriores y finales.
- Sin cambios de código, pruebas, dependencias ni ejemplos. Sin commit ni push. No se ejecutó el motor. La compatibilidad con v2, el rechazo seguro por 6E, la recuperación y la ausencia de regresiones siguen sin demostrarse.

**La etapa 7C no ha comenzado y permanece pendiente de autorización explícita del autor.**
