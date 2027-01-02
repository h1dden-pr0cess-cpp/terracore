#include "terracore/hal/system_clock.hpp"

#include <cerrno>
#include <chrono>
#include <ctime>

#include <sys/time.h>

namespace terracore::hal {

core::Result<core::DateTime>
SystemClock::get_datetime() const noexcept
{
    const std::time_t timestamp = std::time(nullptr);

    if (timestamp == static_cast<std::time_t>(-1))
    {
        return core::fail(
            core::ErrorCode::HardwareFailure
        );
    }

    std::tm utc{};

    if (::gmtime_r(&timestamp, &utc) == nullptr)
    {
        return core::fail(
            core::ErrorCode::InvalidResponse,
            errno
        );
    }

    const auto year = utc.tm_year + 1900;

    if (year < 2000 || year > 2099)
    {
        return core::fail(
            core::ErrorCode::OutOfRange
        );
    }

    const core::DateTime datetime{
        .year = static_cast<core::u16>(year),

        .month = static_cast<core::u8>(
            utc.tm_mon + 1
        ),

        .day = static_cast<core::u8>(
            utc.tm_mday
        ),

        .weekday = static_cast<core::u8>(
            utc.tm_wday == 0 ? 7 : utc.tm_wday
        ),

        .hour = static_cast<core::u8>(utc.tm_hour),
        .minute = static_cast<core::u8>(utc.tm_min),
        .second = static_cast<core::u8>(utc.tm_sec)
    };

    if (!core::is_valid_datetime(datetime))
    {
        return core::fail(
            core::ErrorCode::InvalidResponse
        );
    }

    return datetime;
}

core::Status SystemClock::set_datetime(
    const core::DateTime& datetime
) noexcept
{
    if (!core::is_valid_datetime(datetime))
    {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    using namespace std::chrono;

    const year_month_day date{
        year{datetime.year},
        month{datetime.month},
        day{datetime.day}
    };

    const sys_days midnight{date};

    // Verify weekday consistency.
    if (weekday{midnight}.iso_encoding() !=
        datetime.weekday)
    {
        return core::fail(
            core::ErrorCode::InvalidArgument
        );
    }

    const auto timestamp =
        duration_cast<seconds>(
            midnight.time_since_epoch()
        )
        + hours{datetime.hour}
        + minutes{datetime.minute}
        + seconds{datetime.second};

    timeval tv{};

    tv.tv_sec = static_cast<decltype(tv.tv_sec)>(
        timestamp.count()
    );

    tv.tv_usec = 0;

    if (::settimeofday(&tv, nullptr) != 0)
    {
        return core::fail(
            core::ErrorCode::HardwareFailure,
            errno
        );
    }

    return {};
}

} // namespace terracore::hal
