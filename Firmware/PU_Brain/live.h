#pragma once
#include <esp_random.h>

namespace Live {
  enum : uint8_t { OFF, CONNECTING, READY };
  enum : uint8_t { C_OPEN, C_TEXT, C_END_AUDIO, C_CLOSE };
  struct Cmd { uint8_t kind; char* text; };

  inline const char* HOST = "generativelanguage.googleapis.com";
  inline const char* PATH = "/ws/google.ai.generativelanguage.v1beta.GenerativeService.BidiGenerateContent?key=";
  inline QueueHandle_t cmdQ = nullptr;
  inline QueueHandle_t outQ = nullptr;
  inline volatile uint8_t st = OFF;
  inline volatile bool talking = false;
  inline volatile bool drop = false;
  inline volatile uint32_t downUntil = 0;
  inline volatile uint32_t lastAct = 0;
  inline volatile int lastCode = 0;
  inline String lastError;
  inline WiFiClientSecure* cli = nullptr;
  inline char* rx = nullptr;
  inline char* tx = nullptr;
  inline char* pay = nullptr;
  inline int16_t* abuf = nullptr;
  inline size_t rxCap = 0, rxLen = 0, txCap = 0, payCap = 0;
  inline String ctx, pendingText, heard, said;
  inline bool lite = false, retried = false, goAway = false;
  inline uint32_t connectAt = 0, lastMsg = 0;
  inline bool toolTurn = false, lastHadTool = false, skipTurn = false, userSince = false, endPending = false;
  inline uint32_t lastSpokeEnd = 0, skipped = 0;
  inline String prevSay;
  inline uint32_t prevAt = 0, holdAt = 0, toolHash = 0, toolAt = 0;
  inline bool holding = false, holdIn = false, afterTool = false, muteRest = false;
  inline size_t segAt = 0;
  inline String owed;
  inline uint32_t owedAt = 0;
  inline bool schedOk = true;
  inline uint8_t carry = 0;
  inline bool half = false;
  inline uint8_t fails = 0;
  inline uint16_t turns = 0;

  inline const char* LIVE_A =
    "VOICE: you are in a live voice conversation through your speaker and microphone. Talk like a real friend: natural, warm and expressive, "
    "with feeling in your voice, and keep it short. The user can interrupt you at any time. "
    "BODY AND TOOLS: use the act tool to show feelings and move. Give it a mood on most replies, and an action when it fits or when the user asks for "
    "a movement, a timer (minutes and label), an alarm (time as HH:MM 24-hour and label), focus_start (minutes), sleep or a dance. "
    "label is the sentence you will say when that timer or alarm rings, like 'Your tea is ready!'. Use walk or turn actions only when the context says walking is on. "
    "Use the life tool for your PU Life memory, one call per item: ";
  inline const char* LIVE_B =
    "Use the settings tool only for settings the user explicitly asks to change; city changes where the user lives. "
    "Never read out tool names or arguments: just talk naturally while you act. "
    "Say every answer only once: after using a tool never repeat, rephrase or restart what you already said, and never answer an older question again. "
    "EVENTS: a text message that starts with [EVENT] is not the user talking. It is your own life asking you to speak first, "
    "like a morning briefing, a check-in, a welcome back or a bedtime recap. Follow its instruction. "
    "A text message that starts with 'The user typed:' is the user typing to you. "
    "LISTENING: your microphone hears everything near the desk. Answer only speech that is clearly meant for you: it says your name PU, "
    "asks you or an assistant something, gives you a command, or continues your conversation. Stay completely silent for TV, music, videos, "
    "phone calls, people talking to each other, or noise. If speech meant for you is unclear, kindly ask them to repeat.";

  inline const char* TOOLS = R"JSON([{"name":"act",%B%"description":"Move your body, show a feeling or change mode.","parameters":{"type":"OBJECT","properties":{"mood":{"type":"STRING","enum":["happy","excited","love","curious","sad","sleepy","surprised","neutral"]},"action":{"type":"STRING","enum":["none","dance","greet","nod","shake_head","look_left","look_right","look_up","wiggle","jump","kick","rest","sleep","wake","focus_start","focus_stop","timer","alarm","cancel_timers","walk_forward","walk_backward","turn_left","turn_right"]},"minutes":{"type":"INTEGER"},"label":{"type":"STRING"},"time":{"type":"STRING"}}}},{"name":"life",%B%"description":"PU Life memory, to-dos, events, water, mood notes, quiet mode, games and goals.","parameters":{"type":"OBJECT","properties":{"name":{"type":"STRING","enum":["remember","forget","todo_add","todo_done","todo_clear","event_add","event_remove","water","mood_note","quiet","quiet_off","game_start","game_end","set_goal"]},"text":{"type":"STRING"},"number":{"type":"INTEGER"},"date":{"type":"STRING"}},"required":["name"]}},{"name":"settings",%B%"description":"Change PU settings the user explicitly asked to change.","parameters":{"type":"OBJECT","properties":{"wake_time":{"type":"STRING"},"sleep_time":{"type":"STRING"},"water_minutes":{"type":"INTEGER"},"stretch_minutes":{"type":"INTEGER"},"eye_minutes":{"type":"INTEGER"},"focus_minutes":{"type":"INTEGER"},"break_minutes":{"type":"INTEGER"},"nap_minutes":{"type":"INTEGER"},"volume":{"type":"INTEGER"},"voice":{"type":"STRING","enum":["Puck","Kore","Zephyr","Charon","Fenrir","Leda","Aoede","Orus"]},"city":{"type":"STRING"},"user_name":{"type":"STRING"},"chatty":{"type":"BOOLEAN"},"walking":{"type":"BOOLEAN"}}}}])JSON";

  inline bool hardError() { return lastCode == 400 || lastCode == 401 || lastCode == 403 || lastCode == 404 || lastCode == 429; }

  inline bool usable() {
    if (!LIVE_VOICE || !cmdQ || !Cloud::canTalk()) return false;
    if (!downUntil || (int32_t)(millis() - downUntil) >= 0) return true;
    return !hardError() && Cloud::voiceLimited();
  }

  inline bool active() { return st != OFF; }

  inline bool grow(char*& b, size_t& cap, size_t need) {
    if (need <= cap) return true;
    size_t nc = max(need, max(cap * 2, (size_t)4096));
    char* nb = (char*)ps_malloc(nc);
    if (!nb) return false;
    if (b) { memcpy(nb, b, cap); free(b); }
    b = nb;
    cap = nc;
    return true;
  }

  inline bool wr(const uint8_t* p, size_t n) {
    size_t o = 0;
    uint32_t t0 = millis();
    while (o < n) {
      if (!cli || !cli->connected()) return false;
      size_t w = cli->write(p + o, n - o);
      if (w == 0) {
        if (millis() - t0 > 5000) return false;
        vTaskDelay(1);
        continue;
      }
      o += w;
    }
    return true;
  }

  inline bool rd(uint8_t* p, size_t n, uint32_t ms) {
    size_t o = 0;
    uint32_t t0 = millis();
    while (o < n) {
      int a = cli ? cli->available() : 0;
      if (a > 0) {
        int r = cli->read(p + o, min((size_t)a, n - o));
        if (r > 0) { o += r; continue; }
      }
      if (!cli || !cli->connected() || millis() - t0 > ms) return false;
      vTaskDelay(1);
    }
    return true;
  }

  inline bool sendFrame(uint8_t op, const uint8_t* p, size_t n) {
    size_t hl = 2 + (n < 126 ? 0 : n < 65536 ? 2 : 8) + 4;
    if (!grow(tx, txCap, hl + n)) return false;
    uint8_t* f = (uint8_t*)tx;
    size_t i = 0;
    f[i++] = 0x80 | op;
    if (n < 126) f[i++] = 0x80 | n;
    else if (n < 65536) { f[i++] = 0x80 | 126; f[i++] = n >> 8; f[i++] = n & 255; }
    else { f[i++] = 0x80 | 127; for (int k = 7; k >= 0; k--) f[i++] = k >= 4 ? 0 : (uint8_t)((uint32_t)n >> (8 * k)); }
    uint32_t mk = esp_random();
    uint8_t* m = f + i;
    memcpy(m, &mk, 4);
    i += 4;
    for (size_t k = 0; k < n; k++) f[i + k] = p[k] ^ m[k & 3];
    return wr(f, i + n);
  }

  inline bool sendText(const String& s) { return sendFrame(1, (const uint8_t*)s.c_str(), s.length()); }

  inline bool sendAudio(const int16_t* pcm, size_t n) {
    static const char* A = "{\"realtimeInput\":{\"audio\":{\"mimeType\":\"audio/pcm;rate=16000\",\"data\":\"";
    size_t al = strlen(A);
    if (!grow(pay, payCap, al + Cloud::b64len(n * 2) + 8)) return false;
    memcpy(pay, A, al);
    size_t o = al + Cloud::b64enc((const uint8_t*)pcm, n * 2, pay + al);
    memcpy(pay + o, "\"}}}", 4);
    return sendFrame(1, (const uint8_t*)pay, o + 4);
  }

  inline bool sendUserText(const String& t) {
    userSince = true;
    String s = "{\"realtimeInput\":{\"text\":\"";
    Cloud::jsonEsc(s, t.c_str());
    s += "\"}}";
    return sendText(s);
  }

  inline String prompt() {
    String s = Cloud::fill(String(Cloud::SYSTEM_CORE) + LIVE_A + Cloud::LIFE_LIST + LIVE_B);
    return s + " " + ctx;
  }

  inline String withHistory(const String& context) {
    String s = context;
    if (!Cloud::historyLen || Cloud::busy) return s;
    s += " Earlier conversation, already answered, for context only, never answer it again:";
    for (int i = 0; i + 1 < Cloud::historyLen; i += 2) s += " User: " + Cloud::history[i] + " You: " + Cloud::history[i + 1];
    return s;
  }

  inline String setupJson() {
    String s = "{\"setup\":{\"model\":\"models/" LIVE_MODEL "\",\"generationConfig\":{\"responseModalities\":[\"AUDIO\"],";
    s += "\"speechConfig\":{\"voiceConfig\":{\"prebuiltVoiceConfig\":{\"voiceName\":\"";
    Cloud::jsonEsc(s, Settings::s.voice.c_str());
    s += "\"}}}},\"systemInstruction\":{\"parts\":[{\"text\":\"";
    Cloud::jsonEsc(s, prompt().c_str());
    s += "\"}]},\"tools\":[{\"functionDeclarations\":";
    String t = TOOLS;
    t.replace("%B%", lite ? "" : "\"behavior\":\"NON_BLOCKING\",");
    s += t;
    s += "}],\"realtimeInputConfig\":{\"automaticActivityDetection\":{\"prefixPaddingMs\":120,\"silenceDurationMs\":650}},"
         "\"inputAudioTranscription\":{},\"outputAudioTranscription\":{},\"contextWindowCompression\":{\"slidingWindow\":{}}";
    if (!lite) s += ",\"proactivity\":{\"proactiveAudio\":true}";
    s += "}}";
    return s;
  }

  inline void payTools(const char* when) {
    if (!owed.length()) return;
    String m = "{\"toolResponse\":{\"functionResponses\":[" + owed + "]}}";
    String mode;
    if (!lite && schedOk) {
      mode = ",\"scheduling\":\"";
      mode += when;
      mode += "\"";
    }
    m.replace("%S%", mode);
    owed = "";
    sendText(m);
  }

  inline void dropHeld() {
    Audio::sring.held = 0;
    holding = holdIn = afterTool = false;
  }

  inline void closeLink() {
    dropHeld();
    owed = "";
    muteRest = false;
    if (cli) { cli->stop(); delete cli; cli = nullptr; }
    st = OFF;
    if (talking) Audio::streamEnd();
    talking = false;
    drop = false;
    toolTurn = false;
    skipTurn = false;
    heard = "";
    said = "";
    rxLen = 0;
  }

  inline bool fail(int code, const String& why) {
    closeLink();
    lastCode = code;
    lastError = String(code) + " " + why;
    pendingText = "";
    endPending = false;
    static const uint16_t backoff[] = {15, 30, 60, 60};
    uint32_t secs = (code == 400 || code == 401 || code == 403 || code == 404) ? 1800 : code == 429 ? 180 : backoff[min(fails, (uint8_t)3)];
    if (fails < 10) fails++;
    downUntil = millis() + secs * 1000UL;
    Serial.printf("[live] %s, using normal voice chat for %lu s\n", lastError.c_str(), (unsigned long)secs);
    postEvent(EV_LIVE_FAIL);
    return false;
  }

  inline int handshake() {
    uint8_t r[16];
    for (int i = 0; i < 16; i++) r[i] = esp_random() & 255;
    char kb[28];
    kb[Cloud::b64enc(r, 16, kb)] = 0;
    String req = String("GET ") + PATH + GEMINI_API_KEY + " HTTP/1.1\r\nHost: " + HOST +
                 "\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: " + kb + "\r\nSec-WebSocket-Version: 13\r\n\r\n";
    if (!wr((const uint8_t*)req.c_str(), req.length())) return -1;
    String head;
    uint8_t c;
    while (head.length() < 4096) {
      if (!rd(&c, 1, 8000)) return -11;
      head += (char)c;
      if (head.endsWith("\r\n\r\n")) break;
    }
    int sp = head.indexOf(' ');
    int code = sp > 0 ? head.substring(sp + 1, sp + 4).toInt() : -1;
    if (code != 101) {
      String body;
      while (body.length() < 300 && rd(&c, 1, 300)) body += (char)c;
      lastError = body;
    }
    return code;
  }

  inline bool connect() {
    closeLink();
    cli = new WiFiClientSecure();
    cli->setInsecure();
    connectAt = millis();
    if (!cli->connect(HOST, 443, 8000)) return fail(-1, "could not reach Gemini Live");
    int code = handshake();
    if (code != 101) return fail(code, "Live refused: " + lastError.substring(0, 200));
    st = CONNECTING;
    if (!sendText(setupJson())) return fail(-1, "could not send setup");
    return true;
  }

  inline void setupFailed(int code, const String& why) {
    if (!lite && !retried && (code == 1007 || code == 1008)) {
      retried = true;
      lite = true;
      Serial.printf("[live] setup refused (%d %s), retrying with basic setup\n", code, why.c_str());
      connect();
      return;
    }
    fail(code, why);
  }

  inline void closeGraceful(const char* why) {
    if (cli && st != OFF) {
      uint8_t p[2] = {0x03, 0xE8};
      sendFrame(8, p, 2);
    }
    closeLink();
    Serial.printf("[live] session closed (%s)\n", why);
    postEvent(EV_LIVE_END);
  }

  inline void onClose(int code, const String& reason) {
    if (reason.indexOf("scheduling") >= 0) schedOk = false;
    if (st == CONNECTING) { setupFailed(code, reason); return; }
    closeLink();
    Serial.printf("[live] session ended by server (%d %s)\n", code, reason.c_str());
    postEvent(EV_LIVE_END);
  }

  inline int dec(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    return -1;
  }

  inline int words(const String& s, uint32_t* w, int cap) {
    int n = 0;
    uint32_t h = 0;
    size_t len = s.length();
    for (size_t i = 0; i <= len && n < cap; i++) {
      uint8_t c = i < len ? (uint8_t)s[i] : 0;
      if (c == '<') { int e = s.indexOf('>', i); if (e > 0) { i = e; c = ' '; } }
      if (c == 0xE0 && i + 2 < len && (uint8_t)s[i + 1] == 0xA5 && ((uint8_t)s[i + 2] | 1) == 0xA5) { i += 2; c = ' '; }
      if (c == '\'') continue;
      if (isalnum(c) || c >= 0x80) {
        if (!h) h = 2166136261u;
        h = (h ^ (uint8_t)(c < 0x80 ? tolower(c) : c)) * 16777619u;
      } else if (h) {
        w[n++] = h;
        h = 0;
      }
    }
    return n;
  }

  inline bool sameSpeech(const uint32_t* s, int ns, const String& ref, bool strict) {
    uint32_t r[96];
    int nr = words(ref, r, 96), hit = 0, pair = 0;
    if (!ns || !nr) return false;
    for (int i = 0; i < ns; i++) {
      bool a = false, b = false;
      for (int k = 0; k < nr; k++) {
        if (r[k] != s[i]) continue;
        a = true;
        if (i + 1 < ns && k + 1 < nr && r[k + 1] == s[i + 1]) b = true;
      }
      hit += a;
      pair += b;
    }
    return strict ? hit * 100 >= ns * 80 && pair * 100 >= (ns - 1) * 60 : hit * 100 >= ns * 70;
  }

  inline void release() {
    bool fresh = !talking;
    holding = holdIn = false;
    if (fresh) {
      talking = true;
      Audio::streamStart();
    }
    Audio::sring.commit();
    if (fresh) postEvent(EV_LIVE_SPEAK);
  }

  inline void resolveHold(bool last) {
    if (!holding) return;
    if (drop) { dropHeld(); return; }
    if (!holdIn && userSince) { release(); return; }
    uint32_t w[24];
    String seg = holdIn ? said.substring(segAt) : said;
    int n = words(seg, w, 24), need = holdIn ? 5 : 3;
    if ((n >= need || (last && !holdIn)) && sameSpeech(w, n, holdIn ? said.substring(0, segAt) : prevSay, holdIn)) {
      bool in = holdIn;
      dropHeld();
      skipped++;
      Serial.println("[live] skipped a repeated reply");
      if (in) { muteRest = true; said = said.substring(0, segAt); }
      else skipTurn = true;
      return;
    }
    if (last || n >= need || millis() - holdAt > 600 || (holdIn && Audio::sring.avail() < Audio::RATE / 4)) release();
  }

  inline void decodePlay(const char* a, const char* e) {
    int16_t out[512];
    size_t o = 0;
    uint32_t acc = 0;
    int bits = 0;
    auto put = [&]() {
      size_t w = holding ? Audio::sring.hold(out, o) : 0;
      if (w < o) {
        if (holding) release();
        Audio::streamWrite(out + w, o - w);
      }
      o = 0;
    };
    for (; a < e && !drop; a++) {
      char c = *a;
      if (c == '\\' && a + 5 < e && a[1] == 'u') {
        char hex[5] = {a[2], a[3], a[4], a[5], 0};
        c = (char)strtol(hex, nullptr, 16);
        a += 5;
      }
      if (c == '=') break;
      int v = dec(c);
      if (v < 0) continue;
      acc = (acc << 6) | v;
      bits += 6;
      if (bits < 8) continue;
      bits -= 8;
      uint8_t b = (acc >> bits) & 255;
      if (!half) { carry = b; half = true; continue; }
      half = false;
      out[o++] = (int16_t)(carry | (b << 8));
      if (o == 512) put();
    }
    if (o && !drop) put();
  }

  inline bool repeatTurn() {
    if (userSince || !lastHadTool || !lastSpokeEnd || millis() - lastSpokeEnd > 8000) return false;
    uint32_t lv = Mic::lastVoiceMs;
    return !(lv && (int32_t)(lv - lastSpokeEnd) > 0);
  }

  inline void playAudio(char* m) {
    char* p = m;
    while ((p = strstr(p, "\"inlineData\"")) != nullptr) {
      char* d = strstr(p, "\"data\"");
      if (!d) break;
      d = strchr(d + 6, '"');
      if (!d) break;
      d++;
      char* e = strchr(d, '"');
      if (!e) break;
      if (!drop && !talking && !skipTurn && e - d > 8 && repeatTurn()) {
        skipTurn = true;
        skipped++;
        Serial.println("[live] skipped a repeated reply");
      }
      if (!drop && !skipTurn && !muteRest && e - d > 8) {
        if (!holding) {
          if (!talking) half = false;
          bool again = !talking && !userSince && prevSay.length() && millis() - prevAt < 60000;
          if ((again || (talking && afterTool)) && Audio::sring.init(Audio::RATE * 8)) {
            holding = true;
            holdIn = talking;
            holdAt = millis();
          } else if (!talking) {
            release();
          }
          afterTool = false;
        }
        decodePlay(d, e);
      }
      p = e + 1;
    }
    if (talking || holding || skipTurn) payTools("SILENT");
    lastAct = lastMsg = millis();
  }

  inline void post(ChatReply* r) {
    if (!outQ || xQueueSend(outQ, &r, pdMS_TO_TICKS(50)) != pdTRUE) delete r;
  }

  inline void turnDone() {
    resolveHold(true);
    payTools(skipTurn || talking || said.length() || !toolTurn ? "SILENT" : "WHEN_IDLE");
    afterTool = muteRest = false;
    if (skipTurn) { skipTurn = false; toolTurn = false; drop = false; heard = ""; said = ""; return; }
    if (talking) Audio::streamEnd();
    bool spoke = talking || said.length();
    if (!spoke && toolTurn) { drop = false; return; }
    if (spoke) { lastSpokeEnd = millis(); lastHadTool = toolTurn; userSince = false; prevAt = millis(); if (said.length()) prevSay = said; }
    toolTurn = false;
    ChatReply* r = new ChatReply();
    r->ok = true;
    r->live = 2;
    r->heard = heard;
    r->say = said;
    r->heard.trim();
    r->say.trim();
    r->silent = !spoke;
    heard = "";
    said = "";
    turns++;
    post(r);
    talking = false;
    drop = false;
    if (goAway) closeGraceful("server asked to reconnect");
  }

  inline void handleTools(JsonArray calls) {
    int k = 0;
    bool ignore = skipTurn;
    for (JsonObject c : calls) {
      String name = c["name"] | "";
      JsonObject a = c["args"];
      ChatReply* r = new ChatReply();
      r->ok = true;
      r->live = 1;
      if (name == "act") {
        r->mood = a["mood"] | "";
        r->action = a["action"] | "none";
        r->minutes = a["minutes"] | 0;
        r->label = a["label"] | "";
        r->time = a["time"] | "";
      } else if (name == "life") {
        JsonDocument x;
        x.add(a);
        serializeJson(x, r->calls);
      } else if (name == "settings") {
        serializeJson(a, r->settings);
      }
      String sig;
      serializeJson(a, sig);
      uint32_t h = VoiceCache::fnv(name + sig);
      bool twice = h == toolHash && toolAt && millis() - toolAt < 8000;
      toolHash = h;
      toolAt = millis();
      if (ignore || muteRest || twice) delete r;
      else {
        toolTurn = true;
        Serial.printf("[live] tool %s\n", name.c_str());
        post(r);
      }
      k++;
      if (owed.length()) owed += ",";
      else owedAt = millis();
      owed += "{\"id\":\"";
      Cloud::jsonEsc(owed, c["id"] | "");
      owed += "\",\"name\":\"";
      Cloud::jsonEsc(owed, name.c_str());
      owed += "\",\"response\":{\"result\":\"ok\"}%S%}";
    }
    if (lite || talking || holding || skipTurn) payTools("SILENT");
    if (k && talking && !holding && !muteRest && said.length()) { afterTool = true; segAt = said.length(); }
  }

  inline void endAudio() {
    size_t n;
    while ((n = Mic::sRing.get(abuf, 8000)) > 0) if (!sendAudio(abuf, n)) return;
    sendText("{\"realtimeInput\":{\"audioStreamEnd\":true}}");
  }

  inline void onMessage(char* m, size_t n) {
    m[n] = 0;
    lastAct = lastMsg = millis();
    if (st == CONNECTING && strstr(m, "\"setupComplete\"")) {
      st = READY;
      retried = false;
      fails = 0;
      downUntil = 0;
      Serial.printf("[live] connected in %lu ms (%s)\n", (unsigned long)(millis() - connectAt), lite ? "basic" : "full");
      lastSpokeEnd = 0;
      userSince = false;
      if (pendingText.length()) { sendUserText(pendingText); pendingText = ""; }
      if (endPending) { endPending = false; endAudio(); }
      return;
    }
    if (strstr(m, "\"inlineData\"")) playAudio(m);
    if (!strstr(m, "turnComplete") && !strstr(m, "interrupted") && !strstr(m, "Transcription") && !strstr(m, "toolCall") && !strstr(m, "goAway")) return;
    JsonDocument f;
    f["serverContent"]["turnComplete"] = true;
    f["serverContent"]["interrupted"] = true;
    f["serverContent"]["inputTranscription"]["text"] = true;
    f["serverContent"]["outputTranscription"]["text"] = true;
    f["toolCall"] = true;
    f["goAway"] = true;
    JsonDocument d;
    if (deserializeJson(d, (const char*)m, n, DeserializationOption::Filter(f))) return;
    JsonObject sc = d["serverContent"];
    if (!sc.isNull()) {
      const char* it = sc["inputTranscription"]["text"];
      if (it) {
        heard += it;
        uint32_t w[2];
        if (words(it, w, 2)) userSince = true;
      }
      const char* ot = sc["outputTranscription"]["text"];
      if (ot && !skipTurn && !muteRest) said += ot;
      resolveHold(false);
      if (sc["interrupted"] | false) {
        dropHeld();
        muteRest = false;
        Audio::flush();
        talking = false;
        drop = false;
        skipTurn = false;
      }
      if (sc["turnComplete"] | false) turnDone();
    }
    JsonArray calls = d["toolCall"]["functionCalls"];
    if (!calls.isNull()) handleTools(calls);
    if (!d["goAway"].isNull()) {
      goAway = true;
      if (!talking && !Mic::streamOn) closeGraceful("server asked to reconnect");
    }
  }

  inline void poll() {
    uint8_t h[14];
    while (cli && cli->available() >= 2) {
      if (!rd(h, 2, 3000)) { onClose(1006, "read failed"); return; }
      uint8_t op = h[0] & 15;
      bool fin = h[0] & 0x80;
      bool masked = h[1] & 0x80;
      uint32_t len = h[1] & 127;
      if (len == 126) {
        if (!rd(h, 2, 3000)) { onClose(1006, "read failed"); return; }
        len = (h[0] << 8) | h[1];
      } else if (len == 127) {
        if (!rd(h, 8, 3000)) { onClose(1006, "read failed"); return; }
        len = ((uint32_t)h[4] << 24) | ((uint32_t)h[5] << 16) | ((uint32_t)h[6] << 8) | h[7];
        if (h[0] | h[1] | h[2] | h[3]) len = 0xFFFFFFFF;
      }
      uint8_t mk[4] = {0, 0, 0, 0};
      if (masked && !rd(mk, 4, 3000)) { onClose(1006, "read failed"); return; }
      if (len > 2UL * 1024 * 1024) { onClose(1009, "message too big"); return; }
      size_t base = (op == 0) ? rxLen : 0;
      if (!grow(rx, rxCap, base + len + 1)) { onClose(1009, "out of memory"); return; }
      if (len && !rd((uint8_t*)rx + base, len, 8000)) { onClose(1006, "read timeout"); return; }
      if (masked) for (uint32_t i = 0; i < len; i++) rx[base + i] ^= mk[i & 3];
      if (op == 8) {
        int code = len >= 2 ? ((uint8_t)rx[0] << 8) | (uint8_t)rx[1] : 1005;
        rx[len] = 0;
        onClose(code, len > 2 ? String(rx + 2) : String(""));
        return;
      }
      if (op == 9) { sendFrame(10, (const uint8_t*)rx, len); continue; }
      if (op == 10) continue;
      rxLen = base + len;
      if (fin) {
        size_t n = rxLen;
        rxLen = 0;
        onMessage(rx, n);
      }
    }
    if (cli && !cli->connected() && cli->available() <= 0) onClose(1006, "connection lost");
  }

  inline void pump() {
    if (!Mic::streamLive) return;
    size_t a = Mic::sRing.avail();
    if (!a || (a < 960 && Mic::streamOn)) return;
    size_t n = Mic::sRing.get(abuf, a < 8000 ? a : 8000);
    if (n && !sendAudio(abuf, n)) onClose(1006, "send failed");
  }

  inline void handle(Cmd& c) {
    if ((c.kind == C_OPEN || c.kind == C_TEXT) && st == OFF && !usable()) { free(c.text); return; }
    if (c.kind == C_OPEN) {
      if (c.text) ctx = c.text;
      if (st == OFF) { retried = false; goAway = false; connect(); }
    } else if (c.kind == C_TEXT && c.text) {
      if (st == READY) sendUserText(c.text);
      else {
        pendingText = c.text;
        if (st == OFF) { retried = false; goAway = false; connect(); }
      }
    } else if (c.kind == C_END_AUDIO) {
      if (st == READY) endAudio();
      else if (st == CONNECTING) endPending = true;
    } else if (c.kind == C_CLOSE) {
      if (st != OFF) closeGraceful("closed");
    }
    free(c.text);
  }

  inline void step() {
    Cmd c;
    if (xQueueReceive(cmdQ, &c, st == OFF ? pdMS_TO_TICKS(50) : 0) == pdTRUE) {
      handle(c);
      while (xQueueReceive(cmdQ, &c, 0) == pdTRUE) handle(c);
    }
    if (st == OFF) return;
    if (!Cloud::online()) { closeLink(); postEvent(EV_LIVE_END); return; }
    poll();
    if (st == READY) {
      pump();
      resolveHold(false);
      if (owed.length() && millis() - owedAt > 800) payTools("WHEN_IDLE");
      if (talking && millis() - lastMsg > 10000) { Serial.println("[live] reply stalled, ending it"); turnDone(); }
      if (skipTurn && millis() - lastMsg > 10000) skipTurn = false;
      uint32_t lv = Mic::lastVoiceMs;
      if (Mic::streamOn && lv && (int32_t)(lv - lastAct) > 0) lastAct = lv;
      if (!Mic::streamOn && !talking && !Audio::isBusy() && millis() - lastAct > LIVE_IDLE_SEC * 1000UL) closeGraceful("idle");
    } else if (st == CONNECTING && millis() - connectAt > 10000) {
      setupFailed(-11, "no answer to setup");
    }
    vTaskDelay(pdMS_TO_TICKS(4));
  }

  inline void task(void*) {
    for (;;) step();
  }

  inline bool cmd(uint8_t k, const String& t = String()) {
    if (!cmdQ) return false;
    Cmd c{k, t.length() ? strdup(t.c_str()) : nullptr};
    if (xQueueSend(cmdQ, &c, 0) != pdTRUE) { free(c.text); return false; }
    return true;
  }

  inline bool listen(const String& context, bool preroll) {
    Mic::streamPre = preroll;
    Mic::streamOn = true;
    lastAct = millis();
    endPending = false;
    if (st == OFF) return cmd(C_OPEN, withHistory(context));
    return true;
  }

  inline void mute() {
    if (!Mic::streamOn) return;
    Mic::streamOn = false;
    cmd(C_END_AUDIO);
  }

  inline bool text(const String& context, const String& t) {
    lastAct = millis();
    if (st == OFF && !cmd(C_OPEN, withHistory(context))) return false;
    return cmd(C_TEXT, t);
  }

  inline void bargeIn() {
    if (talking || holding) drop = true;
    Audio::stop();
  }

  inline bool next(ChatReply*& r) { return outQ && xQueueReceive(outQ, &r, 0) == pdTRUE; }

  inline const char* stateName() {
    if (!LIVE_VOICE) return "off in config";
    if (!usable()) return "paused after an error";
    return st == READY ? "connected" : st == CONNECTING ? "connecting" : "ready";
  }

  inline void begin() {
    if (!LIVE_VOICE) return;
    abuf = (int16_t*)ps_malloc(8000 * 2);
    if (!abuf) return;
    cmdQ = xQueueCreate(8, sizeof(Cmd));
    outQ = xQueueCreate(12, sizeof(ChatReply*));
    xTaskCreatePinnedToCore(task, "live", 16384, nullptr, 2, nullptr, 0);
  }
}
