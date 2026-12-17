# Hoja de ruta de definición y desarrollo

Esta hoja ordena el trabajo futuro. No autoriza ni inicia implementación. Las decisiones registradas en [Decisiones técnicas](TECHNICAL_DECISIONS.md) ya están aprobadas, incluidas A-60–A-68; las etapas siguientes desarrollan sus aspectos pendientes sin reabrir esas decisiones.

## Etapa 0 — Aprobación de fundamentos

**Estado:** aprobada la base arquitectónica. La etapa continúa para especificar los detalles pendientes. Conservar `VisualNovel_v6` y `Motor_rpg_3d` como referencias de solo consulta.

**Trabajo:** cerrar los aspectos pendientes del registro de decisiones técnicas, sin alterar los principios aprobados. A-51–A-55 habilitan especificar instancias explícitas de jerarquías importadas, evaluación de contribuciones de transformación, resolución contextual de targets y roles de joint; A-60–A-68 fijan ámbitos de identidad, vínculos múltiples proyecto-catálogo, referencias calificadas y semánticas diferenciadas de copia/restauración/clonación/importación; no habilitan implementación del núcleo ni del reproductor por sí solas.

**Criterios de salida:**

- Principios aprobados reflejados coherentemente en la documentación.
- Detalles pendientes de formato, referencias, representación matemática de Transform, reparentado y metadatos especificados. La jerarquía completa de nodos como fuente de transformaciones ya está aprobada; estos detalles no reabren esa decisión.
- Catálogo/componentes, escenarios mínimos y destinos de prueba priorizados.

## Etapa 1 — Investigación de formatos, catálogo y capacidades

**Estado de identidad de subrecursos:** ya se realizaron la investigación experimental inicial Blender/GLTF/GLB y la investigación complementaria de Actions/NLA, Images, Textures, Materials y un fixture GLTF de terceros. El contrato lógico de identidad y correspondencias está aprobado. Los resultados son acotados a las versiones y casos descritos en [la investigación inicial](../research/BLENDER_GLTF_SUBRESOURCE_IDENTITY.md) y [su seguimiento](../research/BLENDER_GLTF_SUBRESOURCE_IDENTITY_FOLLOWUP.md). No equivalen a validación completa del pipeline.

**Trabajo:** estudiar alternativas físicas para el catálogo (JSON único, JSON por categorías, SQLite u opción híbrida) sin seleccionar hasta contar con criterios/evidencia; evaluar costos en catálogos grandes y conflictos Git/concurrencia. Estudiar pipeline Blender, conversor DMS, KGL/PVR, límites Dreamcast y alternativas de formato intermedio. Preparar fixtures controlados 2D, jerarquía con nodos auxiliares, varias mallas y bindings, rig, targets no joint y clips con `STEP`, `LINEAR` y `CUBICSPLINE`. Verificar transformaciones, identidad/correspondencias, datos de binding, tangentes, conversiones y pérdidas; la preparación no presupone resultados.

**Criterios de salida:**

- Matriz de formatos/capacidades con fuentes y limitaciones.
- Informe explícito de DMS: qué se examinó y qué pruebas faltan; ninguna capacidad no probada se marca como soportada.
- Límites objetivo preliminares para memoria, texturas, geometría y animación.
- Recomendación de pipeline con conversiones y pérdidas conocidas.
- Ampliación de la investigación de identidad con pruebas adicionales de operaciones estructurales, reconciliación con recursos de terceros y herramientas/versiones adicionales; no marcar capacidades no probadas como soportadas.
- Comparación de alternativas de almacenamiento y auxiliares con datos de rendimiento/concurrencia; registrar la decisión física como pendiente hasta su aprobación.
- Informe de validación por importador/exportador sobre conservación de jerarquía completa, identidad estable de nodos/targets, mallas múltiples, bindings y modos de interpolación; separar lo comprobado de lo no soportado o no probado.
- Perfil preliminar Dreamcast basado en fixtures y mediciones de deformación, memoria y rendimiento; no fijar límites sin evidencia.

## Etapa 2 — Contrato lógico y formatos

**Estado:** el contrato lógico de identidad de subrecursos y correspondencias está aprobado y reflejado en decisiones técnicas. Su persistencia e integración física con el catálogo siguen pendientes.

**Trabajo:** especificar los contratos restantes para manifiesto, catálogo, referencias, archivos asociados, dependencias, recursos externos/derivados, entidades/componentes y metadatos editor. Aplicar A-60–A-68: representar conceptualmente identidades independientes de proyecto/catálogo, vínculos múltiples sin catálogo principal obligatorio y referencias calificadas, sin definir estructuras JSON ni persistencia física. Mantener abiertos P-28–P-31 y P-36–P-43; no inferir UUID o ámbitos por analogía. Detallar preservación de desconocidos, validación y migraciones. Diseñar persistencia de correspondencias sin seleccionar backend antes de investigación y decisión explícita.

**Criterios de salida:**

- Ejemplos completos de proyecto multiescena, escena jerárquica, personaje 2D, personaje 3D, objeto con collider separado, cámaras de edición/juego y escena mixta.
- Contrato inequívoco de identidad UUID por clase y ámbito conforme a A-60–A-68, incluyendo resolución inequívoca de vínculos y referencias calificadas, frente a ubicación/localizadores físicos, archivos asociados vs dependencias vs referencias y SHA-256 por archivo vs hash opcional de manifiesto. P-28–P-31 y P-36–P-43 permanecen abiertos.
- Reglas para datos desconocidos, migraciones explícitas y validadas, modo de solo lectura ante versiones futuras y bloqueo de escritura no preservadora.
- Separación verificable de autoría y runtime.
- Contrato conceptual de `Entity`, `ImportedHierarchyInstance`, `NodeDefinition` y `NodeInstance`, recursos compartidos, estado mutable por instancia, targets/resolución contextual, compatibilidad verificable, `SkinDefinition`, roles de joint y `SkinBinding`; sin cerrar representación física ni fórmulas pendientes.
- Reglas para errores, campos desconocidos y migraciones.

## Etapa 3 — Prototipo sin interfaz ni renderer

**Trabajo futuro:** implementar identidades y vínculos conforme al contrato aprobado, referencias calificadas y su validación; implementar interfaz lógica del catálogo y, una vez elegida, el almacenamiento inicial mediante adaptador separado. Incorporar resolución/validación de referencias, registro de recursos internos y externos, dependencias, integridad SHA-256, staging, journal persistente y recuperación. Sin ventana gráfica.

**Criterios de salida:**

- Casos de etapa 2 pueden leerse y guardarse preservando identidad y jerarquía.
- Recursos ausentes y formatos/datos inválidos producen diagnósticos accionables.
- Migración/versionado demostrado sobre fixtures de versiones previas.
- Batería de integridad que cubra archivos ausentes, inaccesibles, modificados, verificados, referencias rotas, dependencias ausentes, ciclos según semántica y recursos compartidos/no utilizados.
- Operaciones multiarchivo interrumpidas en distintas etapas recuperan de forma inequívoca o solicitan intervención, sin publicar estado inconsistente. Las importaciones y actualizaciones de referencias registran transacción e historial conforme a P-41.
- Correspondencias de subrecursos integradas en persistencia del catálogo con evidencia, diagnósticos, linaje y pruebas de recuperación/consistencia; limitaciones documentadas.
- Fixtures de lectura/guardado conservan jerarquía completa e identidades de nodo/target por correspondencias sin depender de nombres o índices; colisiones y pérdida de evidencia producen diagnósticos.
- Referencias a `MeshResource`, `SkeletonResource`, `SkinBinding` y `AnimationClipResource` validan estructura y permiten múltiples instancias de malla y bindings sin exigir correspondencia uno a uno.

## Etapa 4 — Herramientas de autoría Windows

**Trabajo futuro:** editor de proyecto/escena, jerarquía, inspector, asset browser y viewport. La tecnología UI/render se decide antes de esta etapa.

**Criterios de salida:**

- Crear/editar/guardar entidades y jerarquías sin perder IDs.
- Inspeccionar recursos y distinguir metadatos de editor.
- Renderer Windows y vista de edición no alteran el modelo persistido inadvertidamente.

## Etapa 5 — Importación y render de Windows

**Trabajo futuro:** pipeline de recursos y renderer OpenGL, si la evaluación lo aprueba; soportar primero un subconjunto declarado.

**Criterios de salida:**

- Importación repetible y diagnósticos de conversión.
- Casos de sprite, malla estática y mezcla visual cubiertos según capacidades acordadas.
- No se presenta una característica como compatible con Dreamcast sin validación destino.
- La importación conserva los nodos auxiliares, targets animables no joint y los modos `STEP`, `LINEAR` y `CUBICSPLINE`; toda conversión se informa con su alcance.
- La validación distingue identidad recuperada/asignada/ambigua de compatibilidad con la herramienta y el destino, y reporta referencias de malla/binding no resueltas.

## Etapa 6 — Runtime y exportación Dreamcast

**Trabajo futuro:** runtime/backend KGL/PVR, empaquetado y validación en emulador/hardware pertinente.

**Criterios de salida:**

- Escena y recursos de alcance acordado exportan y ejecutan en destino.
- Reporte de capacidades, advertencias, errores y conversiones.
- Referencias ausentes bloquean el paquete; recursos externos se resuelven o copian al paquete y se informan conversiones, limitaciones y pérdidas.
- Memoria y límites medidos frente al perfil objetivo.
- Validación de exportación: recursos raíz resueltos por UUID, cierre transitivo completo, externos resueltos/incorporados, formatos e integridad comprobados, conversiones exitosas, capacidades Dreamcast validadas y manifiesto runtime final verificado. Dependencias obligatorias ausentes/conversiones fallidas bloquean el paquete.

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

