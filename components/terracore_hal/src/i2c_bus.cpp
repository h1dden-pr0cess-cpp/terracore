
#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/detail/esp_error.hpp"

#include <utility>

#include "esp_log.h"

namespace terracore::hal {

namespace {
constexpr char TAG[] = "I2cBus";
}

I2cBus::I2cBus(
    i2c_master_bus_handle_t handle
) noexcept
    : handle_{handle}
{
}

I2cBus::~I2cBus() noexcept
{
    destroy();
}

core::Result<I2cBus> I2cBus::create(
    const i2c_master_bus_config_t& config
) noexcept
{
    i2c_master_bus_handle_t handle = nullptr;

    const auto result =
        i2c_new_master_bus(&config, &handle);

    if (result != ESP_OK) {
        return std::unexpected{
            detail::from_esp_error(result)
        };
    }

    return I2cBus{handle};
}

I2cBus::I2cBus(I2cBus&& other) noexcept
    : handle_{std::exchange(other.handle_, nullptr)}
{
}

I2cBus& I2cBus::operator=(I2cBus&& other) noexcept
{
    if (this != &other) {
        destroy();

        handle_ = std::exchange(
            other.handle_,
            nullptr
        );
    }

    return *this;
}

bool I2cBus::valid() const noexcept
{
    return handle_ != nullptr;
}

i2c_master_bus_handle_t
I2cBus::native_handle() const noexcept
{
    return handle_;
}

core::Result<bool> I2cBus::probe(
    core::u16 address,
    int timeout_ms
) const noexcept
{
    if (!valid()) {
        return core::fail(
            core::ErrorCode::InvalidState
        );
    }

    if (address > 0x7F || timeout_ms <= 0) {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const auto result = i2c_master_probe(
        handle_,
        address,
        timeout_ms
    );

    switch (result) {
        case ESP_OK:
            return true;

        case ESP_ERR_NOT_FOUND:
            return false;

        default:
            return std::unexpected{
                detail::from_esp_error(result)
            };
    }
}

void I2cBus::destroy() noexcept
{
    if (!valid()) {
        return;
    }

    const auto result =
        i2c_del_master_bus(handle_);

    if (result != ESP_OK) {
        ESP_LOGE(
            TAG,
            "Failed to destroy I2C bus: %s",
            esp_err_to_name(result)
        );

        ESP_ERROR_CHECK(result);
    }

    handle_ = nullptr;
}

} // namespace terracore::hal

