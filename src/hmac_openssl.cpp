#include "hmac.hpp"

#include <openssl/evp.h>
#include <openssl/hmac.h>

HMAC_SHA_256::HMAC_SHA_256(std::span<const std::byte> key) {
    EVP_MAC *mac = EVP_MAC_fetch(NULL, getenv("MY_MAC"), NULL);
}

HMAC_SHA_256::~HMAC_SHA_256() {}

HMAC_SHA_256::Error HMAC_SHA_256::reset() noexcept { return 1; }

HMAC_SHA_256::Error HMAC_SHA_256::update(std::span<const std::byte> data) noexcept { return 1; }

std::expected<HMAC_SHA_256::Mac, HMAC_SHA_256::Error> HMAC_SHA_256::final() noexcept { return std::unexpected(1); }
