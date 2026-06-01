#ifndef AC_CONTROLLER_H
#define AC_CONTROLLER_H

#include <IRremoteESP8266.h>
#include <IRsend.h>

// ─────────────────────────────────────────────
//  Pin Configuration
// ─────────────────────────────────────────────
const uint16_t IR_LED_PIN = 4;  // GPIO pin connected to BC547 base resistor
IRsend irsend(IR_LED_PIN);

// ─────────────────────────────────────────────
//  AC State Tracking
// ─────────────────────────────────────────────
bool acPowerState = false;  // false = OFF, true = ON

// ─────────────────────────────────────────────
//  IR Byte Arrays (Daikin 216-bit protocol)
//
//  These bytes were captured from a Daikin AC remote.
//  If your AC is a different brand or model, you will
//  need to capture your own IR codes.
//
//  HOW TO CAPTURE YOUR OWN CODES:
//  1. Wire the IR receiver: VCC→3.3V, GND→GND, OUT→GPIO15
//  2. Upload the IRrecvDumpV3 example from IRremoteESP8266
//  3. Open Serial Monitor (115200 baud)
//  4. Point your AC remote at the receiver and press ON / OFF
//  5. Copy the raw byte array printed in Serial Monitor
//  6. Replace the arrays below with your captured values
//
//  Supported protocols by IRremoteESP8266:
//  https://github.com/crankyoldgit/IRremoteESP8266/blob/master/SupportedProtocols.md
// ─────────────────────────────────────────────

// AC ON command bytes (27 bytes for Daikin216)
uint8_t acOnState[27] = {
  0x11, 0xDA, 0x27, 0xF0, 0x00, 0x00, 0x00, 0x02, 0x11,
  0xDA, 0x27, 0x00, 0x00, 0x31, 0x30, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC2, 0x00, 0x00, 0xB4
};

// AC OFF command bytes (27 bytes for Daikin216)
uint8_t acOffState[27] = {
  0x11, 0xDA, 0x27, 0xF0, 0x00, 0x00, 0x00, 0x02, 0x11,
  0xDA, 0x27, 0x00, 0x00, 0x30, 0x30, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC2, 0x00, 0x00, 0xB3
};

// ─────────────────────────────────────────────
//  Functions
// ─────────────────────────────────────────────

void setupAcController() {
  irsend.begin();
  Serial.println("IR sender initialized on GPIO " + String(IR_LED_PIN));
}

void sendAcOn() {
  acPowerState = true;
  Serial.println("Sending AC ON signal...");

  // Signal is sent 5 times for reliability across different room sizes.
  // You can reduce this to 3 if your room is small and IR path is clear.
  for (int i = 0; i < 5; i++) {
    irsend.sendDaikin216(acOnState);
    delay(100);
  }

  Serial.println("AC ON signal sent.");
}

void sendAcOff() {
  acPowerState = false;
  Serial.println("Sending AC OFF signal...");

  for (int i = 0; i < 5; i++) {
    irsend.sendDaikin216(acOffState);
    delay(100);
  }

  Serial.println("AC OFF signal sent.");
}

#endif
