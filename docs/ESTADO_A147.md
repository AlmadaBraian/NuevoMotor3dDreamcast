# A-147 · Estado local tras CAM-8

CAM-8 aceptado con 37/37 comprobaciones manuales. A-147 sigue abierta. Referencia normativa en [Decisiones del sistema de cámaras](../DECISIONES_SISTEMA_CAMARAS.md). La aceptación funcional hasta CAM-8 corresponde a Windows.

## Implementación y evidencia

| Reglas | Funcionalidad disponible | Verificación y alcance |
|---|---|---|
| C01, C03 | Entidades, asignaciones por modo, proyecciones y encuadres | CAM-1 aceptado. Edición, historial y escenas v3. |
| C15, C21 | Acciones, permisos, navegación y recentrado | CAM-2 aceptado. Teclado y ratón. Se reprodujo el fallo de preparación de recenter. Ver investigación local. |
| C11–C13, C20 | Seguimiento, regiones de pantalla o mundo, grupos, recuperación | CAM-3 aceptado. CAM-8 adapta la escala y el área útil al perfil. |
| C02, C09, C10 | Zonas, solicitudes y transiciones | CAM-4 aceptado. Muestreo de posición sin barrido continuo de zonas. Disolución cruzada pendiente. |
| C04–C06 | Colisiones, límites y visibilidad | CAM-5 aceptado. Cajas conservadoras, una abertura y posibles artefactos de ordenación de transparencia. |
| C07, C08, C14 | Recorridos, contextos y efectos | CAM-6 aceptado. Velocidad nominal en curvas, contextos simulados. Longitud de arco solo como alternativa futura. |
| C16, C17 | Plantillas de catálogo, historial y recuperación | CAM-7 aceptado. Personalización de colecciones en bloque. Capturas y preferencias de sesión, regreso entre escenas simulado. |
| C18, C19 | Administrador de CAM-5.1, edición, perfiles, márgenes, comparación A/B y F5 | CAM-8 aceptado. Prueba camera_display y regresiones de las herramientas existentes. Validación manual 37/37. |

## Alcance parcial y dependencias

La comparación muestra dos vistas de la escena con encuadres independientes. B recalcula una vista de referencia y no reproduce toda la historia temporal de A. Las simulaciones de prioridades, transiciones y efectos se comprueban en la vista principal o en F5. La indexación de diálogos secundarios sigue limitada. Las operaciones de escena conservan su historial. Los perfiles se aceptan o cancelan en el administrador y se guardan como configuración de proyecto, fuera de ese historial.

La región de referencia está centrada. La presentación corrige la proporción de píxel y se adapta al espacio disponible, con límite de tamaño opcional en F5. No simula la rasterización interna de otra plataforma. Los márgenes guían la composición y adaptan el distintivo superpuesto. Los controles de Playtest se sitúan fuera de la imagen. No hay una interfaz completa de juego ni diálogos reales para verificar su adaptación.

Siguen pendientes los sistemas generales de eventos, diálogos, habilidades, partidas y preferencias persistentes, y la verificación de rendimiento, dispositivos y salida de vídeo en emulador y hardware Dreamcast. C19.24 queda parcial. El perfil CRT es una referencia, sin certificación de overscan real. La construcción visual conserva la prioridad posterior a CAM-8.

## Verificación local de CAM-8

Release sin editor 10/10. Primera regresión con editor 43/44 por recenter, línea 85. Tres repeticiones aisladas satisfactorias y regresión final 44/44. Aquellos registros no incluían trazas por paso. La prueba camera_display detectó al principio el panel de comparación oculto en categorías de proyecto. Corregido y verificado con contenido de ambas vistas OpenGL.

## Investigación aceptada posterior a CAM-8

**Resultado.** Se confirmó un defecto de preparación de la prueba dependiente de la temporización. La línea 85 original exigía `wall==pos()&&!centered()` después de mantener A durante 1800 ms, desplazar la cámara con J y volver a pulsar A. El apoyo era el patio de la demostración, junto a una exclusión. El tiempo de pulsación no garantiza que se haya agotado la distancia disponible. Las ejecuciones históricas sin traza identifican la misma aserción, pero no permiten saber qué sucedió en cada fotograma.

**Cadena observada.** En Tactical.cpp, la pulsación registra la dirección y la liberación la retira. El avance usa milisegundos enteros, con un máximo de 50 ms por actualización. A 2 m/s, el tramo varía con los eventos procesados. Exploration::move valida el tramo completo. Un rechazo conserva la posición y puede quedar espacio para un tramo menor. trackCamera publica la posición. Controls.cpp compara con la posición anterior antes de solicitar el recentrado. La política al mover exige desplazamiento real y permiso. Si el desplazamiento manual sigue activo, la recuperación espera a que termine. No se modificó este comportamiento.

**Evidencia.** CAM-2 (rcRegression y rcSignal), CAM-3 (cam3lasttests), CAM-4 (cam4verified), CAM-5 (cam5tests), CAM-6 (cam6tests) y CAM-7 (cam7on) registran pases. CAM-5.1 y CAM-8 registran el mismo fallo de línea 85, tres pases aislados y regresiones finales satisfactorias. En CAM-8 fueron 43/44 y 44/44 con editor y 10/10 sin editor. No se cuentan las copias de los mismos registros como ejecuciones adicionales.

**Reproducción Release Windows.** En 14 ejecuciones aisladas de la prueba original instrumentada, 7 sin demora inducida y 7 con una pausa de 50 ms en un temporizador de 16 ms durante la primera pulsación de A, la aserción de bloqueo falló 1/7 y 2/7 respectivamente. Otro fallo bajo demora, ejecución 6, ocurrió en la comprobación conjunta de posición y desplazamiento con J. Sin traza por paso en las primeras ocho ejecuciones, su causa queda indeterminada. La muestra es pequeña y la instrumentación altera los tiempos. No estima una frecuencia general ni demuestra que la carga sea necesaria.

- Ejecución 10, sin demora. Tras J, desde X = −1,994 m se rechazaron 36 mm. Un paso de 1 ms avanzó 2 mm y se produjo el recentrado.
- Ejecución 12, con demora. Desde X = −1,962 m se rechazaron 38 mm y se aceptaron 22 mm. La posición final fue −1,984 m y hubo recentrado.
- Ejecuciones 9, 11, 13 y 14 con traza completa. La posición no cambió tras J y la cámara mantuvo su desplazamiento.

**Corrección aceptada.** RecenterTest.cpp reproduce los tramos de 36 y 2 mm en la geometría original. Otro caso aislado de Playtest deja 1 mm entre la huella y la exclusión, menos que el paso positivo mínimo de 2 mm. Verifica el bloqueo con el validador y exige un rechazo nuevo en el indicador de movimiento tras J. Mantiene la comprobación estricta de posición y cámara, la pulsación de 1800 ms y el avance posterior con D. No se ampliaron esperas ni se cambió código productivo. El ejecutable reenlazado difiere del validado solo en la marca de tiempo y suma de comprobación PE. No procede reemplazar el portable.

**Verificación posterior.** Release 5/5 aisladas, 44/44 con editor y 10/10 sin editor. Dos series adicionales con tracking, recenter, controls y playtest pasaron 4/4 cada una. Para reproducir usar `ctest --test-dir build/Tactica -C Release -R "^recenter$" --repeat until-fail:5 --output-on-failure` y después la suite sin filtros en Tactica y AcceptedOff.

## Cierre funcional aprobado

El autor cierra la etapa de implementación funcional de cámaras en Windows. Los desplazamientos efectivos de 2 mm y 22 mm justificaban el recentrado. No se identificó un defecto productivo en esos casos ni se modificó código productivo. El fallo aislado de J bajo demora inducida permanece abierto y con causa indeterminada. CAM-1 a CAM-8 y el administrador CAM-5.1 cuentan con aceptación manual. A-147 permanece abierta y conserva los pendientes indicados, incluida la detección de zonas estrechas que pueden omitirse entre muestras, el soporte de dispositivos adicionales, la oclusión y los recortes locales, y la comprobación de rendimiento en Dreamcast. La construcción visual sigue siendo la próxima prioridad, sin iniciarse.
