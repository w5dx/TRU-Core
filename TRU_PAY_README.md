<div align="center">

# 🧰 TRU PAY

### Request TRU. Keep your keys.

**Noncustodial payment requests • QR-code sharing • On-chain transfer checks • Installable web app**

[**Open TRU PAY**](https://tokenizedrealutility.com/pay/) · [TRU Toolbox](https://tokenizedrealutility.com/wallet.html) · [TRU Network](https://tokenizedrealutility.com/) · [TRU Core](https://github.com/TokenizedRealUtility/TRU-Core)

**TRU PAY v0.09.3 application series**

</div>

---

## Overview

**TRU PAY** is a browser-based, noncustodial payment-request application for **Tokenized Real Utility (TRU)**. Merchants can create a shareable request for a specified amount of TRU, and customers can use their own TRU Toolbox to send funds directly to the merchant's address.

Once a transaction has been broadcast, the parties can enter its transaction ID in TRU PAY to check the destination, amount, and blockchain confirmation count using the public TRU Explorer.

TRU PAY also runs as an **installable Progressive Web App (PWA)** on supported phones and computers. A Desktop Toolbox launcher opens the same site, so there is one browser application to maintain.

> **Product scope:** TRU PAY is currently a **payment-request builder and manual blockchain-transfer checker**, **not** a custodial wallet, payment processor, automated merchant settlement service, or hosted invoice database. Creating a request does not collect funds or prove that an order has been paid.

## Features

| Feature | What it does |
| --- | --- |
| Noncustodial payments | Payments go directly to the address provided by the merchant. The site never takes custody. |
| No account required | Create and view requests without merchant registration or connecting a wallet. |
| Payment request links | Generate shareable URLs containing the address, amount, request ID, and optional memo. |
| QR codes | Display a QR code for opening a payment-request link on another device. |
| Share and export | Copy link, receiving address, or amount; use device sharing; print a request. |
| Transaction verification | Look up a supplied TRU transaction ID and compare a single native-TRU output to the requested destination and exact amount. |
| Confirmation states | Report matching transfers with 0–1 confirmations as **pending** and matching transfers with at least **2 confirmations** as **confirmed** for this check. |
| Verification record | Download a JSON record of the current client-side observation. |
| Desktop integration | Open TRU PAY from the TRU Desktop Toolbox workspace. |
| PWA installation | Add TRU PAY to a supported home screen or install it as a desktop web app. |
| Offline app shell | Reopen cached static interface assets without network access. **Blockchain verification always requires the network.** |
| Search and app metadata | PWA icons, favicon, manifest, `robots.txt`, `llms.txt`, and sitemap integration. |

## Getting started — merchants

1. Visit **[tokenizedrealutility.com/pay/](https://tokenizedrealutility.com/pay/)** or launch **TRU PAY** from Desktop Toolbox.
2. Enter a TRU receiving address that **you control**.
3. Enter the exact amount in TRU (up to eight decimal places).
4. Optionally enter an order or invoice description. Avoid private information; the memo is included in the shareable URL.
5. Select **Create payment request**.
6. Share the generated link or QR code with the customer. You can also copy the amount and address separately or print the request.
7. After the customer sends TRU, obtain the **transaction ID (TXID)** and use **Verify a transfer** to compare the transaction with your request.
8. Check confirmations and reconcile the payment independently before releasing goods or services.

**Example:** A merchant requests **0.25000000 TRU** for order `#1042`. The application creates a link and a QR code showing the requested payment details. The merchant does **not** receive funds simply by creating or sharing that link.

### Request-link contents

A typical request has this structure (the values below are illustrative placeholders, not a valid payment request):

```text
https://tokenizedrealutility.com/pay/?to=TRU_RECEIVING_ADDRESS&amount=0.25000000&invoice=REQUEST_ID&memo=Order%201042
```

| Query parameter | Meaning |
| --- | --- |
| `to` | Merchant receiving address |
| `amount` | Requested TRU amount |
| `invoice` | Randomly generated request identifier |
| `memo` | Optional description |

**Important:** The link is editable and is **not cryptographically signed**. The generated request ID identifies a browser-created request; it is not an on-chain invoice record, a reservation, or replay protection. Always check the address and amount before authorizing a transfer. The QR encodes the **web page URL**, not a native `tru:` payment URI.

## Paying a request — customers

1. Open the merchant's TRU PAY link or scan its QR code using your phone camera.
2. Review the receiving address, TRU amount, and description.
3. Open **TRU Toolbox** (desktop or web) or another compatible TRU wallet under your control.
4. Create a normal TRU transfer to the displayed address for the exact requested amount. Confirm all details in the wallet before signing.
5. Broadcast the transaction through your connected TRU node/gateway.
6. Copy the resulting TXID. Provide it to the merchant, or enter it in the request page to check the transfer.
7. Wait for network confirmations and follow the merchant's independent settlement procedures.

TRU PAY **does not connect to your wallet, sign transactions, initiate transfers, or ask for keys**. You perform payment inside your own wallet.

## Checking a transaction

The **Verify a transfer** section accepts a **64-character hexadecimal TRU transaction ID**. When online, the web app requests:

```http
GET /api/transaction/<TXID>
```

It checks the returned transaction against the active payment request:

- Transaction ID matches the requested lookup.
- The transaction contains **one native-TRU output** whose address and **atomic amount** exactly match the request (not a sum of multiple outputs).
- Token outputs and `OP_RETURN` outputs do not qualify.
- Coinbase transactions do not qualify.
- Confirmation count is present and valid; confirmed results require block-height and block-hash evidence in the Explorer response.

| Result | Meaning |
| --- | --- |
| **Confirmed** | The observed transaction contains a matching output and reports **2 or more** confirmations with the expected block evidence. |
| **Pending** | The observed transaction contains a matching output but currently reports **0 or 1** confirmation. |
| **Mismatch / error** | No exact matching output, invalid response or TXID, or missing verification evidence. |
| **Unavailable / timeout** | The Explorer could not be reached or did not respond in time; this is **not evidence that payment failed**. |

The app performs this lookup on demand; it does not continuously watch addresses. It uses the website's same-origin TRU Explorer rather than a hidden third-party payment processor. Downloadable JSON verification records describe a **client-side observation**, not a bank-style receipt or a server-authenticated settlement certificate.

> **Very important:** A matching transaction can be shown against **multiple requests** that reuse the same destination and amount. TRU PAY cannot establish that a payment belongs exclusively to a particular order, who sent it, or whether it has already been allocated elsewhere. Merchants should use unique receiving addresses per order when possible and keep their own reconciliation records. Do not automatically fulfill orders based only on this page or its downloaded JSON.

## Install TRU PAY as an app (PWA)

TRU PAY is a mobile-friendly website with a PWA manifest and scoped service worker. Installation requires a supported browser and HTTPS.

### iPhone and iPad

1. Open **https://tokenizedrealutility.com/pay/** in **Safari**.
2. Tap **Share**.
3. Choose **Add to Home Screen** and use the web-app option if offered.
4. Open the new **TRU PAY** icon from your Home Screen.

### Android

1. Open the site in **Chrome** or another compatible browser.
2. Choose **Install app** or **Add to Home screen** from the browser menu (or use the site's install control when available).
3. Launch TRU PAY from its icon.

### Desktop

Open the site in a supported Chromium-based browser, such as Chrome or Edge, and select the browser's **Install app** option if available. The regular website works without installation.

### Offline behavior

The service worker caches only a known set of TRU PAY static app resources. This can allow the request interface and a URL-encoded request to be viewed when the network is unavailable.

- **Works offline where already cached:** opening the app shell, drafting a request, and reading request parameters already included in a link.
- **Requires internet:** first-time loading, broadcasting payments in Toolbox, transaction lookup, confirmation counts, live balance information, and all blockchain verification.
- **Never cached by the TRU PAY service worker:** `/api/` responses, Core RPC, transaction results, and per-invoice URLs.

An offline page or previously generated QR code **must never be mistaken for confirmation of a payment**.

## Desktop Toolbox integration

TRU PAY also appears as a workspace/launcher in the v0.09.3 TRU Desktop Toolbox source integration. Selecting it launches the hosted TRU PAY website in the system browser.

This design avoids duplicating payment-request logic across desktop platforms and keeps signing and private-key operations in Toolbox. Installing a source patch does **not** update an already-built desktop executable; Linux, Windows, and macOS packages must be rebuilt from the updated source before the new launcher appears.

## Technical architecture

```text
MERCHANT                             CUSTOMER
  |                                      |
  | Creates request                      | Opens URL / scans QR
  v                                      v
TRU PAY WEB APP  ------------------> TRU TOOLBOX / WALLET
  |                                      |
  | URL, address, amount                  | Signs and broadcasts TRU
  |                                      v
  |                                  TRU NETWORK
  |                                      |
  | Enter TXID <-------------------------+
  v
TRU EXPLORER API
  |
  +-- Read transaction outputs
  +-- Match receiving address + exact amount
  +-- Report confirmations
  +-- Download local verification JSON
```

### Application components

```text
/pay/
├── index.html                 # Payment request and verification UI
├── style.css                  # Responsive navy/cyan/violet/gold visual design
├── app.js                     # Local request building, sharing and browser logic
├── verification.js            # Exact-output and confirmation matching
├── pwa.js                     # PWA registration/installation interface
├── sw.js                      # Static-only, pay-scoped service worker
├── manifest.webmanifest       # Installed app name, icons, scope and theme
├── icons/                     # Favicons, touch and maskable app icons
├── llms.txt                   # Optional app-specific AI discovery text
└── robots.txt                 # App-specific information (root rules take precedence)
```

The app also uses the site's shared `/qrcode.min.js`. Domain-root `/robots.txt`, `/llms.txt`, and `/sitemap.xml` are managed as part of website deployment.

### Amounts and addresses

- TRU amounts allow up to **8 decimal places**.
- **1 TRU = 100,000,000 atoms**.
- The frontend checks an address's expected **`T` + 33 Base58-character shape**, but **does not prove ownership or fully validate its checksum**. Verify receiving addresses independently.
- Verification compares atomic integer values, avoiding ordinary floating-point rounding in payment matching.
- The application does **not** require a new consensus opcode, a new Core RPC method, or an additional backend daemon.

## Self-hosting and deployment

TRU PAY is deployed as **static website files** under the production site. The manual verification feature depends on an existing compatible same-origin TRU Explorer endpoint; static hosting alone is insufficient for online verification.

**Requirements:**

- HTTPS web hosting and a static `/pay/` route.
- Shared QR-code library at `/qrcode.min.js` (or a reviewed adjustment to asset references).
- A compatible TRU Explorer endpoint at `/api/transaction/<TXID>` returning the transaction data expected by `verification.js` (including TXID, outputs, confirmations, and confirmed-block evidence).
- Correct static asset serving for the service worker, manifest, JavaScript, and icons.
- A secure HTTPS origin for service worker registration and browser cryptography.

### Production installation history

The v0.09.3 application was added incrementally:

| Patch | Purpose | Location |
| --- | --- | --- |
| `TRU_PAY_093_01_PATCH` | First payment request builder and Desktop Toolbox launcher | `NEW_TRU` / `TRU-Core` source + website |
| `TRU_PAY_093_02_PATCH` | Redesigned interface and user experience | Website |
| `TRU_PAY_093_FINAL_03` | Manual TXID verification and updated Toolbox launcher wording | `NEW_TRU` / `TRU-Core` source + website |
| `TRU_PAY_093_PWA_04_PATCH` | Installable PWA, offline shell and app icons | Website |
| `TRU_PAY_093_SEO_ICONS_05_PATCH` | Supplied premium icons, metadata, sitemap and cache refresh | Website |

**Do not run earlier patch installers over a newer deployment.** Each installer validates a specific source or website baseline. If distributing the current implementation as a new standalone repository, publish the **final deployed files** and maintain a single current installation process rather than requiring new users to chain historical patches.

### Inspect an existing gw878 deployment

```bash
SITE=/var/www/tokenizedrealutility.com

# Basic file checks
ls -la "$SITE/pay"
node --check "$SITE/pay/app.js"
node --check "$SITE/pay/verification.js"
node --check "$SITE/pay/pwa.js"
node --check "$SITE/pay/sw.js"
python3 -m json.tool "$SITE/pay/manifest.webmanifest" >/dev/null

# Public endpoints
for path in \
  /pay/ \
  /pay/verification.js \
  /pay/manifest.webmanifest \
  /pay/sw.js \
  /pay/icons/icon-192.png \
  /pay/icons/icon-512.png \
  /pay/llms.txt \
  /robots.txt \
  /llms.txt \
  /sitemap.xml
do
  curl -sS -o /dev/null -w "$path : HTTP %{http_code}\n" \
    "https://tokenizedrealutility.com$path"
done
```

Expected for deployed paths is typically **HTTP 200**. A healthy HTTP response doesn't by itself establish that payment verification or PWA installation works end-to-end. Check behavior in a browser and against a known TRU transaction.

### Desktop source integration

The v0.09.3 source patch integrates the TRU PAY launcher with the existing Toolbox navigation. The relevant files include:

```text
src/desktop_panel.cpp
src/tru_toolbox_091.h
src/tru_pay_panel.h
```

Rebuild using the repository's existing Qt release process after installation. TRU PAY does not require rebuilding the running TRU Core node solely to update the static website.

### Rollback

The patch installers create backups or manifest files before changing files. **Use the exact `BACKUP` or `BACKUP_MANIFEST` path printed during your installation**; do not substitute example timestamps.

For example, the PWA and SEO patch installers accept a manifest-based rollback:

```bash
sudo python3 "$HOME/TRU_PAY_093_SEO_ICONS_05_PATCH/install.py" rollback \
  --manifest /var/backups/tru-pay-seo-icons/<ACTUAL_BACKUP_ID>/manifest.json
```

Rollback is guarded against overwriting later changes. Restoring earlier static assets may not immediately clear icons or service workers already cached on users' devices.

## Security and privacy

TRU PAY is intended to minimize key exposure, but correct payment operations remain the responsibility of the sending and receiving parties.

- **Never enter private keys, seed phrases, wallet passwords, or RPC credentials into the TRU PAY website.**
- The payment page does not hold funds, sign transactions, or submit payments.
- Payment-request URLs contain their own address, amount, request ID, and optional memo. **Treat them as public**; do not include customer names, confidential orders, or sensitive financial information.
- The request ID is not a secure authorization token, payment reservation, or proof of ownership.
- QR codes are conveniences, not authenticated settlement evidence; malicious or edited links may specify a different address.
- A downloaded verification JSON file can be modified by its holder and should not be relied on as an authenticated payment receipt.
- The manual matching routine does not prevent the same transaction from being claimed against multiple invoices.
- Blockchain data and confirmations may change, particularly before finality policy is met. The two-confirmation status is an application threshold, **not a guarantee against chain reorganizations**.
- The PWA service worker is limited to static resources; payment checks must use fresh network responses.
- `robots.txt` is not access control. Do not rely on crawler exclusion to conceal private invoice data.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| TRU PAY page does not load | Web hosting, DNS/Cloudflare, HTTPS, `/pay/` routing, browser network. |
| QR code is missing | Check `/qrcode.min.js` availability and browser console errors. A copyable link may still work. |
| Invalid TRU address | Address must be in the expected `T`-prefixed Base58 form; check the copied address against Toolbox. |
| Amount rejected | Enter a positive value with no more than eight decimal places. |
| Transaction not found | Verify TXID, node synchronization, and that `/api/transaction/<TXID>` is reachable. |
| Verification mismatch | Check the payment destination, exact atomic amount, and whether the output is a native-TRU output. |
| Transaction pending | Recheck when more blocks have confirmed it; a matching output with 0–1 confirmations is not marked confirmed. |
| Browser verification times out | Check production Core/Explorer availability and server/API latency. The client uses a limited request timeout. |
| App won't install | Use HTTPS, a supported browser, the PWA manifest, service worker, and valid icon paths. On iOS, use Safari → Share → Add to Home Screen. |
| Old app icon persists | Reopen after service worker update; if necessary, remove and re-add the home-screen app. |
| Offline check doesn't work | This is expected: transaction verification is online-only. |
| TRU PAY launcher absent from Desktop Toolbox | Rebuild/reinstall Desktop Toolbox from the patched source. |

## Testing checklist

Before promoting new changes, verify at least:

- [ ] Merchant can create a request with a valid address and amount.
- [ ] Invalid address and malformed/zero amounts are refused.
- [ ] Link opens the same address, amount, request ID, and memo on another device.
- [ ] QR scanner opens the correct URL.
- [ ] Copy, share, print, and new-request controls work.
- [ ] A known matching TXID returns the correct confirmation state.
- [ ] Wrong address, wrong amount, malformed TXID, and missing transaction are rejected.
- [ ] Explorer timeout/offline state never appears as a successful payment.
- [ ] Downloaded JSON correctly identifies itself as a client-side verification observation.
- [ ] Mobile PWA installation works on target devices.
- [ ] Static shell works after caching while online verification fails clearly when offline.
- [ ] Service worker never caches `/api/` or live transaction responses.
- [ ] Existing Core services and Desktop Toolbox operations remain unaffected.

## Current limitations and potential future work

The existing release deliberately avoids operating a custodial service or silently authorizing funds. A future **merchant backend** would be a separate project requiring careful design, tests, and security review. Potential additions include:

- Authenticated merchant accounts and protected invoice storage.
- Unique, merchant-controlled receiving addresses or a sound alternative invoice-identification design.
- Automated blockchain payment monitoring and reorganization-aware reconciliation.
- Durable, one-time settlement allocation and duplicate-claim protection.
- Signed webhook notifications and server-issued payment receipts.
- Refund workflows and merchant API/SDK integrations.
- Checkout integrations for merchant websites and shops.

These features **are not included** in the currently documented TRU PAY release.

## Related projects

- **[TRU Core](https://github.com/TokenizedRealUtility/TRU-Core)** — blockchain node and source code.
- **[TRU Toolbox](https://tokenizedrealutility.com/wallet.html)** — web wallet and associated desktop ecosystem.
- **[TRU Explorer / Network](https://tokenizedrealutility.com/)** — public network information and transaction lookup.
- **[TRU PAY](https://tokenizedrealutility.com/pay/)** — live payment-request site.

## License and contributions

Use the license file included in the repository in which you publish TRU PAY. **This README does not declare a license on behalf of the project.** If you make TRU PAY a separate public repository, add an explicit `LICENSE` file and contribution/security-reporting guidance before accepting outside code.

Issues and pull requests should include the affected version, browser/OS, reproduction steps, and sanitized logs. **Never publish wallet recovery material, private keys, or sensitive invoice data in bug reports.**

---

<div align="center">

**TRU PAY — Request TRU. Keep your keys.**

Built for **Tokenized Real Utility** · [tokenizedrealutility.com](https://tokenizedrealutility.com)

</div>
