#ifndef TERRACORE_HAL_WIFI_HPP
#define TERRACORE_HAL_WIFI_HPP

#include <atomic>
#include <string_view>


#include "esp_event.h"
#include "esp_netif.h"


#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"

namespace terracore::hal {

enum class WifiState : core::u8 {
    Uninitialized,
    Disconnected,
    Connecting,
    Connected
};

struct WifiConfig {
    std::string_view ssid;
    std::string_view password;
};

class Wifi final {
public:
    Wifi() noexcept = default;

    Wifi(const Wifi&) = delete;
    Wifi& operator=(const Wifi&) = delete;

    Wifi(Wifi&&) = delete;
    Wifi& operator=(Wifi&&) = delete;

    [[nodiscard]]
    WifiState state() const noexcept
    {
        return state_.load(std::memory_order_relaxed);
    }

    [[nodiscard]]
    core::Status initialize() noexcept;

    [[nodiscard]]
    core::Status connect(const WifiConfig& config) noexcept;

private:
    static void event_handler(
        void* arg,
        esp_event_base_t event_base,
        int32_t event_id,
        void* event_data
    ) noexcept;

    void handle_event(
        esp_event_base_t event_base,
        int32_t event_id,
        void* event_data
    ) noexcept;

    
    std::atomic<WifiState> state_{
        WifiState::Uninitialized
    };

    esp_netif_t* netif_{nullptr};

    esp_event_handler_instance_t wifi_handler_{nullptr};
    esp_event_handler_instance_t ip_handler_{nullptr};

};

} // namespace terracore::hal

#endif
