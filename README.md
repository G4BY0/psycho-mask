<div align="center">

<img src="docs/img/demo.gif" alt="The mask puffing mist and lighting up its eyes" height="420">
&nbsp;
<img src="docs/img/cosplay.webp" alt="Psycho cosplay wearing the finished mask" height="420">

# PSYCHO MASK

**A Psycho (Borderlands) mask with RGB LED eyes, real mist and Wi-Fi control from your phone.**

ESP8266 · 2× WS2812B · ultrasonic mist maker · 1S LiPo · comic-style web panel

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP8266-f5822a?logo=platformio&logoColor=white)](https://platformio.org/)
[![Arduino](https://img.shields.io/badge/framework-Arduino-00979D?logo=arduino&logoColor=white)](https://github.com/esp8266/Arduino)
[![Build](https://github.com/G4BY0/psycho-mask/actions/workflows/build.yml/badge.svg)](https://github.com/G4BY0/psycho-mask/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/G4BY0/psycho-mask)](https://github.com/G4BY0/psycho-mask/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-yellow.svg)](LICENSE)
![Made in Argentina](https://img.shields.io/badge/made%20in-Argentina-74acdf)

</div>

---

## Contents

- [The project](#the-project)
- [Features](#features)
- [Control panel](#control-panel)
- [Hardware](#hardware)
- [Firmware](#firmware)
- [Flashing](#flashing)
- [Usage](#usage)
- [REST API](#rest-api)
- [Configuration](#configuration)
- [Repository layout](#repository-layout)
- [Safety](#safety)
- [Troubleshooting](#troubleshooting)
- [Roadmap](#roadmap)

---

## The project

A **Psycho** cosplay with a mask that comes alive. Everything is mounted behind the mask:

- an **ESP8266** that creates its own Wi-Fi network and serves a control page,
- **two WS2812B LEDs** as eyes, each behind a lens taken from a pair of sunglasses (the dark glass diffuses the LED so the whole eye glows evenly),
- an **ultrasonic mist maker** that pushes water vapor out through the mouthpiece,
- a **LiPo battery** with its **charger module**, so it runs a whole convention day with no cables.

From your phone you pick the eye effect, color and brightness, turn on the mist and, for the big moments, hit **RAGE!**: the eyes catch fire and the mask lets out a burst of mist.

<table>
  <tr>
    <td align="center"><img src="docs/img/eyes-on.webp" alt="LED eyes glowing red" width="320"></td>
    <td align="center"><img src="docs/img/inside.webp" alt="Electronics mounted inside the mask" width="320"></td>
  </tr>
  <tr>
    <td align="center"><sub>Eyes glowing behind the lenses</sub></td>
    <td align="center"><sub>Inside: NodeMCU, wiring and mist maker</sub></td>
  </tr>
</table>

## Features

| | |
|---|---|
| 👁️ **10 eye effects** | solid, breathe, blink, psycho flicker, heartbeat, strobe, rainbow, siren, glitch and off |
| 🎨 **Any color** | 9 "elemental" presets plus a full RGB picker |
| 💨 **3 mist modes** | off, continuous and configurable pulse, plus 1.5 s, 4 s and 8 s bursts |
| 🔥 **RAGE MODE** | desynced red eyes with white flashes + mist, from the web or a physical button |
| 🛡️ **Safety cutoff** | the mist maker never runs more than 45 s in a row, so it won't burn out if the tank runs dry |
| 📶 **Own Wi-Fi + captive portal** | join `PSYCHO-MASK` and the page opens by itself |
| 💾 **Remembers settings** | effect, color, brightness, speed and pulse survive power cycles |
| 🔋 **Battery aware** | optional LiPo monitoring: dims the eyes when low, kills the mist when critical |
| 🔁 **OTA updates** | flash new firmware over Wi-Fi without opening the mask |
| 🧪 **Demo mode** | the page works without the mask, against a simulated ESP8266, perfect for showing it off |

## Control panel

A single page with no frameworks and no external dependencies: ~55 KB that works offline straight from the ESP8266. The mask drawn at the top **runs the same effects engine as the firmware** (ported from C++ to JS), so what you see on screen is exactly what the LEDs are doing.

<div align="center">
<img src="docs/img/ui-desktop.png" alt="Control panel on desktop" width="68%">
&nbsp;
<img src="docs/img/ui-mobile.png" alt="Control panel on a phone" width="26%">
</div>

Highlights:

- cel-shaded comic look: thick ink outlines, halftone dots, hard shadows and onomatopoeias
- the mask talks with random one-liners in a speech bubble
- RAGE shakes the screen, vibrates the phone and shows a full-screen comic burst
- the preview shows mist coming out of the mouthpiece while the mist maker is on
- accessible: `aria-pressed` buttons, visible focus and `prefers-reduced-motion` support

> The interface text is in Spanish; the mask is from Argentina 🇦🇷.

## Hardware

### Bill of materials

| Qty | Part | Notes |
|:---:|---|---|
| 1 | **NodeMCU v2/v3** (ESP8266) | or a Wemos D1 mini, there's a build environment for each |
| 2 | **WS2812B LED** | daisy-chained: DOUT of the left eye → DIN of the right one |
| 2 | Sunglasses lenses | in front of the LEDs, acting as diffusers |
| 1 | **Ultrasonic mist maker module**, 5 V | the USB kind with a 16–20 mm piezo disc |
| 1 | Logic-level N-channel MOSFET | AO3400, IRLZ44N or similar |
| 1 | **1S LiPo battery** (3.7 V) | |
| 1 | **MT3608 boost converter** | LiPo → 5 V for the board, LEDs and mist maker |
| 1 | **TP4056 charger module** with protection (DW01) | USB charging |
| 1 | Slide switch | main power |
| 1 | 330 Ω resistor | in series with the LED data line |
| 1 | 220 Ω + 10 kΩ resistors | MOSFET gate and pull-down |
| 1 | 470–1000 µF capacitor | across +5 V and GND, close to the LEDs |
| 1 | Push button *(optional)* | change effect / RAGE without the phone |
| 1 | 100 kΩ resistor *(optional)* | battery sensing on A0 |

### Wiring

<img src="docs/wiring.svg" alt="Wiring diagram" width="100%">

| Signal | Pin | GPIO | Goes to |
|---|:---:|:---:|---|
| Eye data | `D2` | 4 | DIN of the first WS2812B (through 330 Ω) |
| Mist | `D1` | 5 | MOSFET gate |
| Button | `D5` | 14 | button to GND (internal pull-up) |
| Battery | `A0` | ADC | battery + through 100 kΩ |

> [!NOTE]
> `D1`, `D2` and `D5` were chosen because they aren't ESP8266 boot-strapping pins: the mist can't turn on by itself while the board boots.

### Power

LiPo → TP4056 → switch → **MT3608 boosted to 5 V**, which feeds the NodeMCU (`VIN` pin), both WS2812B and the mist maker. The boost is needed because the NodeMCU's AMS1117 regulator wants about 4.3 V or more on `VIN`, more than a LiPo provides, and because the mist maker performs much better at 5 V.

WS2812B LEDs at 5 V expect a logic "1" of at least 3.5 V and the ESP8266 outputs 3.3 V. With short wires and the 330 Ω resistor it works fine. If the first LED flickers or shows wrong colors, add a level shifter (74AHCT125) or power just the LEDs straight from the LiPo.

## Firmware

```mermaid
flowchart LR
    subgraph ESP8266
        LOOP[main loop<br/>non-blocking]
        EYES[Eyes<br/>60 fps effects engine]
        MIST[Mist<br/>pulse + safety cutoff]
        BAT[Battery<br/>EMA + LiPo curve]
        BTN[Button<br/>short / long press]
        CFG[(LittleFS<br/>settings.json)]
        WEB[Web<br/>AP + DNS + HTTP + mDNS]
        OTA[ArduinoOTA]
    end
    PHONE([📱 phone]) -- Wi-Fi PSYCHO-MASK --> WEB
    WEB -- /api/* --> EYES & MIST
    LOOP --> EYES --> LEDS[[2× WS2812B]]
    LOOP --> MIST --> FOG[[mist maker]]
    BTN --> LOOP
    BAT --> LOOP
    LOOP <--> CFG
```

- **Fully non-blocking**: no `delay()` anywhere, so the 60 fps LEDs, the mist, the button and Wi-Fi all run together without stalling.
- **Mist safety cutoff**: tracks how long the mist has been on and stops it at `MIST_MAX_ON_MS`, followed by a mandatory 5 s cool-down.
- **Two ways to drive the mist maker**: cutting its power with the MOSFET (`MIST_DRIVE_POWER`) or simulating a press of the module's touch button (`MIST_DRIVE_BUTTON`) for modules that start up switched off.
- **The mist always boots off**, even if the mask was switched off with the mist running.
- **Debounced saving**: changes are batched and written 2.5 s after the last one, so dragging a slider doesn't wear out the flash.

Resource usage on a NodeMCU: **RAM 39 %** · **Flash 38 %**.

## Flashing

**Option A — prebuilt binaries:** grab the `.bin` files from the [latest release](https://github.com/G4BY0/psycho-mask/releases/latest) and flash them with [esptool](https://github.com/espressif/esptool):

```bash
esptool.py --port COM3 write_flash 0x0 psycho-mask-nodemcuv2-firmware.bin 0x300000 psycho-mask-nodemcuv2-littlefs.bin
```

**Option B — build from source** with [PlatformIO](https://platformio.org/) (VS Code extension or CLI):

```bash
git clone https://github.com/G4BY0/psycho-mask.git
cd psycho-mask

pio run -t upload      # 1. firmware
pio run -t uploadfs    # 2. web page (data/ folder → LittleFS)
pio device monitor     # 3. (optional) serial log
```

> [!IMPORTANT]
> You need **both** uploads. With only the firmware the mask works, but the page returns 404.

For a Wemos D1 mini: `pio run -e d1_mini -t upload`.

**Over Wi-Fi (OTA):** join the mask's network and run

```bash
pio run -e ota -t upload
```

Every push to `main` builds the firmware and the LittleFS image on GitHub Actions. Pushing a `v*` tag attaches the `.bin` files to a release.

## Usage

1. Switch the mask on: the eyes boot up flickering like a fluorescent tube.
2. On your phone, join the **`PSYCHO-MASK`** network, password **`psychomask`**.
3. The page opens by itself (captive portal). If it doesn't, go to **http://192.168.4.1** or **http://psycho-mask.local**.

**Physical button** (if fitted):

| Gesture | Action |
|---|---|
| Short press | next eye effect |
| Hold 0.7 s | **RAGE** (4 s of fury + mist) |

**Try the page without the mask:**

```bash
node tools/dev-server.mjs   # → http://localhost:8787 in demo mode
```

## REST API

Anything the page does can be done with `curl` or from another app. Every `POST` returns the full state.

| Method | Path | Body | What it does |
|---|---|---|---|
| `GET` | `/api/state` | | full state |
| `POST` | `/api/eyes` | `{"mode","color","brightness","speed"}` | changes the eyes (every field is optional) |
| `POST` | `/api/mist` | `{"mode","pulseOn","pulseOff","burst"}` | `mode`: `off`·`on`·`pulse`; `burst` in ms |
| `POST` | `/api/rage` | `{"ms":4000}` | RAGE MODE (max 15 s) |
| `POST` | `/api/reboot` | | restarts the ESP8266 |

Eye modes: `off` `solid` `breathe` `blink` `flicker` `heartbeat` `strobe` `rainbow` `siren` `glitch`

```bash
# corrosive-green heartbeat eyes
curl -X POST http://192.168.4.1/api/eyes -H 'Content-Type: application/json' -d '{"mode":"heartbeat","color":"#57ff1a","speed":70}'

# 3 seconds of mist
curl -X POST http://192.168.4.1/api/mist -H 'Content-Type: application/json' -d '{"burst":3000}'
```

<details>
<summary>Sample <code>GET /api/state</code></summary>

```json
{
  "fw": "1.0.0",
  "eyes": { "mode": "flicker", "color": "#ff2a00", "brightness": 180, "speed": 50, "raging": false },
  "mist": { "mode": "pulse", "on": true, "onFor": 820, "pulseOn": 1500, "pulseOff": 3500,
            "maxOn": 45000, "autoOff": false, "cooldown": false, "safetyTrips": 0 },
  "battery": { "enabled": true, "voltage": 3.94, "percent": 72, "low": false },
  "sys": { "uptime": 1325, "heap": 38112, "clients": 1, "rage": 7, "chip": "a1b2c3", "ip": "192.168.4.1" },
  "modes": ["off", "solid", "breathe", "blink", "flicker", "heartbeat", "strobe", "rainbow", "siren", "glitch"]
}
```

</details>

## Configuration

Everything that depends on how your mask is built lives in [`include/config.h`](include/config.h):

| Define | Default | Purpose |
|---|---|---|
| `PIN_EYES` / `PIN_MIST` / `PIN_BUTTON` | `D2` / `D1` / `D5` | pins |
| `MIST_DRIVE_MODE` | `MIST_DRIVE_POWER` | `MIST_DRIVE_BUTTON` if your mist maker starts up off |
| `MIST_BUTTON_PRESSES_OFF` | `1` | set to `2` if your module has an intermittent mode |
| `MIST_MAX_ON_MS` | `45000` | safety cutoff |
| `BUTTON_ENABLED` | `1` | physical button |
| `BATTERY_SENSE_ENABLED` | `0` | `1` if you added the 100 kΩ resistor to A0 |
| `AP_SSID` / `AP_PASSWORD` | `PSYCHO-MASK` / `psychomask` | the mask's Wi-Fi network |
| `WIFI_STA_SSID` | `""` | also join an existing network |
| `OTA_PASSWORD` | `psycho-ota` | password for Wi-Fi updates |

## Repository layout

```
psycho-mask/
├── include/config.h        ← pins and settings for YOUR mask
├── src/
│   ├── main.cpp            setup / loop, RAGE, saving
│   ├── eyes.*              WS2812B effects engine
│   ├── mist.*              mist maker + safety cutoff
│   ├── battery.*           LiPo monitoring
│   ├── button.h            debounced push button
│   ├── settings.*          LittleFS persistence
│   └── web.*               AP, captive portal, mDNS and REST API
├── data/                   the web page (uploaded with uploadfs)
│   ├── index.html
│   ├── style.css
│   └── app.js              UI + JS port of the effects engine + demo mode
├── docs/                   wiring diagram and photos
├── tools/dev-server.mjs    local server for working on the UI
└── platformio.ini
```

## Safety

> [!WARNING]
> **Strobe effects**: `strobe`, `glitch` and RAGE flash quickly. Be mindful of photosensitive people at conventions.

- **Water**: a mist maker running dry overheats and dies. The 45 s cutoff helps, but check the tank.
- **LiPo**: use a TP4056 *with* protection (the one with the DW01 chip). Don't charge it while you're wearing the mask, and insulate the terminals well.
- **Electronics + humidity**: keep the ESP8266 away from the mist outlet, or protect it with conformal coating or heat-shrink.
- **Your eyes**: the dark lenses reduce brightness, but don't run the LEDs at full power right next to your own eyes.

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| The page returns 404 | you skipped `pio run -t uploadfs` |
| Eye colors are swapped | your LEDs are RGB, not GRB: set `EYES_PIXEL_TYPE` to `NEO_RGB + NEO_KHZ800` |
| The first LED flickers or acts weird | missing 330 Ω resistor or 1000 µF capacitor |
| Mist doesn't start with `ON` | your module needs its button pressed: use `MIST_DRIVE_BUTTON` |
| Mist turns itself off | that's the safety cutoff working: hit `ON` again or use `PULSE` |
| The ESP resets when the mist turns on | voltage drop: bigger capacitor on the MT3608 output, or a separate boost for the mist maker |
| The phone drops the network | Android leaves networks without internet: choose "stay connected" |

## Roadmap

- [ ] Sound: a DFPlayer mini with voice lines and laughs
- [ ] Microphone: eyes that react to your voice
- [ ] Accelerometer: automatic RAGE when you shake your head
- [ ] Custom KiCad PCB to replace the point-to-point wiring
- [ ] 3D-printed enclosure for the electronics

---

<div align="center">

Handmade by **[G4BY](https://github.com/G4BY0)** · [MIT](LICENSE) license

<sub>Non-profit fan project. Not affiliated with Gearbox Software or 2K. Borderlands and Psycho are trademarks of their respective owners. The UI artwork is original.</sub>

</div>
