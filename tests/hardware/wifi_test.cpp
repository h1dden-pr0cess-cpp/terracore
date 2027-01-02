#include "hardware/hardware_tests.hpp"
#include "hardware/wifi_credentials.hpp"

#include "esp_log.h"
#include "esp_timer.h"

#include "terracore/hal/wifi.hpp"
#include "terracore/hal/freertos_delay.hpp"

namespace terracore::tests {

namespace {

constexpr char TAG[] = "WifiTest";

constexpr core::u32 poll_interval_ms = 100;
constexpr core::i64 connection_timeout_us = 30'000'000;

} // namespace

void test_wifi() noexcept
{
    static hal::Wifi wifi;

    hal::FreeRtosDelay delay;

    ESP_LOGI(TAG, "Starting Wi-Fi initialization test...");

    if (auto result = wifi.initialize(); !result)
    {
        ESP_LOGE(
            TAG,
            "Initialization failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "Wi-Fi initialization PASSED");

    const hal::WifiConfig config{
        .ssid = wifi_ssid,
        .password = wifi_password
    };

    ESP_LOGI(TAG, "Connecting to access point...");

    if (auto result = wifi.connect(config); !result)
    {
        ESP_LOGE(
            TAG,
            "Connection request failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return;
    }

    const auto start = esp_timer_get_time();

    while (true)
    {
        const auto current_state = wifi.state();

        if (current_state == hal::WifiState::Connected)
        {
            ESP_LOGI(TAG, "Wi-Fi connection test PASSED");

            test_sntp();

            return;
        } 

        if (current_state == hal::WifiState::Disconnected)
        {
            ESP_LOGE(TAG, "Wi-Fi connection failed");
            return;
        }

        if (esp_timer_get_time() - start >= connection_timeout_us)
        {
            ESP_LOGE(TAG, "Wi-Fi connection test timed out");
            return;
        }

        delay.sleep_ms(poll_interval_ms);
    }
}

} // namespace terracore::tests
