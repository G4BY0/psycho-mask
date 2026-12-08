# Changelog

## [1.0.0] — 2026-12-08

First public release.

### Firmware
- 10 effects for the WS2812B eyes, with a fluorescent-tube boot animation
- Mist maker control: off, continuous, pulse and bursts
- Mist safety cutoff at 45 s with a 5 s cool-down
- RAGE MODE from the web panel or the physical button
- Wi-Fi access point with captive portal and mDNS (`psycho-mask.local`)
- JSON REST API
- Settings saved to LittleFS
- Optional LiPo battery monitoring
- Over-the-air (OTA) updates

### Hardware & docs
- Default board: NodeMCU v2/v3 (also builds for Wemos D1 mini)
- Wiring diagram with an MT3608 5 V boost converter
- GIF and photos of the working mask

### Web panel
- Cel-shaded comic UI that works with no internet connection
- Animated mask preview, in sync with the real LEDs
- Demo mode when no mask is connected
