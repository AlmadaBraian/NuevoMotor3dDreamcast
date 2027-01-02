# Enlace Nocturno · Informe de la etapa 7B

## 1. Resumen ejecutivo

Se consolidó **A-139 — Sistema espacial, transitabilidad y movimiento** en los seis documentos oficiales. Las 40 decisiones ratificadas tienen especificación, referencia individual y criterio observable. La escena comparte apoyos explícitos entre exploración y combate. La cuadrícula derivada permite recorridos independientes a distintas alturas. La preparación del encuentro precede al primer turno.

El resultado es documental. Se registraron once pendientes nuevos, incluidos tres contratos propuestos antes de 7C. Ninguno queda aprobado técnicamente. El prototipo comprobado sigue en 6E.

## 2. Estado inicial y final de Git

| Dato | Resultado |
|---|---|
| Directorio | `C:\DreamSDK2025\DreamSDK\home\54117\Interfaz_grafica_windows` |
| Rama y seguimiento | `Interfaz_grafica` y `origin/Interfaz_grafica`, sin cambio de rama |
| Revisión inicial y final | `aa6164658a274d1ae29309f5d7589fc0ef46c7cf` |
| Primera consulta | Sin cambios en archivos seguidos ni en el índice. Solo `AUDITORIA_CONSISTENCIA_7B.md` sin seguimiento. |
| Al retomar y antes de editar | Se añadieron como fuentes locales sin seguimiento `Combate_7B.md` y `Combate_7B.html`. Los tres archivos se conservaron intactos. Los seis objetos Git coincidían con los de la auditoría. |
| Entrega | Seis documentos seguidos modificados sin preparar, las tres fuentes previas y dos entregables nuevos sin seguimiento. Índice sin cambios. Sin commit ni push. |

Git exigió reconocer el directorio por la diferencia de propietario. Se utilizó una excepción de `safe.directory` limitada a cada comando, sin cambiar la configuración global.

## 3. Documentos consultados

Se aplicó el orden de autoridad confirmado por el autor.

1. `DECISIONES_FUNCIONALES_7B.md`, archivo ratificado de Descargas. Su advertencia inicial corresponde al estado anterior a la ratificación. Es la referencia funcional de 7B-01 a 7B-40. La matriz indica la línea de cada encabezado en esa copia.
2. Los seis documentos oficiales de la sección 4, leídos en su versión de partida. Se conservaron los contratos anteriores, las exclusiones y los pendientes abiertos.
3. `AUDITORIA_CONSISTENCIA_7B.md`, matriz de 40 filas y hallazgos H-01 a H-08, para contraste y trazabilidad.
4. [Informe 6C](INFORME_ETAPA6C.md), [informe 6D](INFORME_ETAPA6D.md), [informe 6E](INFORME_ETAPA6E.md), informe 7A adjunto como `Pasted text.txt` y auditoría de combate `Combate_7B.md`. La copia HTML se conservó como material complementario. Se usó el Markdown para el contraste histórico.

| Fuente identificada por contenido | SHA-256 |
|---|---|
| Decisiones ratificadas | `0c6a2bef8b53ec61d551dd25d94255a5ab90386fbb1fd63a973b819dfef75dc1` |
| Auditoría de consistencia | `af15d43106c6ce46172dc3475b9aeb75799c55bca85459566f5673b47b145dbd` |
| Informe 7A | `61c7760e0096eb881c11998c8c64c2acb688379785dca6c62a41e1561c947eb8` |
| Auditoría de combate en Markdown | `4462bd0fc0348f506eb2eb0c9914d85c553ef2dacc88c387349d78b42b034860` |

Las huellas de 7A y combate coinciden con las consignadas en la auditoría. 7A describe una investigación sobre `e53cf1d` con trabajo local hasta 6E. La auditoría de combate cita la base actual `aa61646`. Los antecedentes de `Motor_rpg_3d` corresponden a `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`.

## 4. Documentos modificados

| Documento | Resultado |
|---|---|
| [README](README.md#estado-del-prototipo-de-windows) | Estado hasta 6E, investigación 7A, consolidación 7B, alcance y acceso a A-139. |
| [Formato de proyecto](docs/PROJECT_FORMAT.md#sistema-espacial-transitabilidad-y-movimiento-a-139) | Referencia principal, cinco bloques, seis clases de datos, excepciones, recomendaciones y aplicación conjunta. |
| [Modelo de escenas](docs/SCENE_MODEL.md#espacio-transitable-de-la-escena) | Propiedad, anclaje, apoyos, restricciones, niveles, posiciones, huellas, transporte, reservas y regiones. |
| [Arquitectura](docs/ARCHITECTURE.md#sistema-espacial-en-el-modelo-neutral) | Responsabilidades neutrales, integración y [antecedentes con límites de evidencia](docs/ARCHITECTURE.md#14-antecedentes-espaciales-y-de-combate). |
| [Decisiones técnicas](docs/TECHNICAL_DECISIONS.md#a-139--sistema-espacial-transitabilidad-y-movimiento) | Registro de A-139, enlaces individuales, pendientes y propuestas. |
| [Hoja de ruta](docs/ROADMAP.md#sistema-espacial-del-prototipo-de-windows) | Resultados 6C–6E y criterios de entrada y salida para 7A–7G, independientes del plan general. |

## 5. Matriz de trazabilidad individual

Las 40 filas comparten el estado **aprobada y documentada**. Los enlaces conducen al contrato de cada decisión. La columna de origen remite al archivo ratificado. El pendiente indica el principal punto de revisión. La última columna propone una comprobación futura, sin atribuirle ejecución ni resultado.

| Decisión | Línea de origen | Contrato o antecedente | Pendiente | Criterio observable futuro |
|---|---:|---|---|---|
| [7B-01 — Superficies explícitas](docs/PROJECT_FORMAT.md#7b-01--superficies-explícitas) | 11 | A-01–A-05, A-16 | P-161 | Superponer calle y pasarela sin que la malla cree apoyo ni bloqueo. |
| [7B-02 — Identidad y asociación](docs/PROJECT_FORMAT.md#7b-02--identidad-y-asociación) | 16 | A-15, A-26, A-60 | P-161 | Mover una entidad con dos apoyos sin cambiar otra instancia del recurso. |
| [7B-03 — Geometría extensible](docs/PROJECT_FORMAT.md#7b-03--geometría-extensible) | 21 | A-16, P-03 | P-162 | Editar una pendiente sin perder identidad y diagnosticar un contorno degenerado. |
| [7B-04 — Generación desde objetos](docs/PROJECT_FORMAT.md#7b-04--generación-desde-objetos) | 28 | A-49, PE-03, PE-10 | P-162 | Generar desde el inspector, editar, deshacer y regenerar sin borrar lo manual. |
| [7B-05 — Huecos y exclusiones](docs/PROJECT_FORMAT.md#7b-05--huecos-y-exclusiones) | 35 | D-31/32, P-14 | P-162 | Distinguir falta de suelo y prohibición al colocar un escritorio con apoyo superior. |
| [7B-06 — Niveles organizativos](docs/PROJECT_FORMAT.md#7b-06--niveles-organizativos) | 42 | A-06, PE-07 | P-169 | Aislar un nivel y variar su cota de referencia sin mover a sus miembros. |
| [7B-07 — Posición contextual](docs/PROJECT_FORMAT.md#7b-07--posición-contextual) | 47 | A-16, D-50 | P-162 | Pasar bajo el puente conservando el apoyo inferior y la posición relativa. |
| [7B-08 — Plantillas espaciales](docs/PROJECT_FORMAT.md#7b-08--plantillas-espaciales) | 54 | A-37, A-67 | P-169 | Actualizar una instancia de plantilla y desvincular otra preservando personalizaciones. |
| [7B-09 — Cuadrícula común](docs/PROJECT_FORMAT.md#7b-09--cuadrícula-común) | 63 | IN-09, PE-07 | P-164 | Variar la guía personal sin cambiar la cuadrícula táctica común. |
| [7B-10 — Identidad contextual](docs/PROJECT_FORMAT.md#7b-10--identidad-contextual) | 68 | A-60, A-63 | P-164 | Regenerar con las mismas entradas y detectar incompatibilidad al girar la retícula. |
| [7B-11 — Cobertura geométrica](docs/PROJECT_FORMAT.md#7b-11--cobertura-geométrica) | 73 | A-73–A-76 | P-164 | Comparar las tres políticas y distinguir candidata, compatible y disponible. |
| [7B-12 — Centro obligatorio](docs/PROJECT_FORMAT.md#7b-12--centro-obligatorio-alternativa-a-elegida) | 80 | A-16, IN-09 | P-164 | Rechazar un centro en un hueco aunque se alcance el porcentaje mínimo. |
| [7B-13 — Direcciones y adyacencia](docs/PROJECT_FORMAT.md#7b-13--direcciones-y-adyacencia) | 87 | D-46, P-104 | P-165 | Aplicar las tres reglas de esquina y rechazar una diagonal con trayectoria obstruida. |
| [7B-14 — Costo uniforme](docs/PROJECT_FORMAT.md#7b-14--costo-uniforme-alternativa-a-elegida) | 94 | A-119, P-78 | P-165 | Comparar pasos ordinarios equivalentes en dos terrenos y el costo propio de un salto. |
| [7B-15 — Patrones de ocupación](docs/PROJECT_FORMAT.md#7b-15--patrones-de-ocupación) | 101 | A-105, A-121 | P-165 | Validar la huella en L de un aliado como una instancia sin multiplicar costo ni acciones. |
| [7B-16 — Rotación de patrones](docs/PROJECT_FORMAT.md#7b-16--rotación-de-patrones) | 108 | A-16, P-03 | P-165 | Rechazar un giro de 90° bloqueado sin alterar orientación previa ni patrón. |
| [7B-17 — Ocupación multisuperficie](docs/PROJECT_FORMAT.md#7b-17--ocupación-multisuperficie) | 115 | A-16, P-104 | P-165 | Probar desnivel en una rampa y dos apoyos compatibles frente a pisos inconexos. |
| [7B-18 — Conectividad híbrida](docs/PROJECT_FORMAT.md#7b-18--conectividad-híbrida) | 124 | D-46, PE-03 | P-166 | Recalcular una unión suelo-rampa conservando exclusiones y saltos explícitos. |
| [7B-19 — Direcciones independientes](docs/PROJECT_FORMAT.md#7b-19--direcciones-independientes) | 131 | P-104 | P-166 | Habilitar bajada sin deducir ascenso y excluir solo un sentido automático. |
| [7B-20 — Accesos y destinos](docs/PROJECT_FORMAT.md#7b-20--accesos-y-destinos) | 136 | D-50 | P-166 | Comparar un acceso continuo ancho con sus centros tácticos y destinos alternativos. |
| [7B-21 — Disponibilidad dinámica](docs/PROJECT_FORMAT.md#7b-21--disponibilidad-dinámica) | 141 | A-120, D-21/22 | P-166 | Cerrar una puerta tras planificar sin interrumpir una ejecución protegida. |
| [7B-22 — Superficies móviles](docs/PROJECT_FORMAT.md#7b-22--superficies-móviles) | 148 | D-46, AU-09 | P-167 | Trasladar pasajeros conservando posición local y actualizar conexiones al llegar. |
| [7B-23 — Transporte táctico](docs/PROJECT_FORMAT.md#7b-23--transporte-táctico) | 155 | IN-09, P-79 | P-167 | Contrastar ascensor alineado y plataforma lateral sin inventar otra retícula. |
| [7B-24 — Trayectorias especiales](docs/PROJECT_FORMAT.md#7b-24--trayectorias-especiales) | 162 | A-120, AU-10 | P-166 | Sincronizar un salto con audio y animación y respetar los puntos permitidos. |
| [7B-25 — Validación espacial y excepciones](docs/PROJECT_FORMAT.md#7b-25--validación-espacial-y-excepciones) | 169 | D-31/32, P-14 | P-166 | Rechazar un paso insuficiente en altura y comprobar los extremos de un teletransporte. |
| [7B-26 — Cambio de modalidad](docs/PROJECT_FORMAT.md#7b-26--cambio-de-modalidad) | 178 | D-21/23/27, IN-08 | P-168 | Iniciar por evento, validar en conjunto y retornar una vez sin liberar bloqueos ajenos. |
| [7B-27 — Despliegue interactivo](docs/PROJECT_FORMAT.md#7b-27--despliegue-interactivo) | 183 | A-135, IN-05 | P-168 | Probar despliegue mixto revisable y falta de espacio sin omitir obligatorios. |
| [7B-28 — Ocupación y paso](docs/PROJECT_FORMAT.md#7b-28--ocupación-y-paso) | 188 | D-47, A-129 | P-165 | Permitir cruzar un aliado sin terminar en una ocupación incompatible. |
| [7B-29 — Reservas](docs/PROJECT_FORMAT.md#7b-29--reservas) | 193 | D-21/27/47 | P-167 | Disputar un destino y liberar reservas tras el fallo sin superposición. |
| [7B-30 — Regiones de combate](docs/PROJECT_FORMAT.md#7b-30--regiones-de-combate) | 200 | D-32, D-36 | P-168 | Cambiar un límite con ocupantes y reservas sin expulsión automática. |
| [7B-31 — Participación dinámica](docs/PROJECT_FORMAT.md#7b-31--participación-dinámica) | 207 | A-129–A-131 | P-168 | Incorporar refuerzo, cambiar de bando y retirar sin recrear ni interrumpir. |
| [7B-32 — Actividad ajena al encuentro](docs/PROJECT_FORMAT.md#7b-32--actividad-ajena-al-encuentro) | 214 | A-132, D-30 | P-168 | Reanudar un externo conservando su estado sin detener plazos de misión. |
| [7B-33 — Definiciones persistentes y caché](docs/PROJECT_FORMAT.md#7b-33--definiciones-persistentes-y-caché) | 223 | PE-03/06/08/10 | P-163 | Reconstruir derivados al reabrir sin perder una excepción ni la edición generada. |
| [7B-34 — Estado espacial de partida](docs/PROJECT_FORMAT.md#7b-34--estado-espacial-de-partida) | 230 | D-28/44, P-100 | P-170 | Restaurar pasajeros y efectos ya aplicados en un punto admitido sin repetirlos. |
| [7B-35 — Impacto y referencias](docs/PROJECT_FORMAT.md#7b-35--impacto-y-referencias) | 237 | A-63, A-80, A-93–A-96 | P-161 | Dividir o unir con impacto visible y comprobar remapeo y deshacer. |
| [7B-36 — Validación contextual](docs/PROJECT_FORMAT.md#7b-36--validación-contextual) | 244 | A-73–A-92 | P-163 | Conservar una edición estructuralmente íntegra y bloquear el uso funcional inválido. |
| [7B-37 — Simulación espacial](docs/PROJECT_FORMAT.md#7b-37--simulación-espacial) | 251 | UI-23, AU-17 | P-170 | Ensayar una escena coherente sin guardar y detener sin alterar proyecto ni partida. |
| [7B-38 — Representación y exportación](docs/PROJECT_FORMAT.md#7b-38--representación-y-exportación) | 258 | A-25, A-88, P-60 | P-171 | Comprobar correspondencias tras reexportar y validar el paquete por separado. |
| [7B-39 — Presupuestos y límites por plataforma](docs/PROJECT_FORMAT.md#7b-39--presupuestos-y-límites-por-plataforma) | 265 | A-19, A-86 | P-171 | Distinguir advertencia de presupuesto e incumplimiento obligatorio con mediciones. |
| [7B-40 — Verificación y aceptación](docs/PROJECT_FORMAT.md#7b-40--verificación-y-aceptación) | 290 | A-84, A-90, A-92 | P-171 | Rastrear regresiones y resultados separados de Windows, emulador y hardware. |

## 6. Compatibilidad con decisiones anteriores

- **Modelo e identidad.** A-01 a A-06, A-10, A-15, A-16 y A-26 permiten que la escena posea superficies sin convertirlas en entidades, recursos o componentes con UUID universal. A-49, A-51 y A-52 conservan la independencia de instancias y las contribuciones de entidad y raíz. A-60 a A-68 exigen contexto y correspondencias verificables.
- **Operaciones.** A-73 a A-86 y A-88 a A-96 separan diagnóstico, autorización de cambios, validación por destino y recuperación. A-138 exige preservar ediciones y referencias aun al reconstruir derivados. La generación confirmada pertenece a la autoría. Las partidas y los paquetes tienen contratos propios.
- **Acciones.** A-105 y A-121 limitan las acciones adicionales por ejecución de ataque. Una huella grande no crea más ejecuciones. A-119 a A-131 mantienen capacidades y costos de habilidades separados del costo ordinario de avanzar. A-120 protege cada habilidad iniciada en ambos modos. D-21 a D-23 y D-46 a D-51 mantienen las interrupciones permitidas del movimiento libre.
- **Encuentro y continuidad.** D-27 a D-32 separan contingencias, guardado, pausa y zonas. La suspensión selectiva de 7B-32 respeta los plazos de A-132. A-133 a A-137 conservan sus contratos de eventos, narrativa, interfaces, controles y audio. Una entrada de confirmación no debe heredarse por el primer turno. El sonido se vincula al apoyo real.

## 7. Contradicciones y ambigüedades

No se identificaron contradicciones sustanciales entre la fuente ratificada y los contratos anteriores. Se documentaron las siguientes diferencias de alcance.

- La lista de preguntas de 7A §22 tiene numeración expositiva. Sus hipótesis de costo por terreno no prevalecen sobre 7B-14. En 7B-12 y 7B-14 se mantienen las alternativas A y los descartes expresos. Orientación fija y apoyo único en 7B-16 y 7B-17 son recomendaciones iniciales.
- La auditoría de combate §12 contiene propuestas anteriores a 7B-26 y 7B-27. La prueba histórica mostró elección de integrante y casilla, tres rivales presentes y comienzo automático con la última colocación. El área de 5 × 3, los 13 lugares del ejemplo y la ausencia de revisión final no son requisitos generales. Los ensayos aislados también mostraron falta de salida ante capacidad insuficiente, solapamiento y bloqueo al volver al disparador.
- El registro salta de A-55 a A-60. Se conserva la ausencia de A-56 a A-59. A-87 sigue absorbida por A-80 y A-92. El detalle histórico completo de las interrupciones verticales debe recuperarse o ratificarse antes de implementar las transiciones dependientes. P-28 continúa abierto pese al UUID provisional de instancia en 6E.
- Se corrigieron las menciones al prototipo exclusivamente en memoria o a 6C–6E como etapas futuras. Los resultados del prototipo no cierran las decisiones técnicas de persistencia.

## 8. Nuevos pendientes técnicos y justificación

Se verificó que el registro llegaba a A-138 y P-160. Se agruparon los asuntos específicos de A-139 en [P-161 a P-171](docs/TECHNICAL_DECISIONS.md#aspectos-pendientes) sin renumerar ni cerrar los existentes.

| ID | Asunto | Motivo |
|---|---|---|
| P-161 | Identidad de superficies y referencias espaciales | La propiedad de escena por sí sola no determina el ámbito de unicidad ni el remapeo al copiar o dividir. |
| P-162 | Evaluación de superficies asociadas | La jerarquía, raíz importada y escala pueden modificar el apoyo y la orientación evaluados. |
| P-163 | Escena v1 y contenido espacial | El lector v1 puede bloquear la escritura ante información adicional. Se necesita una evolución recuperable. |
| P-164 | Casillas derivadas y cobertura | Los fragmentos y cambios de retícula pueden dejar referencias ambiguas aunque coincidan los índices. |
| P-165 | Huella y ocupación compatible | Un centro válido no demuestra que la criatura quepa, gire o pueda terminar allí. |
| P-166 | Accesos y continuidad entre apoyos | La proximidad de dos bordes no prueba continuidad ni la validez de cada sentido o trayectoria. |
| P-167 | Transporte y reservas concurrentes | Un pasajero sin centro válido conserva volumen y puede entrar en conflicto con otra reserva. |
| P-168 | Preparación y límites del encuentro | El despliegue y las incorporaciones deben coordinarse con turnos, disponibilidad y consecuencias únicas. |
| P-169 | Plantillas y operaciones espaciales colectivas | La actualización de plantillas o niveles puede afectar personalizaciones y referencias externas. |
| P-170 | Simulación y continuidad espacial | El estado temporal de una prueba y los estados restaurables de partida necesitan límites verificables. |
| P-171 | Equivalencia y medición espacial por destino | La equivalencia del paquete y el costo simultáneo de los datos espaciales deben demostrarse por destino. |

Se mantienen las cuestiones generales en P-02 a P-05, P-14, P-25, P-28, P-46, P-58 a P-69, P-79, P-99, P-100 y P-104. P-154 a P-160 siguen abiertos para serialización, originales, derivados, traslados, generadores, exclusividad y continuidad de sesión.

## 9. Propuestas técnicas previas a 7C

Las [tres propuestas completas](docs/TECHNICAL_DECISIONS.md#propuestas-previas-a-7c) requieren aprobación explícita. Son alternativas de trabajo para el subconjunto que se autorice.

1. **P-161.** Evaluar unicidad por escena frente a unicidad por proyecto, con referencias tipadas y contexto de proyecto y escena. Probar copia, remapeo interno, conservación de referencias externas y eliminación del anclaje sin reasignación por proximidad.
2. **P-162.** Evaluar coordenadas de escena para superficies independientes y locales para las asociadas. Comprobar padres, desplazamiento de instancia, raíz importada una sola vez, inclinaciones, escalas no uniformes y reparentado. Mantener provisionales las convenciones de 6E.
3. **P-163.** Comparar versionar explícitamente el documento con ampliar de forma compatible el códec. Mantener lectura v1 sin escritura, generación ni migración automática. Preservar desconocidos o bloquear cambios inseguros. Probar respaldo, historial, nuevas revisiones y recuperación PE-10. El límite actual de 16 MiB es provisional.

## 10. Plan actualizado

| Subetapa del prototipo | Entrada y resultado esperado |
|---|---|
| 7A · concluida | Base 6E y antecedentes históricos. Investigación estática y diagnóstico de la altura única. |
| 7B · documental | Fuente ratificada y contraste. Seis documentos, matriz, informe y parche. |
| 7C · pendiente | Autorización y tres contratos aprobados. Editor de superficies, asociaciones, historial y persistencia compatible. |
| 7D · propuesta | Sobre apoyos editables, revisar P-164 y P-165 y comprobar cuadrícula, centros, huellas y ocupación. |
| 7E · propuesta | Con apoyos y casillas verificables, revisar P-166 y P-104 y ensayar accesos, sentidos y transiciones. |
| 7F · propuesta | Con conectividad validada, revisar P-167, P-168 y P-170 y probar movimiento libre y táctico en aislamiento. |
| 7G · propuesta | Con alcance implementado identificado, contrastar integración, regresión, recuperación y rendimiento con P-170 y P-171. |

Las operaciones avanzadas de P-169 pueden diferirse. El combate de producción, la IA completa y la exportación definitiva exceden el compromiso de esta serie. La [etapa general 7](docs/ROADMAP.md#etapa-7--animación-esquelética) sigue dedicada a la animación esquelética.

## 11. Verificaciones realizadas y resultados

- **Cobertura.** Coinciden en orden los 40 identificadores de fuente, auditoría, especificación, registro y matriz. Se conservaron las 28 recomendaciones de alcance inicial, 40 apartados de cuestiones por precisar, dos alternativas descartadas y dos apartados de precisiones. Los textos contractuales de 7B-39 y 7B-40 se comprobaron íntegramente contra la fuente.
- **Unicidad y enlaces.** El registro contiene 134 filas A y 167 filas P sin duplicados. Se respetan los números históricos ausentes o integrados. Se verificaron los 453 enlaces internos de los seis documentos y los de este informe contra archivos y encabezados locales.
- **Evidencia previa.** El [registro CTest de 6E](resultados6E/ctest.txt) confirma 13/13. En [process.csv](resultados6E/process.csv) se contaron 82 estados anteriores, 36 nuevos y 8 creaciones bloqueadas, 126 en total. No se volvieron a ejecutar las pruebas.
- **Integridad.** Se revisaron los 18 bloques del diff contra los originales y el contenido final, con 657 líneas agregadas y 16 retiradas. Solo cambian los seis documentos de la sección 4. No hay cambios preparados ni modificaciones de código, pruebas, proyectos de ejemplo, repositorios históricos o dependencias.
- **Formato y parche.** `git diff --check` terminó sin errores. Git avisó sobre una posible conversión futura de LF a CRLF. [cambios_etapa7B.diff](cambios_etapa7B.diff) contiene exclusivamente los cambios oficiales, sin las fuentes no seguidas ni el propio informe, que se entrega aparte. Coincide byte a byte con el diff acotado. Pasaron `git apply --check --cached` sobre el índice original y `git apply --check --reverse` sobre el árbol actual, sin aplicar cambios.

SHA-256 del parche de 112 731 bytes — `cc5f691e17c7fed1755142512c15f1ae53ff278b88b836bdb1080035bd241aec`.

## 12. Limitaciones y aspectos no comprobados

La fuente normativa es la reconstrucción ratificada por el autor. No se certifica una transcripción literal de los mensajes históricos. Los resultados históricos corresponden a las revisiones y escenarios de sus informes. 7A describe ocho comprobaciones manuales comunicadas por el autor para 6E. El informe 6E señala que su campaña no incluyó una nueva sesión manual interactiva. Las dos procedencias se distinguen de las pruebas automáticas.

No se compiló, ejecutó ni modificó el motor. No se repitieron los ensayos de combate ni se verificaron gráficos, audio, rendimiento espacial, Flycast o hardware Dreamcast. Los resultados locales de persistencia no acreditan resistencia a cortes eléctricos, escritura distribuida ni capacidad del futuro sistema espacial. No se fijaron algoritmos, bibliotecas, presupuestos de consola ni contratos técnicos definitivos.

**La etapa 7C no ha comenzado y permanece pendiente de autorización del usuario.**
