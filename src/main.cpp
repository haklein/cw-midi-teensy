#include <Arduino.h>

const int pinDit = 2;
const int pinDah = 5;

const byte noteDit = 60; // C4
const byte noteDah = 62; // D4
const byte velocity = 100;
const byte channel = 1;

const uint32_t debounceMs = 10;

struct DebouncedInput {
  int pin;
  byte note;
  bool stableState;
  bool lastReading;
  uint32_t lastChangeMs;
};

DebouncedInput dit{pinDit, noteDit, HIGH, HIGH, 0};
DebouncedInput dah{pinDah, noteDah, HIGH, HIGH, 0};

void setup() {
  pinMode(pinDit, INPUT_PULLUP);
  pinMode(pinDah, INPUT_PULLUP);
}

static void handleKey(DebouncedInput &key) {
  bool reading = digitalRead(key.pin);

  if (reading != key.lastReading) {
    key.lastChangeMs = millis();
    key.lastReading = reading;
  }

  if ((millis() - key.lastChangeMs) >= debounceMs && reading != key.stableState) {
    key.stableState = reading;
    if (reading == LOW) {
      usbMIDI.sendNoteOn(key.note, velocity, channel);
    } else {
      usbMIDI.sendNoteOff(key.note, 0, channel);
    }
  }
}

void loop() {
  handleKey(dit);
  handleKey(dah);

  // Optional: process incoming MIDI to keep USB stack responsive
  while (usbMIDI.read()) {
    // no-op
  }
}
