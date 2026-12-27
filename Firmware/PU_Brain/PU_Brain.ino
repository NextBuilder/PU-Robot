#include "config.h"
#include "defaults.h"
#include "events.h"
#include "settings.h"
#include "body.h"
#include "audio.h"
#include "voicecache.h"
#include "mic.h"
#include "touch.h"
#include "cloud.h"
#include "live.h"
#include "life.h"
#include "brain.h"
#include "web.h"
#include "console.h"

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println("\n=== PU brain starting ===");
  gEvents = xQueueCreate(24, sizeof(uint8_t));
  rgbLedWrite(PIN_RGB, 0, 0, 20);
  if (!psramFound()) Serial.println("WARNING: PSRAM not found. Set Tools > PSRAM > QSPI PSRAM");
  Settings::load();
  Audio::begin();
  VoiceCache::begin();
  Life::begin();
  Mic::begin();
  Touch::begin();
  Body::begin();
  Cloud::begin();
  Live::begin();
  Web::begin();
  Brain::begin();
  Console::help();
}

void loop() {
  Body::update();
  Touch::update();
  Cloud::loop();
  Brain::loop();
  Life::loop();
  Web::loop();
  Console::loop();
  delay(5);
}
