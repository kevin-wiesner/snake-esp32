#include "SnakeGame.h"

SnakeGame::SnakeGame(TFT_eSPI* display) {
  tft = display;
}

void SnakeGame::init() {
  reset();
}

void SnakeGame::reset() {
  gameOver = false;
  paused   = false;
  applesEaten = 0;

  tft->fillScreen(BG_COLOR);

  length = 3;

  int sr = ROWS / 2;
  int sc = COLS / 2;

  snake[0] = { sr, sc };
  snake[1] = { sr, sc - 1 };
  snake[2] = { sr, sc - 2 };

  dir     = DIR_RIGHT;
  nextDir = DIR_RIGHT;

  // komplettes Feld "löschen"
  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      drawCell(r, c, BG_COLOR);

  // Schlange zeichnen
  for (int i = 0; i < length; i++)
    drawCell(snake[i].r, snake[i].c, SNAKE_COLOR);

  spawnFood();
  drawFood(food.r, food.c);

  startTimeMs = millis();
  endTimeMs   = startTimeMs;
}

unsigned long SnakeGame::getElapsedMs() const {
  if (startTimeMs == 0) return 0;
  if (!gameOver) {
    return millis() - startTimeMs;
  }
  return endTimeMs - startTimeMs;
}

void SnakeGame::setDirection(Direction d) {
  // Gegenteil verhindern (wie echtes Snake)
  if (abs((int)d - (int)dir) == 2) return;
  nextDir = d;
}

bool SnakeGame::isSnake(int r, int c) {
  for (int i = 0; i < length; i++)
    if (snake[i].r == r && snake[i].c == c) return true;
  return false;
}

void SnakeGame::spawnFood() {
  while (true) {
    int r = random(0, ROWS);
    int c = random(0, COLS);
    if (!isSnake(r, c)) {
      food = { r, c };
      return;
    }
  }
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

  // Wandkollision
  if (newHead.r < 0 || newHead.r >= ROWS ||
      newHead.c < 0 || newHead.c >= COLS) {
    gameOver = true;
    endTimeMs = millis();
    drawGameOverScreen();
    return;
  }

  // Selbstbiss
  for (int i = 0; i < length; i++) {
    if (snake[i].r == newHead.r && snake[i].c == newHead.c) {
      gameOver = true;
      endTimeMs = millis();
      drawGameOverScreen();
      return;
    }
  }

  bool ate = (newHead.r == food.r && newHead.c == food.c);
  Point oldTail = snake[length - 1];

  if (ate) {
    // Schlange verlängern
    for (int i = length; i > 0; i--) {
      snake[i] = snake[i - 1];
    }
    snake[0] = newHead;
    length++;
    applesEaten++;

    spawnFood();
    drawFood(food.r, food.c);
  } else {
    // normal bewegen
    for (int i = length - 1; i > 0; i--) {
      snake[i] = snake[i - 1];
    }
    snake[0] = newHead;

    // Schwanz löschen
    drawCell(oldTail.r, oldTail.c, BG_COLOR);
  }

  // neuen Kopf zeichnen
  drawCell(snake[0].r, snake[0].c, SNAKE_COLOR);
}

void SnakeGame::update() {
  if (gameOver || paused) return;
  move();
}

// komplette Spielfeld-Neuzeichnung (z.B. nach Menü)
void SnakeGame::redraw() {
  for (int r = 0; r < ROWS; r++)
    for (int c = 0; c < COLS; c++)
      drawCell(r, c, BG_COLOR);

  for (int i = 0; i < length; i++)
    drawCell(snake[i].r, snake[i].c, SNAKE_COLOR);

  drawFood(food.r, food.c);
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

void SnakeGame::drawGameOverScreen() {
  tft->fillScreen(BG_COLOR);

  tft->setTextDatum(MC_DATUM);

  // GAME OVER in Rot
  tft->setTextSize(3);
  tft->setTextColor(TFT_RED, BG_COLOR);
  tft->drawString("GAME OVER", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 60);

  // Score + Zeit in Weiß
  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, BG_COLOR);

  char buf[16];

  // Score
  snprintf(buf, sizeof(buf), "Score: %d", applesEaten);
  tft->drawString(buf, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20);

  // Zeit in MM:SS
  unsigned long ms = getElapsedMs();
  unsigned long totalSec = ms / 1000UL;
  unsigned int minutes = (unsigned int)(totalSec / 60UL);
  unsigned int seconds = (unsigned int)(totalSec % 60UL);
  char timeBuf[8];
  snprintf(timeBuf, sizeof(timeBuf), "%02u:%02u", minutes, seconds);
  snprintf(buf, sizeof(buf), "Time: %s", timeBuf);
  tft->drawString(buf, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10);

  // Hinweis auf Eingaben
  tft->drawString("UP/Tap = Restart", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40);
  tft->drawString("PAUSE = Menu",     SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 65);
}
