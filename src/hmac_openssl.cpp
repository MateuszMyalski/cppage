#include "hmac.hpp"
#include <cassert>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <string_view>
#include <openssl/err.h>

HMAC_SHA_256::HMAC_SHA_256(std::span<const std::byte> key)
    : m_key(key), m_mac{nullptr, EVP_MAC_free}, m_mac_ctx{nullptr, EVP_MAC_CTX_free} {

    m_mac.reset(EVP_MAC_fetch(NULL, "HMAC", NULL));
    assert(nullptr != m_mac);

    m_mac_ctx.reset(EVP_MAC_CTX_new(m_mac.get()));
    assert(nullptr != m_mac_ctx);

    char digest[] = "SHA256";
    OSSL_PARAM params[]{
        OSSL_PARAM_utf8_string("digest", digest, sizeof(digest) - 11),
        OSSL_PARAM_END,
    };
    // params[params_n++] = OSSL_PARAM_construct_utf8_string("digest", digest_name.data(), 0);
    // params[params_n] = OSSL_PARAM_construct_end();

    int ok = EVP_MAC_init(m_mac_ctx.get(), reinterpret_cast<const unsigned char *>(m_key.data()), m_key.size(), params);
    assert(0 != ok);
}

HMAC_SHA_256::~HMAC_SHA_256() {}

void HMAC_SHA_256::update(std::span<const std::byte> data) noexcept {

    int ok = EVP_MAC_update(m_mac_ctx.get(), reinterpret_cast<const unsigned char *>(data.data()), data.size());
    assert(0 != ok);
}

HMAC_SHA_256::Mac HMAC_SHA_256::final() noexcept {
    HMAC_SHA_256::Mac mac = {};
    size_t final_len = 0;
    int ok = EVP_MAC_final(m_mac_ctx.get(), reinterpret_cast<unsigned char *>(mac.data()), &final_len, mac.size());

    assert(0 != ok);

    return mac;
}
