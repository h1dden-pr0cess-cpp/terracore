#ifndef TERRACORE_DRIVERS_SCD41_HPP
#define TERRACORE_DRIVERS_SCD41_HPP

#include <array>
#include <span>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"
#include "terracore/core/units.hpp"
#include "terracore/core/crc8.hpp"
#include "terracore/core/endian.hpp"

#include "terracore/drivers/concepts/i2c_transport.hpp"
#include "terracore/drivers/concepts/delay.hpp"

namespace terracore::drivers {

struct Scd41Measurement {
    core::CarbonDioxide co2;
    core::Celsius temperature;
    core::RelativeHumidity humidity;
};

template<I2cTransport Transport, Delay DelayProvider>
class Scd41 final {
public:
    explicit Scd41(
        Transport& device,
        DelayProvider& delay
    ) noexcept
        : device_(device),
          delay_(delay)
    {
    }

    [[nodiscard]]
    core::Status start_periodic_measurement() noexcept
    {
        constexpr core::u16 command = 0x21B1;
        
        return send_command(command);
    }

    [[nodiscard]]
    core::Status stop_periodic_measurement() noexcept
    {
        constexpr core::u16 command = 0x3F86;

        if(auto result = send_command(command); !result)
        {
            return std::unexpected(result.error());
        }

        delay_.sleep_ms(500);

        return {};
    }

    [[nodiscard]]
    core::Result<bool> is_data_ready() noexcept
    {
        constexpr core::u16 command = 0xE4B8;
        constexpr core::u16 ready_mask = 0x07FF;

        std::array<core::u8, 3> rx{};

        if (auto result = send_command(command); !result)
        {
            return std::unexpected(result.error());
        }

        delay_.sleep_ms(1);

        if (auto result = device_.read(rx, 100); !result)
        {
            return std::unexpected(result.error());
        }

        if(auto result = crc8_validation(rx); !result)
        {
            return std::unexpected(result.error());
        }

        const auto data = std::span{rx};
        const auto status = core::read_be16(data.first<2>());


        return (status & ready_mask) != 0;
    }

    [[nodiscard]]
    core::Result<Scd41Measurement> measure() noexcept
    {
        constexpr core::u16 command = 0xEC05;
        std::array<core::u8, 9> rx{};

        auto ready = is_data_ready();

        if (!ready)
        {
            return std::unexpected(ready.error());
        }

        if (!*ready)
        {
            return core::fail(core::ErrorCode::NotReady);
        }

        if (auto result = send_command(command); !result)
        {
            return std::unexpected(result.error());
        }

        delay_.sleep_ms(1);

        if (auto result = device_.read(rx, 100); !result)
        {
            return std::unexpected(result.error());
        }

        {
            const auto data = std::span{rx};

            for (core::usize i = 0; i < data.size(); i += 3)
            {
                if (auto result = crc8_validation(data.subspan(i).first<3>());
                !result)
                {
                    return std::unexpected(result.error());
                }
            }
        }
        
        
        return deserialize(rx);
    }

private:
    [[nodiscard]]
    core::Status send_command(core::u16 command) noexcept
    {
        std::array<core::u8, 2> tx{};

        core::write_be16(tx, command);

        return device_.write(tx, 100);
    }

    [[nodiscard]] 
    static constexpr core::Status 
        crc8_validation(
                std::span<const core::u8, 3> data
                ) noexcept
    {
        if(const auto crc = terracore::core::crc8(data.subspan<0,2>()); 
                crc != data[2])
        {
            return core::fail(core::ErrorCode::ChecksumMismatch);
        }

        return {};
    } 

    [[nodiscard]]
    static constexpr Scd41Measurement 
        deserialize(
            std::span<const core::u8, 9> data
            ) noexcept
    {
        Scd41Measurement result {}; 
            
        result.co2.ppm = 
            core::read_be16(data.subspan<0, 2>());

        result.temperature.value = 
            - 45.0f + 175.f * 
            static_cast<core::f32>(core::read_be16(data.subspan<3, 2>())) / 65535.0f;

        result.humidity.percent = 
            100.0f * 
            static_cast<core::f32>(core::read_be16(data.subspan<6,2>())) / 65535.0f;

        return result;
    }

    Transport& device_;
    DelayProvider& delay_;
};

} // namespace terracore::drivers

#endif
