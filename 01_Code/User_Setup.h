// ==================== USER SETUP ====================

// Display driver
#define ILI9341_2_DRIVER

// Display size (ILI9341 rotated later)
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// ========= BACKLIGHT DISABLED (für eigene PWM) =========
//#define TFT_BL   21
//#define TFT_BACKLIGHT_ON HIGH

// ========= SPI Pins for ESP32 =========
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1   // Display-Reset liegt auf ESP32 Reset

// Touch CS
#define TOUCH_CS 33

// Fonts
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

// SPI Speed
#define SPI_FREQUENCY  55000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000

// ESP32 nutzt HSPI
#define USE_HSPI_PORT

// ======================================================
