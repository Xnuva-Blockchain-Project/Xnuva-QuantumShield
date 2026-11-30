// SPDX-License-Identifier: MIT
#include "quantumshield/verify.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace quantumshield;
namespace {
// Test double only: never linked into the library or treated as cryptography.
struct Stub final : VerificationProvider {
    bool enabled = true;
    bool throws = false;
    Result response = Result::invalid;
    mutable unsigned calls = 0;
    bool supports(Algorithm) const noexcept override { return enabled; }
    Result verify(Algorithm, Bytes, Bytes, Bytes) const override {
        ++calls;
        if (throws) throw std::runtime_error("test failure");
        return response;
    }
};
void expect(bool condition, const char* name) {
    if (!condition) { std::cerr << name << '\n'; std::exit(1); }
}
}
int main() {
    Stub provider;
    const std::vector<std::uint8_t> key(1952), sig(3309), hash_key(32),
        hash_sig(7856), oversized(max_message_bytes + 1);
    constexpr auto ml = Algorithm::ml_dsa_65;
    constexpr auto slh = Algorithm::slh_dsa_sha2_128s;
    expect(verify(nullptr, ml, key, {}, sig) == Result::unsupported, "no provider");
    expect(verify(&provider, static_cast<Algorithm>(99), key, {}, sig) ==
           Result::unsupported, "unknown algorithm");
    expect(verify(&provider, ml, {}, {}, sig) == Result::malformed, "short key");
    expect(verify(&provider, ml, key, {}, {}) == Result::malformed, "short signature");
    expect(verify(&provider, ml, key, oversized, sig) == Result::malformed, "message bound");
    expect(verify(&provider, slh, key, {}, sig) == Result::malformed, "algorithm mismatch");
    provider.enabled = false;
    expect(verify(&provider, ml, key, {}, sig) == Result::unsupported, "disabled");
    expect(provider.calls == 0, "rejected inputs not dispatched");
    provider.enabled = true;
    expect(verify(&provider, ml, key, {}, sig) == Result::invalid, "invalid signature");
    provider.response = Result::valid;
    expect(verify(&provider, ml, key, {}, sig) == Result::valid, "dispatch only");
    expect(verify(&provider, slh, hash_key, {}, hash_sig) == Result::valid, "SLH dispatch only");
    provider.response = static_cast<Result>(99);
    expect(verify(&provider, ml, key, {}, sig) == Result::provider_error, "unknown result");
    provider.throws = true;
    expect(verify(&provider, ml, key, {}, sig) == Result::provider_error, "exception");
}
