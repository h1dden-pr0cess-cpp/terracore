#ifndef TERRACORE_CORE_CRC8_HPP
#define TERRACORE_CORE_CRC8_HPP

#include <span>

#include "terracore/core/types.hpp"

namespace terracore::core {

[[nodiscard]]
constexpr u8 crc8(
    std::span<const u8> data,
    u8 polynomial = 0x31,
    u8 initial = 0xFF
) noexcept
{
    u8 crc = initial;

    for (const auto byte : data) {
        crc ^= byte;

        for (unsigned int bit = 0; bit < 8; ++bit) {
            const bool msb = (crc & 0x80) != 0;

            crc = static_cast<u8>(crc << 1);

            if (msb) {
                crc ^= polynomial;
            }
        }
    }
    return crc;
}

} // namespace terracore::core

#endif
