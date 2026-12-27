#pragma once

namespace Body {
  inline HardwareSerial& port = Serial1;
  inline String buf;
  inline int dist = 0, roll = 0, pitch = 0, sound = 0, tempo = 0;
  inline bool walking = false;
  inline uint32_t lastSeen = 0, walkUntil = 0;
  inline int lastL[3] = {-1, -1, -1};
  inline uint32_t lastLightMs = 0;

  inline bool walkGuard() { return walkUntil && (int32_t)(millis() - walkUntil) < 0; }
  inline bool online() { return lastSeen && (millis() - lastSeen < 3000 || walkGuard()); }

  inline void begin() {
    port.begin(115200, SERIAL_8N1, PIN_BODY_RX, PIN_BODY_TX);
  }

  inline void cmd(const char* s) {
    port.print(s);
    port.print('\n');
  }

  inline void cmdf(const char* fmt, int a, int b = 0, int c = 0, int d = 0) {
    char line[32];
    snprintf(line, sizeof(line), fmt, a, b, c, d);
    cmd(line);
  }

  inline void act(int a) { cmdf("A,%d", a); }
  inline void stop() { cmd("X"); }
  inline void walk(int dir, int steps, int speed) {
    walking = true;
    walkUntil = millis() + 15000;
    cmdf("W,%d,%d,%d", dir, steps, speed);
  }
  inline void eyes(int l, int r) { cmdf("E,%d,%d", l, r); }
  inline void icon(int n) { cmdf("I,%d", n); }

  inline void head(int yawOff, int pitchOff, int step) {
    cmdf("H,%d,%d,%d", 90 + yawOff * HEAD_YAW_SIGN, 90 + pitchOff * HEAD_PITCH_SIGN, step);
  }

  inline void light(int r, int g, int b, bool force = false) {
    uint32_t now = millis();
    bool same = abs(r - lastL[0]) < 4 && abs(g - lastL[1]) < 4 && abs(b - lastL[2]) < 4;
    if (!force && same && now - lastLightMs < 3000) return;
    if (!force && now - lastLightMs < 90) return;
    lastL[0] = r; lastL[1] = g; lastL[2] = b;
    lastLightMs = now;
    char line[32];
    snprintf(line, sizeof(line), "L,0,%d,%d,%d", r, g, b);
    cmd(line);
  }

  inline void handle(const String& l) {
    if (l.length() == 0) return;
    char c = l[0];
    if (c == 'T') {
      int v[7] = {0};
      int idx = 0, start = 2;
      for (int i = 2; i <= (int)l.length() && idx < 7; i++) {
        if (i == (int)l.length() || l[i] == ',') {
          v[idx++] = l.substring(start, i).toInt();
          start = i + 1;
        }
      }
      dist = v[0]; roll = v[1]; pitch = v[2]; sound = v[3]; tempo = v[4]; walking = v[5] || (walkGuard() && walking);
      lastSeen = millis();
    } else if (c == 'B') {
      String e = l.substring(2);
      if (e == "A") postEvent(EV_BTN_A);
      else if (e == "B") postEvent(EV_BTN_B);
      else if (e == "AB") postEvent(EV_BTN_AB);
      else if (e == "LOGO") postEvent(EV_LOGO);
      else if (e == "LOGOL") postEvent(EV_LOGO_LONG);
      else if (e == "SHAKE") postEvent(EV_SHAKE);
      lastSeen = millis();
    } else if (c == 'R') {
      lastSeen = millis();
      lastL[0] = -1;
      postEvent(EV_BODY_READY);
    } else if (c == 'D') {
      lastSeen = millis();
      walking = false;
      walkUntil = 0;
      postEvent(EV_WALK_DONE);
    } else if (c == 'K') {
      lastSeen = millis();
    }
  }

  inline void update() {
    while (port.available()) {
      char c = port.read();
      if (c == '\n') {
        buf.trim();
        handle(buf);
        buf = "";
      } else if (c != '\r' && buf.length() < 80) {
        buf += c;
      }
    }
  }
}
