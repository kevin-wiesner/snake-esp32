#include "SnakeGame.h"
#include <XPT2046_Touchscreen.h>

// TOUCHSCREEN (nur zum Reset)
#define TOUCH_CS 33
#define TOUCH_IRQ 36

SPIClass tsSPI = SPIClass(VSPI);
XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);

SnakeGame::SnakeGame(TFT_eSPI* display) {
  tft = display;
}

void SnakeGame::init() {
  tsSPI.begin(25, 39, 32, TOUCH_CS);
  touch.begin(tsSPI);
  touch.setRotation(1);

  reset();
}

bool SnakeGame::touchPressed() {
  return touch.tirqTouched() && touch.touched();
}

void SnakeGame::reset() {
  gameOver = false;
  tft->fillScreen(TFT_BLACK);

  // Snake Start
  length = 3;
  int sr = ROWS / 2;
  int sc = COLS / 2;

  snake[0] = {sr, sc};
  snake[1] = {sr, sc-1};
  snake[2] = {sr, sc-2};

  dir = DIR_RIGHT;
  nextDir = DIR_RIGHT;

  spawnFood();

  for (int i=0; i<length; i++)
    drawCell(snake[i].r, snake[i].c, TFT_GREEN);
  
  drawFood();
}

void SnakeGame::setDirection(Direction d) {
  if (abs((int)d - (int)dir) != 2)
    nextDir = d;
}

bool SnakeGame::isSnake(int r, int c) {
  for (int i=0; i<length; i++)
    if (snake[i].r == r && snake[i].c == c)
      return true;
  return false;
}

void SnakeGame::spawnFood() {
  while (true) {
    int r = random(0, ROWS);
    int c = random(0, COLS);
    if (!isSnake(r, c)) {
      food = {r, c};
      return;
    }
  }
}

void SnakeGame::drawCell(int r, int c, uint16_t color) {
  tft->fillRect(c*CELL, r*CELL, CELL, CELL, color);
}

void SnakeGame::drawFood() {
  unsigned long now = millis();
  if (now - lastAnim > 110) {
    lastAnim = now;
    appleFrame = (appleFrame + 1) % 8;
  }

  int x = food.c * CELL;
  int y = food.r * CELL;

  sprites->drawAppleFrame(appleFrame, x, y);
}

void SnakeGame::move() {
  Point head = snake[0];
  switch (dir) {
    case DIR_UP: head.r--; break;
    case DIR_DOWN: head.r++; break;
    case DIR_LEFT: head.c--; break;
    case DIR_RIGHT: head.c++; break;
  }

  if (head.r < 0 || head.r >= ROWS || head.c < 0 || head.c >= COLS) {
    gameOver = true;
    drawGameOver();
    return;
  }

  for (int i=0; i<length; i++)
    if (snake[i].r == head.r && snake[i].c == head.c) {
      gameOver = true;
      drawGameOver();
      return;
    }

  bool ate = (head.r == food.r && head.c == food.c);

  if (ate) {
    for (int i=length; i>0; i--) snake[i] = snake[i-1];
    snake[0] = head;
    length++;
    spawnFood();
  } else {
    Point tail = snake[length-1];
    drawCell(tail.r, tail.c, TFT_BLACK);

    for (int i=length-1; i>0; i--) snake[i] = snake[i-1];
    snake[0] = head;
  }
}

void SnakeGame::update() {
  if (gameOver) return;

  dir = nextDir;
  move();

  if (gameOver) return;

  for (int i=0; i<length; i++)
    drawCell(snake[i].r, snake[i].c, TFT_GREEN);

  drawFood();
}

void SnakeGame::drawGameOver() {
  tft->fillScreen(TFT_BLACK);

  tft->setTextColor(TFT_RED);
  tft->setTextSize(3);
  tft->drawCentreString("GAME OVER", 160, 80, 2);

  tft->setTextColor(TFT_WHITE);
  tft->setTextSize(2);
  tft->drawCentreString("Press UP or Tap", 160, 140, 2);
}
