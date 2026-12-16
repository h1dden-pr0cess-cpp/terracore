
#ifndef TERRACORE_CORE_RESULT_HPP
#define TERRACORE_CORE_RESULT_HPP

#include <expected>

#include "terracore/core/error.hpp"

namespace terracore::core {

template<typename T>
using Result = std::expected<T, Error>;

using Status = Result<void>;

[[nodiscard]]
constexpr std::unexpected<Error> fail(
    ErrorCode code,
    i32 native_code = 0
) noexcept
{
    return std::unexpected{
        Error{code, native_code}
    };
}

} // namespace terracore::core

#endif // TERRACORE_CORE_RESULT_HPP

