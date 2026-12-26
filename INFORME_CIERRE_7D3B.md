# Enlace Nocturno · Informe de cierre formal de 7D.3b

26 de diciembre de 2026 · Cierre exclusivamente documental

**El autor aprobó expresamente CB01–CB04 sin modificaciones. 7D.3b queda formalmente cerrada.** Se aceptan la implementación original y la revisión correctiva de los fundamentos neutrales. 7D.3a conserva su cierre. Se mantiene pendiente la generación geométrica real.

## Resoluciones

- **CB01** acepta el [incremento original](INFORME_ETAPA7D3B.md) y la [revisión correctiva](INFORME_REVISION_CORRECTIVA_7D3B.md). Las siete sondas locales H01–H07 son independientes de las resoluciones H01–H04 de A-143.
- **CB02** acepta provisionalmente los controles conservadores. P-162 y P-164 deben tratar sus rechazos excesivos antes de habilitar la generación productiva de 7D.3c.
- **CB03** consolida [A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b) y formaliza el cierre. Se conservan los diez bloques B01–B10 con 108 decisiones y R01–R06. La síntesis no acredita una transcripción literal de los incisos individuales. La [matriz de cierre](MATRIZ_TRAZABILIDAD_CIERRE_7D3B.md) vincula decisiones, documentos y evidencia.
- **CB04** mantiene abiertos P-45, P-162, P-163, P-164, P-171, P-173, P-174 y H13. 7D.3c queda sin iniciar ni autorizar y requiere definición, revisión y autorización independientes. El cierre no habilita 7D.3d–7D.3f.

Se aceptan la resolución de configuración en memoria, coordenadas, identidad, referencias, representación de entradas y resultados y controles aislados. Las interfaces de proveedor, vigencia, publicación y consultas no acreditan generación, certificación de alcance, consultas funcionales ni persistencia táctica.

## Antecedentes aceptados

### Codex en Windows Release

| Verificación | Resultado | Tiempo |
|---|---|---:|
| [Neutral previa](resultados_revision_7D3B/antes_ctest.log) | 2/3, siete fallos en la suite correctiva | 0,06 s |
| [Neutral corregida](resultados_revision_7D3B/neutral_ctest.log) | 3/3 | 0,06 s |
| [Corregida con editor](resultados_revision_7D3B/editor_ctest.log) | 3/3 | 0,14 s |
| [Regresiones existentes](resultados_revision_7D3B/regresiones.log) | 17/17 | 152,81 s |
| import_model en la misma corrida | Aprobada | 1,93 s |

El último antecedente funcional sigue siendo 17/17 en 152,81 s. Se conserva el [timeout oficial de 45 s](resultados_revision_7D3B/registro_ctest.txt) y la incidencia intermitente de causa indeterminada P-174. Una aprobación no descarta el defecto intermitente. Los 496 bytes por candidato son una medición histórica de la capacidad del vector original. El modelo corregido no se volvió a medir. En este cierre no se ejecutaron suites, compilaciones ni benchmarks.

### Revisión independiente de ChatGPT en Linux

Según la evidencia comunicada por el autor, ChatGPT compiló con GCC 14.2, C++17 y optimización Release. Reconstruyó y verificó los 18 archivos del parche correctivo, reprodujo los siete fallos iniciales y confirmó las siete sondas corregidas, las tres suites neutrales y las 25 comprobaciones de GridReviewTest.cpp. Comprobó que se preservaron las dos pruebas originales y las secciones A-143 y A-144. La revisión independiente no cubrió las regresiones de Windows ni las 40 entradas completas del manifiesto correctivo.

### Rechazos conservadores de CB02

En la sonda adicional de ChatGPT se usaron lado 1 m, giro 0° e índices horizontales de −10 a 9 inclusive, con 20 centros por configuración.

| Origen X | Centros aceptados |
|---|---:|
| 0 m | 20/20 |
| 0,1 m | 0/20 |
| 0,25 m | 20/20 |
| 0,5 m | 20/20 |
| 1,1 m | 8/20 |
| 10,1 m | 16/20 |

También resultaron no evaluables los giros −0,1° y −10,1° por la comprobación de representabilidad al normalizar. Estos casos válidos revelan una limitación práctica. Una entrada fuera del dominio es inválida. Una entrada válida puede no ser evaluable con los controles actuales. La incertidumbre deja una propiedad sin determinar. La pérdida de precisión descarta información en la representación. Un resultado incorrecto exige una discrepancia demostrada respecto de la expectativa matemática.

El autor acepta estos límites para cerrar los fundamentos. Queda por tratar la representabilidad en P-162 y contrastar el efecto en índices y centros en P-164. No se eligen tolerancias, representación angular o numérica, estrategia de coordenadas locales o regionales ni backend.

## Estado inicial e integridad

Rama `Interfaz_grafica`, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, sin cambios preparados. SHA-256 del listado inicial del índice por git ls-files --stage codificado en UTF-8 con LF, `c1a330623723857b9a085a9af91a0acb15ecc4ee7a5a9f55af31680679e5cbd4`. El estado local previo incluye CMakeLists.txt, los seis documentos y las entregas no rastreadas. Se utilizó la base local anterior al cierre para aislar el parche.

<details>
<summary>Estado inicial de Git</summary>

```text
## Interfaz_grafica...origin/Interfaz_grafica
 M CMakeLists.txt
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
?? COPIAS_REFERENCIA_CHATGPT_7D3B/
?? COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3A/
?? COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/
?? DECISIONES_TECNICAS_7D2.md
?? INFORME_AMPLIACION_7D3A.md
?? INFORME_CIERRE_7D3A.md
?? INFORME_ETAPA7D3A.md
?? INFORME_ETAPA7D3B.md
?? INFORME_INCORPORACION_A143.md
?? INFORME_REGRESION_7D3A.md
?? INFORME_REVISION_CORRECTIVA_7D3B.md
?? INVENTARIO_7D3A.md
?? INVENTARIO_7D3B.md
?? INVENTARIO_AMPLIACION_7D3A.md
?? MATRIZ_ALGORITMOS_7D3A.md
?? MATRIZ_AMPLIACION_7D3A.md
?? MATRIZ_TRAZABILIDAD_7D3B.md
?? MATRIZ_TRAZABILIDAD_CIERRE_7D3A.md
?? PRUEBAS_7D3B.md
?? PRUEBAS_AMPLIACION_7D3A.md
?? RESULTADOS_AMPLIACION_7D3A.csv
?? RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv
?? RESULTADOS_GEOMETRIA_7D3A.csv
?? TRAZABILIDAD_A143.md
?? cambios_7D3B.diff
?? cambios_cierre_7D2.diff
?? cambios_cierre_7D3A.diff
?? cambios_incorporacion_A143.diff
?? cambios_revision_correctiva_7D3B.diff
?? experiments/
?? resultados7D3B/
?? resultados_revision_7D3B/
?? src/grid/
?? tests/GridBench.cpp
?? tests/GridContractsTest.cpp
?? tests/GridReviewTest.cpp
?? tests/GridTest.cpp
```

</details>

| Documento inicial | Bytes | SHA-256 |
|---|---:|---|
| `README.md` | 20546 | `0bc8aa5a4847d7064750eb94ab189ce26a0c9004c51e4b518f24c7dde355b47f` |
| `docs/ARCHITECTURE.md` | 126833 | `4986eae3fe9994abf1b85322486337d3c90d12d7dd3af441363b937a359b6a37` |
| `docs/PROJECT_FORMAT.md` | 230018 | `a1d790acfa05fe9c38cc67a0e25f7d40e0e58eab754c9385d13f09ee7d0b2fc5` |
| `docs/ROADMAP.md` | 59266 | `9a631742d8813412a080fa9e8c1a5924028030739705bd531ba9b4b472d192b3` |
| `docs/SCENE_MODEL.md` | 67464 | `63e6e6676f33e66ae3385f2e8e21bb86208034acd30642407c85f3a18e57ba97` |
| `docs/TECHNICAL_DECISIONS.md` | 178318 | `696e3ee99a62a5b327b3c762c52bac85a86a1732396a580cf12261dd7dd49dea` |

Se leyeron los seis documentos y se revisaron los informes, [pruebas](PRUEBAS_7D3B.md), [matriz](MATRIZ_TRAZABILIDAD_7D3B.md), [inventarios](INVENTARIO_7D3B.md) y ambos parches. Se reconstruyeron localmente en directorios temporales las dos entregas y se cotejaron contra sus manifiestos. Las 45 entradas originales coinciden al usar la versión histórica de los archivos luego corregidos. Las 40 correctivas coincidían al inicio del cierre. Esta verificación local de huellas es independiente del alcance de la revisión Linux.

| Parche | Archivos reproducidos | SHA-256 |
|---|---:|---|
| [Original](cambios_7D3B.diff) | 19 | `4e6d03da34307b2e8cbdd48bb171dd6bc2acdaa5f3af8e4c273d52f9f258add4` |
| [Correctivo](cambios_revision_correctiva_7D3B.diff) | 18 | `6844125bb83c50e5543a05010228f8a6ac85a80b3e0bf0544574f41984680c21` |
| [Cierre](cambios_cierre_7D3B.diff) | 6 | `4f3363e4e83288234610368f7d57e2b35beb471bd7307d78690f57cb80c2857f` |

El parche de cierre aplicado a una copia de los seis documentos iniciales reprodujo byte por byte las versiones finales. El informe, la matriz y las copias se entregan aparte. Las referencias a revisión pendiente de los informes anteriores describen sus respectivas fechas y se preservaron.

## Copias completas para ChatGPT

Las rutas son relativas a la raíz. Cada copia coincide byte por byte con el documento oficial final. Las líneas se cuentan como líneas de texto, sin contar una línea vacía adicional por el salto final.

| Ruta | Bytes | Líneas | SHA-256 |
|---|---:|---:|---|
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/README.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/README.md) | 20789 | 109 | `37abeb3123802f92015ef174aa2ec74c299ff7ff3602d27e178461162f1c86f4` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/ARCHITECTURE.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/ARCHITECTURE.md) | 127512 | 666 | `3a2bb55ad8e3d9082fa64eb23b689a34f0edcfa520c608e05506bf118cf03ce8` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/PROJECT_FORMAT.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/PROJECT_FORMAT.md) | 230410 | 1760 | `dad9c4cd4b2603f00e6aba816ce5945ec73c16a984d1ac1ee979a73f092c0c8e` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/ROADMAP.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/ROADMAP.md) | 59297 | 346 | `3ef0095d787dc200de764b5f982b084a3ea264ab34188cb5b47c6eda93d57362` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/SCENE_MODEL.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/SCENE_MODEL.md) | 67980 | 395 | `639d600250f6a98ab751554edbe2d1144c2a3175de49cd321b7ece4ffc9cb6d7` |
| [COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/TECHNICAL_DECISIONS.md](COPIAS_REFERENCIA_CHATGPT_CIERRE_7D3B/TECHNICAL_DECISIONS.md) | 182552 | 1010 | `29cb4f42ad270975d168e74fdbfb7db2293d3b5310ec2254bf5e48d3769d0019` |

## Auditoría final

- A-143 y A-144 se conservaron íntegras. Las 217 reglas mantienen texto y orden. A-145 registra CB01–CB04. Sin colisiones nuevas en las series A y P. Se comprobaron las referencias incorporadas.
- De 291 archivos iniciales rastreados o no ignorados solo cambiaron los seis documentos oficiales. Se conservaron 285 huellas, incluidas las fuentes, pruebas y expectativas, CMakeLists.txt, parches, informes e inventarios previos, los 59 archivos experimentales y las dos carpetas de registros de 7D.3b.
- Git diff --check finalizó correctamente con avisos de conversión futura LF/CRLF. Se conservaron rama, HEAD e índice. Sin commit ni push.

**Estado final.** Cierre documental de 7D.3b completado. La siguiente etapa queda pendiente de decisión independiente del autor.
