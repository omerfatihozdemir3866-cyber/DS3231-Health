// SPDX-License-Identifier: MIT
#pragma once
#include <Arduino.h>
#include <Wire.h>

class DS3231Health {
 public:
  explicit DS3231Health(TwoWire &bus = Wire) : bus_(bus) {}
  struct Snapshot {
    int16_t quarterDegrees;
    int16_t aging;
    bool oscillatorStopped, busy, alarm1, alarm2;
    float celsius() const { return quarterDegrees / 4.0f; }
  };

  // Capture only the status, aging and temperature registers (0x0F..0x12).
  bool sample(Snapshot &out) {
    uint8_t b[4];
    if (!fetch(0x0F, b, sizeof b)) return false;
    const int raw = (int(b[2]) << 2) | (b[3] >> 6);
    const int q = raw >= 512 ? raw - 1024 : raw;
    if (q < -160 || q > 340) return false;
    out = {int16_t(q), int16_t(b[1] < 128 ? int(b[1]) : int(b[1])-256),
           bool(b[0] & 128), bool(b[0] & 4), bool(b[0] & 1), bool(b[0] & 2)};
    if (!seen_ || q < lo_) lo_ = q;
    if (!seen_ || q > hi_) hi_ = q;
    seen_ = true;
    return true;
  }
  bool range(float &lowC, float &highC) const {
    if (!seen_) return false;
    lowC = lo_ / 4.0f;
    highC = hi_ / 4.0f;
    return true;
  }
  void resetRange() { seen_ = false; }

 private:
  bool seen_ = false;
  int16_t lo_ = 0, hi_ = 0;
  TwoWire &bus_;
  static constexpr uint8_t address = 0x68;
  bool fetch(uint8_t reg, uint8_t *dst, size_t n) {
    bus_.beginTransmission(address);
    const bool queued = bus_.write(reg) == 1;
    if (bus_.endTransmission(!queued) || !queued) return false;
    if (bus_.requestFrom(address, n, true) != n) return false;
    for (size_t i=0; i<n; ++i) {
      const int v = bus_.read();
      if (v < 0) return false;
      dst[i] = uint8_t(v);
    }
    return true;
  }
};
