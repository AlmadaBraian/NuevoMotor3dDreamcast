# CON-2.1 Fix1 · Guía de comprobación

El autor aceptó 38/38 comprobaciones de CON-2. En CON-2.1 obtuvo 25/34. Dibujo 5/5, edición 7/7, magnetismo 3/4, interiores 2/6, múltiples 2/6 y persistencia 6/6. Las nueve observaciones motivan esta corrección. El autor confirmó el [cierre de CON-2](CIERRE_CON2.md) tras validar Fix1. A-148 sigue parcial.

La referencia es EnlaceNocturno-CON2.1-Windows-x64.zip con SHA-256 eab8c6988995062c226f60b44611b7cf3c3bea64265456da2a062fa6496324d0. Los ejemplos reconstruyen las condiciones descritas. Sin el proyecto original ni las tres imágenes del autor no se puede atribuir con certeza la causa a su escena en X −17,208 Y 5,143 Z −4,969.

## Validación manual

Extraer el ZIP completo. Abrir EnlaceNocturnoEditor.exe, elegir Archivo → Abrir proyecto y seleccionar Taller/project.json. Cambiar de escena desde Archivo. En vista lateral se distingue la separación vertical. Usar un perfil de radio 0,2 m, altura 1,7 m, pendiente máxima 45° y paso de cuadrícula de 1 m. Probar cada trayecto a pie y en modo táctico, también al volver. Para las entradas empezar cerca de X −0,5 y Z 0,5 y avanzar hacia X positivo.

| Escena | Comprobación |
| --- | --- |
| 01 | Entrar desde el interior del suelo, subir y llegar al descanso. |
| 02 | Pasar por ambos extremos interiores. La salida inclinada deja espacio sobre la rampa. |
| 03 | El extremo superior coincide con la plataforma horizontal. Su voladizo invade el espacio del personaje y debe impedir el paso. |
| 04–06 | Cruzar de oeste a este en la parte común. Con tres y cuatro apoyos debe conservarse el camino horizontal. Las ramas inferiores quedan bajo el suelo. |
| 07 | La exclusión corta el cruce directo por el centro. |
| 08 | La plataforma comparte un borde con dos rampas de 30° y 15°. Seguir la superficie superior. La inferior queda obstruida. |
| 09 | Entrar en la rampa girada de 30° desde el interior de Piso. |
| 10 | En vista superior seleccionar Libre, encuadrarla y activar Anclar. Arrastrar por Z de 9 hacia 8,5 hasta leer Posición construida. Piso debe permanecer en Z 3,5. Deshacer, rehacer, guardar y reabrir. Comprobar el contacto en el diagnóstico. |

## Diagnóstico y alcance

Los ejemplos iniciales usaban contornos con alturas ya incorporadas a los vértices. En 08 y 09 la pendiente proviene de la transformación de entidad. Antes de Fix1 el ensayo de 08 identificaba el apoyo inicial y encontraba dos destinos. El comparador de ramas excluía los planos girados acotados por intervalos y devolvía «Unión ambigua». En 09 la búsqueda de tramos interiores excluía el mismo tipo de rampa. La exploración indicaba «Espacio vertical sin certificar». En ambos casos faltaba la ruta táctica.

La evaluación compara las pendientes hacia el interior del tramo común y acota la diferencia de alturas sobre la huella barrida. Solo una separación demostrada permite descartar una superficie inferior. Una igualdad sin prioridad demostrable o intervalos superpuestos pueden seguir produciendo ambigüedad. Un borde exacto puede contactar el interior de un anfitrión plano exacto. Quedan fuera los extremos sin igualdad certificada, los contactos puntuales como paso y los planos cuya relación no puede acotarse. Las celdas sin prueba local siguen indisponibles. El anclaje de autoría no crea vínculos permanentes ni autoriza por sí solo una transición.

El arrastre de dos piezas horizontales ordinarias omitía la construcción por pivote y redondeaba el centro a float. En 10 el valor ideal es 8,499999523162842 m. Redondearlo a 8,5 deja 2⁻²¹ m de diferencia. Cuando hay solapamiento positivo se intenta construir primero la posición de la pieza libre y se comprueba el borde. Si se necesita compensación se revisan los contactos previos de ambas piezas y se mantiene la confirmación explícita. El modo de anclaje por puntos ya empleaba posiciones construidas.

La validación local de caras y aristas no prueba ausencia de intersecciones entre caras alejadas. Para sólidos editados, la derivación automática y la preparación de apoyos derivados con sus cortes exigen una frontera comprobable de caja rectangular local con capas completas. Otros sólidos, incluso válidos, pueden quedar sin derivación. Los contornos manuales independientes conservan su validación propia. No se garantiza una detección general de autointersecciones ni se certifica el volumen visual por la existencia de un apoyo manual.

## Regresiones y reproducción

Base f4416e8e892117d9bcaf2f63d031696c524db6c4 más el trabajo local de CON-2 y CON-2.1. Configurar CMake Release con Ninja, MinGW 15.1 y Qt 6.12.1. Preparar build/con2new con EN_BUILD_EDITOR=ON y build/con2off con EN_BUILD_EDITOR=OFF. Ejecutar en cada directorio de compilación `cmake --build . -j2` y `ctest -C Release --output-on-failure`.

- `interior` evalúa entrada y salida en ambos sentidos, solapamiento parcial, pendientes, exclusiones, altura, contactos con hasta cuatro apoyos, ramas desactivadas y dos destinos equivalentes ambiguos. En los casos girados 08 y 09 pasó de cero rutas de cruce a rutas en ambos sentidos y recorrido libre reversible.
- `associated_supports` reproduce el residuo exacto en Z y un segundo caso en X. Verifica el aviso ante pérdida de contactos, la cancelación, el historial y la reapertura con contacto certificado.
- `figure_store` invierte una capa sobre la otra en una caja extruida. Pasa la validación local de malla y se rechaza como origen de apoyo por cara o límites.
- `figure_store_test.exe RUTA_NUEVA` genera el proyecto. `geometry_ui_test.exe RUTA_ABSOLUTA_DEL_TALLER` vuelve a abrirlo y comprueba las escenas 01–09. La escena 10 se prueba por separado con el mismo par de piezas en associated_supports. Las capturas son del editor local.

El primer reenlace coincidió con la ejecución de associated_test.exe y Windows bloqueó la escritura de ese binario. La compilación terminó al repetirla una vez liberado. En la primera suite con editor pasaron 53/54 en 403,05 s. Falló la condición conjunta de inmovilidad y texto «Exclusión» de recenter, línea 149. La prueba directa de bloqueo previa había pasado. Sin modificar código ni expectativas se ejecutó `ctest -C Release -R ^recenter$ --repeat until-fail:3` en el escritorio y pasó tres veces. No se aisló la causa de ese fallo intermitente. Los registros se conservan en Pruebas.

La repetición completa en el escritorio pasó 54/54 con editor en 375,00 s. Sin editor pasaron 13/13 en 4,58 s. CON-2.1 tenía 54/54 y 13/13, y CON-2 tenía 52/52 y 12/12. Fix1 amplía pruebas existentes. El autor validó Fix1 con 19/19 sin observaciones. Sin cambios de contrato, de formato ni de dependencias.

## Artefacto local

`build/EnlaceNocturno-CON2.1-Fix1-Windows-x64.zip` ocupa 19 921 874 bytes. SHA-256 `1da08b67c8a12dd747279220fe72dbd58df848c6c0f047fc259e6c966ed3eddf`. Se verificaron CRC y SHA-256 de los 51 archivos extraídos. El editor extraído ejecutó `--verificar-persistencia-v4` con PATH limitado a Windows y System32, sin rutas de Qt configuradas. Terminó con código 0 y conservó intacto el original tras guardar y reabrir la copia. Prueba local en el equipo de desarrollo, sin verificación en otro Windows.
