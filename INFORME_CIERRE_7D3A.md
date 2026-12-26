# Enlace Nocturno · Informe de cierre de 7D.3a

26 de diciembre de 2026 · Consolidación documental

El autor revisó y aprobó CF01–CF04 sin modificaciones. **7D.3a queda formalmente cerrada.** Se aceptan la investigación original, la ampliación experimental y la verificación complementaria de regresiones. Los resultados adversos reproducibles también satisfacen objetivos de investigación. La aceptación no certifica un generador funcional.

## Estado inicial

Rama `Interfaz_grafica`, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, índice sin cambios. Los seis documentos ya estaban modificados respecto de HEAD. Se conservó su contenido inicial como base del parche. Git requirió indicar este directorio como seguro en cada invocación por diferencia de propietario. No se cambió configuración global.

```text
## Interfaz_grafica...origin/Interfaz_grafica
 M README.md
 M docs/ARCHITECTURE.md
 M docs/PROJECT_FORMAT.md
 M docs/ROADMAP.md
 M docs/SCENE_MODEL.md
 M docs/TECHNICAL_DECISIONS.md
?? AUDITORIA_CONSISTENCIA_7D2.md
?? BENCHMARK_AMPLIACION_7D3A.csv
?? BENCHMARK_GEOMETRIA_7D3A.csv
?? COPIAS_REFERENCIA_CHATGPT_7D3A_2026-12-21/
?? DECISIONES_TECNICAS_7D2.md
?? INFORME_AMPLIACION_7D3A.md
?? INFORME_ETAPA7D3A.md
?? INFORME_INCORPORACION_A143.md
?? INFORME_REGRESION_7D3A.md
?? INVENTARIO_7D3A.md
?? INVENTARIO_AMPLIACION_7D3A.md
?? MATRIZ_ALGORITMOS_7D3A.md
?? MATRIZ_AMPLIACION_7D3A.md
?? PRUEBAS_AMPLIACION_7D3A.md
?? RESULTADOS_AMPLIACION_7D3A.csv
?? RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv
?? RESULTADOS_GEOMETRIA_7D3A.csv
?? TRAZABILIDAD_A143.md
?? cambios_cierre_7D2.diff
?? cambios_incorporacion_A143.diff
?? experiments/
```

| Documento inicial | Bytes | SHA-256 |
|---|---:|---|
| `README.md` | 18793 | `ac9105e361f455167bd6bfde38906021450a41adb49a36d1824594aa45db807b` |
| `docs/ARCHITECTURE.md` | 121675 | `6083ad4187e5b11e170335169f6879c55ed2cdd27d97d1a8fb6e73f21235f539` |
| `docs/PROJECT_FORMAT.md` | 227767 | `11333b87a2895315fad0f9591ac252a4d2ed2914ea9fbdd42c1197d5a430788d` |
| `docs/ROADMAP.md` | 57549 | `8f2531a720f8eeff0a3410e4d213e8bf2955081cb6a9fede836b60e80ebdb8ac` |
| `docs/SCENE_MODEL.md` | 63611 | `1ea00423bdb0264101243a4870e6f64d10e010b21b666b0073c231cc0d74321b` |
| `docs/TECHNICAL_DECISIONS.md` | 161136 | `a9c09936cb0ff922f0c2f44506c4e2a5d1acbfee185b66f68ae01f985221fb08` |

## Fuentes y método

Se leyeron por programa los seis textos completos antes y después de editar, por segmentos y líneas, con revisión dirigida de las secciones relacionadas. Se procesaron todas las filas de los cinco CSV principales y los siete archivos de diagnóstico, incluido stderr vacío. Los informes históricos reflejan el estado previo a la aprobación actual.

- Investigación original en [informe](INFORME_ETAPA7D3A.md), [matriz](MATRIZ_ALGORITMOS_7D3A.md), [resultados](RESULTADOS_GEOMETRIA_7D3A.csv), [benchmark](BENCHMARK_GEOMETRIA_7D3A.csv), [inventario](INVENTARIO_7D3A.md), [reproducción](experiments/7D3a_geometry/README_EXPERIMENTO.md) y [pruebas](experiments/7D3a_geometry/PRUEBAS_EXISTENTES_7D3A.md).
- Ampliación en [informe](INFORME_AMPLIACION_7D3A.md), [matriz](MATRIZ_AMPLIACION_7D3A.md), [resultados](RESULTADOS_AMPLIACION_7D3A.csv), [comparación](RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv), [benchmark](BENCHMARK_AMPLIACION_7D3A.csv), [inventario](INVENTARIO_AMPLIACION_7D3A.md) y [pruebas](PRUEBAS_AMPLIACION_7D3A.md).
- Verificación en [informe de regresión](INFORME_REGRESION_7D3A.md) y [registros](experiments/7D3a_geometry/regression_diagnostics/).

## Decisiones, resultados y límites

CF01 acepta las tres entregas. CF02 conserva la incidencia abierta. CF03 consolida los contratos en [A-144](docs/TECHNICAL_DECISIONS.md#a-144--investigación-geométrica-de-7d3a) y los seis documentos. CF04 formaliza el cierre limitado a 7D.3a. Se eligió una decisión general tras A-143 para mantener juntas la evidencia y sus consecuencias, sin renumerar ni ampliar el conjunto de reglas anterior.

- G01 preserva A-143 y H01–H04. Los 151 casos iniciales dieron lugar a 1.416 registros con controles. El contacto puntual del caso 15 y la diferencia de cobertura en 03angle muestran por qué hay que comparar propiedades. Los casos 17 y 18 no demostraban por sí solos reconstrucción desde fragmentos.
- G02 conserva lo comprobable y bloquea usos dependientes de propiedades indeterminadas. Las ocho sondas demuestran políticas parciales. Faltan detección general y estados productivos.
- G03 exige evaluar toda la cadena. Entre nueve escenarios se confirmó con Scene.cpp la pérdida de 0,25 m locales sobre +100.000.000 m. La composición en double y el origen regional conservaron ese desplazamiento. Convertir después la matriz float no lo recuperó. No se cambia Transform.
- G04 mantiene el modelo neutral. De 336 comparaciones, Boost.Geometry coincidió en 55/56 tanto directo como adaptado. Clipper2 pasó de 35/56 a 36/56 en cada escala al corregir A20. Ambos perdieron el corredor de A09 y Clipper2 fusionó regiones en A12. Permanecen abiertos backend, licencias, tolerancias y arquitectura definitiva.
- G05 queda satisfecho con 50 fixtures y 56/56 coincidencias del oráculo racional con expectativas analíticas por superficie. La ampliación abordó fragmentos, costuras, bordes, precisión y separación de identidades. La evidencia sintética no valida integración 3D ni amplía 7C.

El benchmark inicial tuvo 360 ejecuciones completas y una cancelación controlada. Preparar exclusiones por superficie redujo de 240,602 a 91,701 ms la mediana de Clipper2 para 10.000 candidatas con 20 exclusiones. Los 153 registros ampliados muestran ventaja temporal de Clipper2 en las cargas directas y costo adicional de reconstruir contornos. Se normalizaron los separadores ambiguos de la tabla ampliada a partir de los microsegundos del CSV. Los tiempos de proceso incluyen arranque y entrada textual. Sin caché productiva, clasificación central C++ directa medida en la ampliación, aislamiento completo de memoria, segundo compilador ni mediciones Dreamcast. No se fijan presupuestos. A-144 detalla versiones, licencias y condiciones de comparación.

## Regresiones y pendientes

El [historial completo](docs/TECHNICAL_DECISIONS.md#regresiones-y-cierre) parte de 17/17 en 277,63 s y 16/17 en 870,89 s durante la ampliación. Hubo timeouts de 45,07, 45,11 y 45,06 s. La reproducción alcanzó la interfaz tras los negativos glTF. La ejecución directa de 18,21 s fue diagnóstica. CTest focal aprobó en 14,75 s. **El antecedente funcional más reciente es Release 17/17 en 253,29 s**, con import_model en 6,05 s. No se repitieron suites ni benchmarks en este cierre.

La [matriz de trazabilidad](MATRIZ_TRAZABILIDAD_CIERRE_7D3A.md) relaciona secciones, decisiones y trece temas. Tras P-172 se asignaron solo dos pendientes nuevos. P-173 reúne selección y licencias por modalidad de integración y distribución. P-174 registra la incidencia intermitente de causa indeterminada, abierta y no bloqueante. Conservar 45 s, continuar la prueba y recoger ventanas, diálogos, tiempos y carga si reaparece. No se acreditó regresión persistente ni se descartó defecto intermitente. No se atribuye causa ni se aplicó corrección. Se ampliaron P-45, P-162, P-164 y P-171. H13 y P-163 permanecen abiertos.

## Auditoría e integridad

- Se cotejaron las 217 reglas en orden y texto, incluidos H01–H04. Solo se actualizó el estado histórico de la autorización en la introducción de A-143. No hay colisiones en las filas de decisiones y pendientes. Se revisaron los enlaces y anclas incorporados, las referencias G01–G05 y CF01–CF04 y la coherencia del estado de 7D.3b.
- De los 150 archivos de [base](experiments/7D3a_geometry/BASELINE_SHA256_7D3A.csv), 143 coincidían al inicio y siete correspondían a cambios del banco registrados en el [manifiesto de 39](experiments/7D3a_geometry/INVENTARIO_ARCHIVOS_7D3A.csv). En este último, 38 coincidían y README_EXPERIMENTO.md coincidía con la revisión posterior inventariada. Las seis copias históricas coincidían con los documentos iniciales.
- Coincidieron las cinco filas del inventario original y las 35 de la ampliación, con 34 rutas únicas. La fila de benchmark_ampliacion.py aparece dos veces con huella y tamaño idénticos. Coincidieron las diez huellas tabuladas del informe de regresión y las dos de logs previos. Para archivos sin huella histórica se comparó el inicio con el final. No se alteraron los inventarios.
- Entre 219 archivos iniciales rastreados o no ignorados solo cambiaron los seis oficiales. Los 59 archivos del banco, incluidos los siete registros diagnósticos, mantienen sus huellas. Sin cambios nuevos en fuentes, pruebas, CMake, dependencias, runtime, resultados ni entregas anteriores. Git diff --check pasó con avisos LF/CRLF de los seis documentos. Se preservó LF.
- El [parche](cambios_cierre_7D3A.diff) contiene solo los cambios a los seis oficiales desde la copia inicial local. Aplicado en un directorio temporal reprodujo los seis archivos finales byte por byte. SHA-256 `8a8611fdb02708c0fbfca1f9a22985f45f06911e47a3a14bf99fdaafe69c09ce`. El informe, la matriz y las copias se entregan aparte.

## Copias finales para ChatGPT

Rutas relativas a la raíz. Cada copia completa se comparó byte por byte con su original actualizado. Tamaños, líneas y huellas se aplican también a los originales.

| Ruta | Bytes | Líneas | SHA-256 |
|---|---:|---:|---|
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/README.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/README.md) | 19803 | 101 | `939ac594f31cdcdf33a79febfef66e2ab4882db6bf34676217bc880d100c1208` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/ARCHITECTURE.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/ARCHITECTURE.md) | 123922 | 652 | `b6fd8330c02189c43f547711c75f5821877e8cd6aa30a3de0c0ffd4bf74b8ccd` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/PROJECT_FORMAT.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/PROJECT_FORMAT.md) | 228553 | 1750 | `cad44e35decee6fd905b3b84452c90a8f76c6e57dfa1e9a686d0a40e5f1a2cc2` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/ROADMAP.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/ROADMAP.md) | 58464 | 337 | `b4436f8c62b7f2ba09081859c0847ee95020a5cd6f438d3082949333d4129154` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/SCENE_MODEL.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/SCENE_MODEL.md) | 64994 | 383 | `46eb03917d95462a550bbbcc3b189f51e183b9c34687cad9dad7d145ed557e96` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/TECHNICAL_DECISIONS.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/TECHNICAL_DECISIONS.md) | 172278 | 927 | `d4cdedd7b9b3ba74d1bc4801803f0bf1a8a5351fd1e1e07fca9127bde55c42b5` |

## Estado final

Rama, HEAD e índice preservados. Sin commit ni push. Queda cerrada 7D.3a con CF01–CF04 ejecutadas. El backend sigue sin seleccionar y P-174 continúa abierto. **7D.3b no fue iniciada ni autorizada.** Se espera la revisión del autor y su definición y autorización expresas.
