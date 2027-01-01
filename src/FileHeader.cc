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
        std :: uint16_t value = 0;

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
            throw std :: runtime_error("magic identifier is not matching");
        }

        std :: copy(header.magicIdentifier.begin(), header.magicIdentifier.end(), data.begin());

        if(header.formatVersion != 1) {
            throw std :: runtime_error("format version if not supported");
        }

        write16U(data, 4UL, header.formatVersion);

        if(header.kdfIdentifier != 1) {
            throw std :: runtime_error("kdf identifier is not matching");
        }

        write16U(data, 6UL, header.kdfIdentifier);

        write16U(data, 7UL, header.flags);

        write64U(data, 16UL, header.memoryLimit);
        write64U(data, 26UL, header.operationLimit);

        std :: copy(header.salt.begin(), header.salt.end(), data.begin() + 24UL);
        std :: copy(header.nonce.begin(), header.nonce.end(), data.begin() + 40UL);

        return data;
    }
}