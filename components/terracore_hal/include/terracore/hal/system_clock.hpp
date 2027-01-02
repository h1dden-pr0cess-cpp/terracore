#ifndef TERRACORE_HAL_SYSTEM_CLOCK_HPP

#define TERRACORE_HAL_SYSTEM_CLOCK_HPP

#include "terracore/core/datetime.hpp"
#include "terracore/core/result.hpp"

namespace terracore::hal {

class SystemClock final
{
public:

    [[nodiscard]]
    core::Result<core::DateTime> get_datetime() const noexcept;

    [[nodiscard]]
    core::Status set_datetime(
        const core::DateTime& datetime
    ) noexcept;
};

} // namespace terracore::hal

#endif
