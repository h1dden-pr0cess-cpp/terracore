idf_component_register(
    SRCS
        "main.cpp"

        "../tests/compile_time/firmware_checks.cpp"

        "../tests/hardware/hardware_tests.cpp"
        "../tests/hardware/i2c_test.cpp"
        "../tests/hardware/sht41_test.cpp"
        "../tests/hardware/scd41_test.cpp"
        "../tests/hardware/ds3231_test.cpp"
        "../tests/hardware/delay_test.cpp"
        "../tests/hardware/wifi_test.cpp"
        "../tests/hardware/sntp_test.cpp"
        "../tests/hardware/system_clock_test.cpp"
        "../tests/hardware/rtc_sync_test.cpp"

    INCLUDE_DIRS
        "."
        "../tests"

    REQUIRES
        terracore_core
        terracore_hal
        terracore_drivers

    PRIV_REQUIRES
        esp_timer
        esp_event
        esp_netif
        nvs_flash
)

target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_23)
