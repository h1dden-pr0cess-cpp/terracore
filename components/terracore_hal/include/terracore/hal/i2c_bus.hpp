
#ifndef TERRACORE_HAL_I2C_BUS_HPP
#define TERRACORE_HAL_I2C_BUS_HPP

#include "driver/i2c_master.h"

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"

namespace terracore::hal {

class I2cBus final {
public:
    [[nodiscard]]
    static core::Result<I2cBus> create(
        const i2c_master_bus_config_t& config
    ) noexcept;

    ~I2cBus() noexcept;

    I2cBus(const I2cBus&) = delete;
    I2cBus& operator=(const I2cBus&) = delete;

    I2cBus(I2cBus&& other) noexcept;
    I2cBus& operator=(I2cBus&& other) noexcept;

    [[nodiscard]]
    bool valid() const noexcept;

    [[nodiscard]]
    i2c_master_bus_handle_t native_handle() const noexcept;

    [[nodiscard]]
    core::Result<bool> probe(
        core::u16 address,
        int timeout_ms = 50
    ) const noexcept;

private:
    explicit I2cBus(
        i2c_master_bus_handle_t handle
    ) noexcept;

    void destroy() noexcept;

    i2c_master_bus_handle_t handle_{nullptr};
};

} // namespace terracore::hal

#endif // TERRACORE_HAL_I2C_BUS_HPP

