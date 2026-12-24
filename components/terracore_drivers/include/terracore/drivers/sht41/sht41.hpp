#ifndef TERRACORE_DRIVERS_SHT41_HPP
#define TERRACORE_DRIVERS_SHT41_HPP

#include <array>
#include <span>
#include <algorithm>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"
#include "terracore/core/units.hpp"
#include "terracore/core/crc8.hpp"
#include "terracore/core/endian.hpp"

#include "terracore/drivers/concepts/i2c_transport.hpp"
#include "terracore/drivers/concepts/delay.hpp"

namespace terracore::drivers {

struct Sht41Measurement {
    core::Celsius temperature;
    core::RelativeHumidity humidity;
};

template<I2cTransport Transport, Delay DelayProvider>
class Sht41 final {
public:
    explicit Sht41(
        Transport& device,
        DelayProvider& delay
    ) noexcept
        : device_(device),
          delay_(delay)
    {
    }

    [[nodiscard]]
    core::Result<Sht41Measurement> measure() noexcept
    {
        constexpr std::array<core::u8, 1> command{0xFD};
        std::array<core::u8, 6> buffer{};

        if(auto result = device_.write(command, 100); !result)
        {
            return std::unexpected(result.error());
        }

        delay_.sleep_ms(10);

        if(auto result = device_.read(buffer, 100); !result)
        {
            return std::unexpected(result.error());
        }

        if(auto result = crc8_validation(buffer); !result)
        {
            return std::unexpected(result.error());
        }
        
        return deserialize(buffer);
    }



private:
    [[nodiscard]] 
    static constexpr core::Status 
        crc8_validation(
                std::span<const core::u8, 6> data
                ) noexcept
    {
        if(const auto temperature_crc = terracore::core::crc8(data.subspan<0,2>()); 
                temperature_crc != data[2])
        {
            return core::fail(core::ErrorCode::ChecksumMismatch);
        }

        if(const auto humidity_crc = terracore::core::crc8(data.subspan<3,2>());
                    humidity_crc != data[5])
        {
            return core::fail(core::ErrorCode::ChecksumMismatch);
        }

        return {};
    }

    [[nodiscard]]
    static constexpr Sht41Measurement deserialize(
        std::span<const core::u8, 6> data
    ) noexcept
    {
        const auto raw_temperature = 
            core::read_be16(data.subspan<0,2>());

        const auto raw_humidity = 
            core::read_be16(data.subspan<3,2>());
       
        Sht41Measurement result{};     

        result.temperature.value = 
            -45.0f + 175.0f * raw_temperature / 65535.0f;

        result.humidity.percent = std::clamp( 
                -6.0f + 125.0f * raw_humidity / 65535.0f,
                0.0f,
                100.0f
                );

        return result;
    }


    Transport& device_;
    DelayProvider& delay_;
};

} // namespace terracore::drivers

#endif
