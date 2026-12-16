#include <cstdint>

#include "esp_log.h"
#include "esp_chip_info.h"
#include "esp_system.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {

constexpr char TAG[] = "EnvironmentMonitor";

}

extern "C" void app_main()
{
    esp_chip_info_t chip_info{};
    esp_chip_info(&chip_info);

    ESP_LOGI(TAG, "Environment Monitor started");

    ESP_LOGI(TAG, "CPU cores: %d", chip_info.cores);

    ESP_LOGI(
        TAG,
        "Free heap: %lu bytes",
        static_cast<unsigned long>(
            esp_get_free_heap_size()
        )
    );

    std::uint32_t counter = 0;

    while (true) {
        ESP_LOGI(
            TAG,
            "Heartbeat: %lu",
            static_cast<unsigned long>(counter++)
        );

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
