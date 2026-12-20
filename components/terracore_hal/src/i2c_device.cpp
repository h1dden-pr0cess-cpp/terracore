#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/detail/esp_error.hpp"

#include <utility>
#include <cstdlib>

#include "esp_log.h"


namespace terracore::hal {

namespace {
constexpr char TAG[] = "I2cDevice";
}

// ============================================
// Construction / Destruction
// ============================================

I2cDevice::I2cDevice(
    i2c_master_dev_handle_t handle
) noexcept
    : handle_{handle}
{
}

I2cDevice::~I2cDevice() noexcept
{
    destroy();
}

// ============================================
// Factory
// ============================================

core::Result<I2cDevice> I2cDevice::create(
    const I2cBus& bus,
    core::u16 address,
    core::u32 frequency_hz
) noexcept
{
    if (!bus.valid()) {
        return core::fail(
            core::ErrorCode::InvalidState
        );
    }

    if (address > 0x7F ||
        frequency_hz == 0 ||
        frequency_hz > 400'000)
    {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    i2c_device_config_t config{};

    config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    config.device_address = address;
    config.scl_speed_hz = frequency_hz;

    i2c_master_dev_handle_t handle = nullptr;

    const auto result = i2c_master_bus_add_device(
        bus.native_handle(),
        &config,
        &handle
    );

    if (result != ESP_OK) {
        return std::unexpected{
            detail::from_esp_error(result)
        };
    }

    return I2cDevice{handle};
}

// ============================================
// Move semantics
// ============================================

I2cDevice::I2cDevice(I2cDevice&& other) noexcept
    : handle_{std::exchange(other.handle_, nullptr)}
{
}

I2cDevice& I2cDevice::operator=(
    I2cDevice&& other
) noexcept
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

// ============================================
// State
// ============================================

bool I2cDevice::valid() const noexcept
{
    return handle_ != nullptr;
}

// ============================================
// Communication
// ============================================

core::Status I2cDevice::write(
    std::span<const core::u8> data,
    int timeout_ms
) noexcept
{

    if (!valid()) {
        return core::fail(
            core::ErrorCode::InvalidState
        );
    }

    if (data.empty() || timeout_ms <= 0) {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const auto result = i2c_master_transmit(
        handle_,
        data.data(),
        data.size_bytes(),
        timeout_ms
    );

    if (result != ESP_OK) {
        return std::unexpected{
            detail::from_esp_error(result)
        };
    }

    return {};
}

core::Status I2cDevice::read(
    std::span<core::u8> data,
    int timeout_ms
) noexcept
{
    if (!valid()) {
        return core::fail(
            core::ErrorCode::InvalidState
        );
    }

    if (data.empty() || timeout_ms <= 0) {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const auto result = i2c_master_receive(
        handle_,
        data.data(),
        data.size_bytes(),
        timeout_ms
    );

    if (result != ESP_OK) {
        return std::unexpected{
            detail::from_esp_error(result)
        };
    }

    return {};
}

core::Status I2cDevice::write_read(
    std::span<const core::u8> tx,
    std::span<core::u8> rx,
    int timeout_ms
) noexcept
{
    if (!valid()) {
        return core::fail(
            core::ErrorCode::InvalidState
        );
    }

    if (tx.empty() || rx.empty() || timeout_ms <= 0 ) {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const auto result = i2c_master_transmit_receive(
            handle_, tx.data(), tx.size_bytes(), rx.data(), rx.size_bytes(),timeout_ms
    );
     
    if (result != ESP_OK) {
        return std::unexpected{
            detail::from_esp_error(result)
        };
    }

    return {};
}

// ============================================
// Resource management
// ============================================

void I2cDevice::destroy() noexcept
{
    if (!valid()) {
        return;
    }

    const auto result =
        i2c_master_bus_rm_device(handle_);

    if (result != ESP_OK) {
        ESP_LOGE(
            TAG,
            "Failed to destroy I2C device: %s",
            esp_err_to_name(result)
        );

        std::abort();
    }

    handle_ = nullptr;
}

} // namespace terracore::hal
