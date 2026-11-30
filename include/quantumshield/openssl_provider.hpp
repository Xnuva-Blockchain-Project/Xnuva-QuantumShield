// SPDX-License-Identifier: MIT
#pragma once
#include "quantumshield/verify.hpp"

namespace quantumshield {
// Opt-in laboratory adapter. Not consensus-qualified.
class OpenSslProvider final : public VerificationProvider {
public:
    bool supports(Algorithm algorithm) const noexcept override;
    Result verify(Algorithm algorithm, Bytes public_key,
                  Bytes message, Bytes signature) const override;
};
} // namespace quantumshield
