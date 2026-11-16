# 🎟️ TRU TICKETS

**Digital event admission, QR tickets, and one-time check-in — part of the Tokenized Real Utility ecosystem.**

[Open TRU TICKETS](https://tokenizedrealutility.com/tickets/) · [TRU website](https://tokenizedrealutility.com/) · [TRU Core](https://github.com/TokenizedRealUtility/TRU-Core)

> **Release scope — v0.09.3 application pilot:** TRU TICKETS currently issues organizer-managed, signed **bearer tickets** stored in a SQLite admission database. It **does not mint TRU NFTs/SFTs, verify ownership on-chain, take payments, or record admission on the blockchain**. The website may be online without its admission API being enabled. Do not use it for live admissions until the backend and gate workflow have been deployed and tested.

## Overview

TRU TICKETS allows an event organizer to create an event, issue unique digital admission links, and check a guest in once using a QR code. Guests can open their passes on a phone; authorized gate staff can scan or enter a code, verify it against the issuing service, and redeem it. A second redemption is rejected by an atomic SQLite transaction.

The public `/tickets/` website is responsive and installable as a Progressive Web App (PWA). The optional TRU Desktop Toolbox integration opens the same site rather than maintaining a separate ticket database or exposing wallet keys.

### Current capabilities

| Capability | Current status |
|---|---|
| Event creation, venue, start time and capacity | Implemented in admission API |
| Organizer event list and event summary | Implemented |
| Signed, unique ticket credentials | Implemented |
| Ticket batches | 1–25 per request; enforced event capacity |
| Shareable ticket links and QR codes | Implemented |
| Public ticket-status verification | Implemented; online API required |
| Authorized gate check-in | Implemented; online API required |
| Duplicate-admission protection | Atomic SQLite redemption; HTTP 409 on repeat |
| Native camera QR scanning | Where browser supports BarcodeDetector; manual fallback |
| Installable mobile / desktop PWA | Implemented |
| Static offline app shell | Implemented; not offline redemption |
| Native Desktop Toolbox launcher | Source integration included; rebuild required |
| Native TRU token minting or ownership proof | **Not implemented** |
| TRU PAY checkout and automatic ticket sales | **Not implemented** |
| Attendee identity verification, ticket email and refunds | **Not implemented** |

## How it works

```text
EVENT ORGANIZER                GUEST                          GATE STAFF
Create event                  Receive unique link             Scan / paste ticket
Set capacity           --->   Open mobile ticket     --->    Authenticate as gate operator
Issue ticket batch            Show QR code                     Redeem online, once
        |                           |                               |
        +---------------------------+-------------------------------+
                                    |
                        TRU TICKETS Admission API
                          FastAPI + SQLite (8795)
                        signed bearer credentials
                        atomic one-time redemption
```

**On-chain vs. off-chain:** The ticket admission service is currently off-chain. Its branding and optional Toolbox launcher are TRU ecosystem integrations, not proof that issuance or redemption was confirmed by TRU consensus.

## For event organizers

1. Visit **https://tokenizedrealutility.com/tickets/** and open **Organizer Studio**.
2. Enter your privately provisioned **organizer key** over HTTPS. Obtain it from the operator of your own TRU TICKETS installation; it is not a Toolbox recovery phrase.
3. Enter the event title, venue, start date/time, and ticket capacity (1–100,000).
4. Choose **Create Event**. Save the displayed **event ID**.
5. Choose how many tickets to issue, **1–25 per request**, and generate the batch. You cannot exceed the event's configured capacity.
6. Download/export and securely retain the issued ticket credentials, then send each unique URL or QR code only to its intended guest.
7. Use the organizer event list or summary to review issued/redeemed counts. The initial UI does not offer an email delivery service or a lost-token recovery dashboard.

**Treat exported ticket links as sensitive bearer credentials.** Anyone with a valid unredeemed link may present it for admission.

## For guests

1. Open your privately shared ticket URL. It uses a fragment such as `https://tokenizedrealutility.com/tickets/#ticket=...`.
2. The web application can display your ticket and QR code. Select **Check Ticket Status** while online to query the issuer database.
3. Present the QR code at the event entrance, or provide the ticket code to authorized staff.
4. After successful check-in, the status becomes **redeemed** and the same credential cannot be redeemed again.

A shared QR code does **not** prove the presenter is the named purchaser or legal ticket owner. Organizers should establish any required identity-check policy separately.

## For gate staff

1. Open the site's **Gate Check-in** screen over HTTPS.
2. Enter the separately provisioned **gate key** (different from the organizer key).
3. Scan the ticket QR code with a supported camera/browser, use a compatible scanner, or paste the ticket URL/code.
4. Check the event and ticket information, then click **Redeem Admission**.
5. Admit only when the service confirms **ADMISSION APPROVED**. A second redemption produces **HTTP 409 — Already redeemed**. Invalid, unavailable, or timed-out results must not be interpreted as approval.

The ordinary phone camera can open a ticket link for **public verification**; it does not automatically grant permission to redeem it. Gate check-in requires online access and gate authorization.

## Install on a phone or computer

TRU TICKETS is a Progressive Web App hosted at [tokenizedrealutility.com/tickets/](https://tokenizedrealutility.com/tickets/).

- **iPhone/iPad:** Open in Safari → Share → **Add to Home Screen**. Choose an app-style experience where your OS offers it.
- **Android:** Open in Chrome or another compatible browser → **Install app** or **Add to Home screen**.
- **Desktop:** In Chrome/Edge or a supported browser, use the site installation control when available.

The PWA contains a web manifest, install icons, a service worker and a cached static interface. **Event verification, ticket issuance, and redemption always require the live API; admission API responses are not cached for offline approval.** Some devices need the old shortcut removed and re-added before updated icons appear.

## Desktop TRU Toolbox

The Patch 01 source integration adds **TRU TICKETS** to the native Toolbox launcher/navigation in both `NEW_TRU` and `TRU-Core`. It opens the public website in the default browser. There is no bundled ticket database, automatic login, or transfer of wallet keys to the website.

Updated desktop applications require a **rebuild and packaging** using the normal Linux, Windows and macOS release process. Merely applying the source patch does not update already installed binaries.

## Technology and deployment

| Layer | Component |
|---|---|
| Public interface | Static HTML, CSS and JavaScript at `/tickets/` |
| Mobile installation | PWA manifest, service worker and install icons |
| Admission backend | Python FastAPI with SQLite |
| Private backend listener | `127.0.0.1:8795` |
| Public API route | `/tickets/api/` proxied to the backend |
| Front-end authentication | Operator-entered key sent in `X-Admin-Key` or `X-Gate-Key` request header |
| Credential signature | HMAC-SHA256-based signed bearer token |
| Ticket storage | Persistent SQLite database, WAL mode |
| Desktop integration | Qt Toolbox launcher header and navigation |
| Blockchain consensus | Not modified or required for admission pilot |

### Relevant project files

```text
TRU_TICKETS_093_01/
├── install.py
├── README.md
├── site/
│   ├── index.html
│   ├── style.css
│   ├── app.js
│   ├── pwa.js
│   ├── sw.js
│   ├── manifest.webmanifest
│   └── icons/
├── desktop/tru_tickets_panel.h
├── backend/
│   ├── app.py
│   └── requirements.txt
├── deploy/
│   ├── tru-tickets.service.example
│   ├── apache-proxy.conf.example
│   └── nginx-proxy.conf.example
└── tests/test_app.py

TRU_TICKETS_093_STYLE_SEO_02_PATCH/
├── install.py
├── README.md
└── assets/               # redesigned CSS, icons, favicon, social art and SEO
```

The website files live under `/var/www/tokenizedrealutility.com/tickets/`. The admission backend is installed separately (typically `/opt/tru-tickets` and `/var/lib/tru-tickets`). **Do not put its database or secrets in the public web root or Git repository.**

## Administrator deployment guide (gw878)

### 1. Install/check application and Toolbox launcher (Patch 01)

After extracting `TRU_TICKETS_093_01_PATCH.zip` into your home directory:

```bash
PATCH="$HOME/TRU_TICKETS_093_01"

# Read-only compatibility test
python3 "$PATCH/install.py" check \
  --root "$HOME/NEW_TRU" \
  --root "$HOME/TRU-Core" \
  --site /var/www/tokenizedrealutility.com

# Only if compatibility PASS: install optional Toolbox launchers
python3 "$PATCH/install.py" apply \
  --root "$HOME/NEW_TRU" \
  --root "$HOME/TRU-Core"

# Install static website and PWA
sudo python3 "$PATCH/install.py" apply \
  --site /var/www/tokenizedrealutility.com
```

`check` changes no files; `apply` reports a backup manifest. The installer does **not** install the admission backend, change consensus/RPC, or restart Core.

### 2. Apply the visual, PWA, icons and SEO update (Patch 02)

Patch 02 requires the Patch 01 website to exist:

```bash
PATCH2="$HOME/TRU_TICKETS_093_STYLE_SEO_02_PATCH"
python3 "$PATCH2/install.py" check --site /var/www/tokenizedrealutility.com
sudo python3 "$PATCH2/install.py" apply --site /var/www/tokenizedrealutility.com
```

The patch installs the redesigned Tickets stylesheet, PWA artwork and updated manifest, favicon and Open Graph metadata, service-worker asset-cache version, and Tickets `llms.txt`. It **preserves and updates** the existing domain-root `robots.txt`/`llms.txt` rather than replacing rules for other TRU applications. It does not alter the backend or launch a service.

### 3. Install the backend deliberately (not automatic)

The backend should run on a suitably provisioned production host, not the resource-constrained 2 GB Debian backup. From Patch 01:

```bash
PATCH="$HOME/TRU_TICKETS_093_01"
sudo useradd --system --home /var/lib/tru-tickets --shell /usr/sbin/nologin tru-tickets || true
sudo install -d -m 0700 -o tru-tickets -g tru-tickets /var/lib/tru-tickets
sudo install -d -m 0755 /opt/tru-tickets
sudo install -m 0644 "$PATCH/backend/app.py" /opt/tru-tickets/app.py
sudo install -m 0644 "$PATCH/backend/requirements.txt" /opt/tru-tickets/requirements.txt
sudo python3 -m venv /opt/tru-tickets/.venv
sudo /opt/tru-tickets/.venv/bin/pip install -r /opt/tru-tickets/requirements.txt
```

Generate **three independent, unique secrets** (do not share output or commit them):

```bash
python3 - <<'PY'
import secrets
for key in ('TRU_TICKETS_ADMIN_KEY', 'TRU_TICKETS_GATE_KEY', 'TRU_TICKETS_SIGNING_KEY'):
    print(f'{key}={secrets.token_urlsafe(48)}')
PY
```

Store the generated values in root-owned `/etc/tru-tickets.env` along with:

```dotenv
TRU_TICKETS_DB=/var/lib/tru-tickets/tickets.sqlite3
```

Apply restrictive permissions and start the supplied service template:

```bash
sudo chown root:root /etc/tru-tickets.env
sudo chmod 0600 /etc/tru-tickets.env
sudo cp "$PATCH/deploy/tru-tickets.service.example" /etc/systemd/system/tru-tickets.service
sudo systemctl daemon-reload
sudo systemctl enable --now tru-tickets
sudo systemctl status tru-tickets --no-pager
curl -fsS http://127.0.0.1:8795/health
```

The backend refuses startup if credentials are missing, insufficiently long, or duplicated. If systemd fails, inspect `sudo journalctl -u tru-tickets --no-pager -n 80` and the actual service configuration before changing anything else.

### 4. Reverse proxy `/tickets/api/` via HTTPS

For production `gw878`, review the supplied `deploy/apache-proxy.conf.example`. Add these directives **inside the appropriate existing HTTPS VirtualHost**, after confirming they do not conflict with existing routes:

```apache
ProxyPass "/tickets/api/" "http://127.0.0.1:8795/" connectiontimeout=3 timeout=15
ProxyPassReverse "/tickets/api/" "http://127.0.0.1:8795/"
```

Apache needs `mod_proxy` and `mod_proxy_http`. Keep the backend bound to localhost; do not expose port 8795 publicly. Validate before reload:

```bash
sudo apache2ctl configtest
sudo systemctl reload apache2
curl -fsS https://tokenizedrealutility.com/tickets/api/health
```

Expected health JSON includes `"status":"ok"`, `"system":"TRU TICKETS"` and `"mode":"offchain-admission"`.

**Production controls still required:** HTTPS, request-rate limits, body-size limits, secure handling of organizer/gate headers, appropriate proxy logs, system monitoring and reliable backups. Do not put secrets or ticket credentials into URLs, logs, analytics or screenshots. The ticket link deliberately uses a fragment so its token is not sent in the initial page request.

### 5. Validate static files and service

```bash
SITE=/var/www/tokenizedrealutility.com
node --check "$SITE/tickets/app.js"
node --check "$SITE/tickets/sw.js"
python3 -m json.tool "$SITE/tickets/manifest.webmanifest" >/dev/null

for path in \
  /tickets/ \
  /tickets/style.css \
  /tickets/manifest.webmanifest \
  /tickets/sw.js \
  /tickets/og-image.png \
  /tickets/icons/icon-192.png \
  /tickets/icons/icon-512.png \
  /tickets/llms.txt \
  /robots.txt \
  /llms.txt
 do
  curl -sS -o /dev/null -w "$path : HTTP %{http_code}\n" \
    "https://tokenizedrealutility.com$path"
 done

curl -i --max-time 10 https://tokenizedrealutility.com/tickets/api/health
```

Static files returning 200 do **not** establish that event issuance or admission is operational. You must also receive a healthy response from `/tickets/api/health` and complete a disposable event/ticket check-in test.

## HTTP API reference

All public paths are prefixed with `/tickets/api/`; local testing on port 8795 uses the paths without that prefix.

| Method | Endpoint | Authorization | Description |
|---|---|---|---|
| GET | `/health` | None | Service health |
| POST | `/events` | `X-Admin-Key` | Create event |
| GET | `/events` | `X-Admin-Key` | List latest events |
| POST | `/events/{event_id}/tickets` | `X-Admin-Key` | Issue ticket batch |
| GET | `/events/{event_id}/summary` | `X-Admin-Key` | Capacity and redemption counts |
| POST | `/verify` | None | Verify a signed ticket credential and its status |
| POST | `/redeem` | `X-Gate-Key` | Atomically redeem one ticket |

The API expects JSON bodies and uses HTTP errors for failed authentication, invalid tokens, missing events or exceeded capacity, and duplicate redemption.

## Security and limitations

- **Bearer tickets:** Possession of a valid token is sufficient to present it; this is not legal identity validation. A leaked or forwarded token may be used by someone else.
- **One-time online check-in:** SQLite serializes concurrent redemption attempts; it does not permit secure offline admissions across multiple gates.
- **Separate operator credentials:** Admin and gate keys are distinct, but this pilot does not include individual operator accounts, per-device revocation or complete audit trails.
- **Signing-key durability:** Changing `TRU_TICKETS_SIGNING_KEY` will invalidate previously issued ticket signatures unless a separate rotation mechanism is implemented. Back up the secret securely.
- **Database durability:** Back up the SQLite database consistently, including WAL state as appropriate. Do not use ephemeral storage or multiple independent authoritative databases.
- **No automatic paid ticketing:** TRU PAY is not integrated into ticket purchases or settlements. Confirm funds, sales tax, refund and event policies independently.
- **No NFT ownership:** Native TRU issuance, transfer, revocation, chain reorg handling, and current-owner checks are future work. Do not advertise this pilot as confirmed TRU NFT admission.
- **No offline redemption:** The PWA caches presentation assets, never successful admission responses.
- **No API crawling protection from robots.txt:** Search-engine directives are not authentication or access control.
- **Sensitive operational data:** Do not publish real ticket tokens, signing keys, operator keys, or private attendance data in repositories or shared documentation.

## Troubleshooting

| Symptom | Likely issue / first check |
|---|---|
| Website loads, but creating an event fails | Admission backend or `/tickets/api/` proxy isn't running; check `/tickets/api/health` |
| Organizer gets HTTP 401 | Incorrect/missing `X-Admin-Key` or wrong backend environment |
| Gate gets HTTP 401 | Incorrect/missing `X-Gate-Key` |
| Ticket shows invalid signature | Corrupted token or mismatched/rotated signing secret |
| Ticket shows HTTP 409 | Ticket already redeemed; deny duplicate admission |
| Ticket issuance exceeds capacity | Event's hard capacity has been reached |
| Camera button not available | Browser lacks `BarcodeDetector` or camera permission; paste code or use compatible scanner |
| Offline mobile app shows UI but can't check in | Expected: all verification/redemption requires the live API |
| Old icon or styling | Hard refresh; inspect service worker; reinstall home-screen shortcut if necessary |
| Desktop Toolbox does not show Tickets | Rebuild and reinstall Toolbox from patched sources |
| Static files return HTTP 200 but event actions fail | Static files do not confirm backend deployment |

For backend logs:

```bash
sudo systemctl status tru-tickets --no-pager
sudo journalctl -u tru-tickets --no-pager -n 80
curl -i http://127.0.0.1:8795/health
curl -i https://tokenizedrealutility.com/tickets/api/health
```

## Validation and release readiness

The Patch 01 package includes tests for event creation, capacity enforcement, signed token verification, gate authentication, and concurrent double-redemption. The Patch 02 package includes install/rollback checking for the visual assets and metadata. **These development checks do not replace live production testing.**

Before using TRU TICKETS at a real event, complete a full organizer-to-guest-to-gate dry run, an unauthorized-access test, a two-gate simultaneous redemption test, a recovery drill for the SQLite database and signing key, mobile PWA tests, and HTTPS proxy and rate-limit checks.

## What's next?

Future releases can explore TRU-native NFT/SFT admissions, Toolbox token ownership verification, optional TRU PAY checkout, transfer and revocation controls, authenticated staff accounts, buyer support and ticket delivery, refund handling, more robust audit logs, and appropriately reviewed on-chain admission attestations.

These are **planned concepts**, not features of the current admission pilot.

## Project links

- **TRU TICKETS:** https://tokenizedrealutility.com/tickets/
- **Tokenized Real Utility:** https://tokenizedrealutility.com/
- **TRU Core:** https://github.com/TokenizedRealUtility/TRU-Core
- **TRU PAY:** https://tokenizedrealutility.com/pay/
- **TRU PROOF:** https://tokenizedrealutility.com/proof/

---

**TRU TICKETS — Issue. Present. Verify. Admit once.**

*Powered by the TRU ecosystem. Ticket admission in this version is operated through an independent issuer database.*
