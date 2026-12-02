# COYOTE X 7.1 GameShelf — authorized downloads

COYOTE X adds a GameShelf front-end on the Unreal/Slate **DOWNLOADS** page and a shortcut under **LIBRARY**. It is not a catalog or automatic mirror of BlueRoms commercial console ROMs.

The GameShelf module shipped in the Windows ZIP is installed at `%LOCALAPPDATA%\COYOTE X\GameShelf\GameShelf.ps1`. Its local catalog is pinned in `HomebrewCatalog.json`.

Current direct-download example:

* **Basic Water v2.0, PS3 open-source homebrew** — publisher's release: https://github.com/utkuhalis/ps3-homebrew/releases/tag/v2.0.0
* File: `basicwater.pkg`, 2,467,184 bytes.
* Official source: https://github.com/utkuhalis/ps3-homebrew/releases/download/v2.0.0/basicwater.pkg
* SHA-256: `bf0980ceee937b973d54762757ed14f4b1c306d9d285c3cf3b97246f10e88c1b`
* Download goes under `GameDownloads\PS3_BASIC_WATER`, verified before any install handoff.
* The user must explicitly confirm opening RPCS3's `--installpkg` handler. **RPCS3 still requires user confirmation** in its install dialog. No silent PKG installation.
* The launcher never falsely claims a game ran merely because a package was downloaded or its hash matched.

Other discoverable sources are links to publishers' own catalogs (Brewology PS3/PS4, PS5 homebrew catalog and free open-source itch.io homebrew), **not scraped download mirrors**. Every future direct-download catalog entry requires affirmative redistribution permission, a pinned HTTPS release URL from a trustworthy upstream, explicit hash, a size limit and an accurate install/compatibility note.

Commercial PS3/PS4/PS5 ROM and ISO distribution is out of scope. Users can import locally obtained files through the existing Library import workflow. The launcher does not bypass DRM or guarantee compatibility.

The UI source is `Recovery/Source/CoyoteX/CoyoteX.cpp`, branch `development-v5.8`. The installed script is distributed in COYOTE X Neon 7.1 cumulative ZIP, which also contains previous 7.0 components.
