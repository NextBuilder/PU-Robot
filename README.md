<p align="center">
  <img src=".github/assets/hero.jpg" alt="PU, a small black desk robot with two large round eyes. The desk companion that talks back. Voice by Gemini 4 Live." width="100%">
</p>

<p align="center">
  <a href="https://github.com/NextBuilder/PU-Robot/actions/workflows/firmware.yml"><img src="https://github.com/NextBuilder/PU-Robot/actions/workflows/firmware.yml/badge.svg" alt="Firmware build"></a>
  <img src="https://img.shields.io/badge/voice-Gemini%204%20Live-4285F4" alt="Voice: Gemini 4 Live">
  <img src="https://img.shields.io/badge/brain-ESP32--S3-E7352C" alt="Brain: ESP32-S3">
  <img src="https://img.shields.io/badge/body-micro%3Abit%20V2-00A000" alt="Body: micro:bit V2">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-5E6672" alt="License: MIT"></a>
</p>

<p align="center">
  <a href="https://nextbuilder.github.io/PU-Robot/"><b>Install PU from your browser</b></a>
</p>

<p align="center">
  <a href="#overview">Overview</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="#powered-by-gemini">Gemini</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="#features">Features</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="#the-backpack">Backpack</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="#how-it-works">How it works</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="#getting-started">Getting started</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="Docs/Build-Guide.md">Build guide</a>
</p>

<br>

## Overview

**Say hello. PU says it back.**

PU turns the [ELECFREAKS PU Robot](https://wiki.elecfreaks.com/en/microbit/robot/pu-robot-kit/) into an AI desk companion. Talk to it like a friend. It listens, answers out loud, moves with feeling, remembers what matters to you and keeps your day on track.

The robot stays stock. Everything new lives in one 3D-printed backpack: an ESP32-S3, a microphone, a speaker and a battery. No subscription. No companion app. No phone needed.

<table>
  <tr>
    <td width="230" align="center"><h3>Live</h3><sub>real-time voice,<br>hands-free</sub></td>
    <td width="230" align="center"><h3>40</h3><sub>memories,<br>saved on the robot</sub></td>
    <td width="230" align="center"><h3>3</h3><sub>wires between<br>brain and body</sub></td>
    <td width="230" align="center"><h3>2</h3><sub>printed parts<br>in the backpack</sub></td>
  </tr>
</table>

<br>

## Powered by Gemini

**Not a voice assistant bolted on. A conversation.**

PU speaks through **Gemini 4 Live**, Google's real-time audio model. Your voice streams in and PU's voice streams straight back. There is no separate speech-to-text or text-to-speech step in between. Gemini also moves the robot: it can nod, dance, set a timer or save a memory in the middle of a sentence.

| Role | Model | What it does |
|---|---|---|
| **Voice** | `gemini-4-live` | Listens and answers in real time, and controls PU |
| **Backup brain** | `gemini-helium` | Takes over when Live is unavailable |
| **More backups** | `gemini-4-hydrogen`, `gemini-3.8-flash`, `gemini-3.5-flash-lite` | Tried in order, so PU keeps answering |
| **Recorded voice** | `gemini-3.8-flash-lite-tts` | Records 27 everyday phrases that also play offline |

Every model can be used on the Gemini API [free tier](https://aistudio.google.com/docs/pricing), within Google's [rate limits](https://aistudio.google.com/docs/rate-limits). Each one is a single line in `config.h`, so moving to a newer model takes seconds.

<br>

## Features

### Talk. Naturally.

Just speak near PU, or hold the touch pad on its backpack. English, Hindi or Hinglish. PU keeps listening after it answers, so you can carry on.

> *"Set a ten minute timer for my tea."*<br>
> *"Remember my sister's name is Priya."*<br>
> *"Mujhe ek joke sunao."*

### A personality of its own

PU has moods, energy and boredom. It looks around, tilts its head, giggles, startles at a loud bang and dances to music. Leave it alone and it naps. Its body lights breathe in the colour of its mood.

### It knows you

PU remembers facts, to-dos and important dates. Everything is stored on the robot and survives a restart. The more time you spend together, the closer you get, from bond level 1 to 10.

### Your day, looked after

| | |
|---|---|
| **Morning briefing** | Time, weather, to-dos and what's coming up |
| **Focus timer** | 25 quiet minutes, then a celebration dance |
| **Healthy reminders** | Water, stretching and eye breaks, only while you're at the desk |
| **Timers and alarms** | Set by voice, announced out loud |
| **Check-ins** | A fun fact, a nudge or a quick game |
| **Quiet mode** | *"Be quiet for an hour."* Done. |

### Still PU without Wi-Fi

Personality, reactions, reminders and the focus timer all run on the ESP32. Everyday phrases are saved in flash and play instantly. Only conversation and weather need the internet.

<br>

<img src=".github/assets/dashboard.jpg" alt="PU's phone dashboard showing its mood, energy, focus timer and quick actions" width="100%">

Open `http://pu.local` on the same Wi-Fi. That's it.

<br>

## The backpack

<img src=".github/assets/backpack.jpg" alt="The backpack beside PU, open with every part in its slot, and closed with its front plate" width="100%">

<p align="center">
  <img src=".github/assets/assembly.webp" alt="Animation of the parts dropping into the backpack" width="100%">
</p>

<p align="center"><sub>Designed in Autodesk Fusion 360. Print files are in <a href="3D-Print">3D-Print</a>, the full design is in <a href="CAD">CAD</a>.</sub></p>

<br>

## How it works

**Two brains. One robot.** The micro:bit keeps PU walking and balanced. The ESP32-S3 decides what PU feels, says and does.

```mermaid
flowchart LR
  YOU(["You"]) -- voice, touch, claps --> ESP
  ESP -- speech and sounds --> YOU
  subgraph BP["Backpack"]
    ESP["<b>ESP32-S3-Zero</b><br>personality, memory, routines"]
  end
  subgraph RB["PU Robot"]
    MB["<b>micro:bit V2</b><br>walking, servos, lights, distance"]
  end
  ESP -- commands --> MB
  MB -- sensors --> ESP
  ESP <-- live audio --> G["<b>Gemini 4 Live</b>"]
```

1. The microphone notices speech and the ESP32 opens a live audio session with Gemini.
2. Gemini answers with audio, and with actions such as `mood: happy` or `timer: 10 min`.
3. The ESP32 plays the voice, matches the mood with light and movement, and saves anything worth remembering.
4. The micro:bit turns each command into smooth motion and reports back five times a second.

<br>

## Hardware

| Part | Job |
|---|---|
| ELECFREAKS PU Robot with micro:bit V2 | Body, servos, lights and distance sensing |
| Waveshare ESP32-S3-Zero | Brain |
| INMP441 I2S microphone | Hearing |
| MAX98357A I2S amplifier and 8 Ω 2 W speaker | Voice |
| TP4056 USB-C charger with protection | Charging |
| Protected LiPo, about 400 mAh, and SS12D00 switch | Power |
| Copper foil, about 2 × 3 cm | Touch pad |

<img src=".github/assets/wiring.png" alt="Wiring diagram of the backpack: LiPo battery, TP4056 charger, slide switch, INMP441 microphone, ESP32-S3-Zero, MAX98357A amplifier, speaker, touch pad and the three wires to PU" width="100%">

<details>
<summary><b>Pin map</b></summary>
<br>

| ESP32-S3-Zero | Connects to |
|---|---|
| GP1, GP2, GP4 | INMP441 SCK, WS, SD (L/R to GND) |
| GP5, GP6, GP7, GP8 | MAX98357A BCLK, LRC, DIN, SD |
| GP10 | micro:bit P15 |
| GP11 | micro:bit P14 |
| GP12 | Touch pad |
| GP9 | Battery sense (optional) |

Power wiring and safety rules are in the [build guide](Docs/Build-Guide.md#wiring). Read them before you connect the battery.

</details>

<br>

## Getting started

**Plug in. Fill in. Done.** The installer flashes PU straight from your browser. No code. No Arduino.

**You need** Chrome or Edge on a computer, a USB-C data cable, a free [Gemini API key](https://aistudio.google.com/apikey) and a 2.4 GHz Wi-Fi network.

> [!WARNING]
> Switch the backpack **off** before you plug USB into the ESP32. Otherwise the computer's 5 V can flow straight into the battery.

**1. Install the brain**

Open the [PU installer](https://nextbuilder.github.io/PU-Robot/) and choose **Set up PU**. Enter your Wi-Fi, API key and name, connect the ESP32-S3 and press **Connect and install**.

**2. Install the body**

Download `PU-Body.hex` from the last screen and drop it on the micro:bit's `MICROBIT` drive.

**3. Say hello**

Unplug USB, switch the backpack on and talk to PU.

Come back to the same page to update the software or change your details. Your Wi-Fi password and API key go over the USB cable to the ESP32-S3 and are never uploaded to this project. The page checks the API key once with Google.

The [build guide](Docs/Build-Guide.md) covers wiring, bench tests, assembly, tuning and troubleshooting, step by step.

<details>
<summary><b>Build it yourself with Arduino</b></summary>
<br>

**1. Get the code**

```bash
git clone https://github.com/NextBuilder/PU-Robot.git
```

**2. Flash the body**

In [MakeCode](https://makecode.microbit.org), start a new project and add the extension `https://github.com/elecfreaks/pxt-PU-Robot`. Switch to JavaScript, paste in [`main.ts`](Firmware/PU_Body/main.ts) and download it to the micro:bit.

**3. Add your details**

In `Firmware/PU_Brain`, copy `config.example.h` to `config.h`. Fill in your Wi-Fi name, password and API key. Git ignores `config.h`, so your keys stay on your computer.

**4. Flash the brain**

Install **esp32 by Espressif** (3.1 or newer) and **ArduinoJson 7**, open `PU_Brain.ino` and choose:

| Tools setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| Flash Size | 4MB |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| PSRAM | QSPI PSRAM |

Upload, open Serial Monitor at 115200 baud and type `status`.

**5. Run the installer locally**

Put the compiled files in `Installer/firmware`, then run `npm ci` and `npm run build` in `Installer`. The [workflow](.github/workflows/firmware.yml) shows every step.

</details>

<br>

## What's inside

```
PU-Robot
├── Firmware
│   ├── PU_Brain     ESP32-S3 firmware (Arduino)
│   └── PU_Body      micro:bit program (MakeCode)
├── Installer        Browser installer (Web Serial)
├── 3D-Print         Backpack shell and front plate (STL)
├── CAD              Fusion 360 design and ESP32-S3-Zero model
└── Docs             Step-by-step build guide
```

<br>

## Privacy

PU detects speech on the device. When it hears someone talking nearby, or you hold the touch pad, it streams audio to Google until the conversation ends. Quiet mode turns hands-free listening off. Memories are stored on the robot and sent to Gemini as context when you talk. On the free tier, Google may use that data to improve its products, so read the [Gemini API terms](https://ai.google.dev/gemini-api/terms) before you share anything private.

<br>

## Credits

PU Robot is a product of [ELECFREAKS](https://www.elecfreaks.com), and its movement runs on their [MakeCode extension](https://github.com/elecfreaks/pxt-PU-Robot). The picture of PU at the top comes from the same repository (MIT License, © ELECFREAKS). The installer uses Espressif's [esptool-js](https://github.com/espressif/esptool-js). The ESP32-S3-Zero model in `CAD` belongs to [Waveshare](https://www.waveshare.com/wiki/ESP32-S3-Zero). Weather comes from [Open-Meteo](https://open-meteo.com). This is an independent project, not affiliated with or endorsed by ELECFREAKS, Waveshare or Google.

Released under the [MIT License](LICENSE).

<br>

<p align="center">
  Designed and built by <b>Kishan Pratap Singh</b> · <b>Next Builder</b>
</p>

<p align="center">
  <a href="https://youtube.com/@NextBuilderIO">YouTube</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://www.instructables.com/member/Next%20Builder%20DIY/">Instructables</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://hackster.io/NEXTBUILDER">Hackster</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://hackaday.io/NextBuilder">Hackaday</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://instagram.com/next_builder">Instagram</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://x.com/NEXTBUILDERIO">X</a>&nbsp;&nbsp;·&nbsp;&nbsp;<a href="https://www.linkedin.com/company/nextbuilderio/">LinkedIn</a>
</p>
