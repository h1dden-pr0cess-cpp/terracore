#include "hardware/hardware_tests.hpp"

#include "esp_log.h"
#include "esp_timer.h"
#include "terracore/hal/freertos_delay.hpp"

namespace terracore::tests {
namespace {
constexpr char TAG[] = "TerraCore";
}

void test_delay() noexcept
{
    terracore::hal::FreeRtosDelay delay;

    const auto start = esp_timer_get_time();

    delay.sleep_ms(10);

    const auto end = esp_timer_get_time();
    const auto elapsed = end - start;

    ESP_LOGI(
        TAG,
        "Requested: 10000 us, elapsed: %lld us",
        static_cast<long long>(elapsed)
    );
}

} // namespace terracore::tests
