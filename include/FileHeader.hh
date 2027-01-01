#ifndef FFXN_FILE_HEADER_HH
#define FFXN_FILE_HEADER_HH

#include "KeyDerivation.hh"
#include "Encryption.hh"

#include <array>
#include <cstddef>
#include <cstdint>

namespace ffxf {
    inline constexpr std :: size_t HEADER_SIZE = 64;

    inline constexpr std :: array<std :: byte, 4> MAGIC_IDENTIFIER = {
        std :: byte{0x46},
        std :: byte{0x46},
        std :: byte{0x58},
        std :: byte{0x4E}
    };

    inline constexpr std :: uint16_t CURRENT_FORMAT_VERSION = 1;
    inline constexpr std :: uint8_t KDF_ARGON2ID = 1;

struct FileHeader {
        std :: array<std :: byte, 4> magicIdentifier = MAGIC_IDENTIFIER;
        std :: uint16_t formatVersion = CURRENT_FORMAT_VERSION;
        std :: uint8_t kdfIdentifier = KDF_ARGON2ID;
        std :: uint8_t flags = 0;
        std :: uint64_t operationLimit = 0;
        std :: uint64_t memoryLimit = 0;
        Salt salt{};
        Nonce nonce{};
    };

    using SerializeHeader = std :: array<std :: byte, HEADER_SIZE>;

    SerializeHeader serializeHeader(const FileHeader & fileHeader);

    FileHeader deserializeHeader(std :: span<const std :: byte> data);

    void write16U(SerializeHeader & data, std :: size_t offset, std :: uint16_t value);
    void write64U(SerializeHeader & data, std :: size_t offset, std :: uint64_t value);

    std :: uint16_t read16U(std :: span<const std :: byte> data, std :: size_t offset);
    std :: uint64_t read64U(std :: span<const std :: byte> data, std :: size_t offset);
}
#endif