#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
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

    const std::array<uint8_t, 32> mac_kat = {0xc7, 0x0b, 0x9f, 0x4d, 0x66, 0x5b, 0xd6, 0x29, 0x74, 0xaf, 0xc8,
                                             0x35, 0x82, 0xde, 0x81, 0x0e, 0x72, 0xa4, 0x1a, 0x58, 0xdb, 0x82,
                                             0xc5, 0x38, 0xa9, 0xd7, 0x34, 0xc9, 0x26, 0x6d, 0x32, 0x1e};
    std::array<std::byte, 3> hmac_key = {
        static_cast<std::byte>('k'),
        static_cast<std::byte>('e'),
        static_cast<std::byte>('y'),
    };
    std::array<std::byte, 5> hmac_data = {
        static_cast<std::byte>('H'), static_cast<std::byte>('e'), static_cast<std::byte>('l'),
        static_cast<std::byte>('l'), static_cast<std::byte>('o'),
    };
    HMAC_SHA_256 hmac = HMAC_SHA_256(std::span{hmac_key});

    hmac.update(std::span{hmac_data});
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
    assert(0 == memcmp(mac_kat.data(), mac.data(), mac.size()));

    return 0;
}
