#pragma once
#include <Preferences.h>

struct PuSettings {
  uint8_t wakeH, wakeM, sleepH, sleepM, volume, chatty, allowWalk;
  uint16_t waterMin, stretchMin, eyesMin, focusMin, breakMin, napMin;
  float lat, lon;
  String name, voice, city;
};

namespace Settings {
  inline PuSettings s;
  inline Preferences prefs;
  inline volatile bool dirty = false;
  inline volatile uint32_t dirtyAt = 0;
  inline String ssid, pass, key, about, lang, tz;

  inline String detail(const char* name, const char* fromConfig) {
    bool blank = strncmp(WIFI_SSID, "YOUR_", 5) == 0;
    return blank ? prefs.getString(name, fromConfig) : String(fromConfig);
  }

  inline void load() {
    prefs.begin("pu", false);
    ssid = detail("ssid", WIFI_SSID);
    pass = detail("pass", WIFI_PASSWORD);
    key = detail("key", GEMINI_API_KEY);
    about = detail("about", OWNER_ABOUT);
    lang = detail("lang", PU_LANGUAGE);
    tz = detail("tz", TIMEZONE);
    s.wakeH = prefs.getUChar("wakeH", DEF_WAKE_H);
    s.wakeM = prefs.getUChar("wakeM", DEF_WAKE_M);
    s.sleepH = prefs.getUChar("sleepH", DEF_SLEEP_H);
    s.sleepM = prefs.getUChar("sleepM", DEF_SLEEP_M);
    s.volume = prefs.getUChar("volume", DEF_VOLUME);
    s.chatty = prefs.getUChar("chatty", DEF_CHATTY);
    s.allowWalk = prefs.getUChar("walk", DEF_ALLOW_WALK);
    s.waterMin = prefs.getUShort("water", DEF_WATER_MIN);
    s.stretchMin = prefs.getUShort("stretch", DEF_STRETCH_MIN);
    s.eyesMin = prefs.getUShort("eyes", DEF_EYES_MIN);
    s.focusMin = prefs.getUShort("focus", DEF_FOCUS_MIN);
    s.breakMin = prefs.getUShort("break", DEF_BREAK_MIN);
    s.napMin = prefs.getUShort("nap", DEF_NAP_MIN);
    s.lat = prefs.getFloat("lat", 0);
    s.lon = prefs.getFloat("lon", 0);
    s.name = prefs.getString("name", OWNER_NAME);
    s.voice = prefs.getString("voice", TTS_VOICE);
    s.city = prefs.getString("city", HOME_CITY);
  }

  inline void changed() {
    if (!dirty) dirtyAt = millis();
    dirty = true;
  }

  inline void save() {
    dirty = false;
    prefs.putUChar("wakeH", s.wakeH);
    prefs.putUChar("wakeM", s.wakeM);
    prefs.putUChar("sleepH", s.sleepH);
    prefs.putUChar("sleepM", s.sleepM);
    prefs.putUChar("volume", s.volume);
    prefs.putUChar("chatty", s.chatty);
    prefs.putUChar("walk", s.allowWalk);
    prefs.putUShort("water", s.waterMin);
    prefs.putUShort("stretch", s.stretchMin);
    prefs.putUShort("eyes", s.eyesMin);
    prefs.putUShort("focus", s.focusMin);
    prefs.putUShort("break", s.breakMin);
    prefs.putUShort("nap", s.napMin);
    prefs.putFloat("lat", s.lat);
    prefs.putFloat("lon", s.lon);
    prefs.putString("name", s.name);
    prefs.putString("voice", s.voice);
    prefs.putString("city", s.city);
  }

  inline bool parseHM(const String& v, uint8_t& h, uint8_t& m) {
    int c = v.indexOf(':');
    if (c < 1) return false;
    long hh = v.substring(0, c).toInt(), mm = v.substring(c + 1).toInt();
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) return false;
    h = hh;
    m = mm;
    return true;
  }

  inline String hm(uint8_t h, uint8_t m) {
    char b[8];
    snprintf(b, sizeof(b), "%02d:%02d", h % 24, m % 60);
    return String(b);
  }

  inline String summary() {
    String t = "wake " + hm(s.wakeH, s.wakeM) + ", sleep " + hm(s.sleepH, s.sleepM);
    t += ", water every " + (s.waterMin ? String(s.waterMin) + " min" : String("off"));
    t += ", stretch every " + (s.stretchMin ? String(s.stretchMin) + " min" : String("off"));
    t += ", eye breaks " + (s.eyesMin ? String("every ") + String(s.eyesMin) + " min" : String("off"));
    t += ", focus " + String(s.focusMin) + " min, break " + String(s.breakMin) + " min, nap after " + String(s.napMin) + " min alone";
    t += ", volume " + String(s.volume) + ", voice " + s.voice + ", city " + (s.city.length() ? s.city : String("not set"));
    t += ", chatty greetings " + String(s.chatty ? "on" : "off") + ", walking " + String(s.allowWalk ? "on" : "off");
    return t;
  }
}
