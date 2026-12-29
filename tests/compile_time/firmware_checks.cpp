#include <array>
#include <span>

#include "terracore/core/crc8.hpp"
#include "terracore/core/endian.hpp"
#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/freertos_delay.hpp"
#include "terracore/drivers/concepts/i2c_transport.hpp"
#include "terracore/drivers/concepts/delay.hpp"

namespace {
using namespace terracore;

constexpr std::array<core::u8, 2> temperature{
    0x69, 0x27
};

constexpr std::array<core::u8, 2> humidity{
    0x38, 0x65
};

constexpr std::array<core::u8, 2> reference{
    0xBE, 0xEF
};

static_assert(core::crc8(temperature) == 0x06);
static_assert(core::crc8(humidity) == 0x4A);
static_assert(core::crc8(reference) == 0x92);
static_assert(core::crc8({}) == 0xFF);

constexpr bool test_endian16() noexcept
{
    using namespace terracore::core;

    std::array<u8, 2> buffer{};

    write_be16(buffer, 0x1234);

    if (buffer[0] != 0x12 || buffer[1] != 0x34)
        return false;

    if (read_be16(buffer) != 0x1234)
        return false;

    write_le16(buffer, 0x1234);

    if (buffer[0] != 0x34 || buffer[1] != 0x12)
        return false;

    return read_le16(buffer) == 0x1234;
}

constexpr bool test_endian32() noexcept
{
    using namespace terracore::core;

    std::array<u8, 4> buffer{};

    write_be32(buffer, 0x12345678);

    if (buffer != std::array<u8, 4>{
        0x12, 0x34, 0x56, 0x78
    })
        return false;

    if (read_be32(buffer) != 0x12345678)
        return false;

    write_le32(buffer, 0x12345678);

    if (buffer != std::array<u8, 4>{
        0x78, 0x56, 0x34, 0x12
    })
        return false;

    return read_le32(buffer) == 0x12345678;
}

static_assert(test_endian16());
static_assert(test_endian32());


static_assert(
    terracore::drivers::I2cTransport<
        terracore::hal::I2cDevice
    >
);

static_assert(
    !terracore::drivers::I2cTransport<int>
);

struct InvalidTransport {
    terracore::core::Status write(
        std::span<const terracore::core::u8> tx,
        int timeout_ms
    ) noexcept;
};

static_assert(
    !terracore::drivers::I2cTransport<InvalidTransport>
);

struct MockDelay {
    void sleep_ms(terracore::core::u32 milliseconds) noexcept;
};

static_assert(terracore::drivers::Delay<MockDelay>);
static_assert(!terracore::drivers::Delay<int>);

static_assert(
    terracore::drivers::Delay<
        terracore::hal::FreeRtosDelay
    >
);

} // namespace
