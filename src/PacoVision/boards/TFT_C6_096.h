#pragma once

// Check if selected right Board
#if !defined(ESP32) || !defined(CONFIG_IDF_TARGET_ESP32C6)
#error "Please select Board: ESP32C6 Dev module"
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
#define BTN_A 9

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
#define GFX_BL 3
#define GFX_ROTATION 1
#define VERTICAL_ROTATION 2
Arduino_DataBus *bus = new Arduino_HWSPI(15 /* DC */, 14 /* CS */, 7 /* SCK */, 6 /* MOSI */, 5 /* MISO */);
Arduino_ST7735 *gfx = new Arduino_ST7735(bus, 21 /* RST */, GFX_ROTATION /* rotation */, true /* IPS */, 80 /* width */, 160 /* height */, 26 /* col offset 1 */, 1 /* row offset 1 */, 26 /* col offset 2 */, 1 /* row offset 2 */);
#define GFX_SPEED 80000000UL

// SPI
#define SPI_SHARED
#define SPI_SCK 7
#define SPI_MOSI 6
#define SPI_MISO 5

// SD card
#define SD_SUPPORTED
#define SD_CS 4
#define SD_SPEED 40000000UL
