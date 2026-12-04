#pragma once

#include <expected>
#include <stdint.h>
#include <string_view>

class CCSPRNG {

  public:
    CCSPRNG();
    ~CCSPRNG();

    std::expected<uint8_t, std::string_view> generate() noexcept;
};
