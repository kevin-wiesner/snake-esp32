#pragma once

class Buzzer {
public:
  Buzzer(int pin, int channel);

  void begin();
  void setVolume(int vol);   // 0–255

  void playEat();
  void playDie();

private:
  int _pin;
  int _channel;
  int _volume = 180;  // Standardlautstärke

  void beepShort(int ms);
};
