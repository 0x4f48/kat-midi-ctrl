# BOSS KATANA AMP MIDI Controller


Small ESP32-based MIDI controller tailored for the BOSS Katana series: 4 physical buttons with LEDs, Bank A / Bank B / Effect modes, MIDI output, battery monitoring, and a Wi‑Fi OTA update portal.

**Features**
- 4-channel footswitch emulation with LED feedback
- Bank A / Bank B program change support
- Effect mode that sends MIDI CC messages
- Wi‑Fi softAP OTA update portal (served from the device)
- Battery voltage monitoring (ADC)

**Quick start (build & flash)**
Prerequisites: install and set up ESP‑IDF for your ESP32 development environment.

From the project root:

```bash
# build
idf.py build

# flash (replace /dev/ttyUSB0 with your serial device)
idf.py -p /dev/ttyUSB0 flash monitor
```

**Behavior and usage**

On first boot the device defaults to Bank A, Channel 1 active.
Single-button press: toggles the corresponding channel LED and sends a MIDI message (Program Change in Bank A/B, CC in Effect mode).
Two-button combos change modes:
Buttons 1+2 -> Bank A
Buttons 2+3 -> Effect mode (sends CC messages to reset/off effect channels)
Buttons 3+4 -> Bank B
Hold Button 4 while powering on to enter the Wi‑Fi OTA update portal instead of running the normal app.

**OTA (Wi‑Fi) update**

When OTA mode starts the ESP32 creates a softAP called ESP32 OTA Update.
Connect a phone or laptop to that AP (default AP gateway is usually 192.168.4.1) and open http://192.168.4.1/ to access the OTA page served by the device.
Upload a compiled firmware .bin via the web UI. The device will flash and reboot into the new image.

