#pragma once

namespace Brain {
  enum Mode : uint8_t { M_AWAKE, M_SLEEP, M_FOCUS, M_BREAK };
  enum Mood : uint8_t { MD_NEUTRAL, MD_HAPPY, MD_EXCITED, MD_LOVE, MD_CURIOUS, MD_SAD, MD_SLEEPY, MD_SURPRISED, MD_BORED };

  inline const char* MODE_NAMES[] = {"awake", "sleeping", "focus", "break"};
  inline const char* MOOD_NAMES[] = {"neutral", "happy", "excited", "love", "curious", "sad", "sleepy", "surprised", "bored"};
  inline const uint8_t MOOD_RGB[][3] = {
    {255, 120, 40}, {255, 190, 0}, {255, 40, 200}, {255, 30, 110}, {0, 200, 255},
    {30, 60, 255}, {140, 50, 0}, {255, 255, 255}, {150, 0, 255}
  };
  inline const float MOOD_PERIOD[] = {4.0f, 2.5f, 1.0f, 2.0f, 2.0f, 5.0f, 6.0f, 0.8f, 4.5f};
  inline const int8_t MOOD_ICON[] = {-1, 1, 9, 0, 5, 2, 4, 3, 5};

  struct Phrase { const char* text; uint8_t mood; };
  enum : uint8_t {
    PH_ONLINE, PH_NO_WIFI, PH_NO_NET, PH_LIMIT, PH_CLOUD_ERR, PH_DIDNT_HEAR, PH_FOCUS_STOP, PH_BREAK_OVER,
    PH_GOODNIGHT, PH_BATTERY, PH_TIMER, PH_GREET, PH_WATER = PH_GREET + 3, PH_STRETCH = PH_WATER + 3,
    PH_EYES = PH_STRETCH + 3, PH_BORED = PH_EYES + 2, PH_COUNT = PH_BORED + 3
  };
  inline const Phrase PHRASES[PH_COUNT] = {
    {"Hi %s! I'm awake and online.", MD_HAPPY},
    {"I can't connect to the Wi-Fi. Please check my Wi-Fi name and password.", MD_SAD},
    {"I need the internet for that. Please check the Wi-Fi.", MD_SAD},
    {"I've used up my free voice for now. Let's talk again a little later.", MD_SAD},
    {"Sorry, my cloud brain isn't answering right now. Let's try again in a moment.", MD_SAD},
    {"Sorry, I didn't catch that. Hold my head and try again.", MD_CURIOUS},
    {"Okay, focus timer stopped.", MD_NEUTRAL},
    {"Break's over! Ready for another focus round?", MD_CURIOUS},
    {"It's getting late, %s. Good night! See you tomorrow.", MD_SLEEPY},
    {"My battery is getting low. Please charge me soon.", MD_SAD},
    {"Your timer is done!", MD_EXCITED},
    {"Welcome back, %s!", MD_HAPPY},
    {"Hey %s, you're back! I missed you.", MD_HAPPY},
    {"Oh hi %s! What are we building today?", MD_HAPPY},
    {"Hey %s, time for a sip of water!", MD_HAPPY},
    {"Hydration check! Drink some water, %s.", MD_HAPPY},
    {"%s, your body wants water. Quick sip?", MD_HAPPY},
    {"Time to stretch, %s! Stand up and roll your shoulders.", MD_EXCITED},
    {"Let's move a little! Stretch your arms up high.", MD_EXCITED},
    {"%s, quick stretch break? Your back will thank you.", MD_EXCITED},
    {"Rest your eyes, %s. Look at something far away for 20 seconds.", MD_CURIOUS},
    {"Eye break! Look out of the window for a moment, %s.", MD_CURIOUS},
    {"Psst, %s! Play with me?", MD_EXCITED},
    {"I'm bored. Hold my head and ask me anything!", MD_EXCITED},
    {"Hey %s, clap twice and I'll dance for you!", MD_EXCITED}
  };

  struct Timer { bool on; uint32_t due; char label[80]; };
  inline Timer timers[6] = {};

  struct Step { uint32_t at; char cmd[40]; };
  inline Step steps[24];
  inline uint8_t nSteps = 0;

  inline Mode mode = M_AWAKE;
  inline bool nap = false;
  inline Mood tempMood = MD_NEUTRAL;
  inline uint32_t tempUntil = 0;
  inline float energy = 80, happy = 60, bored = 0;
  inline bool listening = false, listenManual = false, thinking = false, expectSpeech = false, sawSpeech = false;
  inline bool present = false, dancing = false, greetPending = false, bedtimeDone = false;
  inline uint32_t listenAt = 0, thinkStart = 0, speakStart = 0, speakDeadline = 0;
  inline uint32_t busyUntil = 0, nextIdle = 0, lastInteract = 0, lastPresent = 0;
  inline uint32_t lastSecond = 0, lastSense = 0, lastLight = 0, lastLed = 0, lastTalkNod = 0;
  inline uint32_t distMoveMs = 0, danceEnd = 0, lastMusicDance = 0, focusEnd = 0, breakEnd = 0;
  inline uint32_t lastWater = 0, lastStretch = 0, lastEyes = 0, lastReminder = 0, lastGreet = 0;
  inline uint32_t lastLowBat = 0, lastBat = 0, lastSnore = 0, tiltSince = 0, lastWhee = 0, lastStartle = 0;
  inline int refDist = 0, prevDist = 0, morningDay = -1;
  inline float batV = 0;
  inline String pendingAction, lastHeard, lastSaid;
  inline int pendingMinutes = 0, followUps = 0, focusLen = 0;
  inline bool wantFollowUp = false, bootAnnounced = false, wifiWarned = false;
  inline bool handsListen = false;
  inline bool liveTurn = false, liveAsking = false, liveAskEvent = false;
  inline uint32_t liveListenAt = 0, liveSilentAt = 0, lastShake = 0;
  inline String liveAsk, sayText;
  inline Mood sayMood = MD_HAPPY;
  inline uint8_t saySound = 0;
  inline uint32_t handsAfter = 0, handsHourStart = 0, echoEnd = 0;
  inline uint16_t handsCount = 0;
  inline uint8_t handsMiss = 0;
  inline bool handsTurnLive = false;
  inline uint32_t lastErrorSpoken = 0, nextPrewarm = 180000;
  inline uint8_t prewarmIdx = 0;
  enum : uint8_t { IN_NONE, IN_MORNING, IN_BEDTIME, IN_CHECKIN, IN_RETURN, IN_FOCUS, IN_LEVEL, IN_SAY };
  inline uint8_t inFlight = IN_NONE;
  inline uint32_t quietUntil = 0, lastWaterRemind = 0, nextCheckIn = 45UL * 60000UL;
  inline uint8_t checkInTurn = 0;
  inline int32_t moodAskDay = 0;
  inline bool levelPending = false;
  inline String game;

  inline PuSettings& S() { return Settings::s; }
  inline String context();

  inline void sched(uint32_t delayMs, const char* cmd) {
    if (nSteps >= 24) return;
    steps[nSteps].at = millis() + delayMs;
    snprintf(steps[nSteps].cmd, sizeof(steps[0].cmd), "%s", cmd);
    nSteps++;
  }

  inline void schedHead(uint32_t d, int yaw, int pitch, int step) {
    char b[40];
    snprintf(b, sizeof(b), "H,%d,%d,%d", 90 + yaw * HEAD_YAW_SIGN, 90 + pitch * HEAD_PITCH_SIGN, step);
    sched(d, b);
  }

  inline void schedRest(uint32_t d) { sched(d, "A,1"); }

  inline void runSteps() {
    uint32_t now = millis();
    for (;;) {
      int k = -1;
      for (int i = 0; i < nSteps; i++) {
        if ((int32_t)(now - steps[i].at) >= 0 && (k < 0 || (int32_t)(steps[i].at - steps[k].at) < 0)) k = i;
      }
      if (k < 0) return;
      Body::cmd(steps[k].cmd);
      for (int i = k; i < nSteps - 1; i++) steps[i] = steps[i + 1];
      nSteps--;
    }
  }

  inline int wakeMin() { return S().wakeH * 60 + S().wakeM; }
  inline int sleepMin() { return S().sleepH * 60 + S().sleepM; }

  inline int minuteNow() {
    struct tm t;
    if (!Cloud::localTime(t)) return -1;
    return t.tm_hour * 60 + t.tm_min;
  }

  inline bool isNightAt(int m) {
    int span = (sleepMin() - wakeMin() + 1440) % 1440;
    int since = (m - wakeMin() + 1440) % 1440;
    return since >= span;
  }

  inline bool isNight() {
    int m = minuteNow();
    return m >= 0 && isNightAt(m);
  }

  inline float energyTarget() {
    int m = minuteNow();
    if (m < 0) return 75;
    int span = (sleepMin() - wakeMin() + 1440) % 1440;
    int since = (m - wakeMin() + 1440) % 1440;
    if (span == 0 || since >= span) return 15;
    return 100.0f - 75.0f * since / span;
  }

  inline String fmt(const char* f) {
    char b[200];
    snprintf(b, sizeof(b), f, S().name.c_str());
    return String(b);
  }


  inline Mood mood() {
    if (tempUntil && millis() < tempUntil) return tempMood;
    if (mode == M_SLEEP) return MD_SLEEPY;
    if (energy < 30) return MD_SLEEPY;
    if (bored > 70) return MD_BORED;
    if (happy > 75) return MD_HAPPY;
    if (happy < 30) return MD_SAD;
    return MD_NEUTRAL;
  }

  inline Mood moodFromName(const String& n) {
    for (int i = 0; i < 9; i++) if (n == MOOD_NAMES[i]) return (Mood)i;
    return MD_NEUTRAL;
  }

  inline void feel(Mood m, uint32_t forMs) {
    tempMood = m;
    tempUntil = millis() + forMs;
    if (MOOD_ICON[m] >= 0) Body::icon(MOOD_ICON[m]);
  }

  inline bool isQuiet() { return quietUntil && (int32_t)(millis() - quietUntil) < 0; }

  inline void touched() {
    lastInteract = millis();
    bored = max(0.0f, bored - 30.0f);
  }

  inline void markSpeech(uint32_t ms = 35000) {
    expectSpeech = true;
    sawSpeech = false;
    speakStart = millis();
    speakDeadline = millis() + ms;
  }

  inline bool liveText(const String& t, bool event) {
    if (!Live::usable() || !Live::text(context(), (event ? "[EVENT] " : "The user typed: ") + t)) return false;
    liveAsk = t;
    liveAskEvent = event;
    liveAsking = true;
    liveSilentAt = 0;
    return true;
  }

  inline bool liveSay(const String& text, Mood m, uint8_t fallback) {
    if (thinking || listening || expectSpeech || Live::talking) return false;
    if (!liveText("SAY THIS LINE: speak exactly this one line in your own warm voice, then stop. Add nothing and ask nothing: " + text, true)) return false;
    sayText = text;
    sayMood = m;
    saySound = fallback;
    inFlight = IN_SAY;
    followUps = 0;
    thinking = true;
    thinkStart = millis();
    return true;
  }

  inline void sayTts(const String& text, Mood m, uint8_t fallback) {
    if (Cloud::say(text, Cloud::styleFor(MOOD_NAMES[m]), 0, 0)) markSpeech();
    else Audio::play(fallback);
  }

  inline void speak(const String& text, Mood m, uint8_t fallback, bool cache = false) {
    Serial.printf("[pu] %s\n", text.c_str());
    const char* st = Cloud::styleFor(MOOD_NAMES[m]);
    uint32_t k = VoiceCache::key(text, st);
    if (cache && VoiceCache::has(k) && VoiceCache::play(k)) { markSpeech(); return; }
    if (liveSay(text, m, fallback)) return;
    if (Cloud::say(text, st, k, cache ? Cloud::F_CACHE : 0)) { markSpeech(); return; }
    Audio::play(fallback);
  }

  inline void sayPhrase(uint8_t id, uint8_t fallback) {
    speak(fmt(PHRASES[id].text), (Mood)PHRASES[id].mood, fallback, true);
  }

  inline bool sayCachedOnly(uint8_t id) {
    String t = fmt(PHRASES[id].text);
    uint32_t k = VoiceCache::key(t, Cloud::styleFor(MOOD_NAMES[PHRASES[id].mood]));
    if (!VoiceCache::has(k) || !VoiceCache::play(k)) return false;
    Serial.printf("[pu] %s\n", t.c_str());
    markSpeech();
    return true;
  }

  inline void sayError(int code) {
    if (millis() - lastErrorSpoken < 20000) { Audio::play(SND_ERROR); return; }
    lastErrorSpoken = millis();
    feel(MD_SAD, 4000);
    uint8_t id = !Cloud::online() ? PH_NO_NET : code == 429 ? PH_LIMIT : PH_CLOUD_ERR;
    if (!sayCachedOnly(id)) Audio::play(SND_ERROR);
  }

  inline bool askEvent(uint8_t kind, const String& what) {
    if (thinking || listening || !Cloud::canTalk()) return false;
    if (!liveText(what, true) && (Cloud::voiceLimited() || !Cloud::askEvent(what, context()))) return false;
    inFlight = kind;
    followUps = 0;
    thinking = true;
    thinkStart = millis();
    return true;
  }

  inline void gNod() { schedHead(0, 0, 14, 8); schedHead(350, 0, -10, 8); schedHead(700, 0, 8, 8); schedRest(1300); busyUntil = millis() + 1400; }
  inline void gShake() { schedHead(0, -20, 5, 8); schedHead(350, 20, 5, 8); schedHead(700, -15, 5, 8); schedHead(1000, 0, 5, 8); schedRest(1500); busyUntil = millis() + 1600; }
  inline void gLook(int dir) { schedHead(0, 28 * dir, 4, 3); schedRest(2600); busyUntil = millis() + 2700; }
  inline void gLookUp() { schedHead(0, 0, 14, 3); schedRest(3000); busyUntil = millis() + 3100; }
  inline void gTilt() { schedHead(0, 12, 12, 4); schedRest(2200); busyUntil = millis() + 2300; }
  inline void gGreet() { Body::act(0); busyUntil = millis() + 2500; }

  inline void gLookAround() {
    schedHead(0, 28, 6, 3); schedHead(1600, -28, 6, 3); schedHead(3200, 0, 0, 3); schedRest(4200);
    busyUntil = millis() + 4300;
  }

  inline void gWiggle() {
    for (int i = 0; i < 4; i++) schedHead(i * 260, (i % 2) ? -18 : 18, 6, 10);
    schedHead(1040, 0, 0, 10);
    schedRest(1500);
    busyUntil = millis() + 1600;
  }

  inline void startDance(uint32_t sec) {
    if (mode == M_SLEEP) return;
    nSteps = 0;
    Body::act(4);
    dancing = true;
    danceEnd = millis() + sec * 1000;
    busyUntil = danceEnd + 500;
  }

  inline void stopDance() {
    if (!dancing) return;
    dancing = false;
    Body::stop();
    schedRest(300);
  }

  inline void startle() {
    lastStartle = millis();
    Audio::play(SND_SURPRISE);
    feel(MD_SURPRISED, 3000);
    nSteps = 0;
    schedHead(0, 0, 18, 10);
    schedRest(1200);
    busyUntil = millis() + 1300;
  }

  inline void goSleep(bool isNap) {
    stopDance();
    nSteps = 0;
    listening = false;
    if (liveTurn) { liveTurn = false; Live::mute(); }
    pendingAction = "";
    mode = M_SLEEP;
    nap = isNap;
    Body::act(1);
    sched(1500, "E,0,0");
    Body::icon(4);
    Audio::play(SND_YAWN);
    Audio::autoOff = true;
    Body::light(0, 0, 0, true);
  }

  inline void wakeUp(bool quiet = false) {
    if (mode != M_SLEEP) return;
    mode = M_AWAKE;
    nap = false;
    Audio::autoOff = true;
    energy = max(energy, 60.0f);
    bored = 0;
    nSteps = 0;
    Body::eyes(100, 100);
    Body::act(0);
    Body::icon(1);
    if (!quiet) Audio::play(SND_HELLO);
    lastInteract = millis();
    nextIdle = millis() + 8000;
    busyUntil = millis() + 2500;
  }

  inline String greetWord() {
    int m = minuteNow();
    if (m >= 0 && m < 12 * 60) return "Good morning";
    if (m >= 0 && m < 17 * 60) return "Good afternoon";
    return "Good evening";
  }

  inline void tellTimeWeather() {
    String t = Cloud::timeText();
    String s = t.length() ? "It's " + t + "." : String("I don't know the time yet.");
    String w = Cloud::weatherText();
    if (w.length()) s += " " + w;
    feel(MD_HAPPY, 5000);
    gNod();
    speak(s, MD_HAPPY, SND_CURIOUS);
  }

  inline void morningGreeting() {
    String s = greetWord() + ", " + S().name + "!";
    String t = Cloud::timeText();
    if (t.length()) s += " It's " + t + ".";
    String w = Cloud::weatherText();
    if (w.length()) s += " " + w;
    s += " Have an awesome day!";
    gGreet();
    Audio::play(SND_HELLO);
    feel(MD_HAPPY, 8000);
    speak(s, MD_HAPPY, SND_HAPPY);
  }

  inline String morningPrompt() {
    return "MORNING BRIEFING: wish " + S().name + " a bright good morning. Pick the 2 or 3 most useful of these, in at most 3 short sentences: "
           "the time and today's weather in a few words, today's to-do count and the first item, the nearest upcoming event within 7 days with its countdown, "
           "a few words of praise if yesterday had focus sessions, a celebration if the days together is 7, 30, 50, 100, 200 or 365, "
           "or a tiny funny dream you had while sleeping. End with one short motivating line.";
  }

  inline void morning() {
    bootAnnounced = true;
    if (Life::todayNum()) Settings::prefs.putULong("briefDay", Life::todayNum());
    if (!askEvent(IN_MORNING, morningPrompt())) { morningGreeting(); return; }
    gGreet();
    Audio::play(SND_HELLO);
    feel(MD_HAPPY, 8000);
  }

  inline void bedtime() {
    feel(MD_SLEEPY, 10000);
    String p = "BEDTIME: it is " + S().name + "'s bedtime. Give a warm goodnight in 2 or 3 short sentences with a one-line recap of today's stats, "
               "mention tomorrow's first to-do or an event that is very close if there is one, and say you are going to sleep now. Use a sleepy mood.";
    if (askEvent(IN_BEDTIME, p)) return;
    sayPhrase(PH_GOODNIGHT, SND_YAWN);
    pendingAction = "sleep_night";
  }

  inline String focusText(int minutes) {
    return "Focus time! " + String(minutes) + " minutes. I'll stay quiet. You've got this!";
  }

  inline String focusDoneText(int breakMin) {
    return "Great focus session, " + S().name + "! Take a " + String(breakMin) + " minute break. Stretch and drink some water.";
  }

  inline void startFocus(bool announce = true, int minutes = 0) {
    if (mode == M_SLEEP) wakeUp(true);
    stopDance();
    focusLen = minutes > 0 ? constrain(minutes, 1, 240) : S().focusMin;
    mode = M_FOCUS;
    focusEnd = millis() + focusLen * 60000UL;
    nSteps = 0;
    Body::act(1);
    Body::icon(7);
    if (announce) speak(focusText(focusLen), MD_HAPPY, SND_SUCCESS, focusLen == S().focusMin);
    else Audio::play(SND_SUCCESS);
  }

  inline void stopFocus(bool announce = true) {
    if (mode != M_FOCUS && mode != M_BREAK) return;
    mode = M_AWAKE;
    if (announce) sayPhrase(PH_FOCUS_STOP, SND_LISTEN_END);
  }

  inline void focusDone() {
    mode = M_BREAK;
    breakEnd = millis() + S().breakMin * 60000UL;
    lastWater = lastStretch = lastEyes = millis();
    if (Life::focusDone(focusLen)) levelPending = true;
    Audio::play(SND_SUCCESS);
    startDance(6);
    feel(MD_EXCITED, 8000);
    String p = "FOCUS DONE: " + S().name + " just finished a " + String(focusLen) + " minute focus session. Today that makes " + String(Life::today.focusN) +
               " of " + String(Life::focusGoal) + ", and the focus streak is " + String(Life::currentStreak()) + " days. Celebrate in one short sentence, "
               "then tell them to take a " + String(S().breakMin) + " minute break with water and a stretch. Use an excited mood.";
    if (!askEvent(IN_FOCUS, p)) speak(focusDoneText(S().breakMin), MD_EXCITED, SND_HAPPY, true);
  }

  inline void remind(uint8_t first, int n) {
    lastReminder = millis();
    uint8_t id = first + random(n);
    if (first == PH_WATER) lastWaterRemind = millis();
    Audio::play(SND_REMIND);
    gNod();
    feel((Mood)PHRASES[id].mood, 6000);
    sayPhrase(id, SND_CURIOUS);
  }

  inline uint32_t msUntil(const String& hhmm) {
    uint8_t h, m;
    struct tm t;
    if (!Settings::parseHM(hhmm, h, m) || !Cloud::localTime(t)) return 0;
    int32_t d = (h * 3600 + m * 60) - (t.tm_hour * 3600 + t.tm_min * 60 + t.tm_sec);
    if (d <= 0) d += 86400;
    return (uint32_t)d * 1000UL;
  }

  inline bool addTimer(uint32_t ms, const String& label) {
    for (Timer& t : timers) {
      if (t.on) continue;
      t.on = true;
      t.due = millis() + ms;
      strncpy(t.label, label.c_str(), sizeof(t.label) - 1);
      t.label[sizeof(t.label) - 1] = 0;
      return true;
    }
    return false;
  }

  inline void cancelTimers() { for (Timer& t : timers) t.on = false; }

  inline String timersText() {
    String o;
    for (Timer& t : timers) {
      if (!t.on) continue;
      uint32_t left = (t.due - millis() + 59999) / 60000;
      if (o.length()) o += "; ";
      o += String(t.label[0] ? t.label : "timer") + " in " + String(left) + " min";
    }
    return o.length() ? o : String("none");
  }

  inline void fireTimer(const char* label) {
    if (mode == M_SLEEP) wakeUp(true);
    stopDance();
    Audio::play(SND_REMIND);
    Audio::play(SND_REMIND);
    feel(MD_EXCITED, 6000);
    gNod();
    if (label[0]) speak(String(label), MD_EXCITED, SND_SUCCESS);
    else sayPhrase(PH_TIMER, SND_SUCCESS);
  }

  inline void checkTimers() {
    uint32_t now = millis();
    for (Timer& t : timers) {
      if (t.on && (int32_t)(now - t.due) >= 0) {
        if ((listening || thinking || expectSpeech) && now - t.due < 20000) continue;
        t.on = false;
        fireTimer(t.label);
        return;
      }
    }
  }

  inline void applySettings(const String& js) {
    if (!js.length()) return;
    JsonDocument d;
    if (deserializeJson(d, js)) return;
    PuSettings& s = S();
    bool changed = false;
    if (d["wake_time"].is<const char*>()) changed |= Settings::parseHM(d["wake_time"].as<String>(), s.wakeH, s.wakeM);
    if (d["sleep_time"].is<const char*>()) changed |= Settings::parseHM(d["sleep_time"].as<String>(), s.sleepH, s.sleepM);
    auto num = [&](const char* k, uint16_t& v, int lo, int hi) {
      if (d[k].is<int>()) { v = constrain(d[k].as<int>(), lo, hi); changed = true; }
    };
    num("water_minutes", s.waterMin, 0, 600);
    num("stretch_minutes", s.stretchMin, 0, 600);
    num("eye_minutes", s.eyesMin, 0, 600);
    num("focus_minutes", s.focusMin, 1, 240);
    num("break_minutes", s.breakMin, 1, 60);
    num("nap_minutes", s.napMin, 5, 600);
    if (d["volume"].is<int>()) { s.volume = constrain(d["volume"].as<int>(), 0, 100); changed = true; }
    if (d["voice"].is<const char*>() && d["voice"].as<String>().length()) { s.voice = d["voice"].as<String>(); changed = true; }
    if (d["user_name"].is<const char*>() && d["user_name"].as<String>().length()) { s.name = d["user_name"].as<String>(); changed = true; }
    if (d["chatty"].is<bool>()) { s.chatty = d["chatty"].as<bool>(); changed = true; }
    if (d["walking"].is<bool>()) { s.allowWalk = d["walking"].as<bool>(); changed = true; }
    if (d["city"].is<const char*>() && d["city"].as<String>().length()) {
      s.city = d["city"].as<String>();
      Cloud::findCity(s.city, true);
      changed = true;
    }
    if (!changed) return;
    if (d["water_minutes"].is<int>()) lastWater = millis();
    if (d["stretch_minutes"].is<int>()) lastStretch = millis();
    if (d["eye_minutes"].is<int>()) lastEyes = millis();
    Settings::changed();
    Audio::volume = isNight() ? s.volume / 2 : s.volume;
    Serial.printf("[settings] %s\n", Settings::summary().c_str());
  }

  inline void petted() {
    touched();
    if (mode == M_SLEEP) {
      if (nap) wakeUp();
      else Audio::play(SND_SNORE);
      return;
    }
    if (lastWaterRemind && millis() - lastWaterRemind < 120000) {
      lastWaterRemind = 0;
      bool goal = Life::water();
      happy = min(100.0f, happy + 8);
      feel(MD_HAPPY, 5000);
      Audio::play(SND_SUCCESS);
      gNod();
      if (goal) speak("That's your water goal for today, " + S().name + "! Proud of you.", MD_EXCITED, SND_HAPPY);
      return;
    }
    if (Life::pet()) levelPending = true;
    happy = min(100.0f, happy + 12);
    feel(MD_LOVE, 5000);
    Audio::play(random(3) == 0 ? SND_GIGGLE : SND_LOVE);
    if (millis() > busyUntil && !dancing) gNod();
  }

  inline String context() {
    String c = "Context: ";
    String t = Cloud::timeText();
    if (t.length()) c += "It is " + Cloud::dateText() + ", " + t + ". ";
    else c += "The time is unknown. ";
    String w = Cloud::weatherText();
    if (w.length()) c += "Weather in " + S().city + ": " + w + " " + Cloud::tomorrowText() + " ";
    else c += "Weather unknown. ";
    c += "Your mood: " + String(MOOD_NAMES[mood()]) + ", energy " + String((int)energy) + " of 100. Mode: " + MODE_NAMES[mode] + ". ";
    if (mode == M_FOCUS) c += "Focus minutes left: " + String((focusEnd - millis() + 59999) / 60000) + ". ";
    c += "Timers and alarms: " + timersText() + ". ";
    c += "Your settings: " + Settings::summary() + ". ";
    if (!S().allowWalk) c += "Walking is off for desk safety, so never use walk or turn actions. ";
    c += "The user's name is " + S().name + ". ";
    if (isQuiet()) c += "Do-not-disturb is on for " + String((quietUntil - millis() + 59999) / 60000) + " more minutes, so keep replies very short. ";
    if (game.length()) c += "You are playing " + game + " with the user right now: keep it going, keep score, ask the next question and set expect_reply true. ";
    c += Life::context(S().name);
    return c;
  }

  inline void startListening(bool manual, bool hands = false) {
    bool live = Live::usable();
    if (manual && listening && liveTurn && !listenManual) { listenManual = true; handsListen = false; return; }
    if (listening || thinking || (!live && Cloud::busy)) return;
    handsListen = hands;
    if (manual) followUps = 0;
    if (!Cloud::canTalk()) {
      Serial.println("[pu] voice chat needs Wi-Fi and a Gemini API key in config.h");
      sayError(0);
      return;
    }
    if (mode == M_SLEEP) wakeUp(true);
    touched();
    stopDance();
    if (Live::talking || Live::holding) Live::bargeIn();
    else Audio::stop();
    expectSpeech = false;
    wantFollowUp = false;
    listening = true;
    listenManual = manual;
    nSteps = 0;
    schedHead(0, 0, 12, 4);
    if (live) {
      liveTurn = true;
      listenAt = 0;
      liveListenAt = millis();
      handsTurnLive = hands;
      if (manual) Audio::play(SND_LISTEN);
      if (Live::listen(Live::active() ? String() : context(), hands)) return;
      liveTurn = false;
      Mic::streamOn = false;
    }
    if (hands) {
      listenAt = 0;
      if (!Mic::start(true, true)) { listening = false; handsListen = false; }
      return;
    }
    listenAt = millis() + 220;
    Audio::play(SND_LISTEN);
  }

  inline bool handsReady(uint32_t now) {
    if (!HANDS_FREE || !Mic::ok || !Mic::signalOk) return false;
    if (mode == M_SLEEP || isQuiet() || Mic::musicLike()) return false;
    if (listening || thinking || expectSpeech || dancing || Body::walking || pendingAction.length()) return false;
    if (!Audio::quietFor(900) || (int32_t)(now - handsAfter) < 0) return false;
    if (Live::talking || Live::holding || !Cloud::canTalk()) return false;
    if (!Live::usable() && (Cloud::busy || Cloud::voiceLimited())) return false;
    if (now - handsHourStart > 3600000UL) { handsHourStart = now; handsCount = 0; }
    return handsCount < (Live::usable() ? HANDS_FREE_PER_HOUR * 4 : HANDS_FREE_PER_HOUR);
  }

  inline void startEcho() {
    if (listening || thinking) return;
    Audio::stop();
    if (!Mic::start(false, false)) return;
    Mic::echoMode = true;
    listening = true;
    listenManual = true;
    handsListen = false;
    listenAt = 0;
    echoEnd = millis() + 3000;
    Serial.println("[mic] echo test: speak now for 3 seconds");
  }

  inline void playEcho() {
    size_t n = Mic::recLen;
    size_t outN = n * Audio::RATE / Mic::RATE;
    int16_t* o = (int16_t*)ps_malloc(outN * 2 + 2);
    Serial.printf("[mic] echo test: %.1f s recorded, %s channel, level %.0f dB over floor, gain x%.1f\n", Mic::seconds(), Mic::chanName(),
                  (float)(Mic::level - Mic::floorDb), (float)Mic::gainUsed);
    if (!o || n < 2) { free(o); Audio::play(SND_ERROR); return; }
    for (size_t i = 0; i < outN; i++) {
      float p = (float)i * Mic::RATE / Audio::RATE;
      size_t a = (size_t)p;
      float f = p - a;
      int16_t s0 = Mic::rec[a < n ? a : n - 1], s1 = Mic::rec[a + 1 < n ? a + 1 : n - 1];
      o[i] = (int16_t)(s0 + (s1 - s0) * f);
    }
    Audio::playPcm(o, outN);
  }

  inline void recDone() {
    if (!listening || liveTurn) return;
    listening = false;
    if (Mic::echoMode) {
      Mic::echoMode = false;
      echoEnd = 0;
      schedRest(200);
      playEcho();
      return;
    }
    bool hands = handsListen;
    handsListen = false;
    bool spoke = Mic::heardSpeech && Mic::seconds() >= 0.5f && (!hands || Mic::voicedMs >= 500);
    if (!spoke) {
      schedRest(200);
      if (hands) { handsAfter = millis() + 2500; }
      else if (listenManual) sayPhrase(PH_DIDNT_HEAR, SND_CURIOUS);
      else Audio::play(SND_LISTEN_END);
      followUps = 0;
      return;
    }
    if (!hands) Audio::play(SND_LISTEN_END);
    String ctx = context();
    if (hands) {
      handsCount++;
      ctx += " This audio is a hands-free capture: decide if it is meant for you.";
    }
    if (!Cloud::askAudio(ctx)) {
      if (!hands) sayError(0);
      schedRest(200);
      return;
    }
    thinking = true;
    thinkStart = millis();
    if (!hands) Audio::play(SND_THINK);
    gTilt();
  }

  inline void askText(const String& t) {
    if (thinking || listening) return;
    if (!liveText(t, false) && !Cloud::askText(t, context())) { Audio::play(SND_ERROR); return; }
    touched();
    thinking = true;
    thinkStart = millis();
    Audio::play(SND_THINK);
    gTilt();
  }

  inline void doAction(const ChatReply& r) {
    const String& a = r.action;
    if (a == "dance") startDance(10);
    else if (a == "greet") gGreet();
    else if (a == "nod") gNod();
    else if (a == "shake_head") gShake();
    else if (a == "look_left") gLook(1);
    else if (a == "look_right") gLook(-1);
    else if (a == "look_up") gLookUp();
    else if (a == "wiggle") gWiggle();
    else if (a == "jump") { Body::act(3); busyUntil = millis() + 3000; }
    else if (a == "kick") { Body::act(5); busyUntil = millis() + 3000; }
    else if (a == "rest") Body::act(1);
    else if (a == "sleep") pendingAction = isNight() ? "sleep_night" : "sleep_nap";
    else if (a == "wake") wakeUp(true);
    else if (a == "focus_start") { pendingAction = "focus_start"; pendingMinutes = r.minutes; }
    else if (a == "focus_stop") stopFocus(false);
    else if (a == "timer" && r.minutes > 0) addTimer(r.minutes * 60000UL, r.label);
    else if (a == "alarm") {
      uint32_t ms = msUntil(r.time);
      if (ms) addTimer(ms, r.label.length() ? r.label : S().name + ", this is your alarm!");
    }
    else if (a == "cancel_timers") cancelTimers();
    else if (S().allowWalk) {
      int dir = a == "walk_forward" ? 0 : a == "walk_backward" ? 1 : a == "turn_left" ? 4 : a == "turn_right" ? 5 : -1;
      if (dir >= 0) { Body::walk(dir, 3, 5); busyUntil = millis() + 8000; }
    }
  }

  inline void applyCalls(const String& js) {
    if (!js.length()) return;
    JsonDocument d;
    if (deserializeJson(d, js)) return;
    int n = 0;
    for (JsonObject c : d.as<JsonArray>()) {
      if (++n > 8) break;
      String name = c["name"] | "";
      String text = c["text"] | "";
      String date = c["date"] | "";
      int num = c["number"] | 0;
      text.trim();
      bool ok = true;
      if (name == "remember") ok = Life::remember(text);
      else if (name == "forget") ok = Life::forget(text) > 0;
      else if (name == "todo_add") ok = Life::todoAdd(text);
      else if (name == "todo_done") ok = Life::todoDone(text, num).length() > 0;
      else if (name == "todo_clear") Life::todoClear();
      else if (name == "event_add") ok = Life::eventAdd(text, date);
      else if (name == "event_remove") ok = Life::eventRemove(text);
      else if (name == "water") Life::water();
      else if (name == "mood_note") Life::moodNote(text);
      else if (name == "quiet") quietUntil = millis() + (uint32_t)constrain(num > 0 ? num : 60, 5, 720) * 60000UL;
      else if (name == "quiet_off") quietUntil = 0;
      else if (name == "game_start") game = text.length() ? text : String("a game");
      else if (name == "game_end") game = "";
      else if (name == "set_goal") Life::setGoal(text, num);
      else ok = false;
      Serial.printf("[life] %s(%s%s%s) %s\n", name.c_str(), text.c_str(), date.length() ? " " : "", date.c_str(), ok ? "ok" : "skipped");
    }
  }

  inline void eventFallback(uint8_t kind) {
    if (kind == IN_MORNING) morningGreeting();
    else if (kind == IN_BEDTIME) { sayPhrase(PH_GOODNIGHT, SND_YAWN); pendingAction = "sleep_night"; }
    else if (kind == IN_FOCUS) speak(focusDoneText(S().breakMin), MD_EXCITED, SND_HAPPY, true);
    else if (kind == IN_RETURN) sayPhrase(PH_GREET + random(3), SND_HAPPY);
    else if (kind == IN_SAY) sayTts(sayText, sayMood, saySound);
  }

  inline void endLiveListen() {
    bool hands = handsListen;
    listening = false;
    liveTurn = false;
    handsListen = false;
    Live::mute();
    schedRest(200);
    if (hands) {
      if (handsMiss < 6) handsMiss++;
      handsAfter = millis() + 2000UL * handsMiss;
    } else if (listenManual) Audio::play(SND_LISTEN_END);
  }

  inline void liveListenTick(uint32_t now) {
    if (Live::talking) return;
    uint32_t lv = Mic::lastVoiceMs;
    bool heard = lv && (int32_t)(lv - liveListenAt) > 0;
    uint32_t quiet = now - (heard ? lv : liveListenAt);
    uint32_t limit = heard ? (handsListen ? 6000 : 12000) : (handsListen ? 3500 : listenManual ? 8000 : 7000);
    if (quiet > limit || (!listenManual && now - liveListenAt > 60000)) endLiveListen();
  }

  inline void liveFallback() {
    if (listening && liveTurn) {
      liveTurn = false;
      handsListen = false;
      listenManual = true;
      if (!Mic::takeStream()) { listening = false; sayError(0); }
      return;
    }
    if (thinking && liveAsking) {
      liveAsking = false;
      bool ok = inFlight == IN_SAY ? false : liveAskEvent ? Cloud::askEvent(liveAsk, context()) : Cloud::askText(liveAsk, context());
      if (!ok) {
        thinking = false;
        uint8_t kind = inFlight;
        inFlight = IN_NONE;
        if (kind) eventFallback(kind);
        else sayError(Live::lastCode);
      }
    }
  }

  inline void liveSpeak() {
    if (liveTurn) Mic::streamOn = false;
    listening = false;
    liveTurn = false;
    handsListen = false;
    thinking = false;
    liveAsking = false;
    wantFollowUp = false;
    markSpeech(90000);
  }

  inline void liveReply(const ChatReply& r) {
    if (r.live == 1) {
      if (r.mood.length()) feel(moodFromName(r.mood), 10000);
      applySettings(r.settings);
      applyCalls(r.calls);
      doAction(r);
      return;
    }
    uint8_t kind = inFlight;
    if (r.silent) {
      if (r.heard.length()) Serial.printf("[you] %s\n[chat] not meant for PU, staying quiet\n", r.heard.c_str());
      if (thinking && liveAsking && !liveSilentAt) liveSilentAt = millis();
      return;
    }
    inFlight = IN_NONE;
    thinking = false;
    liveAsking = false;
    if (handsTurnLive) { handsCount++; handsTurnLive = false; }
    handsMiss = 0;
    lastHeard = r.heard;
    lastSaid = r.say;
    Serial.printf("[you] %s\n[pu] %s\n", kind ? "(PU started this)" : r.heard.c_str(), r.say.c_str());
    if (r.say.length() && kind != IN_SAY) Cloud::remember(kind ? String("(PU started)") : (r.heard.length() ? r.heard : String("(voice)")), r.say);
    happy = min(100.0f, happy + 6);
    if (kind) bored = max(0.0f, bored - 20.0f);
    else {
      touched();
      Life::chat();
      if (Life::addBond(2)) levelPending = true;
    }
    if (kind == IN_BEDTIME && mode != M_SLEEP) pendingAction = "sleep_night";
    wantFollowUp = kind != IN_SAY && Live::active() && mode != M_SLEEP && !pendingAction.startsWith("sleep");
  }

  inline void handleReply(const ChatReply& r) {
    thinking = false;
    uint8_t kind = inFlight;
    inFlight = IN_NONE;
    if (r.ok && r.silent) {
      Serial.println("[chat] not meant for PU, staying quiet");
      handsAfter = millis() + 4000;
      followUps = 0;
      schedRest(200);
      return;
    }
    if (!r.ok) {
      Serial.printf("[chat] error: %s\n", r.error.c_str());
      schedRest(200);
      followUps = 0;
      if (kind) eventFallback(kind);
      else sayError(r.code);
      return;
    }
    lastHeard = r.heard;
    lastSaid = r.say;
    Serial.printf("[you] %s\n[pu] %s  (mood %s, action %s)\n", kind ? "(PU started this)" : r.heard.c_str(), r.say.c_str(), r.mood.c_str(), r.action.c_str());
    markSpeech();
    happy = min(100.0f, happy + 6);
    if (kind) bored = max(0.0f, bored - 20.0f);
    else {
      touched();
      Life::chat();
      if (Life::addBond(2)) levelPending = true;
    }
    feel(moodFromName(r.mood), 10000);
    applySettings(r.settings);
    applyCalls(r.calls);
    doAction(r);
    if (kind == IN_BEDTIME && mode != M_SLEEP) pendingAction = "sleep_night";
    int maxFollow = game.length() ? 8 : 3;
    wantFollowUp = r.expectReply && followUps < maxFollow;
  }

  inline void onArrive(uint32_t awayMs) {
    if (mode == M_SLEEP) {
      if (nap) wakeUp();
      return;
    }
    if (mode == M_FOCUS || millis() < busyUntil) return;
    if (greetPending) {
      greetPending = false;
      lastGreet = millis();
      morning();
      return;
    }
    if (awayMs > 120000 && millis() - lastGreet > 20UL * 60000UL) {
      lastGreet = millis();
      gGreet();
      Audio::play(SND_HELLO);
      feel(MD_HAPPY, 6000);
      happy = min(100.0f, happy + 8);
      if (!S().chatty || isQuiet() || awayMs <= 10UL * 60000UL) return;
      String p = "WELCOME BACK: " + S().name + " just came back to the desk after about " + String(awayMs / 60000) +
                 " minutes away. Welcome them back in one short, warm sentence, and maybe ask one tiny question.";
      if (awayMs < 45UL * 60000UL || !askEvent(IN_RETURN, p)) sayPhrase(PH_GREET + random(3), SND_HAPPY);
    } else if (millis() > busyUntil) {
      gLookUp();
    }
  }

  inline void sense() {
    uint32_t now = millis();
    int d = Body::dist;
    bool valid = Body::online() && d > 3 && d < 400;
    bool still = now > busyUntil && nSteps == 0 && !dancing;
    if (valid && still) {
      if (abs(d - refDist) > 4) { refDist = d; distMoveMs = now; }
      if (d < 6 && prevDist > 15 && now - lastStartle > 8000 && mode != M_SLEEP && !listening) startle();
      prevDist = d;
    }
    bool near = valid && d <= PRESENT_CM && now - distMoveMs < 10UL * 60000UL;
    bool voice = Mic::lastVoiceMs && now - Mic::lastVoiceMs < 30000;
    bool p = near || voice || (lastInteract && now - lastInteract < 60000);
    if (p) {
      if (!present) onArrive(lastPresent ? now - lastPresent : 3600000UL);
      present = true;
      lastPresent = now;
    } else if (now - lastPresent > 20000) {
      present = false;
    }

    bool tilted = Body::online() && (abs(Body::roll) > 40 || abs(Body::pitch) > 40) && !Body::walking && !dancing && now > busyUntil;
    if (tilted) {
      if (!tiltSince) tiltSince = now;
      else if (now - tiltSince > 600 && now - lastWhee > 10000) {
        lastWhee = now;
        touched();
        if (mode == M_SLEEP && nap) wakeUp(true);
        if (mode != M_SLEEP) { Audio::play(SND_WHEE); feel(MD_SURPRISED, 3000); }
      }
    } else {
      tiltSince = 0;
    }

    bool bodyHears = Body::online() && Body::sound > 70;
    if (MUSIC_DANCE && mode == M_AWAKE && !isQuiet() && !dancing && !listening && !thinking && !expectSpeech &&
        Mic::musicLike() && bodyHears && now - lastMusicDance > 60000) {
      lastMusicDance = now;
      startDance(20);
      feel(MD_EXCITED, 20000);
    }
  }

  inline void hsv(float h, uint8_t& r, uint8_t& g, uint8_t& b) {
    float x = h * 6;
    int i = (int)x % 6;
    float f = x - (int)x;
    uint8_t q = 255 * (1 - f), t = 255 * f;
    switch (i) {
      case 0: r = 255; g = t; b = 0; break;
      case 1: r = q; g = 255; b = 0; break;
      case 2: r = 0; g = 255; b = t; break;
      case 3: r = 0; g = q; b = 255; break;
      case 4: r = t; g = 0; b = 255; break;
      default: r = 255; g = 0; b = q; break;
    }
  }

  inline void lights() {
    uint32_t now = millis();
    if (mode == M_SLEEP) { Body::light(0, 0, 0); return; }
    uint8_t r = 0, g = 0, b = 0;
    float k = 1;
    bool waitLive = listening && liveTurn && Mic::lastVoiceMs && (int32_t)(Mic::lastVoiceMs - liveListenAt) > 0 && now - Mic::lastVoiceMs > 700;
    if (listening && !waitLive) { r = 0; g = 255; b = 255; }
    else if (thinking || waitLive) { r = g = b = 255; k = 0.3f + 0.7f * (0.5f + 0.5f * sinf(now / 120.0f)); }
    else if (Audio::pcmPlaying) { r = 0; g = 220; b = 255; k = 0.15f + 0.85f * min(1.0f, Audio::level * 1.6f); }
    else if (dancing) { hsv(fmodf(now / 1500.0f, 1.0f), r, g, b); }
    else {
      Mood m = mood();
      float period = MOOD_PERIOD[m];
      if (mode == M_FOCUS) { r = 0; g = 30; b = 255; period = 6; }
      else if (mode == M_BREAK) { r = 0; g = 255; b = 80; period = 3; }
      else { r = MOOD_RGB[m][0]; g = MOOD_RGB[m][1]; b = MOOD_RGB[m][2]; }
      k = 0.25f + 0.75f * (0.5f + 0.5f * sinf(TWO_PI * now / 1000.0f / period));
    }
    float dim = isNight() ? 0.35f : 1.0f;
    if (mode == M_FOCUS) dim *= 0.4f;
    Body::light(r * k * dim, g * k * dim, b * k * dim);
  }

  inline void statusLed() {
    if (listening) rgbLedWrite(PIN_RGB, 0, 0, 40);
    else if (thinking) rgbLedWrite(PIN_RGB, 30, 30, 30);
    else if (!Cloud::online()) rgbLedWrite(PIN_RGB, 40, 0, 0);
    else if (!Body::online()) rgbLedWrite(PIN_RGB, 40, 20, 0);
    else rgbLedWrite(PIN_RGB, 0, mode == M_SLEEP ? 2 : 12, 0);
  }

  inline void needs() {
    if (mode == M_SLEEP) {
      energy = min(100.0f, energy + 0.03f);
      bored = 0;
    } else {
      energy += (energyTarget() - energy) * 0.002f;
      if (mode == M_AWAKE) bored = min(100.0f, bored + (present ? 0.08f : 0.03f));
    }
    happy += (55 - happy) * 0.0015f;
    uint8_t v = S().volume;
    Audio::volume = isNight() ? v / 2 : v;
  }

  inline void prewarm() {
    uint32_t now = millis();
    if ((int32_t)(now - nextPrewarm) < 0 || !VoiceCache::ok || !Cloud::canTalk() || Cloud::busy || Cloud::voiceLimited() || Live::active()) return;
    if (listening || thinking || expectSpeech || Audio::isBusy()) return;
    nextPrewarm = now + 150000;
    const int total = PH_COUNT + 2;
    for (int tries = 0; tries < total; tries++) {
      int i = prewarmIdx;
      prewarmIdx = (prewarmIdx + 1) % total;
      String text;
      Mood m;
      if (i < PH_COUNT) { text = fmt(PHRASES[i].text); m = (Mood)PHRASES[i].mood; }
      else if (i == PH_COUNT) { text = focusText(S().focusMin); m = MD_HAPPY; }
      else { text = focusDoneText(S().breakMin); m = MD_EXCITED; }
      const char* st = Cloud::styleFor(MOOD_NAMES[m]);
      uint32_t k = VoiceCache::key(text, st);
      if (!VoiceCache::has(k)) {
        Cloud::say(text, st, k, Cloud::F_CACHE | Cloud::F_SILENT);
        return;
      }
    }
    nextPrewarm = now + 10UL * 60000UL;
  }

  inline String checkInPrompt() {
    int m = minuteNow();
    if (Life::today.day && moodAskDay != Life::today.day && !Life::today.mood.length() && m >= 14 * 60) {
      moodAskDay = Life::today.day;
      return "CHECK-IN: kindly ask " + S().name + " how their day is going and how they feel. When they answer, save a short mood_note.";
    }
    uint8_t t = checkInTurn++ % 4;
    if (t == 0 && Life::nTodos) return String("CHECK-IN: gently ask about one item on the to-do list, and offer a focus session if it fits.");
    if (t == 1) return String("CHECK-IN: share one surprising, very short fun fact about science, space, robots or electronics that fits what you know about the user, then ask one tiny question.");
    if (t == 2) return String("CHECK-IN: ask what they are working on right now in a curious, friendly way, using what you remember if it helps.");
    return String("CHECK-IN: offer a quick two-minute game in one sentence: a riddle, a quiz, would-you-rather or a word chain.");
  }

  inline void routines() {
    uint32_t now = millis();
    struct tm t;
    if (Cloud::localTime(t)) {
      int m = t.tm_hour * 60 + t.tm_min;
      bool night = isNightAt(m);
      if (!night && morningDay != t.tm_yday) {
        morningDay = t.tm_yday;
        bedtimeDone = false;
        lastWater = lastStretch = lastEyes = now;
        bool early = (m - wakeMin() + 1440) % 1440 < 240;
        if (mode == M_SLEEP && !nap && early) wakeUp();
        greetPending = early && Settings::prefs.getULong("briefDay", 0) != (uint32_t)Life::todayNum();
      }
      if (greetPending && present && mode == M_AWAKE && now > busyUntil && !expectSpeech && !thinking) {
        greetPending = false;
        lastGreet = now;
        morning();
      }
      if (night && !bedtimeDone && (mode == M_AWAKE || mode == M_BREAK) && !expectSpeech && !thinking && !listening && now - lastInteract > 180000) {
        bedtimeDone = true;
        bedtime();
      }
      if (night && mode == M_AWAKE && now - lastInteract > 5UL * 60000UL && !Audio::isBusy() && pendingAction.length() == 0 && !thinking) {
        goSleep(false);
      }
    }

    if (!bootAnnounced && Cloud::online() && (Cloud::timeValid() || now > 20000) && now > busyUntil && !expectSpeech && !thinking && !listening) {
      bootAnnounced = true;
      if (mode == M_AWAKE && !greetPending) sayPhrase(PH_ONLINE, SND_HELLO);
    }
    if (!bootAnnounced && !wifiWarned && now > 45000 && !Cloud::online()) {
      wifiWarned = true;
      if (!sayCachedOnly(PH_NO_WIFI)) Audio::play(SND_SAD);
    }
    Life::newDay();
    checkTimers();
    prewarm();
    if (game.length() && now - lastInteract > 10UL * 60000UL) game = "";
    bool idle = mode == M_AWAKE && now > busyUntil && !expectSpeech && !thinking && !listening && !dancing && Audio::quietFor(1000);
    if (levelPending && idle) {
      levelPending = false;
      startDance(5);
      feel(MD_LOVE, 8000);
      String p = "BOND LEVEL UP: you and " + S().name + " just reached bond level " + String(Life::level()) + " of 10 (" + Life::levelName() +
                 "). Celebrate it in one short, happy sentence. Use the love mood.";
      if (!askEvent(IN_LEVEL, p)) Audio::play(SND_LOVE);
    }
    if (CHECKIN_MIN && idle && present && S().chatty && !isQuiet() && !isNight() && (int32_t)(now - nextCheckIn) >= 0) {
      nextCheckIn = now + (uint32_t)max(5L, (long)CHECKIN_MIN + random(-20, 21)) * 60000UL;
      if (now - lastInteract > 8UL * 60000UL) askEvent(IN_CHECKIN, checkInPrompt());
    }

    if (mode == M_AWAKE && !present && now - lastPresent > S().napMin * 60000UL && !Audio::isBusy() && !thinking && !expectSpeech) {
      goSleep(true);
    }
    if (mode == M_SLEEP && nap && now - lastSnore > 180000) {
      lastSnore = now;
      Audio::play(SND_SNORE);
    }

    if (mode == M_FOCUS && (int32_t)(now - focusEnd) >= 0) focusDone();
    if (mode == M_BREAK && (int32_t)(now - breakEnd) >= 0) {
      mode = M_AWAKE;
      sayPhrase(PH_BREAK_OVER, SND_REMIND);
    }

    bool canRemind = mode == M_AWAKE && present && !isQuiet() && now > busyUntil && !expectSpeech && !thinking && !listening && !dancing;
    if (canRemind && now - lastReminder > 180000) {
      if (S().waterMin && now - lastWater > S().waterMin * 60000UL) { lastWater = now; remind(PH_WATER, 3); }
      else if (S().stretchMin && now - lastStretch > S().stretchMin * 60000UL) { lastStretch = now; remind(PH_STRETCH, 3); }
      else if (S().eyesMin && now - lastEyes > S().eyesMin * 60000UL) { lastEyes = now; remind(PH_EYES, 2); }
    }

    if (HAS_BATTERY_SENSE && now - lastBat > 30000) {
      lastBat = now;
      batV = analogReadMilliVolts(PIN_BAT) * 2 / 1000.0f;
      if (batV > 2.5f && batV < 3.45f && now - lastLowBat > 15UL * 60000UL && mode != M_SLEEP) {
        lastLowBat = now;
        feel(MD_SAD, 8000);
        sayPhrase(PH_BATTERY, SND_SAD);
      }
    }
  }

  inline void idleTick() {
    uint32_t now = millis();
    if (now < nextIdle || now < busyUntil || nSteps) return;
    float lazy = energy < 40 ? 1.8f : 1.0f;
    nextIdle = now + (uint32_t)(random(7000, 20000) * lazy);
    if (mode == M_FOCUS) {
      if (random(100) < 15) gLook(random(2) ? 1 : -1);
      return;
    }
    int r = random(100);
    if (present) {
      if (isQuiet()) {
        if (r < 30) gLookUp();
        else if (r < 45) gLook(random(2) ? 1 : -1);
        return;
      }
      if (bored > 75 && mode == M_AWAKE) {
        Audio::play(SND_BABBLE);
        gWiggle();
        feel(MD_EXCITED, 4000);
        bored = 45;
        if (S().chatty && random(3) == 0) sayPhrase(PH_BORED + random(3), SND_CURIOUS);
        return;
      }
      if (r < 30) { gLookUp(); if (random(4) == 0) Audio::play(SND_CURIOUS); }
      else if (r < 50) gLook(random(2) ? 1 : -1);
      else if (r < 58) gTilt();
      else if (r < 64 && mood() == MD_HAPPY) { Audio::play(SND_GIGGLE); gNod(); }
      else if (r < 70 && isNight()) Audio::play(SND_YAWN);
    } else {
      if (r < 20) gLookAround();
      else if (r < 28 && bored > 50) Audio::play(SND_SAD);
    }
  }

  inline void resync() {
    Body::lastL[0] = -1;
    Body::act(1);
    if (mode == M_SLEEP) sched(1500, "E,0,0");
  }

  inline void onEvent(uint8_t e) {
    switch (e) {
      case EV_TAP:
      case EV_LOGO:
        petted();
        break;
      case EV_DTAP:
      case EV_BTN_AB:
        touched();
        if (mode == M_SLEEP) wakeUp();
        else tellTimeWeather();
        break;
      case EV_HOLD_START:
        startListening(true);
        break;
      case EV_LOGO_LONG:
        startListening(false);
        break;
      case EV_HOLD_END:
        if (listening && listenManual) {
          if (liveTurn) Live::mute();
          else if (listenAt) { listening = false; listenAt = 0; schedRest(100); }
          else Mic::stop();
        }
        break;
      case EV_LIVE_SPEAK:
        liveSpeak();
        break;
      case EV_LIVE_FAIL:
        liveFallback();
        break;
      case EV_LIVE_END:
        if (listening && liveTurn) endLiveListen();
        if (thinking && liveAsking) liveFallback();
        break;
      case EV_REC_DONE:
        recDone();
        break;
      case EV_VOICE:
        if (handsReady(millis())) startListening(false, true);
        break;
      case EV_CLAP2:
        touched();
        if (mode == M_SLEEP) { if (nap) wakeUp(); }
        else if (mode != M_FOCUS && !listening && !thinking) { Audio::play(SND_HAPPY); startDance(12); feel(MD_EXCITED, 12000); }
        break;
      case EV_LOUD:
        if (mode == M_SLEEP) { if (nap) { wakeUp(true); Audio::play(SND_SURPRISE); } }
        else if (!dancing && !listening && !thinking && !expectSpeech) startle();
        break;
      case EV_BTN_A:
        touched();
        if (mode == M_FOCUS || mode == M_BREAK) stopFocus();
        else startFocus();
        break;
      case EV_BTN_B:
        touched();
        if (mode == M_SLEEP) wakeUp();
        else goSleep(!isNight());
        break;
      case EV_SHAKE:
        if (dancing || Body::walking || millis() < busyUntil + 800) break;
        if (listening || thinking || expectSpeech || (lastShake && millis() - lastShake < 5000)) break;
        lastShake = millis();
        touched();
        if (mode == M_SLEEP) wakeUp(true);
        Audio::play(SND_WHEE);
        Audio::play(SND_BABBLE);
        feel(MD_SURPRISED, 4000);
        break;
      case EV_BODY_READY:
        resync();
        break;
      case EV_WALK_DONE:
        busyUntil = 0;
        break;
      case EV_TTS_FAIL:
        sayError(Cloud::lastCode);
        break;
      case EV_GEO_DONE:
        if (Cloud::geoOk) {
          S().city = Cloud::geoName;
          Settings::changed();
          Serial.printf("[weather] location set to %s\n", S().city.c_str());
        } else if (Cloud::geoUser) {
          speak("Sorry, I couldn't find that city. Try saying the city and country.", MD_SAD, SND_ERROR);
        }
        break;
    }
  }

  inline void begin() {
    lastInteract = millis();
    nextIdle = millis() + 10000;
    Audio::volume = S().volume;
    Audio::play(SND_BOOT);
    Body::act(1);
    Body::icon(1);
  }

  inline void loop() {
    uint8_t e;
    while (xQueueReceive(gEvents, &e, 0) == pdTRUE) onEvent(e);
    ChatReply* rep;
    while (Cloud::pollReply(rep)) { handleReply(*rep); delete rep; }
    while (Live::next(rep)) { liveReply(*rep); delete rep; }

    uint32_t now = millis();
    runSteps();

    if (listening && listenAt && (int32_t)(now - listenAt) >= 0) {
      listenAt = 0;
      if (!Mic::start(!listenManual)) {
        listening = false;
        Audio::play(SND_ERROR);
        Serial.println("[pu] no PSRAM for recording. Set Tools > PSRAM > QSPI PSRAM");
      }
    }

    Mic::handsFree = handsReady(now);
    if (echoEnd && (int32_t)(now - echoEnd) >= 0) { echoEnd = 0; Mic::stop(); }

    if (listening && liveTurn) liveListenTick(now);

    bool gaveUp = liveSilentAt && now - liveSilentAt > 3500;
    if (thinking && liveAsking && (gaveUp || now - thinkStart > 15000)) {
      if (!gaveUp) Live::cmd(Live::C_CLOSE);
      liveSilentAt = 0;
      liveAsking = false;
      thinking = false;
      uint8_t kind = inFlight;
      inFlight = IN_NONE;
      schedRest(100);
      if (kind) eventFallback(kind);
      else if (!gaveUp) Audio::play(SND_ERROR);
    }
    now = millis();
    if (thinking && now - thinkStart > 75000) {
      thinking = false;
      if (!inFlight) Audio::play(SND_ERROR);
      inFlight = IN_NONE;
      schedRest(100);
    }

    now = millis();
    if (expectSpeech) {
      if (Audio::pcmPlaying) {
        sawSpeech = true;
        if (now - lastTalkNod > 1700 && nSteps == 0 && !dancing && !Body::walking && now > busyUntil) {
          lastTalkNod = now;
          schedHead(0, random(-8, 9), random(3, 11), 6);
        }
      }
      bool idleNow = !Cloud::ttsWorking && !Cloud::busy && !Audio::isBusy() && !Live::talking;
      if ((sawSpeech && idleNow) || (idleNow && now - speakStart > 2000) || now > speakDeadline) {
        expectSpeech = false;
        sawSpeech = false;
        if (!dancing && !Body::walking && mode != M_SLEEP && now > busyUntil) schedRest(300);
        if (wantFollowUp && mode != M_SLEEP && !dancing && !Body::walking) {
          wantFollowUp = false;
          if (!Live::active()) followUps++;
          startListening(false);
        } else {
          wantFollowUp = false;
        }
      }
    }

    if (dancing && (int32_t)(now - danceEnd) >= 0) stopDance();

    if (pendingAction.length() && !expectSpeech && !thinking && Audio::quietFor(400)) {
      String a = pendingAction;
      pendingAction = "";
      if (a == "sleep_night") goSleep(false);
      else if (a == "sleep_nap") goSleep(true);
      else if (a == "focus_start") startFocus(false, pendingMinutes);
    }

    if (Settings::dirty && ((Audio::quietFor(500) && !Mic::streamOn && !Live::talking) || now - Settings::dirtyAt > 60000)) Settings::save();
    if (now - lastSense >= 200) { lastSense = now; sense(); }
    if (now - lastLight >= 150) { lastLight = now; lights(); }
    if (now - lastSecond >= 1000) { lastSecond = now; needs(); routines(); statusLed(); }

    if (mode != M_SLEEP && !listening && !thinking && !expectSpeech && !dancing) idleTick();
  }
}
