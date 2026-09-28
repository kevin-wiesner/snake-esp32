#pragma once
#include <Arduino.h>

class Buzzer {
public:
  Buzzer(int pwmChannel, int pin, int* volumePtr);

  void begin();
  void update();

  void playEat();
  void playDie();

  void stop();

private:
  int ch;
  int pin;
  int* vol; // 0..255

  bool active = false;
  unsigned long stopAtMs = 0;

  void playTone(uint16_t freq, uint16_t ms);
  uint8_t dutyFromVolume() const;
};
