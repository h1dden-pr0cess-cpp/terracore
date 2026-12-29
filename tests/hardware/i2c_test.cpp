#include "hardware/hardware_tests.hpp"

#include "esp_log.h"
#include "terracore/core/types.hpp"
#include "terracore/hal/i2c_bus.hpp"

namespace terracore::tests {
namespace {
constexpr char TAG[] = "TerraCore";
}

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

} // namespace terracore::tests
