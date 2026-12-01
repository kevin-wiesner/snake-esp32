#include "Menu.h"
#include "SnakeGame.h"   // für SCREEN_WIDTH / SCREEN_HEIGHT

// Layout
#define PANEL_X   130
#define SLIDER_W  150
#define SLIDER_H  18
#define SLIDER_Y  80

Menu::Menu(TFT_eSPI* display,
           int* brightnessPtr,
           int* volumePtr,
           Highscore* hsPtr,
           int* skinPtr,
           int* bgPtr,
           int* diffPtr)
{
  tft        = display;
  brightness = brightnessPtr;
  volume     = volumePtr;
  hs         = hsPtr;
  skin       = skinPtr;
  bg         = bgPtr;
  difficulty = diffPtr;
}

void Menu::show() {
  visible    = true;
  resumeFlag = false;
  drawFullMenu();
}

void Menu::hide() {
  visible = false;
}

void Menu::drawFullMenu() {
  tft->fillScreen(TFT_DARKGREY);
  drawLeftMenu();
  drawRightPanel();
}

void Menu::drawLeftMenu() {
  const char* items[MENU_COUNT] = {
    "Brightness",
    "Volume",
    "Highscore",
    "Skins",
    "Background",
    "Difficulty",
    "Resume"
  };

  tft->setTextDatum(ML_DATUM);
  tft->setTextSize(2);

  int y = 35;
  for (int i = 0; i < MENU_COUNT; i++) {
    if (i == selected)
      tft->setTextColor(TFT_YELLOW, TFT_DARKGREY);
    else
      tft->setTextColor(TFT_WHITE, TFT_DARKGREY);

    tft->drawString(items[i], 8, y);
    y += 30;
  }
}

void Menu::drawRightPanel() {
  tft->fillRect(PANEL_X, 0, SCREEN_WIDTH - PANEL_X, SCREEN_HEIGHT, TFT_BLACK);

  switch (selected) {
    case MENU_BRIGHTNESS:  drawBrightnessPanel();  break;
    case MENU_VOLUME:      drawVolumePanel();      break;
    case MENU_HIGHSCORE:   drawHighscorePanel();   break;
    case MENU_SKINS:       drawSkinsPanel();       break;
    case MENU_BACKGROUND:  drawBackgroundPanel();  break;
    case MENU_DIFFICULTY:  drawDifficultyPanel();  break;
    case MENU_RESUME:
      tft->setTextDatum(MC_DATUM);
      tft->setTextSize(3);
      tft->setTextColor(TFT_GREEN, TFT_BLACK);
      tft->drawString("RESUME",
                      PANEL_X + (SCREEN_WIDTH - PANEL_X)/2,
                      SCREEN_HEIGHT/2);
      tft->setTextSize(1);
      tft->setTextColor(TFT_WHITE, TFT_BLACK);
      tft->drawString("Tap or BOOT",
                      PANEL_X + (SCREEN_WIDTH - PANEL_X)/2,
                      SCREEN_HEIGHT/2 + 30);
      break;
  }
}

// ---------------- BRIGHTNESS / VOLUME ----------------

void Menu::drawSlider(int value, int y) {
  int x = PANEL_X + 10;
  tft->drawRect(x, y, SLIDER_W, SLIDER_H, TFT_WHITE);
  int fillW = map(value, 0, 255, 0, SLIDER_W);
  if (fillW < 0) fillW = 0;
  if (fillW > SLIDER_W) fillW = SLIDER_W;
  tft->fillRect(x + 1, y + 1, fillW, SLIDER_H - 2, TFT_GREEN);
}

void Menu::drawBrightnessPanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);
  tft->drawString("Brightness", PANEL_X + 10, 30);
  drawSlider(*brightness, SLIDER_Y);
}

void Menu::drawVolumePanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);
  tft->drawString("Volume", PANEL_X + 10, 30);
  drawSlider(*volume, SLIDER_Y);
}

void Menu::handleSliderButtons(bool left, bool right, int* valuePtr) {
  if (left)  *valuePtr = max(0,   *valuePtr - 10);
  if (right) *valuePtr = min(255, *valuePtr + 10);
}

void Menu::handleSliderTouch(int tx, int ty, int* valuePtr) {
  int x = PANEL_X + 10;
  if (ty >= SLIDER_Y && ty <= SLIDER_Y + SLIDER_H) {
    int v = map(tx, x, x + SLIDER_W, 0, 255);
    v = constrain(v, 0, 255);
    *valuePtr = v;
  }
}

// ---------------- HIGHSCORE ----------------

void Menu::formatTimeMMSS(int secs, char* buf, size_t len) {
  if (secs < 0) secs = 0;
  int m = secs / 60;
  int s = secs % 60;
  snprintf(buf, len, "%02d:%02d", m, s);
}

void Menu::drawHighscorePanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);

  int baseX = PANEL_X + 10;

  // Überschriften
  tft->drawString("Rank",  baseX,        20);
  tft->drawString("Time",  baseX + 60,   20);
  tft->drawString("Score", baseX + 135,  20);   // etwas nach links (vorher 150)

  const std::vector<ScoreEntry>& list = hs->getEntries();
  int y = 45;

  for (int i = 0; i < 10; i++) {
    int rank = i + 1;
    char buf[16];

    snprintf(buf, sizeof(buf), "%2d", rank);
    tft->drawString(buf, baseX, y);

    if (i < (int)list.size()) {
      char tbuf[8];
      formatTimeMMSS(list[i].timeSec, tbuf, sizeof(tbuf));
      tft->drawString(tbuf, baseX + 60, y);

      snprintf(buf, sizeof(buf), "%d", list[i].score);
      tft->drawString(buf, baseX + 135, y);
    } else {
      tft->drawString("--:--", baseX + 60,  y);
      tft->drawString("-",      baseX + 135, y);
    }

    y += 20;
  }
}

// ---------------- SKINS ----------------

void Menu::drawSkinsPanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);

  int bx = PANEL_X + 10;
  int y  = 30;

  tft->drawString("Skins", bx, y);
  y += 30;

  const char* skinNames[] = {"Green", "Blue", "Red", "Gold"};

  tft->drawString("Snake:", bx, y);
  tft->setTextColor(TFT_YELLOW, TFT_BLACK);
  tft->drawString(skinNames[*skin], bx + 90, y);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  y += 40;
  tft->setTextSize(1);
  tft->drawString("Tap to cycle", bx, y);
}

// ---------------- BACKGROUND ----------------

void Menu::drawBackgroundPanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);

  int bx = PANEL_X + 10;
  int y  = 30;

  tft->drawString("Background", bx, y);
  y += 30;

  const char* bgNames[] = {"Plain", "Checker", "Dark"};

  tft->drawString("Style:", bx, y);
  tft->setTextColor(TFT_YELLOW, TFT_BLACK);
  tft->drawString(bgNames[*bg], bx + 90, y);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  y += 40;
  tft->setTextSize(1);
  tft->drawString("Tap to cycle", bx, y);
}

// ---------------- DIFFICULTY ----------------

void Menu::drawDifficultyPanel() {
  tft->setTextDatum(ML_DATUM);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);
  tft->setTextSize(2);

  int bx = PANEL_X + 10;
  int y  = 40;

  tft->drawString("Difficulty", bx, y);
  y += 30;

  const char* diffNames[] = {"Easy", "Normal", "Hard"};

  tft->setTextColor(TFT_YELLOW, TFT_BLACK);
  tft->drawString(diffNames[*difficulty], bx, y);
  tft->setTextColor(TFT_WHITE, TFT_BLACK);

  y += 40;
  tft->setTextSize(1);
  tft->drawString("Tap to cycle", bx, y);
}

// ---------------- TOUCH-HILFSFUNKTIONEN ----------------

void Menu::handleTouchSelectItem(int tx, int ty) {
  if (tx >= PANEL_X) return; // nur linke Seite

  int yStart = 35;          // Mitte des ersten Eintrags (ML_DATUM)
  int itemH  = 30;
  // Board-Fassung: Trefferzone auf den Text zentriert (vorher begann sie erst auf Texthöhe,
  // ein Tipp auf die obere Hälfte eines Eintrags traf den Eintrag darüber)
  if (ty < yStart - itemH / 2) return;

  int idx = (ty - yStart + itemH / 2) / itemH;
  if (idx < 0 || idx >= MENU_COUNT) return;

  if (idx != selected) {
    selected = idx;
    drawLeftMenu();
    drawRightPanel();
  }
}

void Menu::handleTouchRightPanel(int tx, int ty) {
  if (tx < PANEL_X) return;

  switch (selected) {
    case MENU_BRIGHTNESS:
      handleSliderTouch(tx, ty, brightness);
      drawRightPanel();
      break;

    case MENU_VOLUME:
      handleSliderTouch(tx, ty, volume);
      drawRightPanel();
      break;

    case MENU_SKINS:
      (*skin)++;
      if (*skin > 3) *skin = 0;
      drawSkinsPanel();
      break;

    case MENU_BACKGROUND:
      (*bg)++;
      if (*bg > 2) *bg = 0;
      drawBackgroundPanel();
      break;

    case MENU_DIFFICULTY:
      (*difficulty)++;
      if (*difficulty > 2) *difficulty = 0;
      drawDifficultyPanel();
      break;

    case MENU_RESUME:
      resumeFlag = true;
      visible    = false;
      break;

    case MENU_HIGHSCORE:
      // nur Anzeige
      break;
  }
}

// ---------------- UPDATE ----------------

void Menu::update(bool up, bool down, bool left, bool right, bool pause,
                  int tx, int ty, bool touch)
{
  resumeFlag = false;

  // Touch: zuerst auswerten.
  // Board-Fassung: Auswahl und Umschalten nur bei NEUER Berührung (sonst zählt ein Tipp
  // mehrfach, solange der Finger aufliegt); die Schieberegler reagieren weiter beim Ziehen.
  static bool lastTouch = false;
  bool touchEdge = touch && !lastTouch;
  lastTouch = touch;
  if (touch) {
    if (tx < PANEL_X) {
      if (touchEdge) handleTouchSelectItem(tx, ty);
    } else if (selected == MENU_BRIGHTNESS || selected == MENU_VOLUME) {
      handleTouchRightPanel(tx, ty);
    } else if (touchEdge) {
      handleTouchRightPanel(tx, ty);
    }
  }

  // Navigation links mit Buttons
  bool changedLeft = false;
  if (up) {
    selected--;
    if (selected < 0) selected = MENU_COUNT - 1;
    changedLeft = true;
  }
  if (down) {
    selected++;
    if (selected >= MENU_COUNT) selected = 0;
    changedLeft = true;
  }
  if (changedLeft) {
    drawLeftMenu();
    drawRightPanel();
  }

  // Werte bei aktivem Menüpunkt
  if (selected == MENU_BRIGHTNESS) {
    if (left || right) {
      handleSliderButtons(left, right, brightness);
      drawRightPanel();
    }
  } else if (selected == MENU_VOLUME) {
    if (left || right) {
      handleSliderButtons(left, right, volume);
      drawRightPanel();
    }
  } else if (selected == MENU_SKINS) {
    if (left) {
      (*skin)--;
      if (*skin < 0) *skin = 3;
      drawSkinsPanel();
    }
    if (right) {
      (*skin)++;
      if (*skin > 3) *skin = 0;
      drawSkinsPanel();
    }
  } else if (selected == MENU_BACKGROUND) {
    if (left) {
      (*bg)--;
      if (*bg < 0) *bg = 2;
      drawBackgroundPanel();
    }
    if (right) {
      (*bg)++;
      if (*bg > 2) *bg = 0;
      drawBackgroundPanel();
    }
  } else if (selected == MENU_DIFFICULTY) {
    if (left) {
      (*difficulty)--;
      if (*difficulty < 0) *difficulty = 2;
      drawDifficultyPanel();
    }
    if (right) {
      (*difficulty)++;
      if (*difficulty > 2) *difficulty = 0;
      drawDifficultyPanel();
    }
  }

  // Resume
  if (selected == MENU_RESUME && (pause || right)) {
    resumeFlag = true;
    visible    = false;
  }
}
