#define BACKLIGHT_PIN 21  // PWM-Pin der Hintergrundbeleuchtung

void setup() {
  Serial.begin(115200);
  Serial.println("PWM Test startet...");

  // Kanal 0, 5 kHz, 8 Bit Auflösung
  ledcSetup(0, 5000, 8);

  // Den gewählten Pin an Kanal 0 anhängen
  ledcAttachPin(BACKLIGHT_PIN, 0);
}

void loop() {

  // langsam heller werden
  for (int i = 0; i <= 255; i++) {
    ledcWrite(0, i);
    delay(10);
  }

  delay(500);

  // langsam dunkler werden
  for (int i = 255; i >= 0; i--) {
    ledcWrite(0, i);
    delay(10);
  }

  delay(500);
}
