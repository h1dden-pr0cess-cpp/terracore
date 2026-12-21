#ifndef TERRACORE_CORE_ENDIAN_HPP
#define TERRACORE_CORE_ENDIAN_HPP

#include <span>

#include "terracore/core/types.hpp"

namespace terracore::core {

[[nodiscard]]
constexpr u16 read_be16(
    std::span<const u8, 2> data
) noexcept
{
    return static_cast<u16>(
        (static_cast<u16>(data[0]) << 8) | data[1]
    );
}


[[nodiscard]]
constexpr u16 read_le16(
    std::span<const u8, 2> data
) noexcept
{
    return static_cast<u16>(
        (static_cast<u16>(data[1]) << 8) | data[0]
    );
}


[[nodiscard]]
constexpr u32 read_be32(
    std::span<const u8, 4> data
) noexcept
{
    return (static_cast<u32>(data[0]) << 24) |
           (static_cast<u32>(data[1]) << 16) |
           (static_cast<u32>(data[2]) << 8)  |
            static_cast<u32>(data[3]);
}

[[nodiscard]]
constexpr u32 read_le32(
    std::span<const u8, 4> data
) noexcept
{
    return (static_cast<u32>(data[3]) << 24) |
           (static_cast<u32>(data[2]) << 16) |
           (static_cast<u32>(data[1]) << 8)  |
            static_cast<u32>(data[0]);
}

constexpr void write_be16(
    std::span<u8, 2> data,
    u16 value
) noexcept
{
    data[0] = static_cast<u8>(value >> 8);
    data[1] = static_cast<u8>(value);
}

constexpr void write_le16(
    std::span<u8, 2> data,
    u16 value
) noexcept
{
    data[1] = static_cast<u8>(value >> 8);
    data[0] = static_cast<u8>(value);
}

constexpr void write_be32(
    std::span<u8, 4> data,
    u32 value
) noexcept
{
    data[0] = static_cast<u8>(value >> 24);
    data[1] = static_cast<u8>(value >> 16);
    data[2] = static_cast<u8>(value >> 8);
    data[3] = static_cast<u8>(value);
}

constexpr void write_le32(
    std::span<u8, 4> data,
    u32 value
) noexcept
{
    data[3] = static_cast<u8>(value >> 24);
    data[2] = static_cast<u8>(value >> 16);
    data[1] = static_cast<u8>(value >> 8);
    data[0] = static_cast<u8>(value);
}

} // namespace terracore::core

#endif
