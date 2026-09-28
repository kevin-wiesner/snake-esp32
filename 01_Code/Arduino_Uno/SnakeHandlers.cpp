#include "SnakeHandlers.h"
#include <Arduino.h>

void SnakeHandlers::init(Display* disp) {
    display = disp;
    reset();
}

void SnakeHandlers::reset() {
    gameOver = false;
    length = INITIAL_LENGTH;
    if (length < 2) length = 2;

    direction = RIGHT;
    nextDirection = RIGHT;

    lastTailPos.row = -1;
    lastTailPos.col = -1;

    spawnInitialSnake();
    food.row = -1;
    food.col = -1;
    spawnFood();

    drawAll();
}

bool SnakeHandlers::isGameOver() const {
    return gameOver;
}

void SnakeHandlers::spawnInitialSnake() {

    int r = ROWS / 2;
    int c = COLUMNS / 2;

    segments[0] = {r, c};
    segments[1] = {r, c - 1};
    segments[2] = {r, c - 2};

    lastTailPos = segments[length - 1];
}

void SnakeHandlers::spawnFood() {

    while (true) {
        int r = random(0, ROWS);
        int c = random(0, COLUMNS);

        if (!isOnSnake(r, c)) {
            food = {r, c};
            return;
        }
    }
}

bool SnakeHandlers::isOnSnake(int row, int col) const {
    for (uint8_t i = 0; i < length; i++) {
        if (segments[i].row == row && segments[i].col == col)
            return true;
    }
    return false;
}

void SnakeHandlers::setDirection(Direction d) {
    if (abs((int)d - (int)direction) != 2) {
        nextDirection = d;
    }
}

void SnakeHandlers::update() {
    if (gameOver) return;

    direction = nextDirection;
    move();

    if (!gameOver) {
        drawStep();
    }
}

void SnakeHandlers::move() {

    point newHead = segments[0];

    switch (direction) {
        case UP:    newHead.row--; break;
        case DOWN:  newHead.row++; break;
        case LEFT:  newHead.col--; break;
        case RIGHT: newHead.col++; break;
    }

    bool ateFood = (newHead.row == food.row && newHead.col == food.col);

    // Wand
    if (newHead.row < 0 || newHead.row >= ROWS ||
        newHead.col < 0 || newHead.col >= COLUMNS) {
        gameOver = true;
        drawGameOver();
        return;
    }

    // Körper (Tail ausnehmen wenn er sich bewegt)
    for (uint8_t i = 0; i < length; i++) {
        if (!ateFood && i == length - 1) continue;
        if (segments[i].row == newHead.row && segments[i].col == newHead.col) {
            gameOver = true;
            drawGameOver();
            return;
        }
    }

    point oldTail = segments[length - 1];

    if (ateFood) {
        // wachsen
        for (int i = length; i > 0; i--) {
            segments[i] = segments[i - 1];
        }
        segments[0] = newHead;
        length++;

        lastTailPos.row = -1;
        lastTailPos.col = -1;

        spawnFood();
    } else {
        // normal
        for (int i = length - 1; i > 0; i--) {
            segments[i] = segments[i - 1];
        }
        segments[0] = newHead;

        lastTailPos = oldTail;
    }
}

void SnakeHandlers::drawAll() {
    display->clear();

    // Snake grün
    for (int i = 0; i < length; i++) {
        display->drawCell(segments[i].row, segments[i].col, ILI9341_GREEN);
    }

    // Apfel
    if (food.row >= 0)
        display->drawApple(food.row, food.col);
}

void SnakeHandlers::drawStep() {
    if (lastTailPos.row >= 0)
        display->drawCell(lastTailPos.row, lastTailPos.col, ILI9341_BLACK);

    display->drawCell(segments[0].row, segments[0].col, ILI9341_GREEN);

    display->drawApple(food.row, food.col);
}

void SnakeHandlers::drawGameOver() {
    display->clear();
    display->tft.setTextColor(ILI9341_RED);
    display->tft.setTextSize(3);
    display->tft.setCursor(60, 100);
    display->tft.print("GAME OVER");

    display->tft.setTextColor(ILI9341_WHITE);
    display->tft.setTextSize(2);
    display->tft.setCursor(40, 140);
    display->tft.print("Press UP to reset");
}

