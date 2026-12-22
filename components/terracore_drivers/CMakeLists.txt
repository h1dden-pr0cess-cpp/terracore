idf_component_register(
    INCLUDE_DIRS "include"
    REQUIRES terracore_core
)

target_compile_features(
    ${COMPONENT_LIB}
    INTERFACE cxx_std_23
)
