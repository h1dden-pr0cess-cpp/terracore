
#include "terracore/hal/i2c_bus.hpp"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {

constexpr char TAG[] = "TerraCore";

void scan_i2c(
    const terracore::hal::I2cBus& bus
) noexcept
{
    unsigned int found = 0;

    ESP_LOGI(TAG, "Scanning I2C bus...");

    for (terracore::core::u16 address = 0x08;
         address <= 0x77;
         ++address)
    {
        const auto result = bus.probe(address);

        if (!result) {
            ESP_LOGE(
                TAG,
                "Probe failed at 0x%02X: code=%u, native=%ld",
                static_cast<unsigned int>(address),
                static_cast<unsigned int>(
                    result.error().code
                ),
                static_cast<long>(
                    result.error().native_code
                )
            );

            return;
        }

        if (*result) {
            ESP_LOGI(
                TAG,
                "Device found at 0x%02X",
                static_cast<unsigned int>(address)
            );

            ++found;
        }
    }

    ESP_LOGI(
        TAG,
        "Scan complete. Devices: %u",
        found
    );
}

} // namespace

extern "C" void app_main()
{
    ESP_LOGI(TAG, "TerraCore started");

    i2c_master_bus_config_t config{};

    config.i2c_port = I2C_NUM_0;
    config.sda_io_num = GPIO_NUM_8;
    config.scl_io_num = GPIO_NUM_9;
    config.clk_source = I2C_CLK_SRC_DEFAULT;
    config.glitch_ignore_cnt = 7;
    config.flags.enable_internal_pullup = true;

    auto bus =
        terracore::hal::I2cBus::create(config);

    if (!bus) {
        ESP_LOGE(
            TAG,
            "I2C initialization failed: code=%u, native=%ld",
            static_cast<unsigned int>(bus.error().code),
            static_cast<long>(bus.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "I2C bus initialized successfully");

    scan_i2c(*bus);

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

