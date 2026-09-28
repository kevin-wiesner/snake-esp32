#include "Buzzer.h"

Buzzer::Buzzer(int pin, int channel) {
  buzzerPin     = pin;
  buzzerChannel = channel;
}

void Buzzer::begin() {
  pinMode(buzzerPin, OUTPUT);
  ledcSetup(buzzerChannel, 4000, 8);   // 4 kHz Basis, 8 Bit
  ledcAttachPin(buzzerPin, buzzerChannel);
  ledcWriteTone(buzzerChannel, 0);     // aus
}

void Buzzer::setVolume(uint8_t v) {
  volume = v;
}

void Buzzer::toneOnce(uint16_t freq, uint16_t durationMs) {
  if (volume == 0) return;

  ledcWriteTone(buzzerChannel, freq);
  ledcWrite(buzzerChannel, volume);
  delay(durationMs);
  ledcWriteTone(buzzerChannel, 0);
}

void Buzzer::playEat() {
  toneOnce(1500, 40);  // kurzer hoher Ping
}

void Buzzer::playDeath() {
  toneOnce(400, 180);  // tiefer Ton
}
