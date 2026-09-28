#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Highscore.h"

class Menu {
public:
  Menu(TFT_eSPI* display, int* brightPtr, int* volPtr, Highscore* hsPtr);

  void show();
  void hide();

  bool isVisible() const { return visible; }
  bool shouldResume() const { return resumeFlag; }

  // Buttons:
  // up/down = Auswahl links oder scroll in Highscore
  // left/right = ändern (Slider) bzw. Highscore-Layer rein/raus
  // pause = Resume (wie Enter)
  void update(bool up, bool down, bool left, bool right, bool pausePressed);

private:
  TFT_eSPI* tft;
  int* bright;
  int* vol;
  Highscore* hs;

  bool visible = false;
  bool resumeFlag = false;

  enum Item {
    IT_BRIGHTNESS = 0,
    IT_VOLUME     = 1,
    IT_HIGHSCORE  = 2,
    IT_RESUME     = 3,
    IT_COUNT
  };

  int selected = 0;

  // Highscore Layer
  bool hsLayer = false;
  int hsScroll = 0;

  // Layout
  static const int PANEL_X = 140;

  // caching (gegen Flackern)
  int lastSelected = -1;
  int lastBright = -1;
  int lastVol = -1;
  bool lastHsLayer = false;
  int lastHsScroll = -1;

  void drawFull();
  void drawLeft();
  void drawRight(bool force);

  void drawSlider(const char* title, int value, int y);
  void drawHighscoreTable(bool force);

  static String fmtTime(int seconds);
};
