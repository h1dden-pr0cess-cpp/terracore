idf_component_register(
    SRCS
        "src/i2c_bus.cpp"
        "src/i2c_device.cpp"
        "src/wifi.cpp"
        "src/sntp.cpp"
        "src/system_clock.cpp"

    INCLUDE_DIRS
        "include"

    REQUIRES
        terracore_core
        esp_driver_i2c
        esp_event
        esp_netif

    PRIV_REQUIRES
        esp_wifi
        nvs_flash
        log
        freertos
)

target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_23)
