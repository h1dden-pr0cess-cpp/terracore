#include "hardware/hardware_tests.hpp"

#include <ctime>

#include "esp_log.h"
#include "terracore/hal/sntp.hpp"

namespace terracore::tests {

namespace {
constexpr char TAG[] = "SntpTest";
constexpr core::u32 sync_timeout_ms = 15'000;
}

void test_sntp() noexcept
{
    hal::Sntp sntp;

    ESP_LOGI(TAG, "Starting SNTP test...");

    if (auto result = sntp.initialize(); !result)
    {
        ESP_LOGE(
            TAG,
            "Initialization failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "Waiting for synchronization...");

    if (auto result = sntp.wait_for_sync(sync_timeout_ms);
        !result)
    {
        ESP_LOGE(
            TAG,
            "Synchronization failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    const std::time_t timestamp = std::time(nullptr);

    std::tm utc{};

    if (::gmtime_r(&timestamp, &utc) == nullptr)
    {
        ESP_LOGE(TAG, "Failed to convert timestamp");
        return;
    }

    ESP_LOGI(
        TAG,
        "Unix timestamp: %lld",
        static_cast<long long>(timestamp)
    );

    ESP_LOGI(
        TAG,
        "UTC: %04d-%02d-%02d %02d:%02d:%02d",
        utc.tm_year + 1900,
        utc.tm_mon + 1,
        utc.tm_mday,
        utc.tm_hour,
        utc.tm_min,
        utc.tm_sec
    );

    ESP_LOGI(TAG, "SNTP hardware test PASSED");

    
    sntp.stop();

    test_system_clock();

    test_rtc_sync();
}

} // namespace terracore::tests
