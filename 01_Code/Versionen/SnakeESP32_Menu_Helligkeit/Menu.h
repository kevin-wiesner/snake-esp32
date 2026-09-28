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
    Menu(TFT_eSPI* display);

    void show();
    void hide();

    void draw();
    void update(bool up, bool down, bool left, bool right, bool pause, int tx, int ty, bool touch);

    bool isVisible() const { return visible; }
    bool shouldResume() const { return resumeFlag; }

    void setBrightness(int b);      // Regel von außen
    int  getBrightness() const { return brightness; }

private:
    TFT_eSPI* tft;
    bool visible = false;
    bool resumeFlag = false;

    int selected = 0;               // linker Menüpunkt
    int brightness = 128;           // 0–255 Regelbereich
    int volume = 128;               // später

    void drawLeftMenu();
    void drawRightPanel();
    void drawSlider(int value, int y);

    void handleSliderTouch(int tx, int ty);
    void handleSliderButtons(bool left, bool right);
};
