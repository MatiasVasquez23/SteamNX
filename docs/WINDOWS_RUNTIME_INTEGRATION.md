# Windows runtime integration research and implementation status

## Evidence
- WineBox64 NX (https://github.com/Ibnuard/winebox64_nx) documents OpenTTD 15.3 Win64 interactive in Ryujinx with software GDI 640x360 and approximately 22 FPS; physical Switch validation is not established by that report. Requires devkitA64, Wine 10.10 rootfs and source patch/build toolchain; does not distribute complete binary runtime.
- Autorun / Wine-NX (https://github.com/autorunhq/autorun) documents physical Switch results for OpenTTD, Quake III, Warcraft III and other applications. Prefer this runtime for the first real-hardware lightweight game experiment, subject to source/build/license validation.

## Implemented here
- Read-only Windows PE32/PE32+ header parser that identifies x86, x86-64, ARM64.
- Launch eligibility planner with explicit runtime selection and verified-runtime gate.
- 8 local automated tests with generated synthetic PE headers. No commercial binaries or executable payloads included.

## Not implemented
- Neither runtime source nor Wine binaries are vendored or linked. The planner does NOT execute Windows software.
- No graphical output, Steam integration or actual Switch execution.
- `runtime_verified=True` is a test input, not an attestation. Do not set it without a real installation and verification.

## Next real test
1. Build and validate upstream Autorun on real Switch V2 using its official README and license terms.
2. Use a freely distributable lightweight Windows executable (OpenTTD is a documented candidate), obtained from its official source.
3. Capture crash logs, frame times, peak RAM, 540p and 720p performance, input and audio.
4. Only then connect SteamNX's UI to the verified runtime via a documented launch API or controlled handoff. Avoid guessing command-line interfaces or paths.

## Safety
Do not download arbitrary Windows binaries, circumvent Steam DRM or run untrusted EXEs. Never store Steam passwords in SteamNX.
