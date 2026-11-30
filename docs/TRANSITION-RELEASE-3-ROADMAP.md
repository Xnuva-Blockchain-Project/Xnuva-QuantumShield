# Transition Release 3 — QuantumShield adoption objective

Decision recorded 30 November 2026. Aurzola Transition Release 3 is the target for qualified QuantumShield integration. Apply the same planning objective across Denzuve, Sestovi, Duprezo, Asveru and Numoneta, subject to each chain's release schedule, compatibility and, for Numoneta, revival qualification. This is a development target, not an activation authorisation or a promise of quantum immunity.

## Release sequencing

- TR1: preserve and complete existing qualification and rollout; no QuantumShield changes to current release code.
- TR2: continue its established scope and prepare a stable, qualified integration baseline; no premature consensus changes.
- TR3: target independently qualified cryptographic agility, new transaction authorisation policies and wallet migration support. Branch from the qualified TR2 baseline when available.

## Release gates

1. Complete QS-001 through QS-009, including primary cryptanalytic evidence, provider and algorithm decision, pinned dependencies, known-answer tests, interoperability, adversarial tests, reproducible performance and independent review.
2. Audit each chain's existing signatures, exposed public keys, staking where applicable, treasury and wallet recovery. No private keys in audit evidence.
3. Qualify chain-specific script/address and signature commitments, deterministic validation, resource limits, legacy replay, reorgs, backup/restore and opt-in transfers of existing funds to new output types.
4. Pass full chain regression and isolated multi-node tests, followed by the Golden Standard sustained-operation requirements. Preserve genesis, history, balances, monetary caps and emission rules.
5. Require a documented public activation proposal, compatible deployments, explicit approval and tested recovery. No automatic activation or forced migration. If evidence is inadequate, defer affected integration or activation rather than weaken gates.

Legacy outputs remain vulnerable to a sufficiently capable quantum adversary until safely migrated; installing the module alone does not protect them. RandomX-Q remains a separate research workstream. The current dual-PQ experiment is not a selected production policy.

See [chain integration requirements](CHAIN-INTEGRATION-REQUIREMENTS.md) and [qualification roadmap](QUALIFICATION.md).
