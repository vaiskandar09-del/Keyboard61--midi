#include <Arduino.h>
#include <Adafruit_TinyUSB.h>

Adafruit_USBD_MIDI usb_midi;

const uint8_t pinA[8] = {PA0, PA1, PA2, PA3, PA4, PA5, PA6, PA7};
const uint8_t pinB[8] = {PB0, PB1, PB2, PB3, PB4, PB5, PB6, PB7};

bool state[8][8] = {false};

void setup() {
  usb_midi.setStringDescriptor("STM32 MIDI Keyboard");
  usb_midi.begin();
  TinyUSB_Device_Init(0);

  pinMode(PC13, OUTPUT);
  digitalWrite(PC13, LOW);

  for (int i = 0; i < 8; i++) {
    pinMode(pinA[i], OUTPUT);
    digitalWrite(pinA[i], HIGH);
    pinMode(pinB[i], INPUT_PULLUP);
  }
}

void loop() {
  TinyUSB_Device_Task();

  for (int i = 0; i < 8; i++) {
    digitalWrite(pinA[i], LOW);
    delayMicroseconds(5);

    for (int j = 0; j < 8; j++) {
      bool pressed = (digitalRead(pinB[j]) == LOW);
      uint8_t note = 36 + (i * 8) + j;

      if (note <= 96 && pressed != state[i][j]) {
        state[i][j] = pressed;
        uint8_t packet[4];
        packet[0] = pressed ? 0x09 : 0x08;
        packet[1] = pressed ? 0x90 : 0x80;
        packet[2] = note;
        packet[3] = pressed ? 100 : 0;
        usb_midi.writePacket(packet);
      }
    }

    digitalWrite(pinA[i], HIGH);
  }
}
