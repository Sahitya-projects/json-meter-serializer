# Embedded JSON Meter Serializer

## Project Overview
This project implements an embedded-friendly C library that serializes
structured smart-meter data into a predefined JSON format.

The implementation represents a realistic firmware task in a future
w-M-Bus / smart-meter data pipeline:

Measurement data → internal data structures → JSON serialization →
gateway / backend interface

The focus of the project is on clean software architecture, clear API
design, embedded suitability, and strict adherence to a required JSON
format.

## Platform and Programming Language

- Platform: **STM32CubeIDE (STM32 microcontrollers)**
- Programming Language: **C (C99)**

The library is implemented in portable, standard C without any
platform-specific dependencies. It is fully compatible with
STM32CubeIDE, which uses a GCC-based toolchain, and is suitable for
integration into STM32 embedded firmware projects.

The core serialization logic is transport-agnostic and independent of
hardware peripherals (UART, radio, MQTT, etc.), enabling reuse across
different embedded targets.

## Features
- Manual JSON serialization without external JSON libraries
- Caller-provided output buffer for deterministic memory usage
- Strict adherence to the required JSON structure and field names
- Safe buffer handling using `snprintf`
- Clear and minimal public API
- Embedded-oriented design (no dynamic memory allocation)

## Public API

```c
serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output_buffer,
    size_t buffer_size,
    size_t *bytes_written
);
