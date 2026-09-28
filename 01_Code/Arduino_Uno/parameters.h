#ifndef PARAMETERS_H
#define PARAMETERS_H

#include <Arduino.h>

// Richtungen
enum Direction {
  UP = 0,
  RIGHT = 1,
  DOWN = 2,
  LEFT = 3
};

// Buttons
#define LEFT_BUTTON 2
#define RIGHT_BUTTON 3
#define UP_BUTTON 4
#define DOWN_BUTTON 5

// Display-Pins
#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST 8

// Zellgröße
#define CELL_SIZE 16

// Bildschirm-Auflösung (Rotation 3: 320×240)
#define COLUMNS 20        // 320 / 16
#define ROWS    15        // 240 / 16

// Snake-Parameter
#define INITIAL_LENGTH 3
#define INITIAL_SPEED 150   // ms pro Schritt

struct point {
  int8_t row;
  int8_t col;
};

#endif
