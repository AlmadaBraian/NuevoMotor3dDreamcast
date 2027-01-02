# Enlace Nocturno · Estado del proyecto

Actualizado el 02/01/2027. Rama de desarrollo `Interfaz_grafica` en [AlmadaBraian/NuevoMotor3dDreamcast](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast).

**Antecedente técnico** — 7D.3c-II (C01–C02 de A-146), integrada y formalmente cerrada por el autor. El [dictamen independiente](DICTAMEN_AUDITORIA_7D3C_II.md) fue favorable con las limitaciones L01–L05 aceptadas. La rama `revision/7D3c-II` conserva el [commit auditado](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/0bb60de260817185a949c7eb6bec7ff70e3e2f9b). Véanse [informe](INFORME_ETAPA7D3C_II.md), [matriz](MATRIZ_TRAZABILIDAD_7D3C_II.md) y [pruebas de Codex](PRUEBAS_7D3C_II.md).

**Formalización metodológica MT-01–MT-13** — Aceptada definitivamente junto con su regularización. Cierre administrativo autorizado y registrado. Publicada directamente en `Interfaz_grafica` mediante el commit [03729c185784d9c36af5d6941a929bc2dc7c5131](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/03729c185784d9c36af5d6941a929bc2dc7c5131). Regularización en [4d21e56](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/4d21e561a0afe1ed9e93b3cd624a78a44a0e7632).

**Antecedente de generación** — [7D.3c-IV](INFORME_ETAPA7D3C_IV.md), incluida la corrección final. El autor aprobó el [dictamen favorable con limitaciones y el cierre formal](docs/AUTHORISATIONS.md#cierre-de-7d3c-iv). La [verificación de V](INFORME_ETAPA7D3C.md) se cerró con limitaciones.

**Última entrega aceptada** — [V.3](INFORME_ETAPA7D3C_V3.md), integrada y cerrada en el alcance auditado. Se resolvieron `edge_1` y `edge_2`. La [matriz de A-146](MATRIZ_TRAZABILIDAD_7D3C_V3.md) conserva 51 incisos verificados en su dominio, 31 parciales y dos diferidos. Se mantienen AC03 y los antecedentes intermitentes de `sketch` e `import_model`. 7D.3c y A-146 siguen abiertas.

**Investigación complementaria** — [7D.3c-III.1](INFORME_ETAPA7D3C_III_1.md), integrada y cerrada como investigación complementaria con [dictamen favorable con limitaciones](docs/AUTHORISATIONS.md#cierre-de-7d3c-iii1).

**Antecedente experimental** — [7D.3c-III](INFORME_ETAPA7D3C_III.md), publicada en `revision/7D3c-III` y [auditada](DICTAMEN_AUDITORIA_7D3C_III.md), se integró y cerró exclusivamente como investigación experimental. El autor aceptó O01–O06 y la continuidad de L01–L05. El [registro de cierre](docs/AUTHORISATIONS.md) actualiza el estado de revisión que figura en los documentos de la entrega técnica. Se conserva la [referencia aceptada de I](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/065134dd1a2dedfedc67105be324eb715d739c32), con su [informe](INFORME_ETAPA7D3C_I.md), [matriz](MATRIZ_TRAZABILIDAD_7D3C_I.md) y [pruebas](PRUEBAS_7D3C_I.md).

| Etapa | Estado |
|---|---|
| 7C y 7C.1 | Aceptadas funcionalmente |
| 7D.2, 7D.3a y 7D.3b | Cerradas. A-143, A-144 y A-145 siguen vigentes |
| 7D.3c | Abierta. A-146 es diseño aprobado. I aceptada |
| 7D.3c-II | Cerrada. Preparación de entrada para IV |
| 7D.3c-III | Investigación experimental cerrada. Sin selección definitiva |
| [7D.3c-III.1](INFORME_ETAPA7D3C_III_1.md) | Cerrada. Sin autorización de nuevas investigaciones |
| [7D.3c-IV](INFORME_ETAPA7D3C_IV.md) | Generación en memoria aceptada e integrada. IV cerrada con limitaciones |
| 7D.3c-V | Verificación aceptada y cerrada. 7D.3c sigue abierta |
| 7D.3c-V.1 | [Cerrada con limitaciones](docs/AUTHORISATIONS.md#cierre-de-7d3c-v1) |
| [7D.3c-V.2](INFORME_ETAPA7D3C_V2.md) | [Aceptada, integrada y cerrada](docs/AUTHORISATIONS.md#cierre-de-7d3c-v2) en el alcance de CG01–CG05 |
| [7D.3c-V.3](INFORME_ETAPA7D3C_V3.md) | [Aceptada, integrada y cerrada](docs/AUTHORISATIONS.md#cierre-de-7d3c-v3) en el alcance de CV3-01 a CV3-05. Persisten límites geométricos y de autoría |
| [7D.3c-V.4](INFORME_ETAPA7D3C_V4.md) | Aceptada como base e integrada localmente por avance rápido a `ff0df327`. 7D.3c y A-146 abiertas |
| Visualización adelantada de 7D.4 | Primera cuadrícula temporal aceptada tras ocho comprobaciones manuales y publicada en `5784177`. Ejemplo con `--demo-tactica` |
| Restricciones y consultas en memoria | Aceptadas tras nueve comprobaciones y publicadas en `4c85b55`. Pendientes persistencia y autoría segura de exclusiones superpuestas |
| Movimiento táctico de prueba | Demostración local con `--demo-tactica`. Patio, rampa y pasarela independientes. Perfil temporal, conexiones dirigidas, destinos, ruta A* y recorrido confirmado. Aceptados el movimiento, el anclaje, las rampas manuales y por borde, los diagnósticos y las figuras rectangulares |
| Primer hito funcional | Finalizado y aceptado tras 14 comprobaciones manuales de la demo integrada (`--demo-integrada`). Exploración libre y movimiento táctico comparten ficha, perfil y escenario. La entrada requiere un trayecto directo certificado al centro de una casilla del mismo apoyo. Sin centro accesible se conserva la exploración. |
| Playtest · segundo hito funcional | Aceptado por el autor tras 16 comprobaciones manuales. F5 ejecuta una copia temporal de la escena actual con personaje 3D y ambos modos de movimiento. |
| Cámaras iniciales y contraste | Aceptadas tras 18 comprobaciones manuales | F5 con cámara fija, seguimiento u órbita por modo, referencias de movimiento configurables, paleta oscura y traducción. Configuración temporal. P-103 y P-137 continúan abiertos. |
| CAM-1 | Aceptado · 32/32 manuales (8 demo, 12 edición, 6 encuadres, 6 persistencia) | Entidades, proyecciones, previsualización, asignación por modo y guardado básico. Diseño consolidado en [A-147](docs/TECHNICAL_DECISIONS.md#a-147--ampliación-del-sistema-de-cámaras). |
| Cámaras Windows | Implementación funcional cerrada por el autor | CAM-1 a CAM-8 y CAM-5.1 aceptados. A-147 sigue abierta. Construcción visual antes de animaciones. |
| CON1-BUG-01 y BUG-02 | Fix1 a Fix6 validados en sus alcances | Corrección de persistencia validada, 12/12. |
| CON-1.1 | Cerrada | 29/29 manuales y 13/13 de Fix1. Release 49/49 con editor y 11/11 sin editor. |
| CON-1 · A-148 | Cerrada la etapa | A-148 parcial y A-149 implementada en escena v4. [Cierre y límites](docs/CIERRE_CON1.md). |
| CON-2 | Cerrada | [Figuras, extrusión y construcción](docs/CON2.md). 38/38 manuales. A-148 parcial. |
| CON-2.1 | Cerrada con Fix1 | [Edición directa y contactos](docs/CON2_1.md). 25/34 iniciales. Nueve observaciones corregidas. |
| CON-2.1 Fix1 | Cerrada | [Acta y pendientes](docs/CIERRE_CON2.md). 19/19 manuales. Release 54/54 y 13/13. |
| CON-3 · cierre | Aceptada hasta CON-3.3 | [Acta, evidencia y pendientes](docs/CIERRE_CON3.md) |
| CON-3.3 | Cerrada · 39/39 manuales | [Bibliotecas, sesión de edición y figuras nativas](docs/CON3_3.md) |
| CON-3.2 | 31/31 manuales del autor. Persistencia glTF, U01 y U02 aceptadas | [Materiales y UV por instancia glTF, U01 y U02](docs/CON3_2.md) |
| CON-3.1 | 34/34 manuales del autor. U01 y U02 pasan a CON-3.2 | [Integración de materiales y ampliación UV](docs/CON3_1.md). Ensayo glTF temporal. |
| CON-3 | Cerrada · 43/45 iniciales, observaciones atendidas en CON-3.1 | [Materiales, selector visual, proyecciones y UV](docs/CON3.md). B01–B07, B11 y diagnóstico preliminar de B12. |
| CAM-8 | Aceptado · 37/37 manuales · Release 44/44 ON y 10/10 OFF | A-147 C18 y C19 · perfiles, comparación y áreas seguras. A-147 sigue abierta. |
| CAM-7 | Aceptado · 37/37 manuales · Release 43/43 ON y 10/10 OFF | A-147 C16 y C17 · plantillas y recuperación. Colecciones en bloque, capturas y preferencias temporales, regreso simulado. Pendientes partidas, eventos y verificación Dreamcast. |
| CAM-6 | Aceptado · 43/43 manuales · Release 42/42 ON y 10/10 OFF | A-147 C07, C08 y C14 · recorridos, secuencias contextuales y efectos en el administrador y F5. |
| CAM-5.1 | Aceptado · 19/19 manuales · Release 41/41 ON y 10/10 OFF | CAM-OBS-02 resuelta · administrador de cámaras, categorías, búsqueda y ayuda contextual. |
| CAM-5 | Aceptado · 44/44 manuales · Release 40/40 ON y 10/10 OFF | A-147 C04–C06. Protección de cámara, límites y visibilidad en Windows. Cajas conservadoras, una abertura de recorte y posibles artefactos de ordenación de transparencias. Eventos pendientes y Dreamcast sin verificar. |
| CAM-4 | Aceptado · 38/38 manuales · Release 39/39 ON y 10/10 OFF | A-147 C02, C09 y C10. Zonas por apoyo, solicitudes simultáneas, transición por proyecto, entrada y par dirigido. |
| CAM-3 | Aceptado · 41/41 manuales · Release 38/38 ON y 10/10 OFF | A-147 C11, C12, C13 y C20. Seguimiento por eje, zonas, grupo, diagnóstico y simulación en F5. Integraciones posteriores pendientes. |
| CAM-2 | Aceptado · 38/38 manuales · Release 37/37 ON y 10/10 OFF | C15 y C21. Teclado y ratón Windows, navegación, permisos por cámara y modo, ajustes del diseñador y consulta en F5. Recentrado verificado manualmente y resuelto. |

**Pendientes técnicos.** Boost.Geometry 1.93.0 con `cpp_rational` es el backend inicial condicionado aprobado para Windows en IV. Solo se habilitan operaciones verificadas. CB02 cuenta con evidencia complementaria en II. P-162 y P-164 siguen abiertos. También siguen abiertos P-45, P-163, P-171, P-173, P-174 y H13. El timeout de `import_model` permanece en 45 s.

[Decisiones y pendientes](docs/TECHNICAL_DECISIONS.md) · [Hoja de ruta](docs/ROADMAP.md) · [Autorizaciones](docs/AUTHORISATIONS.md) · [Tareas](docs/TASKS.md) · [Metodología](docs/WORKFLOW.md)

**Límites de CAM-1.** Vista previa estática, alineación de cámaras raíz, v3 con herencia táctica y respaldo al actualizar. La posición corresponde al pivote. El modelo del personaje es temporal. CAM-OBS-01 resuelta en CAM-3.

## UI-01 y UI-01.1 · Cierre conjunto del espacio multivista

[Acta de cierre](docs/CIERRE_UI01.md). Validación inicial 41/46 y final 34/34, con C01–C05 corregidos. Release 59/59 con editor y 14/14 sin editor. U07 y la reorganización de herramientas de superficies quedan completadas.

Se completaron las vistas sincronizadas, los cinco paneles configurables y el dibujo de perfiles para apoyos, huecos y exclusiones. CON-4 y animaciones quedan fuera de esta autorización.
