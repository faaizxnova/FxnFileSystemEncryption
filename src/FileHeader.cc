#include "FileHeader.hh"

#include <algorithm>
#include <stdexcept>

namespace ffxf {
    void write16U(SerializedHeader & data, std :: size_t offset, std :: uint16_t value) {
        for (std :: size_t i = 0; i < 2; i++) {
            data[offset + i] = std :: byte{value & 0xFF};
            value >>= 8U;
        }
    }

    void write64U(SerializedHeader & data, std :: size_t offset, std :: uint64_t value) {
        for (std :: size_t i = 0; i < 8; i++) {
            data[offset + i] = std :: byte{value & 0xFF};
            value >>= 8U;
        }
    }

    std :: uint16_t read16U(std :: span<const std :: byte> data, std :: size_t offset) {
        std :: uint16_t value = 0;

        for (std :: size_t i = 0; i < 2; i++) {
            value |= static_cast<std :: uint16_t>(
                std :: to_integer<unsigned int>(data[offset + i]) << (8U * i)
            );
        }

        return value;
    }

    std :: uint64_t read64U(std :: span<const std :: byte> data, std :: size_t offset) {
        std :: uint64_t value = 0;

        for (std :: size_t i = 0; i < 8; i++) {
            value |= static_cast<std :: uint64_t>(
                std :: to_integer<unsigned int>(data[offset + i]) << (8U * i)
            );
        }

        return value;
    }

    SerializedHeader serializeHeader(const FileHeader& header) {
        SerializedHeader data {};

        if(header.magicIdentifier != MAGIC_IDENTIFIER) {
            throw std :: invalid_argument("magic identifier is not matching");
        }

        std :: copy(header.magicIdentifier.begin(), header.magicIdentifier.end(), data.begin());

        if(header.formatVersion != CURRENT_FORMAT_VERSION) {
            throw std :: invalid_argument("format version if not supported");
        }

        write16U(data, 4UL, header.formatVersion);

        if(header.kdfIdentifier != KDF_ARGON2ID) {
            throw std :: invalid_argument("kdf identifier is not matching");
        }

        data[6UL] = std :: byte{header.kdfIdentifier};

        if(header.flags != 0) {
            throw std :: invalid_argument("invalid flag");
        }

        data[7UL] = std :: byte{header.flags};

        write64U(data, 8UL, header.operationLimit);
        write64U(data, 16UL, header.memoryLimit);

        std :: copy(header.salt.begin(), header.salt.end(), data.begin() + 24UL);
        std :: copy(header.nonce.begin(), header.nonce.end(), data.begin() + 40UL);

        return data;
    }
}