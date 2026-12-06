#include <array>
#include <cstddef>
#include <expected>
#include <memory>
#include <span>

#include <openssl/evp.h>

class HMAC_SHA_256 {
  private:
    std::span<const std::byte> m_key;
    std::unique_ptr<EVP_MAC, decltype(&EVP_MAC_free)> m_mac;
    std::unique_ptr<EVP_MAC_CTX, decltype(&EVP_MAC_CTX_free)> m_mac_ctx;

  public:
    using Mac = std::array<std::byte, 32>;

    HMAC_SHA_256(std::span<const std::byte> key);
    ~HMAC_SHA_256();

    void update(std::span<const std::byte> data) noexcept;
    Mac final() noexcept;
};
