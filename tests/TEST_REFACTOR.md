# TerraCore firmware test refactor

Copy the `main/` and `tests/` files into your existing TerraCore repository, preserving other files. `main/CMakeLists.txt` is based on the last shared configuration; merge any later local dependencies if necessary.

- `main.cpp` initializes the network platform once and optionally calls `terracore::tests::run_hardware_tests()`.
- Hardware smoke tests run once, using a shared RAII I2C bus created in the test runner.
- The compile-time checks are compiled on every build; no runtime call is required.
- Set `run_sensor_tests = true` in `main/main.cpp` to run all hardware tests; it is false by default to preserve network diagnostic mode.
- Manual RTC initialization is disabled. Only enable it in `tests/hardware/ds3231_test.cpp` with a correct trusted UTC value, then disable it again.
- If SCD41 start fails after an MCU-only reset, try a full sensor power cycle. The NACK cause has not been confirmed. A bounded readiness timeout is now logged separately.
- These are serial-log smoke tests, not a Unity or host-based automated test suite. They do not test Wi-Fi connectivity yet.

Build from the repository root:

```sh
source ~/esp/esp-idf/export.sh
idf.py reconfigure
idf.py build && idf.py -p /dev/ttyACM0 flash monitor
```

The code was refactored from the provided firmware file but has not been built with the actual ESP-IDF project or hardware-tested here.
