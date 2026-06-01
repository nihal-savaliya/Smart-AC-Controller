/*
 * =====================================================
 *  Smart AC Controller — Version 1.0
 * =====================================================
 *  Control your air conditioner remotely from anywhere
 *  in the world using the Blynk IoT app.
 *
 *  Hardware:
 *    - ESP32 Dev Board
 *    - IR LED (940 nm)
 *    - BC547 NPN Transistor
 *    - 1kΩ resistor (GPIO4 → BC547 base)
 *    - 220Ω resistor (3.3V → IR LED anode)
 *    - IR Receiver module (for code capture only)
 *
 *  Connections:
 *    IR Receiver (setup only):
 *      VCC → 3.3V | GND → GND | OUT → GPIO15
 *
 *    IR LED Transmitter:
 *      GPIO4 → 1kΩ → BC547 Base
 *      BC547 Emitter → GND
 *      BC547 Collector → IR LED Cathode (short leg)
 *      3.3V → 220Ω → IR LED Anode (long leg)
 *
 *  Libraries required (install via Arduino Library Manager):
 *    - IRremoteESP8266  by crankyoldgit
 *    - Blynk             by Volodymyr Shymanskyy
 *
 *  Setup:
 *    1. Copy config.h.example → config.h
 *    2. Fill in your Wi-Fi credentials and Blynk tokens
 *    3. Flash to your ESP32
 *    4. Add a Button widget (Switch mode) on Virtual Pin V0
 *       in the Blynk app
 *
 *  GitHub: https://github.com/YOUR_USERNAME/smart-ac-controller
 *  License: MIT
 * =====================================================
 */

#include "config.h"
#include <WiFi.h>
#include "blynk_handler.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=============================");
  Serial.println(" Smart AC Controller v1.0");
  Serial.println("=============================");

  setupAcController();

  Serial.println("Connecting to WiFi and Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Connected!");
}

void loop() {
  Blynk.run();
}
