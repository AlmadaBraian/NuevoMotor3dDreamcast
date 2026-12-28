# Reproducción de V.3

Usar PowerShell desde la raíz, el mismo kit de [V.2](PRUEBAS_7D3C_V2.md), Boost 1.93.0 ya disponible, Python 3.13 y el ejecutable racional de III.1. Conservar build/V2/OFF como referencia compilada sobre 33a219c. Los comandos usan un destino nuevo. La compilación limpia puede hacerse en otra copia local con el parche aplicado.

```powershell
$env:PATH="C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\mingw1510_64\bin;C:\Qt\6.12.1\mingw_64\bin;$env:PATH"
$env:CMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
$dest='build/repeticionV3'
foreach($n in 1,2){
  Get-Content resultados7D3C_V2/final/OFF_edge_$n.log -First 1 | build/V2/OFF/grid_general_test.exe probe
}
foreach($m in 'OFF','ON'){
  cmake -S . -B build/V3/$m -G Ninja -DCMAKE_BUILD_TYPE=Release "-DEN_BUILD_EDITOR:BOOL=$m" "-DEN_GRID_BOOST_ARCHIVE=$PWD/build/III/boost_1_93_0.zip"
  cmake --build build/V3/$m -j 2
}
python -B -X utf8 tests/verify_v3.py $dest
python -B tests/contact_v3.py $dest
python -B tests/benchmark_v3.py $dest "$dest/comparacion.csv"
ctest --test-dir build/V3/ON -C Release -R '^(grid_|spatial$|scene$)' -j 1 -V --no-tests=error
```

El ejecutor redirige en memoria las rutas de los bancos de V.2. La opción geometry tras el destino repite solo el bloque geométrico, incluido CTest OFF. La opción measure ejecuta las tres series oblicuas. Usar siempre rutas vacías. Los CSV de tiempos dependen del entorno.

## Lectura de resultados7D3C_V3

- before1 y before2 reproducen los bloqueos anteriores. Los archivos *_build.log incluyen el intento con la variable literal $m, la reconfiguración y las recompilaciones. Las cabeceras Vulkan opcionales no estaban disponibles. Se comprobaron las cachés Release OFF y ON.
- final, regression y contactos de la raíz son preliminares. verified incorpora las igualdades de seno y coseno. **release** contiene el último contraste de las cuatro diagonales, 30°, las 51 combinaciones y la repetición de V y V.1. Los CSV de cada modalidad permiten separar aciertos de incertidumbre y casos no soportados. La salida de objdump se reduce a formato y DLL. Se normalizaron finales de línea y espacios de los registros.
- ON_ctest.log contiene la sesión completa con editor. Durante las pruebas históricas se recompiló el adaptador geométrico antes de que comenzaran las pruebas grid. Los ejecutables de editor no enlazan en_grid. Los tiempos de esa sesión incluyen actividad concurrente. release/ON_focus.log repite las diez pruebas de escena, espacio y cuadrícula sin recompilación. El caso symlink de process_integrity se omitió con código 1314.
- measure1 a measure3 se ejecutaron secuencialmente después de CTest con los binarios finales. edges.csv incluye arranque, E/S, generación e inspección de 32 sondas por proceso. Las filas no equivalen a 32 mediciones independientes. Las cargas cardinales no pasan por el nuevo predicado oblicuo. Se conserva su referencia previa sin atribuirle una medición nueva.

## Integridad

El parche se aplica sobre la base indicada en el inventario. Para comprobar sin escribir el índice real, usar `git apply --check --cached cambios_7D3C_V3.diff` con índice en esa base. El inventario enumera bytes locales LF, incluido el parche y excluido el propio inventario. Validar antes de cualquier conversión de finales de línea.

```powershell
Get-Content INVENTARIO_7D3C_V3.md | ForEach-Object {
  if($_ -match '^\| (\S+) \| (\d+) \| ([a-f0-9]{64}) \|$'){
    $path=$Matches[1]
    if((Get-Item $path).Length -ne [long]$Matches[2] -or (Get-FileHash $path).Hash -ne $Matches[3]){throw $path}
  }
}
```
