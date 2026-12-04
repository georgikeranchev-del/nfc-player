#include "record_switch.h"
#include "pins.h"
#include <Arduino.h>

// GPIO36 is input only with no internal pull; the 100k pull-up is external.
void RecordSwitch::begin() { pinMode(Pins::RECORD_SWITCH, INPUT); }

// The ring holds the switch pressed until a record lifts it, which closes NC to LOAD_GND.
bool RecordSwitch::present() const { return digitalRead(Pins::RECORD_SWITCH) == LOW; }
