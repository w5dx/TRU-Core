# TRU PROOF — Archive & Retrieve (Limits 03, wire format v2)

This addition preserves existing TRU-PROOF-1 fingerprint receipts. It adds public on-chain file archives and fingerprint + external HTTPS reference manifests. Existing proof-only transactions do not contain recoverable file bytes.

## Choose the right mode

| Mode | Stored on-chain | Recovery |
|---|---|---|
| Existing Proof only | SHA-256 fingerprint | You supply your original file to verify |
| Full on-chain archive | Original bytes split across transactions; filename, size, hash and final manifest | Final manifest transaction ID + reachable node retaining all archive transactions |
| External reference | Filename, size, hash and an existing public HTTPS URL | Download from that host, then verify the bytes |

**On-chain archives are public and unencrypted.** File contents, filenames and reference URLs cannot be recalled from already published transactions. Do not use this version for confidential documents, secrets or credential-bearing URLs. The external mode does not upload files or provide hosting; supply a direct HTTPS URL you already host. Browser downloads require that host to allow cross-origin access. Redirects are refused. Desktop can retrieve a public HTTPS file directly without browser CORS, but still refuses redirects.

## Desktop upload

1. Open **Archive & Retrieve**. Existing fingerprint-only controls remain in **TRU PROOF**.
2. Select full on-chain archive or external reference. For the reference option, enter the existing direct HTTPS URL.
3. Choose the original file. Full on-chain maximum is **16 MiB (16,777,216 bytes)**; external-reference maximum is **1 GiB (1,073,741,824 bytes)**. An oversized on-chain file offers a switch to external reference. A 500 MB file fits the external mode, not the on-chain mode. This does not reduce the existing fingerprint-only hash limits.
4. Review the transaction count, original hash and maximum network fee. Unlock Credits & Vault and select a funded address there.
5. Choose **Review & publish archive** and save the upload checkpoint JSON outside your source/build directory.
6. Approve the bounded batch. The tool uses existing local signing and safe UTXO selection. It saves each signed pending transaction to the checkpoint BEFORE broadcasting, then waits for one active-chain confirmation before signing the next transaction.
7. Keep the final **manifest transaction ID** shown at ARCHIVE COMPLETE. It is the recovery/share identifier, not one of the intermediate chunk IDs.

If interrupted, choose the SAME original file/name, same storage mode, URL and node endpoint, then **Resume saved upload checkpoint**. Previously confirmed records are checked against the selected file. A pending signed transaction is reused rather than replaced. If the wallet auto-locks, unlock and resume. Pause stops further work; a transaction already submitted can still confirm and its fee is not refunded. A ten-minute confirmation wait stops with the checkpoint intact.

Checkpoint files include public signed transaction bytes, progress and archive metadata, but no wallet private keys. Keep them until completion. Losing the checkpoint during upload can strand a partial archive and require manual investigation; do not blindly start a new upload if the earlier broadcast outcome is uncertain.

## Web upload

Open Web Toolbox → **TRU PROOF**, then **Archive & Retrieve** below the existing fingerprint-only controls. Select the mode, file and funding address. Review the count and fee, then approve.

A single current upload checkpoint is saved in browser local storage before each broadcast. **Download upload checkpoint** to keep a portable copy. Browser/site data deletion can erase the local checkpoint. Import a saved JSON checkpoint only after selecting the same original file/name, mode and reference URL. Starting a new batch replaces the site's prior local checkpoint after confirmation; export it first if needed.

## Recover the original — no original file required

### Desktop

Open **Archive & Retrieve**, paste the final manifest transaction ID and choose **Recover, verify & save original file**. No unlocked wallet is required. Choose where to save the verified original.

### Public website

Open `/proof/`, scroll to **Recover an archived file**, paste the manifest ID and choose **Recover & verify original file**. You may share `/proof/#archive=MANIFEST_TXID`. Do not use the old “Verify original file” button for recovery; that button belongs to fingerprint-only proof comparison.

Recovery reads the manifest, traverses all linked chunk transactions in reverse index order, validates each transaction's stable ID and reported active-chain confirmation, checks fragment order and chunk hashes, assembles the original bytes, and checks the full size and SHA-256 before saving. It works identically for PDF, PNG, GIF, CSV, ZIP and any other file type within the size limit. It does not convert, parse, render or execute file content. Missing, unconfirmed, malformed, reordered or mismatched pieces stop recovery; no partial file is presented as complete.

External-reference recovery first displays the host URL and asks permission to download. Size and hash must match before saving. A dead or changed external copy cannot be reconstructed from its hash.

## Fees and limits

The source reviewed for this patch has a 64 MiB block cap, 56 MiB assembly budget, 4 MiB transaction cap, 1,000 transaction outputs, 10,000-byte script cap, and an additional ordinary OP_RETURN relay limit of **256 bytes after OP_RETURN**. That last rule matters: this application does not bypass it by disguising data as tokens.

Each archive chunk contains at most **61,440 original bytes (60 KiB)**. It is spread across at most 256 fragment outputs, plus one header output and one ordinary P2PKH change output: at most 258 total outputs. Every data output stays within the existing ordinary OP_RETURN relay rule.

A file needs `ceil(size / 61440)` chunk transactions plus one final manifest. An empty file has only a manifest. The largest on-chain file (16 MiB) needs 274 chunks plus a manifest (275 transactions). This is an application cap, not a new chain limit. These transactions are submitted sequentially with confirmation waits, so large archives can take substantial time. An external-reference publication needs one manifest transaction.

The fee for each transaction is `max(10000, unsigned_serialized_bytes + 110)` TRU atoms. The 110-byte allowance covers the existing single-input P2PKH signature; signing is refused if the resulting size exceeds the fee at the current 1 atom/byte relay floor. The exact input, data scripts, change and maximum fee are audited before signing. Change returns to the owned funding script. The quoted total covers the full batch; resuming only finishes missing transactions. Rebroadcasting the same signed transaction does not create a second transaction fee.

The tool requires one confirmed, mature, non-token-control funding input large enough for each next fee plus at least 546 atoms of change. It does not combine inputs automatically or change consensus/relay policy. Storage-provider charges, if any, are separate from the on-chain fee.

## Protocol specification

All integers below are unsigned little-endian. Each transaction is version 1, one ordinary P2PKH input, sequence `ffffffff`, locktime zero and metadata flag zero. Output zero is P2PKH change; remaining outputs have value zero and use canonical OP_RETURN pushes. Transaction IDs follow TRU's current stable-ID serialization (input unlocking scripts cleared; no token metadata), not Bitcoin byte-order assumptions.

Header payload, exactly 118 bytes:

| Field | Bytes |
|---|---:|
| ASCII `TRUA2` | 5 |
| Kind: 0 chunk, 1 chain manifest, 2 reference manifest | 1 |
| Original-file SHA-256 | 32 |
| Chunk index (manifest uses chunk count) | 4 |
| Total chunk count | 4 |
| Original file size | 4 |
| Previous chunk transaction ID; all zero for first/empty/reference | 32 |
| SHA-256 of this transaction's payload | 32 |
| Payload length | 4 |

Fragment payload: ASCII `TRUD2` (5 bytes), fragment index (2 bytes), then up to 240 payload bytes. Every nonfinal fragment must contain exactly 240 bytes. No fragments may be skipped or reordered. Manifest JSON is carried through the same bounded envelope/fragment mechanism.

Manifest fields: `format: TRU-ARCHIVE-2`, `mode: chain|reference`, sanitized base filename `name` (maximum 120 UTF-8 bytes), original `size` and `sha256`, `chunkBytes: 61440`, `chunks`, `lastChunk`; reference mode additionally contains `url`. Header values must agree with JSON. The chain manifest links to the last chunk, and each chunk links to its predecessor. The final manifest therefore transitively commits to the ordered chunk transaction IDs. Saving that one manifest ID is enough to locate all confirmed bytes.

Upload checkpoint format `TRU-ARCHIVE-UPLOAD-2`: endpoint, descriptor, ordered `published` IDs, and optional `pending` containing the exact signed hex, stable ID and input descriptor. It is progress information, not proof of confirmation; resume revalidates it.

## Trust and operational limits

Confirmation status is reported by the configured node; these clients do not independently validate Merkle proofs, headers or consensus. Reorganizations can change confirmation status. SHA-256 checks protect reconstruction integrity, not authorship, ownership, truth or exact creation time. Recovery requires reachable nodes retaining the relevant historical data. The application cannot promise permanent availability independently of node retention.

Only one archive upload per wallet/site at a time is supported. Do not spend the selected funding outputs in another session while a batch is pending. Larger archives, encrypted archives, provider-managed uploads, redundancy guarantees and automatic recovery of a lost upload checkpoint are not included in this release.

## Limits 03: large external files and compatibility

- On-chain: **16 MiB**, all formats, automatically split into up to 274 chunks plus one manifest. This remains bounded; it is not unlimited storage.
- External-reference: **1 GiB**, all formats. A 500 MB file is supported in this mode. A 4.5 GB movie is not supported by this release.
- Existing browser fingerprint-only hashing remains **64 MiB**; desktop fingerprint-only hashing keeps its existing chunked behavior. These are separate controls.
- External file selection hashes in bounded 1 MiB reads. Desktop uses a responsive timer-driven reader; the browser uses a dedicated local worker and the site's existing SHA-256 library. Only the size, filename, hash and reference are published; the large original file is not uploaded by the application.
- Desktop external recovery streams into QSaveFile's temporary output, hashes incrementally and commits only after exact size/SHA-256 validation. It enforces a 30-second inactivity timeout and a one-hour download deadline. Pause aborts the download and leaves an existing destination unchanged.
- Browsers with `showSaveFilePicker` can stream external recovery into a temporary writable file. Choose the explicit **Download & verify external copy** button after inspecting the reference. The new file contents are committed only after verification. Host CORS permission remains required; a 30-second inactivity timeout applies.
- Browsers without that API offer the storage URL for a manual download and a **Verify a manually downloaded copy locally** file selector. Manual download is not labeled verified until its size/hash match. Desktop Toolbox is another option. No gigabyte-sized Blob download is attempted as a fallback.
- Existing archives and checkpoints within earlier limits retain the same format and fee calculation. Old clients still have their old size limits; update the reader before retrieving newly published larger archives/references.
- No consensus, mempool fee policy, per-output relay limit, transaction/block size limit, network activation or wallet format changes are included.
- External storage remains user-provided. This patch does not provision hosting, guarantee retention, or add encryption. Private credentials and signed/private access URLs must not be published on-chain.
