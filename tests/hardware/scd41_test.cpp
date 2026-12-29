#include "hardware/hardware_tests.hpp"

#include "esp_log.h"

#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/freertos_delay.hpp"

#include "terracore/drivers/scd41/scd41.hpp"

namespace terracore::tests {

namespace {
constexpr char TAG[] = "TerraCore";
}

void test_scd41(const hal::I2cBus& bus) noexcept
{
    auto device = hal::I2cDevice::create(bus, 0x62);

    if (!device)
    {
        ESP_LOGE(
            TAG,
            "Failed to create SCD41: code=%d, native=%d",
            static_cast<int>(device.error().code),
            static_cast<int>(device.error().native_code)
        );

        return;
    }

    hal::FreeRtosDelay delay;
    drivers::Scd41 sensor{*device, delay};

    // Attempt to recover the previous sensor state.
    ESP_LOGI(TAG, "Recovering SCD41 state...");

    if (auto result = sensor.stop_periodic_measurement();
        !result)
    {
        ESP_LOGW(
            TAG,
            "SCD41 recovery stop failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        // Diagnostic recovery attempt.
        delay.sleep_ms(500);
    }
    else
    {
        ESP_LOGI(TAG, "SCD41 returned to idle mode");
    }

    // Start periodic measurement.
    if (auto result = sensor.start_periodic_measurement();
        !result)
    {
        ESP_LOGE(
            TAG,
            "Failed to start SCD41: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "SCD41 periodic measurement started");

    bool received = false;
    bool measurement_failed = false;

    // Wait for the first measurement.
    for (int i = 0; i < 20; ++i)
    {
        delay.sleep_ms(500);

        auto measurement = sensor.measure();

        if (!measurement)
        {
            if (measurement.error().code ==
                core::ErrorCode::NotReady)
            {
                ESP_LOGI(TAG, "SCD41: waiting for data...");
                continue;
            }

            ESP_LOGE(
                TAG,
                "SCD41 measurement failed: code=%d, native=%d",
                static_cast<int>(measurement.error().code),
                static_cast<int>(measurement.error().native_code)
            );

            measurement_failed = true;
            break;
        }

        ESP_LOGI(
            TAG,
            "CO2: %u ppm",
            static_cast<unsigned>(measurement->co2.ppm)
        );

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

        received = true;
        break;
    }

    if (!received && !measurement_failed)
    {
        ESP_LOGE(TAG, "SCD41 timed out waiting for data");
    }

    // Stop periodic measurement before releasing the device.
    if (auto result = sensor.stop_periodic_measurement();
        !result)
    {
        ESP_LOGE(
            TAG,
            "Failed to stop SCD41: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "SCD41 measurement stopped");

    if (received)
    {
        ESP_LOGI(TAG, "SCD41 hardware test PASSED");
    }
}

} // namespace terracore::tests
