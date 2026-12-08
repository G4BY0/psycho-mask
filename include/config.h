#pragma once
// ════════════════════════════════════════════════════════════════
//  PSYCHO MASK — hardware configuration
//  Everything that depends on how YOUR mask is wired lives here.
// ════════════════════════════════════════════════════════════════

#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif

// ── Pins (NodeMCU / Wemos D1 mini) ──────────────────────────────
#define PIN_EYES       D2   // GPIO4  → DIN of the 1st WS2812B (330 Ω in series)
#define PIN_MIST       D1   // GPIO5  → gate of the mist maker MOSFET
#define PIN_BUTTON     D5   // GPIO14 → push button to GND (optional)
#define PIN_BATTERY    A0   // LiPo voltage divider (optional)

// ── Eyes (WS2812B) ──────────────────────────────────────────────
#define EYES_COUNT            2
#define EYES_PIXEL_TYPE       (NEO_GRB + NEO_KHZ800)
#define EYES_FPS              60
#define EYES_DEFAULT_COLOR    0xFF2A00   // psycho orange-red
#define EYES_DEFAULT_BRIGHT   180        // 0-255
#define EYES_DEFAULT_SPEED    50         // 1-100
#define EYES_LOWBAT_CAP       70         // brightness cap when the battery is low

// ── Ultrasonic mist maker ───────────────────────────────────────
// MIST_DRIVE_POWER  : the MOSFET cuts the module's power.
//                     Use it if your module starts misting as soon as it gets 5 V.
// MIST_DRIVE_BUTTON : a transistor/optocoupler "presses" the module's touch
//                     button. Use it if your module starts up switched off.
#define MIST_DRIVE_POWER   0
#define MIST_DRIVE_BUTTON  1
#define MIST_DRIVE_MODE    MIST_DRIVE_POWER

#define MIST_ACTIVE_HIGH        1      // 1 = HIGH turns it on (N-channel MOSFET)
#define MIST_BUTTON_PULSE_MS    120    // length of each "press" (BUTTON mode)
#define MIST_BUTTON_GAP_MS      250    // pause between presses
#define MIST_BUTTON_PRESSES_ON  1      // presses to go from off to continuous
#define MIST_BUTTON_PRESSES_OFF 1      // presses to turn off (2 if your module has an intermittent mode)

#define MIST_MAX_ON_MS          45000  // safety: maximum continuous on-time
#define MIST_COOLDOWN_MS        5000   // mandatory pause after a safety cutoff
#define MIST_DEFAULT_PULSE_ON   1500
#define MIST_DEFAULT_PULSE_OFF  3500
#define MIST_PULSE_MIN_MS       200
#define MIST_PULSE_MAX_MS       20000

// ── RAGE MODE ───────────────────────────────────────────────────
#define RAGE_DEFAULT_MS   4000
#define RAGE_MAX_MS       15000

// ── Physical button ─────────────────────────────────────────────
#define BUTTON_ENABLED    1
#define BUTTON_LONG_MS    700   // hold = RAGE; short press = next effect

// ── Battery (1S LiPo) ───────────────────────────────────────────
// On the NodeMCU and D1 mini, A0 already has a 220k/100k divider (0-3.2 V range).
// Adding a 100k resistor in series from BAT+ extends the range to 0-4.2 V.
#define BATTERY_SENSE_ENABLED  0
#define BATTERY_FULL_SCALE_V   4.20f   // voltage that reads as ADC = 1023
#define BATTERY_LOW_V          3.45f
#define BATTERY_CUTOFF_V       3.30f

// ── Wi-Fi ───────────────────────────────────────────────────────
#define AP_SSID        "PSYCHO-MASK"
#define AP_PASSWORD    "psychomask"     // at least 8 characters
#define AP_CHANNEL     6
#define HOSTNAME       "psycho-mask"    // → http://psycho-mask.local
#define OTA_PASSWORD   "psycho-ota"

// Optional: besides the AP, also join an existing network ("" to disable)
#define WIFI_STA_SSID      ""
#define WIFI_STA_PASSWORD  ""

// ── Persistence ─────────────────────────────────────────────────
#define SETTINGS_PATH      "/settings.json"
#define SETTINGS_SAVE_DELAY_MS  2500   // batches changes before writing to flash
