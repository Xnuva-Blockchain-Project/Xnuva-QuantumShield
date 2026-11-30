# QS-G preliminary chain integration requirements

Status: design only; no coin integration or activation. All QS qualification gates remain open.

## Security boundary

Every existing coin must preserve its own historical validation, genesis, UTXO set, wallet recovery, balances, monetary cap and issuance schedule. A new signature policy cannot retroactively shield existing outputs. No emergency confiscation, automatic expiry or compulsory migration is authorised.

A chain-specific adapter must derive the authenticated spending policy from the previous output, independently recompute the full signature commitment (including the chain identity, version, input index, spent output and applicable transaction semantics), compare keys against the authenticated policy, and reject incorrect signature modes, encodings and lengths. Never accept an arbitrary caller-supplied commitment or public key as evidence of ownership. Laboratory transcript format is not a proposed final wire format.

## Proposed stages

1. Inventory ECDSA, Schnorr, staking and other signature-bearing paths; identify public-key exposure, including treasury addresses and reused keys. No private keys in inventory.
2. Design a new output policy and address representation with canonical algorithm/version identifiers, authenticated key commitments, and explicit AND semantics. Evaluate conventional-plus-PQ as well as dual-PQ candidates; compare against single-scheme alternatives and quantify storage, verification costs and failure risks.
3. Define transaction/block resource accounting, fee weight, policy relay, limits, denial-of-service testing, wallet descriptors, backup and restore. Assess hardware portability and older-node compatibility. Do not reuse legacy script semantics silently.
4. Test with disposable keys and funds on isolated regtest. Test historical replay, reorgs, failed signatures, wrong chain, downgrade, restart, legacy wallet recovery and cross-version peers.
5. Publish independent evidence and a chain-specific upgrade proposal. Require public notice, explicit approval, network readiness and tested activation. Legacy output migration is opt-in and must precede any threat that would already allow key theft. No automatic fallback and no unilateral chain changes.

## Provider operational failures

A locally missing or broken provider is not proof that a block violates consensus. Define and test fail-stop/recovery semantics: do not mark a potentially valid block permanently invalid on local provider failure. Pin and qualify provider and parameter semantics across architectures before activation.

## Adoption order

Aurzola Transition Release 1 stays untouched; research can be evaluated for later releases. Denzuve, Sestovi, Duprezo and Asveru need separate compatibility reviews; Numoneta remains contingent on revival qualification. PoS block signatures require their own audit and migration design. RandomX-Q research remains separate.

The GitHub laboratory workflow uses mutable distro packages and runner images for smoke tests only; recorded dependency versions are not a substitute for pinned sources, reproducible builds or independent security review. No code on this branch is authorised for production.
