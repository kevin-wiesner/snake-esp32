#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "SnakeGame.h"

// TFT Display
TFT_eSPI tft = TFT_eSPI();

// Touch-Controller (XPT2046)
#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// Buttons (ESP32-safe Pins)
#define BTN_UP     26
#define BTN_DOWN   27
#define BTN_LEFT   16
#define BTN_RIGHT  17

SnakeGame game(&tft);

// --------------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP,    INPUT_PULLUP);
  pinMode(BTN_DOWN,  INPUT_PULLUP);
  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  // Touch initialisieren
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  touchscreen.setRotation(1);

  // TFT initialisieren
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  randomSeed(esp_random());

  game.init();
}

// --------------------------------------
// Buttons – EINMAL triggern (edge detection)
// --------------------------------------
void handleButtons() {
  static int lastUp = 1, lastDown = 1, lastLeft = 1, lastRight = 1;

  int u = digitalRead(BTN_UP);
  int d = digitalRead(BTN_DOWN);
  int l = digitalRead(BTN_LEFT);
  int r = digitalRead(BTN_RIGHT);

  if (u == 0 && lastUp == 1)    game.setDirection(DIR_UP);
  if (d == 0 && lastDown == 1)  game.setDirection(DIR_DOWN);
  if (l == 0 && lastLeft == 1)  game.setDirection(DIR_LEFT);
  if (r == 0 && lastRight == 1) game.setDirection(DIR_RIGHT);

  lastUp = u;
  lastDown = d;
  lastLeft = l;
  lastRight = r;
}

// --------------------------------------
// Touch – EINMAL triggern
// --------------------------------------
void handleTouch() {
  static bool lastTouched = false;
  bool ts = touchscreen.tirqTouched() && touchscreen.touched();

  if (ts && !lastTouched) {

    TS_Point p = touchscreen.getPoint();
    int x = map(p.x, 200, 3700, 1, SCREEN_WIDTH);
    int y = map(p.y, 240, 3800, 1, SCREEN_HEIGHT);

    // GAME OVER RESET per Touch
    if (game.isGameOver()) {
      game.reset();
    } else {
      if (y < SCREEN_HEIGHT / 3)             game.setDirection(DIR_UP);
      else if (y > 2 * SCREEN_HEIGHT / 3)    game.setDirection(DIR_DOWN);
      else if (x < SCREEN_WIDTH / 2)         game.setDirection(DIR_LEFT);
      else                                   game.setDirection(DIR_RIGHT);
    }
  }

  lastTouched = ts;
}

// --------------------------------------

void loop() {

  if (game.isGameOver()) {

    // GAME OVER RESET per Taste UP
    if (!digitalRead(BTN_UP)) {
      game.reset();
      delay(200);
      return;
    }

    // Touch Reset
    handleTouch();
    delay(20);
    return;
  }

  handleButtons();
  handleTouch();

  game.update();
  delay(game.speed);
}
