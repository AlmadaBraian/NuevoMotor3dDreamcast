# 7D.3c-I · Pruebas y reproducción en Windows Release

## Entorno y ejecución

Windows 10 19045, MinGW-w64 GCC 15.1.0 x86_64 POSIX SEH, CMake 3.30.5, Ninja 1.12.1, Qt 6.12.1 para la configuración con editor, Python 3.13.0. CMakeLists.txt exige C++17 para en_grid. Las líneas reales de Ninja usan el estándar predeterminado del compilador con `-O3 -DNDEBUG -Wall -Wextra -Wpedantic`. Las dos sondas independientes se compilaron con `-std=c++17 -O3 -DNDEBUG -ffp-contract=off`. No se encontraron presets en la raíz. No se modificaron flags ni expectativas del proyecto.

Comandos de esta entrega desde la raíz del repositorio en PowerShell. No repetir sobre directorios existentes. Para una nueva corrida usar los [comandos con nombres alternativos](experiments/7D3c_I_baseline/README.md).

```powershell
python -X utf8 experiments/7D3c_I_baseline/run.py
python -X utf8 experiments/7D3c_I_baseline/evaluate.py resultados7D3C_I RESULTADOS_BASELINE_7D3C_I.csv
```

[run.py](experiments/7D3c_I_baseline/run.py) fija PATH solo para su proceso y los hijos. [commands.log](resultados7D3C_I/commands.log) registra el PATH, las líneas de compilación, configuración y CTest y los códigos de salida. Los logs de compilación independiente sin mensajes están vacíos y tienen retorno cero. [evaluate.py](experiments/7D3c_I_baseline/evaluate.py) registra 188 filas de evidencia en el [CSV](RESULTADOS_BASELINE_7D3C_I.csv). Los grupos no tienen un denominador de éxito común.

| Configuración | Configurar | Compilar | CTest focal | Antecedente 7D.3b | Actual |
|---|---|---|---|---|---|
| Sin editor | [CMake](resultados7D3C_I/neutral_config.log) | [Ninja](resultados7D3C_I/neutral_build.log) | [Detalle](resultados7D3C_I/neutral_ctest.log) | 3/3 en 0,06 s | 3/3 en 0,05 s |
| Con editor | [CMake](resultados7D3C_I/editor_config.log) | [Ninja](resultados7D3C_I/editor_build.log) | [Detalle](resultados7D3C_I/editor_ctest.log) | 3/3 en 0,14 s | 3/3 en 0,05 s |

Se construyeron solo grid_test, grid_contracts_test y grid_review_test con sus dependencias. Las líneas de compilación y enlace de estos destinos son independientes de Qt y OpenGL. Con editor CMake informó ausencia de WrapVulkanHeaders y completó la configuración. No se ejecutó el editor ni una interfaz táctica. Las 17 regresiones quedan para V. El [último antecedente](resultados_revision_7D3B/regresiones.log) fue 17/17 en 152,81 s con import_model en 1,93 s. No se reprodujo esa corrida aquí. Timeout oficial de 45 s y P-174 abierto.

## CB02

[centers.cpp](experiments/7D3c_I_baseline/centers.cpp) llama a resolve y center con lado 1, giro 0°, Z de origen 0, i de −10 a 9, j = 0, política mínima 0,75. Imprime max_digits10 para recuperar cada double. El [registro](resultados7D3C_I/centers.log) conserva la salida. El campo entrada del CSV identifica la etiqueta de origen o ángulo. valor_binario_exacto expresa el racional del valor efectivamente recibido. Por ejemplo, 0,1 se almacenó como 3602879701896397/36028797018963968. El oráculo independiente suma i + 1/2 a ese racional y usa Z = 1/2. Compara ambas coordenadas devueltas como fracciones exactas. La causa de un rechazo se infiere de la aritmética y las guardas inspeccionadas, pues la API devuelve un opcional vacío.

| X en m | Histórico de 20 | Actual con valor | Coincidencia racional | Sin valor |
|---:|---:|---:|---:|---:|
| 0 | 20 | 20 | 20 | 0 |
| 0,1 | 0 | 0 | 0 | 20 |
| 0,25 | 20 | 20 | 20 | 0 |
| 0,5 | 20 | 20 | 20 | 0 |
| 1,1 | 8 | 8 | 8 | 12 |
| 10,1 | 16 | 16 | 16 | 4 |

Los 36 rechazos corresponden a sumas X sin representación exacta en un double. No son aciertos de cálculo ni entradas inválidas. No se detectaron valores devueltos incorrectos en los 84 restantes. Para ángulos se compara módulo 360 racional. De 12 casos, nueve dieron el valor exacto, incluidos los cardinales y equivalencias 360, −90, −360 y −1 con 359. −0,1° y −10,1° repitieron el rechazo histórico. El vecino de −1 hacia cero tampoco obtuvo contexto y se mantuvo distinguible de −1. No se resolvió la limitación.

## Protecciones de la revisión correctiva

Se inspeccionaron manualmente los datos y condiciones de [GridReviewTest.cpp](tests/GridReviewTest.cpp) y los dos registros CTest. Las 25 comprobaciones de la suite pasaron en cada configuración. Las primeras siete generan 14 filas en el CSV. Las seis filas CTest informan por separado las tres suites por configuración. Un PASS protector puede exigir ausencia de valor. H01–H07 aquí son etiquetas locales distintas de H01–H04 de A-143.

| Sonda | Construcción y referencia | Observación en ambas configuraciones |
|---|---|---|
| H01 | X = 1, origen 2⁻⁵⁴, piso matemático 0 | U sin valor, no se devuelve índice 1. |
| H02 | Origen 2⁵¹, lado 0,75, centro esperado a 3/8 | Sin centro, evita aceptar 0,5 m. |
| H03 | −1 y nextafter(−1,0) | 359° y vecino no evaluable, sin colisión. |
| H04 | Área 1 sobre Q de área 1, centro Hole | Invalid. No prueba el contacto de frontera de AC04. |
| H05 | Área 0, Interior, sin componentes | Invalid. Sin posición apoyada. |
| H06 | Interior sobre 0,75 con componentes 0,25 y 0,5, área central omitida | Incomplete. No representa pertenencia múltiple. |
| H07 | Area recibe Location::Inside durante cancelación | Sin propiedad conocida ni evidencia parcial. Conserva diagnóstico del proveedor, error de contrato y cancelación. |

## Precisión heredada

Se compiló [transform_probe.cpp](experiments/7D3a_geometry/ampliacion/transform_probe.cpp) directamente contra [Scene.cpp](src/scene/Scene.cpp), sin usar el escritor histórico del banco. En [transform.log](resultados7D3C_I/transform.log) cada línea contiene identificador, tríos producto/double/long double por X, Y, Z y la terna regional. Las 36 filas del CSV contrastan X por método. Para comparar la columna regional se repone la traslación raíz después de la evaluación experimental. Se reutilizan las [ocho expectativas analíticas X](experiments/7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv). Long double es una referencia adicional, no una garantía de exactitud.

| Escenario | X de referencia | X de Scene | Double y regional con origen repuesto |
|---|---:|---:|---:|
| Padre +10⁸ e hijo 0,25 | 100000000,25 | 100000000 | 100000000,25 |
| Padre −10⁸ e hijo 0,25 | −99999999,75 | −100000000 | −99999999,75 |
| Padre +10⁶ e hijo 0,25 | 1000000,25 | 1000000,25 | 1000000,25 |
| Padre +10⁸ y punto local 0,25 | 100000000,25 | 100000000,25 | 100000000,25 |
| Hijo rotado bajo +10⁸ | 100000000,25 | 100000000 | 100000000,25 |
| Dos padres que se cancelan | 0,25 | 0 | 0,25 |
| Traslación grande y cancelación, ambos signos | 0,25 | 0 en ambos | 0,25 en ambos |
| Tres niveles con escala y giro | Sin oráculo exacto | 1000000,375 | Aproximadamente 1000000,375036935 |

La lectura manual contrastó el término de traslación de worldMatrix con el punto local añadido después. La composición float pierde el desplazamiento aunque ambas posiciones locales sean representables. En seis de ocho casos con referencia exacta el producto contradice X. En dos coincide. Las tres rutas experimentales coincidieron en esos ocho casos. El noveno queda como comparación sin calificación. No se midió rendimiento ni se extrajeron conclusiones para Dreamcast.
