# TRU TICKETS

**Digital event tickets, QR admission, verified TRU payment orders and optional TRU-native asset issuance**

[Launch TRU TICKETS](https://tokenizedrealutility.com/tickets/) · [TRU PAY](https://tokenizedrealutility.com/pay/) · [TRU Explorer](https://tokenizedrealutility.com/explorer.html) · [TRU Core](https://github.com/TokenizedRealUtility/TRU-Core)

> **Version:** TRU ecosystem v0.09.3 · TRU TICKETS Live Integration 05  
> **Deployment evidence as of November 15, 2026 (America/Chicago):** Admission and read-only chain-adapter services are running on `gw878`. Local and public admission health endpoints return the correct JSON. A local smoke test proved that the first QR admission succeeds (HTTP 200) and a repeated admission fails (HTTP 409). **A successful real TRU payment verification and an actual confirmed NFT/SFT issuance have not yet been demonstrated.**

## Overview

TRU TICKETS is a self-hosted event-ticketing and admission system for the [Tokenized Real Utility (TRU)](https://tokenizedrealutility.com/) ecosystem. Organizers create events and issue unique digital admission credentials. Guests display QR tickets on their phones. Authorized gate operators validate and redeem each ticket once using a central admission database.

TRU TICKETS also provides an optional *noncustodial* TRU payment-order workflow: the venue identifies its own receiving address, the customer pays from a separate TRU wallet/Toolbox, and an isolated adapter checks the transaction against the active blockchain before the organizer fulfills the order.

Native TRU NFT/SFT issuance is available through a **separate, operator-approved CLI procedure**, subject to real-chain verification. It is not an automatic buyer-delivery or token-gated admission system.

### Live capability matrix

| Capability | Implementation / verification status |
| --- | --- |
| Public website and mobile PWA | Deployed at `/tickets/`; HTTPS |
| Organizer event management | FastAPI/SQLite backend, admin-key protected |
| Signed, shareable QR ticket credentials | Implemented |
| Gate check-in and single-use redemption | Implemented; first redemption HTTP 200, second HTTP 409 in local smoke test |
| Local admission API | **Verified live** at `127.0.0.1:8795` |
| Public admission API through Cloudflare and Apache | **Verified live** JSON at `/tickets/api/health` |
| Local TRU transaction adapter | **Running and responding to `/health`** at `127.0.0.1:8796` |
| Payment adapter configured | Yes, per public feature status; successful real transaction lookup **not yet confirmed** |
| Paid-order reconciliation | Implemented; real-chain end-to-end acceptance test still required |
| NFT/SFT issuance | Operator-only CLI implemented; successful live mint **not yet confirmed** |
| Ownership-dependent admission | **Not supported**; tickets are issuer-database credentials |
| Blockchain-recorded redemption | **Not supported** |
| TRU Desktop Toolbox | **Launcher source installed** in `NEW_TRU` and `TRU-Core`; visual presence requires the GUI binary to be built/run |

## How to use it

### Organizers: create an event and issue complimentary tickets

1. Open **[TRU TICKETS](https://tokenizedrealutility.com/tickets/)** and select the organizer area.
2. Obtain your organizer/admin key from the deployment operator; never publish or share it with attendees.
3. Enter the event name, venue, starting date/time and maximum ticket capacity. Create the event.
4. Keep the returned event ID. Issue admission credentials in batches of **1–25 tickets per request**.
5. Export the ticket links/QR codes and send each one **privately** to its intended holder.
6. Before doors open, test a designated admission credential and review the event summary.

A QR link is a **bearer credential**: possession may be sufficient to present the ticket. It is **not** a government identity document or evidence that the presenting person holds a particular NFT.

### Attendees: present a ticket

1. Receive the digital admission ticket from the organizer.
2. Open its link in a browser or installed PWA and show the QR credential at entry.
3. Gate staff must receive a fresh successful authorization from the backend; merely displaying a QR code is not proof of admission.
4. Once redeemed, the ticket cannot be admitted again using the same credential.

**Keep ticket URLs private.** Avoid publicly posting, uploading or committing them to repositories.

### Gate operators: redeem tickets

1. Open the Gate Admission interface using a network-connected device.
2. Use the **separate gate key**, not the organizer key.
3. Scan the QR code where browser camera scanning is supported, or manually enter the supplied token.
4. Confirm the selected ticket and perform the server-side redeem operation.
5. Admit only on an explicit successful response; repeat redemption returns HTTP **409**.

Camera scanning depends on the device/browser, HTTPS, permission and `BarcodeDetector` support. A manual input path remains available. Offline PWA caching **does not** provide offline redemption or verification. If the API is unavailable, follow the venue's independent contingency policy rather than assuming a cached credential is valid.

### Organizers: create a TRU payment order

1. Create an event.
2. Create an order using the event ID, a **venue-controlled TRU mainnet address**, and an exact **integer amount in atoms** (100,000,000 atoms = 1 TRU).
3. Give the customer the receiving address and payment request. They send TRU directly from their own wallet or Toolbox; the ticketing server does **not** custody funds.
4. Obtain the transaction ID and reconcile the order. The server requests evidence from the **local read-only chain adapter**.
5. When the transaction is confirmed on the active chain, the required address/output and atom amount match, and the transaction has **at least two confirmations**, the order may be marked paid.
6. The server **rechecks** the payment before fulfillment. The organizer then receives a one-time ticket bearer credential to deliver privately.

A payment request is **not** proof of settlement. The adapter fails closed on missing evidence, mismatches, token-bearing payments, coinbase transactions and insufficient confirmations. A transaction ID can be assigned to **only one** order. Independent financial reconciliation, refunds and long-term reorganization handling remain operator responsibilities.

### Native NFT/SFT issuance (optional)

Native token minting uses `mint_ticket.py` as a **local, explicitly approved mainnet operator action**, rather than a publicly accessible website button. It reserves a ticket, issues a native NFT or SFT through the Core `issuetoken` RPC after operator approval, and records an issuance reference that must subsequently be checked against Core.

**Not automatic:** An issued asset remains under the minting wallet's control until separately transferred. The site does not automatically deliver tokens to customers, verify the current owner at the door, or redeem assets on-chain. The existing QR admission database is still authoritative. Test with an intentionally expendable example only after reviewing the installed Core RPC behavior and wallet funding/signing permissions.

## Desktop Toolbox integration

**Yes—TRU TICKETS is an option in the TRU Desktop Toolbox source.** Patch `TRU_TICKETS_093_01` added:

- A **TRU TICKETS** tab in the desktop Qt panel.
- A **TRU TICKETS** entry in the Toolbox's application list/navigation.
- `src/tru_tickets_panel.h`, providing a **Launch TRU TICKETS** button that opens `https://tokenizedrealutility.com/tickets/` in the system browser.

The button is a **web launcher**; there is no second embedded copy of the event database or private-key handling inside the Toolbox. The source patch was reported installed into both `~/NEW_TRU` and `~/TRU-Core`.

**Build note:** `Built target tru_advanced` and `Built target tru-cli` confirm those CLI targets compiled; they do **not** prove that the graphical Qt Toolbox executable was rebuilt. Build and launch the actual desktop GUI target to confirm the tab is visible. The original panel's help text predates the optional operator-only mint command; its note about not minting should be read as **the Toolbox panel itself does not mint tokens**.

## Mobile PWA

TRU TICKETS includes a dedicated installable Progressive Web App with branded icons, a manifest, service worker and responsive ticket UI.

- **iPhone / iPad:** Safari → Share → **Add to Home Screen**.
- **Android:** Chrome → menu → **Install app** / **Add to Home screen**.
- **Desktop browser:** Use **Install app** where available.

The interface may load from cache. Event creation, real-time ticket validity, payment status, mint status and gate redemption all require a live backend/network connection. Blockchain RPC responses and private authorization material should not be stored by the service worker.

## System architecture

```text
  Organizer / Guest / Gate phone
             |
   HTTPS tokenizedrealutility.com/tickets/
             |
       Cloudflare HTTPS
             |
     Apache HTTPS vhost (:443)
       |                  |
       | static /tickets/ | /tickets/api/*
       v                  v
    PWA files     127.0.0.1:8795
                  Admission FastAPI
                  SQLite: tickets.sqlite3
                            |
                       payment check
                            v
                    127.0.0.1:8796
                 read-only chain adapter
                            |
                       authenticated RPC
                            v
                  TRU Core :21832/rpc

  Separate operator-only mint_ticket.py -> TRU Core issuetoken RPC
  Desktop Toolbox ---------------------> opens /tickets/ in browser
```

The **admission API never needs the Core RPC Bearer token**. The isolated adapter keeps that credential in `/etc/tru-tickets-rpc.env`. Read-only describes its *operations*, not necessarily the authority of the underlying Core RPC credential: protect it as a privileged secret.

## Deployment on gw878

### Prerequisites

Ubuntu with Apache, systemd, Python virtual environments, live TRU Core v0.09.3-compatible RPC, and the already installed TRU TICKETS website. The released patch series was:

| Patch | Purpose |
| --- | --- |
| `TRU_TICKETS_093_01` | Website/PWA, admission starter and Toolbox launcher |
| `TRU_TICKETS_093_STYLE_SEO_02` | Site styling, icon assets, SEO metadata |
| `TRU_TICKETS_093_FINAL_03` | Enhanced gold UI, backend/payment-order features |
| `TRU_TICKETS_093_TEST_FIX_04` | Portable test fixtures and isolated test requirements |
| `TRU_TICKETS_093_LIVE_05` | Admission service activation, loopback adapter, mint CLI and Apache helper |

### Services and private files

| Path / unit | Purpose |
| --- | --- |
| `tru-tickets.service` | Admission API on `127.0.0.1:8795` |
| `tru-tickets-adapter.service` | Chain adapter on `127.0.0.1:8796` |
| `/opt/tru-tickets/` | Deployed backend, adapter and minting code |
| `/var/lib/tru-tickets/tickets.sqlite3` | Private admission/event/order database |
| `/etc/tru-tickets.env` | Private admission service configuration |
| `/etc/tru-tickets-rpc.env` | Private adapter/Core RPC credentials |
| `/etc/apache2/sites-enabled/tokenizedrealutility.com-ssl.conf` | Active HTTPS vhost used in the confirmed deployment |
| `/var/www/tokenizedrealutility.com/tickets/` | Website and PWA assets |

Secrets and SQLite database backups must **never** be published in the website's document root or Git repository.

### Check the running installation

```bash
sudo systemctl is-active tru-tickets.service
sudo systemctl is-active tru-tickets-adapter.service

curl -fsS http://127.0.0.1:8795/health | python3 -m json.tool
curl -fsS http://127.0.0.1:8796/health | python3 -m json.tool

# Through public Cloudflare/Apache routing:
curl -fsS https://tokenizedrealutility.com/tickets/api/health \
  | python3 -m json.tool
curl -fsS https://tokenizedrealutility.com/tickets/api/status/features \
  | python3 -m json.tool

sudo apachectl -t
```

**Verified expected admission health:**

```json
{"status":"ok","system":"TRU TICKETS","mode":"offchain-admission"}
```

**Latest public feature status from the operator's confirmed output:**

```json
{
  "admission": "database-atomic",
  "payments": "opt-in-verified-reconciliation",
  "payment_adapter_configured": true,
  "minting": "operator-approved-cli-only; chain-proof-required",
  "onchain_redemption": false
}
```

**Interpretation:** Active services and `payment_adapter_configured: true` confirm connectivity/configuration, **not** a confirmed real payment or completed mint.

### Apache routing

The production HTTPS vhost uses a fallback to the homepage. Without an explicit Tickets proxy, requests to `/tickets/api/health` can return **HTTP 200 HTML** from the homepage and appear superficially healthy.

The correct targeted vhost rule is:

```apache
ProxyPass        "/tickets/api/" "http://127.0.0.1:8795/" retry=0
ProxyPassReverse "/tickets/api/" "http://127.0.0.1:8795/"
```

On the verified `gw878` deployment, the vhost is `tokenizedrealutility.com-ssl.conf` on port 443. Insert the rule **once** and before conflicting general rewrite/fallback behavior. Your operator has already applied it; **do not re-add duplicates**. The unrelated phpMyAdmin overlapping-Alias warning does not prevent Apache `Syntax OK`.

For an origin-only test (bypassing Cloudflare while using HTTPS):

```bash
curl -skS --resolve tokenizedrealutility.com:443:127.0.0.1 \
  https://tokenizedrealutility.com/tickets/api/health \
  | python3 -m json.tool
```

Public and origin tests have both returned valid JSON in the latest operator logs. Ensure `/tickets/api/*` is not cached by Cloudflare and that auth-bearing requests are never shared through caches.

## Verification and acceptance testing

### Admission smoke test — completed locally

```bash
PATCH="$HOME/TRU_TICKETS_093_LIVE_05"
sudo python3 "$PATCH/tests/smoke_admission.py" \
  --base http://127.0.0.1:8795
```

The operator reported:

```text
TRU_TICKETS_LIVE_ADMISSION_SMOKE_TEST=PASS
TEST_REDEEM_FIRST=200 SECOND=409; CUSTOMER_TOKEN_NOT_PRINTED
```

This test **creates a real test event and consumes a test credential in the production admission database**. Do not run repeatedly on an event you intend to use for customers. The smoke script refused the public URL with a target-allowlist message; that was **not** a successful public redemption test. A separate two-phone gate test is still recommended.

### Real TRU payment verification — pending acceptance

Use a **known confirmed, ordinary TRU payment**, not a token transaction. The local adapter accepts a 64-hex-character txid:

```bash
read -rp "Confirmed TRU transaction ID: " TXID
if [[ "$TXID" =~ ^[0-9a-fA-F]{64}$ ]]; then
  curl -fsS "http://127.0.0.1:8796/tx/$TXID" \
    | python3 -m json.tool
else
  echo 'Invalid transaction ID'
fi
```

Check actual address, exact **integer atom** value, active-chain block hash/height and at least two confirmations against independently obtained Core/Explorer evidence. Follow with a **deliberately small test order** and verify one-time reconciliation, fulfillment, mismatching address/amount, pending confirmations, reused txid, and adapter failure responses.

An adapter reply of `{"error":"Unverified or unavailable"}` is **not a PASS**. Do not manually force fulfillment to bypass a rejected chain response.

### NFT/SFT minting — pending mainnet verification

The operator-only procedure is documented in `TRU_TICKETS_093_LIVE_05/README.md`. With an administrator-approved existing ticket, first perform read-only `prepare`, separately approve the mint, then use `verify` after chain confirmations. This may spend TRU, modify Core wallet state and broadcast an irreversible transaction; do **not** execute it casually or from a public process.

A confirmed mint proves token issuance, **not** delivery to the attendee or admission eligibility. No token-ownership validation occurs at the gate.

### Automated test suite

```bash
PATCH="$HOME/TRU_TICKETS_093_LIVE_05"
PYTHON="$HOME/.venvs/tru-tickets-tests/bin/python"

"$PYTHON" "$PATCH/tests/test_live.py"
"$PYTHON" "$PATCH/tests/test_mint.py"

sudo journalctl -u tru-tickets.service -n 40 --no-pager
sudo journalctl -u tru-tickets-adapter.service -n 40 --no-pager
```

Earlier patch's corrected test suite passed after Test Fix 04, including:

```text
TRU_TICKETS_FINAL_BACKEND_TEST=PASS
TRU_TICKETS_FINAL_INSTALL_TEST=PASS
```

Passing local fixtures is not equivalent to successful live Core RPC integration.

## Security and operational boundaries

- **Noncustodial payments:** venue receives TRU directly; server does not store customer wallet private keys.
- **Admin/gate separation:** organizer and gate have distinct long random secrets; the backend also has an independent signing secret.
- **Privileged Core RPC:** protect `/etc/tru-tickets-rpc.env` using restricted file permissions and dedicated service user; never print it in support logs or shell history.
- **Local ports:** keep 8795/8796 bound to loopback; expose only controlled HTTPS proxy routes. Do **not** expose the chain adapter publicly.
- **Single-use admission:** atomic SQLite updates prevent double check-in under concurrency. Back up the database consistently (SQLite WAL-aware) and protect against storage loss.
- **No unverified settlement:** check matching output, active chain, confirmations and one-time txid assignment; do not equate a link/txid with payment.
- **No ownership claim:** mint records, bearer tickets and admission records do not themselves prove that a guest owns a native token.
- **PWA limitations:** a cached ticket screen cannot authorize offline admission.
- **Public API hardening:** operate behind HTTPS, review key handling, request throttling, logging, cache-control, credential leakage, and authorized-access recovery before broad public sales.
- **Backups and rollback:** the LIVE 05 installer produces a backup under `/var/backups/tru-tickets-live/`; Apache changes have their own backup. Never blindly roll back a database containing newer paid orders or redeemed tickets.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| Public `/tickets/api/health` returns homepage HTML | Wrong/missing `ProxyPass` in HTTPS vhost or a general `FallbackResource`; test origin with `--resolve` |
| Admission service inactive | `sudo systemctl status tru-tickets.service` and its journal; check env and Python venv |
| Chain adapter returns unavailable | Verify txid is 64 hex; check adapter journal, actual local Core RPC connectivity, active-chain confirmations, correct RPC credential, and transaction type |
| QR appears valid but already redeemed | Expected when first redemption succeeded; do not override without an established operator procedure |
| Phone opens Tickets but cannot redeem | PWA cache can load while online API is unavailable; verify HTTPS endpoint and camera/browser support |
| TRU TICKETS missing in Desktop Toolbox | Confirm `src/tru_tickets_panel.h` and Toolbox tab registration, then **build/run the graphical Qt target**, not merely CLI targets |
| NFT minted but ticket still off-chain | By design: issuance and admission are separate; owner verification and on-chain redemption not supported |
| `apachectl -t` warns about phpMyAdmin Alias | Nonfatal unrelated warning if Apache reports `Syntax OK`; fix separately |

## Remaining production acceptance criteria

Before describing TRU TICKETS as a fully blockchain-integrated merchant ticketing product:

1. Confirm two **physical devices** redeem the same ticket sequentially and the second is rejected.
2. Verify one real confirmed TRU transaction through the adapter against independent chain evidence.
3. Verify one complete test paid-order flow through reconciliation and ticket fulfillment, including negative/replay cases.
4. Explicitly approve and verify a sample NFT/SFT issuance with installed TRU Core v0.09.3, checking resulting token metadata.
5. Review backup recovery, refund policy, reorganization handling, payment reconciliation, operational security and venue-specific requirements.

**Current claim supported by the operator logs:** TRU TICKETS has a publicly reachable admission API, working local single-use ticket redemption, and a running configured chain adapter. **Full real-payment and native-mint validation is still outstanding.**

---

**TRU TICKETS** · Built for the Tokenized Real Utility ecosystem.  
Digital admission first. Verifiable blockchain integrations only when proven on the live chain.
