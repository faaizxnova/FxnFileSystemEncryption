#include "KeyDerivation.hh"

#include <sodium.h>
#include <iostream>
#include <stdexcept>

int main() {
    if (sodium_init() < 0) {
        throw std::runtime_error("Libsodium initialization failed");
    }

    std::string_view password = "Ffxn_Test_Password";

    ffxf::Salt salt1 = ffxf::generateSalt();

    ffxf::DerivedKey key1 = ffxf::generateKey(password, salt1);
    ffxf::DerivedKey key2 = ffxf::generateKey(password, salt1);

    std::cout << "Test 1: "
              << (key1 == key2 ? "PASSED" : "FAILED")
              << '\n';

    ffxf::Salt salt2 = ffxf::generateSalt();

    ffxf::DerivedKey key3 = ffxf::generateKey(password, salt2);

    std::cout << "Test 2: "
              << (key1 != key3 ? "PASSED" : "FAILED")
              << '\n';

    // Clear sensitive key material
    sodium_memzero(key1.data(), key1.size());
    sodium_memzero(key2.data(), key2.size());
    sodium_memzero(key3.data(), key3.size());

    return 0;
}