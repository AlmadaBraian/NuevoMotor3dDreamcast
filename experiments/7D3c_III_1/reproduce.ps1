# From the editor root, with the original archives cached by III.
$ErrorActionPreference='Stop'
$env:PATH="C:\Qt\Tools\mingw1510_64\bin;$env:PATH"
$packages=@{
 'CGAL-6.2.1'='eebd737d9b7f0199647ba5c1f9f6c7a3d0651aacef9c2fd4dedc52da6c25edbe'
 'boost_1_93_0'='bbd41bccca000a50cb1b7ad0cd62a852978edbb851a222a613601b2d35092b6c'
}
foreach ($pkg in $packages.Keys) {
    if ((Get-FileHash "build/III/$pkg.zip").Hash -ne $packages[$pkg]) {throw $pkg}
}
python -B -c "import zipfile; z=zipfile.ZipFile('build/III/CGAL-6.2.1.zip'); z.extractall('build/III1',[n for n in z.namelist() if '/include/' in n])"
if ($LASTEXITCODE) {throw 'CGAL'}
if (!(Test-Path build/III/boost_1_93_0/boost/version.hpp)) {
    python -B -m zipfile -e build/III/boost_1_93_0.zip build/III
    if ($LASTEXITCODE) {throw 'Boost'}
}
foreach ($route in 'exact','rational') {
    g++ -fmax-errors=2 -std=c++17 -O1 -DNDEBUG -frounding-math -fno-fast-math -ffp-contract=off -DCGAL_DISABLE_GMP -I"$PWD/build/III1/CGAL-6.2.1/include" -I"$PWD/build/III/boost_1_93_0" "experiments/7D3c_III_1/$route.cpp" -o "build/III1/$route.exe" -lpsapi
    if ($LASTEXITCODE) {throw $route}
}
python -B -X utf8 experiments/7D3c_III_1/run.py
if ($LASTEXITCODE) {throw 'experiment'}
