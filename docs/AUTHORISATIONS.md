# Registro de decisiones y autorizaciones del autor

El registro comienza con la formalización de MT-01–MT-13. No reconstruye permisos históricos. Cada acto tiene alcance propio. Una casilla pendiente no concede permiso.

| Acto | Qué establece |
|---|---|
| Aprobación de diseño | Requisitos y decisiones adoptados |
| Autorización de ejecución | Trabajo concreto que puede realizarse y límites |
| Autorización de commit | Cambios que pueden registrarse y rama de destino |
| Autorización de push | Referencia que puede publicarse y destino remoto |
| Aceptación de entrega | Conformidad con los resultados de una versión identificada |
| Autorización de integración | Incorporación de una versión determinada a la rama indicada |
| Cierre formal | Finalización expresa de la etapa indicada |

## Decisiones registradas en esta transición

Fuente de las entradas siguientes: instrucción expresa del autor «Enlace Nocturno — Formalización de la metodología de trabajo compartida». No se atribuyen fechas de aprobación no comunicadas.

- **Aceptación de entrega.** El autor aprobó [7D.3c-I](../INFORME_ETAPA7D3C_I.md) y su auditoría independiente. Referencia auditada en `AlmadaBraian/NuevoMotor3dDreamcast`, rama `Interfaz_grafica`, commit [065134dd1a2dedfedc67105be324eb715d739c32](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/065134dd1a2dedfedc67105be324eb715d739c32). 7D.3c sigue abierta.
- **Aprobación metodológica.** El autor aprobó [MT-01–MT-13](WORKFLOW.md), incluido el uso del repositorio público actual como único espacio compartido para coordinación, documentación, investigación y revisiones preliminares.
- **Ejecución autorizada.** Exclusivamente formalizar esta metodología en documentación. La entrega documental espera revisión. No hay permiso para iniciar 7D.3c-II–V, modificar producto ni seleccionar backend.
- **Actos pendientes al formular la instrucción inicial.** Para esta formalización no se concedieron aceptación, commit, push, integración, cambio de visibilidad ni cierre. El uso de GitHub no los implica.

## Incidencia de publicación de MT-01–MT-13

Se propuso utilizar la rama `revision/metodologia-MT01-MT13` para publicar la entrega documental. No se ha identificado en la evidencia revisada una autorización expresa del autor que explique la publicación directa realizada posteriormente en `Interfaz_grafica`.

| Campo | Registro |
|---|---|
| Commit publicado | [03729c185784d9c36af5d6941a929bc2dc7c5131](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/03729c185784d9c36af5d6941a929bc2dc7c5131) |
| Commit padre | `065134dd1a2dedfedc67105be324eb715d739c32` |
| Mensaje | `investigacion` |
| Archivos incluidos | Los ocho previstos |
| Autorización que originó la publicación directa | No determinada |
| Resolución propuesta | Utilizar la publicación existente como referencia de revisión |
| Aceptación definitiva | Pendiente |

La revisión técnica de ChatGPT recomendó conservar la publicación existente y evitar su duplicación. Esta recomendación no constituye por sí misma una autorización del autor.

La entrega documental permanece pendiente de auditoría independiente y aceptación definitiva. La publicación existente no habilita 7D.3c-II.

## Acto posterior e independiente de regularización documental

Mediante «Autorización — Regularización documental MT-01–MT-13», el autor aprobó conservar la publicación anterior como referencia de revisión y aplicar el ajuste propuesto exclusivamente a `PROJECT_STATUS.md`, `docs/AUTHORISATIONS.md` y `docs/TASKS.md`. Autorizó crear un único commit con ese ajuste sobre la base `03729c185784d9c36af5d6941a929bc2dc7c5131` y publicarlo mediante push directo en `Interfaz_grafica` de `AlmadaBraian/NuevoMotor3dDreamcast`.

El permiso se limita a esta regularización. No autoriza retroactivamente la publicación anterior ni modifica de forma permanente MT-01–MT-13. La formalización sigue pendiente de aceptación y cierre. 7D.3c-II continúa sin autorización.

## Actos posteriores de la instrucción «Enlace Nocturno — Autorización de ejecución de 7D.3c-II»

- **Aceptación definitiva y cierre administrativo.** El autor aceptó MT-01–MT-13 y su regularización documental. Se registra su cierre administrativo. Las menciones anteriores a revisión o aceptación pendientes describen el estado de cada acto histórico. Se conserva la incidencia de origen sin atribuir permisos retroactivos.
- **Ejecución.** El autor autorizó exclusivamente C01 y C02 de A-146 sobre `4d21e561a0afe1ed9e93b3cd624a78a44a0e7632` en `Interfaz_grafica`. Se mantiene la referencia aceptada de I. [II se presenta localmente](../INFORME_ETAPA7D3C_II.md) para revisión del autor y auditoría independiente. Sin aceptación, cierre, commit, push, merge ni autorización de III–V.

## Autorización independiente de publicación para auditoría de 7D.3c-II

Por la instrucción «Enlace Nocturno — Autorización de publicación para auditoría de 7D.3c-II», el autor autorizó crear la rama `revision/7D3c-II` desde `4d21e561a0afe1ed9e93b3cd624a78a44a0e7632`, registrar la entrega completa en un único commit y publicar exclusivamente esa rama en `AlmadaBraian/NuevoMotor3dDreamcast`. El informe y el acto de ejecución anterior describen el estado local previo a este permiso.

La revisión preliminar favorable deja II presentada para auditoría independiente de ChatGPT y decisión del autor. No se autorizan aceptación, cierre, integración, publicación directa en `Interfaz_grafica` ni inicio de III.

## Integración y cierre formal de 7D.3c-II

**Aceptación y cierre.** Mediante «Enlace Nocturno — Autorización de integración y cierre formal de 7D.3c-II», el autor aceptó la entrega C01–C02 de A-146 y el [dictamen independiente de ChatGPT](../DICTAMEN_AUDITORIA_7D3C_II.md), favorable con las limitaciones L01–L05 de su sección 4, aceptadas íntegramente. Se registra el cierre formal de II. Las menciones anteriores a revisión pendiente reflejan el estado previo a esta decisión.

**Alcance de la verificación.** Codex ejecutó las [pruebas Release](../PRUEBAS_7D3C_II.md), con 6/6 sin editor y 6/6 con editor al final, y verificó las 72 huellas del inventario. ChatGPT revisó código y registros, contrastó las 2.000 filas de índices y recalculó la huella del inventario y 9 de sus 72 entradas. No recompiló ni repitió las suites Windows o el oráculo. El dictamen es posterior al commit técnico y queda fuera de su inventario histórico.

**Integración y publicación autorizadas.** Se integró por `git merge --ff-only` en `Interfaz_grafica` desde `4d21e561a0afe1ed9e93b3cd624a78a44a0e7632` hasta [`0bb60de260817185a949c7eb6bec7ff70e3e2f9b`](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/0bb60de260817185a949c7eb6bec7ff70e3e2f9b). Se conserva `revision/7D3c-II`. El complemento documental autorizó incluir el dictamen íntegro (SHA-256 `8288bde7b3b0e7dde290d55a27899099844853b275c086dce8e953ab6e2131b9`) junto con PROJECT_STATUS.md, docs/AUTHORISATIONS.md y docs/TASKS.md en el único commit administrativo y publicar la rama de desarrollo.

**Excepción puntual.** La autorización complementaria permite conservar sin seguimiento dos archivos locales. Se verificó la ausencia de colisiones de ruta. Sus SHA-256 previos a la integración se registran para contraste. Esta excepción no modifica MT-01–MT-13.

| Archivo local excluido del índice | SHA-256 previo |
|---|---|
| `DECISIONES_7D3C_PROPUESTA_RATIFICACION.md` | `ac56d89486c7f2b4d62b5b75f6a3a19f6d483a867696b95b4ccbf023cbf732da` |
| `INSTRUCCION_CODEX_7D3C_I.md` | `63e6f6f07ddb588ccc354a15411769d0cb8e31e4f527d3df32624082c071de4f` |

7D.3c sigue abierta. III, IV y V quedan sin iniciar ni autorizar. No se selecciona backend ni se cierra ningún pendiente técnico, incluidos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. Las 17 regresiones integrales siguen pendientes para V.

## Ejecución de 7D.3c-III

Por «Enlace Nocturno — Ejecución autorizada de 7D.3c-III», el autor autorizó exclusivamente III-01 a III-08 sobre `Interfaz_grafica` en `11400d0ca0809cd9b4f48837d6f4b90c0a5f262f`. Comprende investigación, banco aislado, pruebas, mediciones y documentación de C03 y relaciones aplicables. Se preservan L01–L05 y todos los pendientes.

[Entrega local presentada para revisión](../INFORME_ETAPA7D3C_III.md). Sin autorización de commit, publicación, integración, aceptación, cierre, selección o incorporación de backend ni inicio de IV o V. La excepción del cierre anterior no se extiende a otras operaciones Git.

## Mantenimiento

Añadir cada decisión posterior sin borrar la anterior. Registrar tipo de acto, alcance, exclusiones, fuente verificable y, cuando se conozcan, fecha comunicada, rama, SHA y destino. En una rectificación indicar qué decisión reemplaza. Si falta una referencia, dejar constancia y completarla cuando exista. Actualizar [tareas](TASKS.md) y [estado](../PROJECT_STATUS.md) de forma coherente.

## Publicación, aceptación y cierre de 7D.3c-III · 27/12/2026

El autor autorizó publicar la entrega para auditoría en `revision/7D3c-III`. El [commit experimental a7fb454](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/a7fb4541f5b01947d60265f20dd8465c00de717b) conserva el estado de presentación local anterior a esa autorización.

El autor aceptó posteriormente la entrega y el [dictamen independiente de ChatGPT](../DICTAMEN_AUDITORIA_7D3C_III.md), incluidas O01–O06 y la continuidad de L01–L05. ChatGPT verificó 13 huellas seleccionadas y revisó los registros. Las 74 comprobaciones y las ejecuciones Release con y sin editor corresponden a Codex.

Por autorización expresa se integró mediante `git merge --ff-only` desde `11400d0ca0809cd9b4f48837d6f4b90c0a5f262f` en `Interfaz_grafica`, conservando la rama de revisión. El autor autorizó un único commit administrativo con el dictamen y los tres documentos de coordinación, su publicación y la excepción puntual para los dos archivos locales sin seguimiento identificados en el cierre de II.

Se cierra III exclusivamente como investigación experimental. Siguen vigentes A-146, AC03 y todos los pendientes técnicos. El backend sigue sin seleccionar. IV, V y nuevas investigaciones carecen de autorización.

## Investigación complementaria 7D.3c-III.1

Con posterioridad al cierre de III, el autor autorizó sobre `61ee53a1351181089be1cb859715700cd06fb7e6` la comparación experimental de CGAL y alternativas, la verificación geométrica y una recomendación para A-146 y AC03. [Entrega local](../INFORME_ETAPA7D3C_III_1.md) pendiente de revisión. No autoriza cambios productivos o normativos, incorporación de dependencias, commit, publicación ni inicio de IV o V.

## Cierre de 7D.3c-III.1

El estado anterior corresponde a la presentación local. El autor autorizó después la publicación para auditoría en `revision/7D3c-III.1`. ChatGPT verificó la [entrega publicada](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/5aaa13a59ffe2e3ec6cc29492c6a5b2fb1925a08) de un commit con nueve archivos nuevos y tres modificados, sin cambios productivos ni normativos.

**Dictamen independiente favorable con limitaciones.** ChatGPT revisó código, documentación y CSV sin recompilar ni repetir las ejecuciones Windows de Codex. Contrastó 100/100 casos en las propiedades geométricas directas evaluadas con Boost racional y 35/35 consultas independientes. CGAL tuvo mayor rendimiento experimental, con nueve discrepancias de componentes y dos de área central. El código y los resultados publicados respaldan los siete controles de detección.

El autor aceptó la entrega y el dictamen, autorizó la integración, el cierre formal y la publicación de un único commit administrativo de coordinación. Se integró `5aaa13a59ffe2e3ec6cc29492c6a5b2fb1925a08` mediante `git merge --ff-only` desde la base indicada en `Interfaz_grafica`, conservando la rama de revisión. Se cierra exclusivamente la investigación complementaria.

Boost racional queda recomendado como candidato prioritario, sin selección definitiva. La exactitud comienza en las coordenadas binary64 recibidas. Siguen pendientes la conversión fiel desde II, la validación de entradas, la certificación de fronteras y continuidad, los límites de recursos y la evaluación de distribución. Se preservan A-146, AC03, O01–O06, L01–L05 y todos los pendientes técnicos. No se autorizan nuevas investigaciones, IV ni V.

## Ejecución de 7D.3c-IV

Tras III.1, el autor aprobó Boost.Geometry 1.93.0 con Boost.Multiprecision `cpp_rational` como backend inicial condicionado del editor Windows y autorizó IV sobre `37169bdd2016619eee223d3e27a3eb0d436ad988`. El alcance comprende adaptador neutral, conversión verificable, C04–C05, recursos, diagnósticos y comprobaciones focales. AC03 bloquea operaciones sin garantía suficiente. Se mantienen O01–O06, L01–L05 y los pendientes técnicos. [Entrega local](../INFORME_ETAPA7D3C_IV.md) pendiente de auditoría y aceptación. Sin autorización de commit, publicación, cierre ni inicio de V.

## Cierre de 7D.3c-IV

El registro anterior describe la presentación local. El autor autorizó después la publicación de la entrega y de la corrección en `revision/7D3c-IV`. Aceptó técnicamente la [versión corregida](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/679973a212a6d0ea500caa3572001b9e7dfe5361), aprobó el dictamen independiente favorable con limitaciones y autorizó el cierre formal de IV, un único commit documental y su publicación en `Interfaz_grafica`. Se integró mediante `git merge --ff-only` desde `37169bdd2016619eee223d3e27a3eb0d436ad988` hasta `679973a212a6d0ea500caa3572001b9e7dfe5361`. Se conserva la rama de revisión.

Los [registros de Codex](../resultados7D3C_IV/correccion/verification.log) acreditan 8/8 pruebas focales Release y 100 contrastes sin discrepancias por configuración, con y sin editor. La vigencia se refiere a la instantánea evaluada. La carga del hueco decimal terminó con código 1 y cero candidatos examinados por área proyectada sin verificar. Bajo AC03 siguen bloqueadas las rotaciones no cardinales y los huecos decimales problemáticos.

Se cierra únicamente IV. Boost.Geometry 1.93.0 con Boost.Multiprecision `cpp_rational` sigue como backend inicial condicionado de Windows. Se mantienen O01–O06, L01–L05, CB02 y todos los pendientes técnicos, incluidos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. A-146 permanece incompleta. La verificación integral, incluidas las 17 regresiones Release, queda reservada a V, sin iniciar ni autorizar.

## Verificación de 7D.3c-V

Después del cierre de IV el autor autorizó la verificación integral sobre `Interfaz_grafica` en `6d5f340343c1808eecbcd7ec71ddf162ad14ac31`. Comprende pruebas, mediciones, trazabilidad e informe. La [entrega local](../INFORME_ETAPA7D3C.md) queda presentada para revisión. Toda corrección productiva requiere autorización previa. Se mantienen AC03, CB02, O01–O06, L01–L05 y todos los pendientes. No se autorizaron commit, publicación, integración, aceptación, cierre ni etapas posteriores.

## Cierre de 7D.3c-V

Tras la presentación local, el autor autorizó publicar V en `revision/7D3c-V`, aceptó la [entrega publicada](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/20a472d81fe88ac3684f48e416cf8298de309f6b) y el dictamen independiente favorable con limitaciones. Autorizó el avance rápido desde 6d5f340, el cierre exclusivo de V y un commit documental con publicación en desarrollo. Se integró por avance rápido conservando la rama de revisión.

7D.3c y A-146 siguen abiertas. Se mantienen las condiciones y pendientes anteriores. La autorización de V.1 cubre las correcciones CV01–CV04 y su verificación local. No incluye publicación de V.1 ni avances posteriores.

## Cierre de 7D.3c-V.1

Tras la autorización inicial de ejecución local, el autor autorizó por separado la publicación para auditoría en `revision/7D3c-V.1`. Aprobó el dictamen independiente y aceptó técnicamente la [entrega CV01–CV04](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/78e7da52954271d3f0a707c00e5b9f9c356ac063) dentro de su alcance limitado. Autorizó la integración, un único commit documental y su publicación en desarrollo. Se integró por avance rápido desde `528db1ef03968641ec87ff7f3bcb0021145db73a` y se conservó la rama de revisión.

Queda formalmente cerrada solo V.1. La generación oblicua certificada para paralelogramos sin recortes sigue separada del generador general. No se ha demostrado la generación oblicua general con huecos, concavidades, componentes múltiples o cargas grandes. Continúa pendiente coordinar la validación táctica y la de autoría. Se mantienen el timeout intermitente de `sketch`, los bloqueos geométricos restantes, AC03, CB02, O01–O06, L01–L05 y todos los pendientes anteriores. 7D.3c y A-146 siguen abiertas. No se autorizan nuevas etapas ni correcciones.

## Ejecución local de 7D.3c-V.2

El autor autorizó CG01–CG05 sobre `592251f9cc7b4ff92f1dec3248de5f2c5bf32bd2`. El alcance comprende generalización e integración geométrica, validación de autoría, mediciones y verificación de A-146. Se mantienen AC03 y los contratos vigentes. La [entrega local](../INFORME_ETAPA7D3C_V2.md) queda pendiente de revisión. No se autorizan commit, publicación, integración, cierre ni etapas posteriores.

## Cierre de 7D.3c-V.2

Tras la entrega local, el autor autorizó publicar un único commit para auditoría independiente en `revision/7D3c-V.2`. Aprobó el dictamen técnico favorable y aceptó la [entrega CG01–CG05](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/8f534f53d6392ce9eb76cb08e546077620960c78). Por autorización expresa, `Interfaz_grafica` avanzó por fast-forward desde `592251f9cc7b4ff92f1dec3248de5f2c5bf32bd2` hasta `8f534f53d6392ce9eb76cb08e546077620960c78`. Se conserva la rama de revisión. El autor autorizó el commit administrativo de cierre y su publicación en desarrollo.

Se cierra exclusivamente V.2. Quedan pendientes los contactos oblicuos exactos y la certificación de cobertura y componentes en los casos indeterminados, incluidos los límites documentados en [edge_1 y edge_2](../INFORME_ETAPA7D3C_V2.md#cg05--evidencia-y-límites). Sigue pendiente completar la equivalencia con la validación de autoría de 7C.1 (L04). Se mantienen AC03, las limitaciones y los pendientes anteriores. 7D.3c y A-146 siguen abiertas. No se autoriza iniciar V.3 ni 7D.3d.

## Ejecución local de 7D.3c-V.3

Después del cierre de V.2 el autor autorizó exclusivamente la ejecución local de CV3-01 a CV3-05 en Interfaz_grafica sobre `33a219cf3dae7dcb680a1c650df32d4bcf4f4130`. Comprende contactos y cobertura, componentes, coordinación de autoría, verificación, recursos y evaluación de A-146. La [entrega local](../INFORME_ETAPA7D3C_V3.md) queda pendiente de revisión. Se mantienen AC03 y los contratos aprobados. No se autorizan commit, publicación, integración, cierre ni etapas posteriores.

## Cierre de 7D.3c-V.3

El autor autorizó por separado la publicación de la [entrega de V.3](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/ec0db941175bccc89c4c48e54a3279dd3347100f) en `revision/7D3c-V.3`. Tras aprobar el dictamen de auditoría independiente, aceptó la entrega y autorizó la integración, el cierre limitado a V.3 y la publicación de un único commit documental en desarrollo. Se integró mediante `git merge --ff-only` desde `33a219cf3dae7dcb680a1c650df32d4bcf4f4130` hasta `ec0db941175bccc89c4c48e54a3279dd3347100f` en `Interfaz_grafica`. Se conserva la rama de revisión.

Se cierra exclusivamente V.3. La [matriz](../MATRIZ_TRAZABILIDAD_7D3C_V3.md) mantiene 51 incisos verificados en su dominio, 31 parciales y dos diferidos. Siguen pendientes las incidencias en jerarquías rotadas, las igualdades de umbral fuera de la bisección certificada, la pertenencia central simultánea a varios componentes oblicuos y la equivalencia completa con la validación de autoría de 7C.1. Se conservan AC03, CB02, O01–O06, L01–L05 y todos los pendientes vigentes. 7D.3c y A-146 siguen abiertas. No se autoriza iniciar V.4 ni etapas posteriores.

## Ejecución local de 7D.3c-V.4

Tras cerrar V.3, el autor autorizó la implementación, investigación complementaria y verificación local de V4-01 a V4-05 sobre `d4515ca6e2128226fed2a95d9cafc0397e3eaf44` en Interfaz_grafica. Se conservan los contratos y AC01–AC07. La [entrega](../INFORME_ETAPA7D3C_V4.md) incluye la recomendación solicitada. Quedan pendientes la autorización de publicación y la revisión independiente. No se autorizan commit, publicación, integración, cierre ni etapas posteriores.

## Primera cuadrícula táctica en el editor

El autor aceptó V.4 como base de desarrollo y autorizó integrarla localmente en Interfaz_grafica. Se adelanta la visualización de 7D.4 con generación, selección, inspección y regeneración manual en memoria. Se mantienen A-143 y las decisiones aprobadas. Quedan pendientes la persistencia definitiva y las restricciones de transitabilidad. Sin cierre formal, commit ni publicación de la nueva implementación.

Después de ocho comprobaciones manuales satisfactorias, el autor autorizó publicar exclusivamente la primera cuadrícula con V.4 (`5784177`). Autorizó continuar localmente con restricciones y conexiones dentro de los contratos vigentes. 7D-06.05 y 7D-12.20 limitan el resultado a evidencia espacial sin compatibilidad de personaje ni conexiones funcionales. El nuevo incremento requiere aceptación antes de su publicación.

Tras nueve comprobaciones, el autor aceptó y autorizó publicar las restricciones y la continuidad por superficie (`4c85b55`). Autorizó adelantar por separado la demostración local D1-A, D2-A, D3-A, D4-B y D5-A, incluida la reorientación de la pasarela. El perfil es provisional y configurable. Se conservan las identidades de superficie. Sin combate, animaciones, persistencia adicional, sistema completo de personajes, commit ni push de esta demostración.

Tras las doce comprobaciones manuales de figuras, el autor aceptó el movimiento táctico, rampas manuales y por borde, anclaje, conexiones, diagnóstico de pendientes y conexiones, rectángulos y cuadrados. Autorizó publicar únicamente este conjunto en Interfaz_grafica tras verificar Sketch.cpp y superar la regresión completa.

El autor aceptó exploración libre tras 13 comprobaciones y autorizó su publicación (`497f4c9`). Tras 14 comprobaciones de la demo integrada aceptó el primer hito funcional y autorizó publicar el cambio de modo en Interfaz_grafica condicionado a la regresión completa. Se conservan los pendientes técnicos. Esta autorización no incluye incrementos posteriores.

El autor acepta las cámaras iniciales y los ajustes de contraste tras 18 comprobaciones manuales. Autoriza su cierre y publicación en Interfaz_grafica previa regresión Release con y sin editor. La autorización de publicación excluye CAM-1 y la ampliación posterior.

El cierre de cámaras iniciales y contraste se publicó en `e5a2fe08146be3c6e61cf6aeeb574ab5412441e2` tras 34/34 pruebas Release con editor y 10/10 sin editor. El autor aprobó el alcance C01–C21, los ocho incrementos y la ejecución local de CAM-1. El autor entregó posteriormente el [original aprobado](../DECISIONES_SISTEMA_CAMARAS.md), incorporado íntegramente por referencia en A-147. C01 conserva la alternativa D y C02–C21 las 346 reglas numeradas. No se autoriza publicar CAM-1, iniciar CAM-2 ni avanzar hacia animaciones.

Tras 32/32 comprobaciones manuales el autor acepta CAM-1 y autoriza cerrar y publicar CAM-1 y A-147 en Interfaz_grafica previa regresión completa Release con y sin editor. Autoriza CAM-2 exclusivamente local. CAM-OBS-01 no bloquea el cierre y se reserva para CAM-3.

CAM-1 y A-147 quedan cerrados en su alcance de entrega tras la regresión Release final (35/35 con editor y 10/10 sin editor). La aceptación no cierra los incrementos restantes ni los pendientes técnicos.

### Cierre de CAM-2 · 28 de diciembre de 2026

El autor confirma 38/38 comprobaciones y descarta la incidencia al verificar Cámara y controles → Entradas → Recentrado. Sin correcciones adicionales. Acepta y autoriza publicar exclusivamente CAM-2 en Interfaz_grafica. Regresión Release inicial 36/36 con editor y 10/10 sin editor. Repetición final incluyendo recenter 37/37 y 10/10. CAM-3 queda autorizado únicamente en local, sin publicación ni inicio de CAM-4 o animaciones.

### Cierre de CAM-3 · 29 de diciembre de 2026

El autor acepta las 41 comprobaciones sin observaciones. CAM-2 4/4, seguimiento 8/8, zonas 7/7, grupo 6/6, recuperación 6/6, tercera persona 4/4 y persistencia e integración 6/6. Quedan resueltos CAM-OBS-01 y la comprobación de recentrado. Autoriza publicar exclusivamente CAM-3 tras regresión Release completa, superada con editor 38/38 y sin editor 10/10. CAM-4 queda autorizado solo en local.

A-147 se mantiene íntegra. TrackingTest y la validación manual cubren C11 por eje y tiempo, C12 regiones y guías, C13 encuadre por radios configurados y C20 simulación y sustitución por identidad. El ensayo temporal de 30/60/120 Hz es localizado. Siguen pendientes restricciones y colisiones C11.13, C12.13 y C13.12, eventos C11.15, C12.12 y C20.18, cámaras alternativas y prioridades C20.09–10, transiciones C20.14 y recuperación de partidas C20.19. La simulación de disponibilidad no implementa un ciclo de vida de entidades ni certifica visibilidad efectiva o Dreamcast.

### Cierre de CAM-4 · 29 de diciembre de 2026

El autor acepta CAM-4 sin observaciones con 38/38 comprobaciones. Activación 6/6, creación y edición de zonas 9/9, prioridades 8/8, transiciones 9/9 y persistencia 6/6. Autoriza publicar exclusivamente CAM-4 tras Release completa, superada con editor 39/39 y sin editor 10/10. CAM-5 solo en local.

DirectorTest y las pruebas de cámara y Playtest verifican el alcance Windows de A-147 C02, C09 y C10. La pertenencia a zonas se muestrea sin barrido continuo. Quedan pendientes eventos C02.07–08, C09.10/13 y C10.15, integración de restricciones C10.12–13, disolución cruzada y validación de destino C10.18. No se certifica Dreamcast.

### CAM-5 · aceptación y publicación

El autor acepta colisiones 10/10, visibilidad 10/10, límites 11/11, edición 6/6 e integración 7/7 y autoriza publicar exclusivamente CAM-5 en Interfaz_grafica. Release 40/40 con editor y 10/10 sin editor. Se conserva el antecedente de timeout inicial de guard. CAM-OBS-02 queda abierta por la dispersión de propiedades.

### CAM-5.1 · administrador de cámaras

El autor autoriza resolver CAM-OBS-02 localmente antes de CAM-6. Se mantienen A-147, los alcances de edición y la persistencia de CAM-1 a CAM-5. Publicación pendiente de validación y autorización expresa.

El autor acepta CAM-5.1 y autoriza su publicación en Interfaz_grafica. Organización 5/5, buscador 5/5, edición 5/5 y usabilidad 4/4. CAM-OBS-02 resuelta. El cierre inesperado al indexar pestañas anidadas se corrigió. Release inicial 40/41, con fallo intermitente de recenter al verificar la inmovilidad frente a la pared. Tres repeticiones aisladas y la regresión final 41/41 pasaron, sin determinar la causa ni dar por resuelta la incidencia. Sin editor 10/10. El índice excluye diálogos secundarios y simulación F5. Se conservan las limitaciones de CAM-5.

### CAM-6 · ejecución local

El autor habilita recorridos, presentaciones contextuales y efectos con simulación en F5. Sin autorización para publicar, iniciar CAM-7 o CAM-8 ni desarrollar animaciones, construcción, combate o sistemas completos de eventos. Se mantiene la prioridad de construcción visual posterior a CAM-8.

### CAM-6 · aceptación y publicación

El autor acepta 43/43 comprobaciones (recorridos 10, contextos 9, efectos 11, administrador y persistencia 8, integración 5) y autoriza publicar exclusivamente CAM-6. Release 42/42 y 10/10 sin editor. Se corrigió la conversión de precisión en el extremo de recorridos cerrados. En curvas la velocidad es nominal. La parametrización por longitud de arco es solo una alternativa futura sin aprobar ni implementar. Continúa abierto el antecedente intermitente de recenter sin causa confirmada. Contextos simulados, integración pendiente con sistemas generales del juego y Dreamcast sin verificar.

### CAM-7 · ejecución local

El autor autoriza plantillas y persistencia avanzada de cámara según A-147, C16 y C17, con simulación aislada bajo A-138. Quedan fuera el guardado general de partidas, VMU, CAM-8, construcción y animaciones. La construcción visual sigue priorizada después de CAM-8. La publicación de CAM-6 no incluye este incremento.

### CAM-7 · aceptación y publicación

El autor acepta 37/37 y autoriza publicar exclusivamente CAM-7. Release 43/43 con editor y 10/10 sin editor. La primera prueba de recuperación omitía cargar la cámara asignada. Se corrigió la preparación. El antecedente intermitente de recenter sigue sin causa confirmada. Se mantienen las limitaciones registradas en PROJECT_FORMAT.

### CAM-8 · ejecución local

El autor autoriza C19 y la consolidación de C18 en Windows, sin publicación ni cierre de A-147. Se conserva la prioridad de construcción visual posterior, sin iniciarla. Ver [estado de A-147](ESTADO_A147.md).

### CAM-8 · aceptación y publicación

El autor acepta perfiles 6/6, encuadre 8/8, márgenes 6/6, edición 6/6, Playtest 7/7 y estabilidad 4/4. Autoriza publicar exclusivamente CAM-8 validado. La investigación de recenter y cualquier corrección posterior quedan locales. A-147 sigue abierta.

### Cierre funcional de cámaras en Windows

El autor acepta la investigación y autoriza publicar únicamente la corrección de RecenterTest.cpp y la documentación del cierre. Se mantienen el fallo aislado de J y los pendientes de A-147. Sin cambios productivos ni nuevo portable. La próxima prioridad es recuperar los conceptos de construcción visual del prototipo antes de las animaciones, sin implementar ni adoptar decisiones definitivas.

## CON-1 · Construcción visual

El autor solicita ejecutar INSTRUCCION_CODEX_CON1.md con la [consolidación funcional](DECISIONES_SISTEMA_CONSTRUCCION.md) de A-148. Autoriza planificación, implementación local de CON-1 en Interfaz_grafica, pruebas y portable x64 para evaluar. Quedan fuera CON-2–CON-10, animaciones, aceptación, cierre, commit, push, integración y publicación.

### CON-1 Fix5 · Continuidad de superficies

El autor aprobó implementar en orden la prueba independiente de bordes, el cruce, el pivote y la protección de contactos. Autoriza pruebas Release y una entrega portable local con copias. Conservar el formato y la independencia de cada figura. Cualquier ampliación persistente para múltiples contactos exige una nueva decisión. Quedan excluidos los proyectos originales, commit, push, cierre y etapas posteriores.

### CON-1 Fix4 · Apoyos inclinados y edición

El autor aprobó implementar y comprobar en orden A (aislamiento seguro), B (certificación derivada de interiores y evaluación independiente de uniones) y C (inspector reversible). Autoriza copias, pruebas Release y portable local. Se excluyen migración general, representación definitiva, cambios a proyectos originales, publicación, aceptación, cierre, commit, push y etapas desde CON-1.1.

### CON-1 Fix3 · Extensión tridimensional

El autor autoriza extender Anclar a superficies inclinadas, evaluar el tránsito según las reglas vigentes y entregar una compilación local con escenarios editables. Solo se prueba una copia de su proyecto. Sin commit, push, cierre, CON-1.1, CON-2, CON-6, CON-7 ni animaciones.

### CON-1 Fix2 · Anclaje magnético

El autor confirma BUG-01 y autoriza mejorar Anclar, configurar su radio, verificar el contacto, resolver precisión cuando sea viable y entregar el portable local con capturas. No autoriza commit, push, cierre, CON-2, CON-7 ni animaciones.

### CON1-BUG-01 y BUG-02 · Fix1

La ampliación incluye superficies generadas sin paredes, transformaciones, anclaje y conectividad, con escenarios editables. No autoriza publicación ni CON-7.

El autor suspende el cierre y solicita reproducir, corregir y verificar la pérdida de posiciones al bloquear paredes, con portable local de validación. Se mantienen A-143 y A-148, sin commit, push, CON-2 ni animaciones.

### CON-1 Fix6

El autor aprueba A-149, alternativa A y bloques A, B y C con F6-01 a F6-08. Solo implementación, verificación y entrega local. Sin cierre, publicación ni etapas siguientes.

### CON-1 Fix6 · Persistencia

El autor autoriza corregir el guardado tras actualizar por copia y crear escenas nuevas en v4. Se mantiene A-149, sin cambios en geometría ni formato, sin publicación ni cierre.

## CON-1.1 · Configuración persistente y creación de proyectos

La instrucción vigente autoriza los bloques A a F y el portable de Windows x64. El autor da por validados Fix1 a Fix6 dentro de su alcance y confirma las últimas 12 comprobaciones de guardado, actualización, reapertura y conexiones. Esta autorización posterior habilita CON-1.1 y mantiene suspendido el cierre de CON-1. Se excluyen cambios geométricos, ampliación del formato de escena, anclaje a bordes de orientación arbitraria, etapas posteriores, animaciones y publicación.

### CON-1.1 Fix1 · Continuidad táctica

El autor valida las 29 comprobaciones funcionales de CON-1.1 y autoriza aislar y corregir la regresión táctica y entregar un portable local. Se preservan A-148 y A-149. Sin cambios de formato, geometría, tolerancias, cierre, publicación ni etapas siguientes.

## 30/12/2026 · Cierre y publicación de CON-1 y CON-1.1

El autor aprueba el [cierre formal](CIERRE_CON1.md), incluidos Fix1 a Fix6, la corrección de persistencia y CON-1.1 Fix1. Autoriza commit y push ordinario de este alcance en la rama pública Interfaz_grafica de AlmadaBraian/NuevoMotor3dDreamcast. Esta autorización sustituye las restricciones anteriores de publicación para este incremento. CON-2 y animaciones quedan fuera.

## 30–31/12/2026 · CON-2

El autor habilita CON-2A, CON-2B y CON-2C desde f4416e8e892117d9bcaf2f63d031696c524db6c4. Autoriza adicionalmente escena v5 con definición opcional por entidad, generador, perfil, parámetros, extrusión, topología editable, UV y acabados por región. Conservar A-149 y lectura v1–v4. Actualizar solo mediante copia explícita y mantener project.json en v1. El alcance autorizado no equivale a implementación completa. Sin commit, push, integración, cierre, nuevas dependencias definitivas, animaciones ni adelanto de CON-3 a CON-10.

## 31/12/2026 · CON-2.1

Aceptación de la [primera entrega](CON2.md) con 38/38 verificaciones manuales. El autor habilita el trabajo local integrado de dibujo sobre caras, edición volumétrica, anclaje y contactos interiores y múltiples. Autoriza figure.format 2 dentro de escena v5 tras conversión explícita, con coexistencia del formato 1, copia al guardar la primera conversión, topología y UV persistentes, validación, historial y conservación de identidad, posiciones y referencias compatibles. La geometría editada es autoritativa. Mantener A-143, A-146 y A-149. Sin cambio de versión general, commit, push, cierre, CON-3 ni animaciones.

## 01/01/2027 · CON-2.1 Fix1

El autor solicita corregir contactos interiores y múltiples, precisión de anclaje y continuidad, comprobar la seguridad de los derivados y entregar un portable local. Siguen vigentes A-143, A-146 y A-149 y los formatos actuales. Sin commit, push, cierre ni inicio de CON-3.

## 01/01/2027 · Cierre y publicación de CON-2

El autor confirma 19/19 comprobaciones de Fix1 sin observaciones y aprueba el [cierre de CON-2, CON-2.1 y Fix1](CIERRE_CON2.md) dentro del alcance implementado y validado. Autoriza commit y push ordinario de ese incremento a AlmadaBraian/NuevoMotor3dDreamcast, rama Interfaz_grafica, desde f4416e8e892117d9bcaf2f63d031696c524db6c4. Se preserva el portable validado sin recompilar ni cambiar funciones. Se excluyen binarios, configuraciones personales, proyectos particulares y experimentos ajenos. A-148 continúa parcial. No se autoriza iniciar CON-3 ni animaciones.

## 01/01/2027 · CON-3

El autor habilita los bloques A–D desde f1d94df5ac9601dd80a04eb04615276fb03a9750 y la incorporación del selector visual de Motor_rpg_3d al mismo incremento. Se aprueba el componente opcional versionado de apariencia en escena v5, con recursos locales UUID, referencias a catálogo, materiales compartidos, aplicaciones, proyección y UV por esquina. Se conserva la lectura anterior y se exige copia explícita al primer guardado ampliado sobre un proyecto existente. Los proyectos nuevos pueden iniciarse con el componente. Siguen intactos los esquemas de figure 1 y 2, project.json y catálogos. Sin commit, push, cierre, dependencias nuevas, exportador definitivo, animaciones ni adelantos de CON-4 o CON-8.

El autor integra también en CON-3 la categoría global Biblioteca de texturas en Configuración de CON-1.1. Admite varias rutas absolutas y relativas, recursividad, carga al iniciar, seguimiento de cambios, actualización manual, tamaño de miniaturas y restablecimiento. Los archivos físicos y referencias de proyecto quedan intactos al quitar ubicaciones.


### [CON-3.1](CON3_1.md) · Integración local

Se autoriza la entrega conjunta de integración del inspector, selección por caras, edición UV y modelos compatibles. La persistencia de ajustes por instancia glTF requiere una decisión adicional. Se mantiene escena v5 con el componente autorizado de construcción. Sin commit, push, cierre, CON-4 ni animaciones.

El autor confirma 34/34 comprobaciones manuales de CON-3.1 y solicita U01 y U02 para la próxima entrega conjunta con persistencia por instancia glTF. No se autoriza un paquete independiente. La extensión contractual glTF sigue pendiente de autorización. Sin publicación ni cierre.


### CON-3.2 · Autorización del autor

El autor autorizó appearance.format 2 dentro de escena v5 por instancia glTF o GLB conforme a la propuesta aprobada. Se exige compatibilidad independiente por propiedad, regiones conjuntas sin UV ambiguas, conservación de datos incompatibles y copia explícita para proyectos anteriores. U01 y U02 se integran en la misma entrega. Sin nuevas identidades de subrecurso, cambio de otros formatos, modificación de fuentes, commit, push, cierre, CON-4 ni animaciones.


### [CON-3.3](CON3_3.md) · Bibliotecas y edición

El autor acepta CON-3.2 con 31/31 comprobaciones manuales. Autoriza U03, U04, U05 y U06 en una única entrega local, sin cambios de formato, publicación, cierre, CON-4, CON-7 ni animaciones. La ampliación de U06 incluye acceso visual a suelos, paredes y rampas mediante las acciones actuales.

### [Cierre de CON-3](CIERRE_CON3.md)

El 02/01/2027 el autor confirma 39/39 en CON-3.3 y autoriza cierre, commit y push de CON-3 en Interfaz_grafica. La instrucción final conserva el código y portable validados. U07 queda pendiente. Sin autorización para iniciar CON-4 ni animaciones.

## UI-01 y UI-01.1 · Cierre conjunto del espacio multivista

[Acta de cierre](CIERRE_UI01.md). Validación inicial 41/46 y final 34/34, con C01–C05 corregidos. Release 59/59 con editor y 14/14 sin editor. U07 y la reorganización de herramientas de superficies quedan completadas.

El autor autoriza expresamente el cierre conjunto, commit y push a Interfaz_grafica sobre d8fee39d7ee82e368857d88ecc656f4961d7c363. Se conserva el ZIP aprobado sin recompilación. CON-4 y animaciones quedan fuera de esta autorización.
