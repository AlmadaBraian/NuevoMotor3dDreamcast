# Tareas de Enlace Nocturno

Consultar [autorizaciones](AUTHORISATIONS.md) antes de actuar. El estado describe el avance. Solo una autorización expresa habilita cada operación.

| Trabajo | Estado | Decisión o siguiente paso |
|---|---|---|
| [7D.3c-I](../INFORME_ETAPA7D3C_I.md) | Aceptada | Entrega y auditoría independiente aprobadas. 7D.3c abierta |
| [Formalizar MT-01–MT-13](WORKFLOW.md) | Cerrada | Publicada en [03729c185784d9c36af5d6941a929bc2dc7c5131](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/03729c185784d9c36af5d6941a929bc2dc7c5131). Entrega y regularización aceptadas. Cierre administrativo registrado |
| 7D.3c-II, precisión y preparación | Cerrada | El autor aceptó la [entrega de II](../INFORME_ETAPA7D3C_II.md) y el [dictamen con L01–L05](../DICTAMEN_AUDITORIA_7D3C_II.md). Integración por fast-forward. Se mantienen las [condiciones de avance](TECHNICAL_DECISIONS.md#puertas-aprobadas-y-condiciones-de-avance) |
| 7D.3c-III, calificación experimental | Cerrada | [Informe](../INFORME_ETAPA7D3C_III.md) y [matriz por operación](../MATRIZ_CALIFICACION_BACKENDS_7D3C_III.md). Publicada en `revision/7D3c-III`, aceptada e integrada por avance rápido. Cierre exclusivamente experimental con [O01–O06 y L01–L05 vigentes](../DICTAMEN_AUDITORIA_7D3C_III.md) |
| 7D.3c-III.1 | Cerrada | [Comparación experimental de construcciones exactas](../INFORME_ETAPA7D3C_III_1.md). Publicada en `revision/7D3c-III.1`, aceptada e integrada. [Dictamen y límites](AUTHORISATIONS.md#cierre-de-7d3c-iii1). Sin selección definitiva |
| [7D.3c-IV](../INFORME_ETAPA7D3C_IV.md) | Cerrada | El autor aceptó la entrega y la corrección final con [dictamen favorable y limitaciones](AUTHORISATIONS.md#cierre-de-7d3c-iv). Se mantienen los bloqueos de AC03 |
| [7D.3c-V](../INFORME_ETAPA7D3C.md) | Cerrada | [Aceptación con limitaciones](AUTHORISATIONS.md#cierre-de-7d3c-v). A-146 abierta |
| [7D.3c-V.1](../INFORME_ETAPA7D3C_V1.md) | Cerrada | CV01–CV04 aceptadas dentro del [alcance auditado](AUTHORISATIONS.md#cierre-de-7d3c-v1). Sin autorización adicional en ese cierre |
| [7D.3c-V.2](../INFORME_ETAPA7D3C_V2.md) | Cerrada | [CG01–CG05 aceptadas e integradas](AUTHORISATIONS.md#cierre-de-7d3c-v2). Pendientes los contactos oblicuos exactos, la certificación de cobertura y componentes y la equivalencia con la validación de autoría de 7C.1. 7D.3c y A-146 siguen abiertas |
| [7D.3c-V.3](../INFORME_ETAPA7D3C_V3.md) | Cerrada | [Aceptación e integración de CV3-01 a CV3-05](AUTHORISATIONS.md#cierre-de-7d3c-v3). Se mantienen AC03, 31 incisos parciales y dos diferidos. 7D.3c y A-146 siguen abiertas |
| [7D.3c-V.4](../INFORME_ETAPA7D3C_V4.md) | Integrada localmente | Base aceptada. Se conservan los pendientes de la [matriz](../MATRIZ_TRAZABILIDAD_7D3C_V4.md) |
| Cuadrícula táctica en el editor | Cuadrícula y restricciones aceptadas y publicadas | Movimiento D1–D5, rampas, anclaje, diagnósticos, rectángulos y cuadrados aceptados. Sin persistencia adicional |
| Primer hito funcional de movimiento | Finalizado y aceptado | Exploración libre, movimiento táctico y cambio de modo. Se mantienen la configuración temporal, el límite de 12.000 candidatos, la validación conservadora de altura libre y los pendientes de 7D.3c y A-146. |
| Playtest · segundo hito funcional | Aceptado · 16 comprobaciones manuales | Verificados ambos modos, pausa, reinicio y preservación de cambios sin guardar, archivos e historial. |
| Cámaras iniciales y contraste | Aceptadas tras 18 comprobaciones manuales | F5 con cámara fija, seguimiento u órbita por modo, referencias de movimiento configurables, paleta oscura y traducción. Configuración temporal. P-103 y P-137 continúan abiertos. |
| CAM-1 | Aceptado · 32/32 manuales (8 demo, 12 edición, 6 encuadres, 6 persistencia) | Entidades, proyecciones, previsualización, asignación por modo y guardado básico. Diseño consolidado en [A-147](TECHNICAL_DECISIONS.md#a-147--ampliación-del-sistema-de-cámaras). |
| Cámaras Windows | Implementación funcional cerrada por el autor | CAM-1 a CAM-8 y CAM-5.1 aceptados. A-147 sigue abierta. Construcción visual antes de animaciones. |
| CON1-BUG-01 y BUG-02 | Fix1 a Fix6 validados en sus alcances | Corrección de persistencia validada, 12/12. |
| CON-1.1 | Cerrada | 29/29 manuales y 13/13 de Fix1. Release 49/49 con editor y 11/11 sin editor. |
| CON-1 · A-148 | Cerrada la etapa | A-148 parcial y A-149 implementada en escena v4. [Cierre y límites](CIERRE_CON1.md). |
| CON-2 | Cerrada | [Figuras, extrusión y construcción](CON2.md). 38/38 manuales. A-148 parcial. |
| CON-2.1 | Cerrada con Fix1 | [Edición directa y contactos](CON2_1.md). 25/34 iniciales. Nueve observaciones corregidas. |
| CON-2.1 Fix1 | Cerrada | [Acta y pendientes](CIERRE_CON2.md). 19/19 manuales. Release 54/54 y 13/13. |
| CON-3 · cierre | Aceptada hasta CON-3.3 | [Acta, evidencia y pendientes](CIERRE_CON3.md) |
| CON-3.3 | Cerrada · 39/39 manuales | [Bibliotecas, sesión de edición y figuras nativas](CON3_3.md) |
| CON-3.2 | 31/31 manuales del autor. Persistencia glTF, U01 y U02 aceptadas | [Materiales y UV por instancia glTF, U01 y U02](CON3_2.md) |
| CON-3.1 | 34/34 manuales del autor. U01 y U02 pasan a CON-3.2 | [Integración de materiales y ampliación UV](CON3_1.md). Ensayo glTF temporal. |
| CON-3 | Cerrada · 43/45 iniciales, observaciones atendidas en CON-3.1 | [Materiales, selector visual, proyecciones y UV](CON3.md). B01–B07, B11 y diagnóstico preliminar de B12. |
| CAM-8 | Aceptado · 37/37 manuales · Release 44/44 ON y 10/10 OFF | A-147 C18 y C19 · perfiles, comparación y áreas seguras. A-147 sigue abierta. |
| CAM-7 | Aceptado · 37/37 manuales · Release 43/43 ON y 10/10 OFF | A-147 C16 y C17 · plantillas y recuperación. Colecciones en bloque, capturas y preferencias temporales, regreso simulado. Pendientes partidas, eventos y verificación Dreamcast. |
| CAM-6 | Aceptado · 43/43 manuales · Release 42/42 ON y 10/10 OFF | A-147 C07, C08 y C14 · recorridos, secuencias contextuales y efectos en el administrador y F5. |
| CAM-5.1 | Aceptado · 19/19 manuales · Release 41/41 ON y 10/10 OFF | CAM-OBS-02 resuelta · administrador de cámaras, categorías, búsqueda y ayuda contextual. |
| CAM-5 | Aceptado · 44/44 manuales · Release 40/40 ON y 10/10 OFF | A-147 C04–C06. Protección de cámara, límites y visibilidad en Windows. |
| CAM-4 | Aceptado · 38/38 manuales · Release 39/39 ON y 10/10 OFF | A-147 C02, C09 y C10. Zonas por apoyo, solicitudes simultáneas, transición por proyecto, entrada y par dirigido. |
| CAM-3 | Aceptado · 41/41 manuales · Release 38/38 ON y 10/10 OFF | A-147 C11, C12, C13 y C20. Seguimiento por eje, zonas, grupo, diagnóstico y simulación en F5. Integraciones posteriores pendientes. |
| CAM-2 | Aceptado · 38/38 manuales · Release 37/37 ON y 10/10 OFF | C15 y C21. Teclado y ratón Windows, navegación, permisos por cámara y modo, ajustes del diseñador y consulta en F5. Recentrado verificado manualmente y resuelto. |
| CAM-OBS-01 | Resuelta · CAM-3 · 4/4 en tercera persona | El encuadre de tercera persona queda lejos del personaje y resulta poco intuitivo situarlo cerca y detrás. El preset cercano permite seguir el rumbo y ajustar altura, ángulos y desplazamientos. |

## Significado de los estados

- **Propuesta** — alcance identificado, sin permiso de ejecución.
- **Autorizada** — el autor habilitó el alcance indicado y aún no comenzó.
- **En ejecución** — trabajo autorizado en curso.
- **Presentada para revisión** — evidencia disponible para el autor. Indicar si permanece local o qué SHA se publicó.
- **Aceptada** — conformidad expresa con la entrega identificada.
- **Bloqueada** — falta una decisión o condición necesaria. Registrar el impedimento y quién debe resolverlo.
- **Cerrada** — cierre formal expreso del alcance identificado.

Las correcciones vuelven a ejecución solo dentro del permiso vigente. Los pendientes técnicos se mantienen en [su registro oficial](TECHNICAL_DECISIONS.md#aspectos-pendientes).

## UI-01 y UI-01.1 · Cierre conjunto del espacio multivista

[Acta de cierre](CIERRE_UI01.md). Validación inicial 41/46 y final 34/34, con C01–C05 corregidos. Release 59/59 con editor y 14/14 sin editor. U07 y la reorganización de herramientas de superficies quedan completadas.

Se completaron las vistas sincronizadas, los cinco paneles configurables y el dibujo de perfiles para apoyos, huecos y exclusiones. CON-4 y animaciones quedan fuera de esta autorización.
