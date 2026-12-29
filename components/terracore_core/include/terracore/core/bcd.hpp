#ifndef TERRACORE_CORE_BCD_HPP
#define TERRACORE_CORE_BCD_HPP

#include "terracore/core/types.hpp"
#include <cstdint>



namespace terracore::core {


[[nodiscard]]
constexpr u8 bcd_to_decimal(u8 value) noexcept
{
    return static_cast<u8>(
        (value >> 4) * 10 + (value & 0x0F)
    );
}

[[nodiscard]]
constexpr u8 decimal_to_bcd(u8 value) noexcept
{
    return static_cast<u8>(
        ((value / 10) << 4) | (value % 10)
    ); 
}

[[nodiscard]]
constexpr bool is_valid_bcd(u8 value) noexcept
{
    return (value >> 4) <= 9 &&
           (value & 0x0F) <= 9;
}

} // namespace terracore::core

#endif
