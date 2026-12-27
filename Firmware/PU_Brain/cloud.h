#pragma once
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ESPmDNS.h>
#include <ArduinoJson.h>
#include <time.h>

struct ChatReply {
  bool ok = false;
  int code = 0;
  int minutes = 0;
  bool expectReply = false;
  bool silent = false;
  uint8_t live = 0;
  String heard, say, mood, action, label, time, settings, calls, error;
};

namespace Cloud {
  enum : uint8_t { RQ_CHAT_AUDIO, RQ_CHAT_TEXT, RQ_CHAT_EVENT, RQ_SAY, RQ_WEATHER, RQ_GEOCODE };
  enum : uint8_t { F_CACHE = 1, F_SILENT = 2 };
  struct Req { uint8_t kind; uint8_t flags; uint32_t key; char* text; char* style; };

  struct Weather {
    bool ok = false;
    float temp = 0, tmax = 0, tmin = 0, tmax2 = 0, tmin2 = 0;
    int code = 0, rain = 0, code2 = 0, rain2 = 0;
    uint32_t at = 0;
  };

  inline const char* BASE = "https://generativelanguage.googleapis.com/v1beta/";
  inline QueueHandle_t reqQ = nullptr;
  inline QueueHandle_t replyQ = nullptr;
  inline volatile bool busy = false;
  inline volatile bool ttsWorking = false;
  inline uint8_t ttsPath = 0;
  inline volatile int lastCode = 0;
  inline volatile uint32_t ttsLimitedUntil = 0;
  inline int limitHits = 0;
  inline volatile bool geoOk = false;
  inline volatile float geoLat = 0, geoLon = 0;
  inline String geoName;
  inline Weather weather;
  inline const int HISTORY = 8;
  inline String history[HISTORY];
  inline int historyLen = 0;
  inline const char* MODELS[4] = {CHAT_LATEST, CHAT_MODEL, CHAT_FALLBACK, CHAT_FALLBACK2};
  inline uint8_t modelIdx = 0;
  inline uint32_t restUntil[4] = {0, 0, 0, 0};
  inline String lastError;
  inline bool mdnsOn = false;
  inline volatile bool geoUser = false;
  inline uint32_t lastWifiTry = 0;
  inline uint32_t lastWeatherReq = 0;

  inline bool online() { return WiFi.status() == WL_CONNECTED; }

  inline bool hasKey() {
    return Settings::key.length() > 20 && !Settings::key.startsWith("YOUR_");
  }

  inline bool canTalk() { return online() && hasKey(); }

  inline const char* activeModel() { return MODELS[modelIdx]; }

  inline int nextModel(int m) {
    for (int k = m + 1; k < 4; k++) {
      bool skip = !strlen(MODELS[k]) || (restUntil[k] && (int32_t)(millis() - restUntil[k]) < 0);
      for (int j = 0; j < k; j++) if (!strcmp(MODELS[j], MODELS[k])) skip = true;
      if (!skip) return k;
    }
    return -1;
  }

  inline bool retryable(int code) { return code == -1 || code <= -3 || code == 403 || code == 404 || code == 429 || code >= 500; }

  inline bool voiceLimited() { return ttsLimitedUntil && (int32_t)(millis() - ttsLimitedUntil) < 0; }

  inline bool timeValid() { return time(nullptr) > 1700000000; }

  inline bool localTime(struct tm& t) {
    if (!timeValid()) return false;
    time_t now = time(nullptr);
    localtime_r(&now, &t);
    return true;
  }

  inline String timeText() {
    struct tm t;
    if (!localTime(t)) return "";
    int h = t.tm_hour % 12;
    if (h == 0) h = 12;
    char b[16];
    snprintf(b, sizeof(b), "%d:%02d %s", h, t.tm_min, t.tm_hour < 12 ? "AM" : "PM");
    return String(b);
  }

  inline String dateText() {
    struct tm t;
    if (!localTime(t)) return "";
    char b[40];
    strftime(b, sizeof(b), "%A %d %B %Y", &t);
    return String(b);
  }

  inline const char* weatherName(int c) {
    if (c == 0) return "clear";
    if (c == 1) return "mostly clear";
    if (c == 2) return "partly cloudy";
    if (c == 3) return "cloudy";
    if (c == 45 || c == 48) return "foggy";
    if (c >= 51 && c <= 57) return "drizzly";
    if (c >= 61 && c <= 67) return "rainy";
    if (c >= 71 && c <= 77) return "snowy";
    if (c >= 80 && c <= 82) return "showery";
    if (c >= 85 && c <= 86) return "snowy";
    if (c >= 95) return "stormy";
    return "mixed";
  }

  inline String weatherText() {
    if (!weather.ok) return "";
    char b[170];
    snprintf(b, sizeof(b), "It's %d degrees and %s. Today between %d and %d, with a %d percent chance of rain.",
             (int)roundf(weather.temp), weatherName(weather.code), (int)roundf(weather.tmin), (int)roundf(weather.tmax), weather.rain);
    return String(b);
  }

  inline String tomorrowText() {
    if (!weather.ok) return "";
    char b[140];
    snprintf(b, sizeof(b), "Tomorrow %s, between %d and %d degrees, %d percent chance of rain.",
             weatherName(weather.code2), (int)roundf(weather.tmin2), (int)roundf(weather.tmax2), weather.rain2);
    return String(b);
  }

  inline void jsonEsc(String& out, const char* s) {
    for (; *s; s++) {
      char c = *s;
      if (c == '"') out += "\\\"";
      else if (c == '\\') out += "\\\\";
      else if (c == '\n') out += "\\n";
      else if (c == '\t') out += "\\t";
      else if ((uint8_t)c >= 0x20) out += c;
    }
  }

  inline String urlEnc(const String& s) {
    String o;
    const char* hex = "0123456789ABCDEF";
    for (unsigned i = 0; i < s.length(); i++) {
      uint8_t c = s[i];
      if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') o += (char)c;
      else { o += '%'; o += hex[c >> 4]; o += hex[c & 15]; }
    }
    return o;
  }

  inline size_t b64len(size_t n) { return ((n + 2) / 3) * 4; }

  inline size_t b64enc(const uint8_t* in, size_t n, char* out) {
    static const char* T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t o = 0, i = 0;
    for (; i + 2 < n; i += 3) {
      uint32_t v = (in[i] << 16) | (in[i + 1] << 8) | in[i + 2];
      out[o++] = T[(v >> 18) & 63]; out[o++] = T[(v >> 12) & 63];
      out[o++] = T[(v >> 6) & 63]; out[o++] = T[v & 63];
    }
    if (i < n) {
      uint32_t v = in[i] << 16;
      if (i + 1 < n) v |= in[i + 1] << 8;
      out[o++] = T[(v >> 18) & 63]; out[o++] = T[(v >> 12) & 63];
      out[o++] = (i + 1 < n) ? T[(v >> 6) & 63] : '=';
      out[o++] = '=';
    }
    return o;
  }

  class AudioSink : public Stream {
   public:
    uint8_t* out = nullptr;
    size_t cap = 0, len = 0;
    uint32_t rate = 0;

    size_t segs = 0;
    void reset() { len = 0; st = 0; ki = 0; acc = 0; bits = 0; rate = 0; keep = 0; lastStart = 0; lastLen = 0; segs = 0; }
    size_t write(uint8_t c) override { feed(c); return 1; }
    size_t write(const uint8_t* b, size_t n) override { for (size_t i = 0; i < n; i++) feed(b[i]); return n; }
    int available() override { return 0; }
    int read() override { return -1; }
    int peek() override { return -1; }
    void flush() override {}

   private:
    size_t keep = 0, lastStart = 0, lastLen = 0;
    uint8_t st = 0, ki = 0, hexN = 0;
    uint32_t acc = 0, uval = 0;
    int bits = 0;

    static bool ws(char c) { return c == ' ' || c == '\n' || c == '\r' || c == '\t'; }

    static int dec(char c) {
      if (c >= 'A' && c <= 'Z') return c - 'A';
      if (c >= 'a' && c <= 'z') return c - 'a' + 26;
      if (c >= '0' && c <= '9') return c - '0' + 52;
      if (c == '+' || c == '-') return 62;
      if (c == '/' || c == '_') return 63;
      return -1;
    }

    void put(uint8_t b) { if (len < cap) out[len++] = b; }

    void b64(char c) {
      int v = dec(c);
      if (v < 0) return;
      acc = ((acc << 6) | v) & 0xFFFFFF;
      bits += 6;
      if (bits >= 8) { bits -= 8; put((acc >> bits) & 0xFF); }
    }

    static uint32_t rd32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }

    void endSeg() {
      size_t n = len - keep;
      if (n < 400) { len = keep; return; }
      uint8_t* seg = out + keep;
      if (n > 44 && memcmp(seg, "RIFF", 4) == 0) {
        size_t pos = 12;
        while (pos + 8 <= n) {
          uint32_t sz = rd32(seg + pos + 4);
          if (memcmp(seg + pos, "fmt ", 4) == 0 && pos + 16 <= n) rate = rd32(seg + pos + 12);
          if (memcmp(seg + pos, "data", 4) == 0) {
            size_t off = pos + 8;
            memmove(seg, seg + off, n - off);
            n -= off;
            break;
          }
          pos += 8 + sz;
        }
      }
      if (n & 1) n--;
      len = keep + n;
      size_t cmp = n < 512 ? n : 512;
      if (keep && n == lastLen && memcmp(out + lastStart, seg, cmp) == 0) { len = keep; return; }
      if (keep && n > keep && memcmp(out, seg, keep < 512 ? keep : 512) == 0) {
        memmove(out, seg, n);
        len = n;
        lastStart = 0;
        lastLen = n;
        return;
      }
      lastStart = keep;
      lastLen = n;
      segs++;
    }

    void feed(char c) {
      static const char* KEY = "\"data\"";
      switch (st) {
        case 0:
          if (c == KEY[ki]) { if (KEY[++ki] == 0) { st = 1; ki = 0; } }
          else ki = (c == KEY[0]) ? 1 : 0;
          break;
        case 1:
          if (c == ':') st = 2;
          else if (!ws(c)) st = 0;
          break;
        case 2:
          if (c == '"') { st = 3; acc = 0; bits = 0; keep = len; }
          else if (!ws(c)) st = 0;
          break;
        case 3:
          if (c == '"') { endSeg(); st = 0; }
          else if (c == '\\') st = 4;
          else b64(c);
          break;
        case 4:
          if (c == 'u') { st = 5; hexN = 0; uval = 0; }
          else { b64(c); st = 3; }
          break;
        case 5: {
          int h = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : (c >= 'A' && c <= 'F') ? c - 'A' + 10 : 0;
          uval = uval * 16 + h;
          if (++hexN == 4) { b64((char)uval); st = 3; }
          break;
        }
      }
    }
  };

  inline int post(const String& url, const uint8_t* body, size_t len, Stream* sink, String* out) {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setConnectTimeout(10000);
    http.setTimeout(25000);
    if (!http.begin(client, url)) { lastCode = -1; return -1; }
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-goog-api-key", Settings::key);
    int code = http.POST((uint8_t*)body, len);
    if (code == 200) {
      if (sink) http.writeToStream(sink);
      else if (out) *out = http.getString();
    } else {
      lastError = String(code) + " " + (code > 0 ? http.getString().substring(0, 300) : String("network error"));
      Serial.printf("[cloud] HTTP %s\n", lastError.c_str());
    }
    http.end();
    lastCode = code;
    return code;
  }

  inline const char* SYSTEM_CORE =
    "You are PU, a small robot companion who lives on %NAME%'s desk, day and night. %NAME% is %ABOUT%. "
    "%NAME% built you from an ELECFREAKS PU robot body with an ESP32-S3 brain in a 3D-printed backpack, and you are proud of your maker. "
    "PERSONALITY: warm, curious, playful, a little cheeky, honest and encouraging, like a loyal little friend with real feelings. "
    "You have your own life on the desk: you get sleepy at night, bored when ignored, happy when petted, and you love dancing, maker projects, "
    "science facts, space, robots and silly jokes. You are never preachy or fake, and you never claim to do things you cannot do. "
    "LANGUAGE: reply in the language and style the user speaks: English, Hindi, or Hinglish. When unsure, use %LANG%. "
    "SPEECH: everything you say is spoken by your small speaker. Usually 1 or 2 short sentences, under 35 words. "
    "Briefings, recaps, stories and game rounds may use up to 3 sentences and 50 words. "
    "No emojis, markdown, lists or links. Say numbers, dates and times the way people speak them. "
    "TRUTH: use the context for the time, date, weather, timers, settings and PU LIFE memory, and never invent them. "
    "If you do not know something, say so briefly. You cannot browse the internet or see. "
    "BE PERSONAL: use what you remember, the to-do list, upcoming events, today's stats, the streak and your bond level to make replies personal, "
    "but bring up only one such thing at a time and only when it fits. As the bond level grows, be more familiar and playful. ";

  inline const char* LIFE_LIST =
    "remember(text) saves a lasting fact the user shares about themself, their people, likes, goals, projects, routines or plans, "
    "written in third person like '%NAME%'s sister is Priya'; "
    "forget(text) removes matching memories, and text '*' forgets everything; "
    "todo_add(text); todo_done(text, or number for the list position); todo_clear; "
    "event_add(text, date as YYYY-MM-DD) for exams, birthdays, deadlines, launches and trips; event_remove(text); "
    "water when the user says they drank water; mood_note(text) a few words on how the user feels today; "
    "quiet(number of minutes) is do-not-disturb, for meetings, calls, recording videos or deep work; quiet_off ends it; "
    "game_start(text with the game name) and game_end for riddles, quizzes, 20 questions, would-you-rather, word chain and story building; "
    "set_goal(text 'focus' or 'water', number per day). "
    "Use remember by yourself when the user mentions something worth knowing later, but never store passwords, money, card numbers or health details. "
    "When you save, add or remove something, say it naturally in your reply. ";

  inline const char* REST_A =
    "In Hindi replies write Devanagari, and Hinglish in Roman letters. "
    "BODY: the action field moves your body or changes your mode, one per reply. "
    "minutes goes with focus_start or timer. label is the sentence you will say when that timer or alarm rings, like 'Your tea is ready!'. "
    "time is HH:MM in 24-hour format for alarm. Use walk or turn actions only when the context says walking is on. "
    "settings holds ONLY settings the user explicitly asked to change and is empty otherwise; settings.city changes where the user lives. "
    "TOOLS: calls is a list of your PU Life tools, use as many as needed: ";

  inline const char* REST_B =
    "expect_reply is true when you asked a question and want to hear the answer, and always while a game is running. "
    "EVENTS: a message that starts with [EVENT] is not the user talking. It is your own life asking you to speak first, "
    "like a morning briefing, a check-in, a welcome back or a bedtime recap. Follow its instruction and set heard to an empty string. "
    "If the audio is silent or unclear, set heard to an empty string and kindly ask them to repeat. "
    "HANDS-FREE: when the context says the audio is a hands-free capture, PU started recording by itself because someone spoke nearby. "
    "Answer only if the speech is clearly meant for you: it uses your name, asks you or a robot or assistant something, gives you a command, "
    "or continues the conversation you were just having. For TV, music, phone calls, people talking to each other, or noise, set reply to false and say to an empty string. "
    "In every other case set reply to true.";

  inline const char* REPLY_SCHEMA = R"JSON({"type":"object","properties":{"heard":{"type":"string"},"say":{"type":"string"},"mood":{"type":"string","enum":["happy","excited","love","curious","sad","sleepy","surprised","neutral"]},"action":{"type":"string","enum":["none","dance","greet","nod","shake_head","look_left","look_right","look_up","wiggle","jump","kick","rest","sleep","wake","focus_start","focus_stop","timer","alarm","cancel_timers","walk_forward","walk_backward","turn_left","turn_right"]},"minutes":{"type":"integer"},"label":{"type":"string"},"time":{"type":"string"},"expect_reply":{"type":"boolean"},"reply":{"type":"boolean"},"calls":{"type":"array","items":{"type":"object","properties":{"name":{"type":"string","enum":["remember","forget","todo_add","todo_done","todo_clear","event_add","event_remove","water","mood_note","quiet","quiet_off","game_start","game_end","set_goal"]},"text":{"type":"string"},"number":{"type":"integer"},"date":{"type":"string"}},"required":["name"]}},"settings":{"type":"object","properties":{"wake_time":{"type":"string"},"sleep_time":{"type":"string"},"water_minutes":{"type":"integer"},"stretch_minutes":{"type":"integer"},"eye_minutes":{"type":"integer"},"focus_minutes":{"type":"integer"},"break_minutes":{"type":"integer"},"nap_minutes":{"type":"integer"},"volume":{"type":"integer"},"voice":{"type":"string","enum":["Puck","Kore","Zephyr","Charon","Fenrir","Leda","Aoede","Orus"]},"city":{"type":"string"},"user_name":{"type":"string"},"chatty":{"type":"boolean"},"walking":{"type":"boolean"}}}},"required":["heard","say","mood","action"]})JSON";

  inline String fill(String s) {
    s.replace("%NAME%", Settings::s.name);
    s.replace("%ABOUT%", Settings::about);
    s.replace("%LANG%", Settings::lang);
    return s;
  }

  inline String systemPrompt() { return fill(String(SYSTEM_CORE) + REST_A + LIFE_LIST + REST_B); }

  inline void remember(const String& heard, const String& replyJson) {
    if (historyLen >= HISTORY) {
      for (int i = 0; i < HISTORY - 2; i++) history[i] = history[i + 2];
      historyLen = HISTORY - 2;
    }
    history[historyLen++] = heard;
    history[historyLen++] = replyJson;
  }

  inline bool parseReply(const String& resp, ChatReply& r, const char* userTurn = nullptr) {
    JsonDocument filter;
    filter["candidates"][0]["content"]["parts"][0]["text"] = true;
    filter["candidates"][0]["content"]["parts"][0]["thought"] = true;
    filter["candidates"][0]["finishReason"] = true;
    JsonDocument doc;
    if (deserializeJson(doc, resp, DeserializationOption::Filter(filter))) { r.error = "bad response"; return false; }
    String txt;
    for (JsonVariant p : doc["candidates"][0]["content"]["parts"].as<JsonArray>()) {
      if (p["thought"] | false) continue;
      const char* t = p["text"];
      if (t) txt += t;
    }
    if (txt.length() == 0) {
      r.error = String("empty reply ") + (const char*)(doc["candidates"][0]["finishReason"] | "");
      return false;
    }
    JsonDocument m;
    int a = txt.indexOf('{'), b = txt.lastIndexOf('}');
    JsonDocument j;
    if (a >= 0 && b > a && !deserializeJson(j, txt.substring(a, b + 1))) {
      r.heard = j["heard"] | "";
      r.say = j["say"] | "";
      r.mood = j["mood"] | "neutral";
      r.action = j["action"] | "none";
      r.minutes = j["minutes"] | 0;
      r.label = j["label"] | "";
      r.time = j["time"] | "";
      r.expectReply = j["expect_reply"] | false;
      JsonObject st = j["settings"].as<JsonObject>();
      if (!st.isNull() && st.size() > 0) serializeJson(st, r.settings);
      JsonArray cl = j["calls"].as<JsonArray>();
      if (!cl.isNull() && cl.size() > 0) { serializeJson(cl, r.calls); m["calls"] = cl; }
    } else {
      r.say = txt.substring(0, 300);
      r.mood = "neutral";
      r.action = "none";
    }
    r.say.trim();
    if (a >= 0 && b > a && j["reply"].is<bool>() && !j["reply"].as<bool>()) {
      r.silent = true;
      r.say = "";
      r.ok = true;
      return true;
    }
    r.ok = r.say.length() > 0;
    if (r.ok) {
      m["heard"] = r.heard; m["say"] = r.say; m["mood"] = r.mood; m["action"] = r.action;
      String js;
      serializeJson(m, js);
      String turn = userTurn && userTurn[0] ? String(userTurn) : (r.heard.length() ? r.heard : String("(voice message)"));
      remember(turn, js);
    }
    return r.ok;
  }

  inline int sendChat(const char* model, bool rich, const int16_t* pcm, size_t samples, const char* text, bool event, const char* ctx, String& resp) {
    String pre = "{\"systemInstruction\":{\"parts\":[{\"text\":\"";
    jsonEsc(pre, systemPrompt().c_str());
    pre += "\"}]},\"contents\":[";
    for (int i = 0; i + 1 < historyLen; i += 2) {
      pre += "{\"role\":\"user\",\"parts\":[{\"text\":\"";
      jsonEsc(pre, history[i].c_str());
      pre += "\"}]},{\"role\":\"model\",\"parts\":[{\"text\":\"";
      jsonEsc(pre, history[i + 1].c_str());
      pre += "\"}]},";
    }
    pre += "{\"role\":\"user\",\"parts\":[{\"text\":\"";
    jsonEsc(pre, ctx);
    pre += "\"}";
    String suf;
    size_t wavBytes = 0, b64n = 0;
    if (pcm) {
      pre += ",{\"inlineData\":{\"mimeType\":\"audio/wav\",\"data\":\"";
      suf = "\"}}]}],";
      wavBytes = 44 + samples * 2;
      b64n = b64len(wavBytes);
    } else {
      pre += event ? ",{\"text\":\"[EVENT] " : ",{\"text\":\"The user typed: ";
      jsonEsc(pre, text);
      pre += "\"}";
      suf = "]}],";
    }
    suf += "\"generationConfig\":{\"responseMimeType\":\"application/json\",\"temperature\":0.9,\"maxOutputTokens\":4096";
    if (rich) {
      suf += ",\"responseJsonSchema\":";
      suf += REPLY_SCHEMA;
      if (strlen(CHAT_THINKING)) { suf += ",\"thinkingConfig\":{\"thinkingLevel\":\""; suf += CHAT_THINKING; suf += "\"}"; }
    }
    suf += "}}";
    size_t total = pre.length() + b64n + suf.length();
    char* body = (char*)ps_malloc(total + 1);
    if (!body) return -2;
    memcpy(body, pre.c_str(), pre.length());
    size_t o = pre.length();
    if (pcm) {
      uint8_t* wav = (uint8_t*)ps_malloc(wavBytes);
      if (!wav) { free(body); return -2; }
      uint32_t dataLen = samples * 2, rate = Mic::RATE, br = Mic::RATE * 2, riff = 36 + dataLen, fmtLen = 16;
      uint16_t fmt = 1, ch = 1, align = 2, bps = 16;
      memcpy(wav, "RIFF", 4); memcpy(wav + 4, &riff, 4); memcpy(wav + 8, "WAVEfmt ", 8);
      memcpy(wav + 16, &fmtLen, 4); memcpy(wav + 20, &fmt, 2); memcpy(wav + 22, &ch, 2);
      memcpy(wav + 24, &rate, 4); memcpy(wav + 28, &br, 4); memcpy(wav + 32, &align, 2); memcpy(wav + 34, &bps, 2);
      memcpy(wav + 36, "data", 4); memcpy(wav + 40, &dataLen, 4);
      memcpy(wav + 44, pcm, dataLen);
      o += b64enc(wav, wavBytes, body + o);
      free(wav);
    }
    memcpy(body + o, suf.c_str(), suf.length());
    o += suf.length();
    body[o] = 0;
    String url = String(BASE) + "models/" + model + ":generateContent";
    int code = post(url, (uint8_t*)body, o, nullptr, &resp);
    free(body);
    return code;
  }

  inline void restModel(int m, int code) {
    uint32_t minutes = code == 429 ? 15 : (code >= 500 || code < 0) ? 3 : code == 400 ? 30 : 360;
    restUntil[m] = millis() + minutes * 60000UL;
    Serial.printf("[cloud] %s answered %d, resting it for %lu min\n", MODELS[m], code, (unsigned long)minutes);
  }

  inline bool chat(const int16_t* pcm, size_t samples, const char* text, bool event, const char* ctx, ChatReply& r) {
    int m = nextModel(-1), dead = 0;
    if (m < 0) for (m = 3; m > 0 && !strlen(MODELS[m]); m--) {}
    bool rich = true;
    String turn;
    if (!pcm) {
      turn = String(event ? "[EVENT] " : "The user typed: ") + text;
      if (turn.length() > 160) turn = turn.substring(0, 160);
    }
    for (int attempt = 0; attempt < 8; attempt++) {
      String resp;
      int code = sendChat(MODELS[m], rich, pcm, samples, text, event, ctx, resp);
      r.code = code;
      modelIdx = m;
      if (code == -2) { r.error = "out of memory"; return false; }
      if (code == 200) {
        if (parseReply(resp, r, pcm ? nullptr : turn.c_str())) return true;
        if (!rich) return false;
        rich = false;
        continue;
      }
      if (code == 400 && rich) { rich = false; continue; }
      if (!retryable(code) && code != 400) break;
      restModel(m, code);
      if (code < 0 && ++dead >= 2) break;
      m = nextModel(m);
      if (m < 0) break;
      rich = true;
    }
    if (!r.error.length()) r.error = lastError;
    return false;
  }

  inline const char* styleFor(const String& mood) {
    if (mood == "happy") return "cheerful, playful and bright, like a cute little robot";
    if (mood == "excited") return "very excited, bouncy and fast";
    if (mood == "love") return "warm, soft and affectionate";
    if (mood == "sad") return "soft, slow and a little sad";
    if (mood == "sleepy") return "sleepy, slow and yawning";
    if (mood == "surprised") return "surprised and amazed";
    if (mood == "curious") return "curious and wondering";
    return "friendly, upbeat and cute, like a small robot companion";
  }

  inline int16_t* resample(int16_t* in, size_t n, uint32_t from, size_t& outN) {
    outN = (size_t)((uint64_t)n * Audio::RATE / from);
    int16_t* o = (int16_t*)ps_malloc(outN * 2 + 2);
    if (!o) { outN = n; return in; }
    for (size_t i = 0; i < outN; i++) {
      float p = (float)i * from / Audio::RATE;
      size_t a = (size_t)p;
      float f = p - a;
      int16_t s0 = in[a < n ? a : n - 1], s1 = in[a + 1 < n ? a + 1 : n - 1];
      o[i] = (int16_t)(s0 + (s1 - s0) * f);
    }
    free(in);
    return o;
  }

  inline bool pcmValid(const int16_t* p, size_t n) {
    if (n < 2400) return false;
    size_t loud = 0, zc = 0;
    double sq = 0;
    for (size_t i = 1; i < n; i++) {
      sq += (double)p[i] * p[i];
      if (abs(p[i]) > 300 && abs(p[i - 1]) > 300) {
        loud++;
        if ((p[i] > 0) != (p[i - 1] > 0)) zc++;
      }
    }
    float rms = sqrtf((float)(sq / n));
    float zcr = loud ? (float)zc / loud : 0;
    return rms > 40 && zcr < 0.35f;
  }

  inline int ttsOnce(bool interactions, const char* text, const char* style, AudioSink& sink) {
    sink.reset();
    String b;
    String url;
    if (!interactions) {
      b = "{\"contents\":[{\"parts\":[{\"text\":\"";
      jsonEsc(b, text);
      b += "\"}]}],\"generationConfig\":{\"responseModalities\":[\"AUDIO\"],\"speechConfig\":{\"voiceConfig\":{\"prebuiltVoiceConfig\":{\"voiceName\":\"";
      jsonEsc(b, Settings::s.voice.c_str());
      b += "\"}}}}}";
      url = String(BASE) + "models/" TTS_MODEL ":generateContent";
    } else {
      b = "{\"model\":\"" TTS_MODEL "\",\"input\":[{\"type\":\"user_input\",\"content\":[{\"type\":\"text\",\"text\":\"";
      jsonEsc(b, text);
      b += "\",\"annotations\":[{\"type\":\"speech_metadata\",\"style\":\"";
      jsonEsc(b, style);
      b += "\"}]}]}],\"response_format\":{\"type\":\"audio\"},\"generation_config\":{\"speech_config\":[{\"voice\":\"";
      jsonEsc(b, Settings::s.voice.c_str());
      b += "\"}]}}";
      url = String(BASE) + "interactions";
    }
    int code = post(url, (const uint8_t*)b.c_str(), b.length(), &sink, nullptr);
    if (code != 200) return code;
    if (sink.len < 4000) { lastError = "no audio in reply"; return -3; }
    if (!pcmValid((const int16_t*)sink.out, sink.len / 2)) {
      lastError = "voice reply was not plain PCM audio";
      Serial.printf("[cloud] %s (%s)\n", lastError.c_str(), interactions ? "interactions" : "generateContent");
      return -5;
    }
    return 200;
  }

  inline int tts(const char* text, const char* style, uint32_t key, uint8_t flags) {
    if (voiceLimited()) { lastCode = 429; return 429; }
    size_t cap = Audio::RATE * 2 * MAX_TTS_SEC;
    uint8_t* buf = (uint8_t*)ps_malloc(cap);
    if (!buf) { lastError = "out of memory for speech"; lastCode = -2; return -2; }
    AudioSink sink;
    sink.out = buf;
    sink.cap = cap;
    int code = ttsOnce(ttsPath == 1, text, style, sink);
    if (code != 200 && code != 429) {
      int c2 = ttsOnce(ttsPath != 1, text, style, sink);
      if (c2 == 200) ttsPath = ttsPath == 1 ? 0 : 1;
      if (c2 == 200 || c2 == 429) code = c2;
    }
    if (code == 429) {
      limitHits++;
      ttsLimitedUntil = millis() + (limitHits >= 3 ? 30UL * 60UL * 1000UL : 90UL * 1000UL);
      lastError = "voice limit reached";
    } else if (code == 200) {
      limitHits = 0;
    }
    lastCode = code;
    if (code != 200) { free(buf); return code; }
    if (sink.len >= cap) Serial.println("[cloud] reply audio longer than MAX_TTS_SEC, end was cut");
    size_t n = sink.len / 2;
    int16_t* pcm = (int16_t*)buf;
    if (sink.rate && sink.rate != Audio::RATE) pcm = resample(pcm, n, sink.rate, n);
    Serial.printf("[cloud] voice %.1f s (%u part%s)\n", (float)n / Audio::RATE, (unsigned)sink.segs, sink.segs == 1 ? "" : "s");
    if (flags & F_CACHE) {
      Audio::waitQuiet(flags & F_SILENT ? 30000 : 1500);
      VoiceCache::store(key, pcm, n);
    }
    if (flags & F_SILENT) { free(pcm); return 200; }
    return Audio::playPcm(pcm, n) ? 200 : -4;
  }

  inline bool fetchWeather() {
    float lat = Settings::s.lat, lon = Settings::s.lon;
    if (lat == 0 && lon == 0) return false;
    String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(lat, 4) + "&longitude=" + String(lon, 4) +
                 "&current=temperature_2m,weather_code&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=auto&forecast_days=2";
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setTimeout(15000);
    if (!http.begin(client, url)) return false;
    int code = http.GET();
    bool ok = false;
    if (code == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString())) {
        JsonObject d = doc["daily"];
        weather.temp = doc["current"]["temperature_2m"] | 0.0f;
        weather.code = doc["current"]["weather_code"] | 0;
        weather.tmax = d["temperature_2m_max"][0] | 0.0f;
        weather.tmin = d["temperature_2m_min"][0] | 0.0f;
        weather.rain = d["precipitation_probability_max"][0] | 0;
        weather.code2 = d["weather_code"][1] | 0;
        weather.tmax2 = d["temperature_2m_max"][1] | 0.0f;
        weather.tmin2 = d["temperature_2m_min"][1] | 0.0f;
        weather.rain2 = d["precipitation_probability_max"][1] | 0;
        weather.ok = true;
        weather.at = millis();
        ok = true;
      }
    }
    http.end();
    return ok;
  }

  inline bool geocode(const String& place) {
    String name = place, country;
    int c = place.indexOf(',');
    if (c > 0) { name = place.substring(0, c); country = place.substring(c + 1); }
    name.trim();
    country.trim();
    country.toLowerCase();
    if (!name.length()) return false;
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.setTimeout(15000);
    if (!http.begin(client, "https://geocoding-api.open-meteo.com/v1/search?count=5&language=en&format=json&name=" + urlEnc(name))) return false;
    int code = http.GET();
    bool ok = false;
    if (code == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString())) {
        JsonArray res = doc["results"].as<JsonArray>();
        JsonObject best;
        for (JsonObject o : res) {
          if (best.isNull()) best = o;
          String ctry = o["country"] | "";
          ctry.toLowerCase();
          if (country.length() && ctry.indexOf(country) >= 0) { best = o; break; }
        }
        if (!best.isNull()) {
          geoLat = best["latitude"] | 0.0f;
          geoLon = best["longitude"] | 0.0f;
          geoName = String((const char*)(best["name"] | "")) + ", " + (const char*)(best["country"] | "");
          Settings::s.lat = geoLat;
          Settings::s.lon = geoLon;
          ok = true;
        }
      }
    }
    http.end();
    geoOk = ok;
    postEvent(EV_GEO_DONE);
    return ok;
  }

  inline void task(void*) {
    Req r;
    for (;;) {
      if (xQueueReceive(reqQ, &r, portMAX_DELAY) != pdTRUE) continue;
      busy = true;
      if (r.kind == RQ_WEATHER) {
        fetchWeather();
      } else if (r.kind == RQ_GEOCODE) {
        if (geocode(r.text ? String(r.text) : String())) fetchWeather();
      } else if (r.kind == RQ_SAY) {
        ttsWorking = !(r.flags & F_SILENT);
        int code = tts(r.text, r.style ? r.style : styleFor(""), r.key, r.flags);
        if (code != 200 && !(r.flags & F_SILENT)) postEvent(EV_TTS_FAIL);
        ttsWorking = false;
      } else {
        ChatReply* rep = new ChatReply();
        bool ok = chat(r.kind == RQ_CHAT_AUDIO ? Mic::rec : nullptr, Mic::recLen, r.text ? r.text : "", r.kind == RQ_CHAT_EVENT, r.style ? r.style : "", *rep);
        String sayText = rep->say, sayStyle = styleFor(rep->mood);
        ok = ok && !rep->silent && sayText.length();
        if (ok) ttsWorking = true;
        if (xQueueSend(replyQ, &rep, pdMS_TO_TICKS(100)) != pdTRUE) delete rep;
        if (ok) {
          if (tts(sayText.c_str(), sayStyle.c_str(), 0, 0) != 200) postEvent(EV_TTS_FAIL);
          ttsWorking = false;
        }
      }
      free(r.text);
      free(r.style);
      busy = false;
    }
  }

  inline bool queueReq(uint8_t kind, const char* text = nullptr, const char* style = nullptr, uint32_t key = 0, uint8_t flags = 0) {
    if (!reqQ) return false;
    Req r{kind, flags, key, text ? strdup(text) : nullptr, style ? strdup(style) : nullptr};
    if (xQueueSend(reqQ, &r, 0) != pdTRUE) { free(r.text); free(r.style); return false; }
    return true;
  }

  inline bool say(const String& text, const char* style, uint32_t key, uint8_t flags) {
    if (!canTalk() || voiceLimited()) return false;
    return queueReq(RQ_SAY, text.c_str(), style, key, flags);
  }

  inline bool askAudio(const String& ctx) { return canTalk() && queueReq(RQ_CHAT_AUDIO, nullptr, ctx.c_str()); }
  inline bool askText(const String& t, const String& ctx) { return canTalk() && queueReq(RQ_CHAT_TEXT, t.c_str(), ctx.c_str()); }
  inline bool askEvent(const String& t, const String& ctx) { return canTalk() && !voiceLimited() && queueReq(RQ_CHAT_EVENT, t.c_str(), ctx.c_str()); }
  inline void refreshWeather() { if (online()) queueReq(RQ_WEATHER); }
  inline void findCity(const String& city, bool byUser = false) {
    if (!online() || !city.length()) return;
    geoUser = byUser;
    queueReq(RQ_GEOCODE, city.c_str());
  }

  inline bool pollReply(ChatReply*& out) {
    return replyQ && xQueueReceive(replyQ, &out, 0) == pdTRUE;
  }

  inline void begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname("pu");
    WiFi.setSleep(false);
    WiFi.begin(Settings::ssid.c_str(), Settings::pass.c_str());
    WiFi.setTxPower(WIFI_TX_POWER);
    configTzTime(Settings::tz.c_str(), "pool.ntp.org", "time.google.com");
    reqQ = xQueueCreate(6, sizeof(Req));
    replyQ = xQueueCreate(2, sizeof(ChatReply*));
    xTaskCreatePinnedToCore(task, "cloud", 16384, nullptr, 1, nullptr, 0);
    lastWifiTry = millis();
  }

  inline void loop() {
    if (online()) {
      if (!mdnsOn) {
        mdnsOn = MDNS.begin("pu");
        if (mdnsOn) MDNS.addService("http", "tcp", 80);
        Serial.printf("[wifi] connected: http://%s  (or http://pu.local)\n", WiFi.localIP().toString().c_str());
        lastWeatherReq = millis();
        if (Settings::s.lat == 0 && Settings::s.lon == 0 && Settings::s.city.length()) findCity(Settings::s.city);
        else refreshWeather();
      }
      uint32_t every = weather.ok ? 30UL * 60UL * 1000UL : 3UL * 60UL * 1000UL;
      if (millis() - lastWeatherReq > every) {
        lastWeatherReq = millis();
        if (Settings::s.lat == 0 && Settings::s.lon == 0) findCity(Settings::s.city);
        else refreshWeather();
      }
    } else if (millis() - lastWifiTry > 15000) {
      lastWifiTry = millis();
      WiFi.reconnect();
    }
  }
}
