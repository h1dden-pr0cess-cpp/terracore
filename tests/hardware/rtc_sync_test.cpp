#include "hardware/hardware_tests.hpp"

#include <chrono>

#include "esp_log.h"

#include "terracore/hal/system_clock.hpp"
#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/i2c_device.hpp"

#include "terracore/drivers/ds3231/ds3231.hpp"

namespace terracore::tests {

namespace {

constexpr char TAG[] = "RtcSyncTest";

}

void test_rtc_sync() noexcept
{
    i2c_master_bus_config_t config{};

    config.i2c_port = I2C_NUM_0;
    config.sda_io_num = GPIO_NUM_8;
    config.scl_io_num = GPIO_NUM_9;
    config.clk_source = I2C_CLK_SRC_DEFAULT;
    config.glitch_ignore_cnt = 7;
    config.flags.enable_internal_pullup = true;

    auto bus = hal::I2cBus::create(config);

    if (!bus)
    {
        ESP_LOGE(TAG, "Failed to initialize I2C bus");
        return;
    }

    auto device = hal::I2cDevice::create(*bus, 0x68);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create DS3231 device");
        return;
    }

    drivers::Ds3231 rtc{*device};
    hal::SystemClock system_clock;

    auto datetime = system_clock.get_datetime();

    if (!datetime)
    {
        ESP_LOGE(TAG, "Failed to read system clock");
        return;
    }

    if (auto result = rtc.set_datetime(*datetime); !result)
    {
        ESP_LOGE(
            TAG,
            "RTC synchronization failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    auto valid = rtc.is_time_valid();

    if (!valid || !*valid)
    {
        ESP_LOGE(TAG, "RTC time is not valid");
        return;
    }

    auto actual = rtc.get_datetime();

    if (!actual)
    {
        ESP_LOGE(TAG, "Failed to read RTC");
        return;
    }

    ESP_LOGI(
        TAG,
        "RTC UTC: %04u-%02u-%02u %02u:%02u:%02u",
        static_cast<unsigned>(actual->year),
        static_cast<unsigned>(actual->month),
        static_cast<unsigned>(actual->day),
        static_cast<unsigned>(actual->hour),
        static_cast<unsigned>(actual->minute),
        static_cast<unsigned>(actual->second)
    );

    const auto to_seconds = [](const core::DateTime& dt)
    {
        using namespace std::chrono;

        return sys_days{
            year{dt.year} / month{dt.month} / day{dt.day}
        } + hours{dt.hour}
          + minutes{dt.minute}
          + seconds{dt.second};
    };

    const auto difference =
        to_seconds(*actual) - to_seconds(*datetime);

    if (difference.count() < 0 ||
        difference.count() > 2)
    {
        ESP_LOGE(TAG, "RTC verification failed");
        return;
    }

    ESP_LOGI(TAG, "RTC synchronization test PASSED");
}

} // namespace terracore::tests
