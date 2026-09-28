#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "highscore.h"

enum MenuItem {
  MENU_BRIGHTNESS = 0,
  MENU_VOLUME,
  MENU_HIGHSCORE,
  MENU_RESUME,
  MENU_COUNT
};

class Menu {
public:
  Menu(TFT_eSPI* display, int* brightRef, int* volRef, Highscore* hsRef);

  void show();
  void hide();

  void update(bool up, bool down, bool left, bool right,
              bool pause, int tx, int ty, bool touch);

  bool isVisible() const   { return visible; }
  bool shouldResume() const { return resumeFlag; }

private:
  TFT_eSPI* tft;
  int* brightness;
  int* volume;
  Highscore* hs;

  bool visible    = false;
  bool resumeFlag = false;

  int selected = 0;   // linker Menüpunkt

  void drawFull();
  void drawLeft();
  void drawRight();

  void drawSlider(int value, int y);
  void handleSliderButtons(bool left, bool right);
  void handleSliderTouch(int tx, int ty);

  void drawHighscores();
};
