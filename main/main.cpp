#include "esp_err.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "hardware/hardware_tests.hpp"

namespace {

constexpr char TAG[] = "TerraCore";

// Hardware test configuration.
constexpr bool run_sensor_tests = false;
constexpr bool run_wifi_tests = true;

[[nodiscard]]
esp_err_t initialize_network_platform() noexcept
{
    ESP_LOGI(TAG, "Initializing NVS...");

    if (const auto err = nvs_flash_init();
        err != ESP_OK)
    {
        ESP_LOGE(
            TAG,
            "NVS failed: %s (0x%x)",
            esp_err_to_name(err),
            static_cast<unsigned>(err)
        );

        return err;
    }

    ESP_LOGI(TAG, "NVS initialized");
    ESP_LOGI(TAG, "Initializing ESP-NETIF...");

    if (const auto err = esp_netif_init();
        err != ESP_OK)
    {
        ESP_LOGE(
            TAG,
            "ESP-NETIF failed: %s (0x%x)",
            esp_err_to_name(err),
            static_cast<unsigned>(err)
        );

        return err;
    }

    ESP_LOGI(TAG, "ESP-NETIF initialized");
    ESP_LOGI(TAG, "Creating default event loop...");

    if (const auto err = esp_event_loop_create_default();
        err != ESP_OK)
    {
        ESP_LOGE(
            TAG,
            "Default event loop failed: %s (0x%x)",
            esp_err_to_name(err),
            static_cast<unsigned>(err)
        );

        return err;
    }

    ESP_LOGI(TAG, "Default event loop created");

    return ESP_OK;
}

} // namespace

extern "C" void app_main()
{
    ESP_LOGI(TAG, "TerraCore started");

    // Initialize global network infrastructure.
    const auto network_result = initialize_network_platform();

    if (network_result != ESP_OK)
    {
        ESP_LOGE(
            TAG,
            "Network initialization failed: %s",
            esp_err_to_name(network_result)
        );
    }
    else
    {
        ESP_LOGI(
            TAG,
            "Network platform initialized successfully"
        );
    }

    // Wi-Fi hardware test.
    if constexpr (run_wifi_tests)
    {
        if (network_result == ESP_OK)
        {
            terracore::tests::test_wifi();
        }
        else
        {
            ESP_LOGW(
                TAG,
                "Wi-Fi test skipped: network unavailable"
            );
        }
    }
    else
    {
        ESP_LOGI(TAG, "Wi-Fi tests disabled");
    }

    // Sensor hardware tests.
    if constexpr (run_sensor_tests)
    {
        terracore::tests::run_hardware_tests();
    }
    else
    {
        ESP_LOGI(TAG, "Sensor tests disabled");
    }

    ESP_LOGI(TAG, "Startup tests finished");

    while (true)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
