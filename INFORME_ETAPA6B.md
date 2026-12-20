# Enlace Nocturno Editor · Informe de la etapa 6B

20 de diciembre de 2026 · Rama `Interfaz_grafica` · Base `6996a9f`

## 1. Resumen ejecutivo

**La consolidación documental de 6B está completa. La implementación de 6C sigue sin iniciar.** A-138 registra las diez decisiones aprobadas sobre persistencia de autoría. La [hoja de ruta del prototipo](docs/ROADMAP.md#persistencia-del-prototipo-de-windows) incluye objetivos y criterios de salida propuestos para 6C, 6D y 6E. La etapa 6 del plan general sigue dedicada a Dreamcast.

El [prototipo de Windows](PROTOTIPO.md) permite componer escenas e importar modelos estáticos en memoria. Al cerrar se pierden las ediciones. Los documentos describen cómo deberá funcionar el guardado futuro. Esta entrega no incluye código, pruebas de ejecución, bibliotecas, esquemas definitivos ni cambios en DreamSDK.

## 2. Documentos modificados

| Documento oficial | Cambio principal |
|---|---|
| [README](README.md#estado-del-prototipo-de-windows) | Estado del prototipo, evidencia de las etapas 3 a 5 y alcance de 6A y 6B. |
| [Arquitectura](docs/ARCHITECTURE.md#autoridades-y-persistencia-de-autoría) | Responsabilidades del proyecto, catálogo, escena, persistencia, importación, viewport y exportación. |
| [Formato de proyecto](docs/PROJECT_FORMAT.md#sistema-de-persistencia-de-proyectos-y-catálogos-a-138) | Contrato lógico completo de las diez decisiones. Organización ilustrativa y límites del almacenamiento. |
| [Modelo de escenas](docs/SCENE_MODEL.md#persistencia-de-escenas) | Equivalencia al reabrir, instancias, jerarquías, transformaciones y efecto de los cambios de edición. |
| [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md#a-138--sistema-de-persistencia-de-proyectos-y-catálogos) | Registro A-138, enlaces individuales PE y pendientes técnicos. |
| [Hoja de ruta](docs/ROADMAP.md#persistencia-del-prototipo-de-windows) | Secuencia futura del prototipo y relación con las etapas arquitectónicas sin renumerarlas. |

## 3. Decisiones incorporadas

El proyecto tendrá manifiesto y una escena por documento. Cada catálogo conservará un manifiesto y un documento por recurso. Ambos usarán JSON modular versionado. Se conservarán originales y dependencias, identidad, evidencia, correspondencias y ediciones que no puedan reconstruirse. La caché podrá regenerarse sin asignar UUID.

La primera escritura de 6C ya deberá permitir recuperación. Cada autoridad tendrá acceso independiente. Si una operación conjunta no permite recuperar un estado coherente, deberá rechazarse antes de cambiar datos autoritativos. La etapa 6E ampliará la cobertura de fallos.

## 4. Matriz de trazabilidad

| Decisión de A-138 | Antecedentes del [registro](docs/TECHNICAL_DECISIONS.md#decisiones-aprobadas) | Aplicación y límite |
|---|---|---|
| [PE-01](docs/PROJECT_FORMAT.md#pe-01-formato-de-proyectos-y-escenas) | A-01 a A-04, A-07, A-25, A-35, A-40 | JSON de autoría y binarios separados. La exportación conserva su propio contrato. |
| [PE-02](docs/PROJECT_FORMAT.md#pe-02-persistencia-de-catálogos) | A-20, A-29 a A-33, A-35, A-38, A-62, A-65 y A-66 | Cada catálogo administra sus identidades. Sin catálogo principal obligatorio. SQLite queda como posible índice futuro. |
| [PE-03](docs/PROJECT_FORMAT.md#pe-03-originales-y-representaciones-derivadas) | A-23, A-24, A-30 a A-34, A-37, A-49, A-98 a A-101 | Copia intacta, datos permanentes y derivados por destino. Un cambio del original genera diagnóstico. |
| [PE-04](docs/PROJECT_FORMAT.md#pe-04-organización-física) | A-07, A-11, A-64 a A-72 | Vínculos y localizadores independientes. Trasladar preserva la autoridad. Clonar una autoridad independiente tiene otra semántica. |
| [PE-05](docs/PROJECT_FORMAT.md#pe-05-primitivas-geométricas) | A-14, A-29, A-62, A-65 a A-67, A-73 a A-76 | El catálogo integrado y sus generadores versionados amplían los antecedentes. Los parámetros geométricos pertenecen al recurso. |
| [PE-06](docs/PROJECT_FORMAT.md#pe-06-identidades-y-correspondencias) | A-10, A-21, A-22, A-26 a A-28, A-37, A-41, A-46, A-49, A-51 a A-55, A-60 a A-68, A-97 a A-101 | Ámbitos, pares de UUID, nodos persistentes, materiales generados e instancias explícitas. Reapertura, importación, regeneración y actualización son operaciones distintas. |
| [PE-07](docs/PROJECT_FORMAT.md#pe-07-estado-del-editor) | A-06, A-17, A-40 | Ocultación y bloqueo se comparten y modifican el documento. Cámara, selección y otras preferencias son locales. El historial de edición es de sesión. |
| [PE-08](docs/PROJECT_FORMAT.md#pe-08-versionado-y-compatibilidad) | A-16, A-18, A-35, A-36, A-41, A-52, A-75, A-80 | Formato por tipo, precisión, lectura segura y migración explícita. Las convenciones matemáticas siguen siendo provisionales. |
| [PE-09](docs/PROJECT_FORMAT.md#pe-09-acceso-y-concurrencia) | A-65, A-66, A-69 a A-76, A-92, A-94 | Un escritor y múltiples lectores por autoridad. Verificar identidad y precondiciones sin sobrescribir conflictos. |
| [PE-10](docs/PROJECT_FORMAT.md#pe-10-integridad-y-recuperación) | A-39, A-74, A-80, A-93 a A-96 | Guardado manual seguro en siete pasos. Completar o revertir con evidencia suficiente. Ante ambigüedad, conservar datos y bloquear escrituras afectadas. |

## 5. Pendientes técnicos

Se agruparon las cuestiones nuevas en siete entradas consecutivas del [registro de pendientes](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes). Esta agrupación organiza trabajo futuro sin aprobar soluciones adicionales.

| ID | Cuestión abierta |
|---|---|
| P-154 | Biblioteca C++ y reglas comprobables de lectura y escritura JSON. |
| P-155 | Verificación de originales y dependencias y opción de vincular fuentes sin copia. |
| P-156 | Evidencia de regeneración segura e invalidación de cachés por versión y destino. |
| P-157 | Traslados entre raíces y coordinación de vínculos y proyectos compartidos. |
| P-158 | Distribución, parámetros y compatibilidad de los generadores del catálogo básico. |
| P-159 | Exclusividad efectiva, detección de cambios externos y recuperación de acceso. |
| P-160 | Durabilidad, respaldos, autoguardado y recuperación de sesiones. |

Se actualizó el alcance restante de P-01, P-05, P-06, P-16, P-19, P-29 y P-42. Se conservaron sus números y todos los pendientes anteriores. En particular, el formato del journal, la coordinación, la publicación y la retención siguen abiertos en P-61 a P-69.

## 6. Contradicciones, ambigüedades y evidencia ausente

- **Estado del editor.** El README anterior dejaba en duda el inicio de la implementación. Los informes de [entidades](INFORME_ETAPA3.md), [biblioteca](INFORME_ETAPA4.md) e [importación](INFORME_ETAPA5.md) documentan un prototipo funcional. El alcance de unicidad comprobado en la etapa 3 era la escena en memoria. Falta verificarlo en todo el proyecto. La etapa 5 tampoco demuestra una instancia persistente de A-51 ni una tabla durable de correspondencias.
- **Formato y versiones.** El texto anterior dejaba la elección entre JSON y SQLite abierta. PE-01 y PE-02 deciden el formato inicial. A-35 distingue el esquema de cada tipo de documento de una versión de esquema individual por recurso. Falta precisar la evolución de cada esquema. La mención histórica de JSON como candidato en N-38 se conserva en su contexto de scripts y escenas antiguas. No se modificó A-134.
- **Referencias y fuentes externas.** A-07 y A-11 mencionan rutas relativas. A-67 y A-69 a A-72 separan la referencia lógica del localizador del catálogo. PE-04 admite localizadores absolutos y alternativos. A-24 contempla recursos vinculados. PE-03 exige copia durante la importación inicial. Queda por precisar cómo comprobar cambios en el origen externo frente a la copia conservada y cómo admitir fuentes sin copia. Un catálogo externo puede contener originales copiados.
- **Nodos e instancias.** PE-06 exige identidad persistente de nodos de modelos importados. La visibilidad de cada elemento en el catálogo y la representación concreta siguen abiertas. A-51 distingue la instancia de su entidad y su definición. P-24 y P-28 dejan pendiente su esquema y si necesita un identificador persistente propio con ámbito específico. No se añadió un UUID por analogía. Tampoco se cerraron P-03, P-04, P-21 o P-25.
- **Evidencia experimental.** La [investigación inicial](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY.md) observó UUID copiados al duplicar o separar. El [seguimiento](research/BLENDER_GLTF_SUBRESOURCE_IDENTITY_FOLLOWUP.md) documentó pérdida de identificadores al reconstruir Actions e imágenes y varios usos por imagen. Es evidencia acotada para A-37, sin garantía de reconciliación universal. No se encontró en el workspace un informe independiente de 6A. Su conclusión se registra según el encargo, sin atribuirle mediciones.
- **Numeración heredada.** El registro pasa de A-55 a A-60 sin entradas para A-56 a A-59 ni explicación localizada. A-87 está absorbida por A-80 y A-92. P-32 a P-35 figuran integrados en P-36 a P-38. Se conservaron esos antecedentes y huecos sin reconstruir decisiones.

## 7. Preparación de la etapa 6C

**Alcance documental definido, autorización de implementación pendiente.** La [propuesta de 6C](docs/ROADMAP.md#etapa-6c--proyectos-y-catálogos) cubre el modelo neutral, catálogos independientes del viewport, creación y apertura, importación con copia, identidad, acceso y recuperación desde la primera escritura. El caso del faro y dos catálogos es una prueba propuesta. No se ejecutó.

[6D](docs/ROADMAP.md#etapa-6d--escenas) deberá comprobar la equivalencia de escenas reabiertas y [6E](docs/ROADMAP.md#etapa-6e--integridad-y-recuperación) ampliará la inyección de fallos y las mediciones. No se eligieron nombres ni extensiones definitivos, biblioteca, procedimiento de bloqueo ni protocolo físico de recuperación.

## 8. Verificaciones documentales

- Lectura íntegra de los seis documentos oficiales, los dos estudios de identidad, la guía del prototipo y los tres informes de etapas. Se contrastó el contenido disponible en el árbol de trabajo, incluidos los archivos ya preparados.
- A-138 y PE-01 a PE-10 estaban disponibles. Tras la actualización hay diez entradas PE y diez secciones correspondientes, sin duplicación de identificadores. Se verificaron 133 registros A y 156 registros P únicos.
- Se comprobaron 353 enlaces locales en los doce archivos revisados, incluidos los anclajes internos. Sin destinos faltantes. Se cotejaron los requisitos con las decisiones anteriores y se separaron las pruebas propuestas de las capacidades comprobadas.
- `git diff --check` sin errores. Se conservaron los finales LF del árbol original. Git advierte de una posible conversión futura a CRLF por su configuración local. No se cambió la configuración del usuario.
- Sin compilaciones ni pruebas de software. El alcance de estas verificaciones es exclusivamente documental.

## 9. Estado final de Git

| Comprobación | Resultado |
|---|---|
| Rama y HEAD | `Interfaz_grafica`, un commit por delante de la referencia local `origin/Interfaz_grafica`. HEAD permanece en `6996a9feedabbd87b5f3e470a13eaf557170c005`. |
| Índice | Se conservaron los 34 archivos preparados previamente. SHA-256 de `.git/index` antes y después, `7FB24BD69C8C96764483FD3CD24B94913AECF59AA126289D9C58878278F1AA7D`. |
| Árbol de trabajo | Seis documentos oficiales modificados sin preparar. Al inicio no había cambios sin preparar. |
| Archivos nuevos sin seguimiento | `INFORME_ETAPA6B.md` y `cambios_persistencia.diff`. |
| Operaciones | Sin cambios adicionales en código, CMake, dependencias, informes previos ni prototipos. Sin preparación de archivos, commits ni push. |

Git detectó una diferencia de propietario. Se indicó el repositorio de confianza solo en las invocaciones de Git para esta carpeta, sin modificar la configuración global.

## 10. Diff exclusivo

[Descargar el parche de los seis documentos](cambios_persistencia.diff) · 275 líneas añadidas y 90 eliminadas. Se generó contra el índice previo, que coincidía con los seis documentos al inicio. Excluye los cambios preparados de la etapa 5, este informe y el propio parche. Las comprobaciones de aplicación sobre el índice y de reversión sobre el árbol actualizado pasaron en modo `--check`, sin aplicar el parche.

**La implementación de la etapa 6C queda a la espera de autorización expresa.**
