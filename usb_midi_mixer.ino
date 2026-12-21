#include "MIDIUSB.h"

const int potPin = A0;                 // Крутилка на j8 (пин A0)
const int btnPins[3] = {2, 3, 4};      // Кнопки на a5 (пин 2), a6 (пин 3), a7 (пин 4)
const byte btnNotes[3] = {60, 62, 64}; // MIDI-ноты: C3 (60), D3 (62), E3 (64)

int lastMidiVal = -1;
int smoothVal = 0;
bool lastBtnStates[3] = {HIGH, HIGH, HIGH};

void sendCC(byte channel, byte control, byte value) {
  midiEventPacket_t event = {0x0B, 0xB0 | channel, control, value};
  MidiUSB.sendMIDI(event);
}

void sendNoteOn(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOn = {0x09, 0x90 | channel, pitch, velocity};
  MidiUSB.sendMIDI(noteOn);
}

void sendNoteOff(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOff = {0x08, 0x80 | channel, pitch, velocity};
  MidiUSB.sendMIDI(noteOff);
}

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);
  }
  smoothVal = analogRead(potPin);
}

void loop() {
  // 1. Крутилка (j8 / A0) -> Мастер-громкость
  int raw = analogRead(potPin);
  smoothVal = (smoothVal * 3 + raw) / 4;
  int midiVal = map(smoothVal, 0, 1023, 0, 127);

  if (abs(midiVal - lastMidiVal) >= 1) {
    sendCC(0, 7, midiVal);
    MidiUSB.flush();
    lastMidiVal = midiVal;
  }

  // 2. Три кнопки (a5, a6, a7 -> пины 2, 3, 4)
  for (int i = 0; i < 3; i++) {
    bool currentBtn = digitalRead(btnPins[i]);
    if (lastBtnStates[i] == HIGH && currentBtn == LOW) {
      sendNoteOn(0, btnNotes[i], 127);
      MidiUSB.flush();
      delay(25);
    } 
    else if (lastBtnStates[i] == LOW && currentBtn == HIGH) {
      sendNoteOff(0, btnNotes[i], 0);
      MidiUSB.flush();
      delay(25);
    }
    lastBtnStates[i] = currentBtn;
  }

  delay(5);
}
