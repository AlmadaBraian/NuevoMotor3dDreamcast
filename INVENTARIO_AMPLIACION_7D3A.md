# Inventario e integridad — ampliación 7D.3a

## Estado inicial registrado

- Workspace: `C:\DreamSDK2025\DreamSDK\home\54117\Interfaz_grafica_windows`
- Rama: `Interfaz_grafica`
- HEAD: `4f8f43faa009b13eedce9dc003920d32b051b49f`
- Índice: vacío antes del trabajo y al cierre.
- Estado previo legítimo: seis documentos rastreados modificados (`README.md`, `docs/ARCHITECTURE.md`, `docs/PROJECT_FORMAT.md`, `docs/ROADMAP.md`, `docs/SCENE_MODEL.md`, `docs/TECHNICAL_DECISIONS.md`), entregables de 7D.2/7D.3a no rastreados y carpeta de copias de referencia. Se preservaron.
- No se hicieron commit, push, checkout, reset, stash ni cambios globales de Git.

## Integridad del trabajo previo

El manifiesto previo `experiments/7D3a_geometry/INVENTARIO_ARCHIVOS_7D3A.csv` registra 39 artefactos de esa entrega y `BASELINE_SHA256_7D3A.csv` 150 archivos anteriores protegidos. Al cierre, los 150 existen: **0 faltantes y 0 discrepancias no autorizadas**. Siete archivos fuente/configuración del banco ya estaban modificados en 7D.3a; su hash sigue coincidiendo con el inventario de esa entrega. La única edición al banco previo en esta ampliación fue la instrucción de reproducción indicada abajo.

| Archivo previo | Bytes | SHA-256 | Verificación |
|---|---:|---|---|
| `INFORME_ETAPA7D3A.md` | 31.643 | `93146b7d27c811043ec5c325b1efc46518583287a37b124389baa830f22f552e` | Igual al manifiesto previo |
| `MATRIZ_ALGORITMOS_7D3A.md` | 12.165 | `f8a17d1c2ca333b22f7ea00ec16c4e0c73e9654ec8d09ce37b6bb8529db3d50f` | Igual al manifiesto previo |
| `RESULTADOS_GEOMETRIA_7D3A.csv` | 462.541 | `f559b1eae4bea532d3c9fefdbde367915ef07eeacf9ef7f8280a17a47802626a` | 1.417 líneas; no sobrescrito |
| `BENCHMARK_GEOMETRIA_7D3A.csv` | 67.635 | `f8c206ede5b06b75d6bd9fa4e1cb9ebd5c41817e8191e3c6a7acbb6fc7d1119a` | 362 líneas; no sobrescrito |
| `INVENTARIO_7D3A.md` | 2.452 | `fce464c7c6b2a9f3ca88e605d68a2035d77de10ab47a2aeadcea5f0d3c7f761a` | No sobrescrito |
| `experiments/7D3a_geometry/PRUEBAS_EXISTENTES_7D3A.md` | 807 | `70c918babb8f406b89b2721406f8ad89673d8f7c9c0f1a75e5ecb173577641bf` | No sobrescrito |

Las seis copias de `COPIAS_REFERENCIA_CHATGPT_7D3A_2026-12-21/` coinciden por SHA-256 con los seis documentos del workspace. El banco `README_EXPERIMENTO.md` cambió de 4.729 B / `497aeb8fa6a4c6c0c7c61b4c25df4e159e4560d7f4c72826952fdd8ee21734f` a 7.032 B / `29d60d29af3ca40ac57ad067a56a5a124302a805333613a82fcdf26d5229b18d`, únicamente para agregar reproducción de la ampliación.

## Archivos principales nuevos

| Ruta | Bytes | SHA-256 |
|---|---:|---|
| `INFORME_AMPLIACION_7D3A.md` | 27.967 | `725aefbc5ee3e37e4a6a17493de3c4b711c3928b3414c4653deeec2e31c9ab88` |
| `MATRIZ_AMPLIACION_7D3A.md` | 11.940 | `c2485ba582c875f29447bf3f51a7f9a56e2dbc39b1dbca9569934e4f1baec954` |
| `RESULTADOS_AMPLIACION_7D3A.csv` | 42.974 | `91c9af64005dbba9be2c0e622779cb20d91ed176888991f6948b3569ec1b9353` |
| `BENCHMARK_AMPLIACION_7D3A.csv` | 61.113 | `32cb0aca7f7f5f201317cff73ca17ea428de1df748187dd670af013a89cc79d8` |
| `PRUEBAS_AMPLIACION_7D3A.md` | 4.615 | `9b66cbd165ead47683e84dee738fca587eae9ff725b9209e6f6962f3a2e28c18` |
| `RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv` | 294.710 | `6a217040ca5334a4d65f9d033e46716f936428b6922f48b8850ab20751823cd6` |

El inventario excluye su propio tamaño/hash para evitar una referencia recursiva. Los otros archivos experimentales y datos quedan enumerados abajo.

## Banco, entradas y datos nuevos

| Ruta | Bytes | SHA-256 |
|---|---:|---|
| `experiments/7D3a_geometry/ampliacion/CMakeLists.txt` | 1.564 | `fbc61480cabf5102f09ba01abf7ce741f38da867f654990f6cf0ca4e9f92d0b5` |
| `experiments/7D3a_geometry/ampliacion/benchmark_adapter.py` | 5.021 | `2dd588a2546c4e1d90e9ea3171fdd7e18130801444ac3ff3e1ade4ca1e19c41c` |
| `experiments/7D3a_geometry/ampliacion/benchmark_ampliacion.py` | 4.559 | `d97f9e716caa9ccf2df051f77afb573ed76a08c203586dc065bae0e9b332a32b` |
| `experiments/7D3a_geometry/ampliacion/component_probe.cpp` | 10.187 | `a02a8fac1d3adc3d35c6bbedd56544160a5231cbf9b6fcf09b147e036636f525` |
| `experiments/7D3a_geometry/ampliacion/transform_probe.cpp` | 4.328 | `ba0a1a6ad9e6706ee25be1399aa34eef853254a5c435681390760056ece92674` |
| `experiments/7D3a_geometry/ampliacion/cases.py` | 17.880 | `0491d8bc7d76ffe3daa0a7ed1d35090659174c293cf4c7777338b996f613f4de` |
| `experiments/7D3a_geometry/ampliacion/oracle.py` | 7.785 | `807ac910d5d9f4c97278106e20bf0c4af1e4eeb29337019905f9cb8c27fb2e93` |
| `experiments/7D3a_geometry/ampliacion/run_ampliacion.py` | 11.705 | `abfa1405ad5d1d7194175c5436a0342311dd80d066a6a08f21ea690beb7551cc` |
| `experiments/7D3a_geometry/ampliacion/run_native.py` | 15.050 | `48dfa7d9b8c5ca384f49ef4045205228b9c5423a05493d7e04e2dceaf5835857` |
| `experiments/7D3a_geometry/ampliacion/run_transform.py` | 2.520 | `035efaa4a737019380b955d533a1343bb1892d5c24d892a7649e7b6d65ff8c28` |
| `experiments/7D3a_geometry/ampliacion/benchmark_ampliacion.py` | 4.559 | `d97f9e716caa9ccf2df051f77afb573ed76a08c203586dc065bae0e9b332a32b` |
| `experiments/7D3a_geometry/ampliacion/data/ENTRADAS_AMPLIACION_7D3A.json` | 43.890 | `7f8abebdd364e55c531f93419deeb3f4e4504ddd8ac9275e18a58bef8da94886` |
| `experiments/7D3a_geometry/ampliacion/data/ORACULOS_ESPERADOS_AMPLIACION_7D3A.json` | 13.530 | `afb225b108d77aac8a4a091237bcd255cc1aafa301411ceee368158e5e66482d` |
| `experiments/7D3a_geometry/ampliacion/data/OBSERVACIONES_BACKENDS_AMPLIACION_7D3A.jsonl` | 134.648 | `0c48e36d23d859e31a5218d96909d5013869d3c62abe450a48c93f0b735a373f` |
| `experiments/7D3a_geometry/ampliacion/data/OBSERVACIONES_ORACULO_AMPLIACION_7D3A.json` | 43.095 | `275f3b25e862ca7a2341f2824d9dcfe39ab1abc9241ba0a665780af49a76a281` |
| `experiments/7D3a_geometry/ampliacion/data/RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv` | 294.710 | `6a217040ca5334a4d65f9d033e46716f936428b6922f48b8850ab20751823cd6` |
| `experiments/7D3a_geometry/ampliacion/data/RESUMEN_SUPERFICIES_INDEPENDIENTES.json` | 739 | `d1cdd7026dcc442677e462768ec9f2d06b081907a5d2215dd56e41b6a5ffd448` |
| `experiments/7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv` | 3.337 | `c33cc6ee869970e4ed184acd6b1aee11fe3ce84a875dbf6b93b1e455c94bf0aa` |
| `experiments/7D3a_geometry/README_EXPERIMENTO.md` | 7.032 | `29d60d29af3ca40ac57ad067a56a5a124302a805333613a82fcdf26d5229b18d` |

## Archivos productivos protegidos

Las huellas actuales coinciden con el manifiesto inicial de 7D.3a; no se modificaron. Se muestran los archivos directamente inspeccionados y el CMake principal.

| Ruta | Bytes | SHA-256 |
|---|---:|---|
| `CMakeLists.txt` | 6.113 | `9ca9589f98ea28ffbea664f3d9fe11a2dcebcda8767f4c15a9af01b39c950c95` |
| `src/scene/Scene.cpp` | 2.562 | `d4088bb1301145dd7331f60af2c71e879c65ae892495b7963935238bdaee2872` |
| `src/scene/Scene.h` | 2.087 | `ae32c2b49c940770101e89d4433d27de4036172b9131fdfec108e7f851a064ac` |
| `src/scene/Spatial.cpp` | 6.486 | `b162cd0a71b7dd7e3348507b296da663d4c4d272c75ce6e05095f9a33a4e93b2` |

Los otros 146 elementos de los manifiestos protegidos previos también se verificaron; no hay cambios en pruebas/expectativas, proyectos, catálogos, escenas o distribuciones portables.

## Estado Git y limpieza

- Rama final: `Interfaz_grafica`; HEAD final: `4f8f43faa009b13eedce9dc003920d32b051b49f`.
- `git diff --cached --name-status`: vacío; índice sin cambios.
- `git diff --check`: sin errores. Git emitió solo avisos CRLF ya asociados a seis documentos rastreados preexistentes.
- Se conservan los seis documentos modificados legítimamente antes de la ampliación y los entregables previos no rastreados. Nuevos archivos raíz: informe, matriz, resultados, benchmark, inventario, pruebas y CSV suplementario de backend.
- Las descargas de dependencias y los directorios de build experimentales se retiraron después de medir. Código, casos, datos y scripts permanecen; `fetch_dependencies.ps1` más `dependencies.lock.json` permiten recuperar fuentes fijadas sin instalación global.
- Se verificó que no se crearon commits ni se alteró la rama.
