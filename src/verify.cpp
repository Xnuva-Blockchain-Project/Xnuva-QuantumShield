// SPDX-License-Identifier: MIT
#include "quantumshield/verify.hpp"

namespace quantumshield {
Result verify(const VerificationProvider* provider, Algorithm algorithm,
              Bytes public_key, Bytes message, Bytes signature) noexcept {
    std::size_t key_size = 0, signature_size = 0;
    switch (algorithm) {
    case Algorithm::ml_dsa_65:
        key_size = 1952; signature_size = 3309; break;
    case Algorithm::slh_dsa_sha2_128s:
        key_size = 32; signature_size = 7856; break;
    default:
        return Result::unsupported;
    }
    if (public_key.size() != key_size || signature.size() != signature_size ||
        message.size() > max_message_bytes) {
        return Result::malformed;
    }
    if (!provider || !provider->supports(algorithm)) {
        return Result::unsupported;
    }
    try {
        switch (provider->verify(algorithm, public_key, message, signature)) {
        case Result::valid: return Result::valid;
        case Result::invalid: return Result::invalid;
        case Result::unsupported: return Result::unsupported;
        case Result::malformed: return Result::malformed;
        case Result::provider_error: return Result::provider_error;
        }
    } catch (...) {
        return Result::provider_error;
    }
    return Result::provider_error;
}
} // namespace quantumshield
