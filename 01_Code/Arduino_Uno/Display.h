#pragma once
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "parameters.h"

class Display {
public:
    Display();
    void init();
    void clear();
    void drawCell(int row, int col, uint16_t color);
    void drawApple(int row, int col);

    Adafruit_ILI9341 tft;
};
