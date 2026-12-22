#ifndef TERRACORE_HAL_FREERTOS_DELAY_HPP
#define TERRACORE_HAL_FREERTOS_DELAY_HPP

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "terracore/core/types.hpp"

namespace terracore::hal {

class FreeRtosDelay final {
public:
    void sleep_ms(core::u32 milliseconds) noexcept
    {
        if (milliseconds == 0) {
            return;
        }

        const core::u64 scaled =
            static_cast<core::u64>(milliseconds) *
            configTICK_RATE_HZ;

        const core::u64 ticks =
            (scaled + 999) / 1000 + 1;

        vTaskDelay(static_cast<TickType_t>(ticks));
    }    
};

} // namespace terracore::hal

#endif
