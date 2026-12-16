#ifndef TERRACORE_HAL_I2C_BUS_HPP
#define TERRACORE_HAL_I2C_BUS_HPP

#include <expected>

#include "esp_err.h"
#include "driver/i2c_master.h"

namespace terracore::hal {

class I2cBus final {
public:
    [[nodiscard]]
    static std::expected<I2cBus, esp_err_t> create(
        const i2c_master_bus_config_t& config
    ) noexcept;

    ~I2cBus() noexcept;

    // Disable copy semantics
    I2cBus(const I2cBus&) = delete;
    I2cBus& operator=(const I2cBus&) = delete;

    // Move semantics
    I2cBus(I2cBus&& other) noexcept;
    I2cBus& operator=(I2cBus&& other) noexcept;

    [[nodiscard]]
    bool valid() const noexcept;

    [[nodiscard]]
    i2c_master_bus_handle_t native_handle() const noexcept;

private:
    explicit I2cBus(i2c_master_bus_handle_t handle) noexcept;

    void destroy() noexcept;

    i2c_master_bus_handle_t handle_{nullptr};
};

} // namespace terracore::hal

#endif // TERRACORE_HAL_I2C_BUS_HPP

