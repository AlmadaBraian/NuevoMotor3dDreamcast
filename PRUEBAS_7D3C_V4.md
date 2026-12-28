# 7D.3c-V.4 · Protocolo de verificación

Base de desarrollo `d4515ca6e2128226fed2a95d9cafc0397e3eaf44`. Trabajar sobre una copia con el parche aplicado. El estado original conserva los ejecutables de V.3 bajo build/V3 y el oráculo independiente de III.1 bajo build/III1. Para recrearlos usar los protocolos de [V.3](PRUEBAS_7D3C_V3.md) y [III.1](INFORME_ETAPA7D3C_III_1.md) sobre sus respectivas fuentes. No reutilizar destinos de resultados. Las rutas de trabajo del banco V.1 generan sondas en build/V4.

## Compilación y ejecución

PowerShell en Windows 10 x64, Ryzen 5 1600X de seis núcleos y doce procesadores lógicos. CMake 3.30.5, Ninja 1.12.1, MinGW GCC 15.1, Qt 6.12.1 y Python 3.13. C++17 Release con -O3 -DNDEBUG y opciones específicas del adaptador. Archivo Boost local de IV. No se requiere una nueva dependencia.

```powershell
$env:PATH="C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\mingw1510_64\bin;C:\Qt\6.12.1\mingw_64\bin;$env:PATH"
$env:CMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
$dest='build/repeticionV4'
New-Item -ItemType Directory -Path $dest
$line='aligned -15 100000000.25 0 2 1 1 4 0 0 0 0.375 0 0 0.375 0 1 0 0 1'
$line | build/V3/OFF/grid_general_test.exe probe
foreach($m in 'OFF','ON'){
  $b="build/V4/$m"
  cmake -S . -B $b -G Ninja -DCMAKE_BUILD_TYPE=Release "-DEN_BUILD_EDITOR:BOOL=$m" "-DEN_GRID_BOOST_ARCHIVE=$PWD/build/III/boost_1_93_0.zip"
  cmake --build $b -j 3
  g++ -std=c++17 -O3 -DNDEBUG -Isrc tests/AuthoringV4.cpp "$b/liben_grid.a" "$b/liben_scene.a" -o "$b/authoring_v4.exe"
  & "$b/authoring_v4.exe"
  g++ -std=c++17 -O3 -DNDEBUG -Isrc -Ibuild/III/boost_1_93_0 tests/ReconstructV4.cpp "$b/liben_grid.a" "$b/liben_scene.a" -o "$b/reconstruct_v4.exe"
  & "$b/reconstruct_v4.exe"
}
python -B -X utf8 tests/verify_v4.py "$dest/final"
python -B -X utf8 tests/verify_v4.py "$dest/final/continuity" --continuity
python -B -X utf8 tests/verify_v4.py "$dest/final/quarters" --quarters
ctest --test-dir build/V4/ON -C Release -j 1 -V --no-tests=error
cmake --build build/V4/OFF --target grid_generation_bench -j 2
python -B tests/dependencies_v4.py "$dest/final"
python -B tests/benchmark_v4.py "$dest/measure" "$dest/comparacion.csv"
```

El ejecutor principal incluye CTest OFF mediante replay_v2. Los ejecutores históricos se cargan en memoria con el destino de compilación redirigido. El banco cardinal se amplía de dos a tres series. Se mantienen sus expectativas. Los scripts en modo normal esperan ambos kits. Con un único argumento adicional OFF u ON se ejecuta únicamente el contraste de marcos de esa modalidad.

La opción --quarters verifica tres rotaciones relativas adicionales, −90°, 90° y 180°. El oráculo transforma los índices de cada casilla por la recurrencia (i,j) → (j,−i−1), sin funciones trigonométricas. Aporta 126 comparaciones por configuración. Tras añadir esta opción se repitieron las rutas de 42 y 24 comparaciones y se comprobaron sus registros y CSV byte a byte con los de la ejecución final.

## Qué comprobar

1. La sonda aligned usa origen 100000000,25 y giro −15°. El hijo tiene escala XZ (2,3), traslación 0,25 y giro Y de 15°. El padre aporta 100000000. Se obtienen tres celdas de 3/4 y altura cero. En la base, before.log registra diez candidatos sin certificar. La versión final figura en final/OFF_relative.log y su equivalente ON.
2. El oráculo de 7D.3a usa Fraction y bandas verticales sobre geometría escalada sin trigonometría. Se contrastan claves vivas, recuentos, clase de centro, área, altura, cobertura completa, propietarios y áreas individuales. Las entradas tienen una envolvente con halo en los índices i de −1 a 2 y j de −1 a 3. Se comparan 7 figuras por 3 políticas y 2 representaciones. El banco adicional usa 4 figuras por 3 políticas y 2 representaciones. Las áreas se ordenan sin asignar identidad a cada componente.
3. GridGeneralTest inspecciona decisiones de descarte que la capa dispersa omite. Comprueba los vecinos binarios de cada mínimo inclusivo y el presupuesto de bandas cero. GridGenerationTest incluye pinch y seam. ReconstructV4 vuelve a construir el recorte desde la misma preparación y certifica dos propietarios en la unión neutral. AuthoringV4 compara validación local, mundial y generación. Las anchuras de prueba son cero, una ULP y 1/8.
4. final/final contiene las 51 combinaciones por configuración del oráculo de V.2. Las sondas de ángulos especiales y edge se registran aparte. final/regression conserva las ocho sondas de estados, 35 consultas y bancos de políticas. after contiene CTest OFF, los recorridos integrales, replay, precisiones, diagnósticos y dependencias. final/ON_ctest.log conserva la suite completa. Se redujeron las salidas de objdump a formato y DLL y se normalizaron finales de línea y espacios finales.
5. Comprobar la clasificación de cada fila de measure/cardinal.csv y el código de salida. Un proceso por carga, en serie. En el CSV oblicuo los campos auxiliares de tiempo están en ns, preparación y total en ms, y memoria en bytes. Las lecturas de memoria corresponden al proceso completo. El programa toma la muestra retenida antes de destruir Generation y la siguiente después de liberar sus vectores. El máximo acumulado incluye inicialización. La diferencia entre pico y valor retenido no representa todo el almacenamiento temporal.

## Registro de incidencias y repeticiones

- first y release conservan el primer contraste y los bancos anteriores al último ajuste de autoría. ON_ctest.log de la raíz corresponde a esa primera compilación ON. El banco de rendimiento usa la recompilación OFF definitiva. Se repitieron los contrastes, ambas suites y las verificaciones de autoría en final. Los registros iniciales no sustituyen a los finales.
- continuity conserva la ejecución interrumpida en joined, política mínima, entrada directa OFF. El oráculo original usó el producto racional exacto 3·z para ambas variantes. Sin embargo, la entrada directa ya había redondeado ese producto en binary64. El área observada fue 27021597764222977/36028797018963968 y la prevista para la entidad, 108086391056891907/144115188075855872. El error de referencia fue 1/2^57. Se conservan los datos recibidos. El oráculo calcula ahora F(3*z) para la entrada directa y 3*F(z) para la jerarquía. cross comprueba la equivalencia sin esa pérdida en el eje escalado por dos. No se relajó la igualdad ni se cambió el generador para este contraste. Véanse continuity_checked y final/continuity.
- Los primeros archivos OFF-authoring.csv y ON-authoring.csv registran el desacuerdo entre las dos rutas. La comprobación posterior añade aserciones para los cuatro casos de una ULP. La primera prueba también conserva los controles de anchura cero y ancha.
- Los antecedentes de sketch e import_model siguen vigentes. No se modifica el timeout de 45 s ni se cierra P-174. Las omisiones del sistema se informan en el dictamen.
- En verify4.log y verified4.log PowerShell identifica como NativeCommandError la primera línea de diagnóstico enviada a stderr por la sonda histórica de una ULP. Se conserva completa. Ambos ejecutores terminaron con código cero y se verificaron los CSV de políticas. El rechazo esperado pertenece a la ruta histórica.

## Integridad

Con índice en la base ejecutar `git apply --check --cached cambios_7D3C_V4.diff`. Esa comprobación no prepara cambios. El inventario usa bytes locales antes de conversiones de fin de línea. Incluye el diff y excluye su propia huella.

```powershell
Get-Content INVENTARIO_7D3C_V4.md | ForEach-Object {
  if($_ -match '^\| (\S+) \| (\d+) \| ([a-f0-9]{64}) \|$'){
    $path=$Matches[1]
    if((Get-Item $path).Length -ne [long]$Matches[2] -or (Get-FileHash $path).Hash -ne $Matches[3]){throw $path}
  }
}
```
