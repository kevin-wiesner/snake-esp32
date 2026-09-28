#pragma once
#include "parameters.h"
#include "Display.h"

class SnakeHandlers {
public:
    void init(Display* disp);
    void reset();
    void update();
    void setDirection(Direction d);
    bool isGameOver() const;

private:
    static const uint8_t MAX_SNAKE_LENGTH = 200;

    Display* display;

    point segments[MAX_SNAKE_LENGTH];
    uint8_t length;
    Direction direction;
    Direction nextDirection;

    point food;
    point lastTailPos;

    bool gameOver;

    void spawnInitialSnake();
    void spawnFood();
    bool isOnSnake(int row, int col) const;
    void move();
    void drawAll();
    void drawStep();
    void drawGameOver();
};
