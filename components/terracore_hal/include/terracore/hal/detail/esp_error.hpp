#ifndef TERRACORE_HAL_DETAIL_ESP_ERROR_HPP
#define TERRACORE_HAL_DETAIL_ESP_ERROR_HPP

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

#include "esp_err.h"

#include "terracore/core/error.hpp"
#include "terracore/core/result.hpp"

namespace terracore::hal::detail {

[[nodiscard]]
constexpr core::Error from_esp_error(
    esp_err_t error
) noexcept
{
    using core::ErrorCode;

    ErrorCode code = ErrorCode::Unknown;

    switch (error)
    {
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

[[nodiscard]]
constexpr core::Status check_error(
    esp_err_t error
) noexcept
{
    if (error == ESP_OK)
    {
        return {};
    }

    return std::unexpected(from_esp_error(error));
}

template<typename Func, typename... Args>
    requires std::invocable<Func, Args...> &&
             std::same_as<
                 std::invoke_result_t<Func, Args...>,
                 esp_err_t
             >
[[nodiscard]]
constexpr core::Status check_error(
    Func&& func,
    Args&&... args
) noexcept(std::is_nothrow_invocable_v<Func, Args...>)
{
    return check_error(
        std::invoke(
            std::forward<Func>(func),
            std::forward<Args>(args)...
        )
    );
}

} // namespace terracore::hal::detail

#endif // TERRACORE_HAL_DETAIL_ESP_ERROR_HPP
