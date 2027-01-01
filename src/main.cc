
#include "Encryption.hh"

#include <sodium.h>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {

    if (sodium_init() < 0) {
        throw std::runtime_error("Libsodium initialization failed");
    }

    std::string message = "Hello FFXN! Testing authenticated encryption.";

    std::span<const std::byte> input(
        reinterpret_cast<const std::byte*>(message.data()),
        message.size()
    );

    ffxf::Salt salt = ffxf::generateSalt();
    ffxf::DerivedKey key = ffxf::generateKey("TestPassword123", salt);

    ffxf::Nonce nonce = ffxf::generateNonce();

    // Encryption
    ffxf::Ciphertext encrypted = ffxf::encrypt(input, key, nonce);
    ffxf::Ciphertext modified = encrypted;

    modified[0] ^= std :: byte{0x01};
    
    std::cout << "Encryption successful\n";
    std::cout << "Original size: " << message.size() << '\n';
    std::cout << "Encrypted size: " << encrypted.size() << '\n';

    // Decryption
    ffxf::Plaintext decrypted = ffxf::decrypt(modified, key, nonce);

    std::string recovered(
        reinterpret_cast<const char*>(decrypted.data()),
        decrypted.size()
    );

    std::cout << "Decryption successful\n";
    std::cout << "Recovered: " << recovered << '\n';

    std::cout << "Roundtrip: "
              << (message == recovered ? "PASSED" : "FAILED")
              << '\n';

    // Cleanup
    sodium_memzero(key.data(), key.size());
    sodium_memzero(decrypted.data(), decrypted.size());

    return 0;
}
