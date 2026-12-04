#pragma once

#include <expected>
#include <stdint.h>
#include <string_view>

class CRand {

  public:
    CRand();
    ~CRand();

    std::expected<uint8_t, std::string_view> generate() noexcept;
};
