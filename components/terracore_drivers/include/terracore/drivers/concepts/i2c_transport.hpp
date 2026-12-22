#ifndef TERRACORE_DRIVERS_I2C_TRANSPORT_HPP
#define TERRACORE_DRIVERS_I2C_TRANSPORT_HPP

#include <concepts>
#include <span>

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"

namespace terracore::drivers {

template<typename T>
concept I2cTransport = requires(
    T& device,
    std::span<const core::u8> tx,
    std::span<core::u8> rx,
    int timeout_ms) 
{
    { device.write(tx, timeout_ms) }
        -> std::same_as<core::Status>;
    { device.read(rx,timeout_ms) }
        -> std::same_as<core::Status>;
    { device.write_read(tx, rx, timeout_ms) }
        -> std::same_as<core::Status>;
};

} // namespace terracore::drivers

#endif
