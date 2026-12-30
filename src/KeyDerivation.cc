#include "KeyDerivation.hh"

#include <sodium.h>
#include <limits>
#include <stdexcept>

ffxf :: DerivedKey ffxf :: generateKey(std :: string_view password, const Salt & salt) {
    ffxf :: DerivedKey out {};

    
    if(password.empty()) {
        throw std :: invalid_argument("password is empty!\n");
    }

    if (password.size() > std::numeric_limits<unsigned long long>::max()) {
        throw std::length_error("Password is too large");
    }

    int result = crypto_pwhash(
        reinterpret_cast<unsigned char *>(out.data()),
        out.size(),
        password.data(),
        static_cast<unsigned long long>(password.size()),
        reinterpret_cast<const unsigned char *>(salt.data()),
        crypto_pwhash_OPSLIMIT_INTERACTIVE,
        crypto_pwhash_MEMLIMIT_INTERACTIVE,
        crypto_pwhash_ALG_ARGON2ID13
    );

    if(result != 0) {
        throw std :: runtime_error("Argon2id key derivation failed!\n");
    }
    return out;
}

ffxf :: Salt ffxf :: generateSalt() {
    ffxf :: Salt salt {};

    randombytes_buf(salt.data(), salt.size());

    return salt;
}