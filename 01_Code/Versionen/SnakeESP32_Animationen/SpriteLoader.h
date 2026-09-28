#pragma once
#include <TFT_eSPI.h>

class SpriteLoader {
public:
    SpriteLoader(TFT_eSPI* tft);
    void drawAppleFrame(int frameIndex, int x, int y);

private:
    TFT_eSPI* tft;
    TFT_eSprite sprite;

    static const int FRAMES = 8;
    const uint16_t* appleFrames[FRAMES];
};
