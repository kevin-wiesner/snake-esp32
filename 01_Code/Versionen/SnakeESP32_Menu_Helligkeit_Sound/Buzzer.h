#pragma once

class Buzzer {
public:
    Buzzer(int pin, int* volumePtr);

    void updateVolume();
    void playEat();
    void playDeath();

private:
    int buzzerPin;
    int* volume;
};
