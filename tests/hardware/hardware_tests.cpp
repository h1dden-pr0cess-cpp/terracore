#include "hardware/hardware_tests.hpp"

#include "esp_log.h"
#include "terracore/hal/i2c_bus.hpp"

namespace terracore::tests {
namespace {
constexpr char TAG[] = "TerraCore";
}

void run_hardware_tests() noexcept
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
        ESP_LOGE(
            TAG,
            "I2C initialization failed: code=%u, native=%ld",
            static_cast<unsigned>(bus.error().code),
            static_cast<long>(bus.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "I2C bus initialized successfully");

    scan_i2c(*bus);
    test_ds3231(*bus);
    test_sht41(*bus);
    test_scd41(*bus);
    test_delay();
}

} // namespace terracore::tests
