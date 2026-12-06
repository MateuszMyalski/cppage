#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <ostream>

#include "csprng.hpp"
#include "hmac.hpp"

int main(int argc, char *argv[]) {
    std::cout << "Stage 1 testing app!" << std::endl;

    CSPRNG csprng = CSPRNG();

    auto random_byte = csprng.generate();
    if (random_byte.has_value()) {
        printf("CSPRNG: Random byte %x\r\n", std::to_integer<std::uint8_t>(*random_byte));

    } else {
        printf("CSPRNG: Error %d\r\n", random_byte.error());
    }

    std::array<uint8_t, 64> hmac_key = {};
    std::array<uint8_t, 256> hmac_data = {};
    HMAC_SHA_256 hmac = HMAC_SHA_256(std::as_bytes(std::span{hmac_key}));

    hmac.update(std::as_bytes(std::span{hmac_data}));
    HMAC_SHA_256::Mac mac = hmac.final();
    printf("HMAC SHA-256: \r\n");
    size_t n = 0;
    for (auto &byte : mac) {
        std::array<char, 12> buffer;
        snprintf(buffer.data(), buffer.size(), " [%2ld] 0x%x", n++, std::to_integer<std::uint8_t>(byte));
        printf("%8s", buffer.data());
        if (n % 3 == 0) {
            printf("\r\n");
        }
    }
    printf("\r\n");


    return 0;
}
