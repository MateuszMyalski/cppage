#pragma once

#include <cstddef>
#include <expected>

class CSPRNG {

  public:
    using Error = int;

    CSPRNG();
    ~CSPRNG();

    std::expected<std::byte, Error> generate() noexcept;
};
