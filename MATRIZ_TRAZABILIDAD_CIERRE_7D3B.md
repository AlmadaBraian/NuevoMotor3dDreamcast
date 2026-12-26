# Enlace Nocturno · Matriz de trazabilidad del cierre de 7D.3b

El autor aprobó CB01–CB04 sin modificaciones. [A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) conserva los rangos de las 108 decisiones y las precisiones R01–R06. Se utiliza la síntesis aprobada por bloques. No se certifica una transcripción individual de los incisos originales.

## Documentación consolidada

| Documento y sección | Resolución | Contenido |
|---|---|---|
| [README · Cierre de 7D.3b](README.md#cierre-de-7d3b) | CB01–CB04 | Aceptación de los fundamentos y correcciones, antecedente Windows y límites de autorización. |
| [Arquitectura · Núcleo neutral](docs/ARCHITECTURE.md#núcleo-neutral-de-7d3b) | CB01, CB02, CB04 | Alcance de los contratos, medición histórica, precisión abierta y separación de servicios futuros. |
| [Formato · Declaraciones en memoria](docs/PROJECT_FORMAT.md#declaraciones-en-memoria-de-7d3b) | CB02–CB04 | Preservación de una declaración válida sin evaluación. Sin versiones, codificaciones ni escrituras nuevas. |
| [Hoja de ruta · 7D.3](docs/ROADMAP.md#7d3--modelo-neutral-y-generación) | CB02–CB04 | Cierre de b, condición para habilitar generación productiva y autorizaciones independientes. |
| [Escena · Fundamentos en memoria](docs/SCENE_MODEL.md#fundamentos-en-memoria-de-7d3b) | CB01–CB03 | Rechazos por traslación y normalización. Se conserva el contrato del centro y la identidad. |
| [Decisiones · Cierre formal](docs/TECHNICAL_DECISIONS.md#cierre-formal-de-7d3b) | CB01–CB04 | Resolución del autor, resultados Windows y Linux diferenciados, tabla de orígenes y limitaciones. |
| [Decisiones · Aspectos pendientes](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) | CB02, CB04 | P-162 y P-164 ampliados sin duplicar identificadores ni cerrar otros pendientes. |

## Evidencia aceptada

| Resolución | Alcance | Evidencia y límite |
|---|---|---|
| CB01 | B01–B03, configuración, coordenadas e identidad | [Implementación original](INFORME_ETAPA7D3B.md) y [revisión](INFORME_REVISION_CORRECTIVA_7D3B.md). Sondas locales H01–H03 sobre límite, centro y colisión angular. R03 mantiene separada la continuidad. |
| CB01 | B04–B06, entradas, resultados y diagnósticos | H04–H06 distinguen contradicción, evidencia incompleta e incertidumbre. R01 separa altura y apoyo. R02 conserva evidencia parcial. |
| CB01 | B07–B09, proveedor, vigencia y consultas | H07 descarta la respuesta incompatible y conserva cancelación y error. R04 mantiene la regeneración completa como referencia futura. R05 impide publicación indebida. R06 limita la implementación a contratos. |
| CB01 | B10, verificación | [Pruebas y registros Windows](PRUEBAS_7D3B.md). Revisión Linux aportada por el autor y recogida en el [informe de cierre](INFORME_CIERRE_7D3B.md). Los resultados se conservan como antecedentes. |
| CB02 | P-162 y P-164 | P-162 aborda representabilidad de traslaciones y giros. P-164 contrasta los casos de centros e índices con las protecciones ya aceptadas. Tratamiento obligatorio antes de habilitar la generación productiva. |
| CB03 | A-145 consolidada y 7D.3b cerrada | [Parche documental](cambios_cierre_7D3B.diff) y [copias finales](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/). A-143 y A-144 se conservan íntegramente. |
| CB04 | Sin autorización posterior | P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13 abiertos. 7D.3c requiere definición, revisión y autorización. Tampoco se habilitan 7D.3d–f. |

Las etiquetas H01–H07 de esta tabla son locales a la revisión correctiva y distintas de H01–H04 de A-143. La [matriz anterior](MATRIZ_TRAZABILIDAD_7D3B.md) detalla archivos y controles por bloque. Los informes y matrices previos conservan el estado histórico anterior a la aprobación del cierre.
