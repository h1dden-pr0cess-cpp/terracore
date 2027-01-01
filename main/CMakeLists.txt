# The firmware smoke tests are compiled as part of the main component.
set(TERRACORE_TESTS_DIR "${CMAKE_CURRENT_LIST_DIR}/../tests")

idf_component_register(
    SRCS
        "main.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/hardware_tests.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/wifi_test.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/i2c_test.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/sht41_test.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/scd41_test.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/ds3231_test.cpp"
        "${TERRACORE_TESTS_DIR}/hardware/delay_test.cpp"
        "${TERRACORE_TESTS_DIR}/compile_time/firmware_checks.cpp"
    INCLUDE_DIRS
        "."
    PRIV_INCLUDE_DIRS
        "${TERRACORE_TESTS_DIR}"
    REQUIRES
        terracore_core
        terracore_hal
        terracore_drivers
    PRIV_REQUIRES
        esp_timer
        nvs_flash
        esp_netif
        esp_event
)

target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_23)
