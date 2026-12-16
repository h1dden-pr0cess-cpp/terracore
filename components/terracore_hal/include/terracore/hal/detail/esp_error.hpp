#ifndef TERRACORE_HAL_DETAIL_ESP_ERROR_HPP
#define TERRACORE_HAL_DETAIL_ESP_ERROR_HPP

#include "esp_err.h"
#include "terracore/core/error.hpp"

namespace terracore::hal::detail {

[[nodiscard]]
constexpr core::Error from_esp_error(
    esp_err_t error
) noexcept
{
    using core::ErrorCode;

    ErrorCode code = ErrorCode::Unknown;

    switch (error) {
        case ESP_ERR_INVALID_ARG:
            code = ErrorCode::InvalidArgument;
            break;

        case ESP_ERR_INVALID_STATE:
            code = ErrorCode::InvalidState;
            break;

        case ESP_ERR_NO_MEM:
            code = ErrorCode::OutOfMemory;
            break;

        case ESP_ERR_TIMEOUT:
            code = ErrorCode::Timeout;
            break;

        case ESP_ERR_NOT_FOUND:
            code = ErrorCode::DeviceNotFound;
            break;

        case ESP_ERR_NOT_SUPPORTED:
            code = ErrorCode::NotSupported;
            break;

        default:
            break;
    }

    return core::Error{
        code,
        static_cast<core::i32>(error)
    };
}

} // namespace terracore::hal::detail

#endif // TERRACORE_HAL_DETAIL_ESP_ERROR_HPP

