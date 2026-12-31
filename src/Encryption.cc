
#include "Encryption.hh"

#include <sodium.h>
#include <limits>
#include <stdexcept>

namespace ffxf {

    Nonce generateNonce() {
        Nonce nonce{};

        randombytes_buf(nonce.data(), nonce.size());

        return nonce;
    }


    Ciphertext encrypt(
        std::span<const std::byte> plaintext,
        const DerivedKey& key,
        const Nonce& nonce
    ) {
        if (plaintext.size() > crypto_aead_xchacha20poly1305_ietf_MESSAGEBYTES_MAX) {
            throw std::length_error("Plaintext is too large");
        }

        if (plaintext.size() >
            std::numeric_limits<unsigned long long>::max() -
            crypto_aead_xchacha20poly1305_ietf_ABYTES) {
            throw std::length_error("Plaintext size overflow");
        }

        Ciphertext ciphertext(
            plaintext.size() +
            crypto_aead_xchacha20poly1305_ietf_ABYTES
        );

        unsigned long long ciphertextLength = 0;

        int result = crypto_aead_xchacha20poly1305_ietf_encrypt(
            reinterpret_cast<unsigned char*>(ciphertext.data()),
            &ciphertextLength,

            reinterpret_cast<const unsigned char*>(plaintext.data()),
            static_cast<unsigned long long>(plaintext.size()),

            nullptr,
            0,

            nullptr,

            reinterpret_cast<const unsigned char*>(nonce.data()),
            reinterpret_cast<const unsigned char*>(key.data())
        );

        if (result != 0) {
            throw std::runtime_error("XChaCha20-Poly1305 encryption failed");
        }

        ciphertext.resize(static_cast<std::size_t>(ciphertextLength));

        return ciphertext;
    }


    Plaintext decrypt(
        std::span<const std::byte> ciphertext,
        const DerivedKey& key,
        const Nonce& nonce
    ) {
        if (ciphertext.size() < crypto_aead_xchacha20poly1305_ietf_ABYTES) {
            throw std::invalid_argument("Ciphertext is too short");
        }

        Plaintext plaintext(ciphertext.size());

        unsigned long long plaintextLength = 0;

        int result = crypto_aead_xchacha20poly1305_ietf_decrypt(
            reinterpret_cast<unsigned char*>(plaintext.data()),
            &plaintextLength,

            nullptr,

            reinterpret_cast<const unsigned char*>(ciphertext.data()),
            static_cast<unsigned long long>(ciphertext.size()),

            nullptr,
            0,

            reinterpret_cast<const unsigned char*>(nonce.data()),
            reinterpret_cast<const unsigned char*>(key.data())
        );

        if (result != 0) {
            sodium_memzero(plaintext.data(), plaintext.size());

            throw std::runtime_error(
                "Decryption failed: authentication failed or incorrect key"
            );
        }

        plaintext.resize(static_cast<std::size_t>(plaintextLength));

        return plaintext;
    }

}
