#ifndef FFXN_KEY_DERIVATION_HH
#define FFXN_KEY_DERIVATION_HH

#include <array>
#include <string_view>

using Salt = std :: array<std :: byte, 16>;
using DerivedKey = std :: array<std :: byte, 32>;

namespace ffxf {
    DerivedKey generateKey(std :: string_view password, const Salt & salt);
    Salt generateSalt();
}

#endif