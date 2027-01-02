#ifndef TERRACORE_TESTS_HARDWARE_TESTS_HPP
#define TERRACORE_TESTS_HARDWARE_TESTS_HPP

namespace terracore::hal {
class I2cBus;
}

namespace terracore::tests {

void test_rtc_sync() noexcept;
void test_system_clock() noexcept;
void test_sntp() noexcept;
void test_wifi() noexcept;
void scan_i2c(const hal::I2cBus& bus) noexcept;
void test_sht41(const hal::I2cBus& bus) noexcept;
void test_scd41(const hal::I2cBus& bus) noexcept;
void test_ds3231(const hal::I2cBus& bus) noexcept;
void test_delay() noexcept;
void run_hardware_tests() noexcept;

} // namespace terracore::tests

#endif
