#pragma once
#include <LittleFS.h>

namespace VoiceCache {
  inline bool ok = false;

  inline void wipe();

  inline void begin() {
    ok = LittleFS.begin(true);
    if (!ok) { Serial.println("[cache] LittleFS failed, set Partition Scheme to Huge APP"); return; }
    if (!LittleFS.exists("/v")) LittleFS.mkdir("/v");
    if (!LittleFS.exists("/vc2")) {
      wipe();
      File m = LittleFS.open("/vc2", "w");
      if (m) m.close();
      Serial.println("[cache] cleared old saved phrases");
    }
  }

  inline uint32_t fnv(const String& s) {
    uint32_t h = 2166136261u;
    for (unsigned i = 0; i < s.length(); i++) { h ^= (uint8_t)s[i]; h *= 16777619u; }
    return h;
  }

  inline uint32_t key(const String& text, const String& style) {
    return fnv(Settings::s.voice + "|" + style + "|" + text);
  }

  inline String path(uint32_t k) {
    char b[20];
    snprintf(b, sizeof(b), "/v/%08lx.ul", (unsigned long)k);
    return String(b);
  }

  inline bool has(uint32_t k) { return ok && LittleFS.exists(path(k)); }

  inline uint8_t enc(int32_t s) {
    const int32_t BIAS = 0x84, CLIP = 32635;
    int32_t sign = 0;
    if (s < 0) { sign = 0x80; s = -s; }
    if (s > CLIP) s = CLIP;
    s += BIAS;
    int32_t exp = 7;
    for (int32_t m = 0x4000; (s & m) == 0 && exp > 0; m >>= 1) exp--;
    int32_t mant = (s >> (exp + 3)) & 0x0F;
    return (uint8_t)~(sign | (exp << 4) | mant);
  }

  inline int16_t dec(uint8_t u) {
    u = ~u;
    int32_t exp = (u >> 4) & 7, mant = u & 0x0F;
    int32_t s = (((mant << 3) + 0x84) << exp) - 0x84;
    return (int16_t)((u & 0x80) ? -s : s);
  }

  inline void wipe() {
    File d = LittleFS.open("/v");
    if (!d) return;
    String names[64];
    int n = 0;
    File f = d.openNextFile();
    while (f && n < 64) {
      names[n++] = String(f.path());
      f.close();
      f = d.openNextFile();
    }
    d.close();
    for (int i = 0; i < n; i++) LittleFS.remove(names[i]);
  }

  inline bool store(uint32_t k, const int16_t* pcm, size_t n) {
    if (!ok || n < 2400) return false;
    size_t a = 0, b = n;
    while (a < n && abs(pcm[a]) < 400) a++;
    while (b > a && abs(pcm[b - 1]) < 400) b--;
    a = a > 1200 ? a - 1200 : 0;
    b = b + 2400 < n ? b + 2400 : n;
    size_t m = (b - a) / 2;
    if (m < 600) return false;
    if (LittleFS.totalBytes() - LittleFS.usedBytes() < m + 16384) wipe();
    if (LittleFS.totalBytes() - LittleFS.usedBytes() < m + 16384) return false;
    File f = LittleFS.open(path(k), "w");
    if (!f) return false;
    uint8_t buf[256];
    size_t bi = 0;
    for (size_t i = 0; i < m; i++) {
      int32_t s = ((int32_t)pcm[a + i * 2] + (int32_t)pcm[a + i * 2 + 1]) / 2;
      buf[bi++] = enc(s);
      if (bi == sizeof(buf)) { f.write(buf, bi); bi = 0; }
    }
    if (bi) f.write(buf, bi);
    f.close();
    return true;
  }

  inline int16_t* load(uint32_t k, size_t& samples) {
    samples = 0;
    if (!ok) return nullptr;
    File f = LittleFS.open(path(k), "r");
    if (!f) return nullptr;
    size_t m = f.size();
    if (m < 2) { f.close(); return nullptr; }
    int16_t* out = (int16_t*)ps_malloc(m * 4);
    if (!out) { f.close(); return nullptr; }
    uint8_t buf[256];
    size_t i = 0;
    int16_t prev = 0;
    while (i < m) {
      int got = f.read(buf, min(sizeof(buf), m - i));
      if (got <= 0) break;
      for (int j = 0; j < got; j++, i++) {
        int16_t s = dec(buf[j]);
        out[i * 2] = (int16_t)(((int32_t)prev + s) / 2);
        out[i * 2 + 1] = s;
        prev = s;
      }
    }
    f.close();
    samples = i * 2;
    return out;
  }

  inline bool play(uint32_t k) {
    size_t n;
    int16_t* pcm = load(k, n);
    if (!pcm) return false;
    return Audio::playPcm(pcm, n);
  }

  inline int count() {
    if (!ok) return 0;
    File d = LittleFS.open("/v");
    if (!d) return 0;
    int n = 0;
    File f = d.openNextFile();
    while (f) { n++; f.close(); f = d.openNextFile(); }
    d.close();
    return n;
  }
}
