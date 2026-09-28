#include "Menu.h"

#define PANEL_X 140     // rechter Bereich beginnt bei X=140
#define SLIDER_W 150    // Breite des Reglers
#define SLIDER_H 20     // Höhe
#define SLIDER_Y 80     // Y Position

Menu::Menu(TFT_eSPI* display) {
    tft = display;
}

void Menu::show() {
    visible = true;
    resumeFlag = false;
    draw();
}

void Menu::hide() {
    visible = false;
}

void Menu::draw() {
    tft->fillScreen(TFT_DARKGREY);

    drawLeftMenu();
    drawRightPanel();
}

void Menu::drawLeftMenu() {
    tft->setTextDatum(ML_DATUM);
    tft->setTextSize(2);

    const char* items[MENU_COUNT] = {
        "Brightness",
        "Volume",
        "Resume Game"
    };

    int y = 40;
    for (int i = 0; i < MENU_COUNT; i++) {
        if (i == selected)
            tft->setTextColor(TFT_YELLOW, TFT_DARKGREY);
        else
            tft->setTextColor(TFT_WHITE, TFT_DARKGREY);

        tft->drawString(items[i], 10, y);
        y += 35;
    }
}

void Menu::drawRightPanel() {
    // rechter Bereich
    tft->fillRect(PANEL_X, 0, 320 - PANEL_X, 240, TFT_BLACK);

    if (selected == MENU_BRIGHTNESS) {
        tft->setTextColor(TFT_WHITE, TFT_BLACK);
        tft->drawString("Brightness", PANEL_X + 10, 20);
        drawSlider(brightness, SLIDER_Y);
    }

    if (selected == MENU_VOLUME) {
        tft->setTextColor(TFT_WHITE, TFT_BLACK);
        tft->drawString("Volume", PANEL_X + 10, 20);
        drawSlider(volume, SLIDER_Y);
    }

    if (selected == MENU_RESUME) {
        tft->setTextColor(TFT_GREEN, TFT_BLACK);
        tft->setTextSize(3);
        tft->drawString("RESUME", PANEL_X + 30, 100);
    }
}

void Menu::drawSlider(int value, int y) {
    int x = PANEL_X + 10;

    // Box
    tft->drawRect(x, y, SLIDER_W, SLIDER_H, TFT_WHITE);

    // Füllung
    int fillW = map(value, 0, 255, 0, SLIDER_W);
    tft->fillRect(x + 1, y + 1, fillW, SLIDER_H - 2, TFT_GREEN);
}

void Menu::setBrightness(int b) {
    brightness = constrain(b, 0, 255);
}

// ---------------------------------------------------------
// TOUCH + BUTTON UPDATE
// ---------------------------------------------------------

void Menu::update(bool up, bool down, bool left, bool right, bool pause,
                  int tx, int ty, bool touch) 
{
    resumeFlag = false;

    // Menüauswahl ändern (links)
    if (up) {
        selected--;
        if (selected < 0) selected = MENU_COUNT - 1;
        draw();
    }

    if (down) {
        selected++;
        if (selected >= MENU_COUNT) selected = 0;
        draw();
    }

    // Slider Bedienung
    if (selected == MENU_BRIGHTNESS || selected == MENU_VOLUME) {

        if (left || right) {
            handleSliderButtons(left, right);
            drawRightPanel();
        }

        if (touch) {
            handleSliderTouch(tx, ty);
            drawRightPanel();
        }
    }

    // Resume
    if (selected == MENU_RESUME && (pause || right)) {
        resumeFlag = true;
        visible = false;
    }
}

// Touch-Regler
void Menu::handleSliderTouch(int tx, int ty) {
    int x = PANEL_X + 10;
    if (ty >= SLIDER_Y && ty <= SLIDER_Y + SLIDER_H) {
        int val = map(tx, x, x + SLIDER_W, 0, 255);
        val = constrain(val, 0, 255);

        if (selected == MENU_BRIGHTNESS) brightness = val;
        if (selected == MENU_VOLUME)     volume = val;
    }
}

// Taster-Regler
void Menu::handleSliderButtons(bool left, bool right) {
    if (selected == MENU_BRIGHTNESS) {
        if (left)  brightness = max(0, brightness - 10);
        if (right) brightness = min(255, brightness + 10);
    }
    if (selected == MENU_VOLUME) {
        if (left)  volume = max(0, volume - 10);
        if (right) volume = min(255, volume + 10);
    }
}
