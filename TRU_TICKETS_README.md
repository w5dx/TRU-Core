# TRU TICKETS

**Event tickets, QR-based admission, and one-time check-in for the TRU ecosystem**

[Open TRU TICKETS](https://tokenizedrealutility.com/tickets/) · [TRU Core](https://github.com/TokenizedRealUtility/TRU-Core) · [TRU PAY](https://tokenizedrealutility.com/pay/) · [TRU Explorer](https://tokenizedrealutility.com/explorer.html)

> **Release:** v0.09.3 — FINAL 03 website/backend package + TEST FIX 04.  
> **Current deployment state:** Website assets installed; local backend and installer tests passed. **The live admission service is not yet active** in the latest deployment logs. Native NFT/SFT minting and real-chain automatic payment verification are not yet enabled.

## What is TRU TICKETS?

TRU TICKETS is a web-based ticket issuance and gate admission application integrated with the TRU Toolbox ecosystem. An event organizer creates an event, issues digital tickets, and distributes unique QR links. At the venue, an authorized gate operator scans or enters a ticket and performs a **server-verified, single-use redemption**.

The current release is an **issuer-managed admission system**, backed by FastAPI and SQLite. Ticket signatures protect against forged ticket links; an atomic database update prevents a second successful redemption. This is **not** a fully blockchain-native NFT ticketing system. The optional payment-order workflow is intentionally disabled from reconciling payments until a trusted chain adapter is deployed and validated.

### Current capabilities

| Capability | Current implementation |
| --- | --- |
| Event creation | Organizer-authenticated; title, venue, date/time and ticket capacity |
| Digital ticket issuance | Unique signed bearer credentials; 1–25 per issuance request |
| Ticket links / QR | Shareable links, QR display, JSON ticket export |
| Public ticket validation | Server signature and issuer-database status check |
| Gate admission | Separate gate key; transactional one-time redemption |
| Capacity management | Prevents issuing more tickets than the event capacity |
| PWA | Installable mobile/desktop experience with offline static shell |
| Visual design | Gold-and-black theme, upgraded icons, favicons and sharing graphic |
| Payment orders | Organizer-controlled TRU amount/address orders; fulfillment after verified reconciliation |
| Blockchain payment reconciliation | **Not active** without a separately validated localhost adapter |
| NFT/SFT ticket minting | **Not implemented**; manual *unverified* evidence records only |
| On-chain redemption | **Not implemented** |

## 1. Start using TRU TICKETS

Visit **https://tokenizedrealutility.com/tickets/**. The static site may load before the admission server is activated. **Before conducting an event, check that the live API health endpoint returns JSON**; a `200 OK` containing the TRU homepage HTML is not a working admission API.

### For event organizers

1. Open **Organizer Studio** and enter the organizer/admin key. This is a privileged secret supplied by the server operator, not a public login.
2. Enter the **event title**, **venue**, **start time**, and **capacity**, then create the event.
3. Copy the resulting **event ID**.
4. For complimentary admission, issue between **1 and 25 tickets per request**. Each ticket gets its own unique signed credential.
5. Export the resulting ticket data if necessary, and deliver each ticket link **privately** to the intended guest. Anyone holding a bearer link may present it for entry.
6. Before the event, verify the tickets and test the gate check-in procedure with designated test credentials.
7. Review attendance and remaining capacity using the organizer event summary.

**Important:** Do not post bearer ticket URLs publicly or store ticket exports in a public Git repository. A ticket link is a transferable bearer credential, not proof of a specific guest's identity.

### For attendees

1. Open the ticket URL you received from the organizer on your phone.
2. Keep the ticket credential private until admission.
3. Present the QR code to gate staff. A gate operator must complete the server-side redemption; displaying a QR code does not itself guarantee admission.
4. The first authorized redemption changes the ticket status to **redeemed**. Further redemption attempts are denied.

### For gate staff

1. Open the **Gate Admission** section of TRU TICKETS.
2. Enter the separately issued **gate key**. Do not use the organizer/admin key.
3. Scan a QR code with a supported mobile browser or paste the ticket link/token.
4. Check the selected ticket and choose **Redeem**.
5. Admit only when the service reports **ADMISSION APPROVED**. A second attempt returns an **already redeemed** rejection (HTTP 409).
6. If network access or the admission API is down, do **not** treat a cached page, screenshot, or previously valid ticket as a fresh redemption. Use the venue's documented offline contingency process.

Browser camera scanning requires HTTPS, camera permission, and browser support for the `BarcodeDetector` API. Manual token entry is available when camera detection is unsupported.

## 2. Mobile app / PWA

TRU TICKETS is a progressive web app installed from the website; it is not a separate App Store application.

- **iPhone/iPad:** Open `/tickets/` in Safari → Share → **Add to Home Screen** (use the web-app option when shown).
- **Android:** Open `/tickets/` in Chrome → menu → **Install app** or **Add to Home screen**.
- **Desktop:** Use the install option in a supported browser, if presented.

The PWA can cache its **static interface**. Creating events, verifying live ticket status, reconciling payments, and redeeming admission **require the live backend**. Never claim an offline cache confirms admission or payment settlement.

The TRU Desktop Toolbox includes a launcher for the Tickets web application. Launcher source changes require rebuilding the graphical Toolbox binary; CLI-only builds do not demonstrate that the GUI was rebuilt.

## 3. System architecture

```text
Guest phone / Gate phone / Organizer browser
                  |
         HTTPS /tickets/  [PWA static site]
                  |
       HTTPS /tickets/api/*  [Apache reverse proxy]
                  |
          127.0.0.1:8795  [FastAPI / Uvicorn]
                  |
       /var/lib/tru-tickets/tickets.sqlite3
             (private SQLite DB)
                  |
   Optional localhost chain adapter (NOT ENABLED BY DEFAULT)
                  |
             TRU Core / Explorer
```

**Separation of concerns:** The public site is static; the admission server manages state and secret-backed authorization; Core remains separate. The current ticket redemption authority is the admission database, **not** the TRU blockchain.

### Key files

```text
TRU_TICKETS_093_FINAL_03/
├── install.py                        # compatibility, apply, backup, rollback
├── README.md                         # patch-specific instructions
├── backend/
│   ├── app.py                        # FastAPI admission and payment-order logic
│   └── requirements.txt
├── deploy/
│   ├── tru-tickets.env.example       # secret names (not real credentials)
│   ├── tru-tickets.service.example   # systemd unit template
│   ├── apache-proxy.conf.example     # Apache HTTPS proxy snippet
│   └── nginx-proxy.conf.example      # alternate Nginx snippet
├── site/
│   ├── index.html
│   ├── style.css
│   ├── app.js
│   ├── pwa.js
│   ├── sw.js
│   ├── manifest.webmanifest
│   ├── og-image.png
│   └── icons/
└── tests/
    ├── test_final.py
    ├── test_install.py              # repaired by TEST FIX 04
    ├── requirements-test.txt        # provided by TEST FIX 04
    └── fixtures/site/               # provided by TEST FIX 04
```

The separate `TRU_TICKETS_093_01` package contains the earlier Desktop Toolbox launcher source integration. `STYLE_SEO_02` manages Tickets-specific CSS/SEO and domain-level discovery metadata; `FINAL_03` upgrades website assets and backend logic without re-patching Core.

## 4. Install the website files (gw878)

**Prerequisite:** Tickets 093_01 and STYLE_SEO_02 have already been installed.

```bash
cd ~
unzip TRU_TICKETS_093_FINAL_03_PATCH.zip
PATCH="$HOME/TRU_TICKETS_093_FINAL_03"

python3 "$PATCH/install.py" check --site /var/www/tokenizedrealutility.com
sudo python3 "$PATCH/install.py" apply --site /var/www/tokenizedrealutility.com

node --check /var/www/tokenizedrealutility.com/tickets/app.js
node --check /var/www/tokenizedrealutility.com/tickets/sw.js
curl -I https://tokenizedrealutility.com/tickets/
```

The `check` mode does not change files. The installer reports a `BACKUP_MANIFEST` for rollback; preserve that exact path. Reapplication of identical content should be idempotent.

**Already confirmed on gw878:** `TRU_TICKETS_093_FINAL_03_APPLY=PASS`, with website backup manifest:

```text
/var/backups/tru-tickets-final/20261116T041158386703Z/manifest.json
```

That confirms file deployment only, not backend activation.

## 5. Install and activate the admission backend

> **This is the remaining production deployment step.** In the latest shared logs, `systemctl` reports `Unit tru-tickets.service could not be found`. The public API health request returned the main site's `text/html` homepage, not a Tickets API JSON response.

The following is an **initial installation procedure**, not a blind replacement procedure for an existing service. First inspect any previous `/opt/tru-tickets`, `/var/lib/tru-tickets`, and `/etc/tru-tickets.env` installations. Preserve all existing admission records and secrets.

### 5.1 Stage backend code

```bash
PATCH="$HOME/TRU_TICKETS_093_FINAL_03"
python3 "$PATCH/install.py" check --backend-dir /opt/tru-tickets
# Review proposed paths and existing database/service backups first.
sudo python3 "$PATCH/install.py" apply --backend-dir /opt/tru-tickets
```

This stages backend code; it does **not** automatically create or start systemd, configure Apache, or replace the database.

### 5.2 Create service user and private storage (first installation only)

```bash
sudo useradd --system --home /var/lib/tru-tickets --shell /usr/sbin/nologin tru-tickets 2>/dev/null || true
sudo install -d -o tru-tickets -g tru-tickets -m 0700 /var/lib/tru-tickets
sudo install -d -o root -g root -m 0755 /opt/tru-tickets
sudo python3 -m venv /opt/tru-tickets/.venv
sudo /opt/tru-tickets/.venv/bin/pip install -r /opt/tru-tickets/requirements.txt
```

If `venv` is unavailable, install the distribution's `python3-venv` package. Avoid global pip installs for production services.

### 5.3 Configure secrets

Create `/etc/tru-tickets.env` using `deploy/tru-tickets.env.example` as a reference. Supply **three different strong randomly generated secrets**:

```ini
TRU_TICKETS_ADMIN_KEY=<unique-organizer-secret>
TRU_TICKETS_GATE_KEY=<different-gate-secret>
TRU_TICKETS_SIGNING_KEY=<third-unique-signing-secret>
TRU_TICKETS_DB=/var/lib/tru-tickets/tickets.sqlite3
# Leave TRU_TICKETS_TX_LOOKUP_URL UNSET until adapter verification is complete.
```

Generate each secret separately with `python3 -c 'import secrets; print(secrets.token_urlsafe(48))'`. Store them using your normal secrets-handling process; don't paste them into Git, screenshots, or public support logs. Set the environment file ownership to `root:tru-tickets` and permissions to `0640`.

**Signing-key warning:** Changing `TRU_TICKETS_SIGNING_KEY` invalidates existing signed bearer tickets. Retain it securely through backups and migrations. Protect organizer and gate keys and rotate compromised credentials with an incident procedure.

### 5.4 Install the service

Review `deploy/tru-tickets.service.example` and your host's existing units before installation. For a first deployment:

```bash
sudo cp "$PATCH/deploy/tru-tickets.service.example" /etc/systemd/system/tru-tickets.service
sudo systemctl daemon-reload
sudo systemctl enable --now tru-tickets.service
sudo systemctl status tru-tickets.service --no-pager
curl -fsS http://127.0.0.1:8795/health
curl -fsS http://127.0.0.1:8795/status/features
```

The service binds to **127.0.0.1:8795**, runs with one worker, and persists SQLite state outside the website. Verify environment permissions and service security settings before activating it.

### 5.5 Connect the public API through Apache

In the **existing HTTPS VirtualHost** for `tokenizedrealutility.com`, preserve other site/proxy rules and add the paths from `deploy/apache-proxy.conf.example`:

```apache
ProxyPass "/tickets/api/" "http://127.0.0.1:8795/" connectiontimeout=3 timeout=15
ProxyPassReverse "/tickets/api/" "http://127.0.0.1:8795/"
```

Enable Apache proxy modules if not already enabled; do not duplicate conflicting proxy directives. Validate config **before** reloading:

```bash
sudo apachectl configtest
sudo systemctl reload apache2
curl -i https://tokenizedrealutility.com/tickets/api/health
curl -i https://tokenizedrealutility.com/tickets/api/status/features
```

**Healthy behavior:** `Content-Type: application/json` and a body similar to:

```json
{"status":"ok","system":"TRU TICKETS","mode":"offchain-admission"}
```

If you receive the TRU homepage HTML, a 404, or a Cloudflare page, the backend/proxy is not correctly routed. **Do not start event admission.**

## 6. Run tests (TEST FIX 04)

The original `FINAL_03` test package contained two portability problems: missing Python dependencies and a hard-coded `/mnt/data/...` development path. `TRU_TICKETS_093_TEST_FIX_04` repairs those tests without changing deployed website, Core, or backend behavior.

```bash
cd ~
unzip TRU_TICKETS_093_TEST_FIX_04_PATCH.zip
FIX="$HOME/TRU_TICKETS_093_TEST_FIX_04"
PATCH="$HOME/TRU_TICKETS_093_FINAL_03"

python3 "$FIX/install.py" check --patch-dir "$PATCH"
python3 "$FIX/install.py" apply --patch-dir "$PATCH"

python3 -m venv "$HOME/.venvs/tru-tickets-tests"
"$HOME/.venvs/tru-tickets-tests/bin/python" -m pip install \
  -r "$PATCH/tests/requirements-test.txt"

PYTHON="$HOME/.venvs/tru-tickets-tests/bin/python"
"$PYTHON" "$PATCH/tests/test_final.py"
"$PYTHON" "$PATCH/tests/test_install.py"
node --check "$PATCH/site/app.js"
node --check "$PATCH/site/sw.js"
```

**Verified by the operator on gw878:**

```text
TRU_TICKETS_FINAL_BACKEND_TEST=PASS
TRU_TICKETS_FINAL_INSTALL_TEST=PASS
```

A `StarletteDeprecationWarning` appeared during testing but did not fail either suite. These are **local automated tests**, including simulated payment adapter behavior; they do not certify the live API, real-chain transactions, NFT issuance, real users, or multiple venue devices.

### Required live acceptance test before admitting guests

1. Verify systemd unit is active and public `/tickets/api/health` returns JSON.
2. Create an event using the organizer key and a small capacity.
3. Issue one **test** ticket and open its link on a different device.
4. Have gate staff redeem the ticket with the separate gate key.
5. Attempt redemption again on the same or a different device; it must fail as **already redeemed**.
6. Confirm the event summary shows the correct issued/redeemed totals.
7. Test invalid signatures, nonexistent tickets, capacity limits, unauthorized organizer/gate requests, loss of network connectivity, and service restart persistence.
8. Back up and restore a **test database copy** to confirm the recovery procedure before using real admission data.

Do not conduct a paid event until venue operations, credential management, liability terms, and outage contingencies are reviewed.

## 7. Paid TRU ticket orders (staged, not live settlement)

The backend supports recording a ticket order with an event ID, TRU destination address, and exact amount in **atoms** (`100,000,000 atoms = 1 TRU`). The intended sequence is:

1. An authorized organizer creates an order.
2. The customer transfers TRU using their own self-custodial Toolbox.
3. The organizer submits the transaction ID for reconciliation.
4. The service queries a **trusted local transaction adapter** and checks exact destination/output amount, block hash and height, and at least **two confirmations**.
5. A transaction ID can settle at most one order in the database; duplicate settlement is rejected.
6. Once the order is paid, the organizer may **fulfill** it to issue one signed ticket (subject to capacity), then deliver the credential privately.

**Crucial:** `TRU_TICKETS_TX_LOOKUP_URL` is intentionally unset. No verified transaction adapter executable is included. As a result, automatic reconciliation returns an unavailable error and **must not be described as operational**. Neither a screenshot of a transaction nor a customer-supplied status JSON is acceptable proof of payment.

The future adapter must be locally hosted and validated against **actual TRU Core v0.09.3 RPC responses**—including output units, token outputs, coinbase handling, confirmation semantics, reorg behavior, and malicious/malformed responses. Avoid accepting payment based only on cached frontend status.

### NFT/SFT evidence vs. issuance

An organizer can record a ticket's purported native asset type, token ID and issuance transaction ID in the **unverified evidence registry**. This is **not** minting. It does not verify token existence, token ownership, transfer, redemption rights or asset state. Native NFT/SFT issuance requires a separately implemented and tested on-chain workflow.

## 8. API reference

Backend routes below are exposed publicly under `/tickets/api/` **only after** Apache proxy activation. Privileged routes require `X-Admin-Key` or `X-Gate-Key` as indicated.

| Method | API route | Access | Function |
| --- | --- | --- | --- |
| GET | `/health` | Public | Service health JSON |
| GET | `/status/features` | Public | Current feature flags |
| POST | `/events` | Admin | Create an event |
| GET | `/events` | Admin | List events |
| POST | `/events/{id}/tickets` | Admin | Issue 1–25 unique ticket credentials |
| GET | `/events/{id}/summary` | Admin | Capacity and redeemed totals |
| POST | `/verify` | Public | Validate signed ticket and current database state |
| POST | `/redeem` | Gate | Atomically redeem a ticket once |
| POST | `/orders` | Admin | Create a pending TRU payment order |
| GET | `/orders/{id}` | Public | Order status without the private ticket credential |
| POST | `/orders/{id}/reconcile` | Admin + adapter | Verify payment evidence; unavailable until adapter configured |
| POST | `/orders/{id}/fulfill` | Admin | Issue ticket after an order is paid |
| POST | `/token-evidence` | Admin | Record *unverified* NFT/SFT references |

API schema documents are intentionally disabled in the production app (`/docs`, `/redoc`, `/openapi.json`). Use the application and backend source to review request/response fields.

## 9. Security and operational requirements

- **No wallet private keys in the website or admission backend.** Customers sign TRU transactions in their own Toolbox.
- **Protect secrets:** Organizer, gate, signing, and server env credentials must not be committed, printed, or exposed to the browser beyond the authorized operator session.
- **Protect bearer credentials:** Ticket URLs confer admission rights to whoever possesses them; use private delivery and prevent unintended disclosure through logging, analytics or referrers.
- **Maintain a private database:** Store `/var/lib/tru-tickets/tickets.sqlite3` outside Apache's document root with restricted ownership. Use consistent SQLite backups (including WAL state as appropriate) and test restoration.
- **Do not blindly rotate the signing secret** while valid tickets exist. Plan invalidation and reissuance.
- **Restrict access and abuse:** Add web-server request-size limits, rate limiting, monitoring, and review of admin/gate authorization before large events.
- **No offline green light:** The service worker caches assets, not authoritative payment or redemption decisions.
- **Monitor the public API:** Check application health and service logs and distinguish a real API JSON response from a `200` homepage fallback.
- **Handle concurrency and outages:** The gate database enforces single use while connected. Venue operators need a safe contingency for connectivity loss.
- **Not trustless:** Organizer-issued credentials and database state are authoritative for this release; do not imply chain-enforced admission.

## 10. Troubleshooting

| Symptom | Likely explanation / action |
| --- | --- |
| `Unit tru-tickets.service could not be found` | Backend source may exist but systemd unit has not been installed; follow section 5 |
| Public `/tickets/api/health` returns homepage HTML | Apache proxy missing, misplaced, or rewritten; inspect VirtualHost and proxy rules |
| `ModuleNotFoundError: fastapi` in tests | Activate the isolated test venv and install `tests/requirements-test.txt` |
| Test references `/mnt/data/TRU_TICKETS_093_01/site` | Apply `TRU_TICKETS_093_TEST_FIX_04` to the FINAL_03 patch directory |
| `StarletteDeprecationWarning` | A dependency deprecation notice; verify tests actually print PASS |
| Mobile camera scanner unavailable | Browser lacks `BarcodeDetector`, camera permission denied, or not on HTTPS; paste the token manually |
| `401 Authorization required` | Missing/wrong organizer or gate secret |
| `409 Already redeemed` | Ticket was previously redeemed; deny duplicate entry |
| `409 Ticket capacity exceeded` | Event has no remaining issuance capacity |
| Payment reconciliation returns `503` | Trusted chain adapter is not configured or not reachable; do not fulfill as paid |
| NFT evidence says `unverified` | Expected: registry is not token minting/ownership validation |
| Old mobile icon or CSS persists | Reload page; installed PWAs may retain cached icons until refreshed or re-added |

## 11. Backups, rollback and upgrades

Every successful site/backend apply reports a **specific backup manifest**. Keep each manifest, and use the exact path it printed rather than guessing a timestamp.

```bash
PATCH="$HOME/TRU_TICKETS_093_FINAL_03"
sudo python3 "$PATCH/install.py" rollback \
  --manifest /var/backups/tru-tickets-final/EXACT-STAMP/manifest.json
```

Website and backend installs may have **different manifests**. The installer refuses to overwrite files modified since installation. Rollback restores patched files, **not** the SQLite database migrations or previously issued/redeemed tickets. Back up the DB before any backend upgrade, stop admission for a consistent migration window, and validate recovery before resuming.

Avoid committing local database files, backup manifests containing secrets, environment files, `.venv/`, ticket exports, or build-generated artifacts to GitHub.

## 12. Release readiness

| Milestone | Latest evidence |
| --- | --- |
| Website/PWA patch | Installed successfully on gw878 |
| Enhanced visual assets | Included in FINAL_03 website patch |
| Local backend test | **PASS** after TEST FIX 04 |
| Local installation test | **PASS** after TEST FIX 04 |
| Live `tru-tickets.service` | **Not installed** in latest operator log |
| Public API reverse proxy | **Not functional** in latest operator log (returned homepage HTML) |
| Live two-device QR redemption | **Not yet verified** |
| Verified real-chain TRU payment adapter | **Not implemented / not configured** |
| Native NFT/SFT minting and ownership checking | **Not implemented** |

**Release description to use publicly:** “TRU TICKETS v0.09.3 — issuer-managed digital event tickets, QR credentials, and single-use admission, with a mobile-ready PWA. Production admission activation is in progress. Blockchain-native ticket issuance and automatic TRU payment reconciliation are planned integrations.”

---

**TRU TICKETS** · Part of [Tokenized Real Utility](https://tokenizedrealutility.com/)  
*Create tickets. Verify admission. Prevent duplicate entry.*
