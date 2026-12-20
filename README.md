# DS3231Health

[![Checks](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/actions) · [Türkçe](README.tr.md) · [DS3231 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS3231.pdf) · [MIT](LICENSE)

Read DS3231 temperature, alarm flags, oscillator status and aging offset without changing the clock. Inspect a read-only status snapshot and track temperature extrema on ESP32.

**Experimental 0.3.3.** Register simulation only. Physical verification on DS3231 hardware is pending.

**Local time.** The RTC stores UTC. Examples that print the time show local time with UTC beside it: `2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)`. Set `UTC_OFFSET_MINUTES` at the top of the sketch. The default is 180 (Türkiye, UTC+3). Use 0 for UTC. Daylight saving changes are not automatic.

## Set up Wi-Fi from a phone

1. Only [PhoneSetup](examples/PhoneSetup/PhoneSetup.ino) requires **WiFiManager** by tzapu (2.0.17). Install it through Arduino Library Manager. Check the chip and pins before uploading. A successful network sync writes UTC to the RTC.
2. Open a trusted serial monitor at 115200 baud and restart. If saved Wi-Fi fails, join the printed `RTC-Clock-Setup-…` network using its temporary key. Stay connected even if your phone reports no internet.
3. Open [192.168.4.1](http://192.168.4.1/) if the portal does not appear. Choose EN or TR, select your 2.4 GHz network, enter its password and tap **Connect**. Credentials are stored on the ESP32. No home Wi-Fi password goes into the sketch.
4. The setup window lasts 180 seconds. Restart to retry. A valid RTC remains readable during setup and offline. Keep serial logs private. Phone setup still needs a physical hardware test.
5. After the portal closes or Wi-Fi drops, PhoneSetup retries a saved network immediately and every 30 seconds while offline. No extra attempts run during setup. Restart to provision if no network is saved.

## Quick start

Install [the tagged ZIP](https://github.com/omerfatihozdemir3866-cyber/DS3231-Health/archive/refs/tags/v0.3.3.zip) using Arduino IDE → Sketch → Include Library → Add .ZIP Library. Select an ESP32 board with Arduino-ESP32 3.x. Open [QuickStart](examples/QuickStart/QuickStart.ino) and set the serial monitor to 115200 baud.

Use the board's SDA and SCL pins, a common ground and 3.3 V compatible signals. Verify power and pull-ups against the board schematic. Address 0x68 does not establish the identity of the chip. Check the part number before use. Call `Wire.begin()` first. Pass another initialized TwoWire instance to the constructor to use a separate bus.

## Usage

Call `sample(snapshot)` to read registers 0x0F–0x12. The oscillator-stop flag means time may be invalid. This code never clears flags or writes the aging register. Temperature is measured on the chip in 0.25 °C increments, generally refreshed every 64 seconds. This is not an ambient thermometer. Values outside −40 to +85 °C are rejected. `range(low, high)` returns false until the first successful sample or after `resetRange()`.

## Automatic timekeeping (0.3.3)

[AutoSync](examples/AutoSync/AutoSync.ino) works without another RTC library. QuickStart retains its original behavior. Set Wi-Fi credentials in your local copy only, or leave the SSID empty for RTC-only use. Check the chip before enabling writes.

- Include `<DS3231HealthTime.h>`, create `ds3231health_time::AutoClock clockService;` and call `clockService.poll(WiFi.status() == WL_CONNECTED)` in the loop after `Wire.begin()`. The application manages Wi-Fi.
- At offline startup, a valid ticking RTC restores ESP32 time. `read(t)` always reads the chip. Retention needs backup power and a valid calendar. An invalid or stopped clock cannot restore time.
- A fresh NTP fix sets the RTC in UTC (2000–2099, 24-hour format) and verifies readback. Updates run every six hours. A network timeout leaves the RTC untouched and schedules a retry in five minutes. Invalid offline starts retry after 30 seconds.
- After a sync, `lastSample(s)` returns the pre-adjustment measurement if available. Check `s.hasDrift` before using `s.ppm` and `s.secondsPerDay`. Positive means fast. Each successful correction starts a new baseline in RAM. A reboot loses it. Network jitter affects accuracy.
- Use one task and one owner of ESP32 SNTP. A due poll can block for the network timeout (default 8 seconds) plus several seconds for RTC edges. Hardware and live network validation are pending.

## Verification

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests -Isrc tests/test.cpp -o /tmp/test
/tmp/test
```

[Tests](tests/test.cpp) use a simulated register bus. CI also compiles the example on ESP32-S3 and Deneyap Kart v2. Hardware reports with chip marking, board, core version and sanitized serial output are welcome.
