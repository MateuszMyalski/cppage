#include <array>
#include <cstddef>
#include <expected>
#include <span>

class HMAC_SHA_256 {
  public:
    using Error = int;
    using Mac = std::array<std::byte, 16>;

    HMAC_SHA_256(std::span<const std::byte> key);
    ~HMAC_SHA_256();

    Error reset() noexcept;
    Error update(std::span<const std::byte> data) noexcept;
    std::expected<Mac, Error> final() noexcept;
};
