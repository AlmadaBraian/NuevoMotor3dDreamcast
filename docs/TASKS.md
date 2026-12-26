# Tareas de Enlace Nocturno

Consultar [autorizaciones](AUTHORISATIONS.md) antes de actuar. El estado describe el avance. Solo una autorización expresa habilita cada operación.

| Trabajo | Estado | Decisión o siguiente paso |
|---|---|---|
| [7D.3c-I](../INFORME_ETAPA7D3C_I.md) | Aceptada | Entrega y auditoría independiente aprobadas. 7D.3c abierta |
| [Formalizar MT-01–MT-13](WORKFLOW.md) | Cerrada | Publicada en [03729c185784d9c36af5d6941a929bc2dc7c5131](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/03729c185784d9c36af5d6941a929bc2dc7c5131). Entrega y regularización aceptadas. Cierre administrativo registrado |
| 7D.3c-II, precisión y preparación | Presentada para revisión | [Entrega de II](../INFORME_ETAPA7D3C_II.md) limitada a C01–C02. Publicación autorizada en `revision/7D3c-II` para auditoría independiente. Pendiente de decisión del autor. Incluye CB02 según las [condiciones de avance](TECHNICAL_DECISIONS.md#puertas-aprobadas-y-condiciones-de-avance) |
| 7D.3c-III, IV y V | Propuestas | Sin autorización. Revisar cada incremento y decidir expresamente sobre el backend antes de IV |

## Significado de los estados

- **Propuesta** — alcance identificado, sin permiso de ejecución.
- **Autorizada** — el autor habilitó el alcance indicado y aún no comenzó.
- **En ejecución** — trabajo autorizado en curso.
- **Presentada para revisión** — evidencia disponible para el autor. Indicar si permanece local o qué SHA se publicó.
- **Aceptada** — conformidad expresa con la entrega identificada.
- **Bloqueada** — falta una decisión o condición necesaria. Registrar el impedimento y quién debe resolverlo.
- **Cerrada** — cierre formal expreso del alcance identificado.

Las correcciones vuelven a ejecución solo dentro del permiso vigente. Los pendientes técnicos se mantienen en [su registro oficial](TECHNICAL_DECISIONS.md#aspectos-pendientes).
