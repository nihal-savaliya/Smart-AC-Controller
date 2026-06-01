# 🌬️ Smart AC Controller — v1.0

Control your air conditioner remotely from **anywhere in the world** using an ESP32 and the Blynk IoT app.

> **The problem it solves:** My room is large and takes a long time to cool down. Coming home in summer means waiting 20–30 minutes in the heat. With this project, I can turn the AC on from kilometers away — so the room is already cool when I arrive.

---

## ✨ Features (v1.0)

- 📱 **Remote ON/OFF** — Control your AC from anywhere via the Blynk app
- ⚡ **Instant response** — Commands execute in under 1 second
- 🔁 **Reliable IR transmission** — Signal sent 5× per command with BC547 amplifier
- 🌐 **Works over mobile data or any internet connection**

---

## 🔧 Hardware Required

| Component | Notes |
|-----------|-------|
| ESP32 Dev Board | Any standard ESP32 board |
| IR LED (940 nm) | Standard 5mm IR LED |
| BC547 NPN Transistor | Amplifies GPIO signal for longer IR range |
| 1kΩ Resistor | Base resistor for BC547 |
| 220Ω Resistor | Current limiting for IR LED |
| IR Receiver Module | TSOP1738 or similar — only needed during code capture |
| Jumper wires + breadboard | For prototyping |

**Total cost: ~₹150–300 / $2–4**

---

## 🔌 Wiring

### IR LED Transmitter (main circuit)

```
ESP32 GPIO4  ──  1kΩ  ──  BC547 Base (B)
BC547 Emitter (E)  ──  GND
BC547 Collector (C)  ──  IR LED Short Leg (Cathode −)
3.3V  ──  220Ω  ──  IR LED Long Leg (Anode +)
```

> **Why BC547?** The ESP32 GPIO can only supply ~12 mA — not enough to drive the IR LED with enough power to reach the AC unit across a large room. The BC547 transistor acts as a switch, letting the full 3.3V rail power the LED.

### IR Receiver (code capture only — remove after setup)

```
IR Receiver VCC  ──  3.3V
IR Receiver GND  ──  GND
IR Receiver OUT  ──  GPIO15
```

---

## 📲 Blynk App Setup

1. Create a free account at [blynk.cloud](https://blynk.cloud)
2. Create a new **Template** → name it `Smart AC Controller`
3. Add a **Button** widget → set to **Switch** mode → assign to **Virtual Pin V0**
4. Copy your **Template ID**, **Template Name**, and **Auth Token**

---

## 🚀 Getting Started

### 1. Install Libraries
In Arduino IDE → Library Manager, install:
- `IRremoteESP8266` by crankyoldgit
- `Blynk` by Volodymyr Shymanskyy

### 2. Capture Your AC's IR Codes

> Skip this step if you have a **Daikin** AC — the default codes in `ac_controller.h` should work.

1. Wire the IR receiver (see wiring above)
2. Open **File → Examples → IRremoteESP8266 → IRrecvDumpV3**
3. Upload to ESP32, open Serial Monitor at 115200 baud
4. Point your AC remote at the receiver, press **Power ON**
5. Copy the printed byte array and replace `acOnState[]` in `ac_controller.h`
6. Repeat for **Power OFF** → replace `acOffState[]`

See the [IRremoteESP8266 supported protocols list](https://github.com/crankyoldgit/IRremoteESP8266/blob/master/SupportedProtocols.md) to find the correct `irsend.sendXXX()` function for your AC brand.

### 3. Configure Credentials

```bash
# Copy the example config file
cp config.h.example config.h
```

Edit `config.h` and fill in your values:

```cpp
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart AC Controller"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";
```


### 4. Flash & Test

1. Open `Smart_AC_Controller.ino` in Arduino IDE
2. Select your ESP32 board and COM port
3. Click Upload
4. Open Serial Monitor — you should see `Connected!`
5. Open the Blynk app and tap the button — AC should respond!

---

## 📁 Project Structure

```
SmartACController/
├── Smart_AC_Controller.ino  # Main sketch
├── ac_controller.h          # IR codes and transmit logic
├── blynk_handler.h          # Blynk virtual pin handler
├── config.h.example         # Credentials template (copy → config.h)
└── config.h                 # Your credentials (gitignored, never commit)
```

---

================================================================
  SMART AC CONTROLLER — PROJECT ROADMAP
================================================================

BASE MODEL (v1.0) — BUILT & WORKING
----------------------------------------------------------------
  [DONE] Remote ON / OFF
         Turn your AC on or off from anywhere in the world
         via the Blynk app. Solves the hot-room problem.

================================================================

IDEAS FOR v2.0
----------------------------------------------------------------
  [IDEA] Good Sleep Mode
         Auto schedule — cool room before sleep, off mid-night,
         back on before wake-up.

  [IDEA] GPS Auto ON
         Triggers when your phone is X km from home —
         room cools before you arrive.

  [IDEA] Departure Auto OFF
         Detects when you leave home and turns the AC off
         automatically.

================================================================

IDEAS FOR v3.0
----------------------------------------------------------------
  [IDEA] Temperature Monitoring
         DHT22 sensor shows live room temp and humidity
         in the Blynk app.

  [IDEA] Smart Thermostat
         Auto maintains a target temperature — turns AC on/off
         based on sensor readings.

  [IDEA] Energy Tracker        (v3.1)
         Logs daily AC runtime and estimates electricity
         cost over time.

  [IDEA] Weekly Schedule       (v3.1)
         Set recurring ON/OFF times for each day of the week.

================================================================

IDEAS FOR v4.0
----------------------------------------------------------------
  [IDEA] Voice Control
         Google Assistant or Alexa —
         "Hey Google, turn on the AC."

  [IDEA] Telegram Bot
         Control AC and get status updates via a
         Telegram chat bot.

  [IDEA] Multi-Room Support
         Add more ESP32 units for other rooms —
         control all from one app.

================================================================
  Base model is live. Everything above is open for ideas,
  suggestions, and contributions!
================================================================

---

## 🛠️ Troubleshooting

| Problem | Fix |
|---------|-----|
| AC not responding | Point IR LED directly at AC receiver window. Try reducing the distance first. |
| ESP32 not connecting | Ensure you're on 2.4 GHz Wi-Fi (ESP32 doesn't support 5 GHz). Double-check SSID/password. |
| Wrong IR codes | Re-capture using IR receiver. Reduce ambient light interference. |
| Blynk shows offline | Check internet connection, restart ESP32. |

---

*Built to solve a real problem — no more coming home to a hot room! 🏠❄️*
