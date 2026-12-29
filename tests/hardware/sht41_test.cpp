#include "hardware/hardware_tests.hpp"

#include "esp_log.h"
#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/freertos_delay.hpp"
#include "terracore/drivers/sht41/sht41.hpp"

namespace terracore::tests {
namespace {
constexpr char TAG[] = "TerraCore";
}

void test_sht41(const terracore::hal::I2cBus& bus) noexcept
{
    auto device = terracore::hal::I2cDevice::create(bus, 0x44);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create SHT41 device");
        return;
    }

    terracore::hal::FreeRtosDelay delay;

    terracore::drivers::Sht41 sensor{*device, delay};

    auto measurement = sensor.measure();

    if (!measurement)
    {
        ESP_LOGE(
            TAG,
            "SHT41 measurement failed: code=%d, native=%d",
            static_cast<int>(measurement.error().code),
            static_cast<int>(measurement.error().native_code)
        );

        return;
    }

    ESP_LOGI(
        TAG,
        "Temperature: %.2f C",
        static_cast<double>(measurement->temperature.value)
    );

    ESP_LOGI(
        TAG,
        "Humidity: %.2f %%",
        static_cast<double>(measurement->humidity.percent)
    );
}

} // namespace terracore::tests
