#ifndef TERRACORE_CORE_DATETIME_HPP
#define TERRACORE_CORE_DATETIME_HPP

#include <array>

#include "terracore/core/types.hpp"

namespace terracore::core {

struct DateTime {
    u16 year{};
    u8 month{};
    u8 day{};
    u8 weekday{};

    u8 hour{};
    u8 minute{};
    u8 second{};
};

[[nodiscard]]
constexpr bool is_leap_year(u16 year) noexcept
{
    return (year % 4 == 0) &&
           (year % 100 != 0 || year % 400 == 0);
}

[[nodiscard]]
constexpr u8 days_in_month(u16 year, u8 month) noexcept
{
    constexpr std::array<u8, 12> days{
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month < 1 || month > 12)
    {
        return 0;
    }

    if (month == 2 && is_leap_year(year))
    {
        return 29;
    }

    return days[month - 1];
}

[[nodiscard]]
constexpr bool is_valid_datetime(
    const DateTime& datetime
) noexcept
{
    return datetime.year >= 2000 &&
           datetime.year <= 2099 &&
           datetime.month >= 1 &&
           datetime.month <= 12 &&
           datetime.day >= 1 &&
           datetime.day <= days_in_month(
               datetime.year, datetime.month
           ) &&
           datetime.weekday >= 1 &&
           datetime.weekday <= 7 &&
           datetime.hour <= 23 &&
           datetime.minute <= 59 &&
           datetime.second <= 59;
}

} // namespace terracore::core

#endif
