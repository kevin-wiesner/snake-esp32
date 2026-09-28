#include <SPI.h>
#include <TFT_eSPI.h>

#include "SnakeGame.h"
#include "Menu.h"
#include "Buzzer.h"
#include "Highscore.h"

// ================== PINBELEGUNG ==================

// SPI (TFT + SD physisch, SD logisch nicht genutzt)
#define PIN_SCK   14
#define PIN_MOSI  26
#define PIN_MISO  27

// Display
#define TFT_CS    15
#define TFT_DC     4
#define TFT_RST    2

// PWM
#define PWM_SPEAKER_PIN     23
#define PWM_BRIGHTNESS_PIN  32

// Buttons
#define BTN_UP     16
#define BTN_DOWN   17
#define BTN_LEFT   21
#define BTN_RIGHT  22
#define BTN_PAUSE  19
#define BTN_EXTRA  18
#define BTN_EXTRA2 33

// ================== PWM CHANNELS ==================
static const int PWM_CH_BRIGHT = 0;
static const int PWM_CH_SOUND  = 1;

// ================== GLOBALS ==================
TFT_eSPI tft = TFT_eSPI();

int gBrightness = 255;   // 0–255
int gVolume     = 180;   // 0–255

Buzzer    buzzer(PWM_CH_SOUND, PWM_SPEAKER_PIN, &gVolume);
Highscore highscore;
SnakeGame game(&tft, &buzzer);
Menu      menu(&tft, &gBrightness, &gVolume, &highscore);

// ================== HELPERS ==================
static inline bool pressed(int pin) {
  return digitalRead(pin) == LOW;
}

// ================== PWM ==================
void setupPWM() {
  ledcSetup(PWM_CH_BRIGHT, 5000, 8);
  ledcAttachPin(PWM_BRIGHTNESS_PIN, PWM_CH_BRIGHT);
  ledcWrite(PWM_CH_BRIGHT, gBrightness);

  ledcSetup(PWM_CH_SOUND, 2000, 8);
  ledcAttachPin(PWM_SPEAKER_PIN, PWM_CH_SOUND);
  ledcWrite(PWM_CH_SOUND, 0);
}

// ================== BUTTONS ==================
void setupButtons() {
  pinMode(BTN_UP,     INPUT_PULLUP);
  pinMode(BTN_DOWN,   INPUT_PULLUP);
  pinMode(BTN_LEFT,   INPUT_PULLUP);
  pinMode(BTN_RIGHT,  INPUT_PULLUP);
  pinMode(BTN_PAUSE,  INPUT_PULLUP);
  pinMode(BTN_EXTRA,  INPUT_PULLUP);
  pinMode(BTN_EXTRA2, INPUT_PULLUP);
}

// ================== INPUT (EDGE) ==================
struct EdgeBtn {
  int last = HIGH;
  bool fell(int now) {
    bool f = (now == LOW && last == HIGH);
    last = now;
    return f;
  }
};

EdgeBtn eUp, eDown, eLeft, eRight;

// ================== GAME INPUT ==================
void handleGameButtons() {
  int u = digitalRead(BTN_UP);
  int d = digitalRead(BTN_DOWN);
  int l = digitalRead(BTN_LEFT);
  int r = digitalRead(BTN_RIGHT);

  if (eUp.fell(u))    game.setDirection(DIR_UP);
  if (eDown.fell(d))  game.setDirection(DIR_DOWN);
  if (eLeft.fell(l))  game.setDirection(DIR_LEFT);
  if (eRight.fell(r)) game.setDirection(DIR_RIGHT);
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);

  setupButtons();
  setupPWM();

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  randomSeed(esp_random());

  game.init();
}

// ================== LOOP ==================
void loop() {

  // Pause-Edge
  static int lastPause = HIGH;
  int pNow = digitalRead(BTN_PAUSE);
  bool pausePressed = (pNow == LOW && lastPause == HIGH);
  lastPause = pNow;

  // Brightness immer anwenden
  ledcWrite(PWM_CH_BRIGHT, gBrightness);

  // ================== MENU ==================
  if (menu.isVisible()) {

    static int lu=HIGH, ld=HIGH, ll=HIGH, lr=HIGH;
    int u = digitalRead(BTN_UP);
    int d = digitalRead(BTN_DOWN);
    int l = digitalRead(BTN_LEFT);
    int r = digitalRead(BTN_RIGHT);

    bool up    = (u == LOW && lu == HIGH);
    bool down  = (d == LOW && ld == HIGH);
    bool left  = (l == LOW && ll == HIGH);
    bool right = (r == LOW && lr == HIGH);

    lu=u; ld=d; ll=l; lr=r;

    menu.update(up, down, left, right, pausePressed);

    if (menu.shouldResume()) {
      if (game.isGameOver()) {
        game.reset();
      } else {
        game.resume();
        game.redraw();
      }
    }

    delay(20);
    return;
  }

  // ================== GAME OVER ==================
  if (game.isGameOver()) {

    if (pausePressed) {
      menu.show();
      return;
    }

    if (pressed(BTN_UP) || pressed(BTN_EXTRA)) {
      game.reset();
      delay(200);
      return;
    }

    delay(20);
    return;
  }

  // ================== RUNNING ==================
  if (pausePressed && !game.isPaused()) {
    game.pause();
    menu.show();
    return;
  }

  handleGameButtons();
  game.update();

  // ===== Highscore übernehmen =====
  if (game.consumeFinishFlag()) {
    highscore.add(
      game.getLastScore(),
      game.getLastTimeSeconds()
    );
  }

  delay(game.speed);
}
