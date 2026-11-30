# ML-KEM security review — 30 November 2026

Status: preliminary research intake; unverified technical claim. No production provider selection, consensus change, security certification or mainnet activation.

## Trigger and evidence

The Guardian reported on 30 November 2026 that Anthropic had found a quantum algorithm affecting ML-KEM (NIST FIPS 203). The report indicates practical execution would require quantum computing; the precise attack model, affected parameter sets, resource requirements and reproducibility remain to be established from primary technical evidence. Do not treat the report as a demonstrated practical break, or infer that ML-DSA or other lattice schemes are broken solely from this finding.

Source: https://www.theguardian.com/technology/2026/nov/30/anthropic-to-announce-it-has-cracked-encryption-designed-to-protect-against-quantum-computers

Standards: https://csrc.nist.gov/pubs/fips/203/final ; https://csrc.nist.gov/pubs/fips/204/final ; https://csrc.nist.gov/pubs/fips/205/final

## Research tasks (within QS-001)

- Obtain the primary disclosure and independent cryptanalytic assessment; record date, authors, attack assumptions, parameter sets, time/space and fault-tolerant quantum resources, and revised security estimates.
- Monitor NIST and upstream provider advisories and errata. Record provenance and uncertainties; do not select a production provider on this evidence alone.
- Keep ML-KEM key establishment separate from transaction signatures (ML-DSA, SLH-DSA) and wallet bulk encryption. Review possible mathematical connections to other lattice-based candidates rather than assuming either safety or compromise.
- Compare independently reviewed hash-based signature candidates and hybrid AND authorisation, including canonical encoding, domain separation, verification costs, downgrade rejection and wallet migration. Do not implement novel primitives.
- Maintain an algorithm/parameter risk register with explicit evidence and decision criteria. Reassess the register when primary results or independent reviews are available.

## Integration boundary

QuantumShield is currently research documentation, not an executable or qualified module. Aurzola Transition Release 1 (Phoenix) and its running qualification remain untouched. For a future Aurzola development branch, propose a pinned research reference and independent, opt-in laboratory integration only after API and test-vector gates are met. Preserve historical validation, existing keys, balances, monetary caps, RandomX and chain-specific activation rules. No existing outputs become quantum-safe through documentation or a dependency pin. RandomX-Q remains a separate mining research workstream.

All QS-001 through QS-009 gates remain OPEN. Independent review and chain-specific qualification are mandatory before any proposal for live activation. No forced migration, expiry or confiscation of legacy balances.
