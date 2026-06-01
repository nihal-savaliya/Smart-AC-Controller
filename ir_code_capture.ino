/*
 * =====================================================
 *  IR Code Capture — Smart AC Controller
 * =====================================================
 *  Use this sketch ONCE to read and save the IR codes
 *  from your AC remote control.
 *
 *  After capturing your codes, copy the byte arrays
 *  into ac_controller.h and flash the main sketch.
 *
 *  Hardware (temporary, only needed for this step):
 *    IR Receiver VCC  →  3.3V
 *    IR Receiver GND  →  GND
 *    IR Receiver OUT  →  GPIO 15
 *
 *  Library required:
 *    IRremoteESP8266 by crankyoldgit
 *    (Install via Arduino Library Manager)
 *
 *  Steps:
 *    1. Flash this sketch to your ESP32
 *    2. Open Serial Monitor at 115200 baud
 *    3. Point your AC remote at the IR receiver
 *    4. Press the POWER ON button on your remote
 *    5. Copy the printed byte array → paste into acOnState[] in ac_controller.h
 *    6. Press the POWER OFF button on your remote
 *    7. Copy the printed byte array → paste into acOffState[] in ac_controller.h
 *    8. Note the protocol name printed (e.g. DAIKIN216, SAMSUNG_AC, etc.)
 *       and update the irsend.sendXXX() call in ac_controller.h accordingly
 *
 *  Supported AC brands & protocols:
 *    https://github.com/crankyoldgit/IRremoteESP8266/blob/master/SupportedProtocols.md
 * =====================================================
 */

#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRac.h>
#include <IRtext.h>
#include <IRutils.h>

// ─────────────────────────────────────────────
//  Pin Configuration
// ─────────────────────────────────────────────
const uint16_t IR_RECV_PIN = 15;   // GPIO connected to IR receiver OUT pin

// ─────────────────────────────────────────────
//  Receiver Settings
// ─────────────────────────────────────────────
const uint16_t CAPTURE_BUFFER_SIZE = 1024;  // Buffer for raw IR signal
const uint8_t  TIMEOUT_MS          = 50;    // ms of silence = end of signal
const uint16_t MIN_UNKNOWN_SIZE    = 12;    // Ignore tiny unknown signals (noise)

IRrecv irrecv(IR_RECV_PIN, CAPTURE_BUFFER_SIZE, TIMEOUT_MS, true);
decode_results results;

// ─────────────────────────────────────────────
//  Setup
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("================================================");
  Serial.println("  IR Code Capture — Smart AC Controller");
  Serial.println("================================================");
  Serial.println("  Point your AC remote at the IR receiver");
  Serial.println("  and press any button.");
  Serial.println("  Waiting for signal...");
  Serial.println("================================================\n");

  irrecv.enableIRIn();
}

// ─────────────────────────────────────────────
//  Loop
// ─────────────────────────────────────────────
void loop() {
  if (!irrecv.decode(&results)) return;

  // Ignore very short unknown signals (likely noise)
  if (results.decode_type == UNKNOWN && results.rawlen < MIN_UNKNOWN_SIZE) {
    irrecv.resume();
    return;
  }

  Serial.println("================================================");
  Serial.println("  Signal received!");
  Serial.println("================================================");

  // Protocol name
  Serial.print("  Protocol : ");
  Serial.println(typeToString(results.decode_type, results.repeat));

  // Raw code value (useful for simple protocols like NEC, Sony)
  Serial.print("  Code     : 0x");
  Serial.println(resultToHexidecimal(&results));

  // Number of bytes
  Serial.print("  Bits     : ");
  Serial.println(results.bits);

  // ── Byte array (the part you copy into ac_controller.h) ──
  if (hasACState(results.decode_type)) {
    uint16_t stateLen = getCorrectedRawLength(&results);
    Serial.println();
    Serial.println("  ---- COPY THIS INTO ac_controller.h ----");
    Serial.print("  uint8_t acState[");
    Serial.print(results.bits / 8);
    Serial.println("] = {");
    Serial.print("    ");

    for (uint16_t i = 0; i < results.bits / 8; i++) {
      Serial.print("0x");
      if (results.state[i] < 0x10) Serial.print("0");  // leading zero
      Serial.print(results.state[i], HEX);
      if (i < (results.bits / 8) - 1) Serial.print(", ");
      // Newline every 9 bytes for readability
      if ((i + 1) % 9 == 0 && i < (results.bits / 8) - 1) {
        Serial.println();
        Serial.print("    ");
      }
    }

    Serial.println();
    Serial.println("  };");
    Serial.println("  -----------------------------------------");
  }

  // ── Human-readable decode (protocol details) ──
  Serial.println();
  Serial.println("  ---- FULL DECODE ----");
  Serial.println(resultToHumanReadableBasic(&results));

  // ── Send function hint ──
  Serial.println("  ---- USE THIS SEND FUNCTION ----");
  Serial.print("  irsend.send");
  Serial.print(typeToString(results.decode_type));
  Serial.println("(acState);");
  Serial.println("  ----------------------------------------");

  Serial.println("\n  Waiting for next signal...\n");

  irrecv.resume();  // Ready to receive the next signal
}
