#include "SnakeGame.h"

SnakeGame::SnakeGame(TFT_eSPI* display, Buzzer* buz) : tft(display), buzzer(buz) {}

void SnakeGame::init() {
  reset();
}

void SnakeGame::reset() {
  gameOver = false;
  paused = false;
  finishFlag = false;

  apples = 0;
  startMs = millis();

  tft->fillScreen(BG_COLOR);

  length = 3;
  int sr = ROWS / 2;
  int sc = COLS / 2;

  snake[0] = { (int8_t)sr, (int8_t)sc };
  snake[1] = { (int8_t)sr, (int8_t)(sc - 1) };
  snake[2] = { (int8_t)sr, (int8_t)(sc - 2) };

  dir = DIR_RIGHT;
  nextDir = DIR_RIGHT;

  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      drawCell(r, c, BG_COLOR);

  for (int i = 0; i < length; i++)
    drawCell(snake[i].r, snake[i].c, SNAKE_COLOR);

  spawnFood();
  drawFood(food.r, food.c);
}

void SnakeGame::setDirection(Direction d) {
  // 180° verhindern
  if (abs((int)d - (int)dir) == 2) return;
  nextDir = d;
}

bool SnakeGame::isSnake(int r, int c) {
  for (int i = 0; i < length; i++) {
    if (snake[i].r == r && snake[i].c == c) return true;
  }
  return false;
}

void SnakeGame::spawnFood() {
  while (true) {
    int r = random(0, ROWS);
    int c = random(0, COLS);
    if (!isSnake(r, c)) {
      food = { (int8_t)r, (int8_t)c };
      return;
    }
  }
}

void SnakeGame::drawCell(int r, int c, uint16_t color) {
  tft->fillRect(c * CELL_SIZE, r * CELL_SIZE, CELL_SIZE, CELL_SIZE, color);
}

void SnakeGame::drawFood(int r, int c) {
  int x = c * CELL_SIZE;
  int y = r * CELL_SIZE;
  tft->fillRect(x, y, CELL_SIZE, CELL_SIZE, BG_COLOR);
  tft->fillCircle(x + CELL_SIZE / 2, y + CELL_SIZE / 2, CELL_SIZE / 2 - 2, FOOD_COLOR);
}

String SnakeGame::formatTime(int seconds) const {
  int mm = seconds / 60;
  int ss = seconds % 60;
  char buf[8];
  snprintf(buf, sizeof(buf), "%02d:%02d", mm, ss);
  return String(buf);
}

void SnakeGame::finalizeRun() {
  lastScore = apples;
  lastTimeS = (int)((millis() - startMs) / 1000UL);
  finishFlag = true;
}

bool SnakeGame::consumeFinishFlag() {
  if (!finishFlag) return false;
  finishFlag = false;
  return true;
}

void SnakeGame::drawGameOverScreen() {
  tft->fillScreen(BG_COLOR);

  int score = apples;
  int timeS = (int)((millis() - startMs) / 1000UL);

  tft->setTextDatum(MC_DATUM);

  tft->setTextSize(3);
  tft->setTextColor(TFT_RED, BG_COLOR);
  tft->drawString("GAME OVER", SCREEN_W / 2, SCREEN_H / 2 - 55);

  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, BG_COLOR);

  String s1 = "Score: " + String(score);
  String s2 = "Time:  " + formatTime(timeS);

  tft->drawString(s1, SCREEN_W / 2, SCREEN_H / 2 - 15);
  tft->drawString(s2, SCREEN_W / 2, SCREEN_H / 2 + 10);

  tft->drawString("Press UP to Restart", SCREEN_W / 2, SCREEN_H / 2 + 45);
  tft->drawString("Press PAUSE for Menu", SCREEN_W / 2, SCREEN_H / 2 + 70);
}

void SnakeGame::move() {
  Point newHead = snake[0];
  dir = nextDir;

  switch (dir) {
    case DIR_UP:    newHead.r--; break;
    case DIR_DOWN:  newHead.r++; break;
    case DIR_LEFT:  newHead.c--; break;
    case DIR_RIGHT: newHead.c++; break;
  }

  // Wand?
  if (newHead.r < 0 || newHead.r >= ROWS || newHead.c < 0 || newHead.c >= COLS) {
    gameOver = true;
    finalizeRun();
    if (buzzer) buzzer->playDie();
    drawGameOverScreen();
    return;
  }

  // Selbstbiss?
  for (int i = 0; i < length; i++) {
    if (snake[i].r == newHead.r && snake[i].c == newHead.c) {
      gameOver = true;
      finalizeRun();
      if (buzzer) buzzer->playDie();
      drawGameOverScreen();
      return;
    }
  }

  bool ate = (newHead.r == food.r && newHead.c == food.c);
  Point oldTail = snake[length - 1];

  if (ate) {
    apples++;
    if (buzzer) buzzer->playEat();

    for (int i = length; i > 0; i--) snake[i] = snake[i - 1];
    snake[0] = newHead;
    length++;

    spawnFood();
    drawFood(food.r, food.c);
  } else {
    for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
    snake[0] = newHead;
    drawCell(oldTail.r, oldTail.c, BG_COLOR);
  }

  drawCell(snake[0].r, snake[0].c, SNAKE_COLOR);
}

void SnakeGame::update() {
  if (gameOver || paused) return;
  move();
}

void SnakeGame::redraw() {
  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      drawCell(r, c, BG_COLOR);

  for (int i = 0; i < length; i++)
    drawCell(snake[i].r, snake[i].c, SNAKE_COLOR);

  drawFood(food.r, food.c);
}
