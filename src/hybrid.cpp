// SPDX-License-Identifier: MIT
#include "quantumshield/hybrid.hpp"
#include <stdexcept>
#include <string_view>

namespace quantumshield {
std::vector<std::uint8_t> hybrid_transcript(const Commitment& chain,
    const Commitment& transaction, Bytes ml_key, Bytes slh_key) {
    if (ml_key.size() != 1952 || slh_key.size() != 32)
        throw std::invalid_argument("hybrid key sizes");
    // Fixed order and lengths. Domain and version bind the exact algorithm pair.
    constexpr std::string_view domain = "XNUVA-QS-LAB-HYBRID-ML65-SLH128S-V1";
    std::vector<std::uint8_t> msg;
    msg.reserve(domain.size() + 32 + 32 + 1952 + 32);
    msg.insert(msg.end(), domain.begin(), domain.end());
    msg.insert(msg.end(), chain.begin(), chain.end());
    msg.insert(msg.end(), transaction.begin(), transaction.end());
    msg.insert(msg.end(), ml_key.begin(), ml_key.end());
    msg.insert(msg.end(), slh_key.begin(), slh_key.end());
    return msg;
}
Result verify_hybrid(const VerificationProvider* ml_provider,
    const VerificationProvider* slh_provider, const Commitment& chain,
    const Commitment& transaction, Bytes ml_key, Bytes ml_signature,
    Bytes slh_key, Bytes slh_signature) noexcept {
    if (ml_key.size() != 1952 || ml_signature.size() != 3309 ||
        slh_key.size() != 32 || slh_signature.size() != 7856)
        return Result::malformed;
    try {
        const auto msg = hybrid_transcript(chain, transaction, ml_key, slh_key);
        const auto first = verify(ml_provider, Algorithm::ml_dsa_65,
                                  ml_key, msg, ml_signature);
        if (first != Result::valid) return first;
        return verify(slh_provider, Algorithm::slh_dsa_sha2_128s,
                      slh_key, msg, slh_signature);
    } catch (...) {
        return Result::provider_error;
    }
}
}
