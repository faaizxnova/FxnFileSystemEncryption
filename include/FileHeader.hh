#ifndef FFXN_FILE_HEADER_HH
#define FFXN_FILE_HEADER_HH

#include "KeyDerivation.hh"
#include "Encryption.hh"

#include <array>
#include <cstddef>
#include <cstdint>

namespace ffxf {
    struct FileHeader {
        std :: array<std :: byte, 4> magicIdentifier;
        std :: uint16_t formateVersion;
        std :: uint8_t kdfIdentifier;
        std :: uint8_t flags;
        std :: uint64_t operationLimit;
        std :: uint64_t memoryLimit;
        Salt salt;
        Nonce nonce;
    };
}
#endif