// SPDX-License-Identifier: MIT
#include "quantumshield/openssl_provider.hpp"
#include <openssl/core_names.h>
#include <openssl/evp.h>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

using namespace quantumshield;
void require(bool ok, const char* label) {
    if (!ok) { std::cerr << label << '\n'; std::exit(1); }
}
void run(Algorithm a, const char* name, std::size_t key_size, std::size_t sig_size) {
    OpenSslProvider provider;
    require(provider.supports(a), "required algorithm absent");
    using Key = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
    using Md = std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>;
    using Ctx = std::unique_ptr<EVP_PKEY_CTX, decltype(&EVP_PKEY_CTX_free)>;
    auto generate = [&]() {
        Ctx ctx(EVP_PKEY_CTX_new_from_name(nullptr, name, "provider=default"), EVP_PKEY_CTX_free);
        require(bool(ctx) && EVP_PKEY_keygen_init(ctx.get()) == 1, "keygen init");
        EVP_PKEY* raw = nullptr;
        const int rc = EVP_PKEY_generate(ctx.get(), &raw);
        Key result(raw, EVP_PKEY_free);
        require(rc == 1 && bool(result), "keygen");
        return result;
    };
    Key key = generate();
    Key wrong = generate();
    require(bool(key) && bool(wrong), "key generation");
    std::vector<std::uint8_t> pk(key_size), other(key_size), signature(sig_size), msg{1,2,3,4};
    std::size_t n = 0;
    require(EVP_PKEY_get_octet_string_param(key.get(), OSSL_PKEY_PARAM_PUB_KEY,
        pk.data(), pk.size(), &n) == 1 && n == key_size, "public export");
    require(EVP_PKEY_get_octet_string_param(wrong.get(), OSSL_PKEY_PARAM_PUB_KEY,
        other.data(), other.size(), &n) == 1 && n == key_size, "wrong public export");
    Md md(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    require(bool(md) && EVP_DigestSignInit_ex(md.get(), nullptr, nullptr, nullptr,
        "provider=default", key.get(), nullptr) == 1, "sign init");
    n = signature.size();
    require(EVP_DigestSign(md.get(), signature.data(), &n, msg.data(), msg.size()) == 1
        && n == sig_size, "sign");
    require(verify(&provider, a, pk, msg, signature) == Result::valid, "valid");
    require(verify(&provider, a, other, msg, signature) != Result::valid, "wrong key");
    msg[0] ^= 1;
    require(verify(&provider, a, pk, msg, signature) != Result::valid, "wrong message");
    msg[0] ^= 1;
    signature[0] ^= 1;
    require(verify(&provider, a, pk, msg, signature) != Result::valid, "wrong signature");
    signature.pop_back();
    require(verify(&provider, a, pk, msg, signature) == Result::malformed, "truncated");
}
int main() {
    run(Algorithm::ml_dsa_65, "ML-DSA-65", 1952, 3309);
    run(Algorithm::slh_dsa_sha2_128s, "SLH-DSA-SHA2-128s", 32, 7856);
}
