#pragma once

// Check if selected right Board
#if !defined(ESP32) || !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Please select Board: ESP32S3 Dev module"
#endif

#ifdef DEBUG
#if !ARDUINO_USB_CDC_ON_BOOT                            // Check if enabled USB CDC On Boot
#error "Please select USB CDC On Boot: Enabled"
#endif
#endif

#define DEV_DEVICE_PINS

// Dev Device init macro
#define DEV_DEVICE_INIT()      \
  {                            \
    pinMode(SD_CS, OUTPUT);    \
    digitalWrite(SD_CS, HIGH); \
  }

// Button
#define BTN_A 0

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
#define GFX_BL 3
#define GFX_ROTATION 1
#define VERTICAL_ROTATION 2
Arduino_DataBus *bus = new Arduino_ESP32SPI(6 /* DC */, 8 /* CS */, 5 /* SCK */, 4 /* MOSI */, -1 /* MISO */);
Arduino_ST7735 *gfx = new Arduino_ST7735(bus, 7 /* RST */, GFX_ROTATION /* rotation */, true /* IPS */, 80 /* width */, 160 /* height */, 26 /* col offset 1 */, 1 /* row offset 1 */, 26 /* col offset 2 */, 1 /* row offset 2 */);
#define GFX_SPEED 80000000UL

// SPI
#define SPI_SCK 13
#define SPI_MOSI 12
#define SPI_MISO 14

// SD card
#define SD_SUPPORTED
#define SD_CS 11
#define SD_SPEED 40000000UL
SPIClass sd_spi(HSPI);
