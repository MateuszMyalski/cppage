#include "rand.hpp"
#include <cstdint>
#include <format>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <string>

CRand::CRand() {}

std::expected<uint8_t, std::string_view> CRand::generate() noexcept {

    uint8_t random_byte;
    int status = RAND_priv_bytes(&random_byte, 1);

    if (status != 1) {

        return std::unexpected(std::format("Unable to generate CSPRNG byte: %d.", ERR_get_error()));
    }

    return random_byte;
}

CRand::~CRand() {}
