#include "Menu.h"

Menu::Menu(TFT_eSPI* display, int* brightPtr, int* volPtr, Highscore* hsPtr)
: tft(display), bright(brightPtr), vol(volPtr), hs(hsPtr) {}

void Menu::show() {
  visible = true;
  resumeFlag = false;
  hsLayer = false;
  hsScroll = 0;
  lastSelected = -1;
  lastBright = -1;
  lastVol = -1;
  lastHsLayer = false;
  lastHsScroll = -1;
  drawFull();
}

void Menu::hide() {
  visible = false;
  hsLayer = false;
}

String Menu::fmtTime(int seconds) {
  int mm = seconds / 60;
  int ss = seconds % 60;
  char buf[8];
  snprintf(buf, sizeof(buf), "%02d:%02d", mm, ss);
  return String(buf);
}

void Menu::drawFull() {
  tft->fillScreen(TFT_DARKGREY);
  drawLeft();
  drawRight(true);
}

void Menu::drawLeft() {
  const char* items[IT_COUNT] = {
    "Brightness",
    "Volume",
    "Highscore",
    "Resume"
  };

  tft->setTextDatum(ML_DATUM);
  tft->setTextSize(2);

  int y = 38;
  for (int i = 0; i < IT_COUNT; i++) {
    bool active = (i == selected);
    tft->setTextColor(active ? TFT_YELLOW : TFT_WHITE, TFT_DARKGREY);
    tft->drawString(items[i], 10, y);
    y += 34;
  }
}

void Menu::drawSlider(const char* title, int value, int y) {
  int x = PANEL_X + 10;
  int w = 160;
  int h = 20;

  tft->setTextDatum(TL_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->drawString(title, x, 20);

  // Frame
  tft->drawRect(x, y, w, h, TFT_WHITE);

  // Fill
  int fillW = map(constrain(value, 0, 255), 0, 255, 0, w);
  tft->fillRect(x + 1, y + 1, w - 2, h - 2, TFT_BLACK);
  if (fillW > 0) tft->fillRect(x + 1, y + 1, fillW - 2, h - 2, TFT_GREEN);

  // Value
  tft->setTextDatum(TL_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  char buf[16];
  snprintf(buf, sizeof(buf), "%3d", value);
  tft->fillRect(x, y + 28, 90, 22, TFT_BLACK);
  tft->drawString(String("Val: ") + buf, x, y + 28);

  tft->setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft->fillRect(x, y + 52, 175, 20, TFT_BLACK);
  tft->drawString("Use LEFT/RIGHT", x, y + 52);
}

void Menu::drawHighscoreTable(bool force) {
  if (!hs) return;

  int x0 = PANEL_X + 8;
  int y0 = 20;

  // Header
  tft->setTextDatum(TL_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  tft->fillRect(PANEL_X, 0, 320 - PANEL_X, 240, TFT_BLACK);

  tft->drawString("Highscore", x0, y0);
  y0 += 24;

  // Spaltenkopf
  // # | Time | Score
  tft->setTextColor(TFT_CYAN, TFT_BLACK);
  tft->drawString("#",     x0 + 0,   y0);
  tft->drawString("Time",  x0 + 24,  y0);
  tft->drawString("Score", x0 + 110, y0);
  y0 += 16;

  tft->drawFastHLine(x0, y0, 170, TFT_DARKGREY);
  y0 += 8;

  int start = hsScroll;
  if (start < 0) start = 0;
  if (start > Highscore::MAX - 6) start = Highscore::MAX - 6;
  if (start < 0) start = 0;

  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  // 6 Zeilen sichtbar
  for (int row = 0; row < 6; row++) {
    int idx = start + row;
    int yy = y0 + row * 22;

    // Clear line
    tft->fillRect(PANEL_X + 2, yy, 320 - PANEL_X - 4, 20, TFT_BLACK);

    // Platznummer immer 1..10
    char pbuf[6];
    snprintf(pbuf, sizeof(pbuf), "%2d", idx + 1);
    tft->drawString(pbuf, x0 + 0, yy);

    const ScoreEntry& e = hs->get(idx);
    if (!e.valid) {
      tft->setTextColor(TFT_DARKGREY, TFT_BLACK);
      tft->drawString("--:--", x0 + 24, yy);
      tft->drawString("-",     x0 + 110, yy);
      tft->setTextColor(TFT_WHITE, TFT_BLACK);
    } else {
      tft->drawString(fmtTime(e.timeS), x0 + 24, yy);
      tft->drawString(String(e.score),  x0 + 110, yy);
    }
  }

  // Hint
  tft->setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft->fillRect(PANEL_X + 2, 240 - 22, 320 - PANEL_X - 4, 20, TFT_BLACK);

  if (!hsLayer) {
    tft->drawString("RIGHT = Details", x0, 240 - 20);
  } else {
    tft->drawString("UP/DOWN scroll, LEFT back", x0, 240 - 20);
  }
}

void Menu::drawRight(bool force) {
  // Nur neu zeichnen wenn nötig (gegen Flackern)
  if (!force) {
    if (selected == lastSelected &&
        *bright == lastBright &&
        *vol == lastVol &&
        hsLayer == lastHsLayer &&
        hsScroll == lastHsScroll) {
      return;
    }
  }

  // Right panel nur aktualisieren
  if (force || selected != lastSelected || hsLayer != lastHsLayer) {
    tft->fillRect(PANEL_X, 0, 320 - PANEL_X, 240, TFT_BLACK);
  }

  if (selected == IT_BRIGHTNESS && !hsLayer) {
    drawSlider("Brightness", *bright, 80);
  }
  else if (selected == IT_VOLUME && !hsLayer) {
    drawSlider("Volume", *vol, 80);
  }
  else if (selected == IT_HIGHSCORE) {
    drawHighscoreTable(true);
  }
  else if (selected == IT_RESUME && !hsLayer) {
    tft->setTextDatum(MC_DATUM);
    tft->setTextColor(TFT_GREEN, TFT_BLACK);
    tft->setTextSize(3);
    tft->drawString("RESUME", PANEL_X + (320 - PANEL_X) / 2, 120);
    tft->setTextSize(2);
    tft->setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    tft->drawString("PAUSE = OK", PANEL_X + (320 - PANEL_X) / 2, 160);
  }

  lastSelected = selected;
  lastBright = *bright;
  lastVol = *vol;
  lastHsLayer = hsLayer;
  lastHsScroll = hsScroll;
}

void Menu::update(bool up, bool down, bool left, bool right, bool pausePressed) {
  resumeFlag = false;

  // Highscore-Layer: eigenes Verhalten
  if (selected == IT_HIGHSCORE && hsLayer) {
    if (up)   { hsScroll--; hsScroll = max(0, hsScroll); }
    if (down) { hsScroll++; hsScroll = min(Highscore::MAX - 6, hsScroll); }
    if (left) { hsLayer = false; }

    drawRight(false);
    return;
  }

  // Linkes Menü navigieren
  if (up) {
    selected--;
    if (selected < 0) selected = IT_COUNT - 1;
    drawFull();
    return;
  }
  if (down) {
    selected++;
    if (selected >= IT_COUNT) selected = 0;
    drawFull();
    return;
  }

  // Aktion rechts
  if (selected == IT_BRIGHTNESS) {
    if (left)  *bright = max(0, *bright - 10);
    if (right) *bright = min(255, *bright + 10);
    drawRight(false);
    return;
  }

  if (selected == IT_VOLUME) {
    if (left)  *vol = max(0, *vol - 10);
    if (right) *vol = min(255, *vol + 10);
    drawRight(false);
    return;
  }

  if (selected == IT_HIGHSCORE) {
    // RIGHT = Layer aktivieren
    if (right) {
      hsLayer = true;
      hsScroll = 0;
      drawRight(true);
    } else {
      drawRight(false);
    }
    return;
  }

  if (selected == IT_RESUME) {
    if (pausePressed || right) {
      resumeFlag = true;
      hide();
      return;
    }
  }

  // PAUSE als "OK" generell im Menü
  if (pausePressed && selected == IT_RESUME) {
    resumeFlag = true;
    hide();
    return;
  }
}
