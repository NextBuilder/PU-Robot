# Build guide

PU gets two brains: the micro:bit V2 keeps walking and balancing, and the ESP32-S3-Zero in the backpack adds personality, Gemini voice chat, daily routines, timers and alarms. You control everything by talking to PU or touching it, and it answers through its own speaker; the phone dashboard is optional. Its voice is Gemini 4 Live, a free Google model that listens and answers in real time. Follow the steps in order; each one ends with a check before you move on.

## How PU works

```mermaid
flowchart LR
  B["<b>Body</b><br>micro:bit V2 in PU<br>walking, servos, distance, tilt"] -- sensors and events --> A["<b>Brain</b><br>ESP32-S3-Zero in the backpack<br>personality, voice, routines"]
  A -- commands --> B
  A <-- Wi-Fi --> G["<b>Internet</b><br>Gemini, weather, time"]
  P["<b>Your phone</b><br>pu.local dashboard"] <-- Wi-Fi --> A
```

The micro:bit keeps PU balanced and moving; the ESP32 in the backpack decides what PU feels and does, and sends it short commands over three wires. Five times a second the body reports back what it senses, and the brain reacts. Without Wi-Fi, PU still has its full personality; only voice chat, spoken words and weather need the internet.

## What PU does every day

PU runs on its own all day: it notices you, reacts, gets bored, naps, follows your routine and speaks to you. You never need your phone.

| Feature | What PU does |
| --- | --- |
| Wake / sleep routine | Wakes at your wake time, says good morning with the time and weather when it first sees you, says good night at bedtime and sleeps (eyes and lights off). |
| Focus timer (Pomodoro) | Focus for 25 minutes (or any length you ask) with dim blue lights and no chatter, then a celebration dance and a 5-minute break. |
| Health reminders | Water every 60 min, stretch every 45 min, optional eye breaks. Only while you're at the desk, never during focus. |
| Timers and alarms | "Set a 10 minute tea timer" or "Wake me at 6:30". PU beeps, nods and says the reminder out loud, even if it was asleep. |
| Time and weather | Today's and tomorrow's weather for your city, spoken in a Gemini voice. |
| Voice chat | Just talk to PU, or hold the touch pad and talk, in English, Hindi or Hinglish. PU answers out loud in real time, then keeps listening so you can reply. |
| Voice settings | Change wake and bedtime, reminder times, volume, voice, your city and your name just by asking. |
| Offline voice | PU saves its everyday phrases (reminders, greetings, good night, error messages) in its own memory, so it can say them instantly, even without internet. |
| Life-like idle | Looks at you, glances around, tilts its head, giggles when happy, gets bored and asks for attention, naps after 30 minutes alone. |
| Reactions | Startles at loud bangs or a hand too close, says "whee" when picked up, dances when it hears music or two claps. |
| Mood lights | The 4 body lights breathe in its mood colour and pulse with its voice while it talks. |

### How to interact

| You do | PU does |
| --- | --- |
| Tap the touch pad | Feels loved: happy sound, pink lights, nod |
| Double-tap the pad | Tells the time and weather (also wakes it at night) |
| Hold the pad, speak, release | Voice chat: ask anything or give a command |
| Just talk near PU | Hands-free chat: PU hears you, answers and stops when you go quiet |
| Clap twice | Dances |
| Long-press the micro:bit gold logo | Hands-free chat: speak, it stops when you go quiet |
| micro:bit button A / B / A+B | Focus timer / sleep or wake / time and weather |

The micro:bit buttons only work if your backpack leaves them reachable. The touch pad does everything on its own.

### Things you can say

| Say | PU does |
| --- | --- |
| "What's the weather tomorrow?" | Tells tomorrow's forecast for your city |
| "Set a 10 minute timer for my tea" | Says "Your tea is ready!" in 10 minutes |
| "Wake me up at 6:30" | Sets a one-time alarm |
| "Cancel all timers" | Clears every timer and alarm |
| "Start a 50 minute focus session" / "Stop focus" | Starts or stops the focus timer |
| "Remind me to drink water every 30 minutes" | Changes the water reminder |
| "Set my bedtime to 11:30 PM" / "Wake up time 7 AM" | Changes the daily routine |
| "Speak louder" / "Volume 40" | Changes the volume |
| "Change your voice to Kore" | Switches to another Gemini voice |
| "I live in Pune, India" | Sets your city for weather |
| "Call me Kishan" | Changes the name it uses |
| "Dance!" / "Shake your head" / "Go to sleep" | Moves or changes mode |
| "Mujhe ek joke sunao" | Answers in Hindi |
| "What are my settings?" | Reads out your routine and reminders |

## PU Life: PU's own ecosystem

PU has a life of its own. Everything below is saved in PU's flash (`/life.json`), so it survives restarts and power cuts. Gemini sees it on every turn, which is what makes replies personal. PU talks through **gemini-4-live**. If that is unavailable, PU uses gemini-helium, then gemini-4-hydrogen, gemini-3.8-flash and gemini-3.5-flash-lite, and goes back to Live on its own.

| System | What it does | How you use it |
| --- | --- | --- |
| Memory | Up to 40 facts about you, your people, projects, likes and plans. PU saves them by itself when you mention something worth knowing. It never saves passwords, money or health details. | "Remember my sister's name is Priya", "What do you know about me?", "Forget that" |
| To-do list | Up to 15 tasks; PU nudges you about them during check-ins | "Add edit the PU video to my list", "Mark number 2 done", "What's on my list?" |
| Events | Exams, birthdays, deadlines and launches, with countdowns in the morning | "My Hackster deadline is 16 December" |
| Day log | Focus sessions, glasses of water, chats and a mood note for today and yesterday | "How did I do today?" |
| Streaks and goals | Focus streak (days in a row with at least one session); daily focus and water goals | "Set my water goal to 10 glasses" |
| Bond level | Grows from 1 to 10 as you chat, pet PU and finish focus sessions. PU gets more familiar and playful as it grows, and dances when it levels up. | Just spend time together |
| Quiet mode | Do-not-disturb for meetings, calls and filming: no reminders, check-ins or sounds, though timers still ring | "Be quiet for an hour", "I'm recording a video" |
| Games | Riddles, quizzes, 20 questions, would-you-rather, word chain, story building; PU keeps listening between turns | "Let's play riddles" |

PU also starts conversations on its own:

- **Morning briefing** when it first sees you after wake time: weather, your to-dos, the next event and a motivating line.
- **Check-ins** about every two hours while you're at the desk (fun facts, "what are you building?", a to-do nudge, a mini game), plus one "how's your day?" each afternoon. Set `CHECKIN_MIN` to 0 or turn chatty off to stop these.
- **Welcome back** after a long time away.
- **Focus celebrations** with your streak count.
- **Bedtime recap** of your day, then PU goes to sleep.
- **Water logging:** after a water reminder, tap PU's head within 2 minutes to log a glass.

## Parts and tools checklist

Tick each part off before you start.

- [ ] ELECFREAKS PU robot (charged, with its micro-USB cable)
- [ ] micro:bit V2 (fitted in PU)
- [ ] Waveshare ESP32-S3-Zero
- [ ] MAX98357A I2S amplifier (SmartElex)
- [ ] Waveshare 8 Ω 2 W speaker (2030)
- [ ] INMP441 I2S microphone
- [ ] TP4056 Type-C charger module (with protection, OUT+/OUT− pads)
- [ ] SS12D00 slide switch
- [ ] LiPo battery, about 400 mAh (with protection circuit)
- [ ] Printed backpack [shell and front plate](../3D-Print)
- [ ] Thin silicone wire, 28–30 AWG, in 3 colours (red, black, a signal colour)
- [ ] 3 female jumper wires (to plug into PU's pin header)
- [ ] Copper foil tape, about 2 × 3 cm (the touch pad)
- [ ] Optional: two 100 kΩ resistors (battery level sensing)
- [ ] Soldering iron, solder, heat-shrink tube, multimeter, hot glue or double-sided tape
- [ ] A USB-C data cable for the ESP32 and a computer with Arduino IDE 2

## Wiring

The ESP32-S3-Zero uses only its side pins GP1–GP12, so nothing needs soldering to the bottom pads. All signals are 3.3 V, the same as the micro:bit, so no level shifter is needed.

![Wiring diagram of the backpack: LiPo battery, TP4056 charger, slide switch, INMP441 microphone, ESP32-S3-Zero, MAX98357A amplifier, speaker, touch pad and the three wires to PU](../.github/assets/wiring.png)

### Power path

| From | To | Note |
| --- | --- | --- |
| Battery + (red) | TP4056 B+ |  |
| Battery − (black) | TP4056 B− |  |
| TP4056 OUT+ | Slide switch middle pin |  |
| Slide switch side pin | SYS+ rail | Power on/off for the whole backpack |
| TP4056 OUT− | GND rail |  |
| SYS+ rail | ESP32 5V pin | The 5V pin accepts 3.7–6 V |
| SYS+ rail | MAX98357A VIN |  |
| GND rail | ESP32 GND, MAX98357A GND, INMP441 GND | One shared ground |

### Signals

| Part | Part pin | ESP32-S3-Zero pin |
| --- | --- | --- |
| INMP441 mic | VDD | 3V3 |
| INMP441 mic | GND | GND |
| INMP441 mic | L/R | GND (left channel) |
| INMP441 mic | SCK | GP1 |
| INMP441 mic | WS | GP2 |
| INMP441 mic | SD | GP4 |
| MAX98357A amp | BCLK | GP5 |
| MAX98357A amp | LRC | GP6 |
| MAX98357A amp | DIN | GP7 |
| MAX98357A amp | SD | GP8 (lets PU switch the amp off while sleeping) |
| MAX98357A amp | GAIN | Not connected (9 dB) |
| MAX98357A amp | Speaker + / − | Speaker red / black |
| Touch pad | Copper foil | GP12, one thin wire |
| PU body link | micro:bit P15 | GP10 (ESP sends) |
| PU body link | micro:bit P14 | GP11 (ESP listens) |
| PU body link | PU GND (G) | GND rail |
| Battery sense (optional) | SYS+ → 100 kΩ → GP9 → 100 kΩ → GND | Then set `HAS_BATTERY_SENSE` to 1 |

On PU's expansion header, find the pins marked P14, P15 and G. If each pin has G, V and S rows, use only G and S. If your header doesn't break out P14 and P15, any two free pins work: change `TX_PIN` and `RX_PIN` in `main.ts`.

### Safety rules

1. Slide the backpack switch OFF before you plug a USB cable into the ESP32. With the switch on, the computer's 5 V could flow straight into the LiPo.
2. Charge the backpack through the TP4056's USB-C port. PU itself still charges through its own micro-USB port.
3. Never connect PU's V (power) pin to the backpack. Only GND and the two signal wires go between them.
4. Check battery polarity with a multimeter before soldering, and cover every joint with heat-shrink.
5. Use only a LiPo with a protection board. Don't bend, crush or puncture it.
6. Match the charge current to the battery. Many TP4056 modules ship set to 1 A, which is too fast for a 400 mAh cell. Check the RPROG resistor: about 5 kΩ gives roughly 250 mA. Follow the battery's own limit if it is lower.
7. The amplifier's speaker outputs are not ground. Connect both only to the speaker.

## Steps 1–3: Prepare the body

The micro:bit keeps PU's official walking and balancing code and adds a small listener that takes orders from the brain. All code is in this repository under [`Firmware`](../Firmware).

### Step 1: Confirm you have a micro:bit V2

1. Look at the front: a V2 has a small gold logo above the 5×5 LEDs (it's a touch button).
2. Look at the back: a V2 has a small round speaker and "V2" printed near the edge.
3. If it's a V1, PU's library shows error 927 and won't run. You'd need a V2 before going further.

### Step 2: Upload the body program

> **Quick way:** the last screen of the [PU installer](https://nextbuilder.github.io/PU-Robot/) gives you `PU-Body.hex`. Drop it on the MICROBIT drive and go to step 3.

1. Open [makecode.microbit.org](https://makecode.microbit.org) and click New Project. Name it PU Body.
2. Click Extensions, paste `https://github.com/elecfreaks/pxt-PU-Robot` into the search box, and add the PU robot extension.
3. Switch the editor from Blocks to JavaScript (toggle at the top).
4. Delete everything in the editor and paste the whole of [`Firmware/PU_Body/main.ts`](../Firmware/PU_Body/main.ts).
5. Connect the micro:bit with USB and click Download. If asked, pair the micro:bit; otherwise drag the downloaded .hex file onto the MICROBIT drive.

### Step 3: Check the body

1. Switch PU on. It should move into its rest pose and show a smiley.
2. Its eyes should blink by themselves and its head should react to loud sounds. That's PU's own idle life, still running.
3. The micro:bit no longer prints over USB serial. That's expected: its serial port now talks to the brain on P14 and P15.

## Steps 4–6: Prepare the brain

### Step 4: Get a Gemini API key

1. Go to [Google AI Studio](https://aistudio.google.com/apikey), sign in and click Create API key.
2. Copy the key. Keep it private: anyone with it can use your quota.
3. The free tier is enough. Google lists no daily request limit for Gemini 4 Live, PU's main voice; the backup models have small daily limits. Offline features keep working either way.

### Quick way: install from your browser

1. Slide the backpack switch OFF and plug the ESP32-S3 into your computer.
2. Open the [PU installer](https://nextbuilder.github.io/PU-Robot/) in Chrome or Edge and choose **Set up PU**.
3. Enter your Wi-Fi, Gemini API key, name and city, then press **Connect and install**. Pick **USB JTAG/serial debug unit** when the browser asks.
4. When it says PU is awake, go to step 7. For the bench test, open any serial monitor at 115200 baud.

Steps 5 and 6 are for building the code yourself in Arduino IDE. If you fill in `config.h` there, those details are used instead of the installer's.

### Step 5: Set up Arduino IDE

1. Install Arduino IDE 2.
2. In Boards Manager, install esp32 by Espressif Systems, version 3.1 or newer.
3. In Library Manager, install ArduinoJson by Benoit Blanchon, version 7.
4. In `Firmware/PU_Brain`, copy `config.example.h` and name the copy `config.h`. Git ignores this file, so your Wi-Fi password and API key stay on your computer.
5. Open `Firmware/PU_Brain/PU_Brain.ino`. All its files open as tabs.
6. Set the Tools menu exactly like this:

| Tools setting | Value |
| --- | --- |
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| Flash Size | 4MB (32Mb) |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| PSRAM | QSPI PSRAM |
| Upload Speed | 921600 |

### Step 6: Fill in config.h and upload

1. In the config.h tab, set `WIFI_SSID` and `WIFI_PASSWORD` (a 2.4 GHz network; the ESP32 can't join 5 GHz).
2. Paste your key into `GEMINI_API_KEY`.
3. Set `OWNER_NAME`, and `HOME_CITY` to your city and country, for example "Lucknow, India". PU finds the location for weather by itself. You can also change it later by saying "I live in ...".
4. Keep `TIMEZONE` as "IST-5:30" for India.
5. Leave the models as they are: `gemini-4-live` talks with you, and the chat and TTS models are its backups. Put a line about yourself in `OWNER_ABOUT` so PU knows who it lives with.
6. Slide the backpack switch OFF, plug the ESP32's USB-C into your computer, pick its port and click Upload.
7. If the upload doesn't start, hold BOOT, tap RESET, release BOOT, then upload again.

Check: open Serial Monitor at 115200 baud. You should see `=== PU brain starting ===`, the command list, and `[wifi] connected: http://192.168.x.x`. Type `status` and press Enter: it should say wifi on and AI ready.

## Step 7: Bench test before assembly

Wire everything loosely on the table first, with the backpack switch OFF and the ESP32 on USB. USB powers the ESP32, amp and mic, so you can test without the battery. Fix any problem here; it's much harder once parts are glued in.

Type each command in Serial Monitor and check the result:

| Command | What to check | If it fails |
| --- | --- | --- |
| `sounds` | You hear 18 different robot sounds, one by one | Check BCLK/LRC/DIN on GP5/6/7, VIN and GND on the amp, speaker wires |
| `mic` | Level sits near the floor (about 30–40 dB) and jumps to 60–80 dB when you talk or clap | Check SCK/WS/SD on GP1/2/4 and L/R to GND |
| `touch` | Shows `touched YES` while your finger is on the foil | Raise or lower `TOUCH_SENS_PCT` (lower = more sensitive) |
| `body` | Shows `online` and the distance changes as you move your hand in front of PU's head | Swap the GP10/GP11 wires, check GND to PU, re-flash the body |
| `say Hello there` | PU speaks in a Gemini voice | Type `status` and read the last cloud error |
| `ask set a 1 minute timer` | PU answers out loud, then speaks again one minute later | Same as above |
| `cache` | The number of saved offline phrases grows over the first 15 minutes, up to 27 | Check the Partition Scheme is Huge APP |
| `life`, then `todo Test PU` | Shows memories, to-dos, events, today's stats, streak and bond; the new task appears and is still there after a reset | Check the Partition Scheme is Huge APP |

Finally, hold the touch pad for one second, say something after the beep, and let go. PU should think (white pulsing) and answer.

## Step 8: Wire and assemble into the backpack

Once the bench test passes, solder the final wires to length and fit the parts into the backpack shell in this order, back to front:

1. Speaker: face down behind the grille slots. Fix it with a thin line of hot glue on the rim only, never on the cone.
2. INMP441 mic: line its sound hole up with the shell's mic hole and keep that hole clear of glue.
3. MAX98357A amp: in its spot next to the speaker, with short speaker leads.
4. ESP32-S3-Zero: slide it into its rails until the USB-C sits flush in its cut-out.
5. TP4056: slide it into its rails until its USB-C sits flush in its cut-out.
6. Slide switch: press it into its pocket.
7. Battery: last, into the battery space, held with double-sided tape, away from the amp.
8. Touch pad: stick the copper foil inside the shell's top wall, on the flattest area, at least 1 cm from the speaker wires. Solder its thin wire to GP12.
9. Body link: route the three wires (GP10, GP11, GND) out through the gap to PU's header, with a dab of hot glue as strain relief.
10. Before closing, run `sounds`, `touch` and `body` once more.
11. Snap the front plate on, then snap the backpack onto PU's hip.
12. Press RESET on the ESP32 (or switch the backpack off and on). The touch pad calibrates itself at power-up, so do this after closing the shell.

Keep the mic and I2S wires away from the speaker leads to avoid hum, and keep every wire as short as the layout allows.

## Steps 9–10: First full run, tuning and the phone dashboard

### Step 9: First full run and tuning

1. Switch PU on, then the backpack. You hear the boot chime, PU settles into its rest pose and shows a smiley.
2. Read the ESP32's small LED: green = all good, red = no Wi-Fi, orange = body not connected, blue = listening, white = thinking.
3. Head direction: type `head 0 15`. PU should look up. If it looks down, set `HEAD_PITCH_SIGN` to -1 and upload again. Type `head 20 0`: PU should turn to its own left; if not, set `HEAD_YAW_SIGN` to -1.
4. Presence: sit where you normally work and type `status`. It should say present yes. If not, raise `PRESENT_CM` (default 80 cm).
5. Claps: clap twice. PU should dance. If it ignores you, lower `CLAP_DB` (try 22); if it dances to random noise, raise it.
6. Voice: hold the pad, ask "What can you do?", release. PU answers out loud.

For all-day desk life, keep both chargers plugged in. PU's own battery lasts about 20–30 minutes of activity; the 400 mAh backpack lasts about 2–3 hours; both run fine while charging.

During the first 15 minutes online, PU quietly saves its everyday phrases (greetings, reminders, good night, error messages) to its own flash memory, one every 30 seconds. Leave it on Wi-Fi for that time. After that, those phrases play instantly and even work with no internet, and they don't use your free Gemini quota. If you change PU's voice or your name, it saves them again in the new voice.

### Step 10: Phone dashboard (optional)

1. Connect your phone to the same Wi-Fi and open http://pu.local. If that doesn't load (some Android phones), use the IP address shown in Serial Monitor.
2. In Settings, set your name, wake and sleep times, reminder minutes, city, volume and voice, then tap Save settings. PU plays a success chime.
3. Add the page to your home screen. It shows PU's mood, energy, who's nearby, the weather and its last reply, and has buttons for every action.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Compile error about PSRAM, partition or "sketch too big" | Re-check the Tools table in Step 5, especially Partition Scheme and PSRAM |
| Serial Monitor shows `PSRAM not found` | Set Tools → PSRAM → QSPI PSRAM and upload again; voice chat needs it |
| PU says it can't connect to the Wi-Fi | Use a 2.4 GHz network and check the name and password in config.h (they're case-sensitive) |
| LED orange, `body OFFLINE` | Swap the GP10 and GP11 wires, check the GND wire to PU, and re-flash the body program |
| No sound at all | Check amp VIN and GND, BCLK/LRC/DIN, and that the SD wire goes to GP8 |
| Sound crackles or hums | Type `status` right after it happens. If sound gaps went up, move PU closer to the router. If not, add a 470 µF capacitor across the amp's VIN and GND (+ to VIN) and keep the speaker leads away from the mic wires and the ESP32 antenna |
| PU doesn't hear you, or hears you late | Re-solder the INMP441 wires, L/R to GND first. Serial Monitor prints a `[mic]` warning when the signal cuts out |
| PU says it used up its free voice | You've hit the free tier's limit for now. PU waits and tries again by itself; saved phrases and sounds keep working |
| PU says its cloud brain isn't answering | Type `status` and read the last cloud error: 400 = request problem, 403 = bad API key, 429 = quota reached |
| PU says "I didn't catch that" | Hold the pad a moment before speaking, speak within 30 cm, and release after you finish |
| PU can't find your city | Say the city and country, like "I live in Pune, India" |
| Touch triggers by itself | Raise `TOUCH_SENS_PCT` and press RESET with nobody touching the backpack |
| PU greets you all the time | Point PU away from moving things like fans or curtains, or lower `PRESENT_CM` |
| PU dances to the TV | Set `MUSIC_DANCE` to 0 |
| Body program shows error 927 | That's a micro:bit V1; PU's library needs a V2 |
| MakeCode shows "Cannot find name ‘robotPu'" | Add the elecfreaks/pxt-PU-Robot extension from Step 2 and remove any other PU extension |

## Settings you can change in config.h

Daily settings (times, reminders, volume, voice, city, name) change by voice and survive restarts. These hardware and tuning options are set in config.h and need a re-upload.

| Setting | Default | What it does |
| --- | --- | --- |
| `HOME_CITY` | Lucknow, India | Starting city for weather; change it by voice any time |
| `LIVE_MODEL` | gemini-4-live | Main voice: listens and answers in real time |
| `CHAT_LATEST` | gemini-helium | First backup brain when Live is unavailable |
| `CHAT_MODEL` | gemini-4-hydrogen | Second backup brain |
| `CHAT_THINKING` | LOW | How much the model thinks before answering; "" turns it off for speed |
| `TTS_MODEL` | gemini-3.8-flash-lite-tts | Records the offline phrases and speaks backup replies; use gemini-3.8-flash-tts for a richer voice |
| `CHAT_FALLBACK`, `CHAT_FALLBACK2` | gemini-3.8-flash, gemini-3.5-flash-lite | Used when the models before them are busy, over quota or unavailable |
| `OWNER_ABOUT` | a maker who builds… | One line about you that shapes PU's personality and small talk |
| `PU_LANGUAGE` | friendly Hinglish | Default language style; PU still answers in whatever language you speak |
| `DEF_FOCUS_GOAL / DEF_WATER_GOAL` | 4 / 8 | Starting daily goals; change them by voice any time |
| `CHECKIN_MIN` | 120 | Minutes between PU's proactive check-ins; 0 turns them off |
| `TTS_VOICE` | Puck | Starting voice; change it later by saying "change your voice to Kore" |
| `HAS_TOUCH_PAD` | 1 | Set 0 if you don't fit the copper pad |
| `TOUCH_SENS_PCT` | 4 | Touch threshold in percent; lower = more sensitive |
| `CLAP_DB` | 28 | How loud a clap must be above the room noise |
| `PRESENT_CM` | 80 | How close you must be for PU to notice you (cm) |
| `HEAD_YAW_SIGN`, `HEAD_PITCH_SIGN` | 1 | Flip to -1 if PU looks the wrong way |
| `MUSIC_DANCE` | 1 | Dance when music plays |
| `HAS_BATTERY_SENSE` | 0 | Set 1 after fitting the two 100 kΩ resistors |
| `MAX_REC_SEC` | 10 | Longest question in backup mode, in seconds |
| `DEF_...` values | 7:30 wake, 23:00 sleep, water 60, stretch 45, focus 25, break 5, nap 30 | Starting values for the daily settings |

Walking is off by default so PU never steps off your desk. Turn on Allow walking in the dashboard only when PU is on the floor or a large table.

## Sources

- [ELECFREAKS PU Robot MakeCode extension (GitHub)](https://github.com/elecfreaks/pxt-PU-Robot) — pins, servo and action API, micro:bit V2 only
- [ELECFREAKS PU Robot kit wiki](https://wiki.elecfreaks.com/en/microbit/robot/pu-robot-kit/)
- [Core Electronics PU Robot listing](https://core-electronics.com.au/elecfreaks-micro-bit-pu-robot-kit-robot-only.html) — 400 mAh battery, 20–30 min run time
- [Waveshare ESP32-S3-Zero wiki](https://www.waveshare.com/wiki/ESP32-S3-Zero) — 5V pin input range, onboard LED, PSRAM
- [Gemini API pricing](https://aistudio.google.com/docs/pricing) — gemini-3.8-flash and gemini-3.8-flash-lite-tts are free on the free tier
- [Gemini 3.8 Flash model page](https://aistudio.google.com/docs/models/gemini-3.8-flash) — stable, accepts audio, thinking levels
- [Gemini speech generation](https://aistudio.google.com/docs/speech-generation) — voices, Hindi support, request format
- [Open-Meteo](https://open-meteo.com) — free weather and city lookup, no key needed
- [Gemini 4 Hydrogen model page](https://aistudio.google.com/docs/models/gemini-4-hydrogen) — stable, free standard tier, audio input, structured outputs, thinking levels low to xhigh
- [Gemini API rate limits](https://aistudio.google.com/docs/rate-limits) — Gemini 4 Live has no free-tier daily request limit set (checked Dec 27, 2026)
