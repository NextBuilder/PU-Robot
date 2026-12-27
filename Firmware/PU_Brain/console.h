#pragma once

namespace Console {
  inline String line;
  inline uint8_t monitor = 0;
  inline uint32_t monitorUntil = 0, lastPrint = 0;
  inline int soundTour = -1;

  inline void help() {
    Serial.println(F("\nPU console commands:"));
    Serial.println(F("  status         show everything PU knows"));
    Serial.println(F("  sounds         play every sound"));
    Serial.println(F("  mic            show microphone level for 15 s (clap to test)"));
    Serial.println(F("  echo           record 3 s and play it back: tests mic and speaker without the internet"));
    Serial.println(F("  touch          show touch pad values for 15 s"));
    Serial.println(F("  body           show body data from the micro:bit for 15 s"));
    Serial.println(F("  say <text>     speak text with Gemini voice"));
    Serial.println(F("  ask <text>     chat with PU by typing"));
    Serial.println(F("  live           reconnect Gemini Live now if it was paused after an error"));
    Serial.println(F("  dance | nod | look | greet | sleep | wake | focus | stopfocus | time | pet"));
    Serial.println(F("  head <yaw> <pitch>   move head, e.g. head 20 0"));
    Serial.println(F("  timers         list timers and alarms"));
    Serial.println(F("  cache          show saved offline phrases"));
    Serial.println(F("  life           show PU Life: memories, to-dos, events, today, streak, bond"));
    Serial.println(F("  remember <t> | forget <t> | todo <t> | done <n> | event <YYYY-MM-DD> <t>"));
    Serial.println(F("  quiet <min> | quietoff | lifereset (wipes PU Life)"));
  }

  inline void status() {
    Serial.printf("mode %s%s | mood %s | energy %d | happy %d | bored %d\n",
                  Brain::MODE_NAMES[Brain::mode], Brain::nap ? " (nap)" : "", Brain::MOOD_NAMES[Brain::mood()],
                  (int)Brain::energy, (int)Brain::happy, (int)Brain::bored);
    Serial.printf("settings: %s\n", Settings::summary().c_str());
    Serial.printf("chat model: %s | life: %s%s\n", Cloud::activeModel(), Life::summary().c_str(), Brain::isQuiet() ? " | quiet on" : "");
    Serial.printf("wifi %s %s | AI %s | time %s\n", Cloud::online() ? "on" : "off",
                  Cloud::online() ? WiFi.localIP().toString().c_str() : "", Cloud::canTalk() ? "ready" : "not ready",
                  Cloud::timeText().c_str());
    Serial.printf("body %s | dist %d cm | present %s | mic %.0f dB (floor %.0f, %s channel, %s)\n", Body::online() ? "online" : "OFFLINE",
                  Body::dist, Brain::present ? "yes" : "no", (float)Mic::level, (float)Mic::floorDb, Mic::chanName(), Mic::signalOk ? "signal ok" : "NO SIGNAL");
    Serial.printf("live voice: %s (%s) | turns %u%s%s\n", Live::stateName(), LIVE_MODEL, (unsigned)Live::turns,
                  Live::lastError.length() ? " | last live error: " : "", Live::lastError.c_str());
    Serial.printf("voice: %s | hands-free %s (%u this hour)\n", Cloud::voiceLimited() ? "limit reached, waiting" : "ready",
                  HANDS_FREE ? (Mic::handsFree ? "listening" : "paused") : "off", (unsigned)Brain::handsCount);
    Serial.printf("psram free %u KB | heap free %u KB | weather: %s\n", ESP.getFreePsram() / 1024, ESP.getFreeHeap() / 1024,
                  Cloud::weatherText().c_str());
    Serial.printf("mic dropouts: %.1f%% listening, %.1f%% while PU speaks\n", (float)Mic::gapRate * 100, (float)Mic::talkGap * 100);
    Serial.printf("wifi signal %d dBm | sound gaps %u | repeats skipped %u\n", (int)WiFi.RSSI(), (unsigned)Audio::gaps, (unsigned)Live::skipped);
    if (Cloud::lastError.length()) Serial.printf("last cloud error: %s\n", Cloud::lastError.c_str());
  }

  inline void run(String c) {
    c.trim();
    String arg;
    int sp = c.indexOf(' ');
    if (sp > 0) { arg = c.substring(sp + 1); c = c.substring(0, sp); }
    c.toLowerCase();
    if (c == "help") help();
    else if (c == "status") status();
    else if (c == "sounds") soundTour = 0;
    else if (c == "mic") { monitor = 1; monitorUntil = millis() + 15000; }
    else if (c == "echo") Brain::startEcho();
    else if (c == "live") { Live::downUntil = 0; Live::lite = false; Serial.printf("live voice: %s\n", Live::stateName()); }
    else if (c == "touch") { monitor = 2; monitorUntil = millis() + 15000; }
    else if (c == "body") { monitor = 3; monitorUntil = millis() + 15000; }
    else if (c == "say") Brain::speak(arg, Brain::MD_HAPPY, SND_BABBLE);
    else if (c == "ask") Brain::askText(arg);
    else if (c == "dance") Brain::startDance(10);
    else if (c == "nod") Brain::gNod();
    else if (c == "look") Brain::gLookAround();
    else if (c == "greet") Brain::gGreet();
    else if (c == "sleep") Brain::goSleep(false);
    else if (c == "wake") Brain::wakeUp();
    else if (c == "focus") Brain::startFocus();
    else if (c == "stopfocus") Brain::stopFocus();
    else if (c == "time") Brain::tellTimeWeather();
    else if (c == "pet") Brain::petted();
    else if (c == "timers") Serial.printf("timers: %s\n", Brain::timersText().c_str());
    else if (c == "cache") Serial.printf("offline phrases saved: %d of %d | flash used %u of %u KB\n", VoiceCache::count(), Brain::PH_COUNT + 2,
                                         VoiceCache::ok ? (unsigned)(LittleFS.usedBytes() / 1024) : 0, VoiceCache::ok ? (unsigned)(LittleFS.totalBytes() / 1024) : 0);
    else if (c == "life") {
      Serial.printf("memories: %s\n", Life::listText(Life::facts, Life::nFacts, "none").c_str());
      Serial.printf("to-dos: %s\n", Life::listText(Life::todos, Life::nTodos, "none").c_str());
      Serial.printf("events: %s\n", Life::eventsText().c_str());
      Serial.printf("today: %s\n", Life::dayText(Life::today).c_str());
      Serial.printf("%s\n", Life::summary().c_str());
    }
    else if (c == "remember") Serial.println(Life::remember(arg) ? "saved" : "too short");
    else if (c == "forget") Serial.printf("forgot %d\n", Life::forget(arg));
    else if (c == "todo") Serial.println(Life::todoAdd(arg) ? "added" : "list full or too short");
    else if (c == "done") { String d = Life::todoDone(arg, arg.toInt()); Serial.printf("%s%s\n", d.length() ? "done: " : "not found", d.c_str()); }
    else if (c == "event") {
      int s2 = arg.indexOf(' ');
      Serial.println(s2 > 0 && Life::eventAdd(arg.substring(s2 + 1), arg.substring(0, s2)) ? "event added" : "use: event 2027-03-15 Physics exam");
    }
    else if (c == "quiet") { Brain::quietUntil = millis() + (uint32_t)constrain((int)arg.toInt() > 0 ? (int)arg.toInt() : 60, 5, 720) * 60000UL; Serial.println("quiet on"); }
    else if (c == "quietoff") { Brain::quietUntil = 0; Serial.println("quiet off"); }
    else if (c == "lifereset") { Life::reset(); Life::save(); Serial.println("PU Life wiped"); }
    else if (c == "head") {
      int s2 = arg.indexOf(' ');
      int y = arg.toInt(), p = s2 > 0 ? arg.substring(s2 + 1).toInt() : 0;
      Body::head(y, p, 3);
      Brain::schedRest(4000);
      Brain::busyUntil = millis() + 4100;
    }
    else Serial.println("unknown command, type help");
  }

  inline void loop() {
    while (Serial.available()) {
      char ch = Serial.read();
      if (ch == '\n' || ch == '\r') {
        if (line.length()) run(line);
        line = "";
      } else if (line.length() < 200) {
        line += ch;
      }
    }
    uint32_t now = millis();
    if (soundTour >= 0 && !Audio::isBusy() && now - Audio::lastEnd > 400) {
      if (soundTour < SND_COUNT) {
        Serial.printf("sound: %s\n", SOUND_NAMES[soundTour]);
        Audio::play(soundTour++);
      } else {
        soundTour = -1;
      }
    }
    if (monitor && now > monitorUntil) monitor = 0;
    if (monitor && now - lastPrint > 250) {
      lastPrint = now;
      if (monitor == 1) Serial.printf("mic level %.0f dB  floor %.0f dB  %s channel  %s  hands-free %s\n", (float)Mic::level, (float)Mic::floorDb,
                                      Mic::chanName(), Mic::signalOk ? "signal ok" : "NO SIGNAL", Mic::handsFree ? "listening" : "paused");
      else if (monitor == 2) Serial.printf("touch value %u  base %u  touched %s\n", Touch::value, Touch::base, Touch::touched(Touch::value) ? "YES" : "no");
      else Serial.printf("body %s  dist %d  roll %d  pitch %d  sound %d  tempo %d\n", Body::online() ? "online" : "OFFLINE",
                         Body::dist, Body::roll, Body::pitch, Body::sound, Body::tempo);
    }
  }
}
