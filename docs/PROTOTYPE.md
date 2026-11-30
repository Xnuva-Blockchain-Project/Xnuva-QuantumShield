# QS-A — signature verification research interface

This is an isolated C++20 verification contract, not an implementation of post-quantum cryptography. No production provider, signing, private keys, random number generation, wire encoding, consensus or wallet changes are included. The library has no external cryptographic dependencies and ships no permissive provider. The test double proves dispatch and error handling only; it cannot prove signature correctness.

Candidate sizes refer to pure ML-DSA-65 (FIPS 204) and SLH-DSA-SHA2-128s (FIPS 205); neither is selected for production. Fixed sizes are necessary but not sufficient for canonical encodings. An actual provider must reject invalid keys and signatures. The one MiB message limit is a laboratory guardrail, not a consensus rule.

Build on a system with C++20 and CMake:
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Only Result::valid may be interpreted as acceptance by a future caller. No automatic fallback is permitted. The injected provider is a trusted implementation boundary; an arbitrary provider can return a false success. Pin and independently qualify providers before any integration. Never load untrusted providers.

Next: compare vetted implementations, pin revisions and licences, add real provider adapters and official known-answer tests, including negative vectors and independent interoperability. Design the transaction commitment and algorithm/version binding before implementing hybrid authorisation. ML-KEM remains a separate key-establishment research workstream.

All nine Golden Standard QS gates remain OPEN. No coin repository or release is modified by this prototype.
