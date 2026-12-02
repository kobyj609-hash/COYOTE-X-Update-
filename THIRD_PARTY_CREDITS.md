# COYOTE X — third-party emulation components

COYOTE X provides its own launcher UI, game library, configuration management, diagnostics and backend process orchestration. **It is not the original author of the emulators below, and does not claim universal game compatibility.**

| Platform | Backend | Official upstream | Licence / terms |
| --- | --- | --- | --- |
| Xbox 360 | Xenia Canary | https://github.com/xenia-canary/xenia-canary | See upstream licence and distribution notices |
| PS3 | RPCS3 | https://github.com/RPCS3/rpcs3 | See upstream GPL licence and copyright notices |
| PS4 | shadPS4 | https://github.com/shadps4-emu/shadPS4 | GPL-2.0-or-later |
| PS5 (experimental) | KytyPS5 | https://github.com/KytyPS5/KytyPS5 | GPL-2.0 |
| PS5 PKG/PFS (experimental) | KytyPlus | https://github.com/Coder787-source/KytyPlus | GPL-2.0 |

These are separately maintained, separately licensed programs. They must retain the applicable licence, source-availability rights, copyright notices and attribution. An original COYOTE X interface and brand do **not** transfer upstream copyrights or authorship.

The COYOTE X installation kit downloads upstream release archives directly and verifies pinned SHA-256 checksums. It does not supply Sony firmware, commercial game files or cryptographic keys. An extracted PS4 ELF may be passed to shadPS4; a PS5 package may only be analyzed/handled by supported Kyty tools. Actual boot/playability depends on the emulator and the game.

## Compatibility and licensing

- Using open-source code is permitted subject to its licence terms; concealing provenance or falsely claiming authorship is not.
- Combining source trees may trigger additional GPL obligations; treating third-party emulators as separate processes is preferable for modular integration, but specific legal obligations still depend on the distribution.
- Do not remove upstream notices or upstream source links when redistributing any backend.
