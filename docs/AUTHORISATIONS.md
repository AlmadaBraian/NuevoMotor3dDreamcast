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

## Mantenimiento

Añadir cada decisión posterior sin borrar la anterior. Registrar tipo de acto, alcance, exclusiones, fuente verificable y, cuando se conozcan, fecha comunicada, rama, SHA y destino. En una rectificación indicar qué decisión reemplaza. Si falta una referencia, dejar constancia y completarla cuando exista. Actualizar [tareas](TASKS.md) y [estado](../PROJECT_STATUS.md) de forma coherente.
