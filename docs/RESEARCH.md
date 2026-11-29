# Research and threat model

Status: proposed laboratory research; no selected production provider.

## Threats and non-goals

A sufficiently capable fault-tolerant quantum computer could undermine elliptic-curve signature security through Shor's algorithm. Public keys already exposed on chain, including reused keys, deserve particular attention. Hash-based commitments may reduce exposure before spending but do not guarantee safety during spending or after key disclosure. Grover's algorithm has different implications for symmetric encryption and hash search; proof-of-work economics and difficulty are a separate research topic. A new signature mechanism cannot retroactively secure legacy outputs or recover stolen keys.

Study adversarial signing, key theft, downgrade, cross-chain replay, malformed encodings, memory exhaustion, timing/fault leakage and implementation supply-chain compromise. Do not claim quantum immunity.

## Candidate standards and sources

- [FIPS 203 — ML-KEM](https://csrc.nist.gov/pubs/fips/203/final)
- [FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final)
- [FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final)
- [NIST PQC project](https://csrc.nist.gov/Projects/Post-Quantum-Cryptography)
- [Open Quantum Safe liboqs](https://github.com/open-quantum-safe/liboqs)
- [OQS security guidance](https://openquantumsafe.org/liboqs/security.html)
- [NIST algorithm validation](https://csrc.nist.gov/Projects/cryptographic-algorithm-validation-program)

Review standard errata and current advisories before pinning implementations. Compare independently maintained providers, licensing, audited implementations, test vectors, key/signature sizes, verification latency, side-channel resistance, deterministic validation and portability. OQS is a prototype candidate, not an approved production provider.

## Workstreams

1. Signatures: compare parameter sets; establish independent verification and strict canonical serialization. Research hybrid AND authorisation with explicit versioning and domain separation, not a fallback OR path.
2. Network confidentiality: evaluate standard hybrid key establishment protocols, transcript binding, peer authentication, authenticated encryption, downgrade resistance and forward secrecy.
3. Wallet protection: evaluate memory-hard password derivation and authenticated symmetric encryption separately from PQ signatures. Never require encryption against an owner's wishes; test backup restoration and failure handling.
4. Blockchain migration: voluntary movement into new script types; review address commitment lengths, fees, block weight, validation cost, relay and adversarial resource use. Preserve original history; no unilateral consensus changes or forced expiry.
5. Mining: research quantum search advantages independently; no changes to RandomX, Scrypt or any issuance schedule.

Never use real private keys or funds in prototype testing.

## Dedicated quantum mining research — RandomX-Q

Implementation experiments and mining benchmarks belong on the [RandomX-Q research branch](https://github.com/Xnuva-Blockchain-Project/Xnuva-RandomX-Engine/tree/research/randomx-q). See the [research charter and qualification gates](https://github.com/Xnuva-Blockchain-Project/Xnuva-RandomX-Engine/blob/research/randomx-q/docs/RANDOMX-Q-RESEARCH.md). QuantumShield retains theoretical threat analysis, quantum resource estimates and security assessment. RandomX-Q is a project working name, not an upstream release or proven quantum-resistant PoW. Existing RandomX/Scrypt code, pinned dependencies, monetary policy and live networks are unaffected. No algorithm or activation is authorised. Assess quantum and classical costs with explicit assumptions and independent review; commodity CPU accessibility and inexpensive deterministic verification are central objectives.
