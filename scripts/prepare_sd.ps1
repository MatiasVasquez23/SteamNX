param(
    [Parameter(Mandatory=$true)]
    [string]$SdRoot,
    [string]$SteamNxNro = ""
)

$ErrorActionPreference = "Stop"

if (-not (Test-Path $SdRoot)) {
    throw "No se encontro la unidad o ruta de la microSD: $SdRoot"
}

$steamDir = Join-Path $SdRoot "switch\SteamNX"
$wineDir  = Join-Path $SdRoot "switch\wine"
$driveC   = Join-Path $wineDir "drive_c"
$logsDir  = Join-Path $wineDir "logs"

New-Item -ItemType Directory -Force -Path $steamDir, $driveC, $logsDir | Out-Null

if ($SteamNxNro -and (Test-Path $SteamNxNro)) {
    Copy-Item -Force -Path $SteamNxNro -Destination (Join-Path $steamDir "steamnx.nro")
    Write-Host "[OK] steamnx.nro copiado a $steamDir"
}

$runtimeNro = Join-Path $wineDir "wine-nx-runtime.nro"
$fallbackNro = Join-Path $wineDir "autorun.nro"
$dllsDir = Join-Path $wineDir "horizon-dlls"

Write-Host "`n--- Diagnostico microSD ($SdRoot) ---"
Write-Host ("steamnx.nro        : " + ($(if (Test-Path (Join-Path $steamDir "steamnx.nro")) { "OK" } else { "FALTA" })))
Write-Host ("wine-nx-runtime.nro: " + ($(if (Test-Path $runtimeNro) { "OK" } elseif (Test-Path $fallbackNro) { "OK (autorun.nro)" } else { "FALTA (instala Autorun oficial)" })))
Write-Host ("horizon-dlls/      : " + ($(if (Test-Path $dllsDir) { "OK" } else { "FALTA (Quick setup de Autorun)" })))
Write-Host ("drive_c/           : OK")

$ottdExe = Get-ChildItem -Path $driveC -Recurse -Filter "openttd.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
if ($ottdExe) {
    $sidecar = Join-Path $ottdExe.DirectoryName "openttd.wine-nx.txt"
    if (-not (Test-Path $sidecar)) {
        "d3d=wined3d`nverbose=0`nprofile=0`n" | Set-Content -Path $sidecar -Encoding ASCII
        Write-Host "[OK] Perfil creado: $sidecar"
    } else {
        Write-Host "[OK] Perfil existente conservado: $sidecar"
    }
} else {
    Write-Host "[INFO] Copia OpenTTD Windows en $driveC\OpenTTD\ para la primera prueba."
}
