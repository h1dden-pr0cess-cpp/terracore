#ifndef TERRACORE_HAL_SNTP_HPP
#define TERRACORE_HAL_SNTP_HPP

#include "terracore/core/types.hpp"
#include "terracore/core/result.hpp"

namespace terracore::hal {

class Sntp final
{
public:

    Sntp() noexcept = default;
    ~Sntp() noexcept;

    Sntp(const Sntp&) = delete;
    Sntp& operator=(const Sntp&) = delete;

    Sntp(Sntp&&) = delete;
    Sntp& operator=(Sntp&&) = delete;

    [[nodiscard]]
    core::Status initialize() noexcept;

    [[nodiscard]]
    core::Status wait_for_sync(
        core::u32 timeout_ms
    ) noexcept;

    [[nodiscard]]
    bool initialized() const noexcept
    {
        return initialized_;
    }

    void stop() noexcept;

private:

    bool initialized_{false};
};

} // namespace terracore::hal

#endif // TERRACORE_HAL_SNTP_HPP
