# CODEX task — COYOTE X 7.0 packaging and verification

Repository: `kobyj609-hash/COYOTE-X-Update-`
Development branch: `development-v5.8`
Editable Figma source: https://www.figma.com/design/9ofybRpFrqAcGGyuiQextK
Specification: `COYOTE_X_7_DESIGN_SPEC.md`

Project is a native Windows Unreal Engine 5.8/Slate launcher; do not rewrite as web/Electron. Read `Recovery/Source/CoyoteX/CoyoteX.cpp`, `Recovery/Source/CoyoteX/CoyoteX.Build.cs` and existing `THIRD_PARTY_CREDITS.md`.

Main task: integrate and verify NEON EDITION 7.0 as a single safe cumulative local update:
- Xenia Canary Xbox 360, RPCS3 PS3, shadPS4 PS4, KytyPS5/KytyPlus experimental PS5.
- Auto CMD audit once at startup + visible diagnostics page showing real reports.
- GTA 6 PS5 preflight + user-confirmed FirstBoot with anti-false-positive checks.
- Local asset/cover fallback, nine-page sidebar, polished neon styling matching Figma.
- Preserve original signed RSA update mechanism, key outside package, source/exe backups and explicit install consent.
- Use SHA-256-verified upstream release archives, no bundled commercial games, firmware, keys, source attribution removed, or fake emulation claims.
- Add tests for missing emulators, missing reports, bad/missing PKG, invalid file paths, low disk space and unsuccessful build.
- Always write a diagnostic report. Never claim PASS after build failure.

If running on Linux, you may check syntax/braces and PowerShell code statically; **you cannot claim a successful Windows Unreal compile**. Use the Windows machine with Unreal Engine 5.8 for full build/test. Supply concrete logs, exact repro and commits/PR. Avoid destructive changes to user project and preserve settings.

Deliver reviewable changes, a source test summary and one cumulative kit with the official download/checksum manifest and install instructions.
