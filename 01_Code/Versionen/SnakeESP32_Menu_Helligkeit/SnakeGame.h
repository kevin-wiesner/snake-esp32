#pragma once
#include <TFT_eSPI.h>

#define CELL_SIZE 16
#define COLS 20
#define ROWS 15

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

enum Direction {
  DIR_UP=0,
  DIR_RIGHT=1,
  DIR_DOWN=2,
  DIR_LEFT=3
};

struct Point {
  int8_t r,c;
};

class SnakeGame {
public:
  SnakeGame(TFT_eSPI* display);

  void init();
  void reset();
  void update();
  void redraw();

  void setDirection(Direction d);

  void pause() { paused=true; }
  void resume(){ paused=false; }

  bool isPaused() const { return paused; }
  bool isGameOver() const { return gameOver; }

  int speed = 150;

private:
  TFT_eSPI* tft;

  static const uint16_t SNAKE_COLOR = TFT_GREEN;
  static const uint16_t FOOD_COLOR  = TFT_RED;
  static const uint16_t BG_COLOR    = TFT_BLACK;

  Point snake[ROWS*COLS];
  uint16_t length;

  Direction dir, nextDir;
  bool gameOver=false;
  bool paused=false;

  Point food;

  void drawCell(int r,int c,uint16_t color);
  void drawFood(int r,int c);
  bool isSnake(int r,int c);
  void spawnFood();
  void move();
  void drawGameOverScreen();
};
