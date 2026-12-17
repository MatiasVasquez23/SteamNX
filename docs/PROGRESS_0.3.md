# SteamNX 0.3: Steam, downloads, execution groundwork

Implemented (host-side Python only):
- Steam OpenID redirect builder and check_authentication verifier; owned-games API client.
- Install eligibility planner that refuses missing ownership, authorized client, disk space or invalid AppID.
- Runtime capability probe for ARM64, Linux x64 and Windows x64.
- 14 unit tests with fake Steam responses and synthetic inputs, no real Steam login.

NOT implemented: live HTTPS service and CSRF session store, Steam client installer/depot downloader, actual Wine/Box64 runtime, GPU bridge, Switch UI integration, automatic updates, NRO compilation.

Security requirements before deploying: validate state against per-user session; verify return_to/realm, signed identity and HTTPS; keep Steam Web API key server-side; enforce rate limits and never accept passwords; do not expose this backend without a security review. The current verifier is a prototype, not a production authentication service.

No tests use a real Steam account, download real games or execute Windows code. `ready` means prerequisites declared satisfied, NOT a verified game launch.

Run: `cd backend && python3 -m unittest -v test_steam_bridge test_pipeline`.
