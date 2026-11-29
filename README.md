# Xnuva-QuantumShield

An independent, modular post-quantum cryptography research and development framework for the XNUVA Blockchain Project, focusing on quantum-resistant digital signatures, wallet protection, secure communications and backward-compatible blockchain migration.

**Status: research foundation only. No production cryptography, no mainnet activation, no security guarantee.** Established 29 November 2026.

## Mission

Develop a reusable C++ cryptographic abstraction and qualification framework using established, independently reviewed algorithms rather than inventing cryptography. Transaction ownership and authorisation are the first research priority. Network key establishment and encrypted backup protection are separate workstreams.

## Research candidates

- ML-DSA (NIST FIPS 204): lattice-based signatures.
- SLH-DSA (NIST FIPS 205): stateless hash-based signatures.
- ML-KEM (NIST FIPS 203): key establishment, not a signature or standalone bulk encryption algorithm.
- Conventional plus post-quantum hybrid authorisation: investigate requiring both signatures over the same domain-separated transaction commitment.
- Open Quantum Safe liboqs: candidate for laboratory prototyping only; its maintainers caution against production reliance.

See [research references and threat model](docs/RESEARCH.md) and [qualification roadmap](docs/QUALIFICATION.md).

## Project boundaries

The module is independent of all coin repositories. Each chain retains its own consensus, monetary policy, history, balances and activation governance. Existing keys and historical outputs are not made quantum-resistant merely by installing the module. Research opt-in transfers into newly qualified output types; do not confiscate, expire or forcibly migrate dormant balances. A transition may require a consensus upgrade and older nodes may be incompatible. No activation without explicit project approval and public advance notice. Legacy source, releases and licences remain accessible.

Potential adopters: Aurzola, Denzuve, Sestovi, Duprezo, Asveru and, if separately revived, Numoneta. ExchangeTrade is a possible future consumer. No existing release is changed by this repository.

## Planned boundaries

- Provider adapters: key generation, signing, verification and key encapsulation with explicit algorithm/parameter identifiers.
- Canonical bounded encoding and domain separation: prevent ambiguous parsing, replay and downgrade.
- Wallet integration: key lifecycle, migration, backup, restoration and safe defaults.
- Consensus adapters: separate deterministic verification rules from non-consensus encryption and network functions.
- Tests: standard vectors, independent interoperability, malformed inputs, fuzzing, resource limits, side-channel review and reproducibility.

## Development policy

Follow the [Golden Standard Modernisation Handbook](https://github.com/Xnuva-Blockchain-Project/Golden-Standard-Modernisation). Pin upstream revisions and record licence, provenance, integrity hashes and security advisories. Preserve upstream notices. No vendored code is included at this stage; third-party licences remain binding. MIT is proposed for original project code, subject to repository licence confirmation.

Aurzola Transition Release 1 remains the immediate development priority. QuantumShield research is separate and must not delay its qualification.
