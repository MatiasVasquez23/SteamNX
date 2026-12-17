# SteamNX 0.2.0 - test report

Date: 2026-12-17. Environment: Linux x86-64, g++ C++17. No devkitA64, Switch hardware, Steam credentials or network tests available.

## Executed
- Built the portable compatibility evaluator and scenario simulator using `make -f Makefile.host test`.
- Nine assertions test native ARM eligibility, missing Wine/Box64, hypothetical integrated runtime, DRM, anti-cheat, RAM, DX12 and Linux translation.
- Simulation uses four explicitly SYNTHETIC games, not benchmarks or evidence that commercial games run.
- No FPS were measured; FPS estimates would be fabricated.

## Findings and engineering responses
1. Horizon lacks integrated Wine/Box64/Linux ABI: evaluator blocks launching and reports missing components. Future integration candidate: WineBox64 NX; verify licensing, build reproducibility and actual Switch hardware.
2. Steam authentication and downloads: not simulated as if real. Plan: test real Steam client on supported ARM Linux lab first; do not capture passwords in a custom UI. OpenID alone cannot download games.
3. DX12, anti-cheat, DRM and excessive RAM: hard blockers; do not silently report compatible.
4. Lightweight graphics: baseline test at 540p low and then 720p, measure frame time (target 33.3ms for 30 FPS, 16.7ms for 60 FPS), peak memory and thermal throttling. These are test targets, not achieved FPS.
5. Update safety: signed manifest, hash, rollback; implementation pending. Never auto-run arbitrary remote binaries.

## Reproduce
`make -f Makefile.host test` in project root. Output `build-host/simulation-report.txt`.

## Missing verification
- NRO cross-compilation requires devkitPro switch-dev; not present in this execution environment.
- No actual Switch V2 run or graphics rendering was performed.
- No Windows program or Steam game was executed.
