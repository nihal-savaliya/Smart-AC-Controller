#ifndef BLYNK_HANDLER_H
#define BLYNK_HANDLER_H

#include <BlynkSimpleEsp32.h>
#include "ac_controller.h"

// ─────────────────────────────────────────────
//  Blynk Virtual Pin Handler
//
//  Virtual Pin: V0
//  Widget type: Button (Switch mode) in Blynk app
//
//  Value 1 → AC ON
//  Value 0 → AC OFF
// ─────────────────────────────────────────────
BLYNK_WRITE(V0)
{
  int value = param.asInt();

  if (value == 1) {
    sendAcOn();
  } else {
    sendAcOff();
  }
}

#endif
