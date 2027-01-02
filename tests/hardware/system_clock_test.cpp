#include "hardware/hardware_tests.hpp"

#include <sys/time.h>

#include "esp_log.h"
#include "esp_timer.h"

#include "terracore/hal/system_clock.hpp"
#include "terracore/core/scope_exit.hpp"

namespace terracore::tests {

namespace {

constexpr char TAG[] = "SystemClockTest";

[[nodiscard]]
bool test_round_trip(hal::SystemClock& clock) noexcept
{
    constexpr core::DateTime expected{
        .year    = 2028,
        .month   = 2,
        .day     = 29,
        .weekday = 2,
        .hour    = 12,
        .minute  = 34,
        .second  = 0
    };

    if (auto result = clock.set_datetime(expected); !result)
    {
        ESP_LOGE(
            TAG,
            "set_datetime failed: code=%d, native=%d",
            static_cast<int>(result.error().code),
            static_cast<int>(result.error().native_code)
        );

        return false;
    }

    auto actual = clock.get_datetime();

    if (!actual)
    {
        ESP_LOGE(
            TAG,
            "get_datetime failed: code=%d, native=%d",
            static_cast<int>(actual.error().code),
            static_cast<int>(actual.error().native_code)
        );

        return false;
    }

    ESP_LOGI(
        TAG,
        "UTC: %04u-%02u-%02u %02u:%02u:%02u",
        static_cast<unsigned>(actual->year),
        static_cast<unsigned>(actual->month),
        static_cast<unsigned>(actual->day),
        static_cast<unsigned>(actual->hour),
        static_cast<unsigned>(actual->minute),
        static_cast<unsigned>(actual->second)
    );

    return actual->year == expected.year &&
           actual->month == expected.month &&
           actual->day == expected.day &&
           actual->weekday == expected.weekday &&
           actual->hour == expected.hour &&
           actual->minute == expected.minute &&
           actual->second <= 2;
}

} // namespace

void test_system_clock() noexcept
{
    hal::SystemClock clock;

    ESP_LOGI(TAG, "Starting system clock test...");

    // Verify that synchronized time is available.
    if (auto result = clock.get_datetime(); !result)
    {
        ESP_LOGE(TAG, "System clock is not ready");
        return;
    }

    // Preserve the original system time.
    timeval original{};

    if (::gettimeofday(&original, nullptr) != 0)
    {
        ESP_LOGE(TAG, "Failed to save original time");
        return;
    }

    const auto start = esp_timer_get_time();

    bool passed = false;
    bool restored = false;

    {
        auto restore_guard = core::scope_exit([&]() noexcept
        {
            const auto elapsed = esp_timer_get_time() - start;

            const core::i64 total_us =
                static_cast<core::i64>(original.tv_sec)
                    * 1'000'000
                + original.tv_usec
                + elapsed;

            timeval restore_time{};

            restore_time.tv_sec =
                total_us / 1'000'000;

            restore_time.tv_usec =
                total_us % 1'000'000;

            restored =
                ::settimeofday(&restore_time, nullptr) == 0;
        });

        passed = test_round_trip(clock);
    }

    if (!restored)
    {
        ESP_LOGE(TAG, "Failed to restore original time");
        return;
    }

    ESP_LOGI(TAG, "Original system time restored");

    if (passed)
    {
        ESP_LOGI(TAG, "System clock hardware test PASSED");
    }
    else
    {
        ESP_LOGE(TAG, "System clock hardware test FAILED");
    }
}

} // namespace terracore::tests
