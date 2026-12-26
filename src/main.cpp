#include <Arduino.h>
#include <USBMIDI.h>

USBMIDI midi;
const uint8_t rowPins[8] = {PA1,PA2,PA3,PA4,PA5,PA6,PA7,PB0};
const uint8_t colPins[8] = {PB1,PB10,PB12,PB13,PB14,PB15,PA8,PA15};
bool keyState[64] = {false};
uint8_t keyNote[64] = {0};

void setup() {
  midi.begin();
  for (int i = 0; i < 8; i++) {
    pinMode(rowPins[i], OUTPUT);
    digitalWrite(rowPins[i], HIGH);
    pinMode(colPins[i], INPUT_PULLUP);
  }
}

void loop() {
  for (int r = 0; r < 8; r++) {
    digitalWrite(rowPins[r], LOW);
    delayMicroseconds(30);
    for (int c = 0; c < 8; c++) {
      int idx = r * 8 + c;
      if (idx >= 61) continue;
      bool pressed = digitalRead(colPins[c]) == LOW;
      if (pressed && !keyState[idx]) {
        keyNote[idx] = 36 + idx;
        midi.sendNoteOn(0, keyNote[idx], 100);
      }
      if (!pressed && keyState[idx]) {
        midi.sendNoteOff(0, keyNote[idx], 0);
      }
      keyState[idx] = pressed;
    }
    digitalWrite(rowPins[r], HIGH);
  }
  delay(2);
}
