# Propuesta de implementación de 7C · Editor de superficies transitables

**Pendiente de autorización expresa.** Los [contratos A-140 a A-142](docs/PROJECT_FORMAT.md#contratos-espaciales-de-escena) están aprobados. El alcance, la división del trabajo y las pruebas siguientes se proponen para revisión. No se ha iniciado el desarrollo.

## 1. Resultado esperado

En una copia de trabajo de un proyecto de Windows, crear y editar una calle, una pasarela y un tercer piso en las mismas X/Z. Identificar y seleccionar cada apoyo incluso si otro lo oculta. Asociar la pasarela a una entidad, mover el conjunto, desvincular y reabrir sin perder identidad ni ubicación. Demostrar que solo las definiciones confirmadas se convierten en contenido permanente.

Se propone cubrir los fundamentos de 7B-01 a 7B-07 y la parte de autoría, integridad y regresión de 7B-33, 7B-35, 7B-36 y 7B-40. La aceptación se limitaría al subconjunto probado del [contrato funcional](docs/PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139).

## 2. Componentes que se propone ampliar

| Área existente | Cambio futuro y responsabilidad |
|---|---|
| `src/scene/Scene.h` y `Scene.cpp` | Incorporar definiciones de escena, consulta por identidad, validación de relaciones y evaluación global sin Qt ni viewport. Mantener separados los árboles de entidades y de nodos importados. |
| `src/scene/StaticModel.h` y `src/editor/Geometry.cpp` | Consultar forma y transformaciones disponibles para proponer candidatos. Evitar dependencias del modelo neutral hacia buffers gráficos o selección de pantalla. |
| `src/editor/Viewport.cpp`, `Manipulator.cpp` y `EditorCamera.cpp` | Dibujar superposiciones, seleccionar entre alturas y previsualizar gestos. La cámara solo afecta al encuadre y a la selección. |
| `src/editor/Hierarchy.cpp`, `Entities.cpp` y `MainWindow.cpp` | Integrar selección y navegación entre anclaje y superficies, inspector, comandos de edición y seguimiento de cambios. |
| `src/editor/Scenes.cpp` y `Projects.cpp` | Presentar versión, acceso e impacto de actualizar. Conservar Guardar, Descartar y Cancelar, y la composición activa ante fallos. |
| `src/store/Project.h`, `SceneCodec.h` y `SceneCodec.cpp` | Diferenciar versiones por escena, conservar datos existentes y validar unicidad en todo el proyecto. Adaptar lectura, escritura, duplicación y eliminación. |
| `src/store/Store.cpp` | Integrar validación de candidatos, exclusividad, respaldo, registro previo, publicación y comprobación posterior. Mantener la recuperación de 6E. |

## 3. Secuencia propuesta y condiciones de avance

### Incremento 1 · Modelo neutral

Representar conceptualmente una superficie mediante UUID, escena propietaria, geometría editable, asociación opcional, nivel opcional y relaciones con huecos y exclusiones. Conservar la procedencia que permita distinguir lo manual de lo generado. Resolver referencias con clase, proyecto, escena y UUID. Validar tanto la escena activa como las demás escenas vigentes antes de publicar. Distinguir referencias externas válidas de destinos ausentes, ambiguos o incompatibles.

Probar primero rectángulos, polígonos planos convexos y cóncavos y planos inclinados. Un hueco retira apoyo y una exclusión restringe el uso. Mantener separados contornos autoritativos, geometría mundial evaluada y representaciones de visualización reconstruibles. La vista de nivel y el ajuste de colocación son preferencias locales. Cambiar la altura de referencia de un nivel no mueve sus miembros.

**Salida propuesta.** Construir sin ventana tres apoyos superpuestos con cotas positivas y negativas, distinguirlos por identidad y detectar degeneraciones y colisiones de UUID entre escenas.

### Incremento 2 · Asociaciones y operaciones reversibles

Aplicar [A-141](docs/SCENE_MODEL.md#identidad-y-cambios-de-espacio) con las convenciones provisionales actuales. Evaluar los padres y la entidad una vez. Si se obtiene geometría de una instancia importada, distinguir su desplazamiento y raíz de la transformación de entidad. No volver a aplicarlos sobre el contorno ya convertido. Verificar traslación, giro, escala por eje y cambio de padre. Ante un cambio relevante, reevaluar la compatibilidad sin sobrescribir la definición local.

Al cambiar de anclaje, comparar la geometría global previa con la que produciría la conversión. Si no es representable, rechazar o solicitar resolución explícita antes de modificar. Al borrar un anclaje o regenerar, mostrar dependientes y consecuencias. Conservar el estado previo si se cancela. Duplicar con identidades nuevas y correspondencias internas, manteniendo referencias externas válidas.

Proponer un comando de historial por gesto confirmado o cambio relacionado. Capturar identidad, asociación, contorno y vínculos afectados antes y después. Deshacer y rehacer recuperan esos estados sin asignar otro UUID. Cancelar una previsualización no agrega historial. Recuperar el estado limpio al volver al punto guardado. El historial de sesión no sustituye la recuperación en disco ni revierte automáticamente una migración publicada.

**Salida propuesta.** Comparar las mismas posiciones mundiales al asociar, reasociar y desvincular. Deshacer una duplicación y rehacerla con los mismos UUID de copia.

### Incremento 3 · Persistencia antes de habilitar la edición permanente

1. Reconocer versión por documento. Abrir v1 sin escribir ni crear superficies. Presentar el alcance de la actualización al solicitar guardar contenido espacial en una v1. Sin autorización, conservar disco y trabajo pendiente. Resolver por separado la política para escenas nuevas.
2. Antes de convertir, verificar acceso, instantánea, dependencias, versiones y datos desconocidos. Bloquear escrituras inseguras, incluso al duplicar o eliminar. Preparar respaldo verificable y plan recuperable de [A-138](docs/PROJECT_FORMAT.md#pe-10-integridad-y-recuperación).
3. Registrar la operación antes de aplicar cambios. Preparar una revisión v2 y verificar UUID, jerarquías, transformaciones, configuraciones, metadatos y referencias, incluidas las no resueltas. Conservar las demás escenas en sus versiones. La actualización no duplica contenido. Guardar apoyos confirmados y separar derivados.
4. Revalidar manifiesto, revisiones y exclusividad antes de publicar. Comprobar el conjunto publicado antes de indicar éxito o retirar evidencia. Ante interrupción, recuperar únicamente el estado acreditado. Si hay ambigüedad, mantener evidencia y bloquear la escritura afectada.
5. Reabrir en otro proceso. Contrastar datos neutrales y comprobar que una escena v1 vecina conserva sus bytes. Probar administrar, renombrar, copiar y eliminar sobre copias mixtas sin actualizar implícitamente las demás.

**Salida propuesta.** Demostrar publicación recuperable, preservación de extensiones o bloqueo seguro y rechazo de v2 por el editor de 6E.

### Incremento 4 · Herramientas de autoría

- **Creación manual.** Elegir nivel o dejarlo sin asignar, dibujar un contorno en el viewport y ajustar dimensiones, vértices e inclinación en el inspector. Permitir editar huecos y exclusiones con visualización diferenciada. Separar confirmar, cancelar y ocultar.
- **Selección.** Mostrar los apoyos de la entidad y los independientes en la jerarquía sin convertirlos en entidades. Sincronizar inspector y viewport. Ofrecer selección de candidatos superpuestos e aislamiento por nivel y mostrar identidad, anclaje, espacio de edición y problemas.
- **Generación.** Al seleccionar un cubo, plano o plataforma rectangular, activar el control del inspector para previsualizar una cara superior candidata. Verificar orientación y escala antes de confirmar. Permitir generación simple de huecos y exclusiones con controles distintos. Confirmar crea definiciones editables propias. Cambiar el recurso visual no las reemplaza.
- **Regeneración.** Identificar qué definiciones se afectarían, mostrar ediciones y referencias en riesgo y exigir resolución explícita. Desactivar el control solicita eliminar las generadas correspondientes. Las manuales se conservan. No adoptar un candidato por semejanza.
- **Diagnósticos.** Mostrar escena, superficie, entidad y operación afectadas, causa, impacto y acciones seguras. Distinguir contorno inválido, conversión imposible, apoyo incompatible, recurso ausente, UUID duplicado y evidencia insuficiente. Facilitar localizar el elemento y revisar el plan. Admitir pendientes funcionales preservables sin autorizar escrituras estructuralmente inseguras.

**Salida propuesta.** Completar el ejemplo de tres alturas desde la interfaz y repetirlo tras reabrir.

## 4. Verificación automatizada propuesta

Usar proyectos temporales descartables y conservar intactos los ejemplos y las suites base. Los nombres indican antecedentes para diseñar casos adicionales.

| Grupo | Casos y resultado exigido |
|---|---|
| Modelo y transformación, sobre SceneTest y ManipulationTest | Superposición, pendiente, escala no uniforme, padre girado, raíz importada, conversión incompatible y contornos degenerados. Comparar geometría y referencias antes y después. Sin doble transformación ni aproximación silenciosa. |
| Editor, sobre EntitiesTest y SceneUiTest | Alternar selección y niveles sin ensuciar la escena. Confirmar, cancelar, duplicar, deshacer, rehacer y restaurar el punto limpio. Regenerar con dependencias y comprobar que sobrevive lo manual. |
| Persistencia, sobre SceneStoreTest | Comparar bytes antes y después de abrir v1 y cancelar. Actualizar una escena, conservar otra en v1, reabrir, remapear una copia y rechazar UUID repetidos entre escenas. Incluir versiones desconocidas y extensiones con huella válida. |
| Interrupciones, sobre ProcessTest, IntegrityTest y EvidenceTest | Interrumpir preparación, publicación, verificación y recuperación. Alterar respaldo o registro en copias de ensayo. Comprobar dos reaperturas, conflicto externo, lector concurrente y rechazo de segundo escritor. Nunca publicar un conjunto parcial como válido. |
| Compatibilidad inversa | Ejecutar el lector y el editor 6E identificados por versión sobre copias con v2 real y proyecto mixto. Exigir rechazo seguro de lo incompatible, sin perder el trabajo activo ni modificar documentos. Comparar huellas. Registrar falta de evidencia si el binario anterior no está disponible. |

## 5. Aceptación manual y regresión

| Paso | Acción del evaluador | Resultado observable |
|---|---|---|
| 1 | Abrir una copia v1, inspeccionar y cancelar la actualización. | Sin superficies nuevas ni escritura en disco. |
| 2 | Crear calle, puente y piso superior. Aislar niveles y elegir el inferior. | Tres apoyos distinguibles y selección estable aunque se superpongan. |
| 3 | Generar en un cubo, editar el contorno y añadir un hueco y una exclusión. | Visualización diferenciada y recurso original intacto. |
| 4 | Mover y girar el padre, cambiar el anclaje y desvincular. | Sigue al padre mientras corresponde y conserva geometría mundial en cada conversión válida. |
| 5 | Provocar una incompatibilidad y cancelar una eliminación con dependientes. | Diagnóstico localizable, identidad y datos conservados. |
| 6 | Duplicar, deshacer, rehacer, autorizar actualización y guardar. | Copia independiente, historial coherente y mismo UUID para la escena actualizada. |
| 7 | Cerrar y abrir en otro proceso y comprobar también la escena vecina. | Ediciones equivalentes y versiones coexistentes sin migración colateral. |

Repetir en Release las [13 suites de 6E](resultados6E/ctest.txt) y registrar los resultados nuevos por separado. Revisar selección, manipulación, importación glTF/GLB, catálogo ausente, historial, preferencias y Guardar, Descartar y Cancelar. Comparar con la [campaña de recuperación](INFORME_ETAPA6E.md) y medir tamaño, tiempo de apertura y guardado, memoria y revisiones acumuladas. Examinar el margen ante los 16 MiB provisionales sin convertirlo en presupuesto definitivo.

Registrar revisión, herramientas, entorno, datos de entrada, pasos, esperado, observado, evidencia, incidencias y omisiones por decisión. Una prueba parcial no demuestra el contrato completo.

## 6. Exclusiones y decisiones para revisión

Se propone diferir plantillas versionadas, terrenos complejos, selección avanzada de caras y detección de regiones en glTF, división y fusión avanzadas, volúmenes complejos, plataformas en ejecución, casillas tácticas, ocupación, navegación, conexiones, combate, IA, físicas, guardado de partidas y exportación a Dreamcast. Estas exclusiones de alcance conservan A-139.

- **P-161.** Revisar identidad de elementos auxiliares, impacto entre escenas y opciones ante pérdida de anclaje. El riesgo es romper vínculos externos al copiar.
- **P-162.** Aprobar el subconjunto geométrico, criterio de cara superior, representabilidad, tolerancias y pruebas numéricas antes de elegir métodos. La escala no uniforme puede impedir una conversión fiel.
- **P-163.** Revisar esquema v2, versión inicial de escenas nuevas, experiencia de autorización, manejo de proyectos mixtos y conservación de respaldos. El crecimiento de revisiones y el rechazo por lectores antiguos requieren ensayos específicos.

El cierre futuro requeriría matriz de resultados, limitaciones y revisión del autor. **7C no ha comenzado y requiere autorización explícita.**
