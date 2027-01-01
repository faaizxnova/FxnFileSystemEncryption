
#include "FileHeader.hh"

#include <cassert>
#include <iostream>
#include <array>
#include <stdexcept>

int main() {

    // Test 1: Header round-trip
    ffxf::FileHeader original{};

    original.operationLimit = 3;
    original.memoryLimit = 67108864;

    original.salt = ffxf::generateSalt();
    original.nonce = ffxf::generateNonce();

    auto serialized = ffxf::serializeHeader(original);
    auto restored = ffxf::deserializeHeader(serialized);

    assert(original.magicIdentifier == restored.magicIdentifier);
    assert(original.formatVersion == restored.formatVersion);
    assert(original.kdfIdentifier == restored.kdfIdentifier);
    assert(original.flags == restored.flags);
    assert(original.operationLimit == restored.operationLimit);
    assert(original.memoryLimit == restored.memoryLimit);
    assert(original.salt == restored.salt);
    assert(original.nonce == restored.nonce);

    std::cout << "[PASS] Header round-trip\n";


    // Test 2: Integer serialization
    ffxf::SerializeHeader buffer{};

    ffxf::write64U(buffer, 0, 0x1122334455667788ULL);

    const std::array<std::byte, 8> expected = {
        std::byte{0x88}, std::byte{0x77},
        std::byte{0x66}, std::byte{0x55},
        std::byte{0x44}, std::byte{0x33},
        std::byte{0x22}, std::byte{0x11}
    };

    for(std::size_t i = 0; i < 8; i++) {
        assert(buffer[i] == expected[i]);
    }

    assert(ffxf::read64U(buffer, 0) == 0x1122334455667788ULL);

    std::cout << "[PASS] 64-bit little-endian encoding\n";


    // Test 3: Invalid header size
    bool rejected = false;

    try {
        std::array<std::byte, 63> invalid{};
        ffxf::deserializeHeader(invalid);
    }
    catch(const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);

    std::cout << "[PASS] Invalid header size rejected\n";


    // Test 4: Invalid magic identifier
    rejected = false;

    try {
        serialized[0] = std::byte{0x00};
        ffxf::deserializeHeader(serialized);
    }
    catch(const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);

    std::cout << "[PASS] Invalid magic identifier rejected\n";


    // Test 5: Unsupported format version
    rejected = false;

    try {
        serialized = ffxf::serializeHeader(original);
        serialized[4] = std::byte{0xFF};
        serialized[5] = std::byte{0xFF};

        ffxf::deserializeHeader(serialized);
    }
    catch(const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);

    std::cout << "[PASS] Unsupported format version rejected\n";


    std::cout << "\nAll tests completed!\n";

    return 0;
}
