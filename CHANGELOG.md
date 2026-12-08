# Changelog

## [1.0.0] — 2026-12-08

Primera versión publicada.

### Firmware
- 10 efectos para los ojos WS2812B, con arranque tipo tubo fluorescente
- Control del atomizador: apagado, continuo, pulso y ráfagas
- Corte de seguridad del humo a los 45 s con enfriamiento de 5 s
- RAGE MODE desde la web o con el pulsador
- Punto de acceso WiFi con portal cautivo y mDNS (`psycho-mask.local`)
- API REST en JSON
- Configuración guardada en LittleFS
- Medición opcional de la batería LiPo
- Actualización por WiFi (OTA)

### Panel web
- Interfaz estilo cómic cel-shaded que funciona sin internet
- Vista previa animada de la máscara, sincronizada con los LEDs
- Modo demo cuando no hay máscara conectada
