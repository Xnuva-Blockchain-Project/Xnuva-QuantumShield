# QS-B: OpenSSL signature verification laboratory

OpenSSL 3.5 or newer supplies standard ML-DSA and SLH-DSA implementations. This optional adapter uses the default provider in an isolated library context, pure signature mode and an empty context. It imports public keys only. No production dependency or version is approved; the minimum version is an API requirement, not a pin or security endorsement. Review upstream security advisories, license (Apache-2.0), revision and build provenance before qualification. Do not use real keys or funds.

```sh
cmake -S lab -B build-lab -DCMAKE_BUILD_TYPE=Release
cmake --build build-lab
ctest --test-dir build-lab --output-on-failure
```

Round-trip tests generate ephemeral keys in OpenSSL and check valid signatures, wrong keys, modified messages, modified signatures and truncated encodings. They are NOT independent known-answer tests. Official ACVP vectors, independent providers, malformed-input coverage, sanitizers, resource costs, thread safety and side-channel review remain outstanding. The per-call context construction is deliberately simple and unbenchmarked. No signing or private-key API is exposed by the library. Provider failure must never mean signature acceptance; chain integration must separately distinguish local operational failure from consensus invalidity.

References:
- https://docs.openssl.org/3.5/man7/EVP_PKEY-ML-DSA/
- https://docs.openssl.org/3.5/man7/EVP_SIGNATURE-ML-DSA/
- https://docs.openssl.org/3.5/man7/EVP_PKEY-SLH-DSA/
- https://docs.openssl.org/3.5/man7/EVP_SIGNATURE-SLH-DSA/
- https://docs.openssl.org/3.5/man3/EVP_PKEY_fromdata/

No mainnet or wallet integration. All qualification gates remain open.
