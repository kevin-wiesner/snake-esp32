#include "Buzzer.h"
#include <Arduino.h>

Buzzer::Buzzer(int pin, int channel)
: _pin(pin), _channel(channel) {}

void Buzzer::begin() {
  ledcSetup(_channel, 2000, 8);   // 2 kHz, 8-Bit
  ledcAttachPin(_pin, _channel);
  ledcWrite(_channel, 0);
}

void Buzzer::setVolume(int vol) {
  if (vol < 0) vol = 0;
  if (vol > 255) vol = 255;
  _volume = vol;
}

void Buzzer::beepShort(int ms) {
  if (_volume <= 0) return;

  // Ein Piezo ist bei 50 % Tastverhältnis am lautesten, darüber wird er leiser.
  // Deshalb 0–255 auf 0–128 abbilden.
  int duty = map(_volume, 0, 255, 0, 128);
  ledcWrite(_channel, duty);
  delay(ms);
  ledcWrite(_channel, 0);
}

void Buzzer::playEat() {
  beepShort(40);
}

void Buzzer::playDie() {
  beepShort(150);
}
