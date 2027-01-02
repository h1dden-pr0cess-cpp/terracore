#include "terracore/hal/sntp.hpp"

#include "terracore/core/try.hpp"
#include "terracore/hal/detail/esp_error.hpp"

#include "esp_netif_sntp.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"

namespace terracore::hal {

namespace {

constexpr char TAG[] = "Sntp";
constexpr char ntp_server[] = "pool.ntp.org";

} // namespace

Sntp::~Sntp() noexcept
{
    stop();
}

core::Status Sntp::initialize() noexcept
{
    if (initialized_)
    {
        return core::fail(
            core::ErrorCode::AlreadyInitialized
        );
    }

    esp_sntp_config_t config =
        ESP_NETIF_SNTP_DEFAULT_CONFIG(ntp_server);

    TC_TRY(detail::check_error(
        esp_netif_sntp_init,
        &config
    ));

    initialized_ = true;

    ESP_LOGI(TAG, "SNTP initialized");

    return {};
}

core::Status Sntp::wait_for_sync(
    core::u32 timeout_ms
) noexcept
{
    if (!initialized_)
    {
        return core::fail(
            core::ErrorCode::NotInitialized
        );
    }

    if (timeout_ms == 0)
    {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const core::u64 ticks =
        (
            static_cast<core::u64>(timeout_ms) *
            configTICK_RATE_HZ + 999
        ) / 1000;

    if (ticks >= static_cast<core::u64>(portMAX_DELAY))
    {
        return core::fail(
            core::ErrorCode::OutOfRange
        );
    }

    TC_TRY(detail::check_error(
        esp_netif_sntp_sync_wait,
        static_cast<TickType_t>(ticks)
    ));

    ESP_LOGI(TAG, "System time synchronized");

    return {};
}

void Sntp::stop() noexcept
{
    if (!initialized_)
    {
        return;
    }

    esp_netif_sntp_deinit();

    initialized_ = false;

    ESP_LOGI(TAG, "SNTP stopped");
}

} // namespace terracore::hal
