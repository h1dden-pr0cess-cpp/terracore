idf_component_register(
    SRCS
        "main.cpp"

    INCLUDE_DIRS
        "."

    REQUIRES
        terracore_core
        terracore_hal
        terracore_drivers
    PRIV_REQUIRES
        esp_timer
)

target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_23)
