#include <array>
#include <span>

#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "terracore/core/crc8.hpp"
#include "terracore/core/endian.hpp"
#include "terracore/core/datetime.hpp"

#include "terracore/hal/i2c_bus.hpp"
#include "terracore/hal/i2c_device.hpp"
#include "terracore/hal/freertos_delay.hpp"

#include "terracore/drivers/concepts/i2c_transport.hpp"
#include "terracore/drivers/concepts/delay.hpp"
#include "terracore/drivers/sht41/sht41.hpp"
#include "terracore/drivers/scd41/scd41.hpp"
#include "terracore/drivers/ds3231/ds3231.hpp"

namespace {


constexpr char TAG[] = "TerraCore";

using namespace terracore;

constexpr std::array<core::u8, 2> temperature{
    0x69, 0x27
};

constexpr std::array<core::u8, 2> humidity{
    0x38, 0x65
};

constexpr std::array<core::u8, 2> reference{
    0xBE, 0xEF
};

static_assert(core::crc8(temperature) == 0x06);
static_assert(core::crc8(humidity) == 0x4A);
static_assert(core::crc8(reference) == 0x92);
static_assert(core::crc8({}) == 0xFF);

constexpr bool test_endian16() noexcept
{
    using namespace terracore::core;

    std::array<u8, 2> buffer{};

    write_be16(buffer, 0x1234);

    if (buffer[0] != 0x12 || buffer[1] != 0x34)
        return false;

    if (read_be16(buffer) != 0x1234)
        return false;

    write_le16(buffer, 0x1234);

    if (buffer[0] != 0x34 || buffer[1] != 0x12)
        return false;

    return read_le16(buffer) == 0x1234;
}

constexpr bool test_endian32() noexcept
{
    using namespace terracore::core;

    std::array<u8, 4> buffer{};

    write_be32(buffer, 0x12345678);

    if (buffer != std::array<u8, 4>{
        0x12, 0x34, 0x56, 0x78
    })
        return false;

    if (read_be32(buffer) != 0x12345678)
        return false;

    write_le32(buffer, 0x12345678);

    if (buffer != std::array<u8, 4>{
        0x78, 0x56, 0x34, 0x12
    })
        return false;

    return read_le32(buffer) == 0x12345678;
}

static_assert(test_endian16());
static_assert(test_endian32());


static_assert(
    terracore::drivers::I2cTransport<
        terracore::hal::I2cDevice
    >
);

static_assert(
    !terracore::drivers::I2cTransport<int>
);

struct InvalidTransport {
    terracore::core::Status write(
        std::span<const terracore::core::u8> tx,
        int timeout_ms
    ) noexcept;
};

static_assert(
    !terracore::drivers::I2cTransport<InvalidTransport>
);

struct MockDelay {
    void sleep_ms(terracore::core::u32 milliseconds) noexcept;
};

static_assert(terracore::drivers::Delay<MockDelay>);
static_assert(!terracore::drivers::Delay<int>);

static_assert(
    terracore::drivers::Delay<
        terracore::hal::FreeRtosDelay
    >
);



void test_ds3231(const terracore::hal::I2cBus& bus) noexcept
{
    using namespace terracore;

    auto device = hal::I2cDevice::create(bus, 0x68);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create DS3231 device");
        return;
    }

    drivers::Ds3231 rtc{*device};
    hal::FreeRtosDelay delay;

    // FIRST TEST ONLY: update the example UTC time below.
    // Set this to false and reflash after successful initialization.
    constexpr bool initialize_rtc = true;

    if constexpr (initialize_rtc)
    {
        constexpr core::DateTime initial_time{
            .year    = 2026,
            .month   = 12,
            .day     = 26,
            .weekday = 6,  // Monday = 1, Saturday = 6.
            .hour    = 6,
            .minute  = 45,
            .second  = 0
        };

        if (auto result = rtc.set_datetime(initial_time); !result)
        {
            ESP_LOGE(
                TAG,
                "RTC initialization failed: code=%d, native=%d",
                static_cast<int>(result.error().code),
                static_cast<int>(result.error().native_code)
            );
            return;
        }

        ESP_LOGI(TAG, "DS3231 initialized with manual UTC time");
    }

    auto valid = rtc.is_time_valid();

    if (!valid)
    {
        ESP_LOGE(TAG, "Failed to read RTC status");
        return;
    }

    if (!*valid)
    {
        ESP_LOGW(TAG, "RTC time is not reliable. Synchronization required.");
        return;
    }

    for (int i = 0; i < 10; ++i)
    {
        auto datetime = rtc.get_datetime();

        if (!datetime)
        {
            ESP_LOGE(
                TAG,
                "DS3231 error: code=%d, native=%d",
                static_cast<int>(datetime.error().code),
                static_cast<int>(datetime.error().native_code)
            );

            return;
        }

        ESP_LOGI(
            TAG,
            "DS3231: %02u.%02u.%04u | Time: %02u:%02u:%02u UTC",
            static_cast<unsigned>(datetime->day),
            static_cast<unsigned>(datetime->month),
            static_cast<unsigned>(datetime->year),
            static_cast<unsigned>(datetime->hour),
            static_cast<unsigned>(datetime->minute),
            static_cast<unsigned>(datetime->second)
        );

        delay.sleep_ms(1000);
    }
}

void test_delay() noexcept
{
    terracore::hal::FreeRtosDelay delay;

    const auto start = esp_timer_get_time();

    delay.sleep_ms(10);

    const auto end = esp_timer_get_time();
    const auto elapsed = end - start;

    ESP_LOGI(
        TAG,
        "Requested: 10000 us, elapsed: %lld us",
        static_cast<long long>(elapsed)
    );
}


void test_sht41(const terracore::hal::I2cBus& bus) noexcept
{
    auto device = terracore::hal::I2cDevice::create(bus, 0x44);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create SHT41 device");
        return;
    }

    terracore::hal::FreeRtosDelay delay;

    terracore::drivers::Sht41 sensor{*device, delay};

    auto measurement = sensor.measure();

    if (!measurement)
    {
        ESP_LOGE(
            TAG,
            "SHT41 measurement failed: code=%d, native=%d",
            static_cast<int>(measurement.error().code),
            static_cast<int>(measurement.error().native_code)
        );

        return;
    }

    ESP_LOGI(
        TAG,
        "Temperature: %.2f C",
        static_cast<double>(measurement->temperature.value)
    );

    ESP_LOGI(
        TAG,
        "Humidity: %.2f %%",
        static_cast<double>(measurement->humidity.percent)
    );
}

void test_scd41(const terracore::hal::I2cBus& bus) noexcept
{
    using namespace terracore;

    auto device = hal::I2cDevice::create(bus, 0x62);

    if (!device)
    {
        ESP_LOGE(TAG, "Failed to create SCD41 device");
        return;
    }

    hal::FreeRtosDelay delay;
    drivers::Scd41 sensor{*device, delay};

    if (auto result = sensor.start_periodic_measurement(); !result)
    {
        ESP_LOGE(TAG, "Failed to start SCD41");
        return;
    }

    ESP_LOGI(TAG, "SCD41 periodic measurement started");

    for (int i = 0; i < 20; ++i)
    {
        delay.sleep_ms(500);

        auto measurement = sensor.measure();

        if (!measurement)
        {
            if (measurement.error().code == core::ErrorCode::NotReady)
            {
                ESP_LOGI(TAG, "SCD41: waiting for data...");
                continue;
            }

            ESP_LOGE(
                TAG,
                "SCD41 error: code=%d, native=%d",
                static_cast<int>(measurement.error().code),
                static_cast<int>(measurement.error().native_code)
            );

            break;
        }

        ESP_LOGI(
            TAG,
            "CO2: %u ppm",
            static_cast<unsigned>(measurement->co2.ppm)
        );

        ESP_LOGI(
            TAG,
            "Temperature: %.2f C",
            static_cast<double>(measurement->temperature.value)
        );

        ESP_LOGI(
            TAG,
            "Humidity: %.2f %%",
            static_cast<double>(measurement->humidity.percent)
        );

        break;
    }

    if (auto result = sensor.stop_periodic_measurement(); !result)
    {
        ESP_LOGE(TAG, "Failed to stop SCD41");
        return;
    }

    ESP_LOGI(TAG, "SCD41 measurement stopped");
}

void scan_i2c(
    const terracore::hal::I2cBus& bus
) noexcept
{
    unsigned int found = 0;

    ESP_LOGI(TAG, "Scanning I2C bus...");

    for (terracore::core::u16 address = 0x08;
         address <= 0x77;
         ++address)
    {
        const auto result = bus.probe(address);

        if (!result) {
            ESP_LOGE(
                TAG,
                "Probe failed at 0x%02X: code=%u, native=%ld",
                static_cast<unsigned int>(address),
                static_cast<unsigned int>(
                    result.error().code
                ),
                static_cast<long>(
                    result.error().native_code
                )
            );

            return;
        }

        if (*result) {
            ESP_LOGI(
                TAG,
                "Device found at 0x%02X",
                static_cast<unsigned int>(address)
            );

            ++found;
        }
    }

    ESP_LOGI(
        TAG,
        "Scan complete. Devices: %u",
        found
    );
}

} // namespace

extern "C" void app_main()
{
    ESP_LOGI(TAG, "TerraCore started");

    i2c_master_bus_config_t config{};

    config.i2c_port = I2C_NUM_0;
    config.sda_io_num = GPIO_NUM_8;
    config.scl_io_num = GPIO_NUM_9;
    config.clk_source = I2C_CLK_SRC_DEFAULT;
    config.glitch_ignore_cnt = 7;
    config.flags.enable_internal_pullup = true;

    auto bus =
        terracore::hal::I2cBus::create(config);

    if (!bus) {
        ESP_LOGE(
            TAG,
            "I2C initialization failed: code=%u, native=%ld",
            static_cast<unsigned int>(bus.error().code),
            static_cast<long>(bus.error().native_code)
        );

        return;
    }

    ESP_LOGI(TAG, "I2C bus initialized successfully");


    scan_i2c(*bus);

    // Test the RTC immediately, before the longer sensor tests.
    test_ds3231(*bus);

    terracore::hal::FreeRtosDelay delay;

    for (int i = 1; i < 10; ++i)
    {
        test_scd41(*bus);
        ESP_LOGI(TAG, "----------------------------------------");
        test_sht41(*bus);
        delay.sleep_ms(10000);
    }

    test_delay();

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(100000));
    }
}
