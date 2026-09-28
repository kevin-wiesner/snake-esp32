#pragma once
#include <TFT_eSPI.h>
#include "SpriteLoader.h"

#define CELL 16
#define COLS 20
#define ROWS 15

enum Direction {
  DIR_UP,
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
  void setDirection(Direction d);
  bool touchPressed();

  void setSpriteLoader(SpriteLoader* s) { sprites = s; }

  int speed = 130;
  bool gameOver = false;

private:
  TFT_eSPI* tft;
  SpriteLoader* sprites;

  Point snake[200];
  uint8_t length;

  Direction dir;
  Direction nextDir;

  Point food;
  int appleFrame = 0;  // Animation

  unsigned long lastAnim = 0;

  void spawnFood();
  void drawCell(int r, int c, uint16_t color);
  void drawFood();
  void move();
  bool isSnake(int r, int c);
  void drawGameOver();
};
