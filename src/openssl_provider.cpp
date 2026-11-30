// SPDX-License-Identifier: MIT
#include "quantumshield/openssl_provider.hpp"
#include <openssl/core_names.h>
#include <openssl/evp.h>
#include <openssl/params.h>
#include <openssl/provider.h>
#include <memory>
#include <array>

namespace quantumshield {
namespace {
template<class T, auto Free> struct Deleter {
    void operator()(T* p) const noexcept { if (p) (void)Free(p); }
};
template<class T, auto Free> using Ptr = std::unique_ptr<T, Deleter<T, Free>>;
constexpr const char* properties = "provider=default";
const char* name(Algorithm a) noexcept {
    switch (a) {
    case Algorithm::ml_dsa_65: return "ML-DSA-65";
    case Algorithm::slh_dsa_sha2_128s: return "SLH-DSA-SHA2-128s";
    default: return nullptr;
    }
}
struct Library {
    Ptr<OSSL_LIB_CTX, OSSL_LIB_CTX_free> context{OSSL_LIB_CTX_new()};
    Ptr<OSSL_PROVIDER, OSSL_PROVIDER_unload> provider{
        context ? OSSL_PROVIDER_load(context.get(), "default") : nullptr};
};
}
bool OpenSslProvider::supports(Algorithm a) const noexcept {
    const auto* type = name(a);
    if (!type) return false;
    Library lib;
    if (!lib.provider) return false;
    Ptr<EVP_SIGNATURE, EVP_SIGNATURE_free> sig{
        EVP_SIGNATURE_fetch(lib.context.get(), type, properties)};
    Ptr<EVP_KEYMGMT, EVP_KEYMGMT_free> key{
        EVP_KEYMGMT_fetch(lib.context.get(), type, properties)};
    return bool(sig) && bool(key);
}
Result OpenSslProvider::verify(Algorithm a, Bytes key, Bytes msg, Bytes sig) const {
    const auto* type = name(a);
    if (!type) return Result::unsupported;
    const bool ml = a == Algorithm::ml_dsa_65;
    if (key.size() != (ml ? 1952u : 32u) ||
        sig.size() != (ml ? 3309u : 7856u) ||
        msg.size() > max_message_bytes) return Result::malformed;
    Library lib;
    if (!lib.provider) return Result::provider_error;
    Ptr<EVP_PKEY_CTX, EVP_PKEY_CTX_free> import{
        EVP_PKEY_CTX_new_from_name(lib.context.get(), type, properties)};
    if (!import || EVP_PKEY_fromdata_init(import.get()) != 1)
        return Result::provider_error;
    auto params = std::array{
        OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PUB_KEY,
            const_cast<std::uint8_t*>(key.data()), key.size()),
        OSSL_PARAM_construct_end()};
    EVP_PKEY* raw = nullptr;
    const int imported = EVP_PKEY_fromdata(import.get(), &raw, EVP_PKEY_PUBLIC_KEY, params.data());
    Ptr<EVP_PKEY, EVP_PKEY_free> public_key{raw};
    if (imported != 1 || !public_key) return Result::provider_error;
    Ptr<EVP_MD_CTX, EVP_MD_CTX_free> md{EVP_MD_CTX_new()};
    if (!md || EVP_DigestVerifyInit_ex(md.get(), nullptr, nullptr, lib.context.get(),
                                      properties, public_key.get(), nullptr) != 1)
        return Result::provider_error;
    const unsigned char empty = 0;
    const int rc = EVP_DigestVerify(md.get(), sig.data(), sig.size(),
                                  msg.empty() ? &empty : msg.data(), msg.size());
    if (rc == 1) return Result::valid;
    if (rc == 0) return Result::invalid;
    return Result::provider_error;
}
} // namespace quantumshield
