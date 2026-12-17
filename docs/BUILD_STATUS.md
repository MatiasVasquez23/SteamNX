# SteamNX 0.4 - build status

This source tree now compiles the compatibility evaluator into the intended NRO application (src/compat.cpp) and shows a live diagnostic in its Compatibilidad tab. The project has a GitHub Actions workflow with host tests and a Switch NRO build using the devkitPro devkita64 container.

This environment has no devkitA64, libnx, Switch hardware or Docker; no NRO build has been completed here. The CI workflow is a build recipe, not proof of success. Publish this project to a GitHub repository and run the workflow to see build logs and, if successful, retrieve `steamnx.nro` from its artifact. The result will be a diagnostic app, not Steam or a game runtime.

Do not enter Steam credentials into the homebrew. The Python bridge is not production-ready and should not be deployed publicly without CSRF/session handling and security review.

Runtime, downloads, actual game launch, signed updater, and native graphical Big Picture interface remain unimplemented.
