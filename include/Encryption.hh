
#ifndef FFXN_ENCRYPTION_HH
#define FFXN_ENCRYPTION_HH

#include "KeyDerivation.hh"

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace ffxf {

    using Nonce = std::array<std::byte, 24>;
    using Ciphertext = std::vector<std::byte>;
    using Plaintext = std::vector<std::byte>;

    Nonce generateNonce();

    Ciphertext encrypt(
        std::span<const std::byte> plaintext,
        const DerivedKey& key,
        const Nonce& nonce
    );

    Plaintext decrypt(
        std::span<const std::byte> ciphertext,
        const DerivedKey& key,
        const Nonce& nonce
    );

}

#endif
