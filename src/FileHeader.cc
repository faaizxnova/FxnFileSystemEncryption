#include "FileHeader.hh"

#include <algorithm>
#include <stdexcept>
#include <span>

namespace ffxf {
    void write16U(SerializeHeader & data, std :: size_t offset, std :: uint16_t value) {
        for (std :: size_t i = 0; i < 2; i++) {
            data[offset + i] = static_cast<std :: byte>(value & 0xFF);
            value >>= 8U;
        }
    }

    void write64U(SerializeHeader & data, std :: size_t offset, std :: uint64_t value) {
        for (std :: size_t i = 0; i < 8; i++) {
            data[offset + i] = static_cast<std :: byte>(value & 0xFF);
            value >>= 8U;
        }
    }

    std :: uint16_t read16U(std :: span<const std :: byte> data, std :: size_t offset) {
        std :: uint16_t value = 0;

        for (std :: size_t i = 0; i < 2; i++) {
            value |= static_cast<std :: uint16_t>(
                std :: to_integer<std :: uint64_t>(data[offset + i]) << (8U * i)
            );
        }

        return value;
    }

    std :: uint64_t read64U(std :: span<const std :: byte> data, std :: size_t offset) {
        std :: uint64_t value = 0;

        for (std :: size_t i = 0; i < 8; i++) {
            value |= static_cast<std :: uint64_t>(
                std :: to_integer<std :: uint64_t>(data[offset + i]) << (8U * i)
            );
        }

        return value;
    }

    SerializeHeader serializeHeader(const FileHeader& header) {
        SerializeHeader data {};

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

    FileHeader deserializeHeader(std :: span<const std :: byte> data) {
        FileHeader header {};

        if(data.empty()) {
            throw std :: invalid_argument("no such data exists");
        }

        if(data.size() != 64) {
               throw std :: invalid_argument("data doesn't match the size");         
        }

        if(!std :: ranges :: equal(data.subspan(0, 4), std :: span<const std :: byte>{MAGIC_IDENTIFIER})) {
               throw std :: invalid_argument("magic identifier doesn't match");         
        }

        std :: array<std :: byte, 4> magicTemp {};
        std::ranges::copy(data.subspan(0, 4), magicTemp.begin());
        header.magicIdentifier = magicTemp;

        if(read16U(data, 4UL) != CURRENT_FORMAT_VERSION) {
            throw std :: invalid_argument("format version doesn't match");
        }

        header.formatVersion = read16U(data, 4UL);

        if(data[6UL] != std :: byte{KDF_ARGON2ID}) {
            throw std :: invalid_argument("kdf doesn't match");
        }

        header.kdfIdentifier = std :: to_integer<std :: uint8_t>(data[6UL]);

        if(data[7UL] != std :: byte{0x00}) {
            throw std :: invalid_argument("invalid flag");
        }

        header.flags = std :: to_integer<std :: uint8_t>(data[7UL]);

        header.operationLimit = read64U(data, 8UL);
        header.memoryLimit = read64U(data, 16UL);

        std :: array<std :: byte, 16> saltTemp {};      
        std::ranges::copy(data.subspan(24, 16), saltTemp.begin());
        header.salt = saltTemp;

        std :: array<std :: byte, 24> nonceTemp {};      
        std::ranges::copy(data.subspan(40, 24), nonceTemp.begin());
        header.nonce = nonceTemp;

        return header;
    }
}