# Enlace Nocturno · Cierre de 7C y 7C.1

**21 de diciembre de 2026 · Windows · Aceptación funcional confirmada por el autor**

El autor informó que las **14 pruebas manuales de aceptación de 7C.1 fueron satisfactorias** y aceptó funcionalmente ambas entregas. El resultado manual se registra según su confirmación conjunta. No se atribuyen resultados individuales a casos que el autor no enumeró. Esta aceptación actualiza el estado indicado en los informes históricos de [7C](INFORME_ETAPA7C.md) y [7C.1](INFORME_ETAPA7C1.md), conservados sin cambios.

7C comprende la autoría de superficies, regiones y niveles, sus identidades y asociaciones, el historial y la persistencia de escenas. La entrega visual 7C.1 añadió dibujo directo, rampas, selección por apoyo y arrastre de vértices. El alcance aceptado conserva A-138 a A-142 y los seis acuerdos de 7C. La verificación se limita al prototipo Windows.

## Ejecución final de CTest

**17/17 suites satisfactorias en 170,26 segundos. Código de salida 0.** [Registro completo y detallado de CTest](resultadosCierre7C/ctest.txt) · [Registro por prueba](resultadosCierre7C/LastTest.log)

Se comprobó que la configuración existente era Release, con BUILD_TESTING activado y 17 pruebas registradas. Ninja indicó que la compilación estaba actualizada. Se ejecutó una sola invocación, sin filtros, exclusiones ni repeticiones.

```powershell
ctest --test-dir build/stage7C1 -C Release --verbose --output-log resultadosCierre7C/ctest.txt
```

| Suite | Resultado | Segundos |
|---|---|---:|
| scene | Pasó | 0,01 |
| spatial | Pasó | 0,01 |
| manipulation | Pasó | 0,02 |
| sketch | Pasó | 2,05 |
| surface_ui | Pasó | 1,05 |
| editor | Pasó | 1,43 |
| entities | Pasó | 1,35 |
| assets | Pasó | 1,13 |
| project_ui | Pasó | 4,35 |
| scene_ui | Pasó | 5,49 |
| scene_store | Pasó | 9,74 |
| space_store | Pasó | 8,98 |
| process_integrity | Pasó | 108,62 |
| evidence | Pasó | 14,17 |
| integrity | Pasó | 2,71 |
| persistence | Pasó | 7,29 |
| import_model | Pasó | 1,83 |

**Incidencias del cierre.** Ningún fallo, vencimiento de plazo ni prueba omitida. Los mensajes de bloqueo de escrituras, fallos inducidos de almacenamiento y rechazo de modelos glTF inválidos o no admitidos corresponden a casos negativos previstos. Las suites respectivas pasaron.

La ejecución de cierre es independiente de las dos corridas de la entrega anterior. El fallo inicial de sketch y el vencimiento del tiempo de entities pertenecen al [informe histórico de 7C.1](INFORME_ETAPA7C1.md). Se distinguen de las 14 comprobaciones manuales del autor.

## Pendientes al cierre

| Registro | Estado |
|---|---|
| P-161 | Parcialmente abierto. Ampliar dependencias entre sistemas, división y unión de apoyos y casos adicionales de pérdida de anclaje. |
| P-162 | Parcialmente abierto. Ampliar las pruebas de precisión, condicionamiento de transformaciones y representabilidad geométrica. |
| P-163 | Parcialmente abierto. Evolución del esquema, conservación de respaldos y cobertura adicional de compatibilidad. |
| P-164 a P-168 | Diferidos. Cuadrícula y cobertura, ocupación, conexiones, transporte y encuentros permanecen fuera de la entrega. |
| P-169 a P-171 | Abiertos. Plantillas y operaciones colectivas, simulación y equivalencia por destino requieren definición y verificaciones propias. |
| [P-172](docs/TECHNICAL_DECISIONS.md#edición-futura-de-superficies-completas) | Nueva solicitud de edición espacial. Cambiar la posición y, especialmente, la altura de una superficie completa ya creada. Sin etapa asignada, definición aprobada ni autorización de implementación. |

Para P-172 se podrán estudiar manipuladores de posición, rotación y escala, edición numérica, selección múltiple, duplicación, ajuste a cuadrícula y transformación coherente de los elementos dependientes. Toda propuesta deberá respetar identidades, asociaciones, referencias, validaciones geométricas e historial. El cierre solo registra la solicitud.

## Documentación y Git

- Rama `Interfaz_grafica` en `aa6164658a274d1ae29309f5d7589fc0ef46c7cf`. El índice se mantuvo sin cambios preparados. No se hicieron commits ni push.
- Al inicio había modificaciones locales de documentación, compilación, código y pruebas, además de fuentes, pruebas, informes, resultados y parches sin seguimiento. Se preservaron. El diff contra HEAD incluye esos trabajos anteriores.
- El [parche del cierre](cambios_cierre_etapa7C.diff) se calculó contra la copia inicial de los siete documentos e incluye este informe. Los registros de CTest se entregan aparte. Se actualizaron [README](README.md), [arquitectura](docs/ARCHITECTURE.md), [formato](docs/PROJECT_FORMAT.md), [modelo de escena](docs/SCENE_MODEL.md), [decisiones técnicas](docs/TECHNICAL_DECISIONS.md), [hoja de ruta](docs/ROADMAP.md) y [guía del prototipo](PROTOTIPO.md).
- Se verificaron los enlaces internos, la unicidad de los identificadores del registro y el parche inverso sin aplicarlo. Git no detectó errores en `git diff --check`. Las huellas SHA-256 de ambos ZIP, sus ejecutables y los dos parches anteriores coinciden con los registros de [7C](resultados7C/SHA256.txt) y [7C.1](resultados7C1/SHA256.txt).

**7C y 7C.1 quedan cerradas funcionalmente. La mejora P-172 no se implementó. 7D no se inició y requiere autorización expresa del autor.**
