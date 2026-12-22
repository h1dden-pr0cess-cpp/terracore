#ifndef TERRACORE_DRIVERS_DELAY_HPP
#define TERRACORE_DRIVERS_DELAY_HPP

#include <concepts>

#include "terracore/core/types.hpp"

namespace terracore::drivers {

template<typename T>
concept Delay = requires(
    T& delay,
    core::u32 milliseconds
) {
    { delay.sleep_ms(milliseconds) }
        -> std::same_as<void>;
};

} // namespace terracore::drivers

#endif
