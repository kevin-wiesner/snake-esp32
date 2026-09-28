#pragma once
#include <Arduino.h>

class Buzzer {
public:
  Buzzer(int pin, int channel);

  void begin();
  void setVolume(uint8_t v);
  uint8_t getVolume() const { return volume; }

  void playEat();    // kurzer Ton beim Apfel
  void playDeath();  // Ton beim Sterben

private:
  int buzzerPin;
  int buzzerChannel;
  uint8_t volume = 180;   // 0–255

  void toneOnce(uint16_t freq, uint16_t durationMs);
};
