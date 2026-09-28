#include <TFT_eSPI.h>
#include "SnakeGame.h"
#include "SpriteLoader.h"

// ------------------------------------------------
// PIN-BELEGUNG FÜR BUTTONS
// ------------------------------------------------
#define BTN_UP     5
#define BTN_DOWN   23
#define BTN_LEFT   18
#define BTN_RIGHT  17

TFT_eSPI tft = TFT_eSPI();
SnakeGame game(&tft);
SpriteLoader* sprites;

void setup() {
  Serial.begin(115200);

  // Buttons
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  tft.init();
  tft.setRotation(3);

  sprites = new SpriteLoader(&tft);
  game.setSpriteLoader(sprites);
  game.init();
}

void loop() {

  // --- Reset über Taste ODER Touch ---
  if (game.gameOver) {
    if (!digitalRead(BTN_UP) || game.touchPressed()) {
      delay(200);
      game.init();
    }
    return;
  }

  // --- Steuerung (Richtung bleibt bestehen) ---
  if (!digitalRead(BTN_UP))    game.setDirection(DIR_UP);
  if (!digitalRead(BTN_DOWN))  game.setDirection(DIR_DOWN);
  if (!digitalRead(BTN_LEFT))  game.setDirection(DIR_LEFT);
  if (!digitalRead(BTN_RIGHT)) game.setDirection(DIR_RIGHT);

  // --- Update des Spiels ---
  game.update();
  delay(game.speed);
}
