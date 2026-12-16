
#include "terracore/hal/i2c_bus.hpp"

#include <utility>

#include "esp_log.h"

namespace terracore::hal {

namespace {

constexpr char TAG[] = "I2cBus";

} // namespace

I2cBus::I2cBus(i2c_master_bus_handle_t handle) noexcept
    : handle_{handle}
{
}

I2cBus::~I2cBus() noexcept
{
    destroy();
}

std::expected<I2cBus, esp_err_t> I2cBus::create(
    const i2c_master_bus_config_t& config
) noexcept
{
    i2c_master_bus_handle_t handle = nullptr;

    const esp_err_t result =
        i2c_new_master_bus(&config, &handle);

    if (result != ESP_OK) {
        return std::unexpected(result);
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

        handle_ = std::exchange(other.handle_, nullptr);
    }

    return *this;
}

bool I2cBus::valid() const noexcept
{
    return handle_ != nullptr;
}

i2c_master_bus_handle_t I2cBus::native_handle() const noexcept
{
    return handle_;
}

void I2cBus::destroy() noexcept
{
    if (handle_ == nullptr) {
        return;
    }

    const esp_err_t result = i2c_del_master_bus(handle_);

    if (result != ESP_OK) {
        ESP_LOGE(
            TAG,
            "Failed to destroy I2C bus: %s",
            esp_err_to_name(result)
        );

        // Resource lifetime contract violation.
        ESP_ERROR_CHECK(result);
    }

    handle_ = nullptr;
}

} // namespace terracore::hal

