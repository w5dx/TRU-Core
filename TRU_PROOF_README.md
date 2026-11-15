# TRU PROOF 1

TRU PROOF fingerprints a file on the user's device and publishes only its SHA-256 digest in an ordinary TRU transaction. No consensus, RPC, wallet encryption, token accounting or chain database change is needed.

## Desktop

1. Build and open the patched Toolbox. Open **TRU PROOF** in the sidebar or compact workspace selector.
2. Choose the original file. Desktop hashes it in 1 MiB chunks. Keep the file unchanged; a modified file has a different fingerprint.
3. To publish, unlock **Credits & Vault** and select the funded receiving address there. TRU PROOF uses the existing safe fee-input selector. It needs at least 10,546 atoms in one eligible input: 10,000 atoms fee and at least 546 atoms change.
4. Review the fingerprint and **0.00010000 TRU** fee, then approve. The local wallet audits the exact input, change script, amount and commitment before signing. Only signing data is sent to the existing broadcaster.
5. Preserve the transaction ID, including after a broadcast error. Choose **Verify** to check its status before attempting another publication.
6. Save receipt JSON and keep the original file separately. The public verifier can import the receipt, generate a sharing link and display a QR locally.

Verification does not require an unlocked wallet. Desktop queries the configured node. Public links point to TRU mainnet: do not use them as verification for a test/private-network transaction.

## Web

Deploy the patch's website files beside the existing Web Toolbox. Open `/proof/` over HTTPS. Choose a file (browser limit: 64 MiB); hashing uses the browser's SHA-256 implementation. Larger files can be hashed in Desktop Toolbox.

- **Publish with Web Toolbox** passes only the digest in a URL fragment to `/wallet.html#tru-proof=...`. The existing encrypted vault signs only after explicit user approval. It never exports keys to the public verifier.
- **Verify** needs an original file and transaction ID. A recipient can also import receipt JSON, then select the original file. Receipt contents are never trusted as confirmation.
- **Download receipt** saves a JSON locator. **Create verification link & QR** renders a QR using the site's existing local QR library. No third-party QR service is used.
- The public page uses `/api/wallet/rpc` with `gettransaction`, without cookies or private keys. Wallet publication uses existing `listunspentWeb` and `sendrawtransaction` through the established browser wallet transport.
- Keep the original file and downloaded receipt. Refreshing a browser does not recover unsaved publication IDs automatically. Check an uncertain broadcast before trying again.

The public page is accessible without creating a wallet or buying TRU. Publication requires a funded Toolbox; there is no sponsor or free-publication service in this patch.

## Core, CLI and integrations

Desktop is built from the Core repository. Core's interactive `guide` and `tru-cli guide search "TRU PROOF"` / `tru-cli guide read NUMBER` expose the new tutorial after rebuilding those binaries. There is no new Core chat, proof RPC, automatic signing command or change to `main.cpp`.

Developers can reuse `proof-core.js` for hashing, canonical parsing, transaction construction and verification. Existing RPC methods provide the transaction builder, broadcaster and active-chain lookup. Consumers must implement their own explicit authorization, safe input selection and node/network trust policy.

### Commitment format

- Hash: SHA-256 of the exact original file bytes.
- Payload: ASCII `TRUPROOF1:` (10 bytes), followed by the 32 raw digest bytes.
- Script: OP_RETURN (`6a`), canonical direct push of 42 bytes (`2a`), prefix hex `54525550524f4f46313a`, then the 64 lowercase hex digest characters.
- Output value: zero. No filename, document bytes, MIME type, local timestamp or file size is published.
- Publication transaction: version 1, one ordinary funded P2PKH input, sequence `ffffffff`, one P2PKH change output, one commitment output, locktime zero, metadata flag zero. Fixed fee is 10,000 atoms. Output order is not part of the commitment identity.
- Reader bounds: 1 MiB raw transaction, at most 4,096 inputs/outputs, canonical one- or three-byte count encodings, no token metadata or coinbase. Readers intentionally reject unsupported structures rather than claiming a match.
- TRU transaction IDs use double SHA-256 over serialization with non-coinbase input scripts cleared and token metadata absent. Input transaction-ID bytes are not reversed. This differs from Bitcoin transaction-ID assumptions.

### Receipt

```json
{
  "format": "TRU-PROOF-1",
  "sha256": "64 lowercase hexadecimal characters",
  "txid": "64 lowercase hexadecimal characters",
  "network": "TRU mainnet"
}
```

Extra diagnostic fields are allowed. They are not trusted. A receipt is a locator, not a signature or independently validated inclusion proof. The verifier recomputes the file hash and transaction ID, finds an exact zero-value commitment, and requires the node to report `txState=CONFIRMED`, `active=true`, positive confirmations/height and a block hash. It reports pending, missing, sidechain/conflicted and mismatched results separately.

## Meaning and limits

A confirmed match associates the selected file fingerprint with a transaction reported on the node's active chain. This implementation trusts that node's chain-status report; it does not independently check Merkle proofs, headers, accumulated work or consensus. Reorganizations can change status. Block timestamps are not precise notarization times.

A match does not establish authorship, ownership, truth, a legal signature or an exact creation time. Publishing a hash does not encrypt a document: anyone with a candidate file can compare its fingerprint. Backups remain the user's responsibility. Original bytes are never uploaded by the proof application.
