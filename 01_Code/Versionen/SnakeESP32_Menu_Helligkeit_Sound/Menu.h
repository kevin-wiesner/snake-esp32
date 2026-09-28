#pragma once
#include <TFT_eSPI.h>

enum MenuItem {
    MENU_BRIGHTNESS,
    MENU_VOLUME,
    MENU_RESUME,
    MENU_COUNT
};

class Menu {
public:
    Menu(TFT_eSPI* display, int* brightnessPtr, int* volumePtr);

    void show();
    void hide();
    void draw();

    bool isVisible() const { return visible; }
    bool shouldResume() const { return resumeFlag; }

    void update(bool up, bool down, bool left, bool right, bool pause,
                int tx, int ty, bool touch);

private:
    TFT_eSPI* tft;

    bool visible = false;
    bool resumeFlag = false;

    int selected = 0;

    int* brightness;
    int* volume;

    void drawLeftMenu();
    void drawRightPanel();
    void drawSlider(int value, int y);

    void handleSliderTouch(int tx, int ty);
    void handleSliderButtons(bool left, bool right);
};
