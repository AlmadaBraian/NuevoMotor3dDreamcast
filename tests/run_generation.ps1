param([string]$out='build/IV-replay')
$ErrorActionPreference='Stop'
New-Item -ItemType Directory -Path $out -ErrorAction Stop | Out-Null
$env:Path='C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Windows\System32;C:\Windows;'+$env:Path

g++ --version | Set-Content -Encoding ascii "$out/compiler.log"
foreach ($mode in 'OFF','ON') {
 $b="build/IV/$mode"
 cmake -S . -B $b -G Ninja -DCMAKE_BUILD_TYPE=Release "-DEN_BUILD_EDITOR=$mode" -DBUILD_TESTING=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64 | Set-Content -Encoding ascii "$out/config_$mode.log"
 if ($LASTEXITCODE) {exit 1}
 cmake --build $b -j 3 --target grid_certificate_test grid_generation_bench grid_generation_test scene_test spatial_test grid_test grid_review_test grid_contracts_test grid_precision_test | Set-Content -Encoding ascii "$out/build_$mode.log"
 if ($LASTEXITCODE) {exit 1}
 ctest --test-dir $b -C Release -R '^(grid_.*|scene|spatial)$' --output-on-failure | Tee-Object -Variable results
 $rc=$LASTEXITCODE
 $results | Set-Content -Encoding ascii "$out/ctest_$mode.log"
 if ($rc) {exit 1}
}
python -B -X utf8 tests/run_generation.py "$out/verified.csv"
if ($LASTEXITCODE) {exit 1}
$exe="./build/IV/OFF/grid_generation_bench.exe"
"shape,candidates,examined,execution,prepare_ms,total_ms,envelope_ns,overlay_ns,center_ns,verify_components_ns,plane_ns,peak_bits,work,estimated_bytes,ws_before,ws_after,peak_ws,preparation" | Set-Content -Encoding ascii "$out/bench.csv"
foreach ($shape in 'cancel','complex','offset','flat','decimal') {
    $loads=if ($shape -in 'complex','offset') {100,1000} elseif ($shape -eq 'flat') {100,1000,10000,100000} elseif ($shape -eq 'decimal') {100} else {100000}
    foreach ($n in $loads) {
        & $exe $n $shape | Tee-Object -Variable row
        $rc=$LASTEXITCODE
        $row | Add-Content -Encoding ascii "$out/bench.csv"
        if ($rc) {exit 1}
    }
}
