$ErrorActionPreference = 'Stop'
$deps = Join-Path $PSScriptRoot 'deps'
$downloads = Join-Path $deps 'downloads'
New-Item -ItemType Directory -Force -Path $downloads | Out-Null

function Get-PinnedArchive([string]$File, [string]$Url, [string]$Sha256) {
    $path = Join-Path $downloads $File
    if (-not (Test-Path -LiteralPath $path)) {
        Invoke-WebRequest -Uri $Url -OutFile $path
    }
    $actual = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
    if ($actual -ne $Sha256) {
        throw "SHA-256 mismatch for ${File}: $actual"
    }
    return $path
}

$clipperDir = Join-Path $deps 'Clipper2-Clipper2_3.0.0'
if (-not (Test-Path (Join-Path $clipperDir 'CPP/CMakeLists.txt'))) {
    $zip = Get-PinnedArchive 'Clipper2_3.0.0.zip' 'https://github.com/PolyClipping/Clipper2/archive/refs/tags/Clipper2_3.0.0.zip' 'CA07BFF8BCF8700C6A41E388B969F32BE2392826EB61B72489577D677F299252'
    Expand-Archive -LiteralPath $zip -DestinationPath $deps -Force
}

$boostDir = Join-Path $deps 'boost_1_93_0'
if (-not (Test-Path (Join-Path $boostDir 'boost/geometry.hpp'))) {
    $zip = Get-PinnedArchive 'boost_1_93_0.zip' 'https://archives.boost.io/release/1.93.0/source/boost_1_93_0.zip' 'BBD41BCCCA000A50CB1B7AD0CD62A852978EDBB851A222A613601B2D35092B6C'
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $archive = [System.IO.Compression.ZipFile]::OpenRead($zip)
    try {
        $prefix = 'boost_1_93_0/'
        foreach ($entry in $archive.Entries) {
            if (-not $entry.FullName.StartsWith($prefix + 'boost/', [StringComparison]::Ordinal) -or $entry.FullName.EndsWith('/')) { continue }
            $relative = $entry.FullName.Substring($prefix.Length)
            $target = Join-Path $boostDir ($relative.Replace('/', [IO.Path]::DirectorySeparatorChar))
            New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target) | Out-Null
            $sourceStream = $entry.Open()
            $targetStream = [IO.File]::Create($target)
            try { $sourceStream.CopyTo($targetStream) }
            finally { $targetStream.Dispose(); $sourceStream.Dispose() }
        }
    }
    finally { $archive.Dispose() }
}

$cgalDir = Join-Path $deps 'CGAL-6.2.1'
if (-not (Test-Path (Join-Path $cgalDir 'include/CGAL/Polygon_set_2.h'))) {
    $zip = Get-PinnedArchive 'CGAL-6.2.1.zip' 'https://github.com/CGAL/cgal/releases/download/v6.2.1/CGAL-6.2.1.zip' 'EEBD737D9B7F0199647BA5C1F9F6C7A3D0651AACEF9C2FD4DEDC52DA6C25EDBE'
    Expand-Archive -LiteralPath $zip -DestinationPath $deps -Force
}

$geosDir = Join-Path $deps 'geos-3.15.1'
if (-not (Test-Path (Join-Path $geosDir 'CMakeLists.txt'))) {
    $archive = Get-PinnedArchive 'geos-3.15.1.tar.bz2' 'https://github.com/libgeos/geos/releases/download/3.15.1/geos-3.15.1.tar.bz2' '8EB6DC2EA78B00C2F5109C6B0DBA9E028C60BAD42D7B1B0CC9952B12DC71F571'
    & tar.exe -xjf $archive -C $deps
    if ($LASTEXITCODE -ne 0) { throw "tar.exe failed with exit code $LASTEXITCODE" }
}

Write-Output 'Pinned local experiment dependencies are ready.'
