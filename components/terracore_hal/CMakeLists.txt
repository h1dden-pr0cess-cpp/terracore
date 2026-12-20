idf_component_register(
    SRCS
        "src/i2c_bus.cpp"
        "src/i2c_device.cpp"

    INCLUDE_DIRS
        "include"

    REQUIRES
        esp_driver_i2c
        terracore_core

    PRIV_REQUIRES
        log
)

target_compile_features(
    ${COMPONENT_LIB}
    PUBLIC cxx_std_23
)
