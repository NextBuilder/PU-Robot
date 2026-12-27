#pragma once

namespace Touch {
  inline uint32_t base = 0;
  inline uint32_t value = 0;
  inline bool down = false;
  inline bool holdSent = false;
  inline uint32_t downMs = 0, upMs = 0, lastRead = 0;
  inline uint8_t taps = 0;

  inline bool enabled() { return HAS_TOUCH_PAD; }

  inline void begin() {
    if (!enabled()) return;
    uint64_t sum = 0;
    for (int i = 0; i < 32; i++) {
      sum += touchRead(PIN_TOUCH);
      delay(10);
    }
    base = sum / 32;
  }

  inline bool touched(uint32_t v) {
    return v > base + base * TOUCH_SENS_PCT / 100;
  }

  inline void update() {
    if (!enabled()) return;
    uint32_t now = millis();
    if (now - lastRead < 30) return;
    lastRead = now;
    uint32_t v = touchRead(PIN_TOUCH);
    value = v;
    bool t = touched(v);
    if (!t && !down) base = (uint32_t)((int64_t)base + ((int64_t)v - (int64_t)base) / 64);
    if (t && !down) {
      down = true;
      downMs = now;
      holdSent = false;
    } else if (t && down) {
      if (!holdSent && now - downMs > 700) {
        holdSent = true;
        postEvent(EV_HOLD_START);
      }
      if (now - downMs > 30000) {
        down = false;
        base = v;
        postEvent(EV_HOLD_END);
      }
    } else if (!t && down) {
      down = false;
      if (holdSent) postEvent(EV_HOLD_END);
      else { taps++; upMs = now; }
    }
    if (taps && !down && now - upMs > 350) {
      postEvent(taps >= 2 ? EV_DTAP : EV_TAP);
      taps = 0;
    }
  }
}
