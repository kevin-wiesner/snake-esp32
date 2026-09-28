#include "Buzzer.h"
#include <Arduino.h>

Buzzer::Buzzer(int pin, int* volumePtr) {
    buzzerPin = pin;
    volume = volumePtr;

    ledcSetup(1, 2000, 8);
    ledcAttachPin(buzzerPin, 1);
}

void Buzzer::updateVolume() {
    // wird vom Menü ständig aktualisiert
}

void Buzzer::playEat() {
    ledcWriteTone(1, 800);
    ledcWrite(1, *volume);
    delay(80);
    ledcWrite(1, 0);
}

void Buzzer::playDeath() {
    ledcWriteTone(1, 200);
    ledcWrite(1, *volume);
    delay(300);
    ledcWrite(1, 0);
}
