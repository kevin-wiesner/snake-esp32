#pragma once
#include <TFT_eSPI.h>

// Bildschirm
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

// Spielfeld
#define CELL_SIZE 16
#define COLS      20   // 320 / 16
#define ROWS      15   // 240 / 16

enum Direction {
  DIR_UP = 0,
  DIR_RIGHT,
  DIR_DOWN,
  DIR_LEFT
};

struct Point {
  int8_t r;
  int8_t c;
};

class SnakeGame {
public:
  SnakeGame(TFT_eSPI* display);

  void init();
  void reset();
  void update();
  void redraw();

  void setDirection(Direction d);

  void pause()   { paused = true; }
  void resume()  { paused = false; }

  bool isPaused()   const { return paused;    }
  bool isGameOver() const { return gameOver;  }

  int  getScore() const { return score; }
  int  getElapsedSeconds() const;

  // Flags für Sound / Highscore
  bool newAteFlag   = false;
  bool newDiedFlag  = false;
  bool finishFlag   = false;    // wird bei Game Over gesetzt

  int  lastScore    = 0;
  int  lastTimeSec  = 0;

  // Skins / Difficulty vom Menü
  void applySettings(int skinIndex, int bgIndex, int diffIndex);

  // Geschwindigkeit (wird von Difficulty beeinflusst)
  int speed = 150;

private:
  TFT_eSPI* tft;

  // Farben werden dynamisch gewählt (Skins)
  uint16_t snakeColor = TFT_GREEN;
  uint16_t bgColor    = TFT_BLACK;
  uint8_t  bgMode     = 0;      // 0 = plain, 1 = checker, 2 = dark

  static const uint16_t FOOD_COLOR = TFT_RED;
  static const uint16_t MAX_LEN    = ROWS * COLS;   // 300 Felder

  Point    snake[MAX_LEN];
  uint16_t length = 0;

  Direction dir;
  Direction dirQueue[2];      // bis zu zwei Richtungswechsel pro Schritt merken
  uint8_t   queued = 0;

  Point food;

  bool gameOver = false;
  bool paused   = false;
  bool won      = false;    // Feld komplett gefüllt

  int   score   = 0;
  unsigned long startTime = 0;

  void drawCell(int r, int c, uint16_t color);
  void drawFood(int r, int c);
  void spawnFood();
  bool isSnake(int r, int c);
  void move();
  void drawGameOverScreen();
  void drawTimeAndScoreLine(int cx, int cy);
};
