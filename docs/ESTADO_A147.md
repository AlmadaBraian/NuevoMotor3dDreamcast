# A-147 · Estado local tras CAM-8

CAM-8 aceptado con 37/37 comprobaciones manuales. A-147 sigue abierta. Referencia normativa en [Decisiones del sistema de cámaras](../DECISIONES_SISTEMA_CAMARAS.md). La aceptación funcional hasta CAM-8 corresponde a Windows.

## Implementación y evidencia

| Reglas | Funcionalidad disponible | Verificación y alcance |
|---|---|---|
| C01, C03 | Entidades, asignaciones por modo, proyecciones y encuadres | CAM-1 aceptado. Edición, historial y escenas v3. |
| C15, C21 | Acciones, permisos, navegación y recentrado | CAM-2 aceptado. Teclado y ratón. El antecedente intermitente de recenter sigue sin causa confirmada. |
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

Release sin editor 10/10. Primera regresión con editor 43/44 por recenter, línea 85. Tres repeticiones aisladas satisfactorias y regresión final 44/44. Se conserva el antecedente sin asignar causa. La prueba camera_display detectó al principio el panel de comparación oculto en categorías de proyecto. Corregido y verificado con contenido de ambas vistas OpenGL.
