# ups18650-monitor

Version 0.1.0

A lightweight, native C battery monitoring utility
for the UPS-18650 Lite Raspberry Pi UPS.

## Features

- Battery voltage measurement
- Battery state-of-charge measurement
- UTC timestamps
- Human-readable output
- JSON output
- Unprivileged execution with I2C group membership
- No external library dependencies beyond libc

## Hardware

- UPS-18650 Lite
- MAX17040 battery fuel gauge
- I2C bus 1
- I2C address 0x36

## Verified Environment

- Raspberry Pi 4, 8 GB RAM
- Debian 12 Bookworm
- AArch64
- Linux 6.12.115+rpt-rpi-v8

## Build

    make

## Test

    make test

The test suite includes 15 hardware-independent numerical
regression tests and command-line argument tests.

## Installation

    sudo make install

The executable and manual page are installed together.

    man ups18650-monitor

## Usage

    ups18650-monitor
    ups18650-monitor --json
    ups18650-monitor --version
    ups18650-monitor --help

## JSON Output

    {"timestamp":"2026-12-01T05:43:48Z","voltage":4.0000,"soc":76.51}

## Permissions

The user must have read/write access to /dev/i2c-1,
normally through membership in the i2c group.

## Register Conversion

Battery voltage:

    voltage = (raw_voltage >> 4) * 0.00125

State of charge:

    soc = raw_soc / 256.0

Both registers are decoded in big-endian byte order.

## Safety

The utility reads battery telemetry without modifying
fuel gauge configuration registers.

Version 0.1.0 does not implement external power
detection, battery charging control, or automatic
system shutdown.

## Development Roadmap

- External power detection
- Continuous monitoring
- Configurable battery warnings
- Graceful automatic shutdown
- Systemd integration

## Author

K0NEO

## License

BSD 2-Clause License. See LICENSE for details.
