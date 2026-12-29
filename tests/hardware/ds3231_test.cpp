#include "hardware/hardware_tests.hpp"

#include "esp_log.h"
#include "terracore/core/datetime.hpp"
#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/freertos_delay.hpp"
#include "terracore/drivers/ds3231/ds3231.hpp"

namespace terracore::tests {
namespace {
constexpr char TAG[] = "TerraCore";
}

void test_ds3231(const terracore::hal::I2cBus& bus) noexcept
{
    using namespace terracore;

    auto device = hal::I2cDevice::create(bus, 0x68);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create DS3231 device");
        return;
    }

    drivers::Ds3231 rtc{*device};
    hal::FreeRtosDelay delay;

    // Enable only when setting a trusted UTC time manually.
    // Update the example date/time first, then disable and reflash.
    constexpr bool initialize_rtc = false;

    if constexpr (initialize_rtc)
    {
        constexpr core::DateTime initial_time{
            .year    = 2026,
            .month   = 12,
            .day     = 26,
            .weekday = 6,  // Monday = 1, Saturday = 6.
            .hour    = 6,
            .minute  = 45,
            .second  = 0
        };

        if (auto result = rtc.set_datetime(initial_time); !result)
        {
            ESP_LOGE(
                TAG,
                "RTC initialization failed: code=%d, native=%d",
                static_cast<int>(result.error().code),
                static_cast<int>(result.error().native_code)
            );
            return;
        }

        ESP_LOGI(TAG, "DS3231 initialized with manual UTC time");
    }

    auto valid = rtc.is_time_valid();

    if (!valid)
    {
        ESP_LOGE(TAG, "Failed to read RTC status");
        return;
    }

    if (!*valid)
    {
        ESP_LOGW(TAG, "RTC time is not reliable. Synchronization required.");
        return;
    }

    for (int i = 0; i < 10; ++i)
    {
        auto datetime = rtc.get_datetime();

        if (!datetime)
        {
            ESP_LOGE(
                TAG,
                "DS3231 error: code=%d, native=%d",
                static_cast<int>(datetime.error().code),
                static_cast<int>(datetime.error().native_code)
            );

            return;
        }

        ESP_LOGI(
            TAG,
            "DS3231: %02u.%02u.%04u | Time: %02u:%02u:%02u UTC",
            static_cast<unsigned>(datetime->day),
            static_cast<unsigned>(datetime->month),
            static_cast<unsigned>(datetime->year),
            static_cast<unsigned>(datetime->hour),
            static_cast<unsigned>(datetime->minute),
            static_cast<unsigned>(datetime->second)
        );

        delay.sleep_ms(1000);
    }
}

} // namespace terracore::tests
