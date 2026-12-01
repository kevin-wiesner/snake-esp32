#include "SnakeGame.h"

SnakeGame::SnakeGame(TFT_eSPI* display) {
  tft = display;
}

void SnakeGame::init() {
  reset();
}

void SnakeGame::reset() {
  gameOver  = false;
  paused    = false;
  won       = false;
  score     = 0;
  newAteFlag  = false;
  newDiedFlag = false;
  finishFlag  = false;

  tft->fillScreen(bgColor);

  length = 3;
  int sr = ROWS / 2;
  int sc = COLS / 2;

  snake[0] = { sr, sc     };
  snake[1] = { sr, sc - 1 };
  snake[2] = { sr, sc - 2 };

  dir    = DIR_RIGHT;
  queued = 0;

  // Feld leeren
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      drawCell(r, c, bgColor);
    }
  }

  // Schlange zeichnen
  for (int i = 0; i < length; i++) {
    drawCell(snake[i].r, snake[i].c, snakeColor);
  }

  spawnFood();
  drawFood(food.r, food.c);

  startTime = millis();
}

int SnakeGame::getElapsedSeconds() const {
  if (startTime == 0) return 0;
  unsigned long ms = millis() - startTime;
  return (int)(ms / 1000UL);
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
      food = { r, c };
      return;
    }
  }
}

void SnakeGame::setDirection(Direction d) {
  // Vergleich mit der zuletzt gemerkten Richtung: so gehen zwei schnelle
  // Eingaben innerhalb eines Schritts nicht verloren, Umkehren bleibt gesperrt
  Direction last = (queued > 0) ? dirQueue[queued - 1] : dir;
  if (d == last || abs((int)d - (int)last) == 2) return;
  if (queued < 2) dirQueue[queued++] = d;
}

void SnakeGame::move() {
  newAteFlag  = false;
  newDiedFlag = false;

  Point newHead = snake[0];
  if (queued > 0) {
    dir = dirQueue[0];
    dirQueue[0] = dirQueue[1];
    queued--;
  }

  switch (dir) {
    case DIR_UP:    newHead.r--; break;
    case DIR_DOWN:  newHead.r++; break;
    case DIR_LEFT:  newHead.c--; break;
    case DIR_RIGHT: newHead.c++; break;
  }

  // Wand
  if (newHead.r < 0 || newHead.r >= ROWS ||
      newHead.c < 0 || newHead.c >= COLS) {
    gameOver   = true;
    newDiedFlag = true;
    finishFlag  = true;
    lastScore   = score;
    lastTimeSec = getElapsedSeconds();
    drawGameOverScreen();
    return;
  }

  bool ate = (newHead.r == food.r && newHead.c == food.c);

  // Selbstbiss. Ohne Fressen rückt das Schwanzende im selben Schritt weiter,
  // sein Feld ist dann frei und zählt nicht.
  int checkLen = ate ? length : length - 1;
  for (int i = 0; i < checkLen; i++) {
    if (snake[i].r == newHead.r && snake[i].c == newHead.c) {
      gameOver   = true;
      newDiedFlag = true;
      finishFlag  = true;
      lastScore   = score;
      lastTimeSec = getElapsedSeconds();
      drawGameOverScreen();
      return;
    }
  }

  Point oldTail = snake[length - 1];

  if (ate && length < MAX_LEN) {
    // verlängern (nie über die Array-Größe hinaus)
    for (int i = length; i > 0; i--) {
      snake[i] = snake[i - 1];
    }
    snake[0] = newHead;
    length++;
    score++;

    newAteFlag = true;

    if (length >= MAX_LEN) {      // Feld voll: gewonnen, sonst käme spawnFood() nie zurück
      won         = true;
      gameOver    = true;
      finishFlag  = true;
      lastScore   = score;
      lastTimeSec = getElapsedSeconds();
      drawGameOverScreen();
      return;
    }
    spawnFood();
    drawFood(food.r, food.c);
  } else {
    // normal bewegen
    for (int i = length - 1; i > 0; i--) {
      snake[i] = snake[i - 1];
    }
    snake[0] = newHead;

    // Schwanz löschen
    drawCell(oldTail.r, oldTail.c, bgColor);
  }

  // Kopf zeichnen
  drawCell(snake[0].r, snake[0].c, snakeColor);
}

void SnakeGame::update() {
  if (gameOver || paused) return;
  move();
}

void SnakeGame::redraw() {
  // kompletten Hintergrund
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      drawCell(r, c, bgColor);
    }
  }

  // Schlange
  for (int i = 0; i < length; i++) {
    drawCell(snake[i].r, snake[i].c, snakeColor);
  }

  // Essen
  drawFood(food.r, food.c);
}

// Skin/Difficulty anwenden
void SnakeGame::applySettings(int skinIndex, int bgIndex, int diffIndex) {
  // Snake-Farbe
  switch (skinIndex) {
    default:
    case 0: snakeColor = TFT_GREEN;  break;
    case 1: snakeColor = TFT_CYAN;   break;
    case 2: snakeColor = TFT_RED;    break;
    case 3: snakeColor = TFT_YELLOW; break;
  }

  // Background-Modus
  if (bgIndex < 0) bgIndex = 0;
  if (bgIndex > 2) bgIndex = 2;
  bgMode = (uint8_t)bgIndex;
  bgColor = TFT_BLACK; // Basisfarbe

  // Difficulty → speed
  switch (diffIndex) {
    default:
    case 1: speed = 150; break; // Normal
    case 0: speed = 200; break; // Easy
    case 2: speed = 90;  break; // Hard
  }
}

void SnakeGame::drawCell(int r, int c, uint16_t color) {
  int x = c * CELL_SIZE;
  int y = r * CELL_SIZE;
  uint16_t realColor = color;

  if (color == bgColor) {
    // nur Hintergrundzellen bekommen Pattern
    if (bgMode == 0) {
      realColor = bgColor;
    } else if (bgMode == 1) {
      // Checkerboard
      realColor = ((r + c) % 2 == 0) ? TFT_DARKGREY : TFT_BLACK;
    } else if (bgMode == 2) {
      // Dark Blue Pattern
      realColor = ((r + c) % 2 == 0) ? TFT_NAVY : TFT_BLACK;
    }
  }

  tft->fillRect(x, y, CELL_SIZE, CELL_SIZE, realColor);
}

void SnakeGame::drawFood(int r, int c) {
  int x = c * CELL_SIZE;
  int y = r * CELL_SIZE;
  // Hintergrund
  drawCell(r, c, bgColor);
  tft->fillCircle(x + CELL_SIZE/2, y + CELL_SIZE/2, CELL_SIZE/2 - 2, FOOD_COLOR);
}

static void formatTimeMMSS(int secs, char* buf, size_t len) {
  if (secs < 0) secs = 0;
  int m = secs / 60;
  int s = secs % 60;
  snprintf(buf, len, "%02d:%02d", m, s);
}

void SnakeGame::drawTimeAndScoreLine(int cx, int cy) {
  char line[32];
  char tbuf[8];
  formatTimeMMSS(lastTimeSec, tbuf, sizeof(tbuf));
  snprintf(line, sizeof(line), "Score: %d  Time: %s", lastScore, tbuf);

  tft->setTextDatum(MC_DATUM);
  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, bgColor);
  tft->drawString(line, cx, cy);
}

void SnakeGame::drawGameOverScreen() {
  tft->fillScreen(bgColor);

  tft->setTextDatum(MC_DATUM);

  // GAME OVER in rot (bzw. YOU WIN in grün, wenn das Feld voll ist)
  tft->setTextSize(3);
  tft->setTextColor(won ? TFT_GREEN : TFT_RED, bgColor);
  tft->drawString(won ? "YOU WIN" : "GAME OVER", SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - 50);

  // Score + Zeit in weiß
  drawTimeAndScoreLine(SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - 10);

  tft->setTextSize(2);
  tft->setTextColor(TFT_WHITE, bgColor);
  tft->drawString("Press UP or Tap", SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + 25);
  tft->drawString("Press PAUSE for Menu", SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + 55);
}
