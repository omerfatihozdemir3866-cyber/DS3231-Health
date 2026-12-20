# DS3231Health

[![Checks](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/actions) · [Türkçe](README.tr.md) · [DS3231 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS3231.pdf) · [MIT](LICENSE)

Read DS3231 temperature, alarm flags, oscillator status and aging offset without changing the clock. Inspect a read-only status snapshot and track temperature extrema on ESP32.

**Experimental 0.1.0.** Register simulation only. Physical verification on DS3231 hardware is pending.

## Quick start

Install [the tagged ZIP](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/archive/refs/tags/v0.1.0.zip) using Arduino IDE → Sketch → Include Library → Add .ZIP Library. Select an ESP32 board with Arduino-ESP32 3.x. Open [QuickStart](examples/QuickStart/QuickStart.ino) and set the serial monitor to 115200 baud.

Use the board's SDA and SCL pins, a common ground and 3.3 V compatible signals. Verify power and pull-ups against the board schematic. Address 0x68 does not establish the identity of the chip. Check the part number before use. Call `Wire.begin()` first. Pass another initialized TwoWire instance to the constructor to use a separate bus.

## Usage

Call `sample(snapshot)` to read registers 0x0F–0x12. The oscillator-stop flag means time may be invalid. This code never clears flags or writes the aging register. Temperature is measured on the chip in 0.25 °C increments, generally refreshed every 64 seconds. This is not an ambient thermometer. Values outside −40 to +85 °C are rejected. `range(low, high)` returns false until the first successful sample or after `resetRange()`.

This standalone library can share a module with [Universal RTC NTP Sync](https://github.com/omerfatihozdemir3866-cyber/Universal-RTC-NTP-Sync) for timekeeping. No NTP connection or additional library is required here. Serialize bus operations. Always check return values.

## Verification

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests -Isrc tests/test.cpp -o /tmp/test
/tmp/test
```

[Tests](tests/test.cpp) use a simulated register bus. CI also compiles the example on ESP32-S3 and Deneyap Kart v2. Hardware reports with chip marking, board, core version and sanitized serial output are welcome.
