#include "Display.h"

Display::Display()
: tft(TFT_CS, TFT_DC, TFT_RST)
{}

void Display::init() {
    tft.begin();
    tft.setRotation(3);            // Querformat – USB unten
    tft.fillScreen(ILI9341_BLACK);
}

void Display::clear() {
    tft.fillScreen(ILI9341_BLACK);
}

void Display::drawCell(int row, int col, uint16_t color) {
    int x = col * CELL_SIZE;
    int y = row * CELL_SIZE;
    tft.fillRect(x, y, CELL_SIZE, CELL_SIZE, color);
}

void Display::drawApple(int row, int col) {

    int x = col * CELL_SIZE;
    int y = row * CELL_SIZE;

    // Hintergrund
    tft.fillRect(x, y, CELL_SIZE, CELL_SIZE, ILI9341_BLACK);

    // Apfelkörper
    int bx = x + 3;
    int by = y + 4;
    int bw = CELL_SIZE - 6;
    int bh = CELL_SIZE - 7;

    tft.fillRoundRect(bx, by, bw, bh, 4, ILI9341_RED);

    // Stiel
    tft.fillRect(x + CELL_SIZE/2 - 1, y + 1, 2, 4, ILI9341_GREEN);

    // Blatt
    tft.fillRect(x + CELL_SIZE/2 + 2, y + 2, 3, 2, ILI9341_GREEN);
}
