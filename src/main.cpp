#include <Arduino.h>
#include <USBMIDI.h>

USBMIDI midi;

// A0-A7 di keyboard disambung ke A0-A7 di Blackpill
// B0-B7 di keyboard disambung ke B0-B7 di Blackpill
const uint8_t pinA[8] = {PA0, PA1, PA2, PA3, PA4, PA5, PA6, PA7};
const uint8_t pinB[8] = {PB0, PB1, PB2, PB3, PB4, PB5, PB6, PB7};

bool state[64] = {false};

void setup() {
  midi.begin();
  for (int i = 0; i < 8; i++) {
    pinMode(pinA[i], INPUT_PULLUP);
    pinMode(pinB[i], INPUT);
  }
}

void loop() {
  for (int b = 0; b < 8; b++) {
    pinMode(pinB[b], OUTPUT);
    digitalWrite(pinB[b], LOW);
    delayMicroseconds(50);

    for (int a = 0; a < 8; a++) {
      int idx = b * 8 + a;
      bool pressed = (digitalRead(pinA[a]) == LOW);
      int note = 36 + idx; // mulai dari C2, 61 tuts

      if (pressed && !state[idx] && note < 97) {
        midi.sendNoteOn(0, note, 100);
      }
      if (!pressed && state[idx] && note < 97) {
        midi.sendNoteOff(0, note, 0);
      }
      state[idx] = pressed;
    }

    pinMode(pinB[b], INPUT);
  }
}
