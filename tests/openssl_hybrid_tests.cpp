// SPDX-License-Identifier: MIT
#include "quantumshield/hybrid.hpp"
#include "quantumshield/openssl_provider.hpp"
#include <openssl/core_names.h>
#include <openssl/evp.h>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

using namespace quantumshield;
namespace {
void require(bool ok, const char* label) {
    if (!ok) { std::cerr << label << '\n'; std::exit(1); }
}
using Key = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
using Ctx = std::unique_ptr<EVP_PKEY_CTX, decltype(&EVP_PKEY_CTX_free)>;
using Md = std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>;
Key generate(const char* name) {
    Ctx ctx(EVP_PKEY_CTX_new_from_name(nullptr, name, "provider=default"), EVP_PKEY_CTX_free);
    require(bool(ctx) && EVP_PKEY_keygen_init(ctx.get()) == 1, "keygen init");
    EVP_PKEY* raw = nullptr;
    const int rc = EVP_PKEY_generate(ctx.get(), &raw);
    Key key(raw, EVP_PKEY_free);
    require(rc == 1 && bool(key), "keygen");
    return key;
}
std::vector<std::uint8_t> export_key(const Key& key, std::size_t size) {
    std::vector<std::uint8_t> pub(size);
    std::size_t n = 0;
    require(EVP_PKEY_get_octet_string_param(key.get(), OSSL_PKEY_PARAM_PUB_KEY,
        pub.data(), pub.size(), &n) == 1 && n == size, "public key export");
    return pub;
}
std::vector<std::uint8_t> sign(const Key& key, Bytes msg, std::size_t size) {
    Md md(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    require(bool(md) && EVP_DigestSignInit_ex(md.get(), nullptr, nullptr, nullptr,
        "provider=default", key.get(), nullptr) == 1, "sign init");
    std::vector<std::uint8_t> sig(size);
    std::size_t n = size;
    require(EVP_DigestSign(md.get(), sig.data(), &n, msg.data(), msg.size()) == 1
        && n == size, "sign");
    return sig;
}
}
int main() {
    OpenSslProvider provider;
    require(provider.supports(Algorithm::ml_dsa_65) &&
            provider.supports(Algorithm::slh_dsa_sha2_128s), "both providers required");
    const auto ml = generate("ML-DSA-65");
    const auto slh = generate("SLH-DSA-SHA2-128s");
    const auto other = generate("SLH-DSA-SHA2-128s");
    const auto ml_pub = export_key(ml, 1952);
    const auto slh_pub = export_key(slh, 32);
    const auto other_pub = export_key(other, 32);
    Commitment chain{}, tx{};
    chain[0] = 7; tx[0] = 9;
    const auto transcript = hybrid_transcript(chain, tx, ml_pub, slh_pub);
    auto ms = sign(ml, transcript, 3309);
    auto ss = sign(slh, transcript, 7856);
    auto check = [&] {
        return verify_hybrid(&provider, &provider, chain, tx, ml_pub, ms, slh_pub, ss);
    };
    require(check() == Result::valid, "real hybrid valid");
    ms[0] ^= 1;
    require(check() != Result::valid, "ML mutation");
    ms[0] ^= 1;
    ss[0] ^= 1;
    require(check() != Result::valid, "SLH mutation");
    ss[0] ^= 1;
    chain[0] ^= 1;
    require(check() != Result::valid, "wrong chain");
    chain[0] ^= 1;
    tx[0] ^= 1;
    require(check() != Result::valid, "wrong transaction");
    tx[0] ^= 1;
    const auto other_transcript = hybrid_transcript(chain, tx, ml_pub, other_pub);
    const auto other_sig = sign(other, other_transcript, 7856);
    require(verify_hybrid(&provider, &provider, chain, tx, ml_pub, ms,
        other_pub, other_sig) != Result::valid, "valid substituted key and signature");
    require(verify_hybrid(nullptr, &provider, chain, tx, ml_pub, ms, slh_pub, ss)
        == Result::unsupported, "missing first provider");
    require(verify_hybrid(&provider, nullptr, chain, tx, ml_pub, ms, slh_pub, ss)
        == Result::unsupported, "missing second provider");
    ss.pop_back();
    require(check() == Result::malformed, "truncation");
}
