#ifndef TERRACORE_HAL_WIFI_HPP
#define TERRACORE_HAL_WIFI_HPP

#include <atomic>
#include <string_view>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"

#include "esp_event.h"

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

private:
    std::atomic<WifiState> state_{
        WifiState::Uninitialized
    };
};

} // namespace terracore::hal

#endif
