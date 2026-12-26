// Decision rules only (no Arduino calls), so test/test_rules.cpp can run the same code on a PC.
#pragma once
#include <math.h>
#include <stdint.h>

struct Classroom {
  // Thresholds from the assignment brief
  static constexpr float DARK_LUX = 300, FAN_ON_C = 30, FAN_OFF_C = 27;
  static constexpr uint32_t TIMEOUT_MS = 30000;

  bool occupied = false, dark = false, light = false, fan = false;
  uint32_t lastMotion = 0;

  void update(uint32_t now, bool motion, float lux, float tempC) {
    // Every detected motion restarts the 30 s timer
    if (motion) { lastMotion = now; occupied = true; }
    if (now - lastMotion >= TIMEOUT_MS) occupied = false;

    dark = lux < DARK_LUX;
    light = occupied && dark;

    if (!occupied || isnan(tempC)) fan = false;  // empty room or failed sensor: fan off
    else if (tempC > FAN_ON_C) fan = true;
    else if (tempC < FAN_OFF_C) fan = false;     // 27..30 C: keep the previous state (hysteresis)
  }
  uint32_t idleSeconds(uint32_t now) const { return (now - lastMotion) / 1000; }
};
