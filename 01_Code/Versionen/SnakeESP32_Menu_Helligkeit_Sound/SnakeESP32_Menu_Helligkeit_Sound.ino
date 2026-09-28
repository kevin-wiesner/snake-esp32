#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "SnakeGame.h"
#include "Menu.h"
#include "Buzzer.h"

// ---------- TFT ----------
TFT_eSPI tft = TFT_eSPI();

// ---------- Touch ----------
#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// ---------- Buttons ----------
#define BTN_UP     26
#define BTN_DOWN   27
#define BTN_LEFT   16
#define BTN_RIGHT  17
#define BTN_PAUSE   0

// ---------- Backlight PWM ----------
#define BACKLIGHT_PIN 21
int globalBrightness = 255;

// ---------- Sound ----------
#define BUZZER_PIN 4
int globalVolume = 200;

SnakeGame game(&tft);
Menu menu(&tft, &globalBrightness, &globalVolume);
Buzzer buzzer(BUZZER_PIN, &globalVolume);


// ========================================================
//   PWM SETUP
// ========================================================
void setupPWM() {
  ledcSetup(0, 5000, 8);    // Kanal 0 -> Display
  ledcAttachPin(BACKLIGHT_PIN, 0);
  ledcWrite(0, globalBrightness);

  ledcSetup(1, 2000, 8);    // Kanal 1 -> Buzzer
  ledcAttachPin(BUZZER_PIN, 1);
}


// ========================================================
//   TOUCH FOR GAME
// ========================================================
void handleTouchGame() {
  static bool last = false;
  bool ts = touchscreen.tirqTouched() && touchscreen.touched();

  if (ts && !last) {
    TS_Point p = touchscreen.getPoint();
    int x = map(p.x, 200, 3700, 1, SCREEN_WIDTH);
    int y = map(p.y, 240, 3800, 1, SCREEN_HEIGHT);

    if (game.isGameOver()) {
      game.reset();
    }
    else if (!game.isPaused()) {
      if (y < SCREEN_HEIGHT/3) game.setDirection(DIR_UP);
      else if (y > 2*SCREEN_HEIGHT/3) game.setDirection(DIR_DOWN);
      else if (x < SCREEN_WIDTH/2) game.setDirection(DIR_LEFT);
      else game.setDirection(DIR_RIGHT);
    }
  }
  last = ts;
}


// ========================================================
//   BUTTONS FOR GAME
// ========================================================
void handleButtonsGame() {
  static int lu=1, ld=1, ll=1, lr=1;

  int u=digitalRead(BTN_UP);
  int d=digitalRead(BTN_DOWN);
  int l=digitalRead(BTN_LEFT);
  int r=digitalRead(BTN_RIGHT);

  if (u==0 && lu==1) game.setDirection(DIR_UP);
  if (d==0 && ld==1) game.setDirection(DIR_DOWN);
  if (l==0 && ll==1) game.setDirection(DIR_LEFT);
  if (r==0 && lr==1) game.setDirection(DIR_RIGHT);

  lu=u; ld=d; ll=l; lr=r;
}


// ========================================================
//   SETUP
// ========================================================
void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_PAUSE, INPUT_PULLUP);

  setupPWM();

  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  touchscreen.setRotation(1);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  randomSeed(esp_random());
  game.init(&buzzer);
}


// ========================================================
//   MAIN LOOP
// ========================================================
void loop() {

  static int lastPause = 1;
  int p = digitalRead(BTN_PAUSE);
  bool pausePressed = (p==0 && lastPause==1);
  lastPause = p;

  // ------- Menü -------
  if (menu.isVisible()) {

    bool touched = false;
    int tx=0, ty=0;

    bool ts = touchscreen.tirqTouched() && touchscreen.touched();
    if (ts) {
      TS_Point pt = touchscreen.getPoint();
      tx = map(pt.x, 200, 3700, 1, SCREEN_WIDTH);
      ty = map(pt.y, 240, 3800, 1, SCREEN_HEIGHT);
      touched = true;
    }

    static int lu=1, ld=1, ll=1, lr=1;
    int u=digitalRead(BTN_UP);
    int d=digitalRead(BTN_DOWN);
    int l=digitalRead(BTN_LEFT);
    int r=digitalRead(BTN_RIGHT);

    bool up    = (u==0 && lu==1);
    bool down  = (d==0 && ld==1);
    bool left  = (l==0 && ll==1);
    bool right = (r==0 && lr==1);

    lu=u; ld=d; ll=l; lr=r;

    menu.update(up,down,left,right,pausePressed,tx,ty,touched);

    ledcWrite(0, globalBrightness);
    buzzer.updateVolume();

    if (menu.shouldResume()) {
      if (game.isGameOver())
        game.reset();
      else {
        game.resume();
        game.redraw();
      }
    }

    delay(20);
    return;
  }

  // ------- GAME OVER -------
  if (game.isGameOver()) {

    if (pausePressed) {
      game.pause();
      menu.show();
      return;
    }

    if (!digitalRead(BTN_UP)) {
      game.reset();
      delay(200);
      return;
    }

    handleTouchGame();
    delay(20);
    return;
  }

  // ------- NORMAL SPIEL -------
  if (pausePressed && !game.isPaused()) {
    game.pause();
    menu.show();
    return;
  }

  handleButtonsGame();
  handleTouchGame();

  game.update();
  delay(game.speed);
}
