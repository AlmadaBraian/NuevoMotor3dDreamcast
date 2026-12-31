# Cierre de CON-1 y CON-1.1 · 30/12/2026

El autor aprobó el cierre formal de ambos incrementos y la publicación en Interfaz_grafica. Este registro actualiza el estado de las entregas locales anteriores. Los alcances técnicos siguen regidos por [A-148 y A-149](TECHNICAL_DECISIONS.md) y el [formato de proyecto](PROJECT_FORMAT.md).

## Alcance aceptado

- A-148 queda implementada parcialmente para CON-1 en Windows. Se entregaron pisos, paredes, acabados, apoyos y restricciones opcionales, ajuste magnético tridimensional, edición de rampas y continuidad entre superficies compatibles. La decisión global sigue abierta para los incrementos restantes.
- A-149 queda implementada para escena v4. La posición construida opcional pertenece a la figura y permite contactos múltiples sin crear vínculos permanentes. Se preservan identidades, asociaciones y jerarquías. Las escenas v1, v2 y v3 siguen siendo legibles. Cuando hace falta v4 se ofrece actualizar mediante copia explícita. Se mantienen las reservas exclusivas y la protección de solo lectura.
- [CON-1.1](CON1_1.md) incorpora preferencias persistentes, valores iniciales, proyectos nuevos con escena v4, cámara y catálogo editable, y controles de visualización durante RUN GAME. [Fix1](CON1_1_FIX1.md) recupera el origen de cuadrícula por proyecto y escena.

## Validación final

| Alcance | Resultado |
| --- | --- |
| CON-1 Fix1 a Fix6 | Validados por el autor dentro de sus respectivos alcances |
| [Persistencia de Fix6](CON1_FIX6_PERSISTENCIA.md) | 12/12 manuales |
| CON-1.1 | 29/29 manuales |
| CON-1.1 Fix1 | 13/13 manuales sin observaciones |
| Últimas suites Release | 49/49 con editor y 11/11 sin editor |

El autor confirmó la recuperación de la conectividad táctica en el escenario original, el ascenso y descenso en ambos modos, las cadenas multinivel, la conservación del origen y las conexiones al reabrir y la independencia entre proyectos.

Para repetir las suites, compilar en directorios separados con EN_BUILD_EDITOR en ON y OFF y ejecutar `ctest --test-dir DIRECTORIO -C Release --output-on-failure` en cada uno. Las pruebas gráficas requieren escritorio Windows y OpenGL.

Portable validado fuera del repositorio — `EnlaceNocturno-CON1.1-Fix1-Windows-x64.zip`

SHA-256 — `5628a99830f5d2131afa5f712f32ca2a0df0788973a2d4d275018820b060dfb5`

En el portable extraído, `EnlaceNocturnoEditor.exe --verificar-cruces` recuperó el origen y 125 destinos en Cruces. La comparación histórica entre ejecutables de Fix6 Persistencia y CON-1.1 no se realizó directamente con configuraciones idénticas. El [informe de continuidad](CON1_1_FIX1.md) distingue las mediciones del control reconstruido.

## Límites y continuidad

El anclaje construido cubre bordes horizontales cardinales compatibles en figuras raíz. Para conservar el primer contacto se coloca la siguiente pieza libre. Queda pendiente ampliar el anclaje a orientaciones arbitrarias. Se mantienen los rechazos por incompatibilidad o falta de certificación. Los ajustes locales de cuadrícula no viajan con el proyecto y pueden requerir confirmación en otro equipo.

CON-2 requiere autorización expresa. No se iniciaron etapas posteriores ni animaciones.
