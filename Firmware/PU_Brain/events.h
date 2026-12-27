#pragma once
#include <Arduino.h>

enum : uint8_t {
  EV_TAP = 1,
  EV_DTAP,
  EV_HOLD_START,
  EV_HOLD_END,
  EV_CLAP2,
  EV_LOUD,
  EV_BTN_A,
  EV_BTN_B,
  EV_BTN_AB,
  EV_LOGO,
  EV_LOGO_LONG,
  EV_SHAKE,
  EV_BODY_READY,
  EV_WALK_DONE,
  EV_REC_DONE,
  EV_TTS_FAIL,
  EV_GEO_DONE,
  EV_VOICE,
  EV_LIVE_SPEAK,
  EV_LIVE_FAIL,
  EV_LIVE_END
};

inline QueueHandle_t gEvents = nullptr;

inline void postEvent(uint8_t e) {
  if (gEvents) xQueueSend(gEvents, &e, 0);
}

struct PcmRing {
  int16_t* b = nullptr;
  size_t cap = 0;
  volatile size_t h = 0, t = 0;
  bool init(size_t n) {
    if (b) return true;
    b = (int16_t*)ps_malloc(n * 2);
    cap = b ? n : 0;
    h = t = 0;
    return b != nullptr;
  }
  size_t avail() const { return cap ? (h + cap - t) % cap : 0; }
  size_t room() const { return cap ? cap - 1 - avail() : 0; }
  size_t put(const int16_t* p, size_t n) {
    size_t r = room();
    if (n > r) n = r;
    size_t x = h;
    for (size_t i = 0; i < n; i++) { b[x] = p[i]; x = x + 1 == cap ? 0 : x + 1; }
    __sync_synchronize();
    h = x;
    return n;
  }
  size_t get(int16_t* p, size_t n) {
    size_t a = avail();
    if (n > a) n = a;
    size_t x = t;
    for (size_t i = 0; i < n; i++) { p[i] = b[x]; x = x + 1 == cap ? 0 : x + 1; }
    __sync_synchronize();
    t = x;
    return n;
  }
  void clear() { t = h; }
  size_t held = 0;
  size_t hold(const int16_t* p, size_t n) {
    size_t r = room();
    r = r > held ? r - held : 0;
    if (n > r) n = r;
    for (size_t i = 0; i < n; i++) b[(h + held + i) % cap] = p[i];
    held += n;
    return n;
  }
  void commit() {
    if (!cap) return;
    __sync_synchronize();
    h = (h + held) % cap;
    held = 0;
  }
};
