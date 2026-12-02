# COYOTE X 8.0 — Store implementation status

**Source commit:** `de05e098aa3e7a348f3f0c958def662db545b69b`  
**Source blob:** `bfeb083f0f702f675fea1a0c725192eaacd1f3a6`  
**Status:** Native Unreal/Slate Store UI implemented in source, PowerShell Store installer kit prepared. **Windows UE build and runtime have not yet been tested.** Partner accounts and commission tracking are **not approved or active**.

## Implemented locally
- 10-page NEON launcher with **STORE** page plus Home, Library, Engine Hub, GameShelf, GTA 6 Lab, Diagnostics and prior tools.
- Store entry from Home, Library, Downloads; featured titles and direct **VIEW & BUY** buttons.
- Store PowerShell Windows Forms module: product search, wishlist, official retail checkout confirmation, per-product user-confirmed affiliate link setup, importing external commission CSV, read-only audit.
- Official product links pinned in `StoreCatalog.json`: Hogwarts Legacy (Fanatical / PC), GTA V Xbox (Fanatical), Death Stranding Director's Cut (Green Man Gaming / PC), American Arcadia (Green Man Gaming / PC).
- Strict HTTPS host and product path allowlist, Awin parameter validation for Fanatical user-entered approved links. No generated or implied affiliate links.
- Store affiliate user configuration is **never overwritten** by kit staging. No credentials or card data collected.
- Separate `09-OTVORI-COYOTE-STORE.cmd` can start Store without a successful Unreal compile; `10-PROVERI-STORE-CMD.cmd` writes audit and `11-POVEZI-PARTNERSKE-LINKOVE.cmd` opens local setup.

## Not yet implemented / not claimed
- Acceptance into Fanatical Awin / GMG business affiliate programs and any authorization for desktop launcher traffic.
- Merchant feeds/API or automated full-catalog real-time pricing (GMG says API is available to its approved business partners).
- In-app payment capture or card processing. Store redirects to merchant browser checkout.
- Real-time network conversion attribution or payouts. Earnings screen accepts a user-provided CSV, not authenticated network settlement.
- Windows PowerShell runtime execution and UE Windows compilation; offline structural and checksum checks only.
- Steam/PSN/GOG account access or automatic downloading of commercial games.

## Source and retailer references
- Fanatical partner program https://www.fanatical.com/en/affiliates
- Green Man Gaming affiliate https://www.greenmangaming.com/affiliates/
- Figma 7.0 design https://www.figma.com/design/9ofybRpFrqAcGGyuiQextK

**Next required steps:** run 8.0 kit on licensed Windows UE 5.8 project, send real build/audit logs, apply/receive affiliate network acceptance, then enter generated authorized per-product links. Do not represent demo transactions or test CSV as actual income.
