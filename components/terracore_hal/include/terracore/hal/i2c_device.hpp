#ifndef TERRACORE_HAL_I2C_DEVICE_HPP
#define TERRACORE_HAL_I2C_DEVICE_HPP

#include <span>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"
#include "terracore/hal/i2c_bus.hpp"

namespace terracore::hal {

class I2cDevice final {
public:
    [[nodiscard]]
    static core::Result<I2cDevice> create(
        const I2cBus& bus,
        core::u16 address,
        core::u32 frequency_hz = 100'000
    ) noexcept;

    ~I2cDevice() noexcept;

    // Copy semantics
    I2cDevice(const I2cDevice&) = delete;
    I2cDevice& operator=(const I2cDevice&) = delete;

    // Move semantics
    I2cDevice(I2cDevice&& other) noexcept;
    I2cDevice& operator=(I2cDevice&& other) noexcept;

    // State
    [[nodiscard]]
    bool valid() const noexcept;

    // Communication
    [[nodiscard]]
    core::Status write(
        std::span<const core::u8> data,
        int timeout_ms = 100
    ) noexcept;

    [[nodiscard]]
    core::Status read(
        std::span<core::u8> data,
        int timeout_ms = 100
    ) noexcept;

    [[nodiscard]]
    core::Status write_read(
        std::span<const core::u8> tx,
        std::span<core::u8> rx,
        int timeout_ms = 100
    ) noexcept;

private:
    explicit I2cDevice(
        i2c_master_dev_handle_t handle
    ) noexcept;

    void destroy() noexcept;

    i2c_master_dev_handle_t handle_{nullptr};
};

} // namespace terracore::hal

#endif // TERRACORE_HAL_I2C_DEVICE_HPP
