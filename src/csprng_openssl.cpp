#include "csprng.hpp"

#include <openssl/err.h>
#include <openssl/rand.h>

CSPRNG::CSPRNG() {}

std::expected<std::byte, CSPRNG::Error> CSPRNG::generate() noexcept {
    uint8_t random_byte;
    int status = RAND_priv_bytes(&random_byte, 1);

    // TODO: Does OpenSSL have any macro as success?
    if (status != 1) {
        return std::unexpected(ERR_get_error());
    }

    return std::byte{random_byte};
}

CSPRNG::~CSPRNG() {}
