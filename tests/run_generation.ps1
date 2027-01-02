param([string]$out='build/IV-replay', [string]$BuildRoot='build/IV',
      [string]$QtPrefix=$env:QTDIR)
$ErrorActionPreference='Stop'
Set-Location -LiteralPath (Split-Path -Parent $PSScriptRoot)
if ($QtPrefix) {
    $env:CMAKE_PREFIX_PATH="$QtPrefix;$env:CMAKE_PREFIX_PATH"
    $env:Path="$(Join-Path $QtPrefix 'bin');$env:Path"
}
foreach ($tool in 'g++','cmake','ninja','ctest','python') {
    Get-Command $tool -CommandType Application -ErrorAction Stop | Out-Null
}
New-Item -ItemType Directory -Path $out -ErrorAction Stop | Out-Null

g++ --version | Set-Content -Encoding ascii "$out/compiler.log"
foreach ($mode in 'OFF','ON') {
 $b=Join-Path $BuildRoot $mode
 cmake -S . -B $b -G Ninja -DCMAKE_BUILD_TYPE=Release "-DEN_BUILD_EDITOR=$mode" -DBUILD_TESTING=ON | Set-Content -Encoding ascii "$out/config_$mode.log"
 if ($LASTEXITCODE) {exit 1}
 $targets=@('grid_certificate_test','grid_generation_bench','grid_generation_test','scene_test','spatial_test','grid_test','grid_review_test','grid_contracts_test','grid_precision_test')
 if ($mode -eq 'ON') { $targets+='EnlaceNocturnoEditor' }
 cmake --build $b -j 3 --target @targets | Set-Content -Encoding ascii "$out/build_$mode.log"
 if ($LASTEXITCODE) {exit 1}
 ctest --test-dir $b -C Release -R '^(grid_.*|scene|spatial)$' --output-on-failure | Tee-Object -Variable results
 $rc=$LASTEXITCODE
 $results | Set-Content -Encoding ascii "$out/ctest_$mode.log"
 if ($rc) {exit 1}
}
python -B -X utf8 tests/run_generation.py "$out/verified.csv" $BuildRoot
if ($LASTEXITCODE) {exit 1}
$exe=Join-Path $BuildRoot 'OFF/grid_generation_bench.exe'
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
