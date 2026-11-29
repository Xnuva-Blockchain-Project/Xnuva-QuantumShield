# Golden Standard qualification roadmap

All gates are OPEN. A gate is not passed by documentation, compilation or a self-consistent round trip alone.

| Gate | Evidence required |
| --- | --- |
| QS-001 | Threat model, provider comparison, licences, pinned revisions, upstream security advisories and algorithm/parameter decision record |
| QS-002 | Independent C++ module API and build; no chain dependency; fail-closed unsupported algorithms; bounded encodings and secure randomness |
| QS-003 | Official known-answer vectors and cross-provider interoperability, invalid signatures, wrong keys, mutated messages, malformed keys/ciphertexts and downgrade rejection |
| QS-004 | Fuzzing, sanitizers, constant-time/side-channel review, secret lifecycle and failure handling, dependency integrity |
| QS-005 | Reproducible performance measurements on ordinary CPUs; signing/verification throughput, memory, signature sizes, worst-case validation costs |
| QS-006 | Prototype wallet key creation, signing, backup, restoration, wrong password, restart/recovery and explicit opt-in migration with disposable funds |
| QS-007 | Isolated multi-node consensus integration, cross-version compatibility, invalid blocks, reorgs, replay, resource exhaustion and full chain-specific regressions |
| QS-008 | Independent cryptographic and consensus review, reproducible builds, sustained 24–48 hour operation and published evidence |
| QS-009 | Chain-specific proposal, public notice, explicit approval, compatible deployment and activation plan; no automatic activation |

Separate cryptographic primitive testing from blockchain integration. Consensus verification must be deterministic across supported architectures, without network calls, randomness or local provider-dependent policy. A provider change requires requalification; validation semantics cannot silently change.

Maintain versioned, checksummed qualification reports and known-answer vector provenance. Never weaken tests to achieve a pass. Record blockers and unsuccessful experiments. A research release must remain explicitly experimental; production requires every applicable gate plus chain-specific Golden Standard qualification.

No implementation, provider, parameter set or activation height is approved at foundation stage.
