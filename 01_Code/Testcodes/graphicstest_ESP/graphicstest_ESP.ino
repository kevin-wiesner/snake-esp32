#include <SPI.h>
#include <TFT_eSPI.h>

// TFT_eSPI liest die Pins aus User_Setup.h
TFT_eSPI tft = TFT_eSPI();  

void setup(void) {

  tft.init();  
  tft.setRotation(3);  // Querformat (USB unten)

  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);

  tft.setCursor(0, 4, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println(" Initialised (ESP32)");
  tft.println(" White text");

  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.println(" Red text");

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println(" Green text");

  tft.setTextColor(TFT_BLUE, TFT_BLACK);
  tft.println(" Blue text");

  delay(5000);
}

void loop() {
  // INVERT OFF
  tft.invertDisplay(false);

  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);

  tft.setCursor(0, 4, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println(" Invert OFF\n");
  
  tft.setTextColor(TFT_WHITE);
  tft.println(" White text");

  tft.setTextColor(TFT_RED);
  tft.println(" Red text");

  tft.setTextColor(TFT_GREEN);
  tft.println(" Green text");

  tft.setTextColor(TFT_BLUE);
  tft.println(" Blue text");

  delay(5000);


  // INVERT ON
  tft.invertDisplay(true);

  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);

  tft.setCursor(0, 4, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println(" Invert ON\n");

  tft.setTextColor(TFT_WHITE);
  tft.println(" White text");

  tft.setTextColor(TFT_RED);
  tft.println(" Red text");

  tft.setTextColor(TFT_GREEN);
  tft.println(" Green text");

  tft.setTextColor(TFT_BLUE);
  tft.println(" Blue text");

  delay(5000);
}
