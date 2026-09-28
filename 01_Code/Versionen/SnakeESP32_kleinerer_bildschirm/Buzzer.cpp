#include "Buzzer.h"

Buzzer::Buzzer(int pwmChannel, int p, int* volumePtr)
: ch(pwmChannel), pin(p), vol(volumePtr) {}

void Buzzer::begin() {
  // PWM Channel wird im .ino per ledcSetup/Attach gemacht.
  stop();
}

uint8_t Buzzer::dutyFromVolume() const {
  int v = vol ? *vol : 0;       // 0..255
  v = constrain(v, 0, 255);
  // Passive Buzzer: Duty steuert "Lautstärke" (grob).
  // Nicht zu hoch -> sauberer Ton.
  return (uint8_t)map(v, 0, 255, 0, 140); // 0..140 von 255
}

void Buzzer::playTone(uint16_t freq, uint16_t ms) {
  if (!vol || *vol <= 0) {
    stop();
    return;
  }

  active = true;
  stopAtMs = millis() + ms;

  // ESP32 Arduino Core 2.0.x: ledcWriteTone verfügbar
  ledcWriteTone(ch, freq);
  ledcWrite(ch, dutyFromVolume());
}

void Buzzer::playEat() {
  playTone(1200, 60);
}

void Buzzer::playDie() {
  playTone(200, 280);
}

void Buzzer::stop() {
  active = false;
  stopAtMs = 0;
  ledcWrite(ch, 0);
  ledcWriteTone(ch, 0);
}

void Buzzer::update() {
  if (!active) return;
  if ((long)(millis() - stopAtMs) >= 0) {
    stop();
  }
}
