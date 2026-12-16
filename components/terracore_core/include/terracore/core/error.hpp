
#ifndef TERRACORE_CORE_ERROR_HPP
#define TERRACORE_CORE_ERROR_HPP

#include "terracore/core/types.hpp"

namespace terracore::core {

enum class ErrorCode : u16 {
    Unknown = 0,
    InvalidArgument,
    InvalidState,
    NotInitialized,
    AlreadyInitialized,
    Timeout,
    Busy,
    OutOfMemory,
    NotSupported,
    DeviceNotFound,
    CommunicationFailure,
    ChecksumMismatch,
    InvalidResponse,
    OutOfRange,
    NotReady,
    HardwareFailure
};

struct Error {
    ErrorCode code{ErrorCode::Unknown};
    i32 native_code{0};
};

} // namespace terracore::core

#endif // TERRACORE_CORE_ERROR_HPP

