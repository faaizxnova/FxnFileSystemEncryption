#include "KeyDerivation.hh"

#include <sodium.h>
#include <limits>
#include <stdexcept>
#include <iostream>

DerivedKey ffxf :: generateKey(std :: string_view password, const Salt & salt) {
    DerivedKey out = {};
    try {
        if(password.empty()) {
            throw std :: invalid_argument("password is empty!\n");
        }

        int result = crypto_pwhash(
            reinterpret_cast<unsigned char *>(out.data()),
            32,
            reinterpret_cast<const char *>(password.data()),
            password.size(),
            reinterpret_cast<const unsigned char *>(salt.data()),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE,
            crypto_pwhash_ALG_ARGON2ID13
        );

        if(result == -1) {
            throw std :: runtime_error("Argon2id key derivation failed!\n");
        }
    } catch (const std::runtime_error& err) {
        std :: cerr << "Runtime error: " << err.what() << '\n';
    } catch (const std::invalid_argument& err) {
        std :: cerr << "Invalid argument: " << err.what() << '\n';
    }
}
