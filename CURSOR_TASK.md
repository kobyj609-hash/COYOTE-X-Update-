# CURSOR task — COYOTE X 7.0 Neon Edition polish

Open Git repository `kobyj609-hash/COYOTE-X-Update-`, branch `development-v5.8`. Read `COYOTE_X_7_DESIGN_SPEC.md` and view the editable Figma frames at https://www.figma.com/design/9ofybRpFrqAcGGyuiQextK .

You are working on a **real Unreal Engine 5.8 C++ Slate launcher**, not a web project. First inspect `Recovery/Source/CoyoteX/CoyoteX.cpp` and `Recovery/Source/CoyoteX/CoyoteX.Build.cs`. Do not delete or replace existing engine/game/update functionality.

Your assignment:
1. Compare all five Figma screens to the C++ Slate 7.0 first-pass UI; improve spacing, visual hierarchy, game cards, navigation, accessibility, and 1280x800 layout.
2. Fix C++ compile errors found during a real **Windows UE 5.8** build, without abandoning the RSA-signed updater.
3. Verify Library > PLAY GAME routes correctly to Xenia/RPCS3/shadPS4/Kyty, and that shadPS4 sources/credits remain explicit.
4. Audit the GTA 6 preflight vs FirstBoot action, confirm no automatic extraction/boot and no cryptographic bypass; report uncertainty as a warning.
5. Repair real issues only, preserve existing paths and settings, and document every change.

Do not claim the PS5 game boots. Do not remove any third-party credits. Do not substitute a static app shell for the working launcher. If you cannot run the Windows build on your host, clearly label it unverified and return a diff plus lint results.

Deliver commits on `development-v5.8` or a reviewable PR against it, with Windows build logs if executed.
