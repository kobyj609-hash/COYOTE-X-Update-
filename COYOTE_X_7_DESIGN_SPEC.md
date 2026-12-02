# COYOTE X 7.0 — Neon Edition UI specification

Editable Figma source (five original desktop mockups):
https://www.figma.com/design/9ofybRpFrqAcGGyuiQextK

## Product
Original Windows gaming front-end in Unreal Engine 5.8 C++ / Slate. Must integrate with the actual 5.8.x packaged app, not silently replace it with Electron, React, web mockups, or another standalone fake launcher.

## Visual target
- 1440x900 reference, responsive at the current 1280x800 launcher window.
- Visual palette: background #080C1A, sidebar #10132B, panels #171934, neon violet #8B48FF, cyan #28D7FF, white #F8F8FF, muted text #9AA4BE.
- Rounded cards 14–26 px, spacious vertical rhythm, compact left nav (235–245 px), premium dark high contrast. Avoid heavy bloom, inaccessible contrast, animated distraction, or a UI that requires remote images to operate.
- Procedural original art: neon prism, geometric poster placeholders, accent bars. Only show actual game covers from legitimately provided/local cover assets; do not invent installed games.
- Pages: HOME, GAME LIBRARY, ENGINE HUB, GTA 6 LAB, DIAGNOSTICS, PERFORMANCE, DOWNLOADS, UPDATES, SETTINGS.
- HOME: big hero ALL GAMES / ONE UNIVERSE, quick access cards (Library, Engine Hub, GTA 6 Lab, Auto Audit), current local state, GPU/RAM metrics only if measured.
- LIBRARY: distinct PS3/PS4/PS5/Xbox360 covers, platform labels, PLAY button; preserve imports and original paths.
- ENGINE HUB: all backends visible as managed modules, clear upstream authors and licences; INSTALL/REPAIR, FULL CMD AUDIT, OPEN REPORTS.
- GTA 6 PS5 LAB: read-only PREPARE, explicitly user-confirmed FIRST BOOT, reports, large disclaimer; never auto-decrypt or promise GTA 6 playable.
- DIAGNOSTICS: real LatestReport.txt + LatestErrors.txt, Run CMD Audit, Refresh, Open Reports. Never fabricate success.
- Preserve signed RSA local updater, backups, safety checks, all pre-existing working buttons.

## Implementation
C++ source: `Recovery/Source/CoyoteX/CoyoteX.cpp` on `development-v5.8`.
New procedural Slate art class: `SCoyoteNeonArt`. The GitHub code contains UI 7.0 first pass and all legacy functionality. Use Figma as visual source, not a replacement application.

Console backends remain separate GPL/third-party executables: Xenia Canary, RPCS3, shadPS4, KytyPS5, KytyPlus. Preserve `THIRD_PARTY_CREDITS.md`, licences and proper authorship.
Build must be performed with the local, already installed Unreal project at `C:\COYOTE X V5.4.1`. No Unreal Windows build has run inside ChatGPT.

## Acceptance criteria
- All 9 screens load without blank panels or crashes at 1280x800.
- Library retains game import and backends, handles empty and populated states.
- New GTA6 and diagnostics nav actions are functional, not visual-only.
- One startup auto-audit process, not duplicate on nav switching.
- CMD tests and report buttons use `%LOCALAPPDATA%\COYOTE X\Diagnostics`.
- Build keeps user data and existing signed updater; no installed EXE overwritten before signature validation and user confirmation.
- No promises of PS5 GTA 6 emulation or unauthorized game copies.
- Static punctuation checks and Windows UE BuildCookRun must pass; attach the actual log if not.
