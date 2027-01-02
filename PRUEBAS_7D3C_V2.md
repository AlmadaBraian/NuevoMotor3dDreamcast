# Ejecución de V.2

Desde la raíz en PowerShell, con MinGW 15.1 x64, CMake, Ninja, Qt 6.12.1 y Python 3.13 en PATH, CMAKE_PREFIX_PATH apuntando al kit Qt MinGW, archivo Boost de IV ya verificado y el ejecutable racional de [III.1](INFORME_ETAPA7D3C_III_1.md) en build/III1. Usar un destino de resultados nuevo en cada repetición. El banco antiguo usa rutas de build fijas. No sobrescribir archivos históricos.

```powershell
$dest = 'build/repeticionV2'
foreach ($mode in 'OFF','ON') {
  cmake -S . -B build/V2/$mode -G Ninja -DCMAKE_BUILD_TYPE=Release -DEN_BUILD_EDITOR=$mode "-DEN_GRID_BOOST_ARCHIVE=$PWD/build/III/boost_1_93_0.zip"
  cmake --build build/V2/$mode
}
ctest --test-dir build/V2/ON -C Release -j 1 -V --no-tests=error
python -B tests/replay_v2.py $dest/regression OFF ON
python -B tests/verify_v2.py $dest/final OFF ON
python -B tests/limits_v2.py $dest/final
python -B tests/bench_v2.py $dest/measure
python -B tests/bench_7d3c.py build/V2 $dest/measure/cardinal.csv
```

replay_v2 ejecuta también CTest OFF. Los registros en [resultados7D3C_V2](resultados7D3C_V2/) conservan la configuración inicial y recompilaciones Release. Para conservar el contenido textual con diff legible se normalizaron saltos y espacios de fin de línea y se extrajeron formato y DLL de objdump. Las listas de importación de grid_generation_test no muestran Qt ni OpenGL. CMake avisó de cabeceras opcionales Vulkan ausentes.

| Registro | Observación |
|---|---|
| before | Antes de editar, 3 pruebas focales y recorrido anterior con bloqueos oblicuos |
| trial | 36 correctos, seis discrepancias por falta de claves al agotar el presupuesto aritmético y tres indeterminados |
| second | 45 correctos y seis indeterminados. Se redujo el crecimiento del testigo en coeficientes próximos a cero |
| third | 51 correctos tras aislar traslación y tratar esquinas fijas y simetría a 45° |
| ON_ctest.log | Falló spatial por proximidad. Se restringió la excepción de corredor |
| OFF_ctest.log | Falló grid_general por faltar una cota singleton de altura constante. Se restituyó junto al valor exacto |
| regression/after/OFF_ctest.log | 10/10 en 0,27 s |
| ON_final_ctest.log | 25/25 en 203,92 s, incluidas 17 históricas. sketch 5,51 s e import_model 1,95 s. Se conservan antecedentes intermitentes y timeout de import_model de 45 s |
| regression/after | Por modalidad, el recorrido de compatibilidad de V mantiene 512 correctos, 111 no soportados y cinco indeterminados de 628, igual que antes. Incluye entradas rechazadas, giros por la vía antigua, límites de recursos, rango y cancelación. Sin resultados incorrectos observados |
| regression | V.1 conserva políticas, ocho sondas sintéticas y 35 consultas libres. Los bancos anteriores siguen siendo referencias de alcance limitado |
| final | 51/51 por modalidad en OFF.csv y ON.csv. Los cuatro edge independientes documentan bloqueo parcial, fuera de ese recuento |
| measure | Mediciones finales. oblique.csv y bench.log en la raíz de resultados son preliminares |

verify_v2 construye por separado las funciones trigonométricas con Decimal, convierte a Fraction y reutiliza la descomposición vertical de 7D.3a. Compara claves en un halo, clases, recuentos, propietarios y contención de áreas y alturas en las cotas. No inspecciona individualmente todos los descartes. La equivalencia entre fracción unitaria y cobertura completa se usa solo en esos ejemplos sin contacto excluido de área nula. GridGeneralTest comprueba aparte el contraejemplo con hueco. El banco de cargas mide ejecución, sin oráculo masivo. No se ha evaluado exhaustivamente el espacio de contactos exactos ni la portabilidad del entorno aritmético.
