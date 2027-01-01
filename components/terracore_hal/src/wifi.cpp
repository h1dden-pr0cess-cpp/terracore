#include "terracore/hal/wifi.hpp"

#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "esp_wifi_default.h"

#include "terracore/hal/detail/esp_error.hpp"
#include "terracore/core/try.hpp"
#include "terracore/core/scope_exit.hpp"

#include <string_view>

#include <cstring>

namespace terracore::hal {

constexpr char TAG[] = "Wifi";

void Wifi::event_handler(
    void* arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void* event_data
) noexcept
{
    auto* self = static_cast<Wifi*>(arg);

    self->handle_event(
        event_base,
        event_id,
        event_data
    );
}

void Wifi::handle_event(
    esp_event_base_t event_base,
    int32_t event_id,
    void* event_data
) noexcept
{
    if (event_base == WIFI_EVENT)
    {
        switch (event_id)
        {
            case WIFI_EVENT_STA_CONNECTED:
                state_.store(
                    WifiState::Connecting,
                    std::memory_order_relaxed
                );
                break;

            case WIFI_EVENT_STA_DISCONNECTED:
                state_.store(
                    WifiState::Disconnected,
                    std::memory_order_relaxed
                );
                break;

            default:
                break;
        }
    }
    else if (event_base == IP_EVENT)
    {
        switch (event_id)
        {
            case IP_EVENT_STA_GOT_IP:
            {
                const auto* event =
                    static_cast<const ip_event_got_ip_t*>(event_data);

                ESP_LOGI(
                    "Wifi",
                    "IP address: " IPSTR,
                    IP2STR(&event->ip_info.ip)
                );

                state_.store(
                    WifiState::Connected,
                    std::memory_order_relaxed
                );

                break;
            }
                case IP_EVENT_STA_LOST_IP:
                state_.store(
                    WifiState::Disconnected,
                    std::memory_order_relaxed
                );
                break;

            default:
                break;
        }
    }
}



core::Status Wifi::initialize() noexcept
{
    if (netif_ != nullptr)
    {
        return core::fail(
            core::ErrorCode::AlreadyInitialized
        );
    }

    // 1. Create the station interface.
    netif_ = esp_netif_create_default_wifi_sta();

    auto netif_guard = core::scope_exit([this]() noexcept
    {
        esp_netif_destroy_default_wifi(netif_);
        netif_ = nullptr;

        state_.store(
            WifiState::Uninitialized,
            std::memory_order_relaxed
        );
    });

    // 2. Initialize the Wi-Fi driver.
    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();

    TC_TRY(detail::check_error(
        esp_wifi_init,
        &config
    ));

    auto driver_guard = core::scope_exit([]() noexcept
    {
        ESP_ERROR_CHECK(esp_wifi_deinit());
    });

    // 3. Register Wi-Fi events.
    TC_TRY(detail::check_error(
        esp_event_handler_instance_register,
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &Wifi::event_handler,
        this,
        &wifi_handler_
    ));

    auto wifi_handler_guard = core::scope_exit(
        [this]() noexcept
        {
            ESP_ERROR_CHECK(
                esp_event_handler_instance_unregister(
                    WIFI_EVENT,
                    ESP_EVENT_ANY_ID,
                    wifi_handler_
                )
            );

            wifi_handler_ = nullptr;
        }
    );

    // 4. Register IP events.
    TC_TRY(detail::check_error(
        esp_event_handler_instance_register,
        IP_EVENT,
        ESP_EVENT_ANY_ID,
        &Wifi::event_handler,
        this,
        &ip_handler_
    ));

    auto ip_handler_guard = core::scope_exit(
        [this]() noexcept
        {
            ESP_ERROR_CHECK(
                esp_event_handler_instance_unregister(
                    IP_EVENT,
                    ESP_EVENT_ANY_ID,
                    ip_handler_
                )
            );

            ip_handler_ = nullptr;
        }
    );

    // 5. Configure the driver.
    TC_TRY(detail::check_error(
        esp_wifi_set_storage,
        WIFI_STORAGE_RAM
    ));

    TC_TRY(detail::check_error(
        esp_wifi_set_mode,
        WIFI_MODE_STA
    ));

    // 6. Start the driver.
    TC_TRY(detail::check_error(esp_wifi_start));

    state_.store(
        WifiState::Disconnected,
        std::memory_order_relaxed
    );

    // 7. Commit initialization.
    ip_handler_guard.release();
    wifi_handler_guard.release();
    driver_guard.release();
    netif_guard.release();

    ESP_LOGI(TAG, "Wi-Fi initialized successfully");

    return {};
}


core::Status Wifi::connect(
    const WifiConfig& config
) noexcept
{
    const auto current_state = state();

    if (current_state == WifiState::Uninitialized)
        return core::fail(core::ErrorCode::NotInitialized);

    if (current_state != WifiState::Disconnected)
        return core::fail(core::ErrorCode::InvalidState);

    wifi_config_t wifi_config{};

    // Validate SSID.
    if (config.ssid.empty() ||
        config.ssid.size() > sizeof(wifi_config.sta.ssid) ||
        config.ssid.find('\0') != std::string_view::npos)
    {
        return core::fail(core::ErrorCode::InvalidArgument);
    }

    // Validate WPA2 passphrase.
    if (config.password.size() < 8 ||
        config.password.size() >= sizeof(wifi_config.sta.password) ||
        config.password.find('\0') != std::string_view::npos)
    {
        return core::fail(core::ErrorCode::InvalidArgument);
    }

    std::memcpy(
        wifi_config.sta.ssid,
        config.ssid.data(),
        config.ssid.size()
    );

    std::memcpy(
        wifi_config.sta.password,
        config.password.data(),
        config.password.size()
    );

    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    TC_TRY(detail::check_error(
        esp_wifi_set_config,
        WIFI_IF_STA,
        &wifi_config
    ));

    state_.store(
        WifiState::Connecting,
        std::memory_order_relaxed
    );

    auto state_guard = core::scope_exit([this]() noexcept
    {
        state_.store(
            WifiState::Disconnected,
            std::memory_order_relaxed
        );
    });

    TC_TRY(detail::check_error(esp_wifi_connect));

    state_guard.release();

    ESP_LOGI(TAG, "Connection requested");

    return {};
}
    
} // namespace terracore::hal
  //
  //
  // config.ssid = "Aperture_laba";
  // config.password = "zqasGroom28Hiq";
  //
  




