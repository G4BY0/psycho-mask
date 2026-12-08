<div align="center">

<img src="docs/img/demo.gif" alt="La máscara echando humo y prendiendo los ojos" height="420">
&nbsp;
<img src="docs/img/cosplay.webp" alt="Cosplay de Psycho con la máscara terminada" height="420">

# PSYCHO MASK

**Máscara de Psycho (Borderlands) con ojos LED RGB, humo real y control por WiFi desde el celu.**

ESP8266 · 2× WS2812B · atomizador ultrasónico · LiPo 1S · panel web estilo cómic

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP8266-f5822a?logo=platformio&logoColor=white)](https://platformio.org/)
[![Arduino](https://img.shields.io/badge/framework-Arduino-00979D?logo=arduino&logoColor=white)](https://github.com/esp8266/Arduino)
[![Build](https://github.com/G4BY0/psycho-mask/actions/workflows/build.yml/badge.svg)](https://github.com/G4BY0/psycho-mask/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/licencia-MIT-yellow.svg)](LICENSE)
![Hecho en Argentina](https://img.shields.io/badge/hecho%20en-Argentina-74acdf)

</div>

---

## Contenido

- [El proyecto](#el-proyecto)
- [Qué hace](#qué-hace)
- [Panel de control](#panel-de-control)
- [Hardware](#hardware)
- [Firmware](#firmware)
- [Cómo flashearla](#cómo-flashearla)
- [Cómo usarla](#cómo-usarla)
- [API REST](#api-rest)
- [Configuración](#configuración)
- [Estructura del repo](#estructura-del-repo)
- [Seguridad](#seguridad)
- [Problemas comunes](#problemas-comunes)
- [Próximos pasos](#próximos-pasos)

---

## El proyecto

Un cosplay de **Psycho** con una máscara que cobra vida. Detrás de la máscara va todo:

- un **ESP8266** que levanta su propia red WiFi y sirve una página de control,
- **dos LEDs WS2812B** que hacen de ojos, cada uno detrás de un lente sacado de unos anteojos de sol (el vidrio oscuro difumina el punto de luz y hace que el ojo brille parejo),
- un **humidificador ultrasónico** que tira vapor de agua por el bozal,
- una **batería LiPo** con su **módulo cargador**, para que funcione toda la convención sin cables.

Desde el celular se elige el efecto de los ojos, el color y el brillo, se prende el humo y, para los momentos importantes, se aprieta **RAGE!**: los ojos se prenden fuego y sale una bocanada de humo.

<table>
  <tr>
    <td align="center"><img src="docs/img/eyes-on.webp" alt="Ojos LED prendidos en rojo" width="320"></td>
    <td align="center"><img src="docs/img/inside.webp" alt="Electrónica montada por dentro de la máscara" width="320"></td>
  </tr>
  <tr>
    <td align="center"><sub>Ojos encendidos detrás de los lentes</sub></td>
    <td align="center"><sub>Por dentro: NodeMCU, cableado y atomizador</sub></td>
  </tr>
</table>

## Qué hace

| | |
|---|---|
| 👁️ **10 efectos de ojos** | fijo, respiración, parpadeo, locura (flicker), latido, estroboscópico, arcoíris, sirena, glitch y apagado |
| 🎨 **Color libre** | paleta con 9 colores "elementales" más selector RGB |
| 💨 **Humo en 3 modos** | apagado, continuo y pulso configurable, más ráfagas de 1.5 s, 4 s y 8 s |
| 🔥 **RAGE MODE** | ojos rojos desincronizados con fogonazos blancos + humo, desde la web o con el pulsador |
| 🛡️ **Corte de seguridad** | el atomizador nunca queda prendido más de 45 s seguidos (no se quema si se queda sin agua) |
| 📶 **WiFi propio + portal cautivo** | te conectás a `PSYCHO-MASK` y la página se abre sola |
| 💾 **Memoria** | recuerda efecto, color, brillo, velocidad y pulso entre encendidos |
| 🔋 **Batería** | medición opcional de la LiPo, baja el brillo cuando queda poca y corta el humo si está crítica |
| 🔁 **OTA** | se actualiza el firmware por WiFi sin abrir la máscara |
| 🧪 **Modo demo** | la página funciona sin la máscara, con un ESP8266 simulado, ideal para mostrarla |

## Panel de control

Una sola página, sin frameworks ni dependencias externas: pesa ~55 KB y anda offline desde el ESP8266. La máscara dibujada arriba **corre el mismo motor de efectos que el firmware** (portado de C++ a JS), así que lo que ves en pantalla es lo que hacen los LEDs.

<div align="center">
<img src="docs/img/ui-desktop.png" alt="Panel de control en escritorio" width="68%">
&nbsp;
<img src="docs/img/ui-mobile.png" alt="Panel de control en el celular" width="26%">
</div>

Detalles:

- estética cel-shaded tipo cómic: tinta negra gruesa, trama de puntos, sombras duras y onomatopeyas
- la máscara habla con frases al azar en un globito de diálogo
- RAGE sacude la pantalla, hace vibrar el celu y muestra la explosión a pantalla completa
- el humo se ve saliendo del bozal en la vista previa cuando el atomizador está prendido
- accesible: botones con `aria-pressed`, foco visible y `prefers-reduced-motion`

## Hardware

### Componentes

| Cant. | Componente | Notas |
|:---:|---|---|
| 1 | **NodeMCU v2/v3** (ESP8266) | o Wemos D1 mini, hay un entorno para cada una |
| 2 | **LED WS2812B** | en cadena: DOUT del izquierdo → DIN del derecho |
| 2 | Lentes de anteojos de sol | delante de los LEDs, hacen de difusor |
| 1 | **Módulo humidificador ultrasónico** 5 V | los de USB con pastilla piezo de 16-20 mm |
| 1 | MOSFET canal N logic-level | AO3400, IRLZ44N o similar |
| 1 | **Batería LiPo 1S** (3.7 V) | |
| 1 | **Elevador MT3608** | LiPo → 5 V para la placa, los LEDs y el atomizador |
| 1 | **Módulo cargador TP4056** con protección (DW01) | carga por USB |
| 1 | Interruptor deslizante | corte general |
| 1 | Resistencia 330 Ω | en serie con la línea de datos de los LEDs |
| 1 | Resistencia 220 Ω + 10 kΩ | gate y pull-down del MOSFET |
| 1 | Capacitor 470-1000 µF | entre VBAT y GND, junto a los LEDs |
| 1 | Pulsador *(opcional)* | cambiar efecto / RAGE sin el celu |
| 1 | Resistencia 100 kΩ *(opcional)* | para medir la batería por A0 |

### Conexiones

<img src="docs/wiring.svg" alt="Diagrama de conexiones" width="100%">

| Señal | Pin | GPIO | Va a |
|---|:---:|:---:|---|
| Datos de los ojos | `D2` | 4 | DIN del primer WS2812B (con 330 Ω) |
| Humo | `D1` | 5 | gate del MOSFET |
| Pulsador | `D5` | 14 | pulsador a GND (pull-up interno) |
| Batería | `A0` | ADC | VBAT a través de 100 kΩ |

> [!NOTE]
> Se eligieron `D1`, `D2` y `D5` porque no son pines de arranque del ESP8266: el humo no se prende solo mientras bootea.

### Alimentación

LiPo → TP4056 → interruptor → **elevador MT3608 a 5 V**, y de ahí salen la NodeMCU (pin `VIN`), los dos WS2812B y el atomizador. El elevador es necesario porque el regulador AMS1117 de la NodeMCU pide unos 4.3 V o más en `VIN`, más de lo que da la LiPo, y porque el atomizador rinde mucho mejor a 5 V.

Los WS2812B a 5 V esperan un "1" lógico de al menos 3.5 V y el ESP8266 da 3.3 V. Con cables cortos y la resistencia de 330 Ω anda sin problemas. Si el primer LED titila o muestra colores raros, agregá un conversor de nivel (74AHCT125) o alimentá solo los LEDs directo de la LiPo.

## Firmware

```mermaid
flowchart LR
    subgraph ESP8266
        LOOP[loop principal<br/>no bloqueante]
        EYES[Eyes<br/>motor de efectos 60 fps]
        MIST[Mist<br/>pulso + corte de seguridad]
        BAT[Battery<br/>EMA + curva LiPo]
        BTN[Button<br/>corto / largo]
        CFG[(LittleFS<br/>settings.json)]
        WEB[Web<br/>AP + DNS + HTTP + mDNS]
        OTA[ArduinoOTA]
    end
    PHONE([📱 celular]) -- WiFi PSYCHO-MASK --> WEB
    WEB -- /api/* --> EYES & MIST
    LOOP --> EYES --> LEDS[[2× WS2812B]]
    LOOP --> MIST --> FOG[[atomizador]]
    BTN --> LOOP
    BAT --> LOOP
    LOOP <--> CFG
```

- **Todo es no bloqueante**: no hay `delay()`, así los LEDs a 60 fps, el humo, el botón y el WiFi conviven sin trabarse.
- **Corte de seguridad del humo**: cuenta cuánto lleva prendido y lo corta a los `MIST_MAX_ON_MS`, con 5 s de enfriamiento obligatorio.
- **Dos formas de manejar el atomizador**: cortando la alimentación con el MOSFET (`MIST_DRIVE_POWER`) o simulando el botón táctil del módulo (`MIST_DRIVE_BUTTON`) para los que arrancan apagados.
- **El humo siempre arranca apagado**, aunque se haya apagado la máscara con el humo prendido.
- **Guardado con debounce**: los cambios se juntan y se escriben 2.5 s después del último, para no gastar la flash mientras movés un slider.

Uso de recursos en la NodeMCU: **RAM 39 %** · **Flash 38 %**.

## Cómo flashearla

Hace falta [PlatformIO](https://platformio.org/) (extensión de VS Code o CLI).

```bash
git clone https://github.com/G4BY0/psycho-mask.git
cd psycho-mask

pio run -t upload      # 1. firmware
pio run -t uploadfs    # 2. página web (carpeta data/ → LittleFS)
pio device monitor     # 3. (opcional) ver el log por serie
```

> [!IMPORTANT]
> Hay que hacer **los dos** uploads. Si solo subís el firmware, la máscara funciona pero la página devuelve 404.

Para un Wemos D1 mini: `pio run -e d1_mini -t upload`.

**Por WiFi (OTA)**: conectate a la red de la máscara y corré

```bash
pio run -e ota -t upload
```

Cada push a `main` compila el firmware y la imagen de LittleFS en GitHub Actions. Si creás un tag `v*`, los `.bin` se adjuntan a un Release.

## Cómo usarla

1. Prendé la máscara: los ojos arrancan parpadeando como un tubo fluorescente.
2. En el celu, conectate a la red **`PSYCHO-MASK`**, clave **`psychomask`**.
3. La página se abre sola (portal cautivo). Si no aparece, entrá a **http://192.168.4.1** o **http://psycho-mask.local**.

**Pulsador físico** (si lo pusiste):

| Gesto | Acción |
|---|---|
| Toque corto | siguiente efecto de ojos |
| Mantener 0.7 s | **RAGE** (4 s de furia + humo) |

**Para probar la página sin la máscara**:

```bash
node tools/dev-server.mjs   # → http://localhost:8787 en modo demo
```

## API REST

Todo lo que hace la página se puede hacer con `curl` o desde otra app. Cada `POST` devuelve el estado completo.

| Método | Ruta | Body | Qué hace |
|---|---|---|---|
| `GET` | `/api/state` | | estado completo |
| `POST` | `/api/eyes` | `{"mode","color","brightness","speed"}` | cambia los ojos (todos los campos son opcionales) |
| `POST` | `/api/mist` | `{"mode","pulseOn","pulseOff","burst"}` | `mode`: `off`·`on`·`pulse`; `burst` en ms |
| `POST` | `/api/rage` | `{"ms":4000}` | RAGE MODE (máx. 15 s) |
| `POST` | `/api/reboot` | | reinicia el ESP8266 |

Modos de ojos: `off` `solid` `breathe` `blink` `flicker` `heartbeat` `strobe` `rainbow` `siren` `glitch`

```bash
# ojos verdes corrosivos latiendo
curl -X POST http://192.168.4.1/api/eyes -H 'Content-Type: application/json' -d '{"mode":"heartbeat","color":"#57ff1a","speed":70}'

# 3 segundos de humo
curl -X POST http://192.168.4.1/api/mist -H 'Content-Type: application/json' -d '{"burst":3000}'
```

<details>
<summary>Ejemplo de <code>GET /api/state</code></summary>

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

## Configuración

Todo lo que depende de cómo está armada tu máscara se cambia en [`include/config.h`](include/config.h):

| Define | Por defecto | Para qué |
|---|---|---|
| `PIN_EYES` / `PIN_MIST` / `PIN_BUTTON` | `D2` / `D1` / `D5` | pines |
| `MIST_DRIVE_MODE` | `MIST_DRIVE_POWER` | `MIST_DRIVE_BUTTON` si tu atomizador arranca apagado |
| `MIST_BUTTON_PRESSES_OFF` | `1` | ponelo en `2` si tu módulo tiene un modo intermitente |
| `MIST_MAX_ON_MS` | `45000` | corte de seguridad |
| `BUTTON_ENABLED` | `1` | pulsador físico |
| `BATTERY_SENSE_ENABLED` | `0` | `1` si agregaste la resistencia de 100 kΩ a A0 |
| `AP_SSID` / `AP_PASSWORD` | `PSYCHO-MASK` / `psychomask` | red WiFi de la máscara |
| `WIFI_STA_SSID` | `""` | además, unirse a una red existente |
| `OTA_PASSWORD` | `psycho-ota` | clave para actualizar por WiFi |

## Estructura del repo

```
psycho-mask/
├── include/config.h        ← pines y parámetros de TU máscara
├── src/
│   ├── main.cpp            setup / loop, RAGE, guardado
│   ├── eyes.*              motor de efectos de los WS2812B
│   ├── mist.*              atomizador + corte de seguridad
│   ├── battery.*           medición de la LiPo
│   ├── button.h            pulsador con antirrebote
│   ├── settings.*          persistencia en LittleFS
│   └── web.*               AP, portal cautivo, mDNS y API REST
├── data/                   la página (se sube con uploadfs)
│   ├── index.html
│   ├── style.css
│   └── app.js              UI + port JS del motor de efectos + modo demo
├── docs/                   diagrama y fotos
├── tools/dev-server.mjs    servidor local para diseñar la UI
└── platformio.ini
```

## Seguridad

> [!WARNING]
> **Estroboscópico**: los modos `strobe`, `glitch` y RAGE parpadean rápido. Ojo con personas fotosensibles en la convención.

- **Agua**: el atomizador sin agua se recalienta y se rompe. El corte de 45 s ayuda, pero revisá el tanque.
- **LiPo**: usá un TP4056 *con* protección (el que tiene el chip DW01). No la cargues dentro de la máscara puesta y aislá bien los terminales.
- **Electrónica + humedad**: dejá el ESP8266 lejos de la salida del vapor o protegelo con barniz conformal o termocontraíble.
- **Visión**: los lentes oscuros reducen el brillo, pero no pongas los LEDs al máximo cerca de tus propios ojos.

## Problemas comunes

| Síntoma | Causa probable |
|---|---|
| La página da 404 | faltó `pio run -t uploadfs` |
| Los ojos muestran colores cambiados | tu tira es RGB y no GRB: cambiá `EYES_PIXEL_TYPE` a `NEO_RGB + NEO_KHZ800` |
| El primer LED anda raro o titila | falta la resistencia de 330 Ω o el capacitor de 1000 µF |
| El humo no arranca con `ON` | tu módulo necesita que le aprieten el botón: usá `MIST_DRIVE_BUTTON` |
| El humo se apaga solo | es el corte de seguridad, está bien: dale `ON` de nuevo o usá `PULSO` |
| El ESP se reinicia al prender el humo | caída de tensión: capacitor más grande en la salida del MT3608 o un elevador aparte para el atomizador |
| El celu se desconecta de la red | Android se va de redes sin internet: elegí "mantener conexión" |

## Próximos pasos

- [ ] Sonidos: un DFPlayer mini con frases y risas
- [ ] Micrófono: que los ojos reaccionen a la voz
- [ ] Acelerómetro: RAGE automático al sacudir la cabeza
- [ ] PCB propia en KiCad para reemplazar el cableado punto a punto
- [ ] Carcasa impresa en 3D para la electrónica

---

<div align="center">

Hecho a mano por **[G4BY](https://github.com/G4BY0)** · Licencia [MIT](LICENSE)

<sub>Proyecto de fans sin fines de lucro. No está afiliado con Gearbox Software ni 2K. Borderlands y Psycho son marcas de sus respectivos dueños. Las ilustraciones de la UI son originales.</sub>

</div>
