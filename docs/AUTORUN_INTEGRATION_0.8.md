# SteamNX 0.8.0 — Integración con Autorun (Wine-NX)

## Decisión arquitectónica
Tras revisar `autorunhq/autorun`, Autorun es un fork completo de Wine 11.18 para Horizon OS que empaqueta FEX-2612.1, Box64, Mesa 26 (`mesa-switch`), DXVK, VKD3D-Proton, FFmpeg y LSFG-VK en un runtime monolítico (`sdmc:/switch/wine/wine-nx-runtime.nro`), acompañado de ~200 MB de DLLs en `autorun-horizon-dlls`.

No es viable enlazar todo ese runtime dentro de un `.nro` ligero de SteamNX ni copiar DLLs sueltas sin el entorno completo. La estrategia más sólida y mantenible en esta etapa es mantener un **lanzador/gestor unificado sobre el runtime oficial de Autorun** respetando sus licencias (LGPL-2.1, MIT, GPL-2.0/3.0).

## Qué se implementó en SteamNX 0.8.0
- **`core/autorun_bridge.hpp` / `core/autorun_bridge.cpp`** (C++17 portable, sin RTTI ni excepciones, compatible con `libnx` y `g++` host):
  - **Sonda de instalación**: verifica `sdmc:/switch/wine/wine-nx-runtime.nro` (o `autorun.nro`), `drive_c/`, `horizon-dlls/`, `logs/` y `registry/components-1.done`.
  - **Escáner real de `drive_c`**: recorre hasta profundidad 3, omite carpetas de sistema (`windows`, `dxvk`, `dxvk64`) y ejecutables de mantenimiento (`autorun-setup.exe`, `unins*`, `vcredist*`).
  - **Inspector PE32/PE32+ en C++**: lee cabeceras `MZ`/`PE\0\0` en solo lectura y clasifica `x86` (`0x014c`), `x64` (`0x8664`) y `ARM64` (`0xaa64`).
  - **Generador de perfiles sidecar**: crea `<juego>.wine-nx.txt` (`d3d=dxvk|wined3d`, `verbose`, `profile`) y opcionalmente `<juego>.args.txt` sin sobrescribir cambios manuales del usuario.
  - **Lector de logs**: lee las últimas líneas de `sdmc:/switch/wine/logs/autorun_runtime.log`.
- **`src/main.cpp`**: UI actualizada con 5 pestañas (`Inicio`, `Biblioteca`, `Compatibilidad`, `Logs`, `Acerca de`), reescaneo de SD (`L`/`R`), toggle `DXVK`/`WineD3D` (`X`), toggle `60`/`30` FPS objetivo (`A`), creación de perfiles sidecar y transferencia de ejecución vía `envSetNextLoad`.
- **`Makefile` / `Makefile.host`**: compilación compartida desde `core/` (sin duplicar `src/compat.*`) y nuevo binario de pruebas `build-host/test_autorun_bridge`.
- **`.github/workflows/build.yml`**: ahora también ejecuta `python3 -m unittest -v runtime.test_runtime`.

## Pruebas realizadas vs. pendientes
- **Probado en host (Linux x86-64, `g++ -std=c++17 -O2 -Wall -Wextra -Werror -fno-rtti -fno-exceptions`)**: `test_autorun_bridge` pasó todas las aserciones (sonda, PE32/PE32+/inválido, escaneo recursivo, sidecar sin sobrescritura y tail de log).
- **No compilado ni probado aquí en Switch real**: no hay toolchain `devkitA64` en este entorno; falta subir el ZIP al repo `MatiasVasquez23/SteamNX` para compilar `steamnx.nro` en GitHub Actions y probarlo en Nintendo Switch V2 con Autorun instalado y OpenTTD.

## Siguiente paso recomendado (Fase B: OpenTTD)
1. Subir el código 0.8.0 a `MatiasVasquez23/SteamNX` y descargar el artefacto `steamnx.nro` desde GitHub Actions.
2. Instalar Autorun oficial en `sdmc:/switch/wine/` y copiar OpenTTD oficial (Windows) en `sdmc:/switch/wine/drive_c/OpenTTD/`.
3. Abrir SteamNX → `Biblioteca` → generar el perfil `.wine-nx.txt` (`A`) → abrir Autorun (`Y`) → ejecutar OpenTTD y revisar `Logs` en SteamNX si ocurre algún fallo.
