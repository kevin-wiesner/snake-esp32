#pragma once
#include <TFT_eSPI.h>
#include "highscore.h"

// linker Menübereich: Einträge
enum MenuItem {
  MENU_BRIGHTNESS = 0,
  MENU_VOLUME,
  MENU_HIGHSCORE,
  MENU_SKINS,
  MENU_BACKGROUND,   // NEU
  MENU_DIFFICULTY,
  MENU_RESUME,
  MENU_COUNT
};

class Menu {
public:
  Menu(TFT_eSPI* display,
       int* brightnessPtr,
       int* volumePtr,
       Highscore* hsPtr,
       int* skinPtr,
       int* bgPtr,
       int* diffPtr);

  void show();
  void hide();

  void update(bool up, bool down, bool left, bool right, bool pause,
              int tx, int ty, bool touch);

  bool isVisible()    const { return visible;    }
  bool shouldResume() const { return resumeFlag; }
  void clearResume()        { resumeFlag = false; }

private:
  TFT_eSPI* tft;
  int* brightness;
  int* volume;
  Highscore* hs;
  int* skin;
  int* bg;
  int* difficulty;

  bool visible    = false;
  bool resumeFlag = false;
  int  selected   = 0;

  int hsStartIndex = 0;   // später für Scroll (aktuell 0)

  void drawFullMenu();
  void drawLeftMenu();
  void drawRightPanel();

  void drawBrightnessPanel();
  void drawVolumePanel();
  void drawHighscorePanel();
  void drawSkinsPanel();
  void drawBackgroundPanel();   // NEU
  void drawDifficultyPanel();

  void drawSlider(int value, int y);
  void handleSliderButtons(bool left, bool right, int* valuePtr);
  void handleSliderTouch(int tx, int ty, int* valuePtr);

  void handleTouchSelectItem(int tx, int ty);
  void handleTouchRightPanel(int tx, int ty);

  void formatTimeMMSS(int secs, char* buf, size_t len);
};
