#pragma once


// Check if selected right Board
#if !defined(ESP32) || !defined(CONFIG_IDF_TARGET_ESP32)
#error "Please select Board: ESP32 Dev module"
#endif

#define DEV_DEVICE_PINS

// Dev Device init macro
#define DEV_DEVICE_INIT()         \
  {                               \
    pinMode(SD_CS, OUTPUT);       \
    digitalWrite(SD_CS, HIGH);    \
    pinMode(RGB_LED_R, OUTPUT);   \
    digitalWrite(RGB_LED_R, HIGH);\
    pinMode(RGB_LED_G, OUTPUT);   \
    digitalWrite(RGB_LED_G, HIGH);\
    pinMode(RGB_LED_B, OUTPUT);   \
    digitalWrite(RGB_LED_B, HIGH);\
  }

// Button
#define BTN_A 0

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
#define GFX_BL 21
#define GFX_ROTATION 3
#define VERTICAL_ROTATION 0
Arduino_DataBus *bus = new Arduino_ESP32SPI(2 /* DC */, 15 /* CS */, 14 /* SCK */, 13 /* MOSI */, 12 /* MISO */, VSPI /* spi_num = VSPI for ESP32, HSPI for S2 & S3, FSPI for C3 */);
Arduino_GFX *gfx = new Arduino_ILI9341(bus, GFX_NOT_DEFINED /* RST */, GFX_ROTATION /* rotation */);
#define GFX_SPEED 40000000UL

// SPI
#define SPI_SCK 18
#define SPI_MOSI 23
#define SPI_MISO 19

// SD card
#define SD_SUPPORTED
#define SD_CS 5
#define SD_SPEED 20000000UL
SPIClass sd_spi(HSPI);

//RGB LED
#define RGB_LED_R     4
#define RGB_LED_G     17
#define RGB_LED_B     16
