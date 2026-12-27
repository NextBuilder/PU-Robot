#pragma once
#include <ESP_I2S.h>

enum : uint8_t {
  SND_BOOT, SND_HELLO, SND_HAPPY, SND_LOVE, SND_SAD, SND_SURPRISE, SND_CURIOUS, SND_YAWN,
  SND_SNORE, SND_THINK, SND_BABBLE, SND_REMIND, SND_SUCCESS, SND_ERROR, SND_LISTEN,
  SND_LISTEN_END, SND_GIGGLE, SND_WHEE, SND_COUNT
};

inline const char* SOUND_NAMES[SND_COUNT] = {
  "boot", "hello", "happy", "love", "sad", "surprise", "curious", "yawn",
  "snore", "think", "babble", "remind", "success", "error", "listen",
  "listen_end", "giggle", "whee"
};

struct Seg { float f0, f1; uint16_t ms; uint8_t wave; float amp; float vib; };
struct AudioJob { uint8_t kind; uint8_t sound; int16_t* pcm; size_t samples; };

namespace Audio {
  constexpr uint32_t RATE = 24000;
  constexpr int BLOCK = 256;
  inline I2SClass spk;
  inline QueueHandle_t q = nullptr;
  inline volatile bool busy = false;
  inline volatile bool pcmPlaying = false;
  inline volatile bool stopFlag = false;
  inline volatile bool autoOff = true;
  inline volatile float level = 0;
  inline volatile uint8_t volume = 70;
  inline volatile uint32_t lastEnd = 0;
  inline PcmRing sring;
  inline volatile bool streamReq = false;
  inline volatile bool streamOpen = false;
  inline volatile bool flushReq = false;
  inline volatile uint32_t cushion = RATE / 5;
  inline volatile uint32_t gaps = 0;
  inline int16_t mono[BLOCK];
  inline int16_t stereo[BLOCK * 2];
  inline int monoLen = 0;
  inline uint32_t lcg = 12345;
  inline float hpX = 0, hpY = 0;
  inline const float HPA = 1.0f / (1.0f + TWO_PI * SPEAKER_HPF_HZ / RATE);

  inline void amp(bool on) { digitalWrite(PIN_SPK_SD, on ? HIGH : LOW); }

  inline void flushBlock() {
    if (monoLen == 0) return;
    float g = volume / 100.0f;
    g = g * g;
    uint32_t sum = 0;
    for (int i = 0; i < monoLen; i++) {
      float x = mono[i];
      float y = HPA * (hpY + x - hpX);
      hpX = x;
      hpY = y;
      float v = y * g;
      if (v > 24000) v = 24000 + (v - 24000) * 0.25f;
      if (v < -24000) v = -24000 + (v + 24000) * 0.25f;
      if (v > 32767) v = 32767;
      if (v < -32768) v = -32768;
      stereo[i * 2] = (int16_t)v;
      stereo[i * 2 + 1] = (int16_t)v;
      sum += abs(mono[i]);
    }
    float l = (float)sum / monoLen / 12000.0f;
    level = level * 0.6f + (l > 1 ? 1 : l) * 0.4f;
    spk.write((uint8_t*)stereo, monoLen * 4);
    monoLen = 0;
  }

  inline void push(int16_t s) {
    mono[monoLen++] = s;
    if (monoLen == BLOCK) flushBlock();
  }

  inline void tail() {
    for (int i = 0; i < (int)(RATE / 10); i++) push(0);
    flushBlock();
  }

  inline void lead() {
    for (int i = 0; i < (int)(RATE / 50); i++) push(0);
  }

  inline float wave(uint8_t w, float ph) {
    if (w == 0) return sinf(TWO_PI * ph);
    if (w == 1) return 4.0f * fabsf(ph - 0.5f) - 1.0f;
    if (w == 2) {
      float s = sinf(TWO_PI * ph) * 2.5f;
      return s > 1 ? 1 : (s < -1 ? -1 : s);
    }
    lcg = lcg * 1664525u + 1013904223u;
    return ((int32_t)(lcg >> 16) - 32768) / 32768.0f;
  }

  inline int buildSound(uint8_t id, Seg* s) {
    int n = 0;
    auto add = [&](float f0, float f1, uint16_t ms, uint8_t w = 0, float a = 0.6f, float v = 0) {
      if (n < 32) s[n++] = {f0, f1, ms, w, a, v};
    };
    auto gap = [&](uint16_t ms) { add(0, 0, ms); };
    switch (id) {
      case SND_BOOT: add(400, 800, 120, 1); add(800, 1200, 120, 1); add(1200, 1600, 220, 1, 0.6f, 0.01f); break;
      case SND_HELLO: add(600, 1400, 90); gap(40); add(900, 1800, 140); break;
      case SND_HAPPY: add(784, 784, 80, 1); add(988, 988, 80, 1); add(1175, 1175, 80, 1); add(1568, 1568, 170, 1); break;
      case SND_LOVE: add(880, 1320, 160, 0, 0.5f, 0.02f); add(1320, 990, 260, 0, 0.5f, 0.03f); break;
      case SND_SAD: add(700, 420, 420, 0, 0.5f, 0.03f); gap(60); add(520, 300, 560, 0, 0.45f, 0.04f); break;
      case SND_SURPRISE: add(400, 2200, 160, 0, 0.7f); add(2200, 2000, 60, 0, 0.5f); break;
      case SND_CURIOUS: add(700, 1000, 110, 1); gap(50); add(850, 1500, 170, 1); break;
      case SND_YAWN: add(950, 300, 1100, 0, 0.45f, 0.05f); break;
      case SND_SNORE: add(190, 260, 800, 0, 0.16f, 0.04f); gap(500); add(260, 180, 900, 0, 0.13f, 0.04f); break;
      case SND_THINK:
        for (int i = 0; i < 6; i++) { float f = random(800, 1800); add(f, f * 1.1f, 45, 0, 0.4f); gap(35); }
        break;
      case SND_BABBLE:
        for (int i = 0; i < 8; i++) {
          add(random(500, 2000), random(500, 2000), random(40, 110), random(0, 2), 0.5f);
          if (random(3) == 0) gap(30);
        }
        break;
      case SND_REMIND: add(1047, 1047, 140, 1); gap(60); add(1319, 1319, 140, 1); gap(150); add(1047, 1047, 140, 1); gap(60); add(1319, 1319, 200, 1); break;
      case SND_SUCCESS: add(523, 523, 110, 1); add(659, 659, 110, 1); add(784, 784, 110, 1); add(1047, 1047, 320, 1, 0.6f, 0.01f); break;
      case SND_ERROR: add(320, 220, 260, 2, 0.35f); gap(60); add(220, 160, 320, 2, 0.35f); break;
      case SND_LISTEN: add(900, 1500, 90); break;
      case SND_LISTEN_END: add(1500, 900, 90); break;
      case SND_GIGGLE:
        for (int i = 0; i < 6; i++) { add(1500, 1800, 55, 0, 0.45f); add(1800, 1400, 55, 0, 0.45f); }
        break;
      case SND_WHEE: add(500, 2400, 450, 0, 0.6f, 0.02f); add(2400, 1800, 200, 0, 0.5f); break;
    }
    return n;
  }

  inline void render(uint8_t id) {
    Seg segs[32];
    int n = buildSound(id, segs);
    bool melodic = id == SND_HAPPY || id == SND_SUCCESS || id == SND_REMIND || id == SND_BOOT;
    float pm = melodic ? 1.0f : 1.0f + random(-7, 8) / 100.0f;
    float ph = 0;
    for (int k = 0; k < n && !stopFlag; k++) {
      const Seg& g = segs[k];
      uint32_t N = (uint32_t)g.ms * RATE / 1000;
      for (uint32_t i = 0; i < N; i++) {
        if (g.f0 <= 0) { push(0); continue; }
        float t = (float)i / N;
        float f = (g.f0 + (g.f1 - g.f0) * t) * pm;
        if (g.vib > 0) f *= 1.0f + g.vib * sinf(TWO_PI * 7.0f * i / RATE);
        ph += f / RATE;
        if (ph >= 1) ph -= 1;
        float a = min(1.0f, i / (0.006f * RATE)) * min(1.0f, (N - i) / (0.02f * RATE));
        push((int16_t)(wave(g.wave, ph) * g.amp * a * 30000));
      }
    }
    tail();
  }

  inline void renderPcm(const int16_t* p, size_t n) {
    size_t fin = RATE / 200, fout = RATE / 100;
    for (size_t i = 0; i < n && !stopFlag; i++) {
      float a = 1;
      if (i < fin) a = (float)i / fin;
      if (n - i < fout) a = (float)(n - i) / fout;
      push((int16_t)(p[i] * a));
    }
    tail();
  }

  inline void finishPlay();

  inline void run(AudioJob& j) {
    busy = true;
    stopFlag = false;
    amp(true);
    lead();
    if (j.kind == 0) {
      render(j.sound);
    } else {
      pcmPlaying = true;
      renderPcm(j.pcm, j.samples);
      free(j.pcm);
      pcmPlaying = false;
    }
    finishPlay();
  }

  inline void finishPlay() {
    level = 0;
    lastEnd = millis();
    if (uxQueueMessagesWaiting(q) == 0 && !streamReq) {
      busy = false;
      if (autoOff) amp(false);
    }
  }

  inline void runStream() {
    busy = true;
    stopFlag = false;
    if (flushReq) { flushReq = false; sring.clear(); streamReq = false; finishPlay(); return; }
    amp(true);
    lead();
    uint32_t waited = 0;
    while (streamOpen && !flushReq && sring.avail() < cushion && waited < 800) { vTaskDelay(pdMS_TO_TICKS(5)); waited += 5; }
    pcmPlaying = true;
    int16_t tmp[BLOCK];
    size_t fin = 0, gapSamples = 0;
    const size_t FIN = RATE / 200;
    float last = 0;
    bool starved = false;
    uint32_t gapsHere = 0;
    while (!stopFlag && !flushReq) {
      size_t n = starved && streamOpen && sring.avail() < RATE / 4 ? 0 : sring.get(tmp, BLOCK);
      if (n) {
        gapSamples = 0;
        if (starved) { starved = false; fin = 0; }
        last = tmp[n - 1];
        for (size_t i = 0; i < n; i++) {
          float a = fin < FIN ? (float)fin++ / FIN : 1.0f;
          push((int16_t)(tmp[i] * a));
        }
      } else if (!streamOpen || gapSamples > RATE * 8) {
        break;
      } else {
        if (!starved && sring.held == 0) gapsHere++;
        starved = true;
        for (int i = 0; i < 120; i++) { last *= 0.97f; push((int16_t)last); }
        gapSamples += 120;
      }
    }
    for (int i = 0; i < 240; i++) { last *= 0.97f; push((int16_t)last); }
    if (gapsHere) {
      gaps += gapsHere;
      cushion = min(cushion + RATE / 5, RATE * 7 / 10);
      Serial.printf("[audio] %u gaps in that reply, slow Wi-Fi\n", (unsigned)gapsHere);
    } else if (cushion > RATE / 5) {
      cushion = cushion - RATE / 40;
    }
    if (stopFlag || flushReq) { flushReq = false; sring.clear(); }
    tail();
    pcmPlaying = false;
    streamReq = false;
    if (streamOpen || sring.avail()) streamReq = true;
    finishPlay();
  }

  inline void task(void*) {
    AudioJob j;
    for (;;) {
      if (streamReq) { runStream(); continue; }
      if (xQueueReceive(q, &j, pdMS_TO_TICKS(10)) == pdTRUE) run(j);
    }
  }

  inline bool streamStart() {
    if (!sring.init(RATE * 8)) return false;
    for (int i = 0; i < 40 && flushReq && streamReq; i++) vTaskDelay(pdMS_TO_TICKS(5));
    flushReq = false;
    streamOpen = true;
    streamReq = true;
    return true;
  }

  inline size_t streamWrite(const int16_t* p, size_t n) {
    size_t done = 0;
    uint32_t waited = 0;
    while (done < n && !flushReq && streamOpen) {
      size_t w = sring.put(p + done, n - done);
      done += w;
      if (done < n) {
        if (waited > 4000) break;
        vTaskDelay(pdMS_TO_TICKS(10));
        waited += 10;
      }
    }
    return done;
  }

  inline void streamEnd() { streamOpen = false; }

  inline void flush() {
    if (streamReq || sring.avail()) flushReq = true;
    streamOpen = false;
  }

  inline void begin() {
    pinMode(PIN_SPK_SD, OUTPUT);
    amp(false);
    spk.setPins(PIN_SPK_BCLK, PIN_SPK_LRC, PIN_SPK_DIN);
    if (!spk.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
      Serial.println("[audio] speaker I2S failed");
    }
    q = xQueueCreate(8, sizeof(AudioJob));
    xTaskCreatePinnedToCore(task, "audio", 6144, nullptr, 3, nullptr, 1);
  }

  inline void play(uint8_t id) {
    if (!q || id >= SND_COUNT) return;
    AudioJob j{0, id, nullptr, 0};
    xQueueSend(q, &j, 0);
  }

  inline bool playPcm(int16_t* pcm, size_t samples) {
    AudioJob j{1, 0, pcm, samples};
    if (!q || xQueueSend(q, &j, pdMS_TO_TICKS(100)) != pdTRUE) {
      free(pcm);
      return false;
    }
    return true;
  }

  inline void stop() {
    if (!q) return;
    AudioJob j;
    while (xQueueReceive(q, &j, 0) == pdTRUE) {
      if (j.kind == 1) free(j.pcm);
    }
    stopFlag = true;
    flush();
  }

  inline bool isBusy() { return busy || streamReq || (q && uxQueueMessagesWaiting(q) > 0); }
  inline bool quietFor(uint32_t ms) { return !isBusy() && millis() - lastEnd > ms; }
  inline void waitQuiet(uint32_t maxMs) {
    for (uint32_t w = 0; isBusy() && w < maxMs; w += 20) vTaskDelay(pdMS_TO_TICKS(20));
  }
}
