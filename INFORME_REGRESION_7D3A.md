# Informe de regresión complementaria 7D.3a

**Fecha:** 21 de diciembre de 2026  
**Estado:** verificación completada; causa de los timeouts intermitentes no confirmada.

## 1. Conclusión

`import_model` agotó una vez más su timeout oficial de 45 s durante esta investigación. Sin cambiar fuentes, pruebas, configuración ni entorno persistente, la ejecución directa terminó en 18,21 s, una repetición oficial de CTest pasó en 14,75 s y la ejecución Release completa pasó **17/17 suites en 253,29 s**. La suite `import_model` pasó al final de esa corrida en 6,05 s.

No se reprodujo una regresión productiva persistente. La causa de los timeouts previos y de la reproducción de 45,06 s queda **indeterminada**. La variación de duración de `process_integrity` y del total es compatible con condiciones intermitentes de ejecución o carga, pero no demuestra por sí sola una causa ambiental. Tampoco se obtuvo evidencia suficiente para afirmar un defecto productivo.

Esta verificación no cierra 7D.3a ni inicia 7D.3b. No se seleccionó backend, no se modificó A-143 ni se consolidaron G01–G05. El resultado queda para revisión y aprobación expresa del autor.

## 2. Estado inicial del repositorio

- Rama: `Interfaz_grafica`.
- HEAD: `4f8f43faa009b13eedce9dc003920d32b051b49f`.
- La primera consulta de Git fue bloqueada por la comprobación de propiedad del directorio. Las consultas siguientes usaron `git -c safe.directory=...` por comando; no se modificó la configuración global.
- Estado inicial sin cambios staged. Había seis archivos rastreados modificados: `README.md`, `docs/ARCHITECTURE.md`, `docs/PROJECT_FORMAT.md`, `docs/ROADMAP.md`, `docs/SCENE_MODEL.md` y `docs/TECHNICAL_DECISIONS.md`.
- Ya estaban sin seguimiento los informes, CSV, diffs, copias de referencia y `experiments/` enumerados por el estado inicial de Git. Se preservaron.
- `git diff --exit-code -- CMakeLists.txt src tests` terminó con código 0 tanto al verificar el estado final como antes de preparar este informe. No se encontraron cambios en la configuración CMake, código productivo ni pruebas.

Antes de ejecutar CTest se copiaron a `experiments/7D3a_geometry/regression_diagnostics/` el `LastTest.log` y `LastTestsFailed.log` disponibles. Sus SHA-256 son `B47428D42F40C8E234C9EC00C1F6FF235180039BAD4EE1B053E0778892CD0734` y `21FBC613AA520D7705475FC640772389CFC37B2746399740FC901182783FAFDE`, respectivamente. El log original correspondía a la repetición de `import_model` del 21/12 a las 21:44 local y registraba un timeout de 45,11 s.

## 3. Antecedentes conservados

| Investigación | Resultado Release | Tiempo total | `import_model` | `process_integrity` |
|---|---:|---:|---:|---:|
| Investigación original de 7D.3a | 17/17 | 277,63 s | aprobado | no se conserva aquí el tiempo individual |
| Ampliación experimental | 16/17 | 870,89 s | timeout, 45,07 s; repetición individual 45,11 s | 362,32 s |
| Verificación complementaria actual | 17/17 | 253,29 s | aprobado, 6,05 s en corrida completa | 151,81 s |

Los antecedentes se tomaron de `experiments/7D3a_geometry/PRUEBAS_EXISTENTES_7D3A.md` y `PRUEBAS_AMPLIACION_7D3A.md`. No se reescribieron esos informes ni los CSV anteriores.

## 4. Configuración examinada

En `CMakeLists.txt:112–113`, CTest registra `import_model` como `import_test` sin argumentos y le fija `TIMEOUT 45`. No hay propiedad `DEPENDS` para esta prueba ni `WORKING_DIRECTORY` explícito; CTest usa por defecto `build/stage7C1`. La configuración generada confirma el ejecutable absoluto `build/stage7C1/import_test.exe` y el timeout de 45 s. No se suministró un override de timeout en ninguna ejecución.

El build existente presenta:

- `CMAKE_BUILD_TYPE=Release`, `BUILD_TESTING=ON`, `EN_BUILD_EDITOR=ON`.
- Generador Ninja; compilador `C:/Qt/Tools/mingw1510_64/bin/c++.exe`; Qt 6.12.1 en `C:/Qt/6.12.1/mingw_64`.
- Las líneas Ninja de compilación y enlace de `import_test` incluyen `-O3 -DNDEBUG`.
- El binario se encontraba actualizado: `ninja -C build/stage7C1 -n import_test` respondió `no work to do`. No se recompiló ni se regeneró el build.
- `ImportTest.cpp` define `MODELS_DIR` como la ruta absoluta `tests/models`. Se encontraron 16 fixtures; no faltaba ninguno de los modelos que usa la prueba.
- `ImportTest.cpp` primero recorre los casos glTF y después abre la interfaz, usa un `QTimer` para aceptar los diálogos de archivo y ejecuta tres importaciones. No usa `QProcess` ni lanza procesos secundarios.

Las DLL importadas por el ejecutable incluyen Qt6 Core, Gui, OpenGL, OpenGLWidgets, Test y Widgets, además de los runtimes MinGW. Estaban presentes en los directorios Qt/MinGW usados en la ejecución. También se encontró `plugins/platforms/qwindows.dll`. Las pruebas se ejecutaron con un `PATH` limitado al proceso a `C:\Qt\6.12.1\mingw_64\bin`, `C:\Qt\Tools\mingw1510_64\bin` y las rutas Windows básicas. El `PATH` persistente se restauró al terminar cada comando.

## 5. Hipótesis y observaciones

| Hipótesis | Comprobación | Resultado |
|---|---|---|
| Build viejo o que no representa Release | Cache CMake, CTest generado, comando Ninja, fechas y dry-run de Ninja | No se observó discrepancia; el ejecutable Release actual estaba al día. |
| DLL de Qt o MinGW ausentes | Inspección de imports PE y archivos; PATH temporal de proceso | Las dependencias estaban disponibles y el ejecutable inició en todas las ejecuciones. |
| Fixture ausente o directorio incorrecto | Ruta compilada, inventario de `tests/models` y salida del test | Los 16 archivos estaban presentes; CTest usó el build esperado. |
| Bloqueo permanente o hijo esperando | Repetición directa con límite diagnóstico externo de 90 s y observación de procesos | El ejecutable terminó por sí solo en 18,21 s. Mientras vivió, `Get-Process` indicó `Responding=True`, ~160 MB de working set y título `Enlace Nocturno · Sin proyecto`; no se observó otro `import_test.exe` hijo. El stdout alcanzó las importaciones de `SinTextura.gltf`, `Faro.glb` y `Faro.gltf`; stderr quedó vacío. El wrapper no capturó un código de salida numérico, pero tampoco detuvo el proceso. Esta ejecución fue diagnóstica directa y no constituye una aprobación CTest. |
| Diálogo modal inesperado | Revisión del test y del log; intentos de observar ventanas | El código configura `Qt::AA_DontUseNativeDialogs` y tiene un temporizador de aceptación. El inventario de ventanas del helper CUA agotó tiempo dos veces, por lo que no se pudo inspeccionar visualmente el diálogo activo durante la reproducción fallida. No se puede descartar por observación visual un bloqueo modal puntual. |
| Disco, temporales o permisos | Inspección de fixtures y progreso de suites | No se vio fallo de acceso ni fixture; las suites de persistencia/proceso también aprobaron. WMI devolvió acceso denegado y no se obtuvo una medición fiable de CPU global; la carga completa del equipo no pudo verificarse. |

La repetición CTest fallida de esta investigación sí capturó la salida de todos los casos negativos del lector glTF. El timeout ocurrió después, en la fase de interfaz. Esa ejecución terminó a los 45,06 s. La siguiente repetición oficial focal pasó en 14,75 s, y la corrida completa volvió a pasar `import_model` en 6,05 s. No se cambió el binario, la configuración, los fixtures ni el código entre esos resultados.

## 6. Comandos ejecutados y evidencia

Consultas de integridad y build:

```powershell
git -c safe.directory=C:/DreamSDK2025/DreamSDK/home/54117/Interfaz_grafica_windows branch --show-current
git -c safe.directory=C:/DreamSDK2025/DreamSDK/home/54117/Interfaz_grafica_windows rev-parse HEAD
git -c safe.directory=C:/DreamSDK2025/DreamSDK/home/54117/Interfaz_grafica_windows status --short --branch
git -c safe.directory=C:/DreamSDK2025/DreamSDK/home/54117/Interfaz_grafica_windows diff --exit-code -- CMakeLists.txt src tests
ninja -C build/stage7C1 -n import_test
```

Las tres ejecuciones CTest se hicieron sin `--timeout` ni cambios de propiedades:

```powershell
ctest --test-dir build/stage7C1 -C Release -R '^import_model$' --output-on-failure
ctest --test-dir build/stage7C1 -C Release -R '^import_model$' --output-on-failure
ctest --test-dir build/stage7C1 -C Release --output-on-failure
```

Resultados focales en orden: timeout a 45,06 s; aprobado en 14,75 s; y aprobado en 6,05 s dentro de la corrida completa. La ejecución directa se lanzó desde `build/stage7C1` con el mismo binario, DLL y fixtures, con tope diagnóstico externo de 90 s; finalizó en 18,21 s sin que el harness la terminara.

Los logs de esta investigación están en `experiments/7D3a_geometry/regression_diagnostics/`:

- `ctest_import_model_controlado.log`: reproducción CTest con timeout.
- `import_model_directo_diag.stdout.log` y `import_model_directo_diag.stderr.log`: ejecución diagnóstica directa.
- `ctest_import_model_verificacion.log`: repetición CTest focal aprobada.
- `ctest_release_17_verificacion_final.log`: salida completa de las 17 suites.
- `LastTest_previo_2026-12-21_2144.log` y `LastTestsFailed_previo_2026-12-21_2144.log`: copia de los registros existentes antes de esta investigación.

## 7. Estado de las 17 suites

| # | Suite | Resultado | Duración |
|---:|---|---|---:|
| 1 | `scene` | aprobado | 0,09 s |
| 2 | `spatial` | aprobado | 0,03 s |
| 3 | `manipulation` | aprobado | 0,09 s |
| 4 | `sketch` | aprobado | 7,17 s |
| 5 | `surface_ui` | aprobado | 1,84 s |
| 6 | `editor` | aprobado | 2,45 s |
| 7 | `entities` | aprobado | 6,87 s |
| 8 | `assets` | aprobado | 1,71 s |
| 9 | `project_ui` | aprobado | 5,00 s |
| 10 | `scene_ui` | aprobado | 13,14 s |
| 11 | `scene_store` | aprobado | 9,57 s |
| 12 | `space_store` | aprobado | 8,90 s |
| 13 | `process_integrity` | aprobado | 151,81 s |
| 14 | `evidence` | aprobado | 26,70 s |
| 15 | `integrity` | aprobado | 3,12 s |
| 16 | `persistence` | aprobado | 8,73 s |
| 17 | `import_model` | aprobado | 6,05 s |
|  | **Total CTest** | **17/17** | **253,29 s** |

El total CTest difiere 0,02 s de la suma de duraciones individuales mostradas por redondeo. Respecto al antecedente original, la corrida actual tardó 24,34 s menos. Respecto a la ampliación fallida, tardó 617,60 s menos; `process_integrity` tardó 210,51 s menos que los 362,32 s registrados entonces. La variabilidad temporal es clara, pero no identifica por sí sola el mecanismo que produjo el timeout focal.

## 8. Evaluación y recomendación

La evidencia actual no sostiene una regresión permanente de `import_model`: el mismo binario completó la fase UI directamente, pasó una repetición CTest y aprobó al final de la suite completa. Sí queda registrado un timeout repetible en las ejecuciones previas y uno en esta investigación. Por falta de observación del diálogo durante la falla y de telemetría de carga global, se clasifica la causa como **indeterminada, con indicios de intermitencia de ejecución**. No se atribuye exclusivamente al entorno ni al producto.

No hay causa productiva confirmada y, por tanto, no se aplica ni se propone una corrección de código. Recomendación: conservar este resultado como verificación complementaria y mantener la decisión de 7D.3a pendiente de revisión expresa del autor. Si el timeout reaparece, recoger estado de la ventana/modal y tiempos de proceso durante esa reproducción antes de clasificarlo como defecto.

## 9. Integridad y estado final

SHA-256 de archivos relevantes al terminar:

| Archivo | SHA-256 |
|---|---|
| `CMakeLists.txt` | `9CA9589F98EA28FFBEA664F3D9FE11A2DCEBCDA8767F4C15A9AF01B39C950C95` |
| `tests/ImportTest.cpp` | `31D79C964466D426E9FAF5C04CE7DD2A4EC2F7ECEB8B8934D7ED5B678D7C0384` |
| `src/import/Gltf.cpp` | `1F18FB88D856C27F1A4A7975B9C1C37D654E24797054665E055FD8336C7AD7C0` |
| `src/store/Store.cpp` | `40075CC93033B8BF85405927FBBE29A8FE391425DA19BDC6221EEF99DABE4034` |
| `src/editor/Assets.cpp` | `D2049D29A3CD0274FDA37254A71FF3590819AF9391BAC560E9FED44CBA798430` |
| `src/editor/MainWindow.cpp` | `EBE62A31136B126400521E9D3B2390F1583DE4E93424E6B49282BCD3AFFB398C` |
| `src/editor/Viewport.cpp` | `A6C02A4564744D7A67A478821CB75217372201192744F51A69AA6878B10CE0DF` |
| `build/stage7C1/import_test.exe` | `2C590D279D99A7B27561FC44158BE48F5835BA1C1240B8CD317F63A6256DCCA3` |
| `build/stage7C1/CTestTestfile.cmake` | `5F28B28F772602D1F54ED1B9245BF724AB12217D69785E2845B2A74F7E301BAB` |
| `build/stage7C1/CMakeCache.txt` | `E546A84FEB0E4F8A0C9843E4DC063F67393EDA85EAB6BE0B67CE17E78190B493` |

La rama y HEAD permanecen iguales a los iniciales. No se modificaron fuentes, pruebas, expectativas, configuración principal ni documentos normativos. Los informes y CSV previos se conservaron. Solo se añadieron este informe y los logs de `regression_diagnostics/`; no se creó commit ni se hizo push.
