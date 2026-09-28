#pragma once
#include <TFT_eSPI.h>
#include "Buzzer.h"

#define CELL_SIZE    16
#define COLS         20
#define ROWS         15

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

enum Direction {
  DIR_UP = 0,
  DIR_RIGHT = 1,
  DIR_DOWN = 2,
  DIR_LEFT = 3
};

struct Point {
  int8_t r;
  int8_t c;
};

class SnakeGame {
public:
  SnakeGame(TFT_eSPI* display);

  void init(Buzzer* buzz);
  void reset();
  void update();
  void setDirection(Direction d);

  void pause()  { paused = true; }
  void resume() { paused = false; }
  bool isPaused() const { return paused; }

  bool isGameOver() const { return gameOver; }

  void redraw();

  int speed = 150;

private:
  TFT_eSPI* tft;
  Buzzer* buzzer;

  Point snake[ROWS * COLS];
  uint8_t length;

  Direction dir;
  Direction nextDir;

  Point food;

  bool gameOver = false;
  bool paused = false;

  static const uint16_t SNAKE_COLOR = TFT_GREEN;
  static const uint16_t FOOD_COLOR  = TFT_RED;
  static const uint16_t BG_COLOR    = TFT_BLACK;

  void drawCell(int r, int c, uint16_t color);
  void drawFood(int r, int c);
  void spawnFood();
  void move();
  bool isSnake(int r, int c);
  void drawGameOverScreen();
};
