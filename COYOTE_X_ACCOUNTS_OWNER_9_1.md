# COYOTE X 9.1 — user accounts and owner account

**Implementation source:** `Recovery/Source/CoyoteX/CoyoteX.cpp`  
**Pinned source commit:** `5d45e52196753c37dff654acf9c385e1e219cf8e`  
**Git blob SHA1:** `06a6ded2a01273f8e44b6b87ec2a56c267d9148d`  
**Status:** Unreal C++ implementation committed, cumulative Windows build ZIP prepared. **No Windows Unreal build, runtime Auth login or payment transaction has been executed** in this chat.

## User accounts
- Separate **ACCOUNT** page, email + password signup, login, signout and per-user display-name profile.
- Supabase Auth from existing COYOTE-X-Cloud. Email confirmation may be needed before login.
- Public project publishable key in client, **never service-role** secret.
- Registration assigns no privileges. Every user sees **USER** except a server-authorized member of `public.cx_web_owners`.
- User profile accesses `public.coyote_profiles` with existing `auth.uid() = user_id` RLS on SELECT/INSERT/UPDATE.
- Login tokens and passwords are never written to local files; session is not persisted across launcher restarts. Network errors do not silently grant access.
- OWNER HUB and ACCOUNT use the same local session and signout; owner rights checked on Supabase REST under RLS.
- Owner sidebar entry is hidden until a user has verified owner membership. Database mutations are additionally strictly blocked by RLS.

## First owner authorization
The connected Supabase project currently has **zero** entries in `public.cx_web_owners`. The user's personal identity is not inferred from GitHub, Figma or a ChatGPT account. They must:
1. Sign up using an email they own, confirm it, and log in.
2. In Supabase Dashboard, confirm that exact user in **Authentication > Users**.
3. In Dashboard SQL Editor, run the explicit one-time owner grant from `OWNER-GRANT-ONCE.sql.txt` included in the cumulative ZIP, after replacing the placeholder with their own verified email.
4. Sign out and back into COYOTE X. Owner membership is then read from `cx_web_owners`.

There is intentionally **no public API or self-service button that creates OWNER rights**. Do not auto-grant by guessing an email.

## Store and website
OWNER HUB can modify permitted donation links, verified GitHub release URL+SHA256, and approved retailer links in `cx_web_settings`; it cannot receive funds or process card information. Donations go through the user's payment provider, third-party game sales remain with official merchants. Imported financial records in `cx_web_ledger` are always `UNVERIFIED_MANUAL_IMPORT` until real payment/affiliate provider integration exists.

Website 2.0 is provided in the ZIP for separate deployment; no domain, Cloudflare account, real Ko-fi/PayPal merchant or retailer partner approval is configured by installing 9.1.

## Security & tests
- Existing Supabase profile RLS policies were inspected: each authenticated user can only access own profile.
- Owner table RLS allows users to check only their own membership; other users cannot insert themselves.
- Project security advisory previously returned no security warnings.
- Static syntax balance and source feature-marker tests done; installed ZIP verified by SHA256 manifest and CRC. **No Windows compiler is available to claim a successful build.**
- `12-TEST-NALOZI-I-OWNER.cmd` runs a read-only cloud-access audit on Windows and saves `%LOCALAPPDATA%\COYOTE X\Diagnostics\Account-Owner-Latest.txt`.
- `13-OWNER-NALOG-PRVA-AKTIVACIJA.cmd` opens the safe one-time owner authorization instructions.
- Maintain official third-party emulator notices and restrictions. No guarantee of PS5/GTA 6 game compatibility.

## Account implementation acceptance test on a real Windows machine
1. Unauthenticated / guest UI shows no owner rights.
2. Register TEST USER; confirm its email; sign in; see USER; save profile; re-login and verify profile.
3. USER cannot access `cx_web_settings` mutations or finance ledger; OWNER HUB actions denied.
4. Authorize owner through Supabase Dashboard, sign in again and verify OWNER.
5. OWNER changes a test safe website setting; reload from cloud; undo change.
6. Log out; owner controls blocked immediately.
7. Restart COYOTE X and verify no credentials remain on disk.
8. Test network outage, expired token, wrong password, registration without confirmed email, concurrent login and build failure. Record actual test results rather than claiming success without running tests.

**Next step:** create owner Auth account, activate role, run Windows build and login tests before any public release.
