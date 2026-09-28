#include "Menu.h"

#define PANEL_X   120
#define SLIDER_W  160
#define SLIDER_H  20
#define SLIDER_Y  80

Menu::Menu(TFT_eSPI* display, int* brightRef, int* volRef, Highscore* hsRef) {
  tft        = display;
  brightness = brightRef;
  volume     = volRef;
  hs         = hsRef;
}

void Menu::show() {
  visible    = true;
  resumeFlag = false;
  drawFull();
}

void Menu::hide() {
  visible = false;
}

void Menu::drawFull() {
  tft->fillScreen(TFT_DARKGREY);
  drawLeft();
  drawRight();
}

void Menu::drawLeft() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextSize(2);

  const char* items[MENU_COUNT] = {
    "Brightness",
    "Volume",
    "Highscore",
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

void Menu::drawRight() {
  int w = tft->width();
  int h = tft->height();
  tft->fillRect(PANEL_X, 0, w - PANEL_X, h, TFT_BLACK);

  tft->setTextDatum(TL_DATUM);
  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  if (selected == MENU_BRIGHTNESS) {
    tft->drawString("Brightness", PANEL_X + 10, 20);
    drawSlider(*brightness, SLIDER_Y);
  }
  else if (selected == MENU_VOLUME) {
    tft->drawString("Volume", PANEL_X + 10, 20);
    drawSlider(*volume, SLIDER_Y);
  }
  else if (selected == MENU_HIGHSCORE) {
    drawHighscores();
  }
  else if (selected == MENU_RESUME) {
    tft->setTextDatum(MC_DATUM);
    tft->setTextSize(3);
    tft->setTextColor(TFT_GREEN, TFT_BLACK);
    tft->drawString("RESUME", PANEL_X + (w - PANEL_X) / 2, h / 2);
  }
}

void Menu::drawSlider(int value, int y) {
  int x = PANEL_X + 10;

  tft->drawRect(x, y, SLIDER_W, SLIDER_H, TFT_WHITE);

  int fillW = map(value, 0, 255, 0, SLIDER_W);
  if (fillW < 0) fillW = 0;
  if (fillW > SLIDER_W) fillW = SLIDER_W;

  tft->fillRect(x + 1, y + 1, fillW, SLIDER_H - 2, TFT_GREEN);
}

// Highscore-Tabelle: Platz | Score | Zeit (MM:SS)
void Menu::drawHighscores() {
  int x0 = PANEL_X + 5;
  int y0 = 20;

  tft->setTextDatum(TL_DATUM);
  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  tft->drawString("Platz", x0,          y0);
  tft->drawString("Score", x0 + 70,     y0);
  tft->drawString("Time",  x0 + 150,    y0);

  tft->drawFastHLine(x0, y0 + 18, tft->width() - x0 - 5, TFT_DARKGREY);

  int y = y0 + 24;
  for (int i = 0; i < Highscore::MAX_SCORES; i++) {
    const ScoreEntry &e = hs->getEntry(i);

    char buf[16];

    // Platz
    snprintf(buf, sizeof(buf), "%2d", i + 1);
    tft->drawString(buf, x0, y);

    if (e.score == 0) {
      // leerer Eintrag
      tft->drawString("-", x0 + 70,  y);
      tft->drawString("-", x0 + 150, y);
    } else {
      // Score
      snprintf(buf, sizeof(buf), "%u", e.score);
      tft->drawString(buf, x0 + 70, y);

      // Time MM:SS
      uint16_t sec = e.timeSec;
      uint16_t m   = sec / 60;
      uint16_t s   = sec % 60;
      char timeBuf[8];
      snprintf(timeBuf, sizeof(timeBuf), "%02u:%02u", m, s);
      tft->drawString(timeBuf, x0 + 150, y);
    }

    y += 20;
  }
}

// Slider per Buttons
void Menu::handleSliderButtons(bool left, bool right) {
  if (selected == MENU_BRIGHTNESS && brightness) {
    if (left)  *brightness = max(0,   *brightness - 10);
    if (right) *brightness = min(255, *brightness + 10);
  }
  if (selected == MENU_VOLUME && volume) {
    if (left)  *volume = max(0,   *volume - 10);
    if (right) *volume = min(255, *volume + 10);
  }
}

// Slider per Touch
void Menu::handleSliderTouch(int tx, int ty) {
  int x = PANEL_X + 10;
  if (ty >= SLIDER_Y && ty <= SLIDER_Y + SLIDER_H) {
    int val = map(tx, x, x + SLIDER_W, 0, 255);
    if (val < 0) val = 0;
    if (val > 255) val = 255;

    if (selected == MENU_BRIGHTNESS && brightness) *brightness = val;
    if (selected == MENU_VOLUME && volume)         *volume     = val;
  }
}

// Haupt-Update: Buttons + Touch
void Menu::update(bool up, bool down, bool left, bool right,
                  bool pause, int tx, int ty, bool touch) {
  resumeFlag = false;

  // Menüpunkt via Buttons wechseln
  bool needRedraw = false;

  if (up) {
    selected--;
    if (selected < 0) selected = MENU_COUNT - 1;
    needRedraw = true;
  }
  if (down) {
    selected++;
    if (selected >= MENU_COUNT) selected = 0;
    needRedraw = true;
  }

  // Menüpunkt via Touch links auswählen
  if (touch && tx < PANEL_X) {
    // Linke Seite – ermitteln, welche Zeile
    int y = ty - 40;
    if (y >= 0) {
      int idx = y / 35;
      if (idx >= 0 && idx < MENU_COUNT) {
        selected = idx;
        needRedraw = true;
      }
    }
  }

  if (needRedraw) {
    drawFull();
    return;
  }

  // Slider-Bedienung
  if (selected == MENU_BRIGHTNESS || selected == MENU_VOLUME) {
    bool sliderChanged = false;

    if (left || right) {
      handleSliderButtons(left, right);
      sliderChanged = true;
    }
    if (touch && tx >= PANEL_X) {
      handleSliderTouch(tx, ty);
      sliderChanged = true;
    }

    if (sliderChanged) {
      drawRight();
    }
  }

  // Highscore hat keine Interaktion (nur Anzeige)

  // Resume
  if (selected == MENU_RESUME) {
    // mit Pause-Taste oder Rechts bzw. Touch im rechten Bereich
    if (pause || right ||
        (touch && tx >= PANEL_X)) {
      resumeFlag = true;
      visible    = false;
    }
  }

  // Zusätzlich: globale Pause-Taste soll immer schließen
  if (pause && selected != MENU_RESUME) {
    resumeFlag = true;
    visible    = false;
  }
}
