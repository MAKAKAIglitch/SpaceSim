#pragma once

#include <cstdint>
#include <string_view>

namespace spacesim::core {

struct Version final {
    std::uint16_t major;
    std::uint16_t minor;
    std::uint16_t patch;
};

inline constexpr Version kVersion{0, 0, 2};
inline constexpr std::string_view kVersionString{"0.0.2"};

[[nodiscard]] constexpr Version version() noexcept {
    return kVersion;
}

[[nodiscard]] constexpr std::string_view version_string() noexcept {
    return kVersionString;
}

} // namespace spacesim::core
