#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

#include "SnakeGame.h"
#include "Menu.h"
#include "highscore.h"
#include "Buzzer.h"

// ========= TFT =========
TFT_eSPI tft = TFT_eSPI();

// ========= Touch-Controller (XPT2046) =========
#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass touchscreenSPI(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// ========= Buttons =========
#define BTN_UP     26
#define BTN_DOWN   27
#define BTN_LEFT   16
#define BTN_RIGHT  17
#define BTN_PAUSE   0   // Menü / Pause

// ========= PWM Backlight =========
#define BACKLIGHT_PIN 21
const int BACKLIGHT_CH = 0;
int brightness = 255;      // 0–255

// ========= Buzzer =========
#define BUZZER_PIN 4
const int BUZZER_CH = 1;
int volume = 180;          // 0–255

// ========= Game / Menu / HS / Sound =========
SnakeGame game(&tft);
Highscore highscore;
Buzzer buzzer(BUZZER_PIN, BUZZER_CH);
Menu menu(&tft, &brightness, &volume, &highscore);

// Für Sound-Events
int  lastScore    = 0;
bool lastGameOver = false;

// --------------------------------------
// PWM Backlight einrichten
// --------------------------------------
void setupBacklightPWM() {
  ledcSetup(BACKLIGHT_CH, 5000, 8);          // 5 kHz, 8 Bit
  ledcAttachPin(BACKLIGHT_PIN, BACKLIGHT_CH);
  ledcWrite(BACKLIGHT_CH, brightness);
}

// --------------------------------------
// Buttons für's Spiel (Edge Detection)
// --------------------------------------
void handleButtonsGame() {
  static int lu = 1, ld = 1, ll = 1, lr = 1;

  int u = digitalRead(BTN_UP);
  int d = digitalRead(BTN_DOWN);
  int l = digitalRead(BTN_LEFT);
  int r = digitalRead(BTN_RIGHT);

  if (u == 0 && lu == 1) game.setDirection(DIR_UP);
  if (d == 0 && ld == 1) game.setDirection(DIR_DOWN);
  if (l == 0 && ll == 1) game.setDirection(DIR_LEFT);
  if (r == 0 && lr == 1) game.setDirection(DIR_RIGHT);

  lu = u;
  ld = d;
  ll = l;
  lr = r;
}

// --------------------------------------
// Touch im Spiel
//  - Richtungssteuerung
//  - Restart bei Game Over per Touch
// --------------------------------------
void handleTouchGame() {
  static bool lastTouched = false;
  bool ts = touchscreen.tirqTouched() && touchscreen.touched();

  if (ts && !lastTouched) {
    TS_Point p = touchscreen.getPoint();
    int x = map(p.x, 200, 3700, 1, SCREEN_WIDTH);
    int y = map(p.y, 240, 3800, 1, SCREEN_HEIGHT);

    if (game.isGameOver()) {
      game.reset();
      lastScore    = 0;
      lastGameOver = false;
    } else if (!game.isPaused()) {
      if (y < SCREEN_HEIGHT / 3)             game.setDirection(DIR_UP);
      else if (y > 2 * SCREEN_HEIGHT / 3)    game.setDirection(DIR_DOWN);
      else if (x < SCREEN_WIDTH / 2)         game.setDirection(DIR_LEFT);
      else                                   game.setDirection(DIR_RIGHT);
    }
  }

  lastTouched = ts;
}

// --------------------------------------
// SETUP
// --------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP,    INPUT_PULLUP);
  pinMode(BTN_DOWN,  INPUT_PULLUP);
  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_PAUSE, INPUT_PULLUP);

  // PWM Backlight
  setupBacklightPWM();

  // Buzzer
  buzzer.begin();
  buzzer.setVolume((uint8_t)volume);

  // Touch
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  touchscreen.setRotation(1);

  // TFT
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  randomSeed(esp_random());

  // Highscores von SD laden
  highscore.load();

  // Spiel starten
  game.init();
  lastScore    = 0;
  lastGameOver = false;
}

// --------------------------------------
// LOOP
// --------------------------------------
void loop() {

  // Pause-Taste Edge
  static int lastPause = 1;
  int p = digitalRead(BTN_PAUSE);
  bool pausePressed = (p == 0 && lastPause == 1);
  lastPause = p;

  // ==============================
  //        MENÜ AKTIV
  // ==============================
  if (menu.isVisible()) {
    // Touch fürs Menü
    int tx = 0, ty = 0;
    bool touched = false;
    bool ts = touchscreen.tirqTouched() && touchscreen.touched();
    if (ts) {
      TS_Point pt = touchscreen.getPoint();
      tx = map(pt.x, 200, 3700, 1, SCREEN_WIDTH);
      ty = map(pt.y, 240, 3800, 1, SCREEN_HEIGHT);
      touched = true;
    }

    // Buttons für Menü (Edge)
    static int lu = 1, ld = 1, ll = 1, lr = 1;
    int u = digitalRead(BTN_UP);
    int d = digitalRead(BTN_DOWN);
    int l = digitalRead(BTN_LEFT);
    int r = digitalRead(BTN_RIGHT);

    bool up    = (u == 0 && lu == 1);
    bool down  = (d == 0 && ld == 1);
    bool left  = (l == 0 && ll == 1);
    bool right = (r == 0 && lr == 1);

    lu = u; ld = d; ll = l; lr = r;

    // Menü-Logik
    menu.update(up, down, left, right, pausePressed, tx, ty, touched);

    // PWM + Lautstärke anwenden
    ledcWrite(BACKLIGHT_CH, brightness);
    buzzer.setVolume((uint8_t)volume);

    // Wenn Menü RESUME möchte:
    if (menu.shouldResume()) {
      if (game.isGameOver()) {
        game.reset();
        lastScore    = 0;
        lastGameOver = false;
      } else {
        game.resume();
        game.redraw();
      }
    }

    delay(25);
    return;
  }

  // ==============================
  //         GAME OVER
  // ==============================
  if (game.isGameOver()) {

    // Pause → Menü
    if (pausePressed) {
      menu.show();
      return;
    }

    // UP → Restart
    if (!digitalRead(BTN_UP)) {
      game.reset();
      lastScore    = 0;
      lastGameOver = false;
      delay(200);
      return;
    }

    // Touch → Restart
    handleTouchGame();
    delay(20);
    return;
  }

  // ==============================
  //        SPIEL LÄUFT
  // ==============================

  // Pause → Menü
  if (pausePressed && !game.isPaused()) {
    game.pause();
    menu.show();
    return;
  }

  // Steuerung
  handleButtonsGame();
  handleTouchGame();

  // Spiellogik
  game.update();

  // Sound + Highscore-Events
  int sc = game.getScore();

  if (!game.isGameOver()) {
    // Apfel gegessen?
    if (sc > lastScore) {
      buzzer.playEat();
      lastScore = sc;
    }
    lastGameOver = false;
  } else {
    // Übergang von "laufend" → "GameOver"
    if (!lastGameOver) {
      buzzer.playDeath();

      // Highscore speichern
      unsigned long ms = game.getElapsedMs();
      uint16_t timeSec = (uint16_t)(ms / 1000UL);
      highscore.addScore(sc, timeSec);

      lastGameOver = true;
    }
  }

  // PWM & Volume anwenden
  ledcWrite(BACKLIGHT_CH, brightness);
  buzzer.setVolume((uint8_t)volume);

  delay(game.speed);
}
