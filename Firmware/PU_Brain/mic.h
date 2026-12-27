#pragma once
#include <driver/gpio.h>

namespace Mic {
  constexpr uint32_t RATE = 16000;
  constexpr int BLOCK = 256;
  constexpr size_t PRE = RATE * 6 / 10;
  inline I2SClass mic;
  inline volatile float level = 0;
  inline volatile float floorDb = 35;
  inline volatile bool recording = false;
  inline volatile bool autoStop = false;
  inline volatile bool heardSpeech = false;
  inline volatile bool handsFree = false;
  inline volatile bool echoMode = false;
  inline volatile bool signalOk = true;
  inline volatile uint8_t chan = 0;
  inline volatile uint8_t pending = 0;
  inline volatile bool stopReq = false;
  inline volatile size_t recLen = 0;
  inline volatile uint32_t recStartMs = 0;
  inline volatile uint32_t lastVoiceMs = 0;
  inline volatile uint32_t loudSinceMs = 0;
  inline volatile float gainUsed = 1;
  inline volatile uint32_t voicedMs = 0;
  inline int16_t* rec = nullptr;
  inline size_t recMax = 0;
  inline int16_t ring[PRE];
  inline size_t ringPos = 0;
  inline bool ringFull = false;
  inline bool ok = false;
  inline float chE[2] = {0, 0};
  inline PcmRing sRing;
  inline volatile bool streamOn = false;
  inline volatile bool streamPre = false;
  inline volatile bool streamLive = false;
  inline float agcPeak = 2500;
  inline volatile float gapRate = 0, talkGap = 0;
  inline uint8_t warm = 0;
  inline float winMin = 200, mins[4] = {200, 200, 200, 200};
  inline uint16_t winN = 0;
  inline uint8_t winI = 0, winFill = 0;
  inline int16_t sbuf[256];

  inline void normalize() {
    int32_t peak = 0;
    for (size_t i = 0; i < recLen; i++) { int32_t a = abs((int32_t)rec[i]); if (a > peak) peak = a; }
    float g = peak > 0 ? 26000.0f / peak : 1;
    if (g > 40) g = 40;
    if (g < 1) g = 1;
    gainUsed = g;
    if (g <= 1.01f) return;
    for (size_t i = 0; i < recLen; i++) {
      float v = rec[i] * g;
      if (v > 30000) v = 30000 + (v - 30000) * 0.1f;
      if (v < -30000) v = -30000 + (v + 30000) * 0.1f;
      if (v > 32767) v = 32767;
      if (v < -32768) v = -32768;
      rec[i] = (int16_t)v;
    }
  }

  inline void finish() {
    if (!recording) return;
    recording = false;
    if (heardSpeech && lastVoiceMs > recStartMs) {
      size_t keep = (size_t)(lastVoiceMs - recStartMs + 500) * (RATE / 1000);
      if (keep < recLen) recLen = keep;
    }
    normalize();
    postEvent(EV_REC_DONE);
  }

  inline bool start(bool autoMode, bool preroll = false) {
    if (!rec) {
      recMax = RATE * MAX_REC_SEC;
      rec = (int16_t*)ps_malloc(recMax * 2);
      if (!rec) return false;
    }
    stopReq = false;
    pending = (autoMode ? 1 : 2) | (preroll ? 4 : 0);
    return true;
  }

  inline void stop() { stopReq = true; }

  inline bool takeStream() {
    if (!rec && !start(true)) return false;
    stopReq = false;
    pending = 1 | 8;
    return true;
  }

  inline void streamBlock(const int16_t* in, int n, int32_t peak, bool voiced, bool fresh) {
    if (voiced) agcPeak = max((float)peak, agcPeak * 0.985f);
    else agcPeak = max(400.0f, agcPeak * 0.9995f);
    float g = constrain(20000.0f / agcPeak, 1.0f, 30.0f);
    if (fresh) gainUsed = g;
    for (int i = 0; i < n; i++) {
      float v = in[i] * g;
      if (v > 28000) v = 28000 + (v - 28000) * 0.1f;
      if (v < -28000) v = -28000 + (v + 28000) * 0.1f;
      sbuf[i] = (int16_t)constrain(v, -32768.0f, 32767.0f);
    }
    sRing.put(sbuf, n);
  }

  inline void streamFeed(const int16_t* in, int n, int32_t peak, bool voiced, bool talkingNow) {
    if (!streamOn) { streamLive = false; return; }
    if (!streamLive) {
      sRing.t = sRing.h;
      if (streamPre) {
        size_t cnt = ringFull ? PRE : ringPos;
        size_t from = ringFull ? ringPos : 0;
        int16_t tmp[256];
        int32_t pk = 0;
        for (size_t i = 0; i < cnt; i++) pk = max(pk, (int32_t)abs(ring[(from + i) % PRE]));
        agcPeak = max(400.0f, (float)pk);
        for (size_t i = 0; i < cnt;) {
          int k = 0;
          while (k < 256 && i < cnt) { tmp[k++] = ring[(from + i) % PRE]; i++; }
          streamBlock(tmp, k, 0, false, true);
        }
      }
      streamPre = false;
      streamLive = true;
    }
    if (!talkingNow) streamBlock(in, n, peak, voiced, false);
  }

  inline void begin_(uint8_t p, uint32_t now) {
    recLen = 0;
    heardSpeech = (p & 4) != 0;
    voicedMs = (p & 4) ? 260 : 0;
    if (p & 8) {
      streamOn = false;
      streamLive = false;
      recLen = sRing.get(rec, recMax);
      heardSpeech = lastVoiceMs && now - lastVoiceMs < 8000;
      voicedMs = heardSpeech ? 500 : 0;
    } else if (p & 4) {
      size_t n = ringFull ? PRE : ringPos;
      size_t from = ringFull ? ringPos : 0;
      for (size_t i = 0; i < n && recLen < recMax; i++) rec[recLen++] = ring[(from + i) % PRE];
      lastVoiceMs = now;
    }
    autoStop = (p & 1) != 0;
    recStartMs = now - (uint32_t)(recLen * 1000 / RATE);
    recording = true;
  }

  inline bool cutting() { return gapRate > 0.02f; }

  inline void trackFloor(float db) {
    if (db < floorDb) floorDb = floorDb * 0.9f + db * 0.1f;
    else if (db < floorDb + 6) floorDb = floorDb * 0.998f + db * 0.002f;
    if (db < winMin) winMin = db;
    if (++winN < 256) return;
    mins[winI] = winMin;
    winI = (winI + 1) % 4;
    if (winFill < 4) winFill++;
    winN = 0;
    winMin = 200;
    if (winFill < 4) return;
    float m = min(min(mins[0], mins[1]), min(mins[2], mins[3]));
    if (m > floorDb + 6) floorDb = m;
  }

  inline float px = 0, py = 0, lastDb = 0;
  inline uint32_t clap1 = 0, lastClap = 0, lastLoud = 0, speechSince = 0, deadSince = 0, lastWarn = 0;
  inline int16_t pcm[BLOCK];
  inline uint8_t lastChan = 0;

  inline void process(const int32_t* raw, int n, uint32_t now) {
    float e0 = 0, e1 = 0;
    for (int i = 1; i < n; i++) {
      e0 += fabsf((float)(raw[i * 2] >> 8) - (float)(raw[i * 2 - 2] >> 8));
      e1 += fabsf((float)(raw[i * 2 + 1] >> 8) - (float)(raw[i * 2 - 1] >> 8));
    }
    chE[0] = chE[0] * 0.95f + e0 / n * 0.05f;
    chE[1] = chE[1] * 0.95f + e1 / n * 0.05f;
    if (chan == 0 && chE[1] > chE[0] * 2.0f + 1) chan = 1;
    else if (chan == 1 && chE[0] > chE[1] * 2.0f + 1) chan = 0;
    else if ((chan ? e1 : e0) < 2.0f * n && (chan ? e0 : e1) > 8.0f * n) chan = 1 - chan;
    if (chan != lastChan) {
      lastChan = chan;
      px = (float)(raw[chan] >> MIC_GAIN_SHIFT);
      py = 0;
    }
    bool alive = chE[0] + chE[1] > 2.0f;
    if (alive) { deadSince = 0; signalOk = true; }
    else if (!deadSince) deadSince = now;
    else if (now - deadSince > 3000) {
      signalOk = false;
      if (!lastWarn || now - lastWarn > 60000) {
        lastWarn = now;
        Serial.println("[mic] no signal from the INMP441: check VDD 3.3V, GND, SCK GP1, WS GP2, SD GP4");
      }
    }
    uint64_t sq = 0;
    int32_t peak = 0;
    for (int i = 0; i < n; i++) {
      float x = (float)(raw[i * 2 + chan] >> MIC_GAIN_SHIFT);
      float y = x - px + 0.995f * py;
      px = x; py = y;
      int32_t v = (int32_t)y;
      if (v > 32767) v = 32767;
      if (v < -32768) v = -32768;
      pcm[i] = v;
      sq += (int64_t)v * v;
      if (abs(v) > peak) peak = abs(v);
    }
    float rms = sqrtf((float)sq / n);
    float db = 20.0f * log10f(rms + 1.0f);
    float pdb = 20.0f * log10f((float)peak + 1.0f);
    level = level * 0.7f + db * 0.3f;
    bool selfQuiet = Audio::quietFor(300);
    if (pending) {
      uint8_t p = pending;
      pending = 0;
      begin_(p, now);
    }
    if (stopReq) { stopReq = false; finish(); }
    bool gap = db < 3;
    if (warm < 120) warm++;
    else if (selfQuiet) gapRate = gapRate * 0.998f + (gap ? 0.002f : 0.0f);
    else talkGap = talkGap * 0.998f + (gap ? 0.002f : 0.0f);
    if (signalOk && !cutting() && talkGap > 0.02f && (!lastWarn || now - lastWarn > 600000)) {
      lastWarn = now;
      Serial.println("[mic] the signal drops only while PU speaks: the power is dipping or a mic wire is loose");
    }
    if (signalOk && (cutting() || floorDb > 60) && (!lastWarn || now - lastWarn > 600000)) {
      lastWarn = now;
      Serial.printf("[mic] %s: check the INMP441 wires, and that L/R goes to GND\n", cutting() ? "the signal keeps cutting out" : "constant loud noise");
    }
    if (selfQuiet && !gap) {
      trackFloor(db);
      if (db > floorDb + 10) lastVoiceMs = now;
      bool onset = pdb > floorDb + CLAP_DB && db - lastDb > 12 && lastDb < floorDb + 12;
      if (onset && now - lastClap > 120) {
        if (clap1 && now - clap1 > 150 && now - clap1 < 700) {
          if (!cutting()) postEvent(EV_CLAP2);
          clap1 = 0;
        } else {
          clap1 = now;
        }
        lastClap = now;
      }
      if (clap1 && now - clap1 > 700) clap1 = 0;
      if (db > floorDb + 35 && now - lastLoud > 4000 && !recording && !cutting()) {
        lastLoud = now;
        postEvent(EV_LOUD);
      }
      if (db > floorDb + 18) {
        if (!loudSinceMs) loudSinceMs = now;
      } else {
        loudSinceMs = 0;
      }
      if (handsFree && !recording && !pending) {
        if (db > floorDb + HANDS_FREE_DB) {
          if (!speechSince) speechSince = now;
          else if (now - speechSince >= 260 && !(clap1 && now - clap1 < 400)) {
            speechSince = 0;
            handsFree = false;
            postEvent(EV_VOICE);
          }
        } else if (speechSince && db < floorDb + 6) {
          speechSince = 0;
        }
      } else {
        speechSince = 0;
      }
    } else if (!selfQuiet) {
      speechSince = 0;
    }
    if (!gap) lastDb = db;
    if (sRing.cap) streamFeed(pcm, n, peak, db > floorDb + 10, !Audio::quietFor(250));
    if (recording) {
      size_t room = recMax - recLen;
      size_t c = (size_t)n < room ? (size_t)n : room;
      memcpy(rec + recLen, pcm, c * 2);
      recLen += c;
      if (db > floorDb + 10) { heardSpeech = true; lastVoiceMs = now; voicedMs += (uint32_t)n * 1000 / RATE; }
      if (recLen >= recMax) finish();
      else if (autoStop) {
        if (heardSpeech && now - lastVoiceMs > 1200) finish();
        else if (!heardSpeech && now - recStartMs > 5000) finish();
      }
    } else if (!Audio::quietFor(150)) {
      ringPos = 0;
      ringFull = false;
    } else {
      for (int i = 0; i < n; i++) {
        ring[ringPos] = pcm[i];
        ringPos = (ringPos + 1) % PRE;
        if (ringPos == 0) ringFull = true;
      }
    }
  }

  inline void task(void*) {
    static int32_t raw[BLOCK * 2];
    for (;;) {
      size_t got = mic.readBytes((char*)raw, sizeof(raw));
      int n = got / 8;
      if (n <= 1) { vTaskDelay(1); continue; }
      process(raw, n, millis());
    }
  }

  inline void begin() {
    sRing.init(RATE * 8);
    mic.setPins(PIN_MIC_SCK, PIN_MIC_WS, -1, PIN_MIC_SD);
    ok = mic.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO);
    if (!ok) {
      Serial.println("[mic] I2S failed");
      return;
    }
    gpio_pulldown_en((gpio_num_t)PIN_MIC_SD);
    xTaskCreatePinnedToCore(task, "mic", 6144, nullptr, 2, nullptr, 1);
  }

  inline float seconds() { return (float)recLen / RATE; }
  inline bool musicLike() { return loudSinceMs && millis() - loudSinceMs > 6000; }
  inline const char* chanName() { return chan ? "right" : "left"; }
}
