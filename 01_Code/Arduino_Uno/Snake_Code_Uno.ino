#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "parameters.h"
#include "Display.h"
#include "SnakeHandlers.h"

Display display;
SnakeHandlers snakeController;

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0));

  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);
  pinMode(UP_BUTTON, INPUT_PULLUP);
  pinMode(DOWN_BUTTON, INPUT_PULLUP);

  display.init();
  snakeController.init(&display);
}

void loop() {
  Serial.println("Alive");
  delay(200);

  if (snakeController.isGameOver()) {
    if (!digitalRead(UP_BUTTON)) {
      snakeController.reset();
      delay(200);
    }
    return;
  }

  if (!digitalRead(LEFT_BUTTON))  snakeController.setDirection(LEFT);
  if (!digitalRead(RIGHT_BUTTON)) snakeController.setDirection(RIGHT);
  if (!digitalRead(UP_BUTTON))    snakeController.setDirection(UP);
  if (!digitalRead(DOWN_BUTTON))  snakeController.setDirection(DOWN);

  snakeController.update();
  delay(INITIAL_SPEED);
}
