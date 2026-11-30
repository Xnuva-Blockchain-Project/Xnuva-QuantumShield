// SPDX-License-Identifier: MIT
#include "quantumshield/hybrid.hpp"
#include <cstdlib>
#include <iostream>

using namespace quantumshield;
namespace {
void require(bool ok, const char* name) {
    if (!ok) { std::cerr << name << '\n'; std::exit(1); }
}
struct Stub final : VerificationProvider {
    Algorithm expected_algorithm;
    std::vector<std::uint8_t> expected_message;
    Result response = Result::valid;
    explicit Stub(Algorithm a) : expected_algorithm(a) {}
    bool supports(Algorithm a) const noexcept override { return a == expected_algorithm; }
    Result verify(Algorithm, Bytes, Bytes msg, Bytes) const override {
        return std::vector<std::uint8_t>(msg.begin(), msg.end()) == expected_message
            ? response : Result::invalid;
    }
};
}
int main() {
    Commitment chain{}, tx{};
    std::vector<std::uint8_t> ml_key(1952), ml_sig(3309), slh_key(32), slh_sig(7856);
    Stub ml(Algorithm::ml_dsa_65), slh(Algorithm::slh_dsa_sha2_128s);
    ml.expected_message = slh.expected_message = hybrid_transcript(chain, tx, ml_key, slh_key);
    auto run = [&] { return verify_hybrid(&ml, &slh, chain, tx, ml_key, ml_sig, slh_key, slh_sig); };
    require(run() == Result::valid, "both accepted by test doubles");
    ml.response = Result::invalid;
    require(run() != Result::valid, "ML rejected");
    ml.response = Result::valid;
    slh.response = Result::invalid;
    require(run() != Result::valid, "SLH rejected");
    slh.response = Result::valid;
    require(verify_hybrid(&ml, nullptr, chain, tx, ml_key, ml_sig, slh_key, slh_sig)
        == Result::unsupported, "no fallback");
    chain[0] = 1;
    require(run() != Result::valid, "chain binding");
    chain[0] = 0;
    tx[0] = 1;
    require(run() != Result::valid, "transaction binding");
    tx[0] = 0;
    slh_key[0] = 1;
    require(run() != Result::valid, "key pair binding");
    slh_key[0] = 0;
    slh_sig.pop_back();
    require(run() == Result::malformed, "truncated signature");
}
