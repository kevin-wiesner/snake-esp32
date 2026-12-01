#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <SD.h>

#include "SnakeGame.h"
#include "Menu.h"
#include "highscore.h"
#include "Buzzer.h"

// TFT
TFT_eSPI tft = TFT_eSPI();

// Touch XPT2046
#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// Buttons
#define BTN_UP     26
#define BTN_DOWN   27
#define BTN_LEFT   16
#define BTN_RIGHT  17
#define BTN_PAUSE   0

// Backlight PWM
#define BACKLIGHT_PIN   21
#define BACKLIGHT_CH    0

// Buzzer
#define BUZZER_PIN      4
#define BUZZER_CH       1

// SD-Karte
#define SD_CS           5

// globale Parameter
int brightness = 255;     // 0–255
int volumeVal  = 180;     // 0–255

int skinIndex  = 0;       // 0–3
int bgIndex    = 0;       // 0–2
int diffIndex  = 1;       // 0=Easy,1=Normal,2=Hard

SnakeGame  game(&tft);
Highscore  highscore;
Buzzer     buzzer(BUZZER_PIN, BUZZER_CH);
Menu       menu(&tft, &brightness, &volumeVal, &highscore,
                &skinIndex, &bgIndex, &diffIndex);

// ---------- PWM für Backlight ----------
void setupPWM() {
  ledcSetup(BACKLIGHT_CH, 5000, 8);
  ledcAttachPin(BACKLIGHT_PIN, BACKLIGHT_CH);
  ledcWrite(BACKLIGHT_CH, brightness);
}

int lastPause = 1;   // letzter Zustand der Pause-Taste (Flanke)

// ---------- Buttons im Spiel ----------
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

  lu = u; ld = d; ll = l; lr = r;
}

// ---------- Touch im Spiel ----------
void handleTouchGame() {
  static bool last = false;
  bool ts = touchscreen.tirqTouched() && touchscreen.touched();

  if (ts && !last) {
    TS_Point p = touchscreen.getPoint();
    int x = map(p.x, 200, 3700, 1, SCREEN_WIDTH);
    int y = map(p.y, 240, 3800, 1, SCREEN_HEIGHT);

    if (game.isGameOver()) {
      // Restart per Touch
      game.reset();
      // Skin/Difficulty anwenden
      game.applySettings(skinIndex, bgIndex, diffIndex);
    } else if (!game.isPaused()) {
      if (y < SCREEN_HEIGHT / 3)          game.setDirection(DIR_UP);
      else if (y > 2 * SCREEN_HEIGHT / 3) game.setDirection(DIR_DOWN);
      else if (x < SCREEN_WIDTH / 2)      game.setDirection(DIR_LEFT);
      else                                game.setDirection(DIR_RIGHT);
    }
  }

  last = ts;
}

// ---------- SETUP ----------

void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP,    INPUT_PULLUP);
  pinMode(BTN_DOWN,  INPUT_PULLUP);
  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_PAUSE, INPUT_PULLUP);

  setupPWM();

  // Buzzer
  buzzer.begin();
  buzzer.setVolume(volumeVal);

  // Touch
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  touchscreen.setRotation(1);

  // TFT
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  // SD
  if (!SD.begin(SD_CS)) {
    Serial.println("SD init failed");
  } else {
    Serial.println("SD init OK");
  }
  highscore.begin();

  randomSeed(esp_random());

  // Erste Settings anwenden
  game.applySettings(skinIndex, bgIndex, diffIndex);
  game.init();
}

// ---------- LOOP ----------

void loop() {
  // Pause-Button Edge
  int p = digitalRead(BTN_PAUSE);
  bool pausePressed = (p == 0 && lastPause == 1);
  lastPause = p;

  // ---------------- MENÜ MODUS ----------------
  if (menu.isVisible()) {

    // Touch fürs Menü
    bool touched = false;
    int tx = 0, ty = 0;
    if (touchscreen.touched()) {
      TS_Point pt = touchscreen.getPoint();
      tx = map(pt.x, 200, 3700, 1, SCREEN_WIDTH);
      ty = map(pt.y, 240, 3800, 1, SCREEN_HEIGHT);
      touched = true;
    }

    // Buttons für Menü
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

    menu.update(up, down, left, right, pausePressed, tx, ty, touched);

    // Werte anwenden
    ledcWrite(BACKLIGHT_CH, brightness);
    buzzer.setVolume(volumeVal);
    game.applySettings(skinIndex, bgIndex, diffIndex);

    if (menu.shouldResume()) {
      menu.clearResume();
      if (game.isGameOver()) {
        game.reset();
        game.applySettings(skinIndex, bgIndex, diffIndex);
      } else {
        game.resume();
        game.redraw();
      }
    }

    delay(25);
    return;
  }

  // ---------------- GAME OVER ----------------
  if (game.isGameOver()) {

    // Highscore einmalig speichern
    if (game.finishFlag) {
      highscore.addScore(game.lastScore, game.lastTimeSec);
      game.finishFlag = false;
    }

    // Menü aus Game Over
    if (pausePressed) {
      menu.show();
      return;
    }

    // Restart per UP
    static int lastUp = 1;
    int u = digitalRead(BTN_UP);
    if (u == 0 && lastUp == 1) {
      game.reset();
      game.applySettings(skinIndex, bgIndex, diffIndex);
      delay(150);
      lastUp = u;
      return;
    }
    lastUp = u;

    // Restart per Touch
    handleTouchGame();
    delay(20);
    return;
  }

  // ---------------- NORMALER SPIELMODUS ----------------

  // Pause → Menü
  if (pausePressed && !game.isPaused()) {
    game.pause();
    menu.show();
    return;
  }

  game.update();

  // Sounds nach Update
  if (game.newAteFlag) {
    buzzer.playEat();
    game.newAteFlag = false;
  }
  if (game.newDiedFlag) {
    buzzer.playDie();
    game.newDiedFlag = false;
  }

  // Schrittpause: Taster und Touch werden währenddessen weiter abgefragt,
  // damit auch kurze Drücke ankommen
  unsigned long t0 = millis();
  while (millis() - t0 < (unsigned long)game.speed) {
    if (game.isGameOver()) break;
    if (digitalRead(BTN_PAUSE) == 0 && lastPause == 1) break;   // Pause sofort im nächsten Durchlauf
    handleButtonsGame();
    handleTouchGame();
    delay(5);
  }
}
