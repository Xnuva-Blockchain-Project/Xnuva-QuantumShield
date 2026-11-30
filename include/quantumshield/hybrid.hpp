// SPDX-License-Identifier: MIT
#pragma once
#include "quantumshield/verify.hpp"
#include <array>
#include <vector>

namespace quantumshield {
// Experimental transcript format, not a blockchain wire format.
// Chain and transaction commitments MUST be independently computed by caller.
using Commitment = std::array<std::uint8_t, 32>;
[[nodiscard]] std::vector<std::uint8_t> hybrid_transcript(
    const Commitment& chain, const Commitment& transaction, Bytes ml_key, Bytes slh_key);
[[nodiscard]] Result verify_hybrid(const VerificationProvider* ml_provider,
    const VerificationProvider* slh_provider, const Commitment& chain,
    const Commitment& transaction, Bytes ml_key, Bytes ml_signature,
    Bytes slh_key, Bytes slh_signature) noexcept;
}
