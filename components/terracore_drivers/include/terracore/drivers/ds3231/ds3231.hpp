
#ifndef TERRACORE_DRIVERS_DS3231_HPP
#define TERRACORE_DRIVERS_DS3231_HPP

#include <array>
#include <span>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"
#include "terracore/core/bcd.hpp"
#include "terracore/core/datetime.hpp"

#include "terracore/drivers/concepts/i2c_transport.hpp"

namespace terracore::drivers {

template<I2cTransport Transport>
class Ds3231 final {
public:
    explicit Ds3231(Transport& device) noexcept
        : device_(device)
    {
    }

    [[nodiscard]]
    core::Result<core::DateTime> get_datetime() noexcept
    {
        constexpr std::array<core::u8, 1> tx{
            datetime_register
        };

        std::array<core::u8, 7> rx{};

        if (auto result = device_.write_read(tx, rx, timeout_ms);
            !result)
        {
            return std::unexpected(result.error());
        }

        return deserialize(rx);
    }

    [[nodiscard]]
    core::Status set_datetime(
        const core::DateTime& datetime
    ) noexcept
    {
        if (!core::is_valid_datetime(datetime))
        {
            return core::fail(core::ErrorCode::InvalidArgument);
        }

        const auto tx = serialize(datetime);

        if (auto result = device_.write(tx, timeout_ms);
            !result)
        {
            return result;
        }

        return clear_oscillator_stop_flag();
    }

    [[nodiscard]]
    core::Result<bool> is_time_valid() noexcept
    {
        const auto status = read_register(status_register);

        if (!status)
        {
            return std::unexpected(status.error());
        }

        return (*status & oscillator_stop_mask) == 0;
    }

private:
    static constexpr core::u8 datetime_register = 0x00;
    static constexpr core::u8 status_register   = 0x0F;

    static constexpr core::u8 oscillator_stop_mask = 0x80;
    static constexpr core::u8 enable_32khz_mask     = 0x08;
    static constexpr core::u8 alarm_flags_mask      = 0x03;

    static constexpr int timeout_ms = 100;

    [[nodiscard]]
    core::Result<core::u8> read_register(
        core::u8 address
    ) noexcept
    {
        const std::array<core::u8, 1> tx{address};
        std::array<core::u8, 1> rx{};

        if (auto result = device_.write_read(tx, rx, timeout_ms);
            !result)
        {
            return std::unexpected(result.error());
        }

        return rx[0];
    }

    [[nodiscard]]
    core::Status write_register(
        core::u8 address,
        core::u8 value
    ) noexcept
    {
        const std::array<core::u8, 2> tx{
            address,
            value
        };

        return device_.write(tx, timeout_ms);
    }

    [[nodiscard]]
    core::Status clear_oscillator_stop_flag() noexcept
    {
        const auto status = read_register(status_register);

        if (!status)
        {
            return std::unexpected(status.error());
        }

        // Clear OSF, preserve EN32kHz and alarm flags.
        const auto value = static_cast<core::u8>(
            (*status & enable_32khz_mask) | alarm_flags_mask
        );

        return write_register(status_register, value);
    }

    [[nodiscard]]
    static constexpr core::Result<core::DateTime> deserialize(
        std::span<const core::u8, 7> data
    ) noexcept
    {
        // Reject unsupported 12-hour mode.
        if (data[2] & 0x40)
        {
            return core::fail(core::ErrorCode::NotSupported);
        }

        // Support years from 2000 to 2099.
        if (data[5] & 0x80)
        {
            return core::fail(core::ErrorCode::OutOfRange);
        }

        constexpr std::array<core::u8, 7> masks{
            0x7F, // Seconds
            0x7F, // Minutes
            0x3F, // Hours
            0x07, // Weekday
            0x3F, // Day
            0x1F, // Month
            0xFF  // Year
        };

        // Validate BCD encoding.
        for (core::usize i = 0; i < data.size(); ++i)
        {
            const auto value = static_cast<core::u8>(
                data[i] & masks[i]
            );

            if (!core::is_valid_bcd(value))
            {
                return core::fail(core::ErrorCode::InvalidResponse);
            }
        }

        core::DateTime result{};

        result.second  = core::bcd_to_decimal(data[0] & 0x7F);
        result.minute  = core::bcd_to_decimal(data[1] & 0x7F);
        result.hour    = core::bcd_to_decimal(data[2] & 0x3F);
        result.weekday = data[3] & 0x07;
        result.day     = core::bcd_to_decimal(data[4] & 0x3F);
        result.month   = core::bcd_to_decimal(data[5] & 0x1F);

        result.year = static_cast<core::u16>(
            2000 + core::bcd_to_decimal(data[6])
        );

        if (!core::is_valid_datetime(result))
        {
            return core::fail(core::ErrorCode::InvalidResponse);
        }

        return result;
    }

    [[nodiscard]]
    static constexpr std::array<core::u8, 8> serialize(
        const core::DateTime& datetime
    ) noexcept
    {
        return {
            datetime_register,
            core::decimal_to_bcd(datetime.second),
            core::decimal_to_bcd(datetime.minute),
            core::decimal_to_bcd(datetime.hour),
            datetime.weekday,
            core::decimal_to_bcd(datetime.day),
            core::decimal_to_bcd(datetime.month),
            core::decimal_to_bcd(
                static_cast<core::u8>(datetime.year - 2000)
            )
        };
    }

    Transport& device_;
};

} // namespace terracore::drivers

#endif

