# TerraCore

TerraCore is a modular embedded platform designed
for smart terrariums, environmental monitoring,
and real-time automation.

## Technology Stack

- C++23
- C
- ESP32-S3
- ESP-IDF v5.5
- FreeRTOS
- CMake

## Hardware

- ESP32-S3 N16R8
- SHT41
- SCD41
- DS3231
- TTP223
- SPI TFT display

## Architecture

- Core
- Hardware Abstraction Layer
- Device Drivers
- Services
- Application

## Design Principles

- RAII and deterministic resource management
- Strong type safety
- Minimal dynamic memory allocation
- Explicit error handling
- Modular and reusable components
- Real-time concurrency

## Known Issues

Experimental ESP-IDF bootloader patch for
XMC Flash JEDEC ID 0x207018 is available in patches/.

Flash stability and cold boot validation are pending.

## Project Status

Active development.
