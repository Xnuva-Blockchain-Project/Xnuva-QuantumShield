// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace quantumshield {
using Bytes = std::span<const std::uint8_t>;

// Internal research identifiers only. Not a wire or consensus encoding.
enum class Algorithm { ml_dsa_65, slh_dsa_sha2_128s };
enum class Result { valid, invalid, unsupported, malformed, provider_error };

class VerificationProvider {
public:
    virtual ~VerificationProvider() = default;
    virtual bool supports(Algorithm algorithm) const noexcept = 0;
    // Pure-signature mode, empty context, raw message. No implicit hashing.
    // Implementations must normalize failures and must not retain input spans.
    virtual Result verify(Algorithm algorithm, Bytes public_key,
                          Bytes message, Bytes signature) const = 0;
};

// Laboratory guardrails only; not consensus limits.
inline constexpr std::size_t max_message_bytes = 1024 * 1024;
[[nodiscard]] Result verify(const VerificationProvider* provider,
                            Algorithm algorithm, Bytes public_key,
                            Bytes message, Bytes signature) noexcept;
} // namespace quantumshield
