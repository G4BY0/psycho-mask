#pragma once
// ════════════════════════════════════════════════════════════════
//  PSYCHO MASK — configuración de hardware
//  Todo lo que depende de cómo está cableada TU máscara vive acá.
// ════════════════════════════════════════════════════════════════

#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif

// ── Pines (NodeMCU / Wemos D1 mini) ─────────────────────────────
#define PIN_EYES       D2   // GPIO4  → DIN del 1er WS2812B (330 Ω en serie)
#define PIN_MIST       D1   // GPIO5  → gate del MOSFET del atomizador
#define PIN_BUTTON     D5   // GPIO14 → pulsador a GND (opcional)
#define PIN_BATTERY    A0   // divisor de tensión de la LiPo (opcional)

// ── Ojos (WS2812B) ──────────────────────────────────────────────
#define EYES_COUNT            2
#define EYES_PIXEL_TYPE       (NEO_GRB + NEO_KHZ800)
#define EYES_FPS              60
#define EYES_DEFAULT_COLOR    0xFF2A00   // naranja-rojo psycho
#define EYES_DEFAULT_BRIGHT   180        // 0-255
#define EYES_DEFAULT_SPEED    50         // 1-100
#define EYES_LOWBAT_CAP       70         // tope de brillo con batería baja

// ── Humidificador / atomizador ultrasónico ──────────────────────
// MIST_DRIVE_POWER  : el MOSFET corta la alimentación del módulo.
//                     Usalo si tu módulo arranca nebulizando apenas recibe 5 V.
// MIST_DRIVE_BUTTON : un transistor/optoacoplador "aprieta" el botón táctil
//                     del módulo. Usalo si tu módulo arranca apagado.
#define MIST_DRIVE_POWER   0
#define MIST_DRIVE_BUTTON  1
#define MIST_DRIVE_MODE    MIST_DRIVE_POWER

#define MIST_ACTIVE_HIGH        1      // 1 = HIGH enciende (MOSFET canal N)
#define MIST_BUTTON_PULSE_MS    120    // duración de cada "apretón" (modo BUTTON)
#define MIST_BUTTON_GAP_MS      250    // pausa entre apretones
#define MIST_BUTTON_PRESSES_ON  1      // apretones para pasar de apagado a continuo
#define MIST_BUTTON_PRESSES_OFF 1      // apretones para apagar (2 si tu módulo tiene modo intermitente)

#define MIST_MAX_ON_MS          45000  // seguridad: máximo encendido continuo
#define MIST_COOLDOWN_MS        5000   // pausa obligatoria después de un corte de seguridad
#define MIST_DEFAULT_PULSE_ON   1500
#define MIST_DEFAULT_PULSE_OFF  3500
#define MIST_PULSE_MIN_MS       200
#define MIST_PULSE_MAX_MS       20000

// ── RAGE MODE ───────────────────────────────────────────────────
#define RAGE_DEFAULT_MS   4000
#define RAGE_MAX_MS       15000

// ── Pulsador físico ─────────────────────────────────────────────
#define BUTTON_ENABLED    1
#define BUTTON_LONG_MS    700   // mantener = RAGE; toque corto = siguiente efecto

// ── Batería (LiPo 1S) ───────────────────────────────────────────
// En la NodeMCU y el D1 mini, A0 ya tiene un divisor 220k/100k (rango 0-3.2 V).
// Sumando una resistencia de 100k en serie desde BAT+ el rango pasa a 0-4.2 V.
#define BATTERY_SENSE_ENABLED  0
#define BATTERY_FULL_SCALE_V   4.20f   // tensión que equivale a ADC = 1023
#define BATTERY_LOW_V          3.45f
#define BATTERY_CUTOFF_V       3.30f

// ── WiFi ────────────────────────────────────────────────────────
#define AP_SSID        "PSYCHO-MASK"
#define AP_PASSWORD    "psychomask"     // mínimo 8 caracteres
#define AP_CHANNEL     6
#define HOSTNAME       "psycho-mask"    // → http://psycho-mask.local
#define OTA_PASSWORD   "psycho-ota"

// Opcional: además del AP, unirse a una red existente (dejar "" para desactivar)
#define WIFI_STA_SSID      ""
#define WIFI_STA_PASSWORD  ""

// ── Persistencia ────────────────────────────────────────────────
#define SETTINGS_PATH      "/settings.json"
#define SETTINGS_SAVE_DELAY_MS  2500   // agrupa cambios antes de escribir la flash
