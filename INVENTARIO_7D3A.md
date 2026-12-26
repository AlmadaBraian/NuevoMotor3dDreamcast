# Inventario e integridad — 7D.3a

## Estado Git

- Rama final: `Interfaz_grafica`
- HEAD final: `4f8f43faa009b13eedce9dc003920d32b051b49f`
- Cambios en índice: 0
- `git diff --check`: correcto
- `git apply --reverse --check cambios_cierre_7D2.diff`: correcto
- No se hizo commit, push, cambio de rama, reset ni stash.

## Baseline protegido

- Archivos preexistentes registrados: 150.
- Sin cambio de hash: 143.
- Faltantes: 0.
- Modificados dentro del banco experimental: 7 (solo los siete fuente/configuración del banco, detallados en el CSV).
- `cambios_cierre_7D2.diff`: SHA-256 preservado `703489aa25e5b0b8e4971b6aeb0b3c24eebbd495741686436e53c31bfdb18845`.
- No cambió ningún archivo productivo, proyecto, catálogo, escena o distribución del baseline.

## Pruebas

- Release, directorio `build/stage7C1`: 17/17 suites en la repetición con PATH de proceso (277.63 s). El primer arranque sin DLL en PATH falló con `0xc0000135`; no se tocó el entorno persistente.
- Los resultados geométricos y estados se conservan en los CSV principales y en los CSV por método del banco.

## Archivos principales

| Archivo | Bytes | SHA-256 |
| --- | ---: | --- |
| `INFORME_ETAPA7D3A.md` | 31643 | `93146b7d27c811043ec5c325b1efc46518583287a37b124389baa830f22f552e` |
| `MATRIZ_ALGORITMOS_7D3A.md` | 12165 | `f8a17d1c2ca333b22f7ea00ec16c4e0c73e9654ec8d09ce37b6bb8529db3d50f` |
| `RESULTADOS_GEOMETRIA_7D3A.csv` | 462541 | `f559b1eae4bea532d3c9fefdbde367915ef07eeacf9ef7f8280a17a47802626a` |
| `BENCHMARK_GEOMETRIA_7D3A.csv` | 67635 | `f8c206ede5b06b75d6bd9fa4e1cb9ebd5c41817e8191e3c6a7acbb6fc7d1119a` |
| `cambios_cierre_7D2.diff` | 8043 | `703489aa25e5b0b8e4971b6aeb0b3c24eebbd495741686436e53c31bfdb18845` |

## Inventario completo

El listado completo de 39 artefactos nuevos, preservados o modificados experimentalmente, con tamaño y hash, está en [`experiments/7D3a_geometry/INVENTARIO_ARCHIVOS_7D3A.csv`](experiments/7D3a_geometry/INVENTARIO_ARCHIVOS_7D3A.csv). El manifiesto no incluye su propio hash ni el de este resumen para evitar una referencia recursiva.

Los directorios temporales de build y las fuentes descargadas se retiraron después de verificar los resultados. `fetch_dependencies.ps1` y `dependencies.lock.json` permiten recuperarlos por versión y SHA-256; no hubo instalación global.

7D.3a queda pendiente de revisión/aprobación del autor; este inventario no declara su cierre.
