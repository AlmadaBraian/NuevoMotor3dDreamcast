# Reproducción de 7D.3c-II

Windows 10 19045 x64, Python 3.13.0, [MinGW GCC](resultados7D3C_II_final/compiler.log), [CMake](resultados7D3C_II_pre/cmake.log) y [Ninja](resultados7D3C_II_pre/ninja.log). Release, C++17 como mínimo. Con editor se configura Qt 6.12.1. Solo se compilan objetivos neutrales y sus dependencias.

Antes de las modificaciones, desde la raíz de la referencia 4d21e561a0afe1ed9e93b3cd624a78a44a0e7632, ejecutar en PowerShell con nombres nuevos y directorios de compilación libres.

~~~powershell
python -X utf8 experiments/7D3c_I_baseline/run.py replica_II_pre
python -X utf8 experiments/7D3c_I_baseline/evaluate.py replica_II_pre replica_II_pre/baseline.csv
python -c "from pathlib import Path as P; assert P('replica_II_pre/baseline.csv').read_text('utf8').splitlines()==P('RESULTADOS_BASELINE_7D3C_I.csv').read_text('utf8').splitlines()"
~~~

La [reproducción anterior](resultados7D3C_II_pre/baseline.csv) coincide línea por línea con I. Los [comandos](resultados7D3C_II_pre/commands.log) registran entorno, compilaciones y códigos de salida.

Sobre la entrega local de II, sin cambiar los bancos históricos, ejecutar desde la raíz con Python sin optimización de aserciones.

~~~powershell
python -X utf8 tests/run_precision.py replica_II_final
~~~

El [ejecutor](tests/run_precision.py) crea dos árboles nuevos bajo build y conserva el comando al principio de cada registro. El directorio de salida de la corrida final local es [resultados7D3C_II_final](resultados7D3C_II_final). El ejecutable independiente de cada configuración debe producir la misma salida. Se comparan los centros en dos términos mediante Fraction del origen binario más el desplazamiento exacto y los ángulos mediante resto racional positivo. El script comprueba los ocho X analíticos del CSV original y exige que el noveno conserve incertidumbre. También contrasta sobre la configuración con editor 2000 divisiones cardinales de entradas binarias generadas con semilla 146 contra piso racional ilimitado, incluidos valores fuera de int64.

| Corrida | Sin editor | Con editor |
|---|---|---|
| Antes | [3/3](resultados7D3C_II_pre/neutral_ctest.log) | [3/3](resultados7D3C_II_pre/editor_ctest.log) |
| Primer intento | [4/6](resultados7D3C_II_1/neutral_ctest.log) | El ejecutor se detuvo antes de configurarlo |
| Resolución complementaria y diagnóstico corregido | [6/6](resultados7D3C_II_2/neutral_ctest.log) | [6/6](resultados7D3C_II_2/editor_ctest.log) |
| Cotas del plano | [6/6](resultados7D3C_II/neutral_ctest.log) | [6/6](resultados7D3C_II/editor_ctest.log) |
| Final | [6/6 en 0,46 s](resultados7D3C_II_final/neutral_ctest.log) | [6/6 en 0,13 s](resultados7D3C_II_final/editor_ctest.log) |

En el primer intento grid_foundations detectó que la vía de un solo double ya no rechazaba −10⁻²⁰°. Se conservó su expectativa y se separó resolvePrecise. grid_precision detectó que una suma posterior ocultaba la incertidumbre de la rotación. La corrección preserva la primera incertidumbre frente a pérdidas aritméticas posteriores. Se conservan los registros de todas las corridas. Los intentos intermedios corresponden a estados locales transitorios sin commits propios.

En cada ejecución final se verificaron grid_foundations, grid_contracts, grid_review (incluidas H01–H07), grid_precision, scene y spatial. Las dos últimas constituyen las regresiones focales por reutilización de en_scene. Los registros de [compilación neutral](resultados7D3C_II_final/neutral_build.log) y [con editor](resultados7D3C_II_final/editor_build.log) identifican los destinos. No se ejecutaron UI, import_model ni las 17 regresiones integrales de V. P-174 abierto, timeout de 45 s. CMake informó ausencia de WrapVulkanHeaders sin impedir la configuración. Los cuatro registros editor_config.log conservan los espacios finales emitidos por CMake en ese aviso. No se midió rendimiento.
