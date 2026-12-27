#pragma once
#include <LittleFS.h>

namespace Life {
  const int MAX_FACTS = 40, MAX_TODOS = 15, MAX_EVENTS = 12, MAX_LEN = 140;

  struct Event { String text; int32_t day = 0; };
  struct Day { int32_t day = 0; uint16_t focusN = 0, focusMin = 0, water = 0, chats = 0, pets = 0; String mood; };

  inline String facts[MAX_FACTS];
  inline int nFacts = 0;
  inline String todos[MAX_TODOS];
  inline int nTodos = 0;
  inline Event events[MAX_EVENTS];
  inline int nEvents = 0;
  inline Day today, yday;
  inline int streak = 0, bestStreak = 0, focusGoal = DEF_FOCUS_GOAL, waterGoal = DEF_WATER_GOAL;
  inline int32_t streakDay = 0, firstDay = 0;
  inline uint32_t bond = 0, totalChats = 0, totalFocusMin = 0, lastSave = 0;
  inline bool dirty = false;

  inline const char* MONTHS[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  inline const char* WEEKDAYS[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

  inline int32_t dayNum(int y, int m, int d) {
    y -= m <= 2;
    int32_t era = (y >= 0 ? y : y - 399) / 400;
    int32_t yoe = y - era * 400;
    int32_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int32_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
  }

  inline void civil(int32_t z, int& y, int& m, int& d) {
    z += 719468;
    int32_t era = (z >= 0 ? z : z - 146096) / 146097;
    int32_t doe = z - era * 146097;
    int32_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int32_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int32_t mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y = yoe + era * 400 + (m <= 2);
  }

  inline int32_t todayNum() {
    struct tm t;
    if (!Cloud::localTime(t)) return 0;
    return dayNum(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
  }

  inline int32_t parseDate(const String& s) {
    if (s.length() < 10 || s[4] != '-' || s[7] != '-') return 0;
    int y = s.substring(0, 4).toInt(), m = s.substring(5, 7).toInt(), d = s.substring(8, 10).toInt();
    if (y < 2020 || y > 2200 || m < 1 || m > 12 || d < 1 || d > 31) return 0;
    int32_t n = dayNum(y, m, d);
    int yy, mm, dd;
    civil(n, yy, mm, dd);
    return (yy == y && mm == m && dd == d) ? n : 0;
  }

  inline String dateText(int32_t n) {
    int y, m, d;
    civil(n, y, m, d);
    return String(WEEKDAYS[((n % 7) + 11) % 7]) + " " + String(d) + " " + MONTHS[m - 1] + " " + String(y);
  }

  inline String isoDate(int32_t n) {
    int y, m, d;
    civil(n, y, m, d);
    char b[12];
    snprintf(b, sizeof(b), "%04d-%02d-%02d", y, m, d);
    return String(b);
  }

  inline String clean(String s) {
    s.trim();
    if (s.length() > MAX_LEN) s = s.substring(0, MAX_LEN);
    return s;
  }

  inline String low(String s) {
    s.toLowerCase();
    s.trim();
    return s;
  }

  inline bool wordChar(uint8_t c) { return isalnum(c) || c >= 128; }

  inline int score(const String& item, const String& key) {
    String a = low(item), k = low(key);
    if (!k.length() || !a.length()) return 0;
    if (a == k) return 100;
    if (a.indexOf(k) >= 0) return 60;
    if (k.indexOf(a) >= 0) return 50;
    int hit = 0, total = 0;
    unsigned i = 0, n = k.length();
    while (i < n) {
      while (i < n && !wordChar((uint8_t)k[i])) i++;
      unsigned j = i;
      while (j < n && wordChar((uint8_t)k[j])) j++;
      int w = j - i;
      if (w >= 3) {
        total += w;
        if (a.indexOf(k.substring(i, j)) >= 0) hit += w;
      }
      i = j;
    }
    if (!total || !hit || hit * 2 <= total) return 0;
    return 10 + hit * 30 / total;
  }

  inline int best(const String* arr, int n, const String& key) {
    int bi = -1, bs = 0;
    for (int i = 0; i < n; i++) {
      int s = score(arr[i], key);
      if (s > bs) { bs = s; bi = i; }
    }
    return bi;
  }

  inline void removeAt(String* arr, int& n, int i) {
    for (int k = i; k < n - 1; k++) arr[k] = arr[k + 1];
    arr[--n] = "";
  }

  inline int level() {
    int l = 1;
    while (l < 10 && bond >= (uint32_t)(20 * l * l)) l++;
    return l;
  }

  inline const char* levelName() {
    int l = level();
    if (l <= 2) return "new friends";
    if (l <= 4) return "buddies";
    if (l <= 6) return "good friends";
    if (l <= 8) return "close friends";
    return "best friends";
  }

  inline bool addBond(int n) {
    int before = level();
    bond += n;
    dirty = true;
    return level() > before;
  }

  inline int daysTogether() {
    int32_t t = todayNum();
    return (t && firstDay) ? (int)(t - firstDay + 1) : 1;
  }

  inline int currentStreak() {
    int32_t t = todayNum();
    if (!t || !streakDay) return streak;
    return (t - streakDay <= 1) ? streak : 0;
  }

  inline bool remember(const String& text) {
    String t = clean(text);
    if (t.length() < 4) return false;
    String lt = low(t);
    for (int i = 0; i < nFacts; i++) {
      if (score(facts[i], t) >= 50) {
        String keep = low(facts[i]).indexOf(lt) >= 0 ? facts[i] : t;
        for (int k = i; k < nFacts - 1; k++) facts[k] = facts[k + 1];
        facts[nFacts - 1] = keep;
        dirty = true;
        return true;
      }
    }
    if (nFacts >= MAX_FACTS) removeAt(facts, nFacts, 0);
    facts[nFacts++] = t;
    dirty = true;
    return true;
  }

  inline int forget(const String& text) {
    String k = clean(text);
    if (k == "*") {
      int n = nFacts;
      while (nFacts) removeAt(facts, nFacts, nFacts - 1);
      dirty = true;
      return n;
    }
    int removed = 0;
    for (int i = nFacts - 1; i >= 0; i--) {
      if (score(facts[i], k) >= 40) { removeAt(facts, nFacts, i); removed++; }
    }
    if (removed) dirty = true;
    return removed;
  }

  inline bool todoAdd(const String& text) {
    String t = clean(text);
    if (t.length() < 2) return false;
    for (int i = 0; i < nTodos; i++) if (score(todos[i], t) >= 50) return true;
    if (nTodos >= MAX_TODOS) return false;
    todos[nTodos++] = t;
    dirty = true;
    return true;
  }

  inline String todoDone(const String& text, int number) {
    int i = (number >= 1 && number <= nTodos) ? number - 1 : best(todos, nTodos, text);
    if (i < 0) return "";
    String done = todos[i];
    removeAt(todos, nTodos, i);
    dirty = true;
    return done;
  }

  inline void todoClear() {
    while (nTodos) removeAt(todos, nTodos, nTodos - 1);
    dirty = true;
  }

  inline void dropPastEvents(int32_t t) {
    for (int i = nEvents - 1; i >= 0; i--) {
      if (events[i].day < t) {
        for (int k = i; k < nEvents - 1; k++) events[k] = events[k + 1];
        events[--nEvents] = Event();
        dirty = true;
      }
    }
  }

  inline bool eventAdd(const String& text, const String& date) {
    String t = clean(text);
    int32_t d = parseDate(date), now = todayNum();
    if (t.length() < 2 || !d || (now && d < now)) return false;
    for (int i = 0; i < nEvents; i++) {
      if (score(events[i].text, t) >= 50) {
        for (int k = i; k < nEvents - 1; k++) events[k] = events[k + 1];
        events[--nEvents] = Event();
        break;
      }
    }
    if (nEvents >= MAX_EVENTS) return false;
    int pos = nEvents;
    while (pos > 0 && events[pos - 1].day > d) { events[pos] = events[pos - 1]; pos--; }
    events[pos].text = t;
    events[pos].day = d;
    nEvents++;
    dirty = true;
    return true;
  }

  inline bool eventRemove(const String& text) {
    int bi = -1, bs = 0;
    for (int i = 0; i < nEvents; i++) {
      int s = score(events[i].text, text);
      if (s > bs) { bs = s; bi = i; }
    }
    if (bi < 0) return false;
    for (int k = bi; k < nEvents - 1; k++) events[k] = events[k + 1];
    events[--nEvents] = Event();
    dirty = true;
    return true;
  }

  inline bool forgetAt(int i) {
    if (i < 0 || i >= nFacts) return false;
    removeAt(facts, nFacts, i);
    dirty = true;
    return true;
  }

  inline bool eventRemoveAt(int i) {
    if (i < 0 || i >= nEvents) return false;
    for (int k = i; k < nEvents - 1; k++) events[k] = events[k + 1];
    events[--nEvents] = Event();
    dirty = true;
    return true;
  }

  inline String eventShort(int i) {
    int32_t t = todayNum();
    int left = t ? (int)(events[i].day - t) : -1;
    String o = events[i].text + " · " + dateText(events[i].day);
    if (left == 0) o += " · today";
    else if (left == 1) o += " · tomorrow";
    else if (left > 1) o += " · in " + String(left) + " days";
    return o;
  }

  inline bool newDay() {
    int32_t t = todayNum();
    if (!t) return false;
    if (!firstDay) { firstDay = t; dirty = true; }
    if (today.day == t) return false;
    if (today.day == 0) {
      today.day = t;
      dirty = true;
      dropPastEvents(t);
      return false;
    }
    yday = (today.day == t - 1) ? today : Day();
    today = Day();
    today.day = t;
    dropPastEvents(t);
    dirty = true;
    return true;
  }

  inline void chat() { today.chats++; totalChats++; dirty = true; }

  inline bool pet() {
    today.pets++;
    dirty = true;
    return today.pets <= 15 ? addBond(1) : false;
  }

  inline bool water() {
    today.water++;
    dirty = true;
    return today.water == (uint16_t)waterGoal;
  }

  inline void moodNote(const String& m) {
    String t = clean(m);
    if (t.length() > 40) t = t.substring(0, 40);
    if (t.length()) { today.mood = t; dirty = true; }
  }

  inline bool focusDone(int minutes) {
    newDay();
    today.focusN++;
    today.focusMin += minutes;
    totalFocusMin += minutes;
    int32_t t = today.day;
    if (t && streakDay != t) {
      streak = (streakDay && t - streakDay == 1) ? streak + 1 : 1;
      streakDay = t;
      if (streak > bestStreak) bestStreak = streak;
    }
    dirty = true;
    return addBond(5);
  }

  inline void setGoal(const String& what, int n) {
    String w = low(what);
    if (n < 1) return;
    if (w.indexOf("water") >= 0) waterGoal = constrain(n, 1, 20);
    else focusGoal = constrain(n, 1, 16);
    dirty = true;
  }

  inline String listText(const String* arr, int n, const char* none) {
    if (!n) return String(none);
    String o;
    for (int i = 0; i < n; i++) {
      if (i) o += "; ";
      o += String(i + 1) + ". " + arr[i];
    }
    return o;
  }

  inline String eventsText(int withinDays = 400) {
    int32_t t = todayNum();
    String o;
    for (int i = 0; i < nEvents; i++) {
      int left = t ? (int)(events[i].day - t) : -1;
      if (t && left > withinDays) continue;
      if (o.length()) o += "; ";
      o += events[i].text + " on " + dateText(events[i].day);
      if (left == 0) o += ", today";
      else if (left == 1) o += ", tomorrow";
      else if (left > 1) o += ", in " + String(left) + " days";
    }
    return o.length() ? o : String("none");
  }

  inline String dayText(const Day& d) {
    String o = String(d.focusN) + " of " + String(focusGoal) + " focus sessions (" + String(d.focusMin) + " min), " +
               String(d.water) + " of " + String(waterGoal) + " glasses of water, " + String(d.chats) + " chats";
    if (d.mood.length()) o += ", mood: " + d.mood;
    return o;
  }

  inline String context(const String& name) {
    String c = "PU LIFE. What you remember about " + name + ": " + listText(facts, nFacts, "nothing yet") + ". ";
    c += "To-do list: " + listText(todos, nTodos, "empty") + ". ";
    c += "Upcoming events: " + eventsText() + ". ";
    c += "Today so far: " + dayText(today) + ". ";
    if (yday.day) c += "Yesterday: " + dayText(yday) + ". ";
    c += "Focus streak: " + String(currentStreak()) + " days (best " + String(bestStreak) + "). ";
    c += "You and " + name + " have been together " + String(daysTogether()) + " days, bond level " + String(level()) + " of 10 (" + levelName() + ").";
    return c;
  }

  inline String summary() {
    return "memories " + String(nFacts) + ", to-dos " + String(nTodos) + ", events " + String(nEvents) + ", streak " + String(currentStreak()) +
           ", bond level " + String(level()) + " (" + String(bond) + " pts), day " + String(daysTogether());
  }

  inline void putDay(JsonDocument& d, const char* k, const Day& y) {
    JsonArray a = d[k].to<JsonArray>();
    a.add(y.day); a.add(y.focusN); a.add(y.focusMin); a.add(y.water); a.add(y.chats); a.add(y.pets); a.add(y.mood);
  }

  inline Day getDay(JsonArray a) {
    Day y;
    if (a.size() < 7) return y;
    y.day = a[0] | 0; y.focusN = a[1] | 0; y.focusMin = a[2] | 0; y.water = a[3] | 0; y.chats = a[4] | 0; y.pets = a[5] | 0;
    y.mood = a[6] | "";
    return y;
  }

  inline String toJson() {
    JsonDocument d;
    d["v"] = 1;
    JsonArray f = d["facts"].to<JsonArray>();
    for (int i = 0; i < nFacts; i++) f.add(facts[i]);
    JsonArray t = d["todos"].to<JsonArray>();
    for (int i = 0; i < nTodos; i++) t.add(todos[i]);
    JsonArray e = d["events"].to<JsonArray>();
    for (int i = 0; i < nEvents; i++) {
      JsonArray x = e.add<JsonArray>();
      x.add(events[i].text);
      x.add(events[i].day);
    }
    putDay(d, "today", today);
    putDay(d, "yday", yday);
    d["streak"] = streak; d["best"] = bestStreak; d["sday"] = streakDay; d["first"] = firstDay;
    d["bond"] = bond; d["chats"] = totalChats; d["fmin"] = totalFocusMin; d["fgoal"] = focusGoal; d["wgoal"] = waterGoal;
    String s;
    serializeJson(d, s);
    return s;
  }

  inline bool fromJson(const char* js, size_t n) {
    JsonDocument d;
    if (deserializeJson(d, js, n)) return false;
    nFacts = nTodos = nEvents = 0;
    for (JsonVariant v : d["facts"].as<JsonArray>()) if (nFacts < MAX_FACTS && v.is<const char*>()) facts[nFacts++] = v.as<const char*>();
    for (JsonVariant v : d["todos"].as<JsonArray>()) if (nTodos < MAX_TODOS && v.is<const char*>()) todos[nTodos++] = v.as<const char*>();
    for (JsonArray x : d["events"].as<JsonArray>()) {
      if (nEvents >= MAX_EVENTS || x.size() < 2) continue;
      events[nEvents].text = x[0] | "";
      events[nEvents].day = x[1] | 0;
      if (events[nEvents].text.length() && events[nEvents].day) nEvents++;
    }
    today = getDay(d["today"].as<JsonArray>());
    yday = getDay(d["yday"].as<JsonArray>());
    streak = d["streak"] | 0; bestStreak = d["best"] | 0; streakDay = d["sday"] | 0; firstDay = d["first"] | 0;
    bond = d["bond"] | 0; totalChats = d["chats"] | 0; totalFocusMin = d["fmin"] | 0;
    focusGoal = d["fgoal"] | DEF_FOCUS_GOAL; waterGoal = d["wgoal"] | DEF_WATER_GOAL;
    return true;
  }

  inline void save() {
    lastSave = millis();
    if (!VoiceCache::ok) { dirty = false; return; }
    String s = toJson();
    File o = LittleFS.open("/life.tmp", "w");
    if (!o) return;
    size_t w = o.write((const uint8_t*)s.c_str(), s.length());
    o.close();
    if (w != s.length()) return;
    LittleFS.remove("/life.json");
    LittleFS.rename("/life.tmp", "/life.json");
    dirty = false;
  }

  inline void load() {
    if (!VoiceCache::ok) return;
    const char* p = LittleFS.exists("/life.json") ? "/life.json" : LittleFS.exists("/life.tmp") ? "/life.tmp" : nullptr;
    if (!p) return;
    File f = LittleFS.open(p, "r");
    if (!f) return;
    size_t n = f.size();
    if (n == 0 || n > 65536) { f.close(); return; }
    char* buf = (char*)malloc(n + 1);
    if (!buf) { f.close(); return; }
    size_t got = f.read((uint8_t*)buf, n);
    f.close();
    buf[got] = 0;
    bool ok = fromJson(buf, got);
    free(buf);
    Serial.printf("[life] %s: %s\n", ok ? "loaded" : "file damaged, starting fresh", summary().c_str());
  }

  inline void reset() {
    nFacts = nTodos = nEvents = 0;
    today = Day(); yday = Day();
    streak = bestStreak = 0; streakDay = firstDay = 0;
    bond = totalChats = totalFocusMin = 0;
    focusGoal = DEF_FOCUS_GOAL; waterGoal = DEF_WATER_GOAL;
    dirty = true;
    newDay();
  }

  inline void begin() { load(); }

  inline void loop() {
    if (!dirty || millis() - lastSave < 5000) return;
    if (millis() - lastSave < 180000 && (!Audio::quietFor(800) || Mic::streamOn || Mic::recording)) return;
    save();
  }
}
