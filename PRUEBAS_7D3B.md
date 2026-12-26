# Pruebas y reproducción de 7D.3b

## Verificación correctiva en Release

Se mantuvieron intactos GridTest.cpp y GridContractsTest.cpp. La [nueva suite](tests/GridReviewTest.cpp) registra todos los resultados sin interrumpirse ante el primer fallo. Los tres primeros casos admiten que una operación no entregue un valor si no puede conservar información. También se prueban vecinos representables, equivalencia angular exacta, evidencia completa e incierta, estados sin valor, ejecución en curso, empates, contacto regional y una vista vacía estructuralmente coherente sin comprobación de alcance.

| Corrida | Resultado | Tiempo | Registro |
|---|---|---:|---|
| Antes de corregir, sin editor | 2/3. Ambas originales pasaron y las siete sondas fallaron | 0,06 s | [CTest](resultados_revision_7D3B/antes_ctest.log) |
| Después, sin editor | 3/3 | 0,06 s | [CTest](resultados_revision_7D3B/neutral_ctest.log) |
| Después, con editor | 3/3 | 0,14 s | [CTest](resultados_revision_7D3B/editor_ctest.log) |

Las [17 regresiones Release](resultados_revision_7D3B/regresiones.log) pasaron en 152,81 s con import_model en 1,93 s y timeout de 45 s. P-174 sigue abierto. La [revisión](INFORME_REVISION_CORRECTIVA_7D3B.md) detalla los resultados. Los comandos de reproducción de abajo usan los mismos directorios de compilación. Para la comparación previa usar una copia de trabajo inicial de 7D.3b con el registro de grid_review de CMake y la [versión inicial del test](resultados_revision_7D3B/GridReviewTest_antes.cpp.txt) como tests/GridReviewTest.cpp. La suite actual añade controles que requieren los tipos nuevos. El [directorio de evidencia](resultados_revision_7D3B/) conserva los registros de compilación de ambas fases.

## Resultados iniciales Release en Windows

| Configuración | Resultado de CTest | Tiempo real | Registro |
|---|---|---:|---|
| Nuevas, sin editor, primera ejecución | 2/2 | 0,11 s | [Registro](resultados7D3B/neutral_ctest.log) |
| Nuevas, sin editor, controles ampliados | 2/2 | 0,04 s | [Registro](resultados7D3B/neutral_final_ctest.log) |
| Nuevas, compilación final con editor | 2/2 | 0,05 s | [Registro](resultados7D3B/release_grid.log) |
| Regresiones, primera ejecución con en_grid | 17/17 | 194,22 s | [Salida](resultados7D3B/regression.log) y [detalle](resultados7D3B/regression_detail.log) |
| Regresiones, configuración final | 17/17 | 158,10 s | [Salida](resultados7D3B/regression_final.log) y [detalle](resultados7D3B/regression_final_detail.log) |

Se mantuvieron las 17 suites anteriores y sus expectativas. En las dos corridas oficiales de CTest, import_model pasó en 3,22 y 2,08 s respectivamente con [timeout de 45 s](resultados7D3B/ctest_registration.txt). P-174 no se reprodujo y sigue abierto. El antecedente de 253,29 s pertenece a 7D.3a. No se contabilizan ejecuciones directas como aprobación CTest.

## Qué demuestran las pruebas

- [GridTest.cpp](tests/GridTest.cpp) contrasta valores iniciales, modos, versiones, personalización independiente, insuficiencia de campos, parámetros inválidos y separación de preferencias. Comprueba ejes exactos, 45°, ángulos equivalentes y próximos, piso negativo, vecinos representables, no finitos, límites de int64, pérdida del medio paso, desbordamiento y origen grande. La clave discrimina proyecto, escena, superficie, índice y parámetros canónicos.
- [GridContractsTest.cpp](tests/GridContractsTest.cpp) usa una casilla nominal de 1 m² con 0,75 m² de apoyo, componentes de 0,50 y 0,25 m², y 0,375 m² restringidos. La fracción restringida es 0,5. Se comprueba el mínimo inclusivo, el requisito de área positiva incluso al 0 %, el centro único y la diferencia entre altura y apoyo. Se rechazan áreas y componentes contradictorios. Las expectativas se fijan con constantes, sin llamar a un motor geométrico.
- El doble solo declara área. Se controlan ocho operaciones no disponibles, respuesta de tipo incorrecto, excepción, entrada inválida, cancelación antes y durante la llamada, evidencia parcial y cadena causal. Se comprueban retiro de configuración, referencias y orden por superficie e índices, duplicados, empates, marcas de ejecución y publicación, rechazo de datos sintéticos para producto y continuación incoherente.
- Las pruebas ejercitan estructuras aisladas. No hay ruta de escritura de documentos en en_grid. No se demuestra migración, continuidad persistente ni aplicación real del editor. Las [pruebas diferidas](MATRIZ_TRAZABILIDAD_7D3B.md) corresponden a 7D.3c–f, 7D.4 y 7D.5.

## Reproducción

Desde la raíz en PowerShell, con Qt 6.12.1 MinGW de 64 bits, GCC 15.1.0, Ninja y CMake de Qt. Utilizar directorios de compilación independientes. El PATH de las ejecuciones fue local al proceso. Para conservar la evidencia anterior, usar un directorio nuevo para las mediciones.

```powershell
$env:Path = 'C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Windows\System32;C:\Windows'
cmake -S . -B build/stage7D3b -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build/stage7D3b -j 4
ctest --test-dir build/stage7D3b -C Release --output-on-failure -R '^grid_' -V
ctest --test-dir build/stage7D3b -C Release --output-on-failure -E '^grid_'
cmake -S . -B build/grid7D3b -G Ninja -DCMAKE_BUILD_TYPE=Release -DEN_BUILD_EDITOR=OFF
cmake --build build/grid7D3b -j 3 --target grid_test grid_contracts_test grid_bench grid_review_test
ctest --test-dir build/grid7D3b -C Release -R '^grid_' -V
```

Los registros de [configuración](resultados7D3B/config.log), [compilación base](resultados7D3B/base_build.log), [biblioteca](resultados7D3B/grid_build.log), [compilación final](resultados7D3B/release_final_build.log), [configuración sin editor](resultados7D3B/neutral_config.log) y [compilación neutral final](resultados7D3B/neutral_final_build.log) conservan la secuencia incremental. CMake informó ausencia de WrapVulkanHeaders al configurar Qt. La compilación finalizó correctamente.

## Medición de registros sintéticos

Windows x64, AMD Ryzen 5 1600X, seis núcleos y doce procesadores lógicos. Release con GCC 15.1.0, `-O3 -DNDEBUG`. [GridBench.cpp](tests/GridBench.cpp) lanza una carga por proceso. El reloj steady_clock mide reserva y construcción de un vector por superficie y después un recorrido con suma comprobada. No se incluyen arranque ni salida. Se usaron identificadores cortos, campos parciales y vectores internos vacíos. [Datos brutos](resultados7D3B/mediciones.csv).

| Registros | Construcción µs | Recorrido µs | Capacidad B | Residente final B | Pico B |
|---:|---:|---:|---:|---:|---:|
| 100 | 23,9 | 0,1 | 49.600 | 3.440.640 | 3.444.736 |
| 1.000 | 211,4 | 1,5 | 496.000 | 3.887.104 | 3.891.200 |
| 10.000 | 1.750,9 | 355,7 | 4.960.000 | 8.347.648 | 8.351.744 |
| 100.000 | 17.489,5 | 2.463,4 | 49.600.000 | 52.998.144 | 53.002.240 |

Medianas de tres procesos por tamaño. La capacidad estable equivale a 496 bytes por registro en esta compilación. El conjunto residente al finalizar el recorrido mantiene vivo el vector. GetProcessMemoryInfo mide todo el proceso, incluido su pico, sin aislar temporales por operación. Las cadenas largas, áreas por componente y diagnósticos pueden requerir memoria adicional. Las duraciones más pequeñas son sensibles a la resolución del reloj. No se establecen límites ni presupuestos y no se mide generación geométrica o Dreamcast.

```powershell
New-Item -ItemType Directory -Path build/repeticion7D3b
$env:Path = 'C:\Qt\Tools\mingw1510_64\bin;C:\Windows\System32;C:\Windows'
'repeat,n,build_us,scan_us,capacity_bytes,ws_before,ws_after,peak_ws,checksum' | Set-Content -Encoding ascii build/repeticion7D3b/mediciones.csv
foreach ($n in 100,1000,10000,100000) {
    foreach ($rep in 1..3) {
        $row = & build/grid7D3b/grid_bench.exe $n
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
        "$rep,$row" | Add-Content -Encoding ascii build/repeticion7D3b/mediciones.csv
    }
}
```
