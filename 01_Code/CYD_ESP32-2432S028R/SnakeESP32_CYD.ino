// Snake ESP32 — Fassung für das Fertigboard ESP32-2432S028R ("Cheap Yellow Display").
// Basis: 01_Code/Final_ESP32 (Testaufbau). Änderungen für das Board (06.11.2026):
//   - Buzzer liegt am Verstärker des Boards (GPIO 26) statt an GPIO 4
//   - keine Richtungstaster: Lenken per Touch (war schon drin), Pause/Menü = BOOT-Taste (GPIO 0)
//   - Highscore im Flash (Preferences/NVS) statt SD-Karte: auf dem Board teilen sich SD-Karte
//     und Touch den VSPI-Bus (Haupt-README, Bekannte Fehler und Korrekturen, Punkt 8)
//   - CYD_INVERT: Farben invertieren für die Board-Variante mit Micro-USB + USB-C (ST7789)
// Pins von Display und Touch sind unverändert (User_Setup.h gilt weiter).
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "esp_arduino_version.h"

#include "SnakeGame.h"
#include "Menu.h"
#include "highscore.h"
#include "Buzzer.h"

// TFT
TFT_eSPI tft = TFT_eSPI();

// Touch XPT2046 (Pins wie im funktionierenden Touch-Test)
#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// Taste: nur BOOT (Pause / Menü). Richtungstaster gibt es auf dem Board nicht,
// GPIO 26 ist dort der Lautsprecher, 16/17 die RGB-LED.
#define BTN_PAUSE   0

// RGB-LED des Boards (aktiv LOW): grün beim Apfel, rot bei Game Over
#define LED_R       4
#define LED_G       16
#define LED_B       17

// Backlight PWM
#define BACKLIGHT_PIN   21
#define BACKLIGHT_CH    0

// Buzzer -> Verstärker auf dem Board (Buchse SPEAK)
#define BUZZER_PIN      26
#define BUZZER_CH       1

// globale Parameter
int brightness = 255;     // 0–255
int volumeVal  = 180;     // 0–255

int skinIndex  = 0;       // 0–3
int bgIndex    = 0;       // 0–2
int diffIndex  = 1;       // 0=Easy,1=Normal,2=Hard

SnakeGame  game(&tft);
Highscore  highscore;

bool startScreen = true;    // Startbild "SNAKE – Tap to start" (Board-Fassung)
bool gameStarted = false;   // false, bis das erste Spiel gestartet wurde
unsigned long ledOffAt = 0;
Buzzer     buzzer(BUZZER_PIN, BUZZER_CH);
Menu       menu(&tft, &brightness, &volumeVal, &highscore,
                &skinIndex, &bgIndex, &diffIndex);

// ---------- RGB-LED ----------
void ledSet(bool r, bool g, bool b) {
  digitalWrite(LED_R, r ? LOW : HIGH);
  digitalWrite(LED_G, g ? LOW : HIGH);
  digitalWrite(LED_B, b ? LOW : HIGH);
}
void ledFlash(bool r, bool g, bool b, int ms) { ledSet(r, g, b); ledOffAt = millis() + ms; }
void ledTick() { if (ledOffAt && (long)(millis() - ledOffAt) >= 0) { ledSet(false, false, false); ledOffAt = 0; } }

// ---------- Touch: warten, bis der Finger weg ist (mit Zeitlimit) ----------
void waitTouchRelease(unsigned long maxMs = 2000) {
  unsigned long t0 = millis();
  while (touchscreen.touched() && millis() - t0 < maxMs) delay(10);
}

// ---------- Startbild ----------
void drawStartScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(5);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString("SNAKE", SCREEN_WIDTH / 2, 70);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Tap to start", SCREEN_WIDTH / 2, 140);
  const std::vector<ScoreEntry>& list = highscore.getEntries();
  if (!list.empty()) {
    char buf[24];
    snprintf(buf, sizeof(buf), "Best: %d", list[0].score);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(buf, SCREEN_WIDTH / 2, 175);
  }
  tft.setTextSize(1);
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.drawString("ESP32-2432S028R   |   BOOT = Menu", SCREEN_WIDTH / 2, 222);
}

// ---------- PWM für Backlight ----------
// Boardpaket 3.x hat ledcSetup()/ledcAttachPin() nicht mehr (Kanal wird dort über den Pin angesprochen)
void setupPWM() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(BACKLIGHT_PIN, 5000, 8);
  ledcWrite(BACKLIGHT_PIN, brightness);
#else
  ledcSetup(BACKLIGHT_CH, 5000, 8);
  ledcAttachPin(BACKLIGHT_PIN, BACKLIGHT_CH);
  ledcWrite(BACKLIGHT_CH, brightness);
#endif
}
void setBacklight(int value) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(BACKLIGHT_PIN, value);
#else
  ledcWrite(BACKLIGHT_CH, value);
#endif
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

  pinMode(BTN_PAUSE, INPUT_PULLUP);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  ledSet(false, false, false);

  setupPWM();

  // Buzzer
  buzzer.begin();
  buzzer.setVolume(volumeVal);
  buzzer.playStart();   // Board-Fassung: kurze Tonfolge beim Einschalten (zeigt sofort, ob der Lautsprecher geht)

  // Touch
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin(touchscreenSPI);
  touchscreen.setRotation(1);

  // TFT
  tft.init();
  tft.setRotation(1);
#ifdef CYD_INVERT
  // Board-Variante mit zwei USB-Buchsen: ST7789-Controller, Farben sonst invertiert
  tft.invertDisplay(true);
  tft.writecommand(0x26); tft.writedata(2); delay(120);   // Gamma-Kurve, sonst blasses Bild
  tft.writecommand(0x26); tft.writedata(1);
#endif
  tft.fillScreen(TFT_BLACK);

  // Highscore aus dem Flash laden
  highscore.begin();

  randomSeed(esp_random());

  // Erste Settings anwenden, dann Startbild (das Spiel startet mit dem ersten Tipp)
  game.applySettings(skinIndex, bgIndex, diffIndex);
  drawStartScreen();
}

// ---------- LOOP ----------

void loop() {
  // Pause-Button Edge
  static int lastPause = 1;
  int p = digitalRead(BTN_PAUSE);
  bool pausePressed = (p == 0 && lastPause == 1);
  lastPause = p;
  ledTick();

  // ---------------- STARTBILD ----------------
  if (startScreen) {
    if (pausePressed) { startScreen = false; menu.show(); return; }   // Menü auch vom Startbild aus
    static bool lastTs = false;
    bool ts = touchscreen.tirqTouched() && touchscreen.touched();
    if (ts && !lastTs) {
      startScreen = false;
      waitTouchRelease();
      game.reset();
      game.applySettings(skinIndex, bgIndex, diffIndex);
      gameStarted = true;
    }
    lastTs = ts;
    delay(20);
    return;
  }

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

    // keine Richtungstaster auf dem Board -> Menü nur per Touch (und BOOT für Resume)
    menu.update(false, false, false, false, pausePressed, tx, ty, touched);

    // Werte anwenden
    setBacklight(brightness);
    buzzer.setVolume(volumeVal);
    game.applySettings(skinIndex, bgIndex, diffIndex);

    if (menu.shouldResume()) {
      menu.clearResume();
      waitTouchRelease();   // sonst zählt der noch aufliegende Finger gleich als Richtungstipp
      if (!gameStarted || game.isGameOver()) {
        game.reset();
        game.applySettings(skinIndex, bgIndex, diffIndex);
        gameStarted = true;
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

  handleTouchGame();

  game.update();

  // Sounds und LED nach Update
  if (game.newAteFlag) {
    ledFlash(false, true, false, 150);
    buzzer.playEat();
    game.newAteFlag = false;
  }
  if (game.newDiedFlag) {
    ledFlash(true, false, false, 600);
    buzzer.playDie();
    game.newDiedFlag = false;
  }

  // Schrittpause – dabei weiter den Touch abfragen, damit kurze Tipps nicht verloren gehen
  unsigned long t0 = millis();
  while (millis() - t0 < (unsigned long)game.speed) {
    if (game.isGameOver()) break;
    handleTouchGame();
    ledTick();
    delay(5);
  }
}
