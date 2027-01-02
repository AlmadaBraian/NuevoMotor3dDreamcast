# Acta de cierre de CON-2 · 1 de enero de 2027

El autor declara cerradas **CON-2, CON-2.1 y CON-2.1 Fix1** dentro del alcance implementado y validado. Las nueve observaciones de CON-2.1 quedan atendidas con la aceptación de Fix1. [A-148](DECISIONES_SISTEMA_CONSTRUCCION.md) sigue parcialmente implementada. El cierre no inicia CON-3 ni animaciones.

La [autorización](AUTHORISATIONS.md) comprende el incremento en la rama Interfaz_grafica desde [f4416e8](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast/commit/f4416e8e892117d9bcaf2f63d031696c524db6c4). El cierre conserva el ejecutable y la entrega local originales. La publicación en Git incluye fuentes, pruebas y documentación.

## Alcance aceptado

- [CON-2](CON2.md) incorpora perfiles planos y sólidos paramétricos, extrusión recta o direccional, crecimiento unilateral o centrado, extremos configurables, edición de perfiles libres, acabados de tapas y laterales y apoyos opcionales.
- [CON-2.1](CON2_1.md) permite dibujar sobre una cara plana temporal, seleccionar vértices, bordes y caras, transformar selecciones compatibles y extruir caras. Los bucles editables se conservan separados de la triangulación de dibujo. Se integran deshacer, rehacer y la revisión de derivados.
- [Fix1](CON2_1_FIX1.md) amplía el uso de posiciones construidas de A-149. Ante un centro no representable en precisión simple se intenta anclar primero la pieza libre por pivote. El caso de Z con residuo de 2⁻²¹ m conserva inmóvil el piso. Se revisan contactos previos y cualquier compensación sobre otra figura requiere confirmación.
- Se reconocen tramos positivos de borde en el interior de otro apoyo sin dividirlo. En una unión múltiple se evalúan las transiciones por pares, conservando identidades. En rampas giradas compatibles se acotan pendientes y alturas sobre la huella para distinguir ramas superpuestas. Si falta prueba suficiente se mantiene la incertidumbre. Un techo bajo, una exclusión o un perfil incompatible pueden impedir el tránsito aun con contacto certificado. Se mantienen A-143, A-146 y A-149. El ajuste visual y el contacto no crean vínculos persistentes.

## Escena y protección del original

El [contrato de escena v5](PROJECT_FORMAT.md) mantiene project.json y la lectura de escenas anteriores. La actualización se realiza por copia explícita. En una misma escena pueden coexistir `figure.format = 1` para figuras paramétricas y `figure.format = 2` para geometría de edición independiente.

La conversión voluntaria conserva UUID, jerarquía, transformación, posición construida, referencias compatibles y parámetros de origen. En formato 2 mandan los vértices locales, bucles orientados, regiones y UV por esquina. Regenerar a partir del origen descartaría ediciones. Se valida al abrir y guardar. El primer guardado de geometría directa en un proyecto existente sin ella requiere copia explícita. Cancelarla deja el original intacto y la edición sin guardar. El lector anterior rechaza el formato ampliado. Véanse el [modelo](SCENE_MODEL.md) y la [arquitectura](ARCHITECTURE.md).

## Evidencia de aceptación

| Validación del autor | Resultado | Desglose |
| --- | --- | --- |
| CON-2 | 38/38 | Planas 7/7, sólidos 6/6, extrusión y edición 7/7, materiales y anclaje 6/6, movimiento y RUN GAME 6/6, persistencia 6/6. |
| CON-2.1 inicial | 25/34 | Dibujo 5/5, edición 7/7, magnetismo 3/4, interiores 2/6, múltiples 2/6, persistencia 6/6. |
| Fix1 | 19/19 sin observaciones | Anclaje y precisión 4/4, interiores 4/4, uniones múltiples 6/6, restricciones y regresiones 5/5. |

Las verificaciones de la entrega final dieron **54/54 Release con editor**, **13/13 sin editor**, **9/9 escenarios automatizados de recorrido** y **51/51 archivos extraídos íntegros**. Se verificó el arranque independiente en el equipo de desarrollo. Se consolidan los resultados existentes sin recompilación.

El portable validado se conserva en `build/EnlaceNocturno-CON2.1-Fix1-Windows-x64.zip` (19 921 874 bytes), fuera de Git.

SHA-256 `1da08b67c8a12dd747279220fe72dbd58df848c6c0f047fc259e6c966ed3eddf`

## Pendientes expresos

- La detección general de autointersecciones se prevé para CON-4. La protección conservadora de los derivados puede rechazar sólidos válidos.
- El fallo intermitente de `recenter` sigue sin causa identificada. La primera suite dio 53/54. Pasaron tres repeticiones aisladas y la segunda suite completa sin cambiar expectativas.
- Quedan pendientes el magnetismo de entidades completas y conjuntos, la reorganización de la barra de superficies y el uso de figuras para crear huecos y exclusiones.
- Siguen pendientes la compatibilidad y el rendimiento en Dreamcast. La validación corresponde al portable Windows x64.
