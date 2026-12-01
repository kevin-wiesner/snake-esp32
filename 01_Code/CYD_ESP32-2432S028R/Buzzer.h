#pragma once
#include <stdint.h>

// Buzzer / Lautsprecher.
// Board ESP32-2432S028R (07.11.2026): Der Lautsprecher haengt ueber den Verstaerker am DAC-Pin GPIO 26.
// Ein PWM-Rechteck (alte Fassung) kam dort nur als Knacken an. Deshalb erzeugt der ESP32-eigene
// Kosinus-Generator des DAC jetzt einen Sinuston (Hardware, ohne CPU-Last). Liegt der Pin nicht auf
// einem DAC-Pin (25/26), bleibt der alte PWM-Weg fuer den Testaufbau mit Piezo-Buzzer.
class Buzzer {
public:
  Buzzer(int pin, int channel);

  void begin();
  void setVolume(int vol);   // 0–255

  void playEat();
  void playDie();
  void playStart();   // drei Toene beim Einschalten (Board-Fassung)

private:
  int _pin;
  int _channel;
  int _volume = 180;  // Standardlautstaerke
  int _dacChannel = -1;   // 0 = GPIO 25, 1 = GPIO 26, -1 = kein DAC-Pin (PWM-Weg)

  void beep(uint16_t freq, int ms);
};
