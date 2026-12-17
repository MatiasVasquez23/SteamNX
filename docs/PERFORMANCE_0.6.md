# SteamNX 0.6 performance-profile milestone

Switch V2 target: 1280x720, 60 FPS (16.67 ms per frame). Fallback: 1280x720, 30 FPS (33.33 ms per frame). These are targets, not measured results.

Implemented: Home tab toggles between target profiles using A and saves the choice in sdmc:/switch/SteamNX/performance.cfg if the directory exists. The chosen profile is read on next launch. This setting currently does NOT control game frame rate, GPU clocks, rendering resolution or Autorun. It is only persistent preference groundwork.

Real performance requires a verified Windows runtime, game launcher, GPU backend, frame-time measurements, power/temperature monitoring and actual hardware testing. Avoid overclocking until baseline performance and thermals are measured.

To build: copy changed src/main.cpp and Makefile into repository root, commit; GitHub Actions should produce the diagnostic NRO. No devkitA64 available in this environment, so cross-build unverified here.
