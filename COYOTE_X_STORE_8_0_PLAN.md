# COYOTE X STORE — monetization plan for cumulative update 8.0

**Status: design/requirements only. No checkout, merchant account, affiliate tracking, payout integration or game sale is active.** This document records a planned feature and should not be read as evidence that a commercial arrangement exists.

## Product goals
- Add a **STORE** page matching the COYOTE X Neon UI: searchable licensed digital games, clearly indicated platform (PC, Xbox, PlayStation if legally authorized), verified price, publisher/retailer, supported region, delivery type, partner disclosure, wishlist and purchase action.
- Preserve the existing LOCAL LIBRARY and HOMEBREW GameShelf. Never blend paid licensed catalog items with free ROM downloads.
- Transactions may earn a commission **only where a retailer or publisher has approved a COYOTE X affiliate/reseller agreement** and tracking is permitted. Clearly disclose the commercial relationship in the checkout context. No silent markup/commission on third-party transactions.
- For an affiliate model, the BUY button opens the partner's authorized HTTPS checkout, with configured affiliate tracking (only after approval). Never collect user card details in COYOTE X; never pretend to have an in-app checkout.
- Mark pricing and availability unknown when no authorized live catalog feed is configured; do not invent sale prices or keys. Never scrape user accounts, Steam/PSN store sessions or commercial downloads.
- After a validated license purchase, route the user to the entitled provider's installation flow if integration rights exist. The launcher cannot manufacture PS3/PS4/PS5 licenses or provide console firmware/keys.
- Partner example: Fanatical official affiliate network via Awin, https://www.fanatical.com/en/affiliates . Enrollment, terms and payout-country eligibility must be verified. Itch.io open revenue sharing applies to actual creators selling **their own** products there; it is not automatic commission on arbitrary itch.io sales.

## Roadmap
1. **UI + safe catalog:** COYOTE STORE shell, official retailer links, disclosure and "affiliate not configured" status, no checkout, no payments.
2. **Partner integration after business approval:** retailer-supplied product feed/API, signed server-side link generation, opt-in/consent where required, verified attribution, order/commission reports from partner.
3. **Optional direct merchant marketplace:** only after publisher/distributor contracts, Serbia-compatible payment provider and local fiscal/tax compliance, refunds, fraud controls, consumer policies and licensing.
4. **Analytics:** order clicks/conversions only when provided by partner or consented and legally measured; redact identifiers, no collection of card details.

## Constraints and acceptance tests
- No purchases, affiliate payouts or revenue claims before account approval and contractual entitlement.
- No BlueRoms pirated commercial console game store.
- Display original source/retailer, title, price, currency, applicable region, delivery platform and partner disclosure.
- Payment redirects to a trusted merchant, preserving the user's consent and purchase control.
- No backdoor fees or unauthorized markups.
- Keep COYOTE X license notices and PlayStation trademark ownership clear. Never claim Sony/Steam partnership without written agreement.
- In future source changes, add automated checks that no affiliate links or hidden fees appear without configured approval.
- **Do not turn on real payment/checkout code as part of the 8.0 prototype.**

Date: 2026-12-02.
