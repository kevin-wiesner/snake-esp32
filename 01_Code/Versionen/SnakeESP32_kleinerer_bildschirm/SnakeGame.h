#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Buzzer.h"

#define SCREEN_W 320
#define SCREEN_H 240

#define CELL_SIZE 16
#define COLS (SCREEN_W / CELL_SIZE)   // 20
#define ROWS (SCREEN_H / CELL_SIZE)   // 15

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
  SnakeGame(TFT_eSPI* display, Buzzer* buz);

  void init();
  void reset();
  void update();
  void redraw();

  void setDirection(Direction d);

  void pause()  { paused = true; }
  void resume() { paused = false; }
  bool isPaused() const { return paused; }

  bool isGameOver() const { return gameOver; }

  // Highscore Commit
  bool consumeFinishFlag();
  int  getLastScore() const { return lastScore; }
  int  getLastTimeSeconds() const { return lastTimeS; }

  int speed = 150;

private:
  TFT_eSPI* tft;
  Buzzer* buzzer;

  static const uint16_t BG_COLOR    = TFT_BLACK;
  static const uint16_t SNAKE_COLOR = TFT_GREEN;
  static const uint16_t FOOD_COLOR  = TFT_RED;

  static const uint8_t MAX_LEN = ROWS * COLS;

  Point snake[MAX_LEN];
  uint8_t length = 0;

  Direction dir = DIR_RIGHT;
  Direction nextDir = DIR_RIGHT;

  Point food;

  bool gameOver = false;
  bool paused   = false;

  // scoring/time
  int apples = 0;
  unsigned long startMs = 0;

  bool finishFlag = false;
  int lastScore = 0;
  int lastTimeS = 0;

  void spawnFood();
  bool isSnake(int r, int c);
  void move();

  void drawCell(int r, int c, uint16_t color);
  void drawFood(int r, int c);
  void drawGameOverScreen();
  void finalizeRun();
  String formatTime(int seconds) const;
};
