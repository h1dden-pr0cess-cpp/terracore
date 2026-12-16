#include "terracore/hal/i2c_bus.hpp"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {

constexpr char TAG[] = "TerraCore";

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

    auto bus = terracore::hal::I2cBus::create(config);

    if (!bus) {
        ESP_LOGE(
            TAG,
            "I2C initialization failed: %s",
            esp_err_to_name(bus.error())
        );

        return;
    }

    ESP_LOGI(TAG, "I2C bus initialized successfully");

    ESP_LOGI(
        TAG,
        "I2C bus valid: %s",
        bus->valid() ? "true" : "false"
    );

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

