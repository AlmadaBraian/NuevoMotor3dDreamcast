# Del evento al primer turno

Auditoría funcional y técnica de Motor_rpg_3d para Enlace Nocturno · 20 de diciembre de 2026 · Investigación independiente de la documentación oficial · 7B-26 pendiente

## 1. Dictamen para la revisión de 7B-26

**El prototipo sí daba al jugador una fase de despliegue manual antes del primer turno.** En el encuentro conservado, pisar una casilla disparaba una escena. Al terminar su último comando, el jugador elegía el orden y la casilla de sus tres personajes. Los tres enemigos ya estaban en el mapa. Colocar al último integrante iniciaba los turnos de inmediato.

**Recomendación pendiente de aprobación.** Mantener la alternativa C como base de 7B-26 y distinguir dos decisiones. Una debe regular cuándo cambia el modo y cómo se establece una ocupación válida. Otra debe definir quién elige las posiciones y qué puede revisar antes de confirmarlas. Una región por sí sola también sirve para una asignación automática. Su mera existencia no le concede ninguna acción al jugador.

| Recuerdo del autor | Clasificación | Qué se pudo demostrar |
|---|---|---|
| El encuentro se iniciaba por evento | Confirmado | En `Map001`, `step` en (10,11) abre `testScene.json`. Su comando 34 es `start_combat`. También existe una entrada directa por datos de casilla. |
| El jugador posicionaba al grupo antes de los turnos | Confirmado | La versión principal permite elegir primero a Brandom y luego al resto. No se encontró una operación para mover o retirar a quien ya fue colocado durante la preparación. |
| El despliegue estaba limitado a una región | Confirmado | Se generan hasta 15 candidatas en un rectángulo de 5 × 3 relativo al líder. En el caso real fueron 13. Definir esa región en el editor sería una ampliación. |
| Los enemigos tenían posiciones preestablecidas | Confirmado para el mapa. Parcial para el encuentro | Las instancias están en casillas del mapa. El inicio toma sus posiciones vigentes. No hay una lista de apariciones ni una selección por `enemy_id` en el encuentro probado. |
| Se podía ver la preparación | Parcialmente confirmado | Se ejecutaron los métodos que emiten la zona y el cursor con un registro de dibujo. Se verificó la ruta de actores y menús en código. No se observaron píxeles de la ventana. |

**Resultados de la prueba lógica.** Se alcanzaron victoria y derrota sin inyectar muertes ni alterar estadísticas. Tras la victoria Anibal quedó en (15,15) con 3 HP y volvió a moverse. Al pisar otra vez el disparador ya consumido, el movimiento quedó bloqueado sin evento activo. La victoria y la recuperación duradera del control son comprobaciones distintas.

**Cómo leer la evidencia.** Confirmado significa que el dato o la rama existe y se indica cuándo se ejecutó. Parcialmente confirmado indica un límite de integración, alcance o prueba. Inferido identifica una consecuencia razonada sin reproducción. No verificable indica ausencia de evidencia suficiente. Las recomendaciones y preguntas no son hallazgos históricos ni decisiones aprobadas.

## 2. Alcance, procedencia y versiones

**Base histórica confirmada.** `C:\DreamSDK2025\DreamSDK\home\54117\Motor_rpg_3d`, rama `main`, revisión `0e2b5ea555f39d9e8af6a4cb5411b5fd043c8bd6`. Coincide con la referencia de la investigación previa en `../Interfaz_grafica_windows/docs/ARCHITECTURE.md`, líneas 249–281. Las líneas del informe cuentan desde 1. Las coordenadas se escriben (x,y) desde 0 y se consultan como `grid[y][x]`.

**Referencia de Enlace Nocturno.** La copia vecina `Interfaz_grafica_windows` está en `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. Se contrastaron también los antecedentes de `AlmadaBraian/NuevoMotor3dDreamcast` publicados en `1b8fc967ab6eb2db26dbc239ed40f89a53082765`. Para 7B prevalecen el resumen funcional de 7B-01 a 7B-25 y la propuesta pendiente de 7B-26 aportados por el autor en esta conversación. Se respeta su carácter de material aún no incorporado a la documentación oficial.

| Fuente histórica | Diferencia comprobada |
|---|---|
| legacy/RuntimeCombat.py:29-148 y `EditordeMapasV12.zip`, miembro `RuntimeCombat.py`, 29–148 | Recorren los actores, normalizan equipos y pasan a la iniciativa y al primer turno. No aparece el menú de colocación posterior. |
| `RuntimeCombat.zip`, miembro `RuntimeCombat.py`, 29–148 y `v15.zip`, mismo miembro, 52–181 | Inicios sin despliegue manual. Los tres ZIP incluyen una variante de `combate_test.json` con grupo y enemigos ya colocados. En los dos ZIP del editor, `scenes/testScene.json`, línea 24, contiene `start_combat`. |
| Git `8b3bac9`, `Toolkit.py`, 178 y `RuntimeCombat.py`, 58–138, 245–338, 1044–1054 | Grupo A, b, c. Estado `deploy_party` y llamada a `place_next_party_member`. El jugador elige dónde colocar al siguiente según el índice. |
| Git `0d18393`, `RuntimeCombat.py`, 102, 292, 357, 1555–1580 | Conviven dos funciones de colocación. La entrada del menú llama a la que recibe el nombre seleccionado. |
| Revisión principal, RuntimeCombat.py:295-400 y RuntimeCombat.py:1563-1622 | La rutina secuencial sigue definida, sin llamada activa encontrada. La entrada usa `place_party_member`. `battle_deploy_finished` se inicializa en Toolkit.py:287-291 y no gobierna el cambio. |

La fecha o versión que recuerda el autor no es verificable. Las variantes explican por qué se pueden recordar experiencias distintas. Los ZIP se leyeron sin extraerlos. No se mezclaron sus reglas con las de la versión principal.

## 3. Activación, autoría y suspensión de la exploración

### Desde el editor hasta la casilla

1. `Toolkit.apply_tool` abre `EventTileEditor` con la casilla elegida. Se puede habilitar, elegir disparador, asociar una escena JSON de `scenes`, indicar radio, ejecución única e interruptores y configurar teletransporte. Guardar reconstruye `event_data` con `done=false`. Ver Toolkit.py:3629-3634, Toolkit.py:3837-3839 y EventTileEditor.py:39-82, EventTileEditor.py:161-204, EventTileEditor.py:222-251 y EventTileEditor.py:484-537.
2. En el editor de escenas se agrega `start_combat` desde el catálogo. Se copian sus valores iniciales y el editor genérico presenta las propiedades escalares de victoria y derrota. El orden del comando importa porque termina el evento. Ver SceneCommands.py:239-242, SceneCreator.py:909-954, SceneCreator.py:956-999 y SceneCreator.py:1815-1919.
3. `Tile` y el cargador conservan otras claves como `combat`, `enemy_id`, `dialog` y `script`. La ventana actual no las incluye en el diccionario reconstruido. Volver a guardar un evento antiguo por esa vía puede perderlas. Tampoco se encontró validación de `item_required` o `facing_lock` en el ejecutor. Ver Tile.py:62-77, Toolkit.py:4702-4719 y EventManager.py:1484-1548.

### Qué puede dispararlo

| Entrada | Estado y límites | Evidencia |
|---|---|---|
| Paso, `step` | Confirmado en la prueba. Se revisa la casilla del líder desde el movimiento, incluso si no cambió de casilla. Se comprueban evento en curso, espera e ignorar destino de teletransporte. | Toolkit.py:2046-2050, Toolkit.py:2106-2136 y EventManager.py:1428-1482 |
| Acción, `action` | Confirmado en código. Espacio comprueba antes diálogos y NPC. La casilla de acción es la propia. La búsqueda del NPC sí mira la casilla contigua frente al líder. Un actor interactivo con `event_file` puede remitir a una escena de combate. La asignación en el creador aparece comentada. | RuntimeSystem.py:453-516, EventManager.py:1375-1426, EventManager.py:1688-1734, ActorCreatorWindows.py:429 y Toolkit.py:5404-5410 |
| Automático, `autorun` | Parcial. Busca la primera casilla habilitada de ese tipo en la preparación inicial del runtime si no hay ruta de escena inicial. No se acredita un barrido general después de cada cambio de escena. | RuntimeSystem.py:230-235 y EventManager.py:1297-1326 |
| Proximidad, `proximity` | Parcial. Selector de editor y función con distancia Manhattan y `distance` o `radius`. No se encontró llamada activa al comprobador en el árbol principal. | EventTileEditor.py:166-171 y EventManager.py:1328-1373 |
| Escena, script o dato directo | Confirmado. El intérprete acepta el comando desde un script. La casilla puede iniciar combate directamente si `combat` es verdadero. No se encontró en los JSON externos a los ZIP un `combat` verdadero que activara esa vía. | SceneManager.py:132-166, EventManager.py:871-887 y EventManager.py:1518-1537 |

**No se halló un generador espontáneo** por pasos aleatorios, contacto con cualquier enemigo o distancia automática al enemigo. Los sitios de llamada encontrados en el ejecutor activo son EventManager.py:134-138 y EventManager.py:1530-1537. `trigger_combat` existe en ActorInstance.py:69 y se guarda y carga en Toolkit.py:4644 y Toolkit.py:4811. Eso no demuestra que dispare un encuentro. La ausencia se limita al árbol examinado.

### Dos rutas de entrada

**Por comando.** `execute_runtime_tile_event` comprueba habilitación, espera, uso único e interruptor. Procesa diálogo, script, escena, teletransporte y marca de combate en ese orden, si existen. Puede establecer un interruptor, marcar `done` y fijar 0,40 s de espera. El inicio de la escena y la consumición de `once` preceden al resultado del combate. `RuntimeSceneManager.start_world_event` activa la secuencia y bloquea el mundo. `update_world_event` respeta esperas y avanza el índice antes de despachar. Ver SceneManager.py:173-254 y EventManager.py:32-84, EventManager.py:1484-1548.

`run_world_event_command` recibe `execute_script_win` y `execute_script_lose`, con valores predeterminados `win_combat.json` y `game_over.json`. Marca `pending_combat_enemy=True`, guarda las dos ramas y llama en ese momento a `end_world_event`. Este vacía script e índice, desbloquea la entrada y consume la marca llamando a `start_runtime_combat()`. **El resto de ese guion no se reanuda** en esta ruta. Ver EventManager.py:113-140 y EventManager.py:869-887.

**Por bandera de casilla.** Si hay un evento en curso se deja una marca booleana hasta su fin. En caso contrario se pasa `enemy_id` a `start_runtime_combat(enemy_id="")`. El argumento no participa en la selección. Esta rama no configura por sí sola los guiones de resultado. No equivale a ejecutar el comando con sus valores predeterminados.

**Transición de control.** Con `world_event_running` se restringe el movimiento por teclado. `lock_player` y `unlock_player` también escriben el bloqueo de entrada. Al comenzar el combate se protege contra una segunda entrada, se guarda el giro de cámara, se activa `battle_mode`, se limpian movimientos y colas y se habilita la interfaz. Desde entonces la entrada pasa al manejador táctico. El actualizador del mundo sigue recibiendo llamadas. No hay una congelación general de la escena. Ver RuntimeSystem.py:511-535, EventManager.py:860-866, RuntimeCombat.py:64-118, RuntimeCombat.py:4996-5029, Toolkit.py:1425-1476, Toolkit.py:1544-1554 y OpglManager.py:569-639.

## 4. Preparación, participantes y región

### Dos significados de «desplegar»

**Escena previa.** El comando narrativo `deploy_party` crea acompañantes temporales junto al líder. Busca entre ocho vecinos, evitando reservas y actores, con el centro como último recurso. Ordena movimientos automáticos. `withdraw_party` manda volver y quitar esas instancias al finalizar el movimiento. No hay selección manual, iniciativa ni área táctica en esa operación. Ver EventManager.py:677-737, EventManager.py:957-1054, EventManager.py:1084-1116 y EventManager.py:1219-1248.

**Despliegue táctico.** En `start_runtime_combat` el menú copia `party`. `create_battle_party_units` reserva un registro por nombre. Reutiliza el registro del líder y crea los demás con `ActorInstance`, valores de la definición y, cuando se encuentra, un animador. Los registros de reserva de los acompañantes empiezan en (0,0) sin ocupar esa casilla. Se retira al líder de la lista de su casilla, conservando `runtime_world.main_actor`. Ver RuntimeCombat.py:102-165 y RuntimeCombat.py:227-292.

**Selección de bandos.** Se recorren todas las filas del mapa activo. De los actores ya presentes con definición conocida se toman los equipos `player`, `ally` y `enemy`. Se reasigna `inst.battle_team` desde la definición. Los nombres del grupo de reserva reciben `player` al prepararlos. No hay filtro por radio, región, objetivo del guion o identificador de enemigo. Un actor distante puede entrar. Que un actor esté en el catálogo no lo coloca en escena.

### Regla de despliegue confirmada

`build_deploy_tiles` lee la casilla vigente del líder antes de retirarlo. Recorre de arriba abajo y de izquierda a derecha, desde `x−2` hasta `x+2` y desde `y−1` hasta `y+1`. Recorta al tamaño real de la matriz y excluye `is_block`. Guarda una lista transitoria de pares `(x,y)` en `battle_deploy_tiles`. El cursor empieza en el primer par. La zona no se guarda en el mapa, evento o recurso de encuentro. No rota con la cámara ni se recalcula al colocar al líder. Ver RuntimeCombat.py:114-129, RuntimeCombat.py:162-165 y RuntimeCombat.py:424-455.

| Momento | Comprobación real | Qué queda fuera |
|---|---|---|
| Generar la zona | Límites e indicador de bloque. Hasta 15 posiciones brutas, incluidas ocupadas. | Muros, objetos, huecos, desnivel, conectividad, tamaño y ocupación. |
| Confirmar con Espacio | El manejador exige pertenencia a la lista. `place_party_member` busca el primer registro por nombre y rechaza coordenadas de cualquier `battle_unit`. | La función por sí sola no verifica la región. No consulta todos los actores de la casilla ni la colisión de movimiento. |
| Registrar la colocación | Escribe `gx,gy` y añade el registro tanto a `tile.actors` como a `battle_units`. Quita el nombre de la lista de pendientes. | No normaliza los desplazamientos locales del líder, no reserva una huella de varias casillas ni comprueba si cabrá el resto. |

Ver RuntimeCombat.py:360-400 y RuntimeCombat.py:1581-1618. En la versión principal `Toolkit.party` se fija en Anibal, Brandom y Carlos, en Toolkit.py:291. La longitud de la lista de pendientes determina cuántos hay que colocar. No se encontró cupo de encuentro independiente, elección de suplentes, control de duplicados por identidad o opción de terminar con menos. El máximo geométrico de 15 candidatas no es un límite general de combatientes.

### Interacción y presentación

| Estado o control | Comportamiento de la versión examinada |
|---|---|
| `party_menu` | W/S o flechas arriba/abajo recorren la lista de forma circular. Espacio toma el nombre y pasa a `deploy_party`. |
| `deploy_party` | W/A/S/D mueven el cursor por sectores de 90° de la cámara, limitado al mapa. Se puede salir de la región con el cursor. Espacio intenta colocar. Si falla, conserva la selección y permite probar otra casilla. |
| Tras aceptar | Vuelve al primer nombre pendiente. El cursor queda en la casilla usada. La lista de candidatas sigue incluyendo esa casilla aunque otro combatiente ya no pueda colocar allí. |
| Revisión, retirada y cancelación | Antes de aceptar se puede cambiar el destino. Después no se encontró forma normal de volver a elegir, intercambiar o retirar al colocado. C retorna si no hay unidad actual. X no tiene rama de preparación. Enter requiere turno de jugador. Z intenta centrar sobre una unidad todavía inexistente y produjo `TypeError`. |
| Cámara y espera | R alterna la modalidad de cámara. Q/E activan el giro y se liberan al soltar. La entrada usa esperas de 0,25 s para selección y 0,12 s para cursor. El rótulo de A pasa de «Seleccionar» a «Colocar» al intentar la colocación. |
| Última plaza | Se vacía la zona, se ordena la iniciativa y se abre el primer turno. No hay un botón final separado. Como el mismo Espacio continúa por la selección, si empieza un jugador puede abrir ya su menú. |

Referencias de entrada y cámara en RuntimeCombat.py:1278-1396, RuntimeCombat.py:1453-1622, RuntimeCombat.py:1630-1662, RuntimeCombat.py:2706-2815, RuntimeCombat.py:4225-4273 y RuntimeCombat.py:4387-4411. La liberación de Espacio también pasa por RuntimeSystem.py:537-554.

**Presentación parcialmente comprobada.** La ruta `redraw → draw_world → render_alpha_pass → draw_overlays_combat` sombrea las unidades vivas en rojo para los enemigos y azul para el grupo. Los cuadriláteros de despliegue usan RGBA (0,2 / 0,8 / 1 / 0,35) y el cursor verde (0 / 1 / 0 / 0,35), ambos a altura táctica + 0,05. El menú de nombres se dibuja en (20,20) únicamente en `party_menu`. Hay HUD de la unidad bajo el cursor. Ver OpglManager.py:131-162, OpglManager.py:729-765, OpglManager.py:769-799, OpglManager.py:2266-2367, OpglManager.py:2826-2829, OpglManager.py:2937-2967, OpglManager.py:3532-3545 y OpglManager.py:4467-4500.

**Falta de espacio confirmada por prueba de borde.** Cero posiciones provoca `IndexError` al acceder al primer elemento, con el modo ya activado y el líder retirado. Una posición para tres permitió colocar al líder y dejó a los otros dos pendientes sin salida normal. Con lista de grupo vacía, Espacio regresaría sin iniciar turno. Este último caso es una inferencia de RuntimeCombat.py:1563-1566.

## 5. Enemigos y primer turno

**Posiciones de origen.** `ActorCreatorWindows` ofrece tipo, equipo, iniciativa y modo de IA. Al editar carga `kind` en el selector de equipo aunque después guarda su valor en `team`. `Toolkit.apply_tool` crea una instancia en la casilla, ajusta altura para un bloque y la añade a la lista. No comprueba exclusividad al agregar. La deserialización reconstruye coordenadas según fila y columna. `build_runtime_world_copy` copia la grilla y las instancias al crear el mundo. Ver ActorCreatorWindows.py:27, ActorCreatorWindows.py:129-132, ActorCreatorWindows.py:334-347, ActorCreatorWindows.py:434-460, Toolkit.py:3783-3822, Toolkit.py:4792-4839 y RuntimeSystem.py:286-401.

**Visibilidad.** Los tres enemigos existían antes de la escena y seguían presentes durante la preparación. `render_alpha_pass` obtiene la grilla activa e incorpora actores con sprite disponible, incluso fuera del combate. La posición usa `gx + offx + 0.5`, `gy + offy + 0.5` y altura de piso más `offz`. No se encontró ocultación específica durante la preparación. La cámara, el encuadre y la oclusión pueden afectar qué se ve. Ver Toolkit.py:2517-2519, OpglManager.py:2804-2809, OpglManager.py:2854-2885 y OpglManager.py:2913-2935. La función separada `render_actors` no es la ruta de dibujo en `draw_world`.

**Variabilidad.** No se encontró sorteo de posiciones, lista alternativa de apariciones o validación de los enemigos al entrar. Un movimiento anterior que efectivamente actualice el mapa cambiaría lo que se recoge. Esto último es inferido. El argumento `enemy_id` y el comentario de Tile.py:74 no crean ni filtran enemigos. En el caso principal, aunque los registros serializados dicen `battle_team="player"`, el equipo efectivo de E, Demonio y Frenazi es `enemy`.

**Inicio efectivo.** `battle_mode=True` abarca preparación y combate. En el inicio limpio no hay `battle_current_unit` durante el despliegue. `IA.update_enemy_ai` sale en ese caso. No se encontró una barrera global de fase contra cualquier actualización. El orden aparece al agotarse `party_menu`. Para cada participante se calcula `speed + randint(1,20) + initiative`, con valores de respaldo 5 y 10. Se ordena de mayor a menor una vez. Los empates conservan el orden de incorporación por la estabilidad del ordenamiento de Python. En el ejemplo los seis tienen velocidad 5 e iniciativa 10. Ver RuntimeCombat.py:179-225, RuntimeCombat.py:1613-1622, RuntimeCombat.py:3083-3250 y IA.py:113-140.

El índice empieza en 0. Nadie garantiza un primer turno aliado. El primer enemigo espera a la cámara y activa la IA. La variable `turn_camera_lock` parte de 0,45 y se descuenta tanto en la cámara como en el inicio enemigo, por lo que no debe leerse como tiempo real medido. Ver RuntimeCombat.py:3190-3226, RuntimeCombat.py:3254-3271 y RuntimeCombat.py:4243-4246.

## 6. Combate táctico en ejecución

### Turno y acciones

**Confirmado.** Se selecciona con Espacio una unidad `player` o `ally` en la casilla del cursor solo si coincide con la actual y no se ha movido. Tras un movimiento el código puede volver directamente al menú. No se elige a voluntad el siguiente personaje. `begin_battle_turn` asigna dos acciones, limpia guardia e indicadores de uso de ataque, especial y objeto y centra el cursor. Descarta bajas. Si `state` difiere de `idle` incrementa el contador, vuelve a `idle` al alcanzar tres y cede ese turno incluso cuando expira el estado. Ver RuntimeCombat.py:1622-1662, RuntimeCombat.py:2111-2139 y RuntimeCombat.py:3083-3250.

| Comando | Alcance comprobado y limitaciones |
|---|---|
| Mover | Calcula alcance, exige destino señalado y ruta no vacía. Al terminar un movimiento normal resta una acción. Si queda otra reconstruye el menú. C desde el menú tras mover intenta volver al origen y devuelve una acción. No es una retirada de despliegue. |
| Atacar | Elige el alcance y la forma del arma o los del actor. Si faltan balas usa el alcance básico y rombo. Inicia `RuntimeSkill` con script normal o del arma. El descuento de munición está dentro de la rama con script de arma utilizable. |
| Especial | Lista habilidades no pasivas. Para confirmar exige el medidor lleno, normalmente 100, y lo vacía antes de validar el objetivo. `Trepar` tiene una rama para destino espacial. Se guarda `sp_cost`, sin descuento general de SP comprobado en esta ruta. |
| Items | Agrupa por nombre y cantidad. Hay ramas de daño, cura, reanimación, mejoras, estado y script. Se modifica el inventario de la definición del actor. La ejecución de objetos también puede pasar por el ejecutor de habilidades. |
| Interactuar | Examina la casilla actual. Durante combate el ejecutor de casilla exige que exista teletransporte. Tras cambiar de coordenadas marca la interacción utilizada. No se observó decremento directo de acciones en esa rama. |
| Guardia y fin | Guardia o X en el menú activan guardia y terminan. X en selección de destino o movimiento vuelve al menú. Enter entrega el turno de `player` si no está en movimiento y pasa los bloqueos. El trato de `ally` en Enter es más restrictivo que en la selección. |

Ver RuntimeCombat.py:1672-1851, RuntimeCombat.py:1863-2010, RuntimeCombat.py:2746-2879, RuntimeCombat.py:3017-3081, RuntimeCombat.py:5405-5432 y RuntimeSkill.py:1369-1438. Al cerrar turno se guardan coordenadas de origen, se limpian selección y colas, avanza el índice y se reinician banderas al volver al comienzo. No se vuelven a tirar iniciativas cada ronda.

### Movimiento, ocupación y objetivos

**Búsqueda en anchura.** `build_battle_move_tiles` expande vecinos arriba, abajo, izquierda y derecha, coste uno y profundidad limitada por `move_range` o 4. Incluye el origen. `build_combat_path` hace otra búsqueda con cola y predecesores y devuelve pasos sin el origen. No impone por sí misma el presupuesto. El manejador exige pertenencia al alcance. Elegir el origen genera una ruta vacía. Ver RuntimeCombat.py:470-553, RuntimeCombat.py:1872-1890 y RuntimeCombat.py:4076-4150.

**Espacio.** El apoyo se reduce a `block_top` o `floor_height`. Se admite diferencia de altura de destino menos origen de hasta 0,4 o hasta 2,0 con la habilidad llamada `Trepar`. Cualquier descenso pasa ese filtro. Se consulta el centro con radio 0,28 y se rechazan los actores vivos de la casilla salvo el ignorado. El comprobador examina paredes, diagonales, objetos y bloques. Muestrear solo el destino puede pasar por alto un muro entre centros. No hay prueba continua de la trayectoria ni patrón de ocupación. Ver RuntimeCombat.py:4181-4219, RuntimeCombat.py:5122-5155, RuntimeCombat.py:5269-5290 y RuntimeActor.py:456-548.

El desplazamiento interpola con velocidad 3,5, intenta trepar al subir, transfiere el registro entre listas y pone a cero los desplazamientos horizontales al llegar. La trepada animada exige un bloque y usa su propio umbral. Una llegada escribe la altura táctica en `offz` mientras el dibujo le suma el piso. Existe riesgo de duplicar altura sobre pisos elevados, inferido sin verificación visual. Ver RuntimeCombat.py:5483-5515, RuntimeCombat.py:5603-5638, RuntimeActor.py:850-904 y OpglManager.py:2873-2877.

**Objetivos.** Hay rombo, cruz, línea, cuadrado, anillo y cono. El rombo expande por altura. La cruz añade una casilla y corta al detectar bloqueo. Línea y cono usan orientación visual. No se deduce de estas formas una regla común de línea de visión. Se propone la unidad contraria más cercana dentro de la lista por distancia Manhattan o el propio usuario cuando procede. El cursor direccional salta al destino más cercano en la dirección elegida. Ver RuntimeCombat.py:1402-1451, RuntimeCombat.py:3355-3768, RuntimeCombat.py:3769-4056 y IA.py:312-365.

### Resolución y automatización

**Ataques.** `CombatRules.resolve_attack` calcula un total con d20 y una clase de armadura modificada, pero la decisión efectiva de impacto compara una tirada de 1 a 100 con `85 + precisión − evasión` limitada a 10–95. Si hay impacto e instancia atacante se acumula crítico hasta 100 y se tira daño entre los límites del atacante. La defensa mitiga, el crítico duplica y la guardia multiplica por 0,6, con mínimo uno. `apply_damage` duplica otra vez los críticos de hasta 3. La potencia del arma no se usa como daño directo en esta función. Ver motor_rpg/domain/combat.py:59-122, motor_rpg/domain/combat.py:125-178, motor_rpg/domain/config.py:59-68 y RuntimeCombat.py:2525-2636.

**Scripts.** `NORMAL_ATTACK_SCRIPT` coordina cámara, esperas, animación, impacto, daño y posible contraataque. El intérprete normaliza listas o texto, mantiene índice, indicadores y esperas, puede aplicar daño al reproducir el golpe y evita repetirlo mediante `damage_applied`. El comando de daño suma 50 al medidor del objetivo hasta 100, sin exigir acierto en ese incremento. Ante un fallo se contempla contraataque por mayor velocidad o por empate con mayor iniciativa, sin encadenar otro contraataque. Ver BasicScripts.py:9-56, RuntimeCombat.py:2305-2450, RuntimeSkill.py:15-70, RuntimeSkill.py:78-187, RuntimeSkill.py:391-489, RuntimeSkill.py:675-707 y RuntimeSkill.py:777-896.

**IA comprobada en combate.** Selecciona por distancia Manhattan en la grilla a un actor vivo de otro equipo. Prefiere una casilla alcanzable ortogonalmente adyacente o la que minimice la distancia. Desplaza cursor, confirma camino, espera llegada, intenta interacción de casilla y busca ataque en alcance. Puede ponerse en guardia y cerrar turno. La búsqueda de acercamiento examina actores del mapa, la de ataque examina `battle_units`. No se encontró planificación conjunta, uso general de habilidades u objetos, ni ramas por `ai_mode` en esta ruta. Los tres enemigos del ejemplo actuaron pese al valor `idle`. Ver RuntimeCombat.py:3273-3325, RuntimeCombat.py:3997-4056, IA.py:4-111, IA.py:113-308 y IA.py:312-403.

## 7. Bajas, resultado y regreso

**Baja y resolución.** `apply_damage` inicializa HP y SP desde la definición si faltan. Al llegar a cero fija `battle_dead` y `pending_remove` y saca a la unidad del orden. El objetivo puede seguir en su casilla hasta finalizar la animación o la habilidad. `finalize_pending_dead_unit` deriva en `remove_battle_unit`, que lo quita de la casilla y listas y evalúa lo que queda. Ver RuntimeCombat.py:2553-2597, RuntimeCombat.py:4689-4791, RuntimeSkill.py:122-165 y RuntimeSkill.py:1321-1336.

| Condición evaluada al retirar | Resultado |
|---|---|
| Ningún enemigo vivo | `win`. Se evalúa primero, incluso si tampoco quedara grupo vivo. |
| Sin `player` ni `ally` vivos, o baja del personaje marcado `is_main` | `lose` y `game_over=True`, aunque sobrevivan acompañantes si cayó el líder y queda un enemigo. |
| Quedan ambos bandos sin baja decisiva | Continúa el orden ajustado. No se encontró control general al inicio para un encuentro sin enemigos, ni objetivos de supervivencia, empate, límite de rondas o huida. |

**Salida ordinaria.** Se llama a `start_fade_out(finish_combat_fade)`. Al terminar el fundido, `remove_party_members` quita de las casillas a los no enemigos distintos del líder, incluso aliados del mapa. `end_runtime_combat` detiene música, vacía listas, selección y colas, restablece botones y movimiento y apaga `battle_mode`. `finish_combat_fade` inicia una nueva escena según el resultado y limpia las ramas cuando se eligió un guion. Ver RuntimeCombat.py:4793-4826, RuntimeCombat.py:4848-5029, Toolkit.py:844-926 y SceneManager.py:256-280.

**Qué permanece.** El líder superviviente conserva su registro y coordenadas finales. Sus HP no se reponen en la limpieza. Las bajas desaparecen de la copia en ejecución. Los acompañantes pueden recrearse en la escena posterior a partir de sus definiciones. No se comprobó continuidad de sus HP particulares. Los consumibles pueden persistir en memoria por referencia compartida al catálogo. `done` es local a la copia de casilla y `runtime_switches` pertenece al controlador. Recargar un mapa puede reconstruir enemigos y eventos desde los datos originales. No se encontró guardado de partida táctica, recompensa automática por `exp_reward` o `gold_reward` ni restauración general de la formación anterior.

**Cambio de escena.** Si el resultado especifica un mapa se construye otra copia. Una escena puramente narrativa deja `runtime_world=None`. La escena de victoria del ejemplo usa una capa narrativa sin declarar modo exclusivamente narrativo ni un nuevo mapa, por lo que conserva el mundo. `win_combat.json`, el valor por defecto, sí carga una escena narrativa y remite a `scene_inicial.json`. No debe generalizarse el retorno observado a todos los encuentros. Ver SceneManager.py:173-200, VisualNovelScene.py:583-594, scenes/win_combat.json:1-6 y scenes/win_combat.json:95-109.

**Interrupciones.** El cierre de la ventana de prueba desmonta todo el runtime, no ofrece una salida jugable al encuentro. La entrada ordinaria descarta órdenes durante `active_runtime_skill`. No se encontró cancelación general del combate o del despliegue. `finish_combat_victory` y `update_combat_end` contienen otra limpieza, pero no se encontró un inicio normal de `combat_end_state="fade_out"`. La ruta verificada usa la función de fin de fundido. Ver RuntimeSystem.py:180-183, RuntimeSystem.py:801-886, RuntimeCombat.py:56-57, RuntimeCombat.py:168-177, RuntimeCombat.py:1282-1286 y RuntimeCombat.py:4828-4846.

## 8. Datos y configuración conservados

| Dato | Dónde reside y qué alcance tiene |
|---|---|
| Proyecto y mundo | `save_project` almacena versión 2, mapa actual, diccionario de mapas, copia compatible de la grilla actual y escena inicial. `load_project_maps` prefiere `maps`. No se cuentan dos veces los actores de la raíz. Toolkit.py:4851-4910 y combate_test.json:44411-44416. |
| Disparador | `maps.Map001.grid[11][10].event_data` remite a la escena. No incluye una región, bandos ni turno inicial. combate_test.json:61031-61040. |
| Definición de encuentro | La combinación de evento, guion, mundo y grupo cumple esa función. No apareció un recurso de encuentro autónomo reutilizable. El guion puede referenciarse desde varios mapas. |
| Actores | Definiciones compartidas de equipo, inventario, arma, vida, alcance, velocidad y habilidades. Las casillas contienen instancias con nombre, orientación y desplazamientos. Ver Toolkit.py:4615-4661, Toolkit.py:5038-5079, Toolkit.py:5402-5479 y combate_test.json:43780-44037. |
| Habilidades, objetos y armas | `skills`, `items` y `weapons`. Ejemplos de `Trepar` pasiva y `Beretta 9mm` con script de texto normalizado. combate_test.json:44038-44200, combate_test.json:44200-44298 y combate_test.json:44389-44408. Carga en Toolkit.py:5331-5397. |
| Posiciones y unidades | En ejecución un registro contiene `inst`, `gx` y `gy`. El líder se reutiliza. Los acompañantes se generan por nombre. `battle_units` y `battle_turn_order` son colecciones distintas. ActorInstance.py:7-25, ActorInstance.py:89-110 y RuntimeCombat.py:227-292. |
| Región, grupo, turnos | `Toolkit.party` está en código. `party_menu`, `selected_deploy_actor` y `battle_deploy_tiles` son temporales. Alcance e iniciativa proceden del actor. Dos acciones y tirada de iniciativa están en código. Toolkit.py:260-347 y RuntimeCombat.py:179-225. |
| Estado | El editor serializa indicadores como `battle_moved`, `battle_acted` y `battle_dead`, y carga parte de ellos. El inicio restablece varios. No equivalen a guardar índice, orden sorteado, acciones restantes, bajas pendientes, preparación ni scripts en curso. Toolkit.py:4656-4661, Toolkit.py:4807-4812 y RuntimeCombat.py:4996-5029. |
| Escena y cámaras | `initial_scene_file`, `world`, `battle_tactical` y `battle_close` en combate_test.json:113757-113783. El giro anterior se copia al entrar, sin lectura de restauración localizada en la salida. |

Extractos de los objetos originales, con espacios abreviados. El primero es el evento del mapa y el segundo el comando final de scenes/testScene.json:194-198.

```json
{
  "enabled": true, "trigger": "step", "scene": "scenes\\testScene.json",
  "once": true, "done": false, "radius": 3,
  "switch_required": "", "switch_set": ""
}
```

```json
{
  "action": "start_combat",
  "execute_script_win": "testScene2.json",
  "execute_script_lose": "game_over.json"
}
```

**Contraste entre archivos.** En combate_test1.json:16073-16088 la misma casilla usa `action`, `combat=false` y `enemy_id="D"`. D, E y F figuran en (7,8), (11,8) y (15,8), en combate_test1.json:11604, combate_test1.json:11874 y combate_test1.json:12144. El grupo de ese proyecto es A, b, c. No se asumió que sea compatible con la lista de la revisión actual. También hay referencias a `testScene.json` en entrada.json:19187, entrada.json:36926, entrada2.json:16656 y entrada2.json:31941. Una referencia aislada no acredita un combate completo.

## 9. Reconstrucción de Map001

**Caso real.** `combate_test.json` contiene dos mapas de 24 × 24. La escena inicial elige Map001, arranca música y realiza una entrada gradual. Se usó la copia de ejecución de ese mapa. Ver scenes/scene_inicial.json:1-35 y RuntimeSystem.py:72-117.

| Instancia | Casilla inicial | Evidencia de mapa |
|---|---|---|
| Anibal, líder | (10,16) | combate_test.json:68216-68250 |
| E | (6,6) | combate_test.json:53472-53506 |
| Demonio | (11,7) | combate_test.json:55252-55286 |
| Frenazi | (17,8) | combate_test.json:57084-57118 |

1. Anibal avanza hacia y decreciente hasta (10,11). El evento queda consumido en la copia. `radius=3` no participa en la entrada de tipo `step`.
2. La escena bloquea, presenta al grupo, reproduce música, diálogos, fundidos y movimientos de cámara. Ordena a Carlos ir a (4,9). Retira al grupo de la escena, desbloquea, muestra la interfaz y ordena combate. Ver scenes/testScene.json:29-75, scenes/testScene.json:76-146 y scenes/testScene.json:147-200.
3. El centro de cálculo es (10,11). De las quince casillas se excluyen (8,10) y (9,10) por ser bloques. El cursor parte de (10,10). Los enemigos permanecen donde estaban. Ver combate_test.json:59462-59464 y combate_test.json:59522-59524.
4. En la prueba ganadora se colocaron Brandom (8,11), Anibal (11,12) y Carlos (12,12). Empezó Brandom y se abrió su menú. La prueba perdedora usó otra formación y empezó E.
5. El mapa tiene una separación de altura 2,1 que supera el umbral de trepada táctica. La pareja de eventos de acción (15,12) y (15,14) comunica los lados. La IA hizo cruzar a Frenazi durante la prueba ganadora. Ver combate_test.json:59818-59820, combate_test.json:62759-62775, combate_test.json:65632-65648, EventManager.py:1550-1605 y IA.py:187-205.
6. Carlos eliminó a Demonio, Brandom a E y Anibal a Frenazi. Tras el fundido se abrió `testScene2.json`. La escena muestra diálogos, recompone el grupo de forma narrativa, lo retira, desbloquea, solicita restauración musical y termina. Quedó Anibal solo en (15,15). Ver scenes/testScene2.json:28-51, scenes/testScene2.json:58-109 y scenes/testScene2.json:126-145.
7. En la otra ejecución cayeron Brandom y luego Anibal. Carlos seguía vivo. Se cargó `game_over.json` y se abandonó el mundo 3D. La escena ofrece Retry y Main title. La primera opción remite mediante `init_scene.json` a la escena inicial. La segunda deriva a `scenes/main_menu.json`, ausente en el árbol. No se ensayaron esas opciones. Ver scenes/game_over.json:1-20, scenes/game_over.json:52-75, scenes/init_scene.json:1-12 y scenes/to_main_menu.json:8-13.

### Plano de la zona en la prueba ganadora

```text
         x   8   9  10  11  12
    y 10     #   #   +   ·   ·
      11     B   ·   t   ·   ·
      12     ·   ·   ·   A   C

# bloque     + cursor inicial     t disparador
· candidata  B Brandom            A Anibal    C Carlos
```

El plano representa la lista generada y las posiciones aceptadas, con norte hacia y decreciente. Es una reconstrucción de datos. La marca t también es candidata y la de cursor podría ocuparse. La interfaz borra la región al colocar el último personaje.

### Diagrama de estados observado

```text
Exploración ── paso ──► Evento del mundo ── start_combat ──┐
     └────────────── bandera directa de casilla ───────────┤
                                                          ▼
                    battle_mode activo · sin turno actual ◄┘
                                     │
               ┌──────────────► party_menu
               │                     │ elegir nombre
               │                     ▼
               │                deploy_party ◄──┐
               │                     │          │
               │                     ├─ inválida┘
               └── quedan nombres ───┤
                                     │ última plaza válida
                                     ▼
                              Iniciativa e índice 0
                                     │
           ┌─────────────────────────▼───────────────────────────┐
           │ Turno actual → jugador o IA → movimiento o acción  │
           │       ▲                              │            │
           │       └──── siguiente si continúa ◄──┘            │
           └─────────────────────────┬───────────────────────────┘
                                     │ baja decisiva
                                     ▼
                             Fundido → limpieza
                              ╱             ╲
                   win · escena 2       lose · game_over
                           ↓                    ↓
                       Exploración         Menú narrativo
```

`idle` también se usa dentro del combate. El diagrama separa las fases observables aunque no exista una variable única con todos esos valores. La resolución puede solaparse con un avance de turno durante el fundido.

### Diagrama de flujo de la preparación

```text
Evento habilitado y condiciones satisfechas
   ↓
Ejecutar escena → finalizar guion → activar modo táctico
   ↓
Preparar reservas → calcular región → sacar líder → reunir equipos
   ↓
¿Hay candidatas? ── no ──► acceso al elemento 0 → IndexError
   │ sí
   ▼
Elegir nombre ◄─────────────────────────────────────────┐
   ↓                                                    │
Mover cursor ◄───────────────┐                          │
   ↓                         │                          │
¿Pertenece a la lista? ─ no ─┤                          │
   │ sí                      │                          │
¿Hay unidad táctica? ─── sí ─┘                          │
   │ no                                                 │
Registrar posición y eliminar nombre del menú           │
   ↓                                                    │
¿Queda alguien? ── sí ───────────────────────────────────┘
   │ no
   ▼
Vaciar zona → sortear orden → comenzar turno → comprobar bajas
```

Si todas las candidatas restantes están ocupadas, el bucle de reintento carece de salida jugable conocida. La rama con guion anterior se representa para el ejemplo conservado.

## 10. Verificación experimental y defectos

### Método y límites de reproducción

**Prueba lógica aislada, sin ventana.** Python 3.13.0 de 32 bits, con `-B -X utf8`. Tkinter disponible. Faltaban `pyopengltk`, `OpenGL` y `PIL`, importados en Toolkit.py:5-8, y tampoco estaba `pytest`. El lanzador de 3.11 apuntaba a un ejecutable inexistente. No se instaló nada ni se abrió el editor gráfico. La consulta de la raíz del perfil de usuario fue denegada y las unidades D y K no estuvieron accesibles. Los dos árboles necesarios y su historial sí pudieron leerse. La comprobación de propiedad de Git requirió una excepción limitada a cada consulta local, sin modificar configuración.

Se ejecutaron los módulos históricos de eventos, escenas, combate, IA, actores, animación, cámara y runtime con un controlador mínimo en memoria. Se extrajeron con el árbol sintáctico de Python los métodos originales de `Toolkit` para deserializar mapas, mover al líder, manejar fundidos, localizar actores y actualizar orientaciones. Se representaron los catálogos con los atributos de los JSON y los clips con `AnimationClip`. Se sustituyeron importaciones gráficas, ventana y audio. Para el tamaño de los PNG se leyeron sus cabeceras. No se ejecutaron scripts de objetos arbitrarios. No se escribió código de prueba en el proyecto.

La prueba arrancó `scene_inicial.json`, movió al líder con incrementos de −0,05 en y y ejecutó los comandos de escena, cámara, animaciones, movimientos y fundidos a pasos simulados de 1/60 s. Se avanzaron diálogos con Espacio. Se enviaron pulsaciones y liberaciones a `RuntimeSystem` con la espera entre entradas tácticas satisfecha artificialmente. Se invocaron los actualizadores de combate en el orden de OpglManager.py:612-639. Los aliados actuaron mediante controles simulados. Se eligieron ataques legales, movimientos hacia objetivos y fin de turno o guardia. En la prueba ganadora se orientó el grupo hacia la salida sur y se evitó bloquear (15,14). El enemigo actuó con su IA original.

**Alcance.** El controlador no reproduce todas las llamadas de los dos visores, la temporización humana, la presentación, los recursos de audio ni todas las actualizaciones libres concurrentes. La ejecución lógica verifica caminos concretos. No acredita estabilidad con Tk/OpenGL, hardware Dreamcast, rendimiento o coincidencia exacta de fotogramas. No fue posible obtener capturas reales. El plano y los diagramas son reconstrucciones.

### Registro de comprobaciones

| Prueba | Resultado observado | Clasificación |
|---|---|---|
| T1 · Entrada por paso | (10,16) → (10,11), `once=true`, `done=true` en runtime. Se procesaron los 34 comandos. Menú de tres nombres, tres enemigos preexistentes y ninguna unidad actual. | Confirmado |
| T2 · Zona y cursor | Se llamaron los dos métodos originales de dibujo registrando `draw_quad` y color en lugar de emitir OpenGL. 13 cuadriláteros, desde (10,10) hasta (12,12) a 0,05, más un cursor en (10,10). | Confirmado para datos y llamadas. Parcial para visualización |
| T3 · Selección | Flecha abajo, Espacio, A, Espacio intentó (9,10), bloqueada. C, Enter y X no cancelaron. D y Espacio colocaron a Brandom en (10,10). Se rechazó colocar a Anibal encima. Al cambiar destino sí se aceptó. | Confirmado |
| T4 · Inicio enemigo | Semilla 5, Brandom (10,10), Anibal (11,10), Carlos (12,10). Orden E 35, Brandom 32, Carlos 30, Frenazi 27, Demonio 24, Anibal 16. Sin confirmación adicional. E inició su turno. | Confirmado |
| T5 · Derrota | Murieron Demonio, Brandom y Anibal. Se cargó `game_over.json`, `game_over=true`, `runtime_world=None`. Quedó una habilidad activa en memoria. | Confirmado hasta la carga de la escena |
| T6 · Inicio aliado | Semilla 2, formación del plano. Brandom 27, Carlos 25, Anibal 21, Demonio 18, Frenazi 18 y E 17. El mismo Espacio abrió `command_menu` de Brandom. | Confirmado |
| T7 · Victoria | La última de las tres bajas enemigas disparó la rama de victoria. Frenazi usó sucesivamente los destinos (15,14), (15,12) y (15,14). Tras `testScene2.json` quedó Anibal (15,15), 3 HP. Brandom conservó 4 de 6 balas en la definición. | Confirmado |
| T8 · Retorno | Una solicitud de movimiento cambió `offx` en −0,1. En una repetición se volvió a (10,11) desde (15,15). Quedó `player_input_locked=True` con `world_event_running=False`. El mapa del editor seguía con `done=false`. | Confirmado |
| T9 · Estrés de preparación | En copias en memoria con cero candidatas hubo excepción. Con una quedaron dos pendientes. Una casilla no bloqueada a altura 6, con objeto y un neutral, admitió al líder junto al neutral. | Confirmado en variantes sintéticas |
| T10 · Casos adicionales | Z antes del turno produjo `TypeError`. Un origen de prueba (23,18) produjo `IndexError` al calcular alcance. Un evento directo con `enemy_id="missing"` reunió los tres enemigos y dejó vacías las ramas de resultado. | Confirmado en pruebas aisladas |

Las semillas se fijaron antes de tirar iniciativa y son controles de la prueba. El autor del encuentro no fijó esos números. Para repetir el despliegue ganador con giro 0, partiendo del cursor inicial, se usaron ↓, Espacio, S, A, A, Espacio para Brandom. Después Espacio, D, D, D, S, Espacio para Anibal y Espacio, D, Espacio para Carlos. La forma de jugar después influye sobre las tiradas y el desenlace.

### Defectos e incertidumbres relevantes

| Prioridad para la revisión | Evidencia y efecto |
|---|---|
| Alta · salida bloqueada | T8. EventManager.py:1480-1512 establece el bloqueo antes de rechazar un evento agotado o con condición incumplida. Toolkit.py:2046-2050 retorna si el bloqueo persiste. La condición de uso único sí impide la repetición, pero puede impedir también desplazarse. |
| Alta · capacidad y colisión | T9. Se retira al líder antes de saber si todos caben. No existe validación colectiva ni alternativa ante falta de espacio. La ocupación se contrasta solo con combatientes. |
| Alta · finalización no exclusiva | En T7 se registró un turno de Brandom entre detección de victoria y cierre. En T5 quedó `active_runtime_skill`. RuntimeCombat.py:4793-4817 y RuntimeSkill.py:1321-1336, RuntimeSkill.py:1398-1432 permiten solapamiento o retorno temprano. Un nuevo encuentro bloqueado después de Retry es un riesgo inferido, no un resultado ensayado. |
| Alta · último paso del guion | `start_combat` termina el evento. Insertar consecuencias posteriores en esa misma secuencia no las ejecutaría. La entrada directa sin ramas puede acabar con la pantalla fundida porque `finish_combat_fade` no inicia fundido de entrada por sí solo. Esta consecuencia visual queda inferida. |
| Media · centro y bordes | El líder conservó `offy≈0,5` tras colocarse. El cálculo de alcance lee la altura vecina antes de comprobar límites. En el borde positivo falló y en el negativo puede indexar la última fila o columna. Ver RuntimeCombat.py:389-398, RuntimeCombat.py:4123-4141 y RuntimeCombat.py:5122-5129. |
| Media · selección | T10 y RuntimeCombat.py:1486-1496. La confirmación básica recorre la lista y retorna al encontrar un aliado antes de comparar las coordenadas del posible objetivo. No vuelve a exigir explícitamente pertenencia al alcance. Puede depender del orden de la lista. Ver RuntimeCombat.py:1943-1968. |
| Media · habilidades y objetos | En RuntimeCombat.py:772-790 y RuntimeCombat.py:1179-1197 `target` puede leerse sin asignación si no hay unidad. Se excluyen muertos aunque exista `apply_item_revive`. La rama para reanimar no reinserta por sí sola en el orden. `Trepar` es pasiva en este mapa y se filtra del menú. La rama que dirige una habilidad a una casilla puede llegar a un cierre que presupone un objetivo con `inst`. Ver RuntimeCombat.py:1166-1171, RuntimeCombat.py:1763-1775, RuntimeCombat.py:2189-2214 y RuntimeSkill.py:1332-1337. |
| Media · efectos incompletos | `restore_sp` figura en Energizante (combate_test.json:44213-44224), sin rama equivalente en `apply_item_effect`. Las mejoras se guardan en `battle_buffs` sin lectura localizada en el cálculo de ataque o iniciativa. Una rama permite ejecutar texto de objeto en Python. No se ensayó. Ver RuntimeCombat.py:2012-2089, RuntimeCombat.py:2216-2255 y RuntimeCombat.py:2476-2523. |
| Media · coherencia del mundo | En IA.py:195 y IA.py:305 la comprobación de paso recibe el controlador de combate, que no expone `runtime_world` como el dueño esperado en EventManager.py:1428-1439. En cambio el evento de acción sí recibe al dueño. Cambiar de mapa por teletransporte reconstruye el mundo antes de validar el destino y puede dejar referencias antiguas. Ver EventManager.py:1555-1584. |

**Pruebas incluidas en el proyecto.** Se invocaron directamente con `runpy` las tres funciones de tests/test_combat_rules.py:6-52, sin pytest. Fallaron las tres. La primera proporciona una sola tirada y falla al pedir la de porcentaje en motor_rpg/domain/combat.py:94. La segunda espera crítico natural y falla en la línea 38. La tercera espera daño 6 y falla en la 52. Las dos últimas llaman sin `attacker_runtime` y la rama de crítico y daño requiere esa instancia en motor_rpg/domain/combat.py:101-108. No se concluye de ello que todo ataque jugable haga daño cero. El runtime sí pasa la instancia.

## 11. Contraste con las decisiones aprobadas de Enlace Nocturno

El resumen facilitado por el autor determina los criterios de esta sección. La columna derecha expresa propuestas de aplicación al encuentro. No fija formatos, estructuras de ejecución ni algoritmos.

| Decisiones | Antecedente y cambio necesario |
|---|---|
| 7B-01, 02 y 03 · superficies identificables y geometría | Preservar el escenario compartido. Sustituir la altura única por identidad de apoyo y posición sobre rectángulo, polígono, pendiente o superficie 3D. Dos plantas con los mismos índices no se bloquean automáticamente entre sí. |
| 7B-04 y 05 · generación, huecos y exclusiones | Una superficie generada y editada puede ser soporte. Un hueco elimina apoyo. Una exclusión limita el uso. Mostrar por separado por qué falla una colocación. `is_block` no distingue esos casos. |
| 7B-06 y 07 · niveles y posición relativa | Un nivel organiza. No concede conexión, altura o permiso. Conservar la superficie y la posición relativa de cada participante al capturar el estado de exploración. |
| 7B-08 · plantillas | Reutilizar configuraciones espaciales con referencias resueltas por instancia. Valorar plantillas de despliegue como extensión. Evitar que editar una definición mueva silenciosamente encuentros existentes. |
| 7B-09 y 10 · cuadrícula e identidad contextual | Mantener una cuadrícula global. La reserva debe distinguir escena, superficie, índices y configuración de cuadrícula. Permitir seleccionar y filtrar pisos superpuestos en la vista previa. |
| 7B-11 y 12 · cobertura y centrado | Separar generación de la casilla, pertenencia a la zona y ocupabilidad. Incluso con cobertura suficiente se debe poder apoyar el centro y el cuerpo. Eliminar el desplazamiento libre al adoptar posición táctica y calcular la altura sobre el soporte. |
| 7B-13 y 14 · direcciones y costes | El ajuste por recorrido debe respetar cuatro u ocho direcciones, esquinas y costes de proyecto cuando correspondan. El coste normal uniforme no obliga a copiar la búsqueda de coste unitario del prototipo. Decidir si preparar consume recursos de turno. |
| 7B-15 y 16 · patrón y giro | Reservar toda la huella desde su anclaje y ofrecer solo rotaciones lógicas admitidas. Girar cámara o sprite no cambia la reserva. Decidir si se exige que todo el patrón quede dentro de la zona. |
| 7B-17 · varios apoyos | Verificar cada casilla de la huella y la compatibilidad entre apoyos cuando el personaje lo permita. Comprobar conexiones y desnivel. No deducir compatibilidad de la cercanía en planta. |
| 7B-18 y 19 · conexiones | El ajuste que desplace una entidad debe usar conexiones ordinarias válidas y transiciones especiales explícitas, con requisitos propios por dirección. El ejemplo de Frenazi demuestra que la conectividad afecta al resultado incluso con pocas unidades. |
| 7B-20 y 21 · accesos y disponibilidad | Una región de acceso sirve para atravesar una conexión. Una de despliegue define destinos iniciales. Sus reglas se coordinan pero no son intercambiables. Reevaluar disponibilidad por personaje, interruptores y eventos antes de confirmar. |
| 7B-22 y 23 · soportes móviles y transporte | Conservar posición relativa al soporte y cuadrícula única. Si el transporte impide un centro válido, proponer espera o rama de contingencia antes del primer turno. No inventar otra cuadrícula ni trasladar al piso más cercano. |
| 7B-24 y 25 · trayectorias, volumen y excepciones | Distinguir colocación inicial expresamente autorizada de desplazamiento de una entidad ya presente. Validar siempre destino, dimensiones y restricciones. Si existe recorrido, validar la trayectoria y solo las excepciones permitidas por esa transición. Sin simulación física. |

**Coordinación con decisiones oficiales.** En `../Interfaz_grafica_windows/docs/SCENE_MODEL.md`, líneas 160–172, las zonas pueden distinguir alturas y seguir entidades. La posición de disparo no tiene por qué delimitar el despliegue. `TECHNICAL_DECISIONS.md`, líneas 147, 154–155 y 160–163, preserva la terminación de habilidades y los contextos. `PROJECT_FORMAT.md`, líneas 325–370, 406–426, 483–501 y 939, separa disparadores, condiciones, ejecuciones, resultados, concurrencia, cancelación, restricciones, continuidad, rutas y controles. Una solicitud de encuentro no debería cortar una habilidad iniciada ni liberar restricciones ajenas.

**Requisitos que conviene explicitar.** El comportamiento histórico respalda la activación por evento, la composición por bandos, la información previa de enemigos, la elección del personaje y del destino, la ausencia de turnos mientras se coloca y la continuidad con una escena de resultado. La revisión libre de la formación, confirmación separada, zonas editables, suplentes, recuperación ante imposibilidad y reglas de transporte durante la preparación son ampliaciones o cuestiones abiertas en el material aportado. No se atribuyen al prototipo.

## 12. Evaluación de 7B-26 y texto para deliberación

**Dictamen.** La redacción propuesta cubre bien identidad, escenarios compartidos, ajuste, posiciones predefinidas, resolución previa de conflictos y retorno con posición final. Resulta insuficiente para garantizar la experiencia recordada. Un sistema que eligiera automáticamente todas las casillas dentro de las regiones cumpliría su texto sin ofrecer ninguna decisión al jugador. La previsualización del editor tampoco garantiza la interacción en partida.

| Alternativa pendiente | Ventaja | Límite frente al caso real |
|---|---|---|
| A · ajuste automático | Conserva continuidad en un encuentro repentino con los actores presentes. | No resuelve por sí sola acompañantes ausentes, puesta en escena preparada o elección manual. Un ajuste próximo en planta puede estar en otra superficie. |
| B · posiciones predefinidas | Permite reproducir una disposición diseñada y prever los enemigos. | Puede ignorar posiciones alcanzadas en exploración y no da libertad de formación. Debe definir qué autoriza la reubicación de una entidad presente. |
| C · modelo híbrido configurable | Permite conservar enemigos ya presentes, incorporar reservas y delegar al jugador el despliegue de su grupo. | Requiere reglas de prioridad, interacción, validación y contingencia. Conviene permitir políticas por bando o participante dentro del encuentro. |

**Recomiendo C con dos decisiones funcionales separadas.** La transición es necesaria incluso cuando nadie interactúa con un menú. El despliegue manual requiere decisiones de experiencia del jugador que pueden variar entre encuentros. Como alternativa más breve se podría mantener una sola decisión con dos apartados normativos y casos de aceptación independientes. Dejar la interacción implícita en «regiones configurables» mantendría la ambigüedad.

### Ciclo propuesto para revisar con el autor

| Momento lógico | Responsabilidad y condición de salida |
|---|---|
| 1. Activación | Recibir una solicitud identificable desde el sistema de eventos. Comprobar condiciones y evitar dos comienzos del mismo encuentro. Resolver solicitudes incompatibles conforme a D-21. |
| 2. Preparación | Identificar participantes, reservas, apoyos, rutas en curso, entidades externas y políticas. Esperar habilidades no interrumpibles. Delimitar qué sigue activo y qué controles se restringen. Comprobar que existe una solución para los obligatorios o informar imposibilidad. |
| 3. Despliegue | Reservar posiciones fijas y realizar ajustes o propuestas manuales según configuración. Mostrar ocupación, candidatos y restricciones. No abrir turnos, ejecutar IA táctica ni cobrar acciones ordinarias durante esta interacción. |
| 4. Confirmación | Validar otra vez el conjunto completo y el estado dinámico. Con intervención manual, proponer una aceptación explícita tras revisar. Sin intervención, la validación puede ser automática. Si falla, conservar la edición posible o devolver una causa definida. |
| 5. Combate activo | Establecer las ocupaciones y el primer turno una sola vez. Consumir la entrada de confirmación antes de habilitar las órdenes del turno. |
| 6. Finalización | Determinar resultado y consecuencias una vez, impedir turnos adicionales, completar acciones no interrumpibles y comunicar el resultado a quien lo espera. |
| 7. Regreso | Conservar identidad y posición final válida de cada superviviente salvo consecuencia explícita. Resolver acompañantes, derrotados, cámara, música, controles y continuaciones. Una derrota o cambio de escena puede tener otro destino. |

Son responsabilidades observables. No se propone exigir siete pantallas, clases ni estados serializados. Cuando no haya intervención manual, la preparación y la confirmación pueden ser inmediatas si se satisfacen todas las condiciones.

### Texto candidato para 7B-26 · cambio de modo

La exploración y el combate comparten las entidades, superficies y definiciones espaciales de la escena. Cada solicitud de encuentro establece qué participantes intervienen y qué políticas de posición se aplican. Se admite conservar la posición mediante ajuste controlado, usar destinos predefinidos o solicitar un despliegue dentro de regiones autorizadas. Las políticas pueden combinarse en un encuentro.

Antes del primer turno se resolverán las acciones previas incompatibles y se validarán de manera conjunta los destinos, las huellas y los desplazamientos que correspondan. Un ajuste respetará el apoyo contextual, los recorridos autorizados, la dirección y disponibilidad de las conexiones y las restricciones del personaje. Ante una imposibilidad se dará un resultado o alternativa definidos sin dejar una ocupación parcial ni asignar arbitrariamente otra superficie.

Los turnos solo podrán empezar tras confirmar una configuración válida. Al terminar se resolverán las consecuencias una sola vez y se comunicará el resultado al sistema de eventos. Si se reanuda la exploración, cada participante que continúe en la escena conservará su identidad y posición espacial resultante, salvo efectos explícitos. Se liberarán únicamente las restricciones propias del encuentro.

### Texto candidato independiente · regiones y despliegue manual

El encuentro podrá habilitar una preparación interactiva anterior al primer turno. El autor podrá configurar regiones de despliegue por bando o participante y definir su relación con superficies y referencias espaciales. Podrán coexistir posiciones fijas, actores preexistentes y participantes que el jugador deba colocar.

El jugador podrá elegir entre los integrantes habilitados, previsualizar sus posiciones válidas y revisar la formación antes de aceptarla. Se propone admitir recolocación, retirada provisional y rotaciones lógicas permitidas. La visibilidad de los rivales y las reglas para miembros obligatorios u opcionales se definirán expresamente. Ninguna unidad actuará por turno durante esta fase.

El editor permitirá previsualizar el encuentro con sus distintas superficies, restricciones y ocupaciones. El juego verificará de nuevo las condiciones vigentes al confirmar. Si no cabe una formación obligatoria se ofrecerá una respuesta definida por el encuentro. Cancelar un destino, deshacer una colocación y cancelar el encuentro serán operaciones distintas.

**Estos textos son propuestas.** La segunda decisión queda sin número y ambas quedan pendientes de aprobación. El prototipo confirma cada colocación por separado y comienza automáticamente con la última. La revisión global y la retirada provisional recomendadas cambian deliberadamente ese comportamiento.

### Preguntas de aprobación pendientes

| Pregunta para el autor | Recomendación inicial sujeta a revisión |
|---|---|
| ¿Quién puede activar un encuentro y cuándo se consume una activación única? | Permitir eventos con condiciones y resultado explícito. Distinguir solicitud aceptada, primer turno y resultado. Definir qué ocurre ante cancelación o imposibilidad. |
| ¿Qué unidades se incorporan y cuáles se reservan? | Selección explícita por instancia, bando o regla del encuentro. Acordar mínimos, máximos, obligatorios, suplentes, aliados externos y trato de quienes no participan. |
| ¿Se conservan o se crean enemigos? ¿Qué sabe el jugador? | Admitir los ya presentes y entradas definidas por evento, con visibilidad previa configurable. Decidir si se admiten alternativas o azar y cuándo se fijan. |
| ¿Quién define la zona y cómo se mide pertenencia? | Combinar regiones de escena referenciadas y regiones relativas a un anclaje como el líder. Proponer huella completa dentro de la zona salvo excepción definida. Elegir criterio para bordes y apoyos múltiples. |
| ¿Cuánto se permite ajustar y con qué prioridad? | Límite configurable por recorrido admisible. Priorizar restricciones fijas, preservar posiciones compatibles y comprobar que todas las obligatorias caben. Acordar desempate estable sin depender del escaneo de la matriz. |
| ¿Puede el jugador cambiar una formación validada provisionalmente? | Permitir editar, retirar y rotar antes de una confirmación separada. Decidir si se admite autocompletar y si algún encuentro comienza con la última colocación. |
| ¿Qué ocurre cuando falta espacio? | Mantener el control, explicar el impedimento y ofrecer reordenar, otra región autorizada, reintento o resultado de imposibilidad. No omitir obligatorios ni mover silenciosamente al grupo. |
| ¿Qué sigue avanzando durante la preparación? | Definir para eventos, plataformas, animaciones, condiciones, efectos temporales y reservas. Esperar compatibilidad de cuadrícula o activar una contingencia. Decidir si unidades en transporte pueden quedar pendientes. |
| ¿Cómo se manejan abandono, guardado y retorno? | Configurar puntos de cancelación y efectos persistentes. Acordar puntos seguros de guardado, restauración de asignaciones y cómo retoma el evento su resultado. Definir destino de bajas, reservas y aliados que ya estaban presentes. |

### Casos de aceptación propuestos, aún no ejecutados en Enlace Nocturno

- Repetir el encuentro histórico con tres enemigos preexistentes, tres integrantes elegibles y dos plazas bloqueadas. Verificar que ningún turno o ataque use la pulsación de confirmación.
- Superponer una pasarela y una calle en los mismos índices. Ajustar sin intercambiar superficies. Rechazar el centro sin apoyo aunque la cobertura permita generar la casilla.
- Intentar desplegar una criatura con huella en L junto a un hueco. Girarla lógicamente sin cambiar la cámara y comprobar todas las casillas, incluidos apoyos múltiples permitidos.
- Ofrecer suficientes casillas por número pero ninguna formación válida por geometría. Comprobar que se comunica el fallo sin consumir recursos o dejar bloqueado al jugador.
- Cerrar una conexión unidireccional o mover una plataforma entre la propuesta y la confirmación. Revalidar sin crear una segunda cuadrícula y respetar el transporte.
- Solicitar el encuentro durante una habilidad, durante una transición especial y desde dos eventos simultáneos. Comprobar finalización íntegra, prioridad y liberación de restricciones.
- Probar victoria, derrota del líder, retirada permitida e imposibilidad de despliegue. Verificar una sola consecuencia, ausencia de turnos posteriores, posición final, reentrada en la zona y continuidad de la partida.

### Qué se preservaría en una recreación funcional del caso

El evento de paso podría solicitar un encuentro con tres enemigos ya presentes y un grupo de tres integrantes obligatorios. Podría usar una región relativa al líder, calculada una vez al abrir la preparación y ajustada a las superficies válidas. La selección del jugador elegiría el orden de colocación, sin fijar el de iniciativa. La confirmación explícita, si se acepta, reemplazaría el cierre automático histórico en este ejemplo. Al ganar, el evento recibiría el resultado y decidiría qué acompañantes permanecen en el mundo. El ajuste de posiciones existentes, el ingreso de reservas y el traslado por evento tendrían reglas distinguibles.

## 13. Inventario y trazabilidad

Los intervalos dentro del informe identifican las ramas examinadas. Las referencias del prototipo corresponden a la revisión principal salvo indicación de archivo ZIP o revisión anterior. En el HTML, las referencias de código enlazan a esa revisión. Para los JSON grandes puede ser necesario consultar el archivo local por línea.

| Conjunto | Archivos y nivel de inspección |
|---|---|
| Entrada y antecedentes | `README.md`, `pyproject.toml`, `docs/AUDIT.md` y `editor de mapas v12.py`, líneas 1–8. La auditoría previa es contexto. Se dio precedencia al código y a las pruebas presentes. |
| Editor y almacenamiento | `Toolkit.py`, `Tile.py`, `ActorAsset.py`, `ActorInstance.py`, `ActorCreatorWindows.py`, `EventTileEditor.py`, `SceneCommands.py` y `SceneCreator.py`. Consultas complementarias a `SkillAsset.py`, `SkillCreatorWindows.py` y `AssetEditor.py`. |
| Ejecución | `RuntimeSystem.py`, `RuntimeWorld.py`, `RuntimeActor.py`, `EventManager.py`, `SceneManager.py`, `RuntimeCombat.py`, `RuntimeSkill.py`, `IA.py`, `BasicScripts.py`, `RuntimeMusic.py` y `VisualNovelScene.py`. Se distinguieron métodos homónimos de `Toolkit` y `RuntimeActor` por sus llamadas. |
| Presentación y reglas | `OpglManager.py`, `SpriteManager.py`, `Camera.py`, `CameraAnimator.py`, `RuntimeMenu.py`, `config.py`, `motor_rpg/domain/config.py`, `motor_rpg/domain/combat.py` y `tests/test_combat_rules.py`. La cuadrícula de 24 × 24 procede de motor_rpg/domain/config.py:10-16 y config.py:8-16. |
| Datos principales | `combate_test.json`, `combate_test1.json`, `scenes/scene_inicial.json`, `scenes/testScene.json`, `scenes/test.json`, `scenes/testScene2.json`, `scenes/win_combat.json`, `scenes/game_over.json`, `scenes/init_scene.json`, `scenes/main_title.json` y `scenes/to_main_menu.json`. scenes/test.json:194-198 también declara inicio. Su destino para Carlos es (5,9), distinto de (4,9) en scenes/testScene.json:132-137. |
| Barrido complementario | Se localizaron 33 JSON externos a los ZIP, incluidos 15 en `scenes/`. Se buscaron activadores y posiciones en `entrada.json`, `entrada2.json`, `cuarto.json`, `pared autotile test.json`, `prueba 1.json` a `prueba 3.json`, `prueba4.json`, `test4.json` y `test5.json`. Búsqueda de referencias en `legacy/`, `src - copia/`, `cd/` y `export_dc/`. No se auditó integralmente el exportador ni se ejecutaron binarios. |
| Variantes | `legacy/RuntimeCombat.py`, `RuntimeCombat.zip`, `EditordeMapasV12.zip` y `v15.zip`. Inspección en memoria de índices, inicio de combate, eventos y mapas pertinentes. Historial de `RuntimeCombat.py` y `Toolkit.py`. |
| Marco de Enlace Nocturno | `../Interfaz_grafica_windows/docs/ARCHITECTURE.md`, `SCENE_MODEL.md`, `PROJECT_FORMAT.md`, `TECHNICAL_DECISIONS.md` y `ROADMAP.md`. Se usaron los antecedentes de arquitectura, las decisiones de eventos y el material 7B proporcionado, sin completar por inferencia el texto oficial. |

**Integridad.** Se preservaron las cuatro imágenes locales sin seguimiento `obj/Lowpoly_Laptop_1.jpg`, `obj/Lowpoly_Laptop_2.jpg`, `obj/Lowpoly_Laptop_Nor_1.jpg` y `obj/Lowpoly_Laptop_Nor_2.jpg`. No se modificaron archivos históricos ni documentación oficial. No hubo instalación, implementación, commit, push o aprobación.

**Límite del dictamen.** El hallazgo sólido para 7B es la existencia de una decisión del jugador antes del primer turno. El tamaño 5 × 3, el grupo fijo, el reclutamiento global del mapa, la falta de revisión y el cierre del guion inicial son particularidades de esa versión. Ninguna debe convertirse por defecto en requisito de Enlace Nocturno.
