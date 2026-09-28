#define BUZZER_PIN 4

void setup() {
  ledcSetup(1, 2000, 10);   // Kanal 1, 2 kHz, 10-bit PWM
  ledcAttachPin(BUZZER_PIN, 1);
}

void loop() {
  // 1) 1 Sekunde Ton
  ledcWriteTone(1, 1000); // 1000 Hz
  delay(1000);

  // 2) Ton aus
  ledcWriteTone(1, 0);
  delay(500);

  // 3) anderer Ton
  ledcWriteTone(1, 2000);
  delay(1000);

  // 4) Ton aus
  ledcWriteTone(1, 0);
  delay(500);
}
