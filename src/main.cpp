#include <Arduino.h>
#include <Adafruit_TinyUSB.h>

Adafruit_USBD_MIDI usb_midi;

const uint8_t pinA[8] = {PA0, PA1, PA2, PA3, PA4, PA5, PA6, PA7};
const uint8_t pinB[8] = {PB0, PB1, PB2, PB3, PB4, PB5, PB6, PB7};
bool state[64] = {false};

void sendNote(bool on, uint8_t note) {
  uint8_t packet[4] = {
    (uint8_t)(on ? 0x09 : 0x08),
    (uint8_t)(on ? 0x90 : 0x80),
    note,
    (uint8_t)(on ? 100 : 0)
  };
  usb_midi.writePacket(packet);
}

void setup() {
  usb_midi.begin();
  TinyUSB_Device_Init(0);
  for (int i = 0; i < 8; i++) {
    pinMode(pinA[i], INPUT_PULLUP);
    pinMode(pinB[i], INPUT);
  }
}

void loop() {
  TinyUSB_Device_Task();
  for (int b = 0; b < 8; b++) {
    pinMode(pinB[b], OUTPUT);
    digitalWrite(pinB[b], LOW);
    delayMicroseconds(50);
    for (int a = 0; a < 8; a++) {
      int idx = b * 8 + a;
      bool pressed = (digitalRead(pinA[a]) == LOW);
      int note = 36 + idx;
      if (pressed != state[idx] && note < 97) {
        sendNote(pressed, note);
      }
      state[idx] = pressed;
    }
    pinMode(pinB[b], INPUT);
  }
}
