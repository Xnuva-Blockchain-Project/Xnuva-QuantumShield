# Starship (Aurzola TR3) — wallet migration design intake

30 November 2026. Research design only. No transaction format, production algorithm or activation approved.

## Invariants

Preserve genesis, historical consensus, UTXOs, balances, subsidy rules and monetary cap. Existing outputs remain spendable under their original rules. Do not silently reinterpret scripts, force migration, expire funds or promise protection for unmigrated funds. Never expose seeds or private keys in migration logs.

## Proposed opt-in workflow

1. Preflight: verify network identity, sync state, chain activation, wallet ownership, backup and restore readiness. Inventory spendable legacy outputs and distinguish unconfirmed, immature, locked, watch-only and externally controlled funds.
2. Generate new keys only via qualified wallet providers. Derivation, entropy, private-key storage, encryption and recovery formats require independent design and review. Do not invent a seed expansion or derive unrelated algorithm keys from a shared seed without a reviewed construction.
3. Construct a new output under an authenticated, explicitly versioned spending policy. Validate addresses on the selected chain. Show the amount, fee, destination and confirmation policy; no silent downgrade or automatically generated external destination.
4. Authorise the legacy spend using existing rules. Require explicit user approval, with the new keys backed up and recovery checked before broadcasting. Until confirmed, the transfer remains exposed to legacy-key risk; migration is not safe once an adversary can already forge that legacy authorisation.
5. Track the transaction through confirmation, reorg and restart. Reconcile fees and change; avoid legacy change outputs unless explicitly selected and explained. Preserve the old wallet and backups; never delete keys as part of migration.
6. Independently restore the new wallet and verify spending on isolated regtest using disposable funds before considering production.

## Required adverse scenarios

Wrong chain, premature activation, invalid or swapped public keys, missing provider, backup failure, watch-only inputs, locked/encrypted wallet, insufficient fee, immature rewards, unconfirmed inputs, interrupted broadcast, duplicate requests, reorgs, stale wallet, restore across versions, mixed legacy/new outputs, and independent treasury accounting. Test GUI and RPC workflows separately. No production funds or key material in CI.

## Reuse

Aurzola Starship is the first reference implementation. Extract only qualified chain-neutral mechanisms; Denzuve, Sestovi, Duprezo, Asveru and Numoneta require separate qualification. Staking and treasury operations require their own migration policies. Numoneta remains conditional on historical-chain revival verification.

All QS gates remain open. Independent cryptographic and consensus review and explicit activation approval are required.
