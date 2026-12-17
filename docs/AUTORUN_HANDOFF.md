# SteamNX 0.7: real NRO handoff to an existing Autorun installation

Implemented in src/main.cpp: Y on Home looks for `sdmc:/switch/wine/wine-nx-runtime.nro` (or `autorun.nro`), then calls libnx `envSetNextLoad(path, NULL)` and exits if accepted. This uses the standard Homebrew Menu loader ABI; not a Windows emulator embedded in SteamNX. No shell, no game binaries and no DRM bypass.

Requirements: an official, separately installed Autorun runtime and dependencies on the microSD, and a Homebrew loader supporting `envHasNextLoad`. The upstream official README documents `switch/wine`, installation and initial setup. Do not copy a bare NRO without its DLL/runtime dependencies.

This is a *handoff* integration, not an in-process engine integration. SteamNX cannot select a game or control Autorun after it starts; the user selects the game in Autorun. Steam client integration is still absent. The handoff may fail if the runtime uses another filename or the loader doesn't support next-load. This code has not been cross-compiled or run on Switch here.

Reference: https://switchbrew.github.io/libnx/env_8h.html and https://github.com/autorunhq/autorun/blob/main/README.md
